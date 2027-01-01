#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e077d0
// cleanupLoadedObjecthknpVehicleDataWheelComponentParams   hknpvehicledatareflection.cpp:77
namespace f4m_141e077e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDataWheelComponentParams_f() {
}
}   // namespace f4m_141e077e0

// @f4 0x141e077e0
// finishLoadedObjecthknpVehicleData   hknpvehicledatareflection.cpp:164
namespace f4m_141e077f0 {
extern uint8_t DAT_142e89f08[];
extern uint8_t DAT_142e92d50[];

void finishLoadedObjecthknpVehicleData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e92d50);
    argument1[0x16] = reinterpret_cast<uint64_t>(DAT_142e89f08);
  }
  return;
}
}   // namespace f4m_141e077f0

// @f4 0x141e07810
// cleanupLoadedObjecthknpVehicleData   hknpvehicledatareflection.cpp:170
namespace f4m_141e07820 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07820

// @f4 0x141e07820
// getVtablehknpVehicleData   hknpvehicledatareflection.cpp:174
namespace f4m_141e07830 {
extern unsigned char DAT_142e92d50[];

void* getVtablehknpVehicleData_f()
{
    return DAT_142e92d50;
}
}   // namespace f4m_141e07830

// @f4 0x141e07890
// hknpVehicleData::hknpVehicleData   hknpvehicledata.h:82
namespace f4m_141e078a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa8];
    void* mb0; // +0xb0
};

extern unsigned char DAT_142e89f08[];
extern unsigned char DAT_142e92d50[];

Object* hknpVehicleData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92d50;
    apArg1->mb0 = DAT_142e89f08;
    return apArg1;
}
}   // namespace f4m_141e078a0

// @f4 0x141e07ab0
// hknpVehicleData::`scalar deleting destructor'
namespace f4m_141e07ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e07ac0(hkObj* self, uint32_t flags) {
    hknpVehicleData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07ac0

// @f4 0x142b11d50
// `dynamic initializer for 'hknpVehicleDataClass''   hknpvehicledatareflection.cpp:154
namespace f4m_142b11d60 {
extern unsigned char hknpVehicleDataClass_Members[];
extern unsigned char hknpVehicleData_Default[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hknpVehicleDataClass()
{
    hkClass_ctor(hknpVehicleDataClass_f, "hknpVehicleData", hkReferencedObjectClass_f, 432, 0, 0, 0, 0, hknpVehicleDataClass_Members, 19, hknpVehicleData_Default, 0, 0, 0);
}
}   // namespace f4m_142b11d60

// @f4 0x142b11dc0
// `dynamic initializer for 'hknpVehicleDataTypeInfo''   hknpvehicledatareflection.cpp:196
namespace f4m_142b11dd0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hknpVehicleDataTypeInfo_f;

void finishLoadedObjecthknpVehicleData_f(void* object, int finishing);
void cleanupLoadedObjecthknpVehicleData_f(void* object);
const void* getVtablehknpVehicleData_f();

// Start-up construction of the type description of hknpVehicleData.
// src: STRING "hknpVehicleData"
void init_hknpVehicleDataTypeInfo()
{
    const void* vtable = getVtablehknpVehicleData_f();
    hknpVehicleDataTypeInfo_f.m_typeName = "hknpVehicleData";
    hknpVehicleDataTypeInfo_f.m_scopedName = "!hknpVehicleData";
    hknpVehicleDataTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleData_f;
    hknpVehicleDataTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleData_f;
    hknpVehicleDataTypeInfo_f.m_vtable = vtable;
    hknpVehicleDataTypeInfo_f.m_size = 0x1B0;
}
}   // namespace f4m_142b11dd0

// @f4 0x142b11e20
// `dynamic initializer for 'hknpVehicleDataWheelComponentParamsClass''   hknpvehicledatareflection.cpp:67
namespace f4m_142b11e30 {
extern unsigned char hknpVehicleData_WheelComponentParamsClass_Members[];
extern unsigned char hknpVehicleDataWheelComponentParamsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDataWheelComponentParamsClass()
{
    hkClass_ctor(hknpVehicleDataWheelComponentParamsClass_f, "hknpVehicleDataWheelComponentParams", 0, 40, 0, 0, 0, 0, hknpVehicleData_WheelComponentParamsClass_Members, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142b11e30
