#ifndef ENGINE_SCRIPTING_H
#define ENGINE_SCRIPTING_H

#include "engine/logger.h"
#include "engine/types.h"

#include "lauxlib.h"
#include "lualib.h"

inline static lua_State *
LuaInit(bool openlibs)
{
	lua_State *L = NULL;
	if(!(L = luaL_newstate()))
		LOG_FATAL("Failed to create lua_State\n");
	if(openlibs)
		luaL_openlibs(L);
	return L;
}

inline static void
LuaDeInit(lua_State *L)
{
	lua_close(L);
}

inline static bool
LuaLoadFile(lua_State *L, const char *path)
{
	if(luaL_dofile(L, path) == LUA_OK)
		return true;

	LOG_WARNING("Failed to load lua script %s\n", path);
	LOG_WARNING("Error message: %s\n", lua_tostring(L, -1));
	return false;
}

inline static f64
LuaGetNumber(lua_State *L, const char *name)
{
	lua_getglobal(L, name);
	f64 n = lua_tonumber(L, -1);
	return n;
}

inline static void
LuaSetNumber(lua_State *L, const char *name, f64 value)
{
	lua_pushnumber(L, value);
	lua_setglobal(L, name);
}

inline static const char *
LuaGetString(lua_State *L, const char *name)
{
	lua_getglobal(L, name);
	const char *s = lua_tostring(L, -1);
	return s;
}

inline static void
LuaSetString(lua_State *L, const char *name, const char *value)
{
	lua_pushstring(L, value);
	lua_setglobal(L, name);
}

#endif
