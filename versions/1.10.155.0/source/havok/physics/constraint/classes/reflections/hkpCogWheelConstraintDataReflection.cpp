#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1c20
// finishLoadedObjecthkpCogWheelConstraintDataAtoms   hkpcogwheelconstraintdatareflection.cpp:71
namespace f4m_141df1c30 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpCogWheelConstraintDataAtoms_f() {
}
}   // namespace f4m_141df1c30

// @f4 0x141df1c30
// cleanupLoadedObjecthkpCogWheelConstraintDataAtoms   hkpcogwheelconstraintdatareflection.cpp:77
namespace f4m_141df1c40 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpCogWheelConstraintDataAtoms_f() {
}
}   // namespace f4m_141df1c40

// @f4 0x141df1c40
// finishLoadedObjecthkpCogWheelConstraintData   hkpcogwheelconstraintdatareflection.cpp:125
namespace f4m_141df1c50 {
extern uint8_t DAT_142e7b718[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpCogWheelConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7b718);
  }
  return;
}
}   // namespace f4m_141df1c50

// @f4 0x141df1c70
// cleanupLoadedObjecthkpCogWheelConstraintData   hkpcogwheelconstraintdatareflection.cpp:131
namespace f4m_141df1c80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpCogWheelConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1c80

// @f4 0x141df1c80
// getVtablehkpCogWheelConstraintData   hkpcogwheelconstraintdatareflection.cpp:135
namespace f4m_141df1c90 {
// src: PC_PDB_2019 0x141df1c90

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
    hkpCogWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df1c90
const void* getVtablehkpCogWheelConstraintData_f()
{
    hkpCogWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df1c90

// @f4 0x141df1cd0
// hkpCogWheelConstraintData::hkpCogWheelConstraintData   hkpcogwheelconstraintdata.h:84
namespace f4m_141df1ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7b718[];
void hkpConstraintData_ctor(void*);

void* hkpCogWheelConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142e7b718;
    return apArg1;
}
}   // namespace f4m_141df1ce0

// @f4 0x141df1d30
// hkpCogWheelConstraintData::operator delete   hkpcogwheelconstraintdata.h:77
namespace f4m_141df1d40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkpCogWheelConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df1d40

// @f4 0x141df1d80
// hkpCogWheelConstraintData::`scalar deleting destructor'
namespace f4m_141df1d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141df1d90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df1d90

// @f4 0x142b07ec0
// `dynamic initializer for 'hkpCogWheelConstraintDataAtomsClass''   hkpcogwheelconstraintdatareflection.cpp:61
namespace f4m_142b07ed0 {
extern unsigned char hkpCogWheelConstraintData_AtomsClass_Members[];
extern unsigned char hkpCogWheelConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpCogWheelConstraintDataAtomsClass()
{
    hkClass_ctor(hkpCogWheelConstraintDataAtomsClass_f, "hkpCogWheelConstraintDataAtoms", 0, 160, 0, 0, 0, 0, hkpCogWheelConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b07ed0

// @f4 0x142b07f20
// `dynamic initializer for 'hkpCogWheelConstraintDataClass''   hkpcogwheelconstraintdatareflection.cpp:115
namespace f4m_142b07f30 {
extern unsigned char hkpCogWheelConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpCogWheelConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpCogWheelConstraintDataClass()
{
    hkClass_ctor(hkpCogWheelConstraintDataClass_f, "hkpCogWheelConstraintData", hkpConstraintDataClass, 192, 0, 0, 0, 0, hkpCogWheelConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b07f30

// @f4 0x142b07f90
// `dynamic initializer for 'hkpCogWheelConstraintDataTypeInfo''   hkpcogwheelconstraintdatareflection.cpp:157
namespace f4m_142b07fa0 {
extern const void* hkpCogWheelConstraintDataTypeInfo_f;
extern const void* DAT_14656ecb8;
extern void (*DAT_14656ecc0)();
extern void (*DAT_14656ecc8)();
extern void* DAT_14656ecd0;
extern unsigned __int64 DAT_14656ecd8;
extern char DAT_142e7b820[];
extern char DAT_142e7b840[];
void* getVtablehkpCogWheelConstraintData_f();
void finishLoadedObjecthkpCogWheelConstraintData_f();
void cleanupLoadedObjecthkpCogWheelConstraintData_f();

void init_hkpCogWheelConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpCogWheelConstraintData_f();
	hkpCogWheelConstraintDataTypeInfo_f = DAT_142e7b820;
	DAT_14656ecb8 = DAT_142e7b840;
	DAT_14656ecc0 = finishLoadedObjecthkpCogWheelConstraintData_f;
	DAT_14656ecc8 = cleanupLoadedObjecthkpCogWheelConstraintData_f;
	DAT_14656ecd0 = pResult;
	DAT_14656ecd8 = 0xc0;
}
}   // namespace f4m_142b07fa0
