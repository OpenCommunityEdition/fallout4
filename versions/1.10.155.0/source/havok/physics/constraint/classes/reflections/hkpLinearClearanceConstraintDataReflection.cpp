#include "f4_common.h"


// @f4 0x141df2460
// finishLoadedObjecthkpLinearClearanceConstraintDataAtoms   hkplinearclearanceconstraintdatareflection.cpp:108
namespace f4m_141df2470 {
void hkpLinearClearanceConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpLinearClearanceConstraintDataAtoms_f(void* object)
{
    if (object != 0)
        hkpLinearClearanceConstraintData_Atoms_ctor(object);
}
}   // namespace f4m_141df2470

// @f4 0x141df2480
// cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms   hkplinearclearanceconstraintdatareflection.cpp:114
namespace f4m_141df2490 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2490

// @f4 0x141df2490
// finishLoadedObjecthkpLinearClearanceConstraintData   hkplinearclearanceconstraintdatareflection.cpp:162
namespace f4m_141df24a0 {
extern uint8_t DAT_142e7d028[];
extern void hkpConstraintData_ctor(void);
extern void hkpLinearClearanceConstraintData_Atoms_ctor(uint64_t, uint64_t);

void finishLoadedObjecthkpLinearClearanceConstraintData_f(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7d028);
    hkpLinearClearanceConstraintData_Atoms_ctor((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141df24a0

// @f4 0x141df24d0
// cleanupLoadedObjecthkpLinearClearanceConstraintData   hkplinearclearanceconstraintdatareflection.cpp:168
namespace f4m_141df24e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpLinearClearanceConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df24e0

// @f4 0x141df2520
// hkpLinearClearanceConstraintData::hkpLinearClearanceConstraintData   hkplinearclearanceconstraintdata.h:100
namespace f4m_141df2530 {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag141de8820 { int v; };

extern "C" {
void hkpConstraintData_ctor(void* self, Flag141de8820 flag);
void hkpLinearClearanceConstraintData_Atoms_ctor(void* self, Flag141de8820 flag);
extern char DAT_142e7d028[];
}

struct Obj141de8820 {
    char base[0x20];
    char atoms[1];
};

Obj141de8820* hkpLinearClearanceConstraintData_ctor(Obj141de8820* self, Flag141de8820 flag)
{
    hkpConstraintData_ctor(self, flag);
    *(void**)self = DAT_142e7d028;
    hkpLinearClearanceConstraintData_Atoms_ctor(self->atoms, flag);
    return self;
}
}   // namespace f4m_141df2530

// @f4 0x141df2580
// hkpLinearClearanceConstraintData::operator delete   hkplinearclearanceconstraintdata.h:93
namespace f4m_141df2590 {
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

void hkpLinearClearanceConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df2590

// @f4 0x141df25d0
// hkpLinearClearanceConstraintData::`scalar deleting destructor'
namespace f4m_141df25e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLinearClearanceConstraintData_dtor(void* self);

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

hkObj* target_141df25e0(hkObj* self, uint32_t flags) {
    hkpLinearClearanceConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df25e0

// @f4 0x142b08810
// `dynamic initializer for 'hkpLinearClearanceConstraintDataAtomsClass''   hkplinearclearanceconstraintdatareflection.cpp:98
namespace f4m_142b08820 {
extern unsigned char hkpLinearClearanceConstraintDataAtomsEnums[];
extern unsigned char hkpLinearClearanceConstraintData_AtomsClass_Members[];
extern unsigned char hkpLinearClearanceConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinearClearanceConstraintDataAtomsClass()
{
    hkClass_ctor(hkpLinearClearanceConstraintDataAtomsClass_f, "hkpLinearClearanceConstraintDataAtoms", 0, 288, 0, 0, hkpLinearClearanceConstraintDataAtomsEnums, 1, hkpLinearClearanceConstraintData_AtomsClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b08820

// @f4 0x142b08880
// `dynamic initializer for 'hkpLinearClearanceConstraintDataClass''   hkplinearclearanceconstraintdatareflection.cpp:152
namespace f4m_142b08890 {
struct HavokClass142b08890;
// The class, its parent class, enum and member tables.
extern HavokClass142b08890 hkpLinearClearanceConstraintDataClass_f;
extern HavokClass142b08890 hkpConstraintDataClass;
extern char hkpLinearClearanceConstraintDataEnums[];
extern char hkpLinearClearanceConstraintDataClass_Members[];
// hkClass constructor.
void hkClass_ctor(HavokClass142b08890* klass, const char* name, const HavokClass142b08890* parent, int32_t objectSize,
                   const void* interfaces, int32_t interfaceCount, const void* enums, int32_t enumCount,
                   const void* members, int32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// src: string "hkpLinearClearanceConstraintData" - static initializer of its hkClass.
void init_hkpLinearClearanceConstraintDataClass()
{
    hkClass_ctor(&hkpLinearClearanceConstraintDataClass_f, "hkpLinearClearanceConstraintData", &hkpConstraintDataClass, 0x140, NULL, 0,
                  hkpLinearClearanceConstraintDataEnums, 1, hkpLinearClearanceConstraintDataClass_Members, 1, NULL, NULL, 0, 0);
}
}   // namespace f4m_142b08890

// @f4 0x142b088f0
// `dynamic initializer for 'hkpLinearClearanceConstraintDataTypeInfo''   hkplinearclearanceconstraintdatareflection.cpp:194
namespace f4m_142b08900 {
extern const void* hkpLinearClearanceConstraintDataTypeInfo_f;
extern const void* DAT_14656f278;
extern void (*DAT_14656f280)();
extern void (*DAT_14656f288)();
extern void* DAT_14656f290;
extern unsigned __int64 DAT_14656f298;
extern char DAT_142e7d140[];
extern char DAT_142e7d168[];
void* getVtablehkpLinearClearanceConstraintData();
void finishLoadedObjecthkpLinearClearanceConstraintData_f();
void cleanupLoadedObjecthkpLinearClearanceConstraintData_f();

void init_hkpLinearClearanceConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpLinearClearanceConstraintData();
	hkpLinearClearanceConstraintDataTypeInfo_f = DAT_142e7d140;
	DAT_14656f278 = DAT_142e7d168;
	DAT_14656f280 = finishLoadedObjecthkpLinearClearanceConstraintData_f;
	DAT_14656f288 = cleanupLoadedObjecthkpLinearClearanceConstraintData_f;
	DAT_14656f290 = pResult;
	DAT_14656f298 = 0x140;
}
}   // namespace f4m_142b08900
