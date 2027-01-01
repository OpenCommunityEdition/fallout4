#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfbc00
// NiIntersector::NiIntersector   niintersector.cpp:24
namespace f4m_141bfbc10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
};

extern unsigned char DAT_142e1c1b8[];

Object* NiIntersector_ctor(Object* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    apArg1->m0 = DAT_142e1c1b8;
    (&apArg1->m24)[0] = 0x7f7fffff;
    apArg1->m28 = 0x7f7fffff;
    apArg1->m2c = 0x7f7fffff;
    apArg1->m30 = 0x7f7fffff;
    apArg1->m34 = 0x7f7fffff;
    apArg1->m38 = 0x7f7fffff;
    (&apArg1->m18)[0] = apArg5;
    apArg1->m10 = 1.0f / apArg3;
    apArg1->m8 = apArg2;
    apArg1->mc = apArg3;
    apArg1->m1c = 0;
    apArg1->m20 = 0x7f7fffff;
    apArg1->m14 = apArg4;
    return apArg1;
}
}   // namespace f4m_141bfbc10

// @f4 0x141bfbc80
// NiIntersector::~NiIntersector   niintersector.cpp:37
namespace f4m_141bfbc90 {
// The destructor of NiIntersector: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiIntersector {
public:
    virtual ~NiIntersector();
};

NiIntersector::~NiIntersector()
{
}
}   // namespace f4m_141bfbc90

// @f4 0x141bfbca0
// NiIntersector::Test   niintersector.cpp:43
namespace f4m_141bfbcb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void NiIntersector_Test(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_141bfbcb0

// @f4 0x141bfbf00
// NiIntersector::GetIntersectionType   niintersector.cpp:160
namespace f4m_141bfbf10 {
struct Object_141bfbf10
{
    uint8_t unk00[0x1C];
    uint32_t value; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t NiIntersector_GetIntersectionType(const Object_141bfbf10* object)
{
    return object->value;
}
}   // namespace f4m_141bfbf10

// @f4 0x141bfbf10
// NiIntersector::GetContactTime   niintersector.cpp:165
namespace f4m_141bfbf20 {
struct Self141bfbf20 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float NiIntersector_GetContactTime(Self141bfbf20* self)
{
    return self->value;
}
}   // namespace f4m_141bfbf20

// @f4 0x141bfbf20
// NiIntersector::GetContactPoint   niintersector.cpp:170
namespace f4m_141bfbf30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* NiIntersector_GetContactPoint(UnkObject* self) {
    return &self->unk24;
}
}   // namespace f4m_141bfbf30

// @f4 0x141bfbf30
// NiIntersector::GetContactNormal   niintersector.cpp:175
namespace f4m_141bfbf40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* NiIntersector_GetContactNormal(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141bfbf40

// @f4 0x141bfbf40
// NiIntersector::`scalar deleting destructor'
namespace f4m_141bfbf50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiIntersector@@)
class NiIntersector {
public:
    virtual ~NiIntersector() {}
};

// src: RTTI (slot 0 of NiIntersector's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiIntersector* object, unsigned int flags)
{
    object->NiIntersector::~NiIntersector();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bfbf50
