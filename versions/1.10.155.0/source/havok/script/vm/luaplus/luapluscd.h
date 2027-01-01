#pragma once

namespace hkbInternal {

namespace LPCD {

struct LuaLightUserData {
    LuaLightUserData(const void *);
    const void * m_value;  // 0x0
};

struct LuaUserData {
    LuaUserData(const void *);
    const void * m_value;  // 0x0
};

struct LuaNil {
};

template <class T>
struct ReturnSpecialization {
    // TODO Call: DEPENDENT Call(T (*)(), hkbInternal::lua_State *, DEPENDENT)
};

}  // namespace LPCD

}  // namespace hkbInternal
