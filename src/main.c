#include <stdio.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>

int main() {
  lua_State *L = luaL_newstate();
  luaL_openlibs(L);
  if (luaL_dofile(L, "config/config.lua") != LUA_OK) {
    printf("lua error: %s\n", lua_tostring(L, -1));
    return 1;
  }

  lua_getfield(L, -1, "modules");
  
  if (!lua_istable(L, -1)) {
    printf("modules not found");
    return 1;
  }

  lua_pushnil(L);

  while (lua_next(L, -2)) {
    printf("module: %s\n", lua_tostring(L, -1));
    lua_pop(L, 1);
  }

  lua_close(L);
  return 0;
}
