#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1419ccea0
// finishLoadedObjecthkbSequenceStringData   hkbsequencestringdatareflection.cpp:70
namespace f4m_1419cceb0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142def528;

void finishLoadedObjecthkbSequenceStringData_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def528;
    }
}
}   // namespace f4m_1419cceb0

// @f4 0x1419ccec0
// cleanupLoadedObjecthkbSequenceStringData   hkbsequencestringdatareflection.cpp:76
namespace f4m_1419cced0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSequenceStringData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cced0

// @f4 0x1419cced0
// getVtablehkbSequenceStringData   hkbsequencestringdatareflection.cpp:80
namespace f4m_1419ccee0 {
extern unsigned char DAT_142def528[];

void* getVtablehkbSequenceStringData_f()
{
    return DAT_142def528;
}
}   // namespace f4m_1419ccee0

// @f4 0x1419ccee0
// hkbSequenceStringData::hkbSequenceStringData   hkbsequencestringdata.h:36
namespace f4m_1419ccef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def528[];

Object* hkbSequenceStringData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142def528;
    return apArg1;
}
}   // namespace f4m_1419ccef0

// @f4 0x1419ccef0
// hkbSequenceStringData::~hkbSequenceStringData
namespace f4m_1419ccf00 {
// src: PC_PDB_2019 0x1419ccf00

class __declspec(novtable) hkbSequenceStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;      // +0x10
    hkArray<hkStringPtr> m_variableNames;   // +0x20
    virtual ~hkbSequenceStringData() throw();
};

hkbSequenceStringData::~hkbSequenceStringData() throw()
{
}
}   // namespace f4m_1419ccf00

// @f4 0x1419cd000
// hkbSequenceStringData::operator delete   hkbsequencestringdata.h:23
namespace f4m_1419cd010 {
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

void hkbSequenceStringData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419cd010

// @f4 0x1419cd050
// hkbSequenceStringData::`scalar deleting destructor'
namespace f4m_1419cd060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSequenceStringData_dtor(void* self);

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

hkObj* target_1419cd060(hkObj* self, uint32_t flags) {
    hkbSequenceStringData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419cd060

// @f4 0x142ae6700
// `dynamic initializer for 'hkbSequenceStringDataClass''   hkbsequencestringdatareflection.cpp:60
namespace f4m_142ae6710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbSequenceStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbSequenceStringDataClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbSequenceStringDataClass()
{
    hkClass_ctor(hkbSequenceStringDataClass_f, "hkbSequenceStringData", hkReferencedObjectClass_f, 48,
                  0, 0, 0, 0, hkbSequenceStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6710

// @f4 0x142ae6770
// `dynamic initializer for 'hkbSequenceStringDataTypeInfo''   hkbsequencestringdatareflection.cpp:102
namespace f4m_142ae6780 {
extern const char* hkbSequenceStringDataTypeInfo_f;
extern const char* DAT_145b0a0e8;
extern void* DAT_145b0a0f0;
extern void* DAT_145b0a0f8;
extern void* DAT_145b0a100;
extern unsigned __int64 DAT_145b0a108;
void* getVtablehkbSequenceStringData_f();
void finishLoadedObjecthkbSequenceStringData_f(void* apObject);
void cleanupLoadedObjecthkbSequenceStringData_f(void* apObject);

void init_hkbSequenceStringDataTypeInfo()
{
	void* pType = getVtablehkbSequenceStringData_f();
	hkbSequenceStringDataTypeInfo_f = "hkbSequenceStringData";
	DAT_145b0a0e8 = "!hkbSequenceStringData";
	DAT_145b0a0f0 = finishLoadedObjecthkbSequenceStringData_f;
	DAT_145b0a0f8 = cleanupLoadedObjecthkbSequenceStringData_f;
	DAT_145b0a100 = pType;
	DAT_145b0a108 = 0x30;
}
}   // namespace f4m_142ae6780
