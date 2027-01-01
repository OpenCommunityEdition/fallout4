#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/state.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; class StringPinner; }}

namespace hkbInternal {

namespace hks {

void * getMemory(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes);
void * getMemoryNoHeader(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes);
void * getMemoryNoSweep(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes);
void * tryGetMemoryNoHeader(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes);

inline void freeNoSweeper(hkbInternal::lua_State * state, hkbInternal::hks::GenericChunkHeader * chunk, unsigned __int64 size, hkbInternal::hks::AllocTypes type) {
    state->m_global->m_memory.release(chunk, size, type);
}

inline void freeMemoryNoHeader(hkbInternal::lua_State * state, void * ptr, unsigned __int64 size, hkbInternal::hks::AllocTypes type) {
    state->m_global->m_memory.release(ptr, size, type);
}

inline void * getMemoryExternal(hkbInternal::lua_State * state, unsigned __int64 size) { return state->m_global->m_memory.allocateExternal(size); }
inline void freeMemoryExternal(hkbInternal::lua_State * state, void * ptr, unsigned __int64 size) { state->m_global->m_memory.freeExternal(ptr, size); }

// Keeps strings alive that only the compiler knows.
class StringPinner {
public:
    class Node {
        friend class StringPinner;
        hkbInternal::hks::InternString * m_strings[32];  // 0x0
        hkbInternal::hks::StringPinner::Node * m_prev;  // 0x100
    };

    StringPinner(hkbInternal::lua_State * state, hkbInternal::hks::StringPinner * prev) : m_state(state), m_prev(prev) {
        m_firstNode.m_prev = 0;
        m_currentNode = &m_firstNode;
        m_nextStringsPlace = m_firstNode.m_strings;
    }

    void pin(hkbInternal::hks::InternString * string) {
        if (string->isCompilerTemp())
            return;
        *m_nextStringsPlace = string;
        string->setCompilerTemp();
        if (m_nextStringsPlace == &m_currentNode->m_strings[31]) {
            Node * node = static_cast<Node *>(getMemoryNoHeader(m_state, sizeof(Node), Alloc_String_Pinner_Node));
            node->m_prev = m_currentNode;
            m_currentNode = node;
            m_nextStringsPlace = node->m_strings;
        } else {
            ++m_nextStringsPlace;
        }
    }

    ~StringPinner() {
        for (hkbInternal::hks::InternString ** place = m_nextStringsPlace - 1; place >= m_currentNode->m_strings; --place) {
            (*place)->unSetCompilerTemp();
            m_state->m_global->m_collector.writeBarrierStringAccess(*place);
        }

        Node * next = m_currentNode->m_prev;
        if (next)
            freeMemoryNoHeader(m_state, m_currentNode, sizeof(Node), Alloc_String_Pinner_Node);
        Node * node = next;
        while (node) {
            for (hkbInternal::hks::InternString ** place = node->m_strings; place < node->m_strings + 32; ++place) {
                (*place)->unSetCompilerTemp();
                m_state->m_global->m_collector.writeBarrierStringAccess(*place);
            }
            Node * prev = node->m_prev;
            if (prev)
                freeMemoryNoHeader(m_state, node, sizeof(Node), Alloc_String_Pinner_Node);
            node = prev;
        }
    }

    hkbInternal::hks::StringPinner * getNext() const { return m_prev; }
protected:
    void operator=(const hkbInternal::hks::StringPinner &);
    hkbInternal::lua_State * const m_state;  // 0x0
    hkbInternal::hks::StringPinner * const m_prev;  // 0x8
    hkbInternal::hks::InternString ** m_nextStringsPlace;  // 0x10
    hkbInternal::hks::StringPinner::Node m_firstNode;  // 0x18
    hkbInternal::hks::StringPinner::Node * m_currentNode;  // 0x120
};

}  // namespace hks

}  // namespace hkbInternal
