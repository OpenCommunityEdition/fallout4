#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class Debugger; }}

namespace hkbInternal {

namespace hks {

class Debugger_manageEntryPC {
public:
    Debugger_manageEntryPC(hkbInternal::hks::Debugger *, hkbInternal::lua_State *);
    ~Debugger_manageEntryPC();
private:
    hkbInternal::hks::Debugger * m_debugger;  // 0x0
};

}  // namespace hks

}  // namespace hkbInternal
