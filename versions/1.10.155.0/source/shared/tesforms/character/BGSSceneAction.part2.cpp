#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140597e80
// BGSSceneActionDialogue::~BGSSceneActionDialogue   bgssceneactiondialogue.h:60
namespace f4m_140597e90 {
// src: PC_PDB_2019 0x140597e90 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_143714984;
extern uint32_t DAT_143714988;
extern uint64_t DAT_143714990;
extern uint64_t DAT_1437149a0;
extern uint8_t DAT_142c6b658[];
extern uint8_t DAT_142cb7488[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t* imp_memcpy_s;
uint32_t BSInputEnableLayer_DecRef(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSCRC32_GenerateCRC(uint8_t*, uint64_t, uint32_t);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void BGSSceneActionDialogue_dtor(uint8_t* a0)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t t0;
    uint32_t t1;
    uint32_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint32_t r7;
    uint64_t t8;
    uint32_t r9;
    *(uint64_t*)(a0) = (uint64_t)DAT_142cb7488;
    BSCRC32_GenerateCRC((uint8_t*)&h8, (uint64_t)a0, 0);
    t0 = DAT_1437149a0;
    if ((t0 != (uint64_t)0)) {
        t1 = DAT_143714984;
        t2 = h8;
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t0 + (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (t0 + ((((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * (uint64_t)8));
            t3 = DAT_143714990;
            do {
                t4 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v1) == (uint64_t)a0)) {
                    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t5 == t3)) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = t3;
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t5, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = (uint64_t)0;
                    }
                    DAT_143714988 = (DAT_143714988 + 1);
                    t6 = *(uint64_t*)(a0 + 0x68);
                    if ((t6 != (uint64_t)0)) {
                        r7 = BSInputEnableLayer_DecRef((uint8_t*)t6);
                        if ((r7 == 0)) {
                            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t6, false);
                        }
                        v3 = t6;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
                        BSTArrayHeapAllocator_Deallocate((a0 + 0x30));
                        *(uint32_t*)(a0 + 0x40) = 0;
                    }
                    BSTArrayBase_dtor((a0 + 0x40));
                    BSTArrayHeapAllocator_dtor((a0 + 0x30));
                    *(uint64_t*)(a0) = (uint64_t)DAT_142c6b658;
                    return;
                }
                v0 = v1;
                v1 = t4;
            } while ((v1 != t3));
            v4 = v0;
            v5 = t3;
        } else {
            v4 = (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2));
            v5 = t0;
        }
        v6 = v5;
    } else {
        v6 = (uint64_t)0;
    }
    t8 = *(uint64_t*)(a0 + 0x68);
    if ((t8 != (uint64_t)0)) {
        r9 = BSInputEnableLayer_DecRef((uint8_t*)t8);
        if ((r9 == 0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t8, false);
        }
        v7 = t8;
    } else {
        v7 = (uint64_t)0;
    }
    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
        BSTArrayHeapAllocator_Deallocate((a0 + 0x30));
        *(uint32_t*)(a0 + 0x40) = 0;
    }
    BSTArrayBase_dtor((a0 + 0x40));
    BSTArrayHeapAllocator_dtor((a0 + 0x30));
    *(uint64_t*)(a0) = (uint64_t)DAT_142c6b658;
}
}   // namespace f4m_140597e90
