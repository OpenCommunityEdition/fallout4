#pragma once
#include "havok/script/vm/luaplus/luaobject.h"

namespace hkbInternal { namespace LuaPlus { template <class T> class LuaFunction; }}

namespace hkbInternal {

namespace LuaPlus {

template <class T>
class LuaFunction {
    // TODO LuaFunction: T LuaFunction(hkbInternal::LuaPlus::LuaState *, const DEPENDENT *)
public:
    LuaFunction(hkbInternal::LuaPlus::LuaObject &);
    LuaFunction();
    hkbInternal::LuaPlus::LuaFunction<T> & operator=(const hkbInternal::LuaPlus::LuaObject &);
    // TODO operator <type>: DEPENDENT operator <type>()
    T Reset();
    T operator()();
protected:
    hkbInternal::LuaPlus::LuaObject m_functionObj;
};

}  // namespace LuaPlus

}  // namespace hkbInternal
