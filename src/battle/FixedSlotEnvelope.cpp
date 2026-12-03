#include "FixedSlotEnvelope.hpp"

namespace th123 {
namespace {

void copy_side_pair(unsigned short &destination, const unsigned short &source)
{
    unsigned char *out = reinterpret_cast<unsigned char *>(&destination);
    const unsigned char *in = reinterpret_cast<const unsigned char *>(&source);
    out[0] = in[0];
    out[1] = in[1];
}

} // namespace

FixedSlotEnvelope &FixedSlotEnvelope::operator=(const FixedSlotEnvelope &source)
{
    copy_side_pair(side_value_lo_00, source.side_value_lo_00);
    copy_side_pair(side_byte_05_02, source.side_byte_05_02);
    copy_side_pair(side_byte_06_04, source.side_byte_06_04);
    copy_side_pair(side_byte_04_06, source.side_byte_04_06);
    for (int side = 0; side < 2; ++side)
        payload_08[side] = source.payload_08[side];
    copy_side_pair(token_tag_30, source.token_tag_30);
    tail_32 = source.tail_32;
    tail_33 = source.tail_33;
    tail_34 = source.tail_34;
    tail_dword_38 = source.tail_dword_38;
    private_payload_3c = source.private_payload_3c;
    return *this;
}

} // namespace th123
