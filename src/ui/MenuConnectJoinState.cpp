// Native TH123 connect-menu middle-state dispatch.
// The status receiver is a pointer-only ABI view.
#include "ui/MenuConnectStateRuntime.hpp"
#include "MenuConnectDispatch.hpp"
namespace th123 {
struct JoinStatusView { int status(); };

bool CMenuConnect::update_state_middle()
{
 switch(field<signed char>(9)) {
 case 0:
  switch(field<signed char>(8)) {
  case 2:update_endpoint_digits();break;
  case 3:case 4:update_endpoint_history();break;
  case 5:update_endpoint_clipboard();break;
  default:break;
  }
  break;
 case 1:
  show_profile_message("\x91\xce\x90\xed\x82\xf0\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48",true);
  field<signed char>(9)=2;
  break;
 case 2:
  field<GuideOverlay>(0xe44).visible=true;
  switch(update_profile_message()) {
  case 2:field<signed char>(8)=0;break;
  case 3:
   field<signed char>(9)=3;field<unsigned char>(0x3b8)=1;
   show_profile_result("\x90\xda\x91\xb1\x92\x86");finalize_message_4425d0();break;
  case 4:
   field<signed char>(9)=6;field<unsigned char>(0x3b8)=0;
   show_profile_result("\x90\xda\x91\xb1\x92\x86");finalize_message_4425d0();break;
  default:break;
  }
  break;
 case 3: {
  field<GuideOverlay>(0xeec).visible=true;
  JoinStatusView *status=reinterpret_cast<JoinStatusView *>(field<unsigned char *>(4)+0x3bc);
  int state=status->status();
  switch(state) {
  case 9:
   switch(*reinterpret_cast<int *>(field<unsigned char *>(4)+0x3b4)) {
   case 0:field<signed char>(9)=10;show_profile_result("\x82\xb7\x82\xc5\x82\xc9\x91\xce\x90\xed\x92\x86\x82\xc5\x82\xb7");break;
   case 1:field<signed char>(9)=5;show_profile_message("\x82\xb7\x82\xc5\x82\xc9\x91\xce\x90\xed\x92\x86\x82\xc5\x82\xb7\x20\x8a\xcf\x90\xed\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48",true);break;
   default:field<signed char>(9)=10;show_profile_result("\x90\xda\x91\xb1\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd");break;
   }
   break;
  case 6:field<signed char>(9)=10;show_profile_result("\x90\xda\x91\xb1\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd");break;
  case 0:
   dispatch_indexed_event(0x28);g_scene_mode=9;g_next_scene_mode=5;
   finish_transition();field<signed char>(9)=-1;return true;
  default:break;
  }
  if(g_active_menu_input->hold.buttons[1]==1 || is_menu_initial_press(1,0,0,0)) {
   dispatch_indexed_event(0x29);field<signed char>(8)=0;hide_profile_message_43f8d0();
   clear_network_session();field<void *>(4)=0;
  }
  break;
 }
 case 5:
  field<GuideOverlay>(0xe44).visible=true;
  switch(update_profile_message()) {
  case 2:case 4:
   field<signed char>(8)=0;clear_network_session();field<void *>(4)=0;break;
  case 3:
   field<signed char>(9)=6;field<unsigned char>(0x3b8)=0;
   show_profile_result("\x90\xda\x91\xb1\x92\x86");finalize_message_4425d0();break;
  default:break;
  }
  break;
 case 6: {
  field<GuideOverlay>(0xeec).visible=true;
  JoinStatusView *status=reinterpret_cast<JoinStatusView *>(field<unsigned char *>(4)+0x3bc);
  int state=status->status();
  switch(state) {
  case 9:
   switch(*reinterpret_cast<int *>(field<unsigned char *>(4)+0x3b4)) {
   default:show_profile_result("\x90\xda\x91\xb1\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd");field<signed char>(9)=10;break;
   case 1:show_profile_result("\x91\xce\x90\xed\x82\xaa\x8d\x73\x82\xed\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1");field<signed char>(9)=10;break;
   case 0:show_profile_result("\x8a\xcf\x90\xed\x82\xf0\x8e\xf3\x82\xaf\x95\x74\x82\xaf\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1");field<signed char>(9)=10;break;
   }
   break;
  case 6:field<signed char>(9)=10;show_profile_result("\x90\xda\x91\xb1\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd");break;
  case 0:
   dispatch_indexed_event(0x28);g_scene_mode=12;g_next_scene_mode=6;
   finish_transition();field<signed char>(9)=-1;return true;
  default:break;
  }
  if(g_active_menu_input->hold.buttons[1]==1 || is_menu_initial_press(1,0,0,0)) {
   dispatch_indexed_event(0x29);field<signed char>(8)=0;hide_profile_message_43f8d0();
   clear_network_session();field<void *>(4)=0;
  }
  break;
 }
 case 10:
  field<GuideOverlay>(0x10e4).visible=true;
  if(update_profile_confirmation()) {
   field<signed char>(8)=0;clear_network_session();field<void *>(4)=0;
  }
  break;
 default:break;
 }
 return true;
}
}
