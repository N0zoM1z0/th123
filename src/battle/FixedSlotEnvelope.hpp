#pragma once

#include <deque>
#include <stddef.h>

class CFileReader;

namespace th123 {

struct FileWriter;
typedef std::deque<short> SidePayload;

struct FixedBattleSetupSlot {
    unsigned char side_value_lo_00[2];
    unsigned char side_byte_05_02[2];
    unsigned char side_byte_06_04[2];
    unsigned char side_byte_04_06[2];
    SidePayload payload_08[2];
    unsigned char token_tag_30[2];
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned char padding_35[3];
    unsigned tail_dword_38;
};

struct FixedSlotEnvelope {
    FixedBattleSetupSlot setup_00;
    SidePayload private_payload_3c;

    void serialize_fixed_slot_envelope(FileWriter *writer);
    bool deserialize_fixed_slot_envelope(::CFileReader *reader);
};

typedef char FixedSlotEnvelopeSize[sizeof(FixedSlotEnvelope) == 0x50 ? 1 : -1];
typedef char FixedSlotPrivatePayloadOffset[
    offsetof(FixedSlotEnvelope, private_payload_3c) == 0x3c ? 1 : -1];

} // namespace th123
