#ifndef ENGINE_SCRIPTING_H
#define ENGINE_SCRIPTING_H

#include "engine/logger.h"
#include "engine/types.h"

#include "cglm/struct.h"
#include "lauxlib.h"
#include "lualib.h"

inline static lua_State *
lua_Init(bool openlibs)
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
lua_AppendRuntimePath(lua_State *L, const char *path)
{
	lua_getglobal(L, "package");
	lua_getfield(L, -1, "path");

	const char *pkgpath = lua_tostring(L, -1);
	lua_pushfstring(L, "%s;%s", pkgpath, path);
	lua_setfield(L, -3, "path");
	lua_pop(L, 2);
}

inline static void
lua_ClearPackageCache(lua_State *L)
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
lua_DeInit(lua_State *L)
{
	lua_close(L);
}

inline static bool
lua_LoadFile(lua_State *L, const char *path)
{
	if(luaL_dofile(L, path) == LUA_OK)
		return true;

	LOG_WARNING("Failed to load lua script %s\n", path);
	LOG_WARNING("Error message: %s\n", lua_tostring(L, -1));
	return false;
}

inline static f64
lua_GetNumber(lua_State *L, const char *name)
{
	lua_getglobal(L, name);
	f64 n = lua_tonumber(L, -1);
	lua_pop(L, 1);
	return n;
}

inline static void
lua_SetNumber(lua_State *L, const char *name, f64 value)
{
	lua_pushnumber(L, value);
	lua_setglobal(L, name);
}

inline static const char *
lua_GetString(lua_State *L, const char *name)
{
	lua_getglobal(L, name);
	const char *s = lua_tostring(L, -1);
	lua_pop(L, 1);
	return s;
}

inline static void
lua_SetString(lua_State *L, const char *name, const char *value)
{
	lua_pushstring(L, value);
	lua_setglobal(L, name);
}

inline static bool
lua_GetBoolean(lua_State *L, const char *name)
{
	lua_getglobal(L, name);
	bool b = lua_toboolean(L, -1);
	lua_pop(L, 1);
	return b;
}

#define lua_GetVecN(n) \
	inline static vec##n##s \
	lua_GetVec##n(lua_State *L, const char *name) \
	{ \
		vec##n##s v; \
		lua_getglobal(L, name); \
		for(i32 i = 1; i <= n; ++i) \
		{ \
			lua_rawgeti(L, -i, i); \
			v.raw[i - 1] = (f32)lua_tonumber(L, -1); \
		} \
		lua_pop(L, n + 1); \
		return v; \
	}

lua_GetVecN(2)
lua_GetVecN(3)
lua_GetVecN(4)

#endif
