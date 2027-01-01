#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>


// 1.10.163: 0x141d90e00
namespace f4m_141d90e00 {
uint64_t FUN_141d905c0(uint64_t, uint32_t);
uint64_t FUN_141d91140(uint64_t, uint64_t);

void FUN_141d90e00(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    outputValue1 = arg2;
    if (value61 == 0) {
        return;
    } else {
        const uint32_t value251 = *reinterpret_cast<const uint32_t*>(value61 + 0x68);
        if (value251 == 0) {
            return;
        } else {
            uint64_t loopValue1 = value61;
            uint64_t loopValue2 = value61 + 0x20;
            uint32_t loopValue3 = value251;
            for (;;) {
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(loopValue2);
                if (value481 == 0) {
                    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(loopValue1);
                    const uint64_t value731 = outputValue1;
                    const uint64_t callResult781 = FUN_141d905c0(value731, value711);
                    if (static_cast<uint32_t>(callResult781) != 1) {
                        return;
                    } else {
                        loopValue1 = (loopValue1 + 4);
                        loopValue2 = (loopValue2 + 8);
                        loopValue3 = (loopValue3 - 1);
                        if (loopValue3 != 0) {
                            continue;
                        } else {
                            const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(loopValue2);
                            if (!(value1001 == 0)) {
                                const uint64_t callResult1131 = FUN_141d91140(value1001, reinterpret_cast<uintptr_t>(&outputValue1));
                            }
                            return;
                        }
                    }
                } else {
                    const uint64_t callResult611 = FUN_141d91140(value481, reinterpret_cast<uintptr_t>(&outputValue1));
                    if (static_cast<uint32_t>(callResult611) != 1) {
                        return;
                    } else {
                        const uint32_t value711 = *reinterpret_cast<const uint32_t*>(loopValue1);
                        const uint64_t value731 = outputValue1;
                        const uint64_t callResult781 = FUN_141d905c0(value731, value711);
                        if (static_cast<uint32_t>(callResult781) != 1) {
                            return;
                        } else {
                            loopValue1 = (loopValue1 + 4);
                            loopValue2 = (loopValue2 + 8);
                            loopValue3 = (loopValue3 - 1);
                            if (loopValue3 != 0) {
                                continue;
                            } else {
                                const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(loopValue2);
                                if (!(value1001 == 0)) {
                                    const uint64_t callResult1131 = FUN_141d91140(value1001, reinterpret_cast<uintptr_t>(&outputValue1));
                                }
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141d90e00
