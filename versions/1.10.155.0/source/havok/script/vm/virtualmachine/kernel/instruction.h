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

    HksOpcodeDesc(hkbInternal::hks::Opcode opcode, hkbInternal::hks::HksArgMode argMode, int useRA, hkbInternal::hks::HksArgMask opb,
                  hkbInternal::hks::HksArgMask opc, const char * name, int makeR1, hkbInternal::hks::HksArgR1UseRegister useR1,
                  hkbInternal::hks::Opcode r1Version)
        : m_opcode(opcode), m_argMode(argMode), m_useRA(useRA), m_opb(opb), m_opc(opc), m_name(name), m_makeR1(makeR1), m_useR1(useR1),
          m_r1Version(r1Version) {}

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

extern const hkbInternal::hks::HksOpcodeDesc s_opcodeDesc[];

// An instruction is A in bits 0-7, C in 8-16, B in 17-25 and the opcode in 25-31. B and the opcode share a bit, so an opcode whose B can be
// a constant is always even.
static inline unsigned char GET_OPCODE(unsigned int insn) { return static_cast<unsigned char>(insn >> 25) & 0x7f; }
static inline unsigned int GET_OPERAND_A(unsigned int insn) { return static_cast<unsigned short>(insn) & 0xff; }
static inline unsigned int GET_OPERAND_B(unsigned int insn) { return static_cast<unsigned int>((static_cast<unsigned __int64>(insn) >> 17) & 0xff); }
static inline unsigned int GET_OPERAND_BK(unsigned int insn) { return static_cast<unsigned int>((static_cast<unsigned __int64>(insn) >> 17) & 0x1ff); }
static inline unsigned int GET_OPERAND_C(unsigned int insn) { return static_cast<unsigned int>((static_cast<unsigned __int64>(insn) >> 8) & 0xff); }
static inline unsigned int GET_OPERAND_CK(unsigned int insn) { return static_cast<unsigned int>((static_cast<unsigned __int64>(insn) >> 8) & 0x1ff); }
static inline unsigned int GET_OPERAND_Bx(unsigned int insn) { return static_cast<unsigned int>((static_cast<unsigned __int64>(insn) >> 8) & 0x1ffff); }

inline unsigned int insertInstructionBits(unsigned int insn, unsigned int mask, unsigned __int64 bits, int shift) {
    return static_cast<unsigned int>((static_cast<unsigned __int64>(insn) & mask) | (bits << shift));
}

inline unsigned int SET_INSN_ARGA(unsigned int insn, unsigned int a) { return insertInstructionBits(insn, 0xffffff00, a & 0xff, 0); }

inline unsigned int SET_INSN_ARGB(unsigned int insn, unsigned int b) {
    const hkbInternal::hks::HksOpcodeDesc desc = s_opcodeDesc[GET_OPCODE(insn)];
    if (desc.m_opb != hksArgUK && desc.m_opb != hksArgRK)
        return insertInstructionBits(insn, 0xfe01ffff, b & 0xff, 17);
    return insertInstructionBits(insn, 0xfc01ffff, b & 0x1ff, 17);
}

inline unsigned int SET_INSN_ARGC(unsigned int insn, unsigned int c) { return insertInstructionBits(insn, 0xffff00ff, c & 0xff, 8); }
inline unsigned int SET_INSN_ARGBx(unsigned int insn, unsigned int bx) { return insertInstructionBits(insn, 0xfe0000ff, bx & 0x1ffff, 8); }
inline unsigned int SET_INSN_ARGsBx(unsigned int insn, int sbx) { return insertInstructionBits(insn, 0xfe0000ff, static_cast<unsigned int>(sbx + 0xffff) & 0x1ffff, 8); }

inline unsigned int SET_INSN_OPCODE(unsigned int insn, unsigned int opcode) {
    const hkbInternal::hks::HksOpcodeDesc desc = s_opcodeDesc[GET_OPCODE(insn)];
    if (desc.m_argMode == hksABC && (desc.m_opb == hksArgUK || desc.m_opb == hksArgRK))
        return insertInstructionBits(insn, 0x3ffffff, opcode & 0x7e, 25);
    return insertInstructionBits(insn, 0x1ffffff, opcode & 0x7f, 25);
}

inline unsigned int SET_INSN_OPCODE_CHECKED(unsigned int insn, unsigned int opcode) { return SET_INSN_OPCODE(insn, opcode); }

inline unsigned int BUILD_INSN_ABC(unsigned int opcode, unsigned int a, unsigned int b, unsigned int c) {
    return static_cast<unsigned int>(((static_cast<unsigned __int64>(opcode) << 25) & 0xfe000000) | ((static_cast<unsigned __int64>(b) << 17) & 0x3fe0000) |
                                     ((static_cast<unsigned __int64>(c) << 8) & 0x1ff00) | (a & 0xff));
}

inline unsigned int BUILD_INSN_ABX(unsigned int opcode, unsigned int a, unsigned int bx) {
    return static_cast<unsigned int>((static_cast<unsigned __int64>(opcode & 0x7f) << 25) | (a & 0xff) | (bx << 8));
}

inline unsigned int BUILD_INSN_ASBX(unsigned int opcode, unsigned int a, int sbx) {
    const unsigned int bx = sbx + 0xffff;
    return static_cast<unsigned int>((bx << 8) | (static_cast<unsigned __int64>(opcode & 0x7f) << 25) | (a & 0xff));
}

}  // namespace hks

}  // namespace hkbInternal
