#pragma once
#include <opxy/core/Types.hpp>

namespace userwt {
inline opxy::u32 width_bits(opxy::i32 control) {
    return 8u + (control > 0 ? opxy::u32(control) >> 29 : 0u);
}
inline bool usable(opxy::u32 frames, opxy::u32 bits) {
    return frames >= (1u << bits) && (frames & ((1u << bits) - 1u)) == 0;
}
}
