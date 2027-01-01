#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141743cd0
// hkbBehaviorGraph::updateSyncOnActiveNodesImplementation<1>   hkbbehaviorgraph.cpp:2192
namespace f4m_141743ce0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0;
};

struct Object2
{
    void* m0;
    int m8;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object5* m8;
    void* m10;
    uint8_t pad18[0x24];
    int8_t m3c;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(void*);
    uint8_t pad8[0x70];
    Object8* m78;
};

struct Object6
{
    uint8_t pad0[0x58];
    Object7* m58;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object8
{
    uint8_t pad0[0x80];
    void* m80;
    int m88;
    unsigned char m8c;
    uint8_t pad8d[0x13];
    unsigned int ma0;
    int ma4;
};

extern int hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(int);
void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);
void* hkbGeneratorSyncInfo_ctor(void*);

void hkbBehaviorGraph_updateSyncOnActiveNodesImplementation(Object* apArg1, Object4* apArg2)
{
    __int64 errorString;
    hkStringPtr_ctor(&errorString);
    int count = apArg1->me0->m8;
    int index = 0;
    if (count > 0)
    {
        do
        {
            Object3* node = (Object3*)((void**)apArg1->me0->m0)[index];
            if (((uint8_t)(((uint32_t)node->m3c) >> 1) & 1) != 0)
            {
                Object5* clone = node->m8;
                if (clone->vf13(apArg2->m0, &errorString) != 0)
                {
                    apArg2->m10 = node->m10;
                    clone->vf25(apArg2);
                }
                else
                {
                    if (clone->m78 == 0)
                    {
                        Object6* tls = (Object6*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
                        void* allocated = tls->m58->vf1(0xa8);
                        void* syncInfo = allocated;
                        if (allocated != 0)
                        {
                            syncInfo = hkbGeneratorSyncInfo_ctor(allocated);
                        }
                        else
                        {
                            syncInfo = 0;
                        }
                        clone->m78 = (Object8*)syncInfo;
                    }
                    Object8* syncInfo2 = clone->m78;
                    syncInfo2->m8c = 0;
                    syncInfo2->m80 = 0;
                    syncInfo2->m88 = 0x3f800000;
                    syncInfo2->ma4 = 0x3f800000;
                    syncInfo2->ma0 = 0xbf800000;
                }
            }
            index++;
        } while (index < count);
    }
    hkStringPtr_dtor(&errorString);
}
}   // namespace f4m_141743ce0

// @f4 0x141743e00
// hkbBehaviorGraph::updateSyncOnActiveNodesImplementation<0>   hkbbehaviorgraph.cpp:2192
namespace f4m_141743e10 {
uint8_t hkStringPtr_ctor(uint8_t *);
void hkStringPtr_dtor(uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

void hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_2(uint8_t *self,uint8_t *a1)
{
    int v1;
    int64_t v2;
    int64_t *v3;
    int64_t v4;
    uint64_t home_8;

    hkStringPtr_ctor((uint8_t *)(&home_8));
    v1 = *(int *)(*(int64_t *)(self + 0xe0) + 8);
    for (v4 = 0; v4 < v1; v4 = v4 + 1) {
        v2 = *(int64_t *)(**(int64_t **)(self + 0xe0) + v4 * 8);
        if (bit_1((uint32_t)(int)*(char *)(v2 + 0x3c))) {
            v3 = *(int64_t **)(v2 + 8);
            *(uint64_t *)(a1 + 0x10) = *(uint64_t *)(v2 + 0x10);
            (*(void (**)(int64_t *, uint8_t *))(*v3 + 200))(v3,a1);
        }
    }
    hkStringPtr_dtor((uint8_t *)(&home_8));
    return;
}
}   // namespace f4m_141743e10
