#pragma once

#include "SpellData.hpp"

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace th123 {

inline unsigned &DwordDeque4::back_checked()
{
    const unsigned finish = head_0c + live_count_10;
    if (head_0c > finish)
        _invalid_parameter_noinfo();
    const unsigned position = finish - 1;
    if (position > head_0c + live_count_10 || position < head_0c)
        _invalid_parameter_noinfo();
    unsigned block = position >> 2;
    const unsigned offset = position & 3;
    if (position >= head_0c + live_count_10)
        _invalid_parameter_noinfo();
    if (block_capacity_08 <= block)
        block -= block_capacity_08;
    return blocks_04[block][offset];
}

} // namespace th123
