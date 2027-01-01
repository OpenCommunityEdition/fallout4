#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfb90
// finishLoadedObjecthkbAttachmentSetup   hkbattachmentsetupreflection.cpp:214
namespace f4m_141ddfba0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e48b20;

void finishLoadedObjecthkbAttachmentSetup_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e48b20;
    }
}
}   // namespace f4m_141ddfba0

// @f4 0x141ddfbb0
// cleanupLoadedObjecthkbAttachmentSetup   hkbattachmentsetupreflection.cpp:220
namespace f4m_141ddfbc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAttachmentSetup_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfbc0

// @f4 0x141ddfbc0
// getVtablehkbAttachmentSetup   hkbattachmentsetupreflection.cpp:224
namespace f4m_141ddfbd0 {
extern unsigned char DAT_142e48b20[];

void* getVtablehkbAttachmentSetup_f()
{
    return DAT_142e48b20;
}
}   // namespace f4m_141ddfbd0

// @f4 0x141ddfbd0
// hkEnum<enum hkbAttachmentSetup::AttachmentType,signed char>::hkEnum<enum hkbAttachmentSetup::AttachmentType,signed char>   hkbasetypes.h:749
namespace f4m_141ddfbe0 {
// src: PC_PDB_2019 0x141ddfbe0  
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141ddfbe0

// @f4 0x141ddfbe0
// hkbAttachmentSetup::hkbAttachmentSetup   hkbattachmentsetup.h:105
namespace f4m_141ddfbf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e48b20[];

Object* hkbAttachmentSetup_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e48b20;
    return apArg1;
}
}   // namespace f4m_141ddfbf0

// @f4 0x141ddfbf0
// hkbAttachmentSetup::~hkbAttachmentSetup
namespace f4m_141ddfc00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbAttachmentSetup_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddfc00

// @f4 0x141ddfc00
// hkbAttachmentSetup::operator new   hkbattachmentsetup.h:22
namespace f4m_141ddfc10 {
// src: PC_PDB_2019 0x141ddfc10  static void* hkbAttachmentSetup::operator new(unsigned __int64, void* p)
void* hkbAttachmentSetup_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ddfc10

// @f4 0x141ddfc10
// hkbAttachmentSetup::operator delete   hkbattachmentsetup.h:22
namespace f4m_141ddfc20 {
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

void hkbAttachmentSetup_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddfc20

// @f4 0x141ddfc60
// hkbAttachmentSetup::`scalar deleting destructor'
namespace f4m_141ddfc70 {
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

hkObj* target_141ddfc70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddfc70

// @f4 0x142af99b0
// `dynamic initializer for 'hkbAttachmentSetupClass''   hkbattachmentsetupreflection.cpp:204
namespace f4m_142af99c0 {
extern unsigned char hkbAttachmentSetup_Default[];
extern unsigned char hkbAttachmentSetupEnums[];
extern unsigned char hkbAttachmentSetupClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbAttachmentSetupClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbAttachmentSetupClass()
{
    hkClass_ctor(hkbAttachmentSetupClass_f, "hkbAttachmentSetup", hkReferencedObjectClass_f, 48, 0, 0, hkbAttachmentSetupEnums, 1, hkbAttachmentSetupClass_Members_f, 8, hkbAttachmentSetup_Default, 0, 0, 2);
}
}   // namespace f4m_142af99c0

// @f4 0x142af9a30
// `dynamic initializer for 'hkbAttachmentSetupClass_Members''   hkbattachmentsetupreflection.cpp:163
namespace f4m_142af9a40 {
extern uint64_t hkbAttachmentSetupAttachmentTypeEnum;
extern uint64_t DAT_143856198;

void init_hkbAttachmentSetupClass_Members()
{
    DAT_143856198 = hkbAttachmentSetupAttachmentTypeEnum;
}
}   // namespace f4m_142af9a40

// @f4 0x142af9a40
// `dynamic initializer for 'hkbAttachmentSetupTypeInfo''   hkbattachmentsetupreflection.cpp:246
namespace f4m_142af9a50 {
extern const char* hkbAttachmentSetupTypeInfo_f;
extern const char* DAT_146565a68;
extern void* DAT_146565a70;
extern void* DAT_146565a78;
extern void* DAT_146565a80;
extern unsigned __int64 DAT_146565a88;
void* getVtablehkbAttachmentSetup_f();
void finishLoadedObjecthkbAttachmentSetup_f(void* apObject);
void cleanupLoadedObjecthkbAttachmentSetup_f(void* apObject);

void init_hkbAttachmentSetupTypeInfo()
{
	void* pType = getVtablehkbAttachmentSetup_f();
	hkbAttachmentSetupTypeInfo_f = "hkbAttachmentSetup";
	DAT_146565a68 = "!hkbAttachmentSetup";
	DAT_146565a70 = finishLoadedObjecthkbAttachmentSetup_f;
	DAT_146565a78 = cleanupLoadedObjecthkbAttachmentSetup_f;
	DAT_146565a80 = pType;
	DAT_146565a88 = 0x30;
}
}   // namespace f4m_142af9a50
