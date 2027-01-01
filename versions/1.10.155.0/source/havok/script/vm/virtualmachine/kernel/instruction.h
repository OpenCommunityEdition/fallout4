#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { struct HksOpcodeDesc; }}

namespace hkbInternal {

namespace hks {

enum HksArgMode {
    hksABC,
    hksABx,
    hksAsBx,
};

enum HksArgMask {
    hksArgN,
    hksArgU,
    hksArgUK,
    hksArgR,
    hksArgRK,
    hksArgK,
};

enum HksArgR1UseRegister {
    hksNR1,
    hksR1A,
    hksR1B,
};

struct HksOpcodeDesc {
    HksOpcodeDesc();
    HksOpcodeDesc(hkbInternal::hks::Opcode, hkbInternal::hks::HksArgMode, int, hkbInternal::hks::HksArgMask, hkbInternal::hks::HksArgMask, const char *, int, hkbInternal::hks::HksArgR1UseRegister, hkbInternal::hks::Opcode);
private:
    void operator=(hkbInternal::hks::HksOpcodeDesc &);
public:
    const hkbInternal::hks::Opcode m_opcode;  // 0x0
    const hkbInternal::hks::HksArgMode m_argMode;  // 0x4
    const int m_useRA;  // 0x8
    const hkbInternal::hks::HksArgMask m_opb;  // 0xc
    const hkbInternal::hks::HksArgMask m_opc;  // 0x10
    const char * const m_name;  // 0x18
    const int m_makeR1;  // 0x20
    const hkbInternal::hks::HksArgR1UseRegister m_useR1;  // 0x24
    const hkbInternal::hks::Opcode m_r1Version;  // 0x28
};

}  // namespace hks

}  // namespace hkbInternal
