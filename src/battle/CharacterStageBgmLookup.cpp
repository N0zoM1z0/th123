#include <map>
typedef std::map<int,unsigned char> CharacterPolicyMap;
extern template CharacterPolicyMap::iterator CharacterPolicyMap::_Mybase::find(const int &);
namespace th123 {
extern CharacterPolicyMap g_bootstrap_stages;
extern CharacterPolicyMap g_bootstrap_bgms;
unsigned char get_stage_for_character(int key)
{
    return g_bootstrap_stages.find(key)->second;
}
unsigned char get_bgm_for_character(int key)
{
    return g_bootstrap_bgms.find(key)->second;
}
}
