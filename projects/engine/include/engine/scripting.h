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

/*!
 * @note call it after `LuaInit(true)`, that way the `package.path`
 * would be initialized before the append.
 */
inline static void
LuaAppendRuntimePath(lua_State *L, const char *path)
{
	lua_getglobal(L, "package");
	lua_getfield(L, -1, "path");

	const char *pkgpath = lua_tostring(L, -1);
	lua_pushfstring(L, "%s;%s", pkgpath, path);
	lua_setfield(L, -3, "path");
	lua_pop(L, 2);
}

inline static void
LuaClearPackageCache(lua_State *L)
{
	lua_getglobal(L, "package");
	lua_getfield(L, -1, "loaded");
	lua_pushnil(L);
	while(lua_next(L, -2))
	{
		lua_pop(L, 1);
		lua_pushvalue(L, -1);
		lua_pushnil(L);
		lua_rawset(L, -4);
	}

	lua_pop(L, 2);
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
