#include "ProfileDeckEdit.hpp"
#include "MenuCursor.hpp"
#include "../input/InputManager.hpp"

namespace th123 {

void MenuCursorState::bind_horizontal(
    CInputManager *input, int count, int page)
{
    if (input)
        input_counter = &input->hold.horizontal;
    else
        input_counter = 0;
    selection = 0;
    window_start = 0;
    item_count = count;
    page_size = page;
}

void MenuCursorState::bind_vertical(
    CInputManager *input, int count, int page)
{
    if (input)
        input_counter = &input->hold.vertical;
    else
        input_counter = 0;
    selection = 0;
    window_start = 0;
    item_count = count;
    page_size = page;
}

} // namespace th123

extern "C" CInputManager *g_active_menu_input;
namespace th123 {
void CProfileDeckEdit::select_filter(signed char category)
{
 for (ProfileDeckCountMap::iterator it=active_counts_468->begin(); it!=active_counts_468->end();) {
  if (it->second==0) it=active_counts_468->erase(it);
  else ++it;
 }
 if (objects_44[7+static_cast<signed char>(flags_4f0[0])])
  objects_44[7+static_cast<signed char>(flags_4f0[0])]->enabled=false;
 std::map<int,ProfileDeckSpellMap::iterator> sorted;
 filtered_49c.clear();
 switch(category) {
 case 0:
  for(ProfileDeckSpellMap::iterator it=common_tree_464->begin();it!=common_tree_464->end();++it)
   filtered_49c.push_back(it);
  for(ProfileDeckSpellMap::iterator it=local_tree_460->begin();it!=local_tree_460->end();++it)
   filtered_49c.push_back(it);
  break;
 case 1:
  for(ProfileDeckSpellMap::iterator it=common_tree_464->begin();it!=common_tree_464->end();++it)
   filtered_49c.push_back(it);
  break;
 case 2:
  for(ProfileDeckSpellMap::iterator it=local_tree_460->begin();it!=local_tree_460->end();++it)
   if(it->second.selector_1c==1) filtered_49c.push_back(it);
  break;
 case 3:
  for(ProfileDeckSpellMap::iterator it=local_tree_460->begin();it!=local_tree_460->end();++it)
   if(it->second.selector_1c==2) filtered_49c.push_back(it);
  break;
 case 4:
  if(total_4b1==0) {
   if(flags_4f0[0]==0) select_filter(3);
   else select_filter(0);
   return;
  }
  for(ProfileDeckSpellMap::iterator it=common_tree_464->begin();it!=common_tree_464->end();++it)
   if(active_counts_468->find(static_cast<short>(it->first))!=active_counts_468->end()) filtered_49c.push_back(it);
  for(ProfileDeckSpellMap::iterator it=local_tree_460->begin();it!=local_tree_460->end();++it)
   if(active_counts_468->find(static_cast<short>(it->first))!=active_counts_468->end()) filtered_49c.push_back(it);
  break;
 }
 flags_4f0[0]=category;
 cursor_4c8.selection=category;
 for(ProfileDeckIteratorDeque::iterator it=filtered_49c.begin();it!=filtered_49c.end();++it) {
     const int key=(*it)->second.value_50;
     sorted.insert(std::make_pair(key,*it));
 }
 filtered_49c.clear();
 for(std::map<int,ProfileDeckSpellMap::iterator>::iterator it=sorted.begin();it!=sorted.end();++it)
     filtered_49c.push_back(it->second);
 if(objects_44[7+static_cast<signed char>(flags_4f0[0])])
     objects_44[7+static_cast<signed char>(flags_4f0[0])]->enabled=true;
 cursor_4b4.bind_vertical(g_active_menu_input,filtered_49c.size(),15);
 refresh_selected_record();
}
}
