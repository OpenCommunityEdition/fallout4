#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9140
// finishLoadedObjecthkxSparselyAnimatedString   hkxsparselyanimatedstringreflection.cpp:71
namespace f4m_141ab9150 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e074c8;

void finishLoadedObjecthkxSparselyAnimatedString_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e074c8;
    }
}
}   // namespace f4m_141ab9150

// @f4 0x141ab9160
// cleanupLoadedObjecthkxSparselyAnimatedString   hkxsparselyanimatedstringreflection.cpp:77
namespace f4m_141ab9170 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedString_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9170

// @f4 0x141ab9170
// getVtablehkxSparselyAnimatedString   hkxsparselyanimatedstringreflection.cpp:81
namespace f4m_141ab9180 {
extern unsigned char DAT_142e074c8[];

void* getVtablehkxSparselyAnimatedString_f()
{
    return DAT_142e074c8;
}
}   // namespace f4m_141ab9180

// @f4 0x141ab9180
// hkxSparselyAnimatedString::hkxSparselyAnimatedString   hkxsparselyanimatedstring.h:26
namespace f4m_141ab9190 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e074c8[];

Object* hkxSparselyAnimatedString_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e074c8;
    return apArg1;
}
}   // namespace f4m_141ab9190

// @f4 0x141ab9270
// hkxSparselyAnimatedString::operator delete   hkxsparselyanimatedstring.h:22
namespace f4m_141ab9280 {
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

void hkxSparselyAnimatedString_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab9280

// @f4 0x141ab92c0
// hkxSparselyAnimatedString::`scalar deleting destructor'
namespace f4m_141ab92d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxSparselyAnimatedString_dtor(void* self);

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

hkObj* target_141ab92d0(hkObj* self, uint32_t flags) {
    hkxSparselyAnimatedString_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ab92d0

// @f4 0x142aeaa10
// `dynamic initializer for 'hkxSparselyAnimatedStringClass''   hkxsparselyanimatedstringreflection.cpp:61
namespace f4m_142aeaa20 {
extern unsigned char hkxSparselyAnimatedStringClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxSparselyAnimatedStringClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedStringClass()
{
    hkClass_ctor(hkxSparselyAnimatedStringClass_f, "hkxSparselyAnimatedString", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkxSparselyAnimatedStringClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aeaa20

// @f4 0x142aeaa80
// `dynamic initializer for 'hkxSparselyAnimatedStringTypeInfo''   hkxsparselyanimatedstringreflection.cpp:103
namespace f4m_142aeaa90 {
extern const char* hkxSparselyAnimatedStringTypeInfo_f;
extern const char* DAT_145b0cc18;
extern void* DAT_145b0cc20;
extern void* DAT_145b0cc28;
extern void* DAT_145b0cc30;
extern unsigned __int64 DAT_145b0cc38;
void* getVtablehkxSparselyAnimatedString_f();
void finishLoadedObjecthkxSparselyAnimatedString_f(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedString_f(void* apObject);

void init_hkxSparselyAnimatedStringTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedString_f();
	hkxSparselyAnimatedStringTypeInfo_f = "hkxSparselyAnimatedString";
	DAT_145b0cc18 = "!hkxSparselyAnimatedString";
	DAT_145b0cc20 = finishLoadedObjecthkxSparselyAnimatedString_f;
	DAT_145b0cc28 = cleanupLoadedObjecthkxSparselyAnimatedString_f;
	DAT_145b0cc30 = pType;
	DAT_145b0cc38 = 0x30;
}
}   // namespace f4m_142aeaa90
