#pragma once
#include "havok/script/vm/luaplus/luastackobject.h"

namespace hkbInternal { namespace LuaPlus { class LuaStackTableIterator; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaStackTableIterator {
    LuaStackTableIterator(const hkbInternal::LuaPlus::LuaStackTableIterator &);
public:
    LuaStackTableIterator(const hkbInternal::LuaPlus::LuaStackObject, bool, bool);
    ~LuaStackTableIterator();
    void Reset();
    void Invalidate();
    void Next();
    hkbInternal::LuaPlus::LuaStackTableIterator & operator++();
    bool IsValid() const;
    operator bool() const;
    hkbInternal::LuaPlus::LuaStackObject GetKey();
    hkbInternal::LuaPlus::LuaStackObject GetValue();
private:
    hkbInternal::LuaPlus::LuaStackTableIterator & operator=(const hkbInternal::LuaPlus::LuaStackTableIterator &);
    hkbInternal::LuaPlus::LuaStackObject m_tableObject;  // 0x0
    int m_initialStackIndex;  // 0x10
    const bool m_autoManageStack;  // 0x14
};

}  // namespace LuaPlus

}  // namespace hkbInternal
