#pragma once
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luaobject.inl"
#include "havok/script/vm/luaplus/luastate.h"

namespace hkbInternal { namespace LuaPlus { class LuaTableIterator; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaTableIterator {
public:
    LuaTableIterator(const hkbInternal::LuaPlus::LuaObject &arLuaObject) :
        m_table(arLuaObject),
        m_key(arLuaObject.m_state),
        m_value(arLuaObject.m_state),
        m_finished(false) {
        m_key.AssignNil(m_table.m_state);
        Next();
    }
    ~LuaTableIterator() {}
    void Reset() {
        m_key.AssignNil(m_table.m_state);
        Next();
    }
    void Invalidate();
    void Next() {
        LuaState * state = m_table.m_state;
        lua_State * cstate = state->GetCState();

        m_table.SimplePush();
        int tableIndex = lua_gettop(cstate);
        m_key.SimplePush();

        m_finished = lua_next(cstate, -2) != 0;
        if (m_finished) {
            m_key = LuaObject(state, -2);
            m_value = LuaObject(state, -1);
            lua_pop(cstate, 2);
        }

        lua_remove(cstate, tableIndex);
    }
    hkbInternal::LuaPlus::LuaTableIterator & operator++() {
        Next();
        return *this;
    }
    bool IsValid() const { return m_finished; }
    operator bool() const { return m_finished; }
    hkbInternal::LuaPlus::LuaObject & GetKey() { return m_key; }
    hkbInternal::LuaPlus::LuaObject & GetValue() { return m_value; }
private:
    hkbInternal::LuaPlus::LuaObject m_table;  // 0x0
    hkbInternal::LuaPlus::LuaObject m_key;  // 0x28
    hkbInternal::LuaPlus::LuaObject m_value;  // 0x50
    bool m_finished;  // 0x78
};

}  // namespace LuaPlus

}  // namespace hkbInternal
