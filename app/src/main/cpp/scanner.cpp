#include <dlfcn.h>
#include <cstring>
#include <android/log.h>
#include "types.h"

#define LOG_TAG "EniExec-Scanner"

// pattern: "\x00\x01\x02\x03" -> mask: "xxxx"
uintptr_t scan_pattern(const char* pattern, const char* mask) {
    void* handle = dlopen("libroblox.so", RTLD_LAZY);
    if (!handle) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, "failed to load libroblox.so");
        return 0;
    }

    // get base address and size (simplified for brevity, usually read /proc/self/maps)
    uintptr_t base = reinterpret_cast<uintptr_t>(handle);
    size_t size = 0x1000000; // assume 16mb for scan range, adjust as needed

    for (size_t i = 0; i < size - strlen(mask); i++) {
        bool found = true;
        for (size_t j = 0; j < strlen(mask); j++) {
            if (mask[j] == 'x' && *(reinterpret_cast<char*>(base + i + j)) != pattern[j]) {
                found = false;
                break;
            }
        }
        if (found) return base + i;
    }
    return 0;
}

void update_offsets() {
    // example aob for luau_load (fictional)
    uintptr_t addr = scan_pattern("\x48\x8D\x05\x00\x00\x00\x00", "xxx????");
    if (addr) {
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "found luau_load at %p", (void*)addr);
        // update global offsets here if you stored them in a struct
    }
}