#pragma once

namespace hkbInternal { struct HksObject; struct lua_State; }
namespace hkbInternal { namespace hks { class IProfiler; }}

namespace hkbInternal {

namespace hks {

struct InstructionProfiler {
    void initialize(hkbInternal::lua_State *);
    void destroy(hkbInternal::lua_State *);
    void profile(hkbInternal::lua_State *, const hkbInternal::HksObject *, hkbInternal::HksObject *, unsigned int);
    void dump(hkbInternal::lua_State *, void (*)(hkbInternal::lua_State *, const char *, ...));
    hkbInternal::hks::IProfiler * m_opcodes[92];  // 0x0
};

}  // namespace hks

}  // namespace hkbInternal
