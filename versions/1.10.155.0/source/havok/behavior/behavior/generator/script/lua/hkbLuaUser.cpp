#include "havok/behavior/behavior/generator/script/lua/hkbluabase.h"
#include "havok/behavior/behavior/generator/script/lua/hkbluauser.h"
#include "havok/script/vm/virtualmachine/state.h"

void hkbLuaUser::openLuaUser(hkbInternal::lua_State *apLua_State) {
    hkbLuaBase::registerFunction(apLua_State, "hkbGetRagdollBalanceErrorModelSpace", hklua_hkbGetRagdollBalanceErrorModelSpace);
}
