#pragma once
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luapluscd.h"
#include "havok/script/vm/luaplus/luastackobject.h"
#include "havok/script/vm/luaplus/luastate.h"
#include "havok/script/vm/virtualmachine/lua_impl.inl"

namespace hkbInternal {

namespace LPCD {

inline void Push(lua_State * state, const LuaPlus::LuaObject & value) { hks_obj_push(state, &value.m_object); }

}  // namespace LPCD

namespace LuaPlus {

inline void LuaObject::SetInvalidObject() {
    m_object.t = TNIL;
    m_object.v.native = 0;
}

inline LuaObject::LuaObject() : m_state(0), m_next(0) { SetInvalidObject(); }

inline void LuaObject::SimplePush() const { hks_obj_push(GetCState(), &m_object); }

inline LuaStackObject LuaObject::PushStack(lua_State * state) const {
    hks_obj_push(state, &m_object);
    return LuaStackObject(LuaState::CastState(state), lua_gettop(state));
}

inline LuaStackObject LuaObject::Push() const {
    SimplePush();
    return LuaStackObject(m_state, lua_gettop(GetCState()));
}

inline bool LuaObject::operator==(const LuaObject & other) { return m_state->Equal(*this, other) != 0; }
inline bool LuaObject::operator<(const LuaObject & other) const { return m_state->LessThan(*this, other) != 0; }

inline lua_State * LuaObject::GetCState() const { return reinterpret_cast<lua_State *>(m_state); }

inline int LuaObject::Type() const { return hks_obj_type(&m_object); }
inline bool LuaObject::GetBoolean() const { return hks_obj_toboolean(&m_object) != 0; }
inline const void * LuaObject::GetLuaPointer() const { return hks_obj_topointer(&m_object); }

inline bool LuaObject::IsNil() const { return hks_obj_isnil(&m_object) != 0; }
inline bool LuaObject::IsTable() const { return hks_obj_istable(&m_object) != 0; }
inline bool LuaObject::IsUserData() const { return hks_obj_isuserdata(&m_object) != 0; }
inline bool LuaObject::IsCFunction() const { return hks_obj_iscfunction(&m_object) != 0; }
inline bool LuaObject::IsNumber() const { return hks_obj_type(&m_object) == LUA_TNUMBER; }
inline bool LuaObject::IsString() const { return hks_obj_type(&m_object) == LUA_TSTRING; }
inline bool LuaObject::IsFunction() const { return hks_obj_isfunction(&m_object) != 0; }
inline bool LuaObject::IsBoolean() const { return hks_obj_isboolean(&m_object) != 0; }

inline float LuaObject::ToNumber() const { return hks_obj_tonumber(GetCState(), &m_object); }
inline const char * LuaObject::ToString() { return hks_obj_tolstring(GetCState(), &m_object, 0); }

}  // namespace LuaPlus

}  // namespace hkbInternal
