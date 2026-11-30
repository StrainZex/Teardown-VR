#pragma once
#include <openvr.h>
#include <cmath>
#include <limits>
namespace ControllerLayout {
struct SamplingCadence {
 unsigned long long lastScene=std::numeric_limits<unsigned long long>::max();bool sincePresent=false;
 bool Scene(unsigned long long frame){if(frame==lastScene)return false;lastScene=frame;sincePresent=true;return true;}
 bool Present(){bool sample=!sincePresent;sincePresent=false;return sample;}
};
// Common state consumed by the original game, tablet, menus and recenter code.
struct Hand {
 float x=0,y=0,trigger=0;
 bool axisClick=false,primary=false,secondary=false,grip=false;
 bool padClick=false,padMode=false;
};
struct PadLatch { bool down=false,upper=false; };
inline float Axis(float value){return std::isfinite(value)?(value < -1.f?-1.f:value>1.f?1.f:value):0.f;}
inline vr::VRControllerState_t Normalize(Hand hand,PadLatch& latch){
 vr::VRControllerState_t out{};
 hand.x=Axis(hand.x);hand.y=Axis(hand.y);hand.trigger=Axis(hand.trigger);
 if(hand.padMode){
  // Vive's upper click substitutes A/X. Other pad clicks substitute stick
  // clicks. Latch the zone until release, so moving a held thumb cannot
  // change jump/interact into crouch/sprint (or vice versa).
  if(hand.padClick&&!latch.down)latch.upper=hand.y>.45f;
  latch.down=hand.padClick;
  if(hand.padClick){
   if(latch.upper){hand.primary=true;hand.x=hand.y=0;}
   else hand.axisClick=true;
  }
 }else latch={};
 out.rAxis[0]={hand.x,hand.y};out.rAxis[1].x=hand.trigger;
 out.rAxis[2].x=hand.grip?1.f:0.f;
 auto set=[&](bool down,vr::EVRButtonId id){if(down)out.ulButtonPressed|=vr::ButtonMaskFromId(id);};
 set(hand.axisClick,vr::k_EButton_SteamVR_Touchpad);
 set(hand.primary,vr::k_EButton_A);set(hand.secondary,vr::k_EButton_ApplicationMenu);
 set(hand.trigger>.55f,vr::k_EButton_SteamVR_Trigger);set(hand.grip,vr::k_EButton_Grip);
 return out;
}
}
