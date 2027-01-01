#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; class StringPinner; }}

namespace hkbInternal {

namespace hks {

class StringPinner {
public:
    class Node {
        hkbInternal::hks::InternString * m_strings[32];  // 0x0
        hkbInternal::hks::StringPinner::Node * m_prev;  // 0x100
    };
    StringPinner(hkbInternal::lua_State *, hkbInternal::hks::StringPinner *);
    void pin(hkbInternal::hks::InternString *);
    ~StringPinner();
    hkbInternal::hks::StringPinner * getNext() const;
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
