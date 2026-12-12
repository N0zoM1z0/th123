#include "battle/FighterNativeInput.hpp"
extern template void std::deque<short>::_Assign_n(std::deque<short>::size_type,const short &);
namespace th123 {
void NativeScriptedInputView::reset_history()
{
    unsigned char packed = static_cast<unsigned>(buttons_75c[3]) > 0;
    packed = (packed << 1) | (static_cast<unsigned>(buttons_75c[2]) > 0);
    packed = (packed << 1) | (static_cast<unsigned>(buttons_75c[1]) > 0);
    packed = (packed << 1) | (static_cast<unsigned>(buttons_75c[0]) > 0);
    packed = (packed << 1) | (vertical_758 > 0);
    packed = (packed << 1) | (vertical_758 < 0);
    packed = (packed << 1) | (horizontal_754 > 0);
    packed = (packed << 1) | (horizontal_754 < 0);
    history_7b0.assign(90,static_cast<unsigned short>(packed));
}
}
