#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class ApiStackCheck; class WithBalancedStack; }}

namespace hkbInternal {

namespace hks {

class ApiStackCheck {
    hkbInternal::hks::ApiStackCheck & operator=(const hkbInternal::hks::ApiStackCheck &);
public:
    ApiStackCheck(hkbInternal::lua_State *, int, int, int);
    ~ApiStackCheck();
private:
    hkbInternal::lua_State * m_state;  // 0x0
    int m_delta1;  // 0x8
    int m_delta2;  // 0xc
    int m_top;  // 0x10
};

class WithBalancedStack {
    void operator=(const hkbInternal::hks::WithBalancedStack &);
public:
    WithBalancedStack(hkbInternal::lua_State *);
    ~WithBalancedStack();
private:
    hkbInternal::lua_State * m_state;  // 0x0
    const int m_top;  // 0x8
    hkbInternal::HksError m_error;  // 0xc
};

}  // namespace hks

}  // namespace hkbInternal
