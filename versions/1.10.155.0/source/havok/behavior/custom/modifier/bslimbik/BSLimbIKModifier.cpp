#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f6a8c0
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_141f6a8d0 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_f;
extern __m128 coeff4_f;
extern __m128 coeff3_f;
extern __m128 coeff2_f;
extern __m128 coeff1_f;
extern __m128 coeff0_f;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 hkMath_quadAsin(const __m128* input) {
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_f);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_f, z);
    zz = _mm_add_ps(coeff3_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace f4m_141f6a8d0

// @f4 0x141f6a9c0
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_141f6a9d0 {
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_f;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_f;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_f;
extern const __m128 coeff2_f;
extern const __m128 coeff1_f;
extern const __m128 coeff0_f;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_f);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_f, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_f), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141f6a9d0

// @f4 0x141f6aae0
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_141f6aaf0 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it hkMath_acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 hkMath_acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_f);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_f);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // hkMath_acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141f6aaf0

// @f4 0x141f6ac00
// BSLimbIKModifier::BSLimbIKModifier   bslimbikmodifier.cpp:46
namespace f4m_141f6ac10 {
enum hkbNodeType
{
    HKB_NODE_TYPE_BS_LIMB_IK_MODIFIER_141f6ac10 = 0x73
};

// src: PC_PDB_2019 0x1418bb520
class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);  // src: PC_PDB_2019 0x1418bb520
    virtual ~hkbNode();  // src: PC_PDB_2019 0x14171ccb0

    char pad08[0x50 - 0x08];
};

// src: RTTI
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}  // src: PC_PDB_2019 0x1419ce3b0
    virtual ~hkbModifier();

    hkBool m_enable;
};

// src: RTTI
class BSLimbIKModifier : public hkbModifier
{
public:
    BSLimbIKModifier();
    virtual ~BSLimbIKModifier();

    float m_limitAngleDegrees;
    float m_currentAngle;
    short m_startBoneIndex;
    short m_endBoneIndex;
    float m_gain;
    float m_boneRadius;
    float m_castOffset;
    float m_timeStep;
    char* m_pSkeletonMemory;
};

// src: PC_PDB_2019 0x141f6ac10
BSLimbIKModifier::BSLimbIKModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_LIMB_IK_MODIFIER_141f6ac10)
{
    m_limitAngleDegrees = 90.0f;
    m_currentAngle = 0.0f;
    m_startBoneIndex = -1;
    m_endBoneIndex = -1;
    m_gain = 0.5f;
    m_boneRadius = 0.8f;
    m_castOffset = 3.0f;
    m_timeStep = 0.0f;
    m_pSkeletonMemory = 0;
}
}   // namespace f4m_141f6ac10

// @f4 0x141f6ac60
// BSLimbIKModifier::BSLimbIKModifier   bslimbikmodifier.cpp:54
namespace f4m_141f6ac70 {
// The modifier's virtual table.  src: reasoned name
extern "C" char DAT_142ea54d8[];

// Initialises the base modifier.  src: reasoned name
extern "C" void hkbNode_ctor(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x3b];
    unsigned char m_b43;     // 0x43
    char pad044[0x34];
    void* m_p78;             // 0x78
};

// Initialises the limb IK modifier.
// src: reasoned name
Self* BSLimbIKModifier_ctor(Self* self, IntRef a2)
{
    hkbNode_ctor(self, a2.m_value);
    self->m_pVtbl = DAT_142ea54d8;
    self->m_p78 = NULL;
    if (a2.m_value != 0)
        self->m_b43 = 0x73;
    return self;
}
}   // namespace f4m_141f6ac70

// @f4 0x141f6aca0
// BSLimbIKModifier::activate   bslimbikmodifier.cpp:80
namespace f4m_141f6acb0 {
struct Obj {
    char m_pad_0x0[0x5c];
    int m_value;
};

void BSLimbIKModifier_activate(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141f6acb0

// @f4 0x141f6acb0
// BSLimbIKModifier::deactivate   bslimbikmodifier.cpp:87
namespace f4m_141f6acc0 {
struct Obj {
    char m_pad_0x0[0x70];
    int m_value;
};

void BSLimbIKModifier_deactivate(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141f6acc0

// @f4 0x141f6acc0
// BSLimbIKModifier::isValid   bslimbikmodifier.cpp:323
namespace f4m_141f6acd0 {
class BSLimbIKModifier;

void hkStringPtr_printf(void* report, const char* message);

// src: RTTI (slot 13 of BSLimbIKModifier's vtable); the function's name is not known. Validates the modifier: reports
// a start bone (+0x60) or end bone (+0x62) without a valid index and answers false; true when both are set.
bool BSLimbIKModifier_isValid(BSLimbIKModifier* object, void* unused, void* report)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    if (*reinterpret_cast<const int16_t*>(bytes + 0x60) == -1) {
        hkStringPtr_printf(report, "The BSLimbIKModifier requires that the start bone has a valid index.");
        return false;
    }
    if (*reinterpret_cast<const int16_t*>(bytes + 0x62) == -1) {
        hkStringPtr_printf(report, "The BSLimbIKModifier requires that the end bone has a valid index.");
        return false;
    }
    return true;
}
}   // namespace f4m_141f6acd0

// @f4 0x141f6ad10
// BSLimbIKModifier::cloneNode   bslimbikmodifier.cpp:97
namespace f4m_141f6ad20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSLimbIKModifier_ctor_2(void* mem, void* arg);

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
void* AllocAndConstruct_141f6ad20(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x80);
    return mem ? BSLimbIKModifier_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f6ad20

// @f4 0x141f6ad60
// BSLimbIKModifier::update   bslimbikmodifier.cpp:105
namespace f4m_141f6ad70 {
struct Record_141f6ad70
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    float value;
};
void BSLimbIKModifier_update(Record_141f6ad70* record, unsigned int context, float value)
{
    record->value = value;
}
}   // namespace f4m_141f6ad70

// @f4 0x141f6bf00
// BSLimbIKModifier::BSLimbIKModifier   bslimbikmodifier.cpp:74
namespace f4m_141f6bf10 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned short u60;
	unsigned short u62;
	unsigned int u64;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	char pad74[0x4];
	unsigned __int64 u78;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned short u60;
	unsigned short u62;
	unsigned int u64;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
};

extern void* DAT_142def588[];
extern void* DAT_142ea54d8[];
void hkbNode_ctor_2();

Object* BSLimbIKModifier_ctor_2(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_2();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea54d8;
	apThis->u58 = apArg1->u58;
	apThis->u5c = apArg1->u5c;
	apThis->u60 = (unsigned short)apArg1->u60;
	apThis->u62 = (unsigned short)apArg1->u62;
	apThis->u64 = apArg1->u64;
	apThis->u68 = apArg1->u68;
	apThis->u6c = apArg1->u6c;
	apThis->u70 = apArg1->u70;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_141f6bf10

// @f4 0x141f6bf90
// BSLimbIKModifier::operator new   bslimbikmodifier.h:25
namespace f4m_141f6bfa0 {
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
void* BSLimbIKModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6bfa0

// @f4 0x141f6bfc0
// BSLimbIKModifier::operator delete   bslimbikmodifier.h:25
namespace f4m_141f6bfd0 {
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
void BSLimbIKModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f6bfd0

// @f4 0x141f6c010
// BSLimbIKModifier::`scalar deleting destructor'
namespace f4m_141f6c020 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbIKModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbIKModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6c020

// @f4 0x141f6c070
// BSILimbIKModifierSingleton::CastRay   bsilimbikmodifiersingleton.h:45
namespace f4m_141f6c080 {
// src: PDB 1.10.155
struct hkBool
{
    char m_bool;
};

// src: PDB 1.10.155
struct hkVector4f
{
    float x, y, z, w;
};

// src: PDB 1.10.155
struct BSLimbIKModifierCastInfo;

// src: PDB 1.10.155
struct BSILimbIKModifierSingleton
{
    virtual void dtr();
    virtual float GetConversionScaleImpl();
    virtual hkBool* ConstructPickCacheImpl(hkBool*, BSLimbIKModifierCastInfo**, const void*, const hkVector4f*, const hkVector4f*);
    virtual hkBool* CastRayImpl(hkBool*, BSLimbIKModifierCastInfo*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
};

extern BSILimbIKModifierSingleton* BSILimbIKModifierSingleton_pInstanceS;

// BSILimbIKModifierSingleton::CastRay  // src: PDB 1.10.155
hkBool* BSILimbIKModifierSingleton_CastRay(hkBool* result, BSLimbIKModifierCastInfo* apCastInfo,
                      const hkVector4f* arFromWS, const hkVector4f* arToWS,
                      float* arHitFractionOut, hkVector4f* arNormalWSOut)
{
    result->m_bool = 0;
    if (BSILimbIKModifierSingleton_pInstanceS != nullptr)
    {
        hkBool v8;
        result->m_bool = BSILimbIKModifierSingleton_pInstanceS->CastRayImpl(&v8, apCastInfo, arFromWS,
                            arToWS, arHitFractionOut, arNormalWSOut)->m_bool;
    }
    return result;
}
}   // namespace f4m_141f6c080

// @f4 0x141f6c0d0
// BSILimbIKModifierSingleton::ConstructPickCache   bsilimbikmodifiersingleton.h:38
namespace f4m_141f6c0e0 {
// BSILimbIKModifierSingleton_ConstructPickCache: reads the byte produced by the global lookup service into the caller's flag.

struct LookupVTable {
    void* reserved[2];
    bool* (__fastcall* lookup)(void* self, void* scratch, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key);
};

struct LookupService {
    LookupVTable* vtable;
};

extern LookupService* BSILimbIKModifierSingleton_pInstanceS;

bool* BSILimbIKModifierSingleton_ConstructPickCache(bool* result, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key)
{
    *result = false;
    LookupService* service = BSILimbIKModifierSingleton_pInstanceS;
    if (service != nullptr) {
        uint64_t scratch;
        *result = *service->vtable->lookup(service, &scratch, value2, value3, value4, key);
    }
    return result;
}
}   // namespace f4m_141f6c0e0
