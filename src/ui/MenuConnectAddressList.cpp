#include "assets/FileReaderInline.hpp"
#include "ui/MenuCursor.hpp"
#include "MenuConnectDispatch.hpp"
#include "input/InputManager.hpp"
#include "ui/Title.hpp"
#include "ui/Tile.hpp"
#include "input/InputSelection.hpp"
#include <deque>
#include <string>
#include <cstring>
extern "C" unsigned char profile_editor_records[];
namespace th123 {
bool CMenuConnect::load_address_list()
{
 g_title_resource_manager.release_title_resource_handle(texture_2fc);
 texture_2fc=0;
 rows_3a4.clear();
 CFileReader file("address.txt");
 if(!file.is_open())return false;
 if(!file.size())return false;
 char *buffer=new char[file.size()+1];
 buffer[file.size()]=0;
 file.read(buffer,file.size());
 char delimiters[]="\r\n";
 char *context;
 std::string text;
 char *token=strtok_s(buffer,delimiters,&context);
 // Preserve the native early return on an empty token stream.
 if(!token)return false;
 text.append(token,std::strlen(token));
 text.append("<br>",4);
 rows_3a4.push_back(token);
 int i=1;
 while(token!=0&&i<16){
  token=strtok_s(0,delimiters,&context);
  if(!token)break;
  text.append(token,std::strlen(token));
  text.append("<br>",4);
  rows_3a4.push_back(token);
  ++i;
 }
 delete[] buffer;
 texture_2fc=g_title_resource_manager.create_text_texture(text.c_str(),profile_editor_records,256,256,0,0).value;
 tile_300.set_texture(texture_2fc,0,0,256,16);
 cursor_3e4.bind_vertical(reinterpret_cast<CInputManager *>(get_combined_menu_input()),rows_3a4.size(),1);
 return true;
}
}
