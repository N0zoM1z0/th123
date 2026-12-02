#pragma once

namespace th123 {

unsigned __cdecl encode_score_payload(
    const unsigned char *input, unsigned length,
    unsigned char *output, unsigned capacity);
unsigned __cdecl decode_score_payload(
    const unsigned char *input, unsigned length,
    unsigned char *output, unsigned capacity);

} // namespace th123
