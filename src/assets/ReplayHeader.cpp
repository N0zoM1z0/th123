#include "ReplayHeader.hpp"

namespace th123 {

extern unsigned char g_replay_header_variant;

unsigned char get_replay_header_variant()
{
    return g_replay_header_variant;
}

int get_current_replay_header_code()
{
    return 0xd2 + (g_replay_header_variant != 0 ? 0x10000 : 0);
}

} // namespace th123
