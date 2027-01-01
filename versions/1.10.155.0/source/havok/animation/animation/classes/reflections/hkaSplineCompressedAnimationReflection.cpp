#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf390
// cleanupLoadedObjecthkaSplineCompressedAnimationTrackCompressionParams   hkasplinecompressedanimationreflection.cpp:107
namespace f4m_141ddf3a0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkaSplineCompressedAnimationTrackCompressionParams_f()
{
}
}   // namespace f4m_141ddf3a0

// @f4 0x141ddf3a0
// cleanupLoadedObjecthkaSplineCompressedAnimationAnimationCompressionParams   hkasplinecompressedanimationreflection.cpp:154
namespace f4m_141ddf3b0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkaSplineCompressedAnimationAnimationCompressionParams_f()
{
}
}   // namespace f4m_141ddf3b0

// @f4 0x141ddf3b0
// finishLoadedObjecthkaSplineCompressedAnimation   hkasplinecompressedanimationreflection.cpp:214
namespace f4m_141ddf3c0 {
extern void* DAT_142e46528[]; // ??_7hkaSplineCompressedAnimation@@6B@

// src: RTTI (hkaSplineCompressedAnimation, finished in place after loading)
struct hkaSplineCompressedAnimation_141ddf3c0
{
    void** vtable;
};

void hkaSplineCompressedAnimation_handleEndian(hkaSplineCompressedAnimation_141ddf3c0* animation, int32_t flag); // finishes the base

void finishLoadedObjecthkaSplineCompressedAnimation_f(hkaSplineCompressedAnimation_141ddf3c0* animation, int32_t flag)
{
    if (animation)
    {
        animation->vtable = DAT_142e46528;
        if (flag)
            hkaSplineCompressedAnimation_handleEndian(animation, flag);
    }
}
}   // namespace f4m_141ddf3c0

// @f4 0x141ddf3d0
// cleanupLoadedObjecthkaSplineCompressedAnimation   hkasplinecompressedanimationreflection.cpp:220
namespace f4m_141ddf3e0 {
struct Object_141ddf3e0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkaSplineCompressedAnimation_f();
};

// Calls virtual function 0 with 0.
void Object_141ddf3e0::cleanupLoadedObjecthkaSplineCompressedAnimation_f()
{
    Call(0);
}
}   // namespace f4m_141ddf3e0

// @f4 0x141ddf3e0
// getVtablehkaSplineCompressedAnimation   hkasplinecompressedanimationreflection.cpp:224
namespace f4m_141ddf3f0 {
// src: reasoned name

extern unsigned char DAT_142e46528[];

void* getVtablehkaSplineCompressedAnimation_f()
{
    return DAT_142e46528;
}
}   // namespace f4m_141ddf3f0

// @f4 0x141ddf3f0
// hkArray<hkaAnnotationTrack,hkContainerHeapAllocator>::hkArray<hkaAnnotationTrack,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141ddf400 {
void* hkArray_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141ddf400

// @f4 0x141ddf400
// hkArrayBase<hkaAnnotationTrack>::hkArrayBase<hkaAnnotationTrack>   hkarray.h:291
namespace f4m_141ddf410 {
struct ObjectView
{
    ObjectView* hkArrayBase_ctor();
};

ObjectView* ObjectView::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141ddf410

// @f4 0x141ddf410
// hkRefPtr<hkaAnimatedReferenceFrame const >::hkRefPtr<hkaAnimatedReferenceFrame const >   hkrefptr.inl:15
namespace f4m_141ddf420 {
void* hkRefPtr_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141ddf420

// @f4 0x141ddf420
// hkaAnimation::hkaAnimation   hkaanimation.h:251
namespace f4m_141ddf430 {
struct DispatchObject141ddf430 { const void* dispatch; };
extern const char DAT_142de4248[];

DispatchObject141ddf430* hkaAnimation_ctor(DispatchObject141ddf430* self)
{
    self->dispatch = DAT_142de4248;
    return self;
}
}   // namespace f4m_141ddf430

// @f4 0x141ddf430
// hkaSplineCompressedAnimation::hkaSplineCompressedAnimation   hkasplinecompressedanimation.h:190
namespace f4m_141ddf440 {
uint64_t hkaSplineCompressedAnimation_handleEndian();

extern unsigned char DAT_142e46528[];

uint64_t hkaSplineCompressedAnimation_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e46528);
    if (static_cast<uint32_t>(arg2) == 0) {
        return arg1;
    }
    hkaSplineCompressedAnimation_handleEndian();
    return arg1;
}
}   // namespace f4m_141ddf440

// @f4 0x141ddf470
// hkaSplineCompressedAnimation::operator delete   hkasplinecompressedanimation.h:28
namespace f4m_141ddf480 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaSplineCompressedAnimation_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddf480

// @f4 0x141ddf4c0
// hkaSplineCompressedAnimation::`scalar deleting destructor'
namespace f4m_141ddf4d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSplineCompressedAnimation_dtor(void* self);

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

hkObj* target_141ddf4d0(hkObj* self, uint32_t flags) {
    hkaSplineCompressedAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddf4d0

// @f4 0x142af9370
// `dynamic initializer for 'hkaSplineCompressedAnimationAnimationCompressionParamsClass''   hkasplinecompressedanimationreflection.cpp:144
namespace f4m_142af9380 {
extern unsigned char hkaSplineCompressedAnimation_AnimationCompressionParamsClass_Members[];
extern unsigned char hkaSplineCompressedAnimationAnimationCompressionParamsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaSplineCompressedAnimationAnimationCompressionParamsClass()
{
    hkClass_ctor(hkaSplineCompressedAnimationAnimationCompressionParamsClass_f, "hkaSplineCompressedAnimationAnimationCompressionParams", 0, 4, 0, 0, 0, 0, hkaSplineCompressedAnimation_AnimationCompressionParamsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142af9380

// @f4 0x142af93d0
// `dynamic initializer for 'hkaSplineCompressedAnimationClass''   hkasplinecompressedanimationreflection.cpp:204
namespace f4m_142af93e0 {
extern char hkaSplineCompressedAnimationClass_f;
extern char hkaSplineCompressedAnimation_Members;
extern char hkaAnimationClass;

extern void hkClass_ctor(
    void*, const char*, void*, int,
    uint64_t, uint32_t, uint64_t, uint32_t,
    void*, uint32_t, uint64_t, uint64_t,
    uint32_t, uint32_t);

void init_hkaSplineCompressedAnimationClass()
{
    hkClass_ctor(
        &hkaSplineCompressedAnimationClass_f,
        "hkaSplineCompressedAnimation",
        &hkaAnimationClass,
        0xb0,
        0,
        0,
        0,
        0,
        &hkaSplineCompressedAnimation_Members,
        0xd,
        0,
        0,
        0,
        0);
}
}   // namespace f4m_142af93e0

// @f4 0x142af9440
// `dynamic initializer for 'hkaSplineCompressedAnimationTrackCompressionParamsClass''   hkasplinecompressedanimationreflection.cpp:97
namespace f4m_142af9450 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hkaSplineCompressedAnimationTrackCompressionParamsClass_f;
extern const HkClassEnum hkaSplineCompressedAnimationTrackCompressionParamsEnums[];
extern const HkClassMember hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_f[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkaSplineCompressedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(&hkaSplineCompressedAnimationTrackCompressionParamsClass_f, "hkaSplineCompressedAnimationTrackCompressionParams", 0, 0x1c,
                  0, 0, hkaSplineCompressedAnimationTrackCompressionParamsEnums, 2, hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_f, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142af9450

// @f4 0x142af94b0
// `dynamic initializer for 'hkaSplineCompressedAnimationTypeInfo''   hkasplinecompressedanimationreflection.cpp:246
namespace f4m_142af94c0 {
extern const char* hkaSplineCompressedAnimationTypeInfo_f;
extern const char* DAT_1465656d8;
extern void* DAT_1465656e0;
extern void* DAT_1465656e8;
extern void* DAT_1465656f0;
extern unsigned __int64 DAT_1465656f8;
void* getVtablehkaSplineCompressedAnimation_f();
void finishLoadedObjecthkaSplineCompressedAnimation_f(void* apObject);
void cleanupLoadedObjecthkaSplineCompressedAnimation_f(void* apObject);

void init_hkaSplineCompressedAnimationTypeInfo()
{
	void* pType = getVtablehkaSplineCompressedAnimation_f();
	hkaSplineCompressedAnimationTypeInfo_f = "hkaSplineCompressedAnimation";
	DAT_1465656d8 = "!hkaSplineCompressedAnimation";
	DAT_1465656e0 = finishLoadedObjecthkaSplineCompressedAnimation_f;
	DAT_1465656e8 = cleanupLoadedObjecthkaSplineCompressedAnimation_f;
	DAT_1465656f0 = pType;
	DAT_1465656f8 = 0xb0;
}
}   // namespace f4m_142af94c0

// @f4 0x142af9510
// `dynamic initializer for 'hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members''   hkasplinecompressedanimationreflection.cpp:78
namespace f4m_142af9520 {
extern void* hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
extern void* hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
extern void* DAT_143855ce0;
extern void* DAT_143855d08;
extern void* DAT_143855d30;
extern void* DAT_143855d58;

void* init_hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members()
{
    DAT_143855ce0 = hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
    DAT_143855d08 = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    DAT_143855d30 = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    DAT_143855d58 = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    return hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
}
}   // namespace f4m_142af9520
