// TH123 JP1.10a 0x004356F0 default character deck CSV loader; complete 463-byte body.
#include "assets/CsvReader.hpp"
#include <deque>
#include <string>
namespace th123 {
const char *__cdecl character_key_to_name(int);
// Existing profile/battle callers use a member boundary; the receiver is not
// accessed. The original nominal class owner remains unknown.
struct DefaultDeckLoaderView {
 std::deque<unsigned short> *load_default_deck(std::deque<unsigned short> *,int);
};
std::deque<unsigned short> *DefaultDeckLoaderView::load_default_deck(std::deque<unsigned short> *deck,int character)
{
 if(!deck)return 0;
 std::string path = "data/csv/" + std::string(character_key_to_name(character)) + "/deck.csv";
 CsvReader reader;
 reader.load(path.c_str());
 deck->clear();
 for(int i=0;i<20;++i)deck->push_back(static_cast<unsigned short>(reader.next_int()));
 return deck;
}
}
