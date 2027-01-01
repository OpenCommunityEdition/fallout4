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

// A doubly linked list.
template <class T>
class SimpleList {
public:
    class CNode {
    public:
        CNode(T & element) : m_element(element) {}

        CNode * m_pNext;
        CNode * m_pPrev;
        T m_element;
    };

    SimpleList() : m_pHead(0), m_pTail(0) {}

    ~SimpleList() {
        while (m_pHead) {
            CNode * node = m_pHead;
            m_pHead = m_pHead->m_pNext;
            delete node;
        }
        m_pHead = 0;
        m_pTail = 0;
    }

    void AddTail(T & element) {
        CNode * node = new CNode(element);
        node->m_pPrev = m_pTail;
        node->m_pNext = 0;
        if (m_pTail) {
            m_pTail->m_pNext = node;
            m_pTail = node;
        } else {
            m_pHead = node;
            m_pTail = node;
        }
    }

    void * GetHeadPosition() const { return m_pHead; }

    T & GetNext(void *& position) {
        CNode * node = static_cast<CNode *>(position);
        position = node->m_pNext;
        return node->m_element;
    }

    // Insertion sort, without a copy of the elements.
    void Sort() {
        if (!m_pHead)
            return;
        CNode * node = m_pHead->m_pNext;
        while (node) {
            CNode * place = node;
            while (place->m_pPrev && node->m_element < place->m_pPrev->m_element)
                place = place->m_pPrev;
            CNode * next = node->m_pNext;
            if (node != place) {
                if (node == m_pTail)
                    m_pTail = node->m_pPrev;
                else
                    node->m_pNext->m_pPrev = node->m_pPrev;
                node->m_pPrev->m_pNext = node->m_pNext;
                if (place->m_pPrev)
                    place->m_pPrev->m_pNext = node;
                else
                    m_pHead = node;
                node->m_pPrev = place->m_pPrev;
                node->m_pNext = place;
                place->m_pPrev = node;
            }
            node = next;
        }
    }

private:
    CNode * m_pHead;  // 0x0
    CNode * m_pTail;  // 0x8
};

}  // namespace LuaPlus

}  // namespace hkbInternal
