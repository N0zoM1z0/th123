#include "config/ScoreMusicLookup.hpp"
// Native JP1.10a music lists, including the restricted replay catalog.
#include "ui/MenuMusic.hpp"
#include "assets/CsvReader.hpp"
#include "config/ScoreData.hpp"
#include <set>
#include "assets/ReplayHeader.hpp"
#include "assets/String28Operations.hpp"
namespace th123 {
void MusicList::populate()
{
 rows_004.clear();
 paths_b4.clear();
 titles_c8.clear();
 CsvReader reader;
 if (get_replay_header_variant())
     reader.load("data/csv/system/music_limit.csv");
 else
     reader.load("data/csv/system/music.csv");
 do {
  std::string title,path;
  reader.next_string(path);
  paths_b4.push_back(path);
  reader.next_string(title);
  if(reinterpret_cast<ScoreMusicLookupView *>(get_score_data())->contains_bgm_path(path.c_str()))
   rows_004.push_back(title);
  else
   rows_004.push_back(std::string("<color 808080>\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48</color>"));
 } while(reader.advance_row());
 finalize();
}
}
