#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141f62a30
// BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifier.cpp:31
namespace f4m_141f62a40 {
struct Object;

struct Object
{
    void* __restrict m0;
    char pad8[40];
    __int64 m30;
    int8_t pad38[0x18];
    unsigned char m50;
    bool pad51[0x7u];
    int16_t m58;
    uint8_t pad5a[0x6];
    __m128 m60;
    __m128 m70;
    __m128 m80;
    void* m90;
};

extern __m128 DAT_142c66aa0;
extern __m128 DAT_142de1f50;
extern unsigned char DAT_142ea4198[];
void hkbNode_ctor(void*, int) throw();
void* BSComputeAddBoneAnimModifier_ctor(Object* __restrict apArg1)
{
    hkbNode_ctor(apArg1, 0x68);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea4198;
    apArg1->m58 = 0xffffu;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    (&apArg1->m70)[0] = DAT_142de1f50;
    (&apArg1->m80)[0] = DAT_142c66aa0;
    apArg1->m30 |= 1;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace f4m_141f62a40

// @f4 0x141f62aa0
// BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifier.cpp:39
namespace f4m_141f62ab0 {
// src: RTTI (??_7BSComputeAddBoneAnimModifier@@6B@ at DAT_142ea4198, the vtable installed here).
extern const void* const DAT_142ea4198;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_2(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSComputeAddBoneAnimModifier: the modifier with nothing of its own touched here.
struct ComputeAddBoneAnimModifier_141f62ab0 : HavokModifierBase
{
	ComputeAddBoneAnimModifier_141f62ab0* BSComputeAddBoneAnimModifier_ctor_2(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
ComputeAddBoneAnimModifier_141f62ab0* ComputeAddBoneAnimModifier_141f62ab0::BSComputeAddBoneAnimModifier_ctor_2(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 1;
	m_vtable = &DAT_142ea4198;
	if (a_flag.m_finishing)
		m_type = 0x68;
	return this;
}
}   // namespace f4m_141f62ab0

// @f4 0x141f62ae0
// BSComputeAddBoneAnimModifier::isValid   bscomputeaddboneanimmodifier.cpp:106
namespace f4m_141f62af0 {
class BSComputeAddBoneAnimModifier;

void hkStringPtr_printf(void* report, const char* message);

// src: RTTI (slot 13 of BSComputeAddBoneAnimModifier's vtable); the function's name is not known. Validates the
// modifier: without a bone index (+0x58 is -1) it reports the problem and answers false.
bool BSComputeAddBoneAnimModifier_isValid(BSComputeAddBoneAnimModifier* object, void* unused, void* report)
{
    if (*reinterpret_cast<int16_t*>(reinterpret_cast<char*>(object) + 0x58) == -1) {
        hkStringPtr_printf(report, "The BSComputeAddBoneAnimModifier requires that targeted bone has a valid index.");
        return false;
    }
    return true;
}
}   // namespace f4m_141f62af0

// @f4 0x141f62b10
// BSComputeAddBoneAnimModifier::cloneNode   bscomputeaddboneanimmodifier.cpp:65
namespace f4m_141f62b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSComputeAddBoneAnimModifier_ctor_3(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f62b20(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? BSComputeAddBoneAnimModifier_ctor_3(mem, arg) : 0;
}
}   // namespace f4m_141f62b20

// @f4 0x141f631b0
// BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifier.cpp:57
namespace f4m_141f631c0 {
// Copy constructor of the behaviour-graph modifier that stores a bone index and
// copies the local-space pose outputs.  // src: PDB 1.10.155

// Havok behaviour-graph node hierarchy.  // src: PDB 1.10.155
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;

    hkVector4f &operator=(const hkVector4f &v)
    {
        m_quad = v.m_quad;
        return *this;
    }
};

struct __declspec(align(8)) hkbBindable
{
    void *__vftable;
    unsigned int m_memSizeAndRefCount;
    int m_pad0c;
    void *m_variableBindingSet;
    void *m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacityAndFlags;
    char m_areBindablesCached;
    char m_hasEnableChanged;
    char m_pad2a[6];
};

struct __declspec(align(8)) hkbNode : hkbBindable
{
    unsigned __int64 m_userData;
    const char *m_name;
    unsigned __int16 m_id;
    char m_cloneState;
    unsigned char m_type;
    char m_pad44[4];
    void *m_nodeInfo;
};

struct __declspec(align(8)) hkbModifier : hkbNode
{
    char m_enable;
    char m_padModifier[3];
    int m_pad54;
};

struct __declspec(align(16)) BSComputeAddBoneAnimModifier : hkbModifier
{
    __int16 m_boneIndex;
    char m_pad5a[6];
    hkVector4f m_translationLSOut;
    hkVector4f m_rotationLSOut;
    hkVector4f m_scaleLSOut;
    char *m_pSkeletonMemory;

    BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &mod);
};

extern "C" const unsigned char DAT_142def588[];
extern "C" const unsigned char DAT_142ea4198[];
extern void hkbNode_ctor_3(void *self, const void *mod);

BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &mod)
{
    hkbNode_ctor_3(this, &mod);
    this->__vftable = (void *)DAT_142def588;
    this->m_enable = mod.m_enable;
    this->__vftable = (void *)DAT_142ea4198;
    this->m_boneIndex = mod.m_boneIndex;
    this->m_translationLSOut = mod.m_translationLSOut;
    this->m_rotationLSOut = mod.m_rotationLSOut;
    this->m_scaleLSOut = mod.m_scaleLSOut;
    this->m_userData |= 1;
    this->m_pSkeletonMemory = nullptr;
}
}   // namespace f4m_141f631c0

// @f4 0x141f63240
// BSComputeAddBoneAnimModifier::operator new   bscomputeaddboneanimmodifier.h:26
namespace f4m_141f63250 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSComputeAddBoneAnimModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f63250

// @f4 0x141f63270
// BSComputeAddBoneAnimModifier::operator delete   bscomputeaddboneanimmodifier.h:26
namespace f4m_141f63280 {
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
void BSComputeAddBoneAnimModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f63280

// @f4 0x141f632c0
// BSComputeAddBoneAnimModifier::`scalar deleting destructor'
namespace f4m_141f632d0 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSComputeAddBoneAnimModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSComputeAddBoneAnimModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f632d0
