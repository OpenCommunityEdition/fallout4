#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141ef2d60
// hkbScriptGenerator::getChildren   hkbscriptgenerator.cpp:65
namespace f4m_141ef2d70 {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141ef2d70 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141ef2d70() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141ef2d70(ChildInfo_141ef2d70* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141ef2d70();
    }
}

struct ChildInfoArray_141ef2d70 {
    ChildInfo_141ef2d70* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo_141ef2d70));
        }
        construct_141ef2d70(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141ef2d70 {
    ChildInfoArray_141ef2d70* m_childInfos;
};

struct Node_141ef2d70 {
    uint8_t pad00[0x88];
    void* m_child;

    void getChildren(int flags, ChildrenInfo_141ef2d70& childrenInfo);
};

// Populates the child info list with the node's single child generator.
// src: PC_PDB_2019 0x141ef2d70
void Node_141ef2d70::getChildren(int flags, ChildrenInfo_141ef2d70& childrenInfo) {
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace f4m_141ef2d70

// @f4 0x141ef2ee0
// hkbScriptGenerator::updateSync   hkbscriptgenerator.cpp:97
namespace f4m_141ef2ef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x78];
    Object7* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object4
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58; // +0x58
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
Object4* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkbScriptGenerator_updateSync(Object3* apArg1, Object* apArg2)
{
    void* value = apArg2->m8;
    if (apArg2->m8 == 0)
    {
        value = apArg2->m0->m80;
    }
    Object4* result = (Object4*)(hkbBehaviorGraph_getNodeClone(value, apArg1->m88));
    void* value8 = result->m78;
    if (apArg1->m78 == 0)
    {
        void* value3 = result->m78;
        Object5* result2 = (Object5*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result3 = result2->m58->vf1(0xa8);
        void* value7 = result3;
        if (result3 != 0)
        {
            void* result4 = hkbGeneratorSyncInfo_ctor(result3);
            value7 = result4;
        }
        apArg1->m78 = (Object7*)value7;
        value8 = value3;
    }
    Object7* value9 = apArg1->m78;
    hkString_memCpy(apArg1->m78, value8, 0xa8);
    value9->m8e = 0;
}
}   // namespace f4m_141ef2ef0
