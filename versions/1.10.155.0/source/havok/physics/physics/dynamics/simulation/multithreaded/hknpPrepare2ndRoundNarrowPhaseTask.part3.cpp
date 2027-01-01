#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418fc900
// hknpPrepare2ndRoundNarrowPhaseTask::hknpPrepare2ndRoundNarrowPhaseTask   hknpprepare2ndroundnarrowphasetask.cpp:30
namespace f4m_1418fc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0xc];
    int m3c; // +0x3c
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142dd4758[];

Object* hknpPrepare2ndRoundNarrowPhaseTask_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dd4758;
    apArg1->m18 = apArg3;
    apArg1->m28 = 0;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m3c = 0;
    apArg1->m40 = 0;
    apArg1->m58 = 1;
    apArg1->m50 = apArg5;
    return apArg1;
}
}   // namespace f4m_1418fc910
