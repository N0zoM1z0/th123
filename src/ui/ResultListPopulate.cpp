// Populate the native result list with one formatted row per observed record.
#include "ui/ResultMenu.hpp"
#include "ui/ProfileDeckResourceLifetime.hpp"
#include "config/ScoreData.hpp"
#include <deque>
#include <string>
#include <vector>
#include <stddef.h>
extern "C" int __cdecl _sprintf_s(char *,unsigned,const char *,...);

extern template void std::deque<std::string>::_Tidy();
extern template void std::deque<int>::_Tidy();
extern template void std::deque<short>::_Tidy();
extern template void std::deque<short>::push_back(const short &);
extern template void std::deque<int>::push_back(const int &);
namespace th123 {
void ResultList::populate()
{
 rows_004.clear();indices_b8.clear();labels_cc.clear();metadata_f4.clear();
 unsigned short difficulties[4]={'E','N','H','L'};
 ProfileDeckResourceGroupNative20 names;
 int loaded_character=20;
 for(unsigned index=0;index<get_score_data()->records_1a4[character_id_b4].size();++index) {
  ObservedRecord24 &record=get_score_data()->records_1a4[character_id_b4][index];
  if(record.key_00!=loaded_character) {
   loaded_character=record.key_00;
   reinterpret_cast<SpellDataOwner *>(&names)->load_spell_csv_via_32e20(loaded_character,1,0);
  }
  SpellRecordView *spell=reinterpret_cast<SpellDataOwner *>(&names)->find_local_then_common_spell_record(record.key_08);
  if(spell) {
   char row[1024];
   if(record.sequence_result_count_0c!=0) {
    _sprintf_s(row,sizeof(row),"%-46s %s  %03d/%03d  Time %02d.%02d",spell->name_00.c_str(),
     reinterpret_cast<char *>(difficulties+record.difficulty_04),record.update_count_10,record.sequence_result_count_0c,
     record.maximum_observed_14/60,record.maximum_observed_14*100/60%100);
    metadata_f4.push_back(static_cast<unsigned short>(record.key_08));
   } else {
    _sprintf_s(row,sizeof(row),"<color 808080>\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H</color>");
    metadata_f4.push_back(-1);
   }
   rows_004.push_back(std::string(row));
   indices_b8.push_back(std::string(row));
   labels_cc.push_back(loaded_character);
   values_e0.push_back(record.difficulty_04);
  }
 }
 reinterpret_cast<SpellDataOwner *>(&names)->clear_spell_entries();
 finalize();
}
}
