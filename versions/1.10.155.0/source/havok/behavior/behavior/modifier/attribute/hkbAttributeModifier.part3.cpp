#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ecbee0
// hkbAttributeModifier::hkbAttributeModifier   hkbattributemodifier.cpp:24
namespace f4m_141ecbef0 {
// src: PC_PDB_2019 0x141ecbef0

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkArrayBase
{
public:
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    void* m_unk10;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_nodeType;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    unsigned char m_unk44[0x14];
};

class hkbAttributeModifier : public hkbModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag flag);

    hkArrayBase m_assignments;
};

hkbAttributeModifier::hkbAttributeModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x41;
}
}   // namespace f4m_141ecbef0

// @f4 0x141ecc020
// hkbAttributeModifier::~hkbAttributeModifier
namespace f4m_141ecc030 {
struct hkContainerHeapAllocator
{
    virtual void firstSlot();
    virtual void secondSlot();
    virtual void thirdSlot();
    virtual void fourthSlot();
    virtual void bufFree(void* apData, int aByteCount);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

inline hkContainerHeapAllocator& GetAllocator_141ecc030() { return hkContainerHeapAllocator_s_alloc; }

struct Object_141ecc030
{
    char pad00[0x58];
    void* m_data;               // 0x58
    int m_size;                 // 0x60
    int m_capacityAndFlags;     // 0x64
};

void hkbNode_dtor(Object_141ecc030* self);

void hkbAttributeModifier_dtor(Object_141ecc030* self)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        GetAllocator_141ecc030().bufFree(self->m_data, 8 * (self->m_capacityAndFlags & 0x3fffffff));
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    hkbNode_dtor(self);
}
}   // namespace f4m_141ecc030
