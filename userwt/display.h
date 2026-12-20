#pragma once
#include <opxy/ui/MachineScreen.hpp>
#include <opxy_generated/userwt/parameters.hpp>
#include <opxy/ui/Drawing.hpp>
#include "surface.hpp"

namespace userwt {
struct DisplayState {
    opxy::u32 ready, changed, track, generation, begin, end, bits, reverse, warp;
    TableSurface surface;
};
inline const TableSurface* changed_table_surface(const DisplayState& state) {
    return state.changed ? &state.surface : nullptr;
}
}
