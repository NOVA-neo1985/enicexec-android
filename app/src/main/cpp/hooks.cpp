#include <dobby.h>
#include "types.h"
#include <android/log.h>

#define LOG_TAG "EniExec-Hooks"

lua_State* g_lua_state = nullptr;

// original function pointer
static void (*original_luau_load)(lua_State* L, const char* chunkname, const char* data, size_t size, int env);

// our hook function
void hooked_luau_load(lua_State* L, const char* chunkname, const char* data, size_t size, int env) {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "luau_load called: %s", chunkname);
    
    // capture the state if we haven't yet
    if (!g_lua_state) {
        g_lua_state = L;
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "captured lua_State: %p", (void*)L);
    }

    original_luau_load(L, chunkname, data, size, env);
}

void install_hooks() {
    // in a real scenario, you'd scan for the address first.
    // here we use the placeholder offset from types.h for demonstration.
    uintptr_t target = reinterpret_cast<uintptr_t>(dlopen("libroblox.so", RTLD_LAZY)) + offsets::luau_load;
    
    if (DobbyHook(reinterpret_cast<void*>(target), (dobby_dummy_func_t)hooked_luau_load, (dobby_dummy_func_t*)&original_luau_load) == 0) {
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "hook installed successfully");
    } else {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, "failed to install hook");
    }
}