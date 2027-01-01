#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13360
// finishLoadedObjecthkaLosslessCompressedAnimation   hkalosslessanimationreflection.cpp:93
namespace f4m_141e13370 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98d78;

void finishLoadedObjecthkaLosslessCompressedAnimation_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98d78;
    }
}
}   // namespace f4m_141e13370

// @f4 0x141e13380
// cleanupLoadedObjecthkaLosslessCompressedAnimation   hkalosslessanimationreflection.cpp:99
namespace f4m_141e13390 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaLosslessCompressedAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13390

// @f4 0x141e13390
// getVtablehkaLosslessCompressedAnimation   hkalosslessanimationreflection.cpp:103
namespace f4m_141e133a0 {
extern unsigned char DAT_142e98d78[];

void* getVtablehkaLosslessCompressedAnimation_f()
{
    return DAT_142e98d78;
}
}   // namespace f4m_141e133a0

// @f4 0x141e133a0
// hkArray<hkQuaternionf,hkContainerHeapAllocator>::hkArray<hkQuaternionf,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e133b0 {
struct Obj_141e133b0
{
    void* hkArray_ctor();
};

void* Obj_141e133b0::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e133b0

// @f4 0x141e133b0
// hkArrayBase<hkQuaternionf>::hkArrayBase<hkQuaternionf>   hkarray.h:291
namespace f4m_141e133c0 {
struct Obj_141e133c0
{
    void* hkArrayBase_ctor();
};

void* Obj_141e133c0::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e133c0

// @f4 0x141e133c0
// hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation   hkalosslessanimation.h:112
namespace f4m_141e133d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e98d78[];

Object* hkaLosslessCompressedAnimation_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e98d78;
    return apArg1;
}
}   // namespace f4m_141e133d0

// @f4 0x141e13680
// hkaLosslessCompressedAnimation::operator delete   hkalosslessanimation.h:19
namespace f4m_141e13690 {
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

void hkaLosslessCompressedAnimation_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13690

// @f4 0x141e136d0
// hkaLosslessCompressedAnimation::`scalar deleting destructor'
namespace f4m_141e136e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkaLosslessCompressedAnimation : public hkReferencedObject {
public:
    virtual ~hkaLosslessCompressedAnimation();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkaLosslessCompressedAnimation_scalar_deleting_destructor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkaLosslessCompressedAnimation (sizeof == 0xe0)
void* hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation_scalar_deleting_destructor(unsigned int flags) {
    this->hkaLosslessCompressedAnimation::~hkaLosslessCompressedAnimation();
    if (flags & 1)
        hkaLosslessCompressedAnimation::operator delete(this, sizeof(hkaLosslessCompressedAnimation));
    return this;
}
}   // namespace f4m_141e136e0

// @f4 0x142b141e0
// `dynamic initializer for 'hkaLosslessCompressedAnimationClass''   hkalosslessanimationreflection.cpp:83
namespace f4m_142b141f0 {
extern unsigned char hkaLosslessCompressedAnimationEnums[];
extern unsigned char hkaLosslessCompressedAnimationClass_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaLosslessCompressedAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaLosslessCompressedAnimationClass()
{
    hkClass_ctor(hkaLosslessCompressedAnimationClass_f, "hkaLosslessCompressedAnimation", hkaAnimationClass, 224, 0, 0, hkaLosslessCompressedAnimationEnums, 1, hkaLosslessCompressedAnimationClass_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b141f0

// @f4 0x142b14250
// `dynamic initializer for 'hkaLosslessCompressedAnimationTypeInfo''   hkalosslessanimationreflection.cpp:125
namespace f4m_142b14260 {
extern const void* hkaLosslessCompressedAnimationTypeInfo_f;
extern const void* DAT_146576f58;
extern void (*DAT_146576f60)();
extern void (*DAT_146576f68)();
extern void* DAT_146576f70;
extern unsigned __int64 DAT_146576f78;
extern char DAT_142e98e20[];
extern char DAT_142e98e40[];
void* getVtablehkaLosslessCompressedAnimation_f();
void finishLoadedObjecthkaLosslessCompressedAnimation_f();
void cleanupLoadedObjecthkaLosslessCompressedAnimation_f();

void init_hkaLosslessCompressedAnimationTypeInfo()
{
	void* pResult = getVtablehkaLosslessCompressedAnimation_f();
	hkaLosslessCompressedAnimationTypeInfo_f = DAT_142e98e20;
	DAT_146576f58 = DAT_142e98e40;
	DAT_146576f60 = finishLoadedObjecthkaLosslessCompressedAnimation_f;
	DAT_146576f68 = cleanupLoadedObjecthkaLosslessCompressedAnimation_f;
	DAT_146576f70 = pResult;
	DAT_146576f78 = 0xe0;
}
}   // namespace f4m_142b14260
