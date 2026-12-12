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
class CMenuConnectAddressListView {
public:
 unsigned char prefix[0x2fc];
 unsigned texture;
 CTile tile;
 std::deque<std::string> rows;
 unsigned char gap_3b8[0x2c];
 MenuCursorState cursor;

};
typedef char RowsOffset[offsetof(CMenuConnectAddressListView,rows)==0x3a4?1:-1];
typedef char CursorOffset[offsetof(CMenuConnectAddressListView,cursor)==0x3e4?1:-1];
bool CMenuConnect::load_address_list()
{
 CMenuConnectAddressListView &list=*reinterpret_cast<CMenuConnectAddressListView *>(this);
 g_title_resource_manager.release_title_resource_handle(list.texture);
 list.texture=0;
 list.rows.clear();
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
 list.rows.push_back(token);
 int i=1;
 while(token!=0&&i<16){
  token=strtok_s(0,delimiters,&context);
  if(!token)break;
  text.append(token,std::strlen(token));
  text.append("<br>",4);
  list.rows.push_back(token);
  ++i;
 }
 delete[] buffer;
 list.texture=g_title_resource_manager.create_text_texture(text.c_str(),profile_editor_records,256,256,0,0).value;
 list.tile.set_texture(list.texture,0,0,256,16);
 list.cursor.bind_vertical(reinterpret_cast<CInputManager *>(get_combined_menu_input()),list.rows.size(),1);
 return true;
}
}
