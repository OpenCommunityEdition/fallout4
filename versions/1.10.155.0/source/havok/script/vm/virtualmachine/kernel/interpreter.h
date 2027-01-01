#pragma once
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/instruction.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal {

namespace hks {

// Operands of an instruction. B and C are registers below 256 and constants above.
const unsigned int MAX_REGISTER = 256;

inline void DO_CHECK_REGISTER(lua_State *, unsigned int, HksClosure *, HksObject *) {}

inline const HksObject * RK_B(unsigned int instruction, const HksObject * constants, HksObject * base) {
    int index = GET_OPERAND_BK(instruction);
    if (index >= static_cast<int>(MAX_REGISTER))
        return constants + static_cast<unsigned char>(index);
    return base + index;
}

inline const HksObject * RK_Bbranching(unsigned int instruction, const HksObject * constants, HksObject * base) { return RK_B(instruction, constants, base); }

inline const HksObject * RK_C(unsigned int instruction, const HksObject * constants, HksObject * base) {
    int index = GET_OPERAND_CK(instruction);
    if (index >= static_cast<int>(MAX_REGISTER))
        return constants + static_cast<unsigned char>(index);
    return base + index;
}

inline const HksObject * RK_Cbranching(unsigned int instruction, const HksObject * constants, HksObject * base) { return RK_C(instruction, constants, base); }

inline HksObject * R_A(unsigned int instruction, HksObject * base) { return base + static_cast<unsigned char>(static_cast<unsigned short>(instruction)); }
inline HksObject * R_B(unsigned int instruction, HksObject * base) { return base + GET_OPERAND_B(instruction); }
inline HksObject * R_C(unsigned int instruction, HksObject * base) { return base + GET_OPERAND_C(instruction); }
inline const HksObject * K_BX(unsigned int instruction, const HksObject * constants) { return constants + ((static_cast<unsigned __int64>(instruction) >> 8) & 0x1ffff); }

}  // namespace hks

}  // namespace hkbInternal
