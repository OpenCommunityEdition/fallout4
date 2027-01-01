#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f71620
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141f71630 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141f71630

// @f4 0x141f71650
// BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier   bspassbytargettriggermodifier.cpp:30
namespace f4m_141f71660 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    unsigned int m90; // +0x90
    uint8_t pad94[0x4];
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
};


extern unsigned char DAT_142ea60e8[];
void hkbNode_ctor(void*, int);

void* BSPassByTargetTriggerModifier_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x76);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea60e8;
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m70 = 0;
    (&apArg1->m80)[0] = _mm_setzero_ps();
    apArg1->m98 = 0;
    (&apArg1->m90)[0] = 0xffffffff;
    apArg1->m30 |= 1;
    (&apArg1->ma0)[0] = 1;
    return apArg1;
}
}   // namespace f4m_141f71660

// @f4 0x141f716b0
// BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier   bspassbytargettriggermodifier.cpp:39
namespace f4m_141f716c0 {
// The modifier's virtual table.  src: reasoned name
extern "C" char DAT_142ea60e8[];

// Initialises the base modifier.  src: reasoned name
extern "C" void hkbNode_ctor_2(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x28];
    unsigned long long m_u30; // 0x30
    char pad038[0x0b];
    unsigned char m_b43;      // 0x43
};

// Initialises the modifier.
// src: reasoned name
Self* BSPassByTargetTriggerModifier_ctor_2(Self* self, IntRef a2)
{
    hkbNode_ctor_2(self, a2.m_value);
    self->m_u30 |= 1;
    self->m_pVtbl = DAT_142ea60e8;
    if (a2.m_value != 0)
        self->m_b43 = 0x76;
    return self;
}
}   // namespace f4m_141f716c0

// @f4 0x141f716f0
// BSPassByTargetTriggerModifier::isValid   bspassbytargettriggermodifier.cpp:139
namespace f4m_141f71700 {
class BSPassByTargetTriggerModifier;

bool BSPassByTargetTriggerModifier_isValid(const BSPassByTargetTriggerModifier*)
{
    return true;
}
}   // namespace f4m_141f71700

// @f4 0x141f71700
// BSPassByTargetTriggerModifier::cloneNode   bspassbytargettriggermodifier.cpp:65
namespace f4m_141f71710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSPassByTargetTriggerModifier_ctor_3(void* mem, void* arg);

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
void* AllocAndConstruct_141f71710(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xb0);
    return mem ? BSPassByTargetTriggerModifier_ctor_3(mem, arg) : 0;
}
}   // namespace f4m_141f71710

// @f4 0x141f71750
// BSPassByTargetTriggerModifier::activate   bspassbytargettriggermodifier.cpp:72
namespace f4m_141f71760 {
// src: REASONED sets the field to the observed constant.
void SetByteAtA0To1(uint8_t* fields) {
    fields[160] = 0x1;
}
}   // namespace f4m_141f71760

// @f4 0x141f71a10
// BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier   bspassbytargettriggermodifier.cpp:57
namespace f4m_141f71a20 {
typedef volatile long vlong;
typedef volatile uint16_t vu16;

// The target is the protected copy constructor of BSPassByTargetTriggerModifier.
// src: RTTI / vtable symbols in the executable; the base copy ctor is hkbNode_ctor_3.

class hkbNode {
public:
    virtual void nodeVirtual();
protected:
    hkbNode(const hkbNode& other);
    unsigned char _nodeReserved[0x28];
    uint64_t m_nodeFlags;
    unsigned char _nodeTail[0x18];
};

class hkbModifier : public hkbNode {
public:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enabled(other.m_enabled) {}
protected:
    unsigned char m_enabled;
    unsigned char _modReserved[7];
};

struct RefCountedObject {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void releaseRef();
    vu16 m_count;
    uint16_t m_flags;
};

struct SmartPtr {
    RefCountedObject* m_ptr;
};

class BSPassByTargetTriggerModifier : public hkbModifier {
protected:
    BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier& other);
private:
    unsigned char _pad58[8];
    __m128 m_vec60;
    uint32_t m_dword70;
    unsigned char _pad74[12];
    __m128 m_vec80;
    uint32_t m_dword90;
    unsigned char _pad94[4];
    SmartPtr m_ptr98;
    unsigned char m_byteA0;
};

BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier& other)
    : hkbModifier(other)
{
    m_vec60 = other.m_vec60;
    m_dword70 = other.m_dword70;
    m_vec80 = other.m_vec80;
    m_dword90 = other.m_dword90;
    m_ptr98.m_ptr = 0;

    RefCountedObject* src = other.m_ptr98.m_ptr;
    if (src && src->m_flags != 0) {
        for (;;) {
            uint32_t oldVal = *(vlong*)&src->m_count;
            uint32_t newVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xffffu);
            if (_InterlockedCompareExchange((vlong*)&src->m_count, (long)newVal, (long)oldVal) == (long)oldVal)
                break;
        }
    }
    RefCountedObject* dst = m_ptr98.m_ptr;
    if (dst && dst->m_flags) {
        for (;;) {
            uint32_t oldVal = *(vlong*)&dst->m_count;
            uint32_t newVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xffffu);
            if (_InterlockedCompareExchange((vlong*)&dst->m_count, (long)newVal, (long)oldVal) == (long)oldVal) {
                if ((uint16_t)newVal == 0)
                    dst->releaseRef();
                break;
            }
        }
    }
    m_ptr98.m_ptr = src;

    m_byteA0 = other.m_byteA0;
    m_nodeFlags |= 1;
}
}   // namespace f4m_141f71a20

// @f4 0x141f71b20
// BSPassByTargetTriggerModifier::~BSPassByTargetTriggerModifier
namespace f4m_141f71b30 {
class Shared_141f71b30
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((uint16_t)desired == 0)
				Destroy();
		}
	}
};

struct Holder_141f71b30
{
	char pad00[0x98];
	Shared_141f71b30* shared;   // 0x98
};

void hkbNode_dtor(Holder_141f71b30* self) throw();

void BSPassByTargetTriggerModifier_dtor(Holder_141f71b30* self)
{
	Shared_141f71b30* s = self->shared;
	if (s)
		s->Release();
	self->shared = 0;
	hkbNode_dtor(self);
}
}   // namespace f4m_141f71b30
