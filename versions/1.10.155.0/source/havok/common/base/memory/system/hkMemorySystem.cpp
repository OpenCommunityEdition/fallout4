#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7e9f0
// hkMemorySystem::FrameInfo::FrameInfo   hkmemorysystem.cpp:14
namespace f4m_141a7ea00 {
unsigned int* hkMemorySystem_FrameInfo_ctor(unsigned int* destination, unsigned int value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141a7ea00

// @f4 0x141a7ea00
// hkMemorySystem::~hkMemorySystem   hkmemorysystem.cpp:35
namespace f4m_141a7ea10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e00988[];

void* hkMemorySystem_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e00988;
    return DAT_142e00988;
}
}   // namespace f4m_141a7ea10

// @f4 0x141a7ea20
// hkMemorySystem::setHeapSoftLimit   hkmemorysystem.cpp:84
namespace f4m_141a7ea30 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_setHeapSoftLimit(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7ea30

// @f4 0x141a7ea30
// hkMemorySystem::getHeapSoftLimit   hkmemorysystem.cpp:89
namespace f4m_141a7ea40 {
// src: PC_PDB_2019 0x141a7ea40  virtual int hkMemorySystem::getHeapSoftLimit() const
int hkMemorySystem_getHeapSoftLimit()
{
    return -1;
}
}   // namespace f4m_141a7ea40

// @f4 0x141a7ea40
// hkMemorySystem::solverCanAllocSingleBlock   hkmemorysystem.cpp:94
namespace f4m_141a7ea50 {
bool hkMemorySystem_solverCanAllocSingleBlock()
{
    return true;
}
}   // namespace f4m_141a7ea50

// @f4 0x141a7ea50
// hkMemorySystem::heapCanAllocTotal   hkmemorysystem.cpp:99
namespace f4m_141a7ea60 {
struct Obj_141a7ea60
{
    bool hkMemorySystem_heapCanAllocTotal();
};

bool Obj_141a7ea60::hkMemorySystem_heapCanAllocTotal()
{
    return true;
}
}   // namespace f4m_141a7ea60

// @f4 0x141a7ea60
// hkMemorySystem::garbageCollectThread   hkmemorysystem.cpp:70
namespace f4m_141a7ea70 {
// hkMemorySystem is the owning class (virtual function slot 12). Only the
// vtable pointer is needed here, so no fields are declared.
class hkMemorySystem {
public:
    virtual void garbageCollectShared();
};

// src: PC_PDB_2019 0x141a7ea70
void hkMemorySystem::garbageCollectShared()
{
}
}   // namespace f4m_141a7ea70

// @f4 0x141a7ea70
// hkMemorySystem::garbageCollectShared   hkmemorysystem.cpp:74
namespace f4m_141a7ea80 {
struct Obj_141a7ea80
{
    void hkMemorySystem_garbageCollectShared();
};

void Obj_141a7ea80::hkMemorySystem_garbageCollectShared()
{
}
}   // namespace f4m_141a7ea80

// @f4 0x141a7ea80
// hkMemorySystem::garbageCollect   hkmemorysystem.cpp:78
namespace f4m_141a7ea90 {
// addr: 0x141a7ea90
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct DispatchObject_141a7ea90
{
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0a() = 0;
    virtual void vf0b() = 0;
    virtual void first(void* value) = 0;
    virtual void second() = 0;
};

void hkMemorySystem_garbageCollect(DispatchObject_141a7ea90* self)
{
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    self->first(value);
    self->second();
}
}   // namespace f4m_141a7ea90

// @f4 0x141a7eac0
// hkMemorySystem::replaceInstance   hkmemorysystem.cpp:20
namespace f4m_141a7ead0 {
extern void* hkMemorySystem_s_instance;

void hkMemorySystem_replaceInstance(void* apArg1)
{
    hkMemorySystem_s_instance = apArg1;
}
}   // namespace f4m_141a7ead0

// @f4 0x141a7ead0
// hkMemorySystem::getInstance   hkmemorysystem.cpp:25
namespace f4m_141a7eae0 {
extern void* hkMemorySystem_s_instance;

void* hkMemorySystem_getInstance()
{
    return hkMemorySystem_s_instance;
}
}   // namespace f4m_141a7eae0

// @f4 0x141a7eae0
// hkMemorySystem::getInstancePtr   hkmemorysystem.cpp:30
namespace f4m_141a7eaf0 {
extern void* hkMemorySystem_s_instance;

void* hkMemorySystem_getInstancePtr()
{
    return hkMemorySystem_s_instance;
}
}   // namespace f4m_141a7eaf0

// @f4 0x141a7eaf0
// hkMemorySystem::operator delete   hkmemorysystem.h:33
namespace f4m_141a7eb00 {
struct Obj_141a7eb00
{
    void hkMemorySystem_op_delete();
};

void Obj_141a7eb00::hkMemorySystem_op_delete()
{
}
}   // namespace f4m_141a7eb00

// @f4 0x141a7eb00
// hkMemorySystem::`scalar deleting destructor'
namespace f4m_141a7eb10 {
void hkMemorySystem_dtor(void*);

void* hkMemorySystem_scalar_deleting_destructor(void* apArg1)
{
    hkMemorySystem_dtor(apArg1);
    return apArg1;
}
}   // namespace f4m_141a7eb10

// @f4 0x141a7eb20
// hkMemorySystem::advanceFrame   hkmemorysystem.h:142
namespace f4m_141a7eb30 {
void hkMemorySystem_advanceFrame()
{
}
}   // namespace f4m_141a7eb30

// @f4 0x141a7eb30
// hkMemorySystem::getAllocationCallStack   hkmemorysystem.h:156
namespace f4m_141a7eb40 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getAllocationCallStack(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7eb40

// @f4 0x141a7eb40
// hkMemorySystem::getDebugInterface   hkmemorysystem.h:147
namespace f4m_141a7eb50 {
// hkMemorySystem virtual function 16.
int hkMemorySystem_getDebugInterface()
{
    return 0;
}
}   // namespace f4m_141a7eb50

// @f4 0x141a7eb50
// hkMemorySystem::getMemorySnapshot   hkmemorysystem.h:150
namespace f4m_141a7eb60 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getMemorySnapshot(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7eb60

// @f4 0x141a7eb60
// hkMemorySystem::isOk   hkmemorysystem.h:168
namespace f4m_141a7eb70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkMemorySystem_isOk()
{
    return 1;
}
}   // namespace f4m_141a7eb70

// @f4 0x141a7eb70
// hkMemorySystem::setHeapScrubValues   hkmemorysystem.h:165
namespace f4m_141a7eb80 {
struct Obj_141a7eb80
{
    void hkMemorySystem_setHeapScrubValues();
};

void Obj_141a7eb80::hkMemorySystem_setHeapScrubValues()
{
}
}   // namespace f4m_141a7eb80
