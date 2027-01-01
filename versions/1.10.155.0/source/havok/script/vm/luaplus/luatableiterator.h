#pragma once
#include "havok/script/vm/luaplus/luaobject.h"

namespace hkbInternal { namespace LuaPlus { class LuaTableIterator; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaTableIterator {
public:
    LuaTableIterator(const hkbInternal::LuaPlus::LuaObject &);
    ~LuaTableIterator() {}
    void Reset() {
        m_key.AssignNil(m_table.m_state);
        Next();
    }
    void Invalidate();
    void Next();
    hkbInternal::LuaPlus::LuaTableIterator & operator++() {
        Next();
        return *this;
    }
    bool IsValid() const { return m_finished; }
    operator bool() const;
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
