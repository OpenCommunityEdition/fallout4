#pragma once
#include "havok/script/vm/luaplus/luaobject.h"

namespace hkbInternal { namespace LuaPlus { struct KeyValue; template <class T> class SimpleList; }}

namespace hkbInternal {

namespace LuaPlus {

struct KeyValue {
    bool operator<(const hkbInternal::LuaPlus::KeyValue &) const;
    hkbInternal::LuaPlus::LuaObject key;  // 0x0
    hkbInternal::LuaPlus::LuaObject value;  // 0x28
};

template <class T>
class SimpleList {
public:
    class CNode {
        // TODO CNode: DEPENDENT CNode(const hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode &)
        // TODO CNode: DEPENDENT CNode(T &)
    public:
        hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode * m_pNext;
        hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode * m_pPrev;
        T m_element;
    };
    // TODO SimpleList: DEPENDENT SimpleList(const hkbInternal::LuaPlus::SimpleList<T> &)
    // TODO SimpleList: DEPENDENT SimpleList()
    // TODO ~SimpleList: DEPENDENT ~SimpleList()
    // TODO AddTail: DEPENDENT AddTail(T &)
    // TODO GetHeadPosition: DEPENDENT * GetHeadPosition()
    // TODO GetNext: T & GetNext(DEPENDENT *&)
    // TODO Sort: DEPENDENT Sort()
private:
    hkbInternal::LuaPlus::SimpleList<T> & operator=(const hkbInternal::LuaPlus::SimpleList<T> &);
    hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode * m_pHead;
    hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode * m_pTail;
};

}  // namespace LuaPlus

}  // namespace hkbInternal
