#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5810
// finishLoadedObjecthkbModifierWrapper   hkbmodifierwrapperreflection.cpp:79
namespace f4m_141de5820 {
extern uint8_t DAT_142e591e8[];
extern void hkbNode_ctor(void);

void finishLoadedObjecthkbModifierWrapper_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbNode_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e591e8);
  }
  return;
}
}   // namespace f4m_141de5820

// @f4 0x141de5840
// cleanupLoadedObjecthkbModifierWrapper   hkbmodifierwrapperreflection.cpp:85
namespace f4m_141de5850 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierWrapper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5850

// @f4 0x141de5850
// getVtablehkbModifierWrapper   hkbmodifierwrapperreflection.cpp:89
namespace f4m_141de5860 {
// src: PC_PDB_2019 0x141de5860

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbModifierWrapper : public hkbNode
{
public:
    hkbModifierWrapper(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x50];
};

// src: PC_PDB_2019 0x141de5860
const void* getVtablehkbModifierWrapper_f()
{
    hkbModifierWrapper u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de5860

// @f4 0x141de5890
// hkbModifierWrapper::hkbModifierWrapper   hkbmodifierwrapper.h:58
namespace f4m_141de58a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e591e8[];
void hkbNode_ctor(void*);

void* hkbModifierWrapper_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1);
    apArg1->m0 = DAT_142e591e8;
    return apArg1;
}
}   // namespace f4m_141de58a0

// @f4 0x141de58c0
// hkRefPtr<hkbModifier>::~hkRefPtr<hkbModifier>   hkrefptr.inl:61
namespace f4m_141de58d0 {
// src: PC_PDB_2019 0x141de58d0

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A behavior modifier; only the inherited reference handling is used here.
class hkbModifier : public hkReferencedObject
{
};

// A counted pointer to a Havok object; releasing it drops one reference.
template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

template class hkRefPtr<hkbModifier>;
}   // namespace f4m_141de58d0

// @f4 0x141de5930
// hkbModifierWrapper::operator delete   hkbmodifierwrapper.h:21
namespace f4m_141de5940 {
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

void hkbModifierWrapper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de5940

// @f4 0x141de5980
// hkbModifierWrapper::`scalar deleting destructor'
namespace f4m_141de5990 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierWrapper_dtor(void* self);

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

hkObj* target_141de5990(hkObj* self, uint32_t flags) {
    hkbModifierWrapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de5990

// @f4 0x142afdfa0
// `dynamic initializer for 'hkbModifierWrapperClass''   hkbmodifierwrapperreflection.cpp:69
namespace f4m_142afdfb0 {
extern unsigned char hkbModifierWrapperClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbModifierWrapperClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierWrapperClass()
{
    hkClass_ctor(hkbModifierWrapperClass_f, "hkbModifierWrapper", hkbModifierClass, 96, 0, 0, 0, 0, hkbModifierWrapperClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdfb0

// @f4 0x142afe010
// `dynamic initializer for 'hkbModifierWrapperTypeInfo''   hkbmodifierwrapperreflection.cpp:111
namespace f4m_142afe020 {
void finishLoadedObjecthkbModifierWrapper_f(void* object);
void cleanupLoadedObjecthkbModifierWrapper_f(void* object);
void* getVtablehkbModifierWrapper_f();

struct TypeInfo_142afe020
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afe020 hkbModifierWrapperTypeInfo_f;

void init_hkbModifierWrapperTypeInfo()
{
    void* classInfo = getVtablehkbModifierWrapper_f();
    hkbModifierWrapperTypeInfo_f.name = "hkbModifierWrapper";
    hkbModifierWrapperTypeInfo_f.scopedName = "!hkbModifierWrapper";
    hkbModifierWrapperTypeInfo_f.finishLoaded = finishLoadedObjecthkbModifierWrapper_f;
    hkbModifierWrapperTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbModifierWrapper_f;
    hkbModifierWrapperTypeInfo_f.classInfo = classInfo;
    hkbModifierWrapperTypeInfo_f.size = 0x60;
}
}   // namespace f4m_142afe020
