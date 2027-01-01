#pragma once

namespace hkbInternal { struct lua_State; }

class hkbLuaUser {
public:
    static void openLuaUser(hkbInternal::lua_State *);
private:
    static int hklua_hkbGetRagdollBalanceErrorModelSpace(hkbInternal::lua_State *);
};
