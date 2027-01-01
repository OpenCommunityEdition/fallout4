#pragma once
#include "havok/script/vm/luaplus/luaautoblock.h"
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luapluscd.h"
#include "havok/script/vm/luaplus/luastate.h"

namespace hkbInternal { namespace LuaPlus { template <class T> class LuaFunction; }}

namespace hkbInternal {

namespace LuaPlus {

template <class T>
class LuaFunction {
    // TODO LuaFunction: T LuaFunction(hkbInternal::LuaPlus::LuaState *, const DEPENDENT *)
public:
    LuaFunction(hkbInternal::LuaPlus::LuaObject & functionObj) : m_functionObj(functionObj) {}
    LuaFunction();
    hkbInternal::LuaPlus::LuaFunction<T> & operator=(const hkbInternal::LuaPlus::LuaObject &);
    // TODO operator <type>: DEPENDENT operator <type>()
    T Reset();
    T operator()();

    template <class P1>
    T operator()(P1 p1) {
        lua_State * state = m_functionObj.GetCState();
        LuaAutoBlock autoBlock(state);

        m_functionObj.SimplePush();
        LPCD::Push(state, p1);
        if (lua_pcall(state, 1, 0, 0))
            ReportError(state);

        return LPCD::Get(LPCD::TypeWrapper<T>(), state, -1);
    }

    template <class P1, class P2>
    T operator()(P1 p1, P2 p2) {
        lua_State * state = m_functionObj.GetCState();
        LuaAutoBlock autoBlock(state);

        m_functionObj.SimplePush();
        LPCD::Push(state, p1);
        LPCD::Push(state, p2);
        if (lua_pcall(state, 2, 0, 0))
            ReportError(state);

        return LPCD::Get(LPCD::TypeWrapper<T>(), state, -1);
    }

    template <class P1, class P2, class P3>
    T operator()(P1 p1, P2 p2, P3 p3) {
        lua_State * state = m_functionObj.GetCState();
        LuaAutoBlock autoBlock(state);

        m_functionObj.SimplePush();
        LPCD::Push(state, p1);
        LPCD::Push(state, p2);
        LPCD::Push(state, p3);
        if (lua_pcall(state, 3, 0, 0))
            ReportError(state);

        return LPCD::Get(LPCD::TypeWrapper<T>(), state, -1);
    }

protected:
    hkbInternal::LuaPlus::LuaObject m_functionObj;
};

}  // namespace LuaPlus

}  // namespace hkbInternal
