#include "f4_common.h"


// @f4 0x141df3140
// finishLoadedObjecthkpRotationalConstraintDataAtoms   hkprotationalconstraintdatareflection.cpp:71
namespace f4m_141df3150 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRotationalConstraintDataAtoms_f() {
}
}   // namespace f4m_141df3150

// @f4 0x141df3150
// cleanupLoadedObjecthkpRotationalConstraintDataAtoms   hkprotationalconstraintdatareflection.cpp:77
namespace f4m_141df3160 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRotationalConstraintDataAtoms_f() {
}
}   // namespace f4m_141df3160

// @f4 0x141df3160
// finishLoadedObjecthkpRotationalConstraintData   hkprotationalconstraintdatareflection.cpp:125
namespace f4m_141df3170 {
extern uint8_t DAT_142e7fea8[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRotationalConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7fea8);
  }
  return;
}
}   // namespace f4m_141df3170

// @f4 0x141df3190
// cleanupLoadedObjecthkpRotationalConstraintData   hkprotationalconstraintdatareflection.cpp:131
namespace f4m_141df31a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRotationalConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df31a0

// @f4 0x141df31a0
// getVtablehkpRotationalConstraintData   hkprotationalconstraintdatareflection.cpp:135
namespace f4m_141df31b0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpRotationalConstraintData : public hkpConstraintData
{
public:
    hkpRotationalConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x98];  // 0x08
};

void* getVtablehkpRotationalConstraintData_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRotationalConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141df31b0

// @f4 0x141df31e0
// hkpRotationalConstraintData::hkpRotationalConstraintData   hkprotationalconstraintdata.h:66
namespace f4m_141df31f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7fea8[];
void hkpConstraintData_ctor(void*);

void* hkpRotationalConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142e7fea8;
    return apArg1;
}
}   // namespace f4m_141df31f0

// @f4 0x141df3240
// hkpRotationalConstraintData::operator delete   hkprotationalconstraintdata.h:59
namespace f4m_141df3250 {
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

void hkpRotationalConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df3250

// @f4 0x141df3290
// hkpRotationalConstraintData::`scalar deleting destructor'
namespace f4m_141df32a0 {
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

hkObj* target_141df32a0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df32a0

// @f4 0x142b09460
// `dynamic initializer for 'hkpRotationalConstraintDataAtomsClass''   hkprotationalconstraintdatareflection.cpp:61
namespace f4m_142b09470 {
extern unsigned char hkpRotationalConstraintData_AtomsClass_Members[];
extern unsigned char hkpRotationalConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRotationalConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRotationalConstraintDataAtomsClass_f, "hkpRotationalConstraintDataAtoms", 0, 128, 0, 0, 0, 0, hkpRotationalConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09470

// @f4 0x142b094c0
// `dynamic initializer for 'hkpRotationalConstraintDataClass''   hkprotationalconstraintdatareflection.cpp:115
namespace f4m_142b094d0 {
extern unsigned char hkpRotationalConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpRotationalConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRotationalConstraintDataClass()
{
    hkClass_ctor(hkpRotationalConstraintDataClass_f, "hkpRotationalConstraintData", hkpConstraintDataClass, 160, 0, 0, 0, 0, hkpRotationalConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b094d0

// @f4 0x142b09530
// `dynamic initializer for 'hkpRotationalConstraintDataTypeInfo''   hkprotationalconstraintdatareflection.cpp:157
namespace f4m_142b09540 {
extern const void* hkpRotationalConstraintDataTypeInfo_f;
extern const void* DAT_14656fa78;
extern void (*DAT_14656fa80)();
extern void (*DAT_14656fa88)();
extern void* DAT_14656fa90;
extern unsigned __int64 DAT_14656fa98;
extern char DAT_142e7ffb8[];
extern char DAT_142e7ffd8[];
void* getVtablehkpRotationalConstraintData_f();
void finishLoadedObjecthkpRotationalConstraintData_f();
void cleanupLoadedObjecthkpRotationalConstraintData_f();

void init_hkpRotationalConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpRotationalConstraintData_f();
	hkpRotationalConstraintDataTypeInfo_f = DAT_142e7ffb8;
	DAT_14656fa78 = DAT_142e7ffd8;
	DAT_14656fa80 = finishLoadedObjecthkpRotationalConstraintData_f;
	DAT_14656fa88 = cleanupLoadedObjecthkpRotationalConstraintData_f;
	DAT_14656fa90 = pResult;
	DAT_14656fa98 = 0xa0;
}
}   // namespace f4m_142b09540
