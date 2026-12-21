#ifndef ENIEXEC_TYPES_H
#define ENIEXEC_TYPES_H

#include <cstdint>
#include <lua.h>

// offsets for the current roblox version (you need to update these)
// these are placeholders. use scanner.cpp to find them dynamically.
namespace offsets {
    constexpr uintptr_t luau_load = 0x12345678;
    constexpr uintptr_t lua_newthread = 0x87654321;
}

#endif //ENIEXEC_TYPES_H