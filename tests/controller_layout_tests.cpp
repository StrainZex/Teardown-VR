#include <iostream>
#include <limits>
#include <cstdlib>
#include "../src/shared/controller_layout.h"
#include "../src/current/controller_math.h"
static int checks=0;
void Check(bool value,const char* name){++checks;if(!value){std::cerr<<"FAIL: "<<name<<'\n';std::exit(1);}}
int main(){
 ControllerLayout::SamplingCadence cadence;
 Check(cadence.Scene(1),"Scene samples once");Check(!cadence.Scene(1),"Repeated scene token is cached");Check(!cadence.Present(),"Presentation reuses current scene sample");
 Check(cadence.Present(),"Menu-only presentation samples despite unchanged scene token");Check(cadence.Present(),"Repeated menu presentation keeps sampling");
 Check(cadence.Scene(2)&&!cadence.Present(),"Resumed scene avoids duplicate presentation sample");
 using namespace ControllerLayout;PadLatch leftLatch,rightLatch;Hand left,right;
 left.x=.8f;left.y=.9f;left.axisClick=true;left.primary=true;left.secondary=true;left.grip=true;left.trigger=.7f;
 right.x=-.7f;right.y=.8f;right.primary=true;right.secondary=true;right.grip=true;right.trigger=.8f;
 auto l=Normalize(left,leftLatch),r=Normalize(right,rightLatch);auto b=Controllers::Map(l,r);
 Check(b.forward&&b.right&&b.sprint,"Touch/Index movement and sprint");Check(b.jump&&b.menu&&b.interact&&b.light,"Touch/Index four face actions");
 Check(b.fire&&b.leftTrigger&&b.grab&&b.leftGrab,"Both triggers and grips");Check(b.turn<0&&b.wheel==1,"Turn and tool scroll");
 right.axisClick=true;b=Controllers::Map(l,Normalize(right,rightLatch));Check(!b.sprint&&!b.crouch,"Both clicks reserve recenter gesture");
 left={};right={};leftLatch={};rightLatch={};left.padMode=right.padMode=true;
 left.y=.8f;right.y=.9f;left.padClick=right.padClick=true;
 l=Normalize(left,leftLatch);r=Normalize(right,rightLatch);b=Controllers::Map(l,r);
 Check(b.interact&&b.jump,"Vive upper pad clicks expose interact and jump");Check(!b.forward&&b.turn==0&&b.wheel==0&&!b.sprint&&!b.crouch,"Vive upper clicks suppress competing axes/clicks");
 left.y=-1;right.y=0;b=Controllers::Map(Normalize(left,leftLatch),Normalize(right,rightLatch));
 Check(b.interact&&b.jump&&!b.crouch,"Vive upper click zone stays latched while thumb moves");
 left.padClick=right.padClick=false;l=Normalize(left,leftLatch);r=Normalize(right,rightLatch);b=Controllers::Map(l,r);Check(!b.interact&&!b.jump&&b.back,"Vive release restores axes");
 left.y=.2f;left.padClick=true;right.padClick=false;b=Controllers::Map(Normalize(left,leftLatch),Normalize(right,rightLatch));Check(b.sprint&&!b.interact,"Vive center click sprints");
 left.y=.9f;b=Controllers::Map(Normalize(left,leftLatch),Normalize(right,rightLatch));Check(b.sprint&&!b.interact,"Vive center zone remains latched");
 left.padClick=false;right.padClick=true;right.y=0;b=Controllers::Map(Normalize(left,leftLatch),Normalize(right,rightLatch));Check(b.crouch&&!b.jump,"Vive right center crouches");
 left.padClick=true;left.y=0;l=Normalize(left,leftLatch);r=Normalize(right,rightLatch);b=Controllers::Map(l,r);Check(!b.sprint&&!b.crouch,"Vive dual center holds reserve recenter");
 const auto click=vr::ButtonMaskFromId(vr::k_EButton_SteamVR_Touchpad);Check((l.ulButtonPressed&click)&&(r.ulButtonPressed&click),"Vive both normalized recenter clicks available");
 left.secondary=right.secondary=true;left.grip=right.grip=true;left.trigger=right.trigger=1.f;b=Controllers::Map(Normalize(left,leftLatch),Normalize(right,rightLatch));Check(b.light&&b.menu&&b.grab&&b.leftGrab&&b.fire&&b.leftTrigger,"Vive menu buttons, grips and triggers independent");
 Hand invalid;invalid.x=std::numeric_limits<float>::quiet_NaN();invalid.y=std::numeric_limits<float>::infinity();invalid.trigger=std::numeric_limits<float>::quiet_NaN();auto neutral=Normalize(invalid,leftLatch);Check(neutral.rAxis[0].x==0&&neutral.rAxis[0].y==0&&neutral.rAxis[1].x==0,"Malformed analog values neutralized");
 Check(neutral.ulButtonPressed==0,"Neutral input releases all synthetic buttons");Check(!leftLatch.down,"Neutral non-pad input clears pad gesture");
 Controllers::XButtonGesture x;Check(!x.Update(true,true,0,0).reload,"Reload waits for release");Check(x.Update(false,true,100,0).reload,"Vive virtual X preserves reload gesture");
 Controllers::BButtonGesture menu;menu.Update(true,true,0);menu.Update(false,true,100);Check(menu.Update(false,true,500)==1,"Virtual menu button preserves settings gesture");
 std::cout<<checks<<" controller layout checks passed\n";
}
