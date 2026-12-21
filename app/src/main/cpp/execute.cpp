#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
#include <android/log.h>
#include "types.h"

extern lua_State* g_lua_state;

extern "C" JNIEXPORT void JNICALL
Java_com_eniexec_Bridge_execute(JNIEnv* env, jobject thiz, jstring src) {
    if (!g_lua_state) {
        __android_log_print(ANDROID_LOG_ERROR, "EniExec", "lua_state is null! hook failed?");
        return;
    }

    const char* script = env->GetStringUTFChars(src, 0);
    
    // luaL_dostring is a macro that expands to luaL_loadstring + lua_pcall
    if (luaL_dostring(g_lua_state, script) != LUA_OK) {
        const char* err = lua_tostring(g_lua_state, -1);
        __android_log_print(ANDROID_LOG_ERROR, "EniExec", "script error: %s", err);
        lua_pop(g_lua_state, 1); // pop error message
    } else {
        __android_log_print(ANDROID_LOG_INFO, "EniExec", "script executed successfully");
    }

    env->ReleaseStringUTFChars(src, script);
}