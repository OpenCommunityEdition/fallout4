#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x140c46ab0
// PipboyThrottleManager::Register   pipboythrottlemanager.cpp:29
namespace f4m_140c46ac0 {
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash(__int64);
void BSCRC32_GenerateCRC(__int64, int, int);

void PipboyThrottleManager_Register(__int64 a0, __int64 a1, int a2)
{
    __int64 v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1020;
    int v_lh3;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned char v1031;
    __int64 v1040;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1059;
    unsigned char v1064;
    char v_lh0;
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
    v1004 = (unsigned int)((unsigned int)(a2));
    v1005 = (__int64)((__int64)&v_lh3);
    v1006 = (unsigned int)((unsigned int)0);
    BSCRC32_GenerateCRC((__int64)(v1005), (int)((int)(v1004)), (int)((int)(v1006)));
    v1020 = (unsigned int)(v_lh3);
    v1021 = (__int64)(*(__int64*)((char*)(v1003) + 32));
    v1022 = (__int64)((__int64)&v_lh0);
    v1023 = (__int64)((__int64)&a2);
    v1024 = (unsigned int)(v1020);
    v1025 = (__int64)((__int64)&a1);
    v1026 = (__int64)(v1003);
    v1031 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1026), (__int64)(v1021), (int)((int)(v1024)), (__int64)(v1023), (__int64)(v1025), (__int64)(v1022));
    if (v1031 == (unsigned char)0) {
        do {
            v1040 = (__int64)(v1003);
            BSTScatterTableBase_Rehash((__int64)(v1040));
            v1054 = (__int64)(*(__int64*)((char*)(v1003) + 32));
            v1055 = (__int64)((__int64)&v_lh0);
            v1056 = (__int64)((__int64)&a1);
            v1057 = (__int64)((__int64)&a2);
            v1058 = (unsigned int)(v1020);
            v1059 = (__int64)(v1003);
            v1064 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1059), (__int64)(v1054), (int)((int)(v1058)), (__int64)(v1057), (__int64)(v1056), (__int64)(v1055));
        } while (v1064 == (unsigned char)0);
    }
    return;
}
}   // namespace f4m_140c46ac0

// @f4 0x140c46b50
// PipboyThrottleManager::Unregister   pipboythrottlemanager.cpp:37
namespace f4m_140c46b60 {
// src: PC_PDB_2019 0x140c46b60 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_memcpy_s;
void BSCRC32_GenerateCRC(uint8_t*, uint32_t, uint32_t);

void PipboyThrottleManager_Unregister(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    BSCRC32_GenerateCRC((uint8_t*)&h8, a2, 0);
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x28) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (*(uint64_t*)(self + 0x28) + ((((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * (uint64_t)8));
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1) == a2)) {
                    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t1 == *(uint64_t*)(self + 0x18))) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint64_t*)(self + 0x18);
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t1, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    }
                }
                v0 = v1;
                v1 = t0;
            } while ((v1 != *(uint64_t*)(self + 0x18)));
            t2 = *(uint64_t*)(self + 0x18);
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140c46b60
