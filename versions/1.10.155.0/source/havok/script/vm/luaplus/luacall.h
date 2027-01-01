#pragma once
#include "havok/script/vm/luaplus/luaobject.h"

namespace hkbInternal { namespace LuaPlus { class LuaCall; class LuaStackObject; class LuaState; struct LuaRun; }}

namespace hkbInternal {

namespace LuaPlus {

struct LuaRun {
    LuaRun(int, int);
    int m_numResults;  // 0x0
    int m_alertStackPos;  // 0x4
};

class LuaCall {
public:
    LuaCall(hkbInternal::LuaPlus::LuaObject &);
    hkbInternal::LuaPlus::LuaStackObject operator<<(const hkbInternal::LuaPlus::LuaRun &);
    hkbInternal::LuaPlus::LuaCall & operator=(const hkbInternal::LuaPlus::LuaCall &);
    void IncremenetNumArgs();
    hkbInternal::LuaPlus::LuaState * GetState();
private:
    hkbInternal::LuaPlus::LuaObject m_functionObj;  // 0x0
    int m_numArgs;  // 0x28
};

}  // namespace LuaPlus

}  // namespace hkbInternal
