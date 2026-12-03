#pragma once

#include <deque>
#include <stddef.h>

class CFileReader;
class CFileWriter;

namespace th123 {
typedef std::deque<short> SidePayload;

struct FixedSlotEnvelope {
    unsigned short side_value_lo_00;
    unsigned short side_byte_05_02;
    unsigned short side_byte_06_04;
    unsigned short side_byte_04_06;
    SidePayload payload_08[2];
    unsigned short token_tag_30;
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned tail_dword_38;
    SidePayload private_payload_3c;

    FixedSlotEnvelope &operator=(const FixedSlotEnvelope &source);
    void serialize_fixed_slot_envelope(::CFileWriter *writer);
    bool deserialize_fixed_slot_envelope(::CFileReader *reader);
};

typedef char FixedSlotEnvelopeSize[sizeof(FixedSlotEnvelope) == 0x50 ? 1 : -1];
typedef char FixedSlotPrivatePayloadOffset[
    offsetof(FixedSlotEnvelope, private_payload_3c) == 0x3c ? 1 : -1];

} // namespace th123
