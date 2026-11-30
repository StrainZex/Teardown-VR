#pragma once
#include "controller_layout.h"
#include <filesystem>
#include <string>
#include <array>
#include <limits>
namespace ActionControllers {
using Logger=void(*)(const std::string&);
inline Logger logger=nullptr;
inline bool actionsReady=false,legacyAllowed=true,reportedUpdateFailure=false;
inline vr::VRActionSetHandle_t actionSet=vr::k_ulInvalidActionSetHandle;
enum Action { Axis,Trigger,Grip,Primary,Secondary,AxisClick,PadClick,Count };
inline vr::VRActionHandle_t handles[2][Count]{};
inline vr::VRControllerState_t states[2]{};
inline vr::TrackedDeviceIndex_t devices[2]={vr::k_unTrackedDeviceIndexInvalid,vr::k_unTrackedDeviceIndexInvalid};
inline bool valid[2]{};
inline ControllerLayout::PadLatch latches[2]{};
inline ControllerLayout::SamplingCadence cadence;
struct LegacyProfile {vr::TrackedDeviceIndex_t device=vr::k_unTrackedDeviceIndexInvalid;bool vive=false;int axis=0;};
inline LegacyProfile legacy[2]{};
inline void Clear(){for(int h=0;h<2;h++){states[h]={};valid[h]=false;latches[h]={};}}
inline void Init(HMODULE module,vr::IVRSystem*,Logger log){
 logger=log;actionsReady=false;legacyAllowed=true;reportedUpdateFailure=false;cadence={};Clear();
 auto input=vr::VRInput();if(!input){logger("SteamVR Input unavailable; using limited legacy controller fallback.");return;}
 wchar_t filename[32768]{};
 if(!GetModuleFileNameW(module,filename,DWORD(std::size(filename)))){logger("Could not locate VR input manifest; using limited legacy fallback.");return;}
 // DLL is in <package>/runtime/<build>. Never resolve relative to teardown.exe.
 auto path=std::filesystem::path(filename).parent_path().parent_path().parent_path()/L"input"/L"actions.json";
 auto utf8=path.u8string();std::string manifest(utf8.begin(),utf8.end());
 auto error=input->SetActionManifestPath(manifest.c_str());
 if(error!=vr::VRInputError_None){logger("SteamVR action manifest failed ("+std::to_string(error)+"); using limited legacy fallback. Keep the input folder beside runtime.");return;}
 legacyAllowed=false;
 error=input->GetActionSetHandle("/actions/teardown",&actionSet);
 constexpr const char* names[]={"axis","trigger","grip","primary","secondary","axis_click","pad_click"};
 for(int hand=0;hand<2&&error==vr::VRInputError_None;hand++)for(int a=0;a<Count&&error==vr::VRInputError_None;a++){
  std::string name=std::string("/actions/teardown/in/")+(hand?"right_":"left_")+names[a];
  error=input->GetActionHandle(name.c_str(),&handles[hand][a]);
 }
 if(error!=vr::VRInputError_None){logger("SteamVR action handle setup failed ("+std::to_string(error)+"); input disabled. Check the shipped input files.");return;}
 actionsReady=true;logger("SteamVR action input ready: Touch, Index and Vive defaults; remap in SteamVR controller bindings.");
}
inline bool Digital(vr::IVRInput* input,vr::VRActionHandle_t handle,bool* active=nullptr){
 vr::InputDigitalActionData_t data{};
 bool good=input->GetDigitalActionData(handle,&data,sizeof(data),vr::k_ulInvalidInputValueHandle)==vr::VRInputError_None&&data.bActive;
 if(active)*active=good;return good&&data.bState;
}
inline vr::InputAnalogActionData_t Analog(vr::IVRInput* input,vr::VRActionHandle_t handle){
 vr::InputAnalogActionData_t data{};
 if(input->GetAnalogActionData(handle,&data,sizeof(data),vr::k_ulInvalidInputValueHandle)!=vr::VRInputError_None||!data.bActive)return {};
 return data;
}
inline bool Legacy(vr::IVRSystem* system,int hand,vr::VRControllerState_t& output){
 vr::VRControllerState_t raw{};auto device=devices[hand];
 if(!system->GetControllerState(device,&raw,sizeof(raw)))return false;
 auto& profile=legacy[hand];
 if(profile.device!=device){
  profile={};profile.device=device;char type[128]{};vr::ETrackedPropertyError error{};
  system->GetStringTrackedDeviceProperty(device,vr::Prop_ControllerType_String,type,sizeof(type),&error);
  profile.vive=error==vr::TrackedProp_Success&&std::string(type)=="vive_controller";
  for(int axis=0;axis<5;axis++)if(system->GetInt32TrackedDeviceProperty(device,static_cast<vr::ETrackedDeviceProperty>(vr::Prop_Axis0Type_Int32+axis))==vr::k_eControllerAxis_Joystick){profile.axis=axis;break;}
 }
 auto down=[&](vr::EVRButtonId id){return (raw.ulButtonPressed&vr::ButtonMaskFromId(id))!=0;};
 ControllerLayout::Hand h;h.x=raw.rAxis[profile.axis].x;h.y=raw.rAxis[profile.axis].y;
 h.trigger=down(vr::k_EButton_SteamVR_Trigger)?1.f:raw.rAxis[1].x;
 h.grip=down(vr::k_EButton_Grip);h.primary=down(vr::k_EButton_A);h.secondary=down(vr::k_EButton_ApplicationMenu);
 h.padMode=profile.vive;
 if(profile.vive)h.padClick=down(vr::k_EButton_SteamVR_Touchpad);
 else h.axisClick=down(static_cast<vr::EVRButtonId>(vr::k_EButton_Axis0+profile.axis));
 output=ControllerLayout::Normalize(h,latches[hand]);return true;
}
inline void Refresh(vr::IVRSystem* system){
 for(int h=0;h<2;h++){states[h]={};valid[h]=false;devices[h]=system->GetTrackedDeviceIndexForControllerRole(h?vr::TrackedControllerRole_RightHand:vr::TrackedControllerRole_LeftHand);}
 // Respect dashboard/focus suppression. Never fall back to raw buttons while
 // an action is inactive or UpdateActionState temporarily fails.
 if(!system->IsInputAvailable()){Clear();return;}
 if(!actionsReady){if(legacyAllowed)for(int h=0;h<2;h++)if(devices[h]!=vr::k_unTrackedDeviceIndexInvalid&&system->IsTrackedDeviceConnected(devices[h]))valid[h]=Legacy(system,h,states[h]);return;}
 auto input=vr::VRInput();vr::VRActiveActionSet_t set{};set.ulActionSet=actionSet;
 auto error=input?input->UpdateActionState(&set,sizeof(set),1):vr::VRInputError_NoSteam;
 if(error!=vr::VRInputError_None){Clear();if(!reportedUpdateFailure){logger("SteamVR action update failed ("+std::to_string(error)+"); controls released, waiting for recovery.");reportedUpdateFailure=true;}return;}
 reportedUpdateFailure=false;
 for(int hand=0;hand<2;hand++){
  if(devices[hand]==vr::k_unTrackedDeviceIndexInvalid||!system->IsTrackedDeviceConnected(devices[hand])){latches[hand]={};continue;}
  ControllerLayout::Hand h;auto axis=Analog(input,handles[hand][Axis]);h.x=axis.x;h.y=axis.y;h.trigger=Analog(input,handles[hand][Trigger]).x;
  h.grip=Digital(input,handles[hand][Grip]);h.primary=Digital(input,handles[hand][Primary]);h.secondary=Digital(input,handles[hand][Secondary]);h.axisClick=Digital(input,handles[hand][AxisClick]);
  h.padClick=Digital(input,handles[hand][PadClick],&h.padMode);
  states[hand]=ControllerLayout::Normalize(h,latches[hand]);valid[hand]=true;
 }
}
inline void Update(vr::IVRSystem* system,unsigned long long frame){
 if(cadence.Scene(frame))Refresh(system);
}
inline void UpdatePresent(vr::IVRSystem* system){
 // Menu-only presentation can run without any scene Hook callbacks. Keep
 // those inputs live, but do not query twice when the scene already did so.
 if(cadence.Present())Refresh(system);
}
inline bool Read(vr::TrackedDeviceIndex_t device,vr::VRControllerState_t* output,std::uint32_t size){
 if(!output||size!=sizeof(*output))return false;*output={};
 for(int h=0;h<2;h++)if(device!=vr::k_unTrackedDeviceIndexInvalid&&device==devices[h]&&valid[h]){*output=states[h];return true;}
 return false;
}
}
