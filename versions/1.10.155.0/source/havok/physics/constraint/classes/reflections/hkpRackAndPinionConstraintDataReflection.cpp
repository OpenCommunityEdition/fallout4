#include "f4_common.h"


// @f4 0x141df2da0
// finishLoadedObjecthkpRackAndPinionConstraintDataAtoms   hkprackandpinionconstraintdatareflection.cpp:84
namespace f4m_141df2db0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRackAndPinionConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2db0

// @f4 0x141df2db0
// cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms   hkprackandpinionconstraintdatareflection.cpp:90
namespace f4m_141df2dc0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2dc0

// @f4 0x141df2dc0
// finishLoadedObjecthkpRackAndPinionConstraintData   hkprackandpinionconstraintdatareflection.cpp:138
namespace f4m_141df2dd0 {
extern uint8_t DAT_142e7f7d8[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRackAndPinionConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7f7d8);
  }
  return;
}
}   // namespace f4m_141df2dd0

// @f4 0x141df2df0
// cleanupLoadedObjecthkpRackAndPinionConstraintData   hkprackandpinionconstraintdatareflection.cpp:144
namespace f4m_141df2e00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRackAndPinionConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2e00

// @f4 0x141df2e00
// getVtablehkpRackAndPinionConstraintData   hkprackandpinionconstraintdatareflection.cpp:148
namespace f4m_141df2e10 {
// src: PC_PDB_2019 0x141df2e10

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
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    hkpRackAndPinionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df2e10
const void* getVtablehkpRackAndPinionConstraintData_f()
{
    hkpRackAndPinionConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2e10

// @f4 0x141df2e50
// hkpRackAndPinionConstraintData::hkpRackAndPinionConstraintData   hkprackandpinionconstraintdata.h:92
namespace f4m_141df2e60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7f7d8[];
void hkpConstraintData_ctor(void*);

void* hkpRackAndPinionConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142e7f7d8;
    return apArg1;
}
}   // namespace f4m_141df2e60

// @f4 0x141df2eb0
// hkpRackAndPinionConstraintData::operator delete   hkprackandpinionconstraintdata.h:85
namespace f4m_141df2ec0 {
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

void hkpRackAndPinionConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df2ec0

// @f4 0x141df2f00
// hkpRackAndPinionConstraintData::`scalar deleting destructor'
namespace f4m_141df2f10 {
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

hkObj* target_141df2f10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df2f10

// @f4 0x142b09120
// `dynamic initializer for 'hkpRackAndPinionConstraintDataAtomsClass''   hkprackandpinionconstraintdatareflection.cpp:74
namespace f4m_142b09130 {
extern unsigned char hkpRackAndPinionConstraintData_AtomsClass_Members[];
extern unsigned char hkpRackAndPinionConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRackAndPinionConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRackAndPinionConstraintDataAtomsClass_f, "hkpRackAndPinionConstraintDataAtoms", 0, 160, 0, 0, 0, 0, hkpRackAndPinionConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09130

// @f4 0x142b09180
// `dynamic initializer for 'hkpRackAndPinionConstraintDataClass''   hkprackandpinionconstraintdatareflection.cpp:128
namespace f4m_142b09190 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkpRackAndPinionConstraintDataClass_f;
extern const hkClass hkpConstraintDataClass;
extern const hkClassEnum hkpRackAndPinionConstraintDataEnums;
extern const hkClassMember hkpRackAndPinionConstraintDataClass_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkpRackAndPinionConstraintDataClass()
{
    hkClass_ctor(&hkpRackAndPinionConstraintDataClass_f, "hkpRackAndPinionConstraintData", &hkpConstraintDataClass,
                  0xc0, 0, 0, &hkpRackAndPinionConstraintDataEnums, 1, &hkpRackAndPinionConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b09190

// @f4 0x142b091f0
// `dynamic initializer for 'hkpRackAndPinionConstraintDataTypeInfo''   hkprackandpinionconstraintdatareflection.cpp:170
namespace f4m_142b09200 {
extern const void* hkpRackAndPinionConstraintDataTypeInfo_f;
extern const void* DAT_14656f858;
extern void (*DAT_14656f860)();
extern void (*DAT_14656f868)();
extern void* DAT_14656f870;
extern unsigned __int64 DAT_14656f878;
extern char DAT_142e7f8e8[];
extern char DAT_142e7f908[];
void* getVtablehkpRackAndPinionConstraintData_f();
void finishLoadedObjecthkpRackAndPinionConstraintData_f();
void cleanupLoadedObjecthkpRackAndPinionConstraintData_f();

void init_hkpRackAndPinionConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpRackAndPinionConstraintData_f();
	hkpRackAndPinionConstraintDataTypeInfo_f = DAT_142e7f8e8;
	DAT_14656f858 = DAT_142e7f908;
	DAT_14656f860 = finishLoadedObjecthkpRackAndPinionConstraintData_f;
	DAT_14656f868 = cleanupLoadedObjecthkpRackAndPinionConstraintData_f;
	DAT_14656f870 = pResult;
	DAT_14656f878 = 0xc0;
}
}   // namespace f4m_142b09200
