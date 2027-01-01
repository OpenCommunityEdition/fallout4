#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <atomic>
#include <type_traits>
#include <stdlib.h>
#include "BSFixedString.h"
#include "TESForm.h"

// @f4 0x140adb040
// <lambda_0c5868dc93b69ee67a0d5e8df27a88fa>::operator()   hudtargethealthmodel.cpp:143
namespace f4m_140adb050 {
// The engine types this unit reads. The shared headers do not carry them yet.
struct TESObjectREFR;

struct CachedRef
{
    TESObjectREFR* m_ref;   // 0x00
};

struct Actor
{
    uint8_t  m_gap00[0x2D0];   // 0x0000
    uint32_t m_flags;          // 0x2D0

    bool GetCanDoFavor(bool a_wantToDoFavor) const;
};

extern bool lambda_026517e8_op_call(const void* a_calc);
extern Actor* GetAsActor_f(TESObjectREFR* a_ref);

struct SubjectCache;   // the memoised subject reference, computed out of line

extern CachedRef* BSTCachedCalculation_op_call_6(SubjectCache* a_cache);

// The storage the external first calculation reads.
struct FirstCalc
{
    const void* m_state;   // 0x00
};

// True when the external test passes; computed at most once.
struct FirstCache
{
    bool      m_value;      // 0x00
    bool      m_valid;      // 0x01
    uint8_t   m_gap02[6];   // 0x02
    FirstCalc m_calc;       // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = lambda_026517e8_op_call(&m_calc);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// The target actor, resolved at most once.
struct TargetActorCache
{
    Actor*        m_actor;      // 0x00
    bool          m_valid;      // 0x08
    uint8_t       m_gap09[7];   // 0x09
    SubjectCache* m_subject;    // 0x10

    __forceinline Actor*& operator()()
    {
        if (!m_valid)
        {
            m_actor = GetAsActor_f(BSTCachedCalculation_op_call_6(m_subject)->m_ref);
            if (!m_valid)
                m_valid = true;
        }
        return m_actor;
    }
};

// True when the target carries the flag tested by bit 26; computed at most once.
struct TargetFlagCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = ((*m_target)()->m_flags >> 26) & 1;
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// True when the player may do a favour for the target; computed at most once.
struct TargetFavorCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = (*m_target)()->GetCanDoFavor(true);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// What the callback captured: the three memoised tests.
struct TargetTests
{
    FirstCache*       m_first;   // 0x00
    TargetFlagCache*  m_flag;    // 0x08
    TargetFavorCache* m_favor;   // 0x10
};

// src: PC_PDB_2019 0x140adb050
bool lambda_0c5868dc_op_call(TargetTests* a_self)
{
    return (*a_self->m_first)() || (*a_self->m_flag)() || (*a_self->m_favor)();
}
}   // namespace f4m_140adb050

// @f4 0x140adb170
// <lambda_1dcd6e1e5281972194c87923107ad740>::operator()   hudtargethealthmodel.cpp:144
namespace f4m_140adb180 {
// The lazily resolved first value.  src: reasoned name
struct LazyFirst
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    uint8_t m_kData[0x20];  // 0x08
};

// The inner record behind the second value.  src: reasoned name
struct InnerRecord
{
    void* m_pValue;         // 0x00
    uint8_t m_bValid;       // 0x08
    uint8_t m_auUnk009[7];  // 0x09
    void* m_pHandle;        // 0x10
};

// The lazily resolved second value.  src: reasoned name
struct LazySecond
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    InnerRecord* m_pInner;  // 0x08
};

// The object with the flags at 0x130.  src: reasoned name
struct FlaggedObject
{
    uint8_t m_auUnk000[0x130];
    uint32_t m_uiFlags;     // 0x130
};

// The owning object.  src: reasoned name
struct OwnerObject
{
    LazyFirst* m_pFirst;    // 0x00
    LazySecond* m_pSecond;  // 0x08
};

// Resolves the first lazy value.  src: reasoned name
extern "C" uint8_t lambda_0c5868dc_op_call(void* pData);

// Resolves the inner handle.  src: reasoned name
extern "C" void** BSTCachedCalculation_op_call_6(void* pHandle);

// Resolves the flagged object.  src: reasoned name
extern "C" FlaggedObject* GetAsActor_f(void* pValue);

// Tests both lazily resolved values.  src: reasoned name
bool lambda_1dcd6e1e_op_call(OwnerObject* pOwner)
{
    LazyFirst* pFirst = pOwner->m_pFirst;
    if (!pFirst->m_bValid)
    {
        pFirst->m_bValue = lambda_0c5868dc_op_call(pFirst->m_kData);
        if (!pFirst->m_bValid)
            pFirst->m_bValid = 1;
    }
    if (!pFirst->m_bValue)
        goto fail;

    LazySecond* pSecond = pOwner->m_pSecond;
    if (!pSecond->m_bValid)
    {
        InnerRecord* pInner = pSecond->m_pInner;
        if (!pInner->m_bValid)
        {
            pInner->m_pValue = GetAsActor_f(*BSTCachedCalculation_op_call_6(pInner->m_pHandle));
            if (!pInner->m_bValid)
                pInner->m_bValid = 1;
        }

        FlaggedObject* pValue = (FlaggedObject*)pInner->m_pValue;
        pSecond->m_bValue = (pValue->m_uiFlags & 0x1E0000) == 0xE0000;
        if (!pSecond->m_bValid)
            pSecond->m_bValid = 1;
    }
    if (!pSecond->m_bValue)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_140adb180

// @f4 0x140adb5b0
// <lambda_fc4892b8dd79df846bd920ec7491852e>::operator()   hudtargethealthmodel.cpp:193
namespace f4m_140adb5c0 {
template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (hasValue && Value() == arValue)
			return 1;
		return 0;
	}

	bool SetValueIfDifferent(const T& arValue)
	{
		uint8_t bSame = HasEqualValue(arValue);
		bool bDifferent = bSame == 0;
		if (bDifferent)
		{
			if (hasValue)
			{
				Value() = arValue;
			}
			else
			{
				T* pValue = &Value();
				*pValue = arValue;
				hasValue = true;
			}
		}
		return bDifferent;
	}

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

// Target identity reported by the health meter.
struct TargetValue
{
	TargetValue() {}

	bool operator==(const TargetValue& arOther) const { return uiValue == arOther.uiValue; }

	uint32_t uiValue;
};

struct HUDTargetHealthModel
{
	const void* const* vtable;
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
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	BSTOptional<TargetValue> kTarget;  // 98
};

struct CachedVisibility
{
	const bool& BSTCachedCalculation_op_call_7();
};

struct TargetValueGetter
{
	TargetValue lambda_bf636fe8_op_call() const;
};

struct UpdateTargetClosure
{
	CachedVisibility* pVisible;
	HUDTargetHealthModel* pModel;
	const TargetValueGetter* pGetTarget;

	bool lambda_fc4892b8_op_call() const;
};

// Refreshes the cached target when the meter is visible; true if it changed.
bool UpdateTargetClosure::lambda_fc4892b8_op_call() const
{
	return pVisible->BSTCachedCalculation_op_call_7() && pModel->kTarget.SetValueIfDifferent(pGetTarget->lambda_bf636fe8_op_call());
}
}   // namespace f4m_140adb5c0

// @f4 0x140adc340
// <lambda_d21961f49b025846f0472e6344e735b3>::operator()   hudtargethealthmodel.cpp:238
namespace f4m_140adc350 {
struct Value
{
    volatile float m0; // +0x0
    volatile unsigned char m4; // +0x4
};

struct Flags
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

float lambda_41816e3c_op_call(uint64_t *a1);
uint64_t lambda_ff05af96_op_call(uint64_t *a1);
uint32_t * BSTCachedCalculation_op_call_13(uint32_t *a1);

float lambda_d21961f4_op_call(uint64_t *a1)
{
  char *pc1;
  Value *pf2;
  char c3;
  Value *pf4;
  float f5;

  pc1 = (char *)*a1;
  if (pc1[1] == '\0') {
    c3 = (char)(lambda_ff05af96_op_call((uint64_t *)(pc1 + 8)));
    *pc1 = c3;
    if (pc1[1] == '\0') {
      pc1[1] = '\x01';
    }
  }
  if (!(*pc1 == '\0')) {
    pf4 = (Value *)a1[1];
    if (((Flags *)pf4)->m4 != '\0') goto LAB_140adc3ba;
    pf2 = (Value *)BSTCachedCalculation_op_call_13((uint32_t *)(*(uint64_t *)((char *)pf4 + 8)));
    f5 = pf2->m0;
  } else {
    pf4 = (Value *)a1[2];
    if (((Flags *)pf4)->m4 != '\0') goto LAB_140adc3ba;
    f5 = lambda_41816e3c_op_call((uint64_t *)((char *)pf4 + 8));
  }
  (&pf4->m0)[0] = f5;
  std::atomic_signal_fence(std::memory_order_seq_cst);
  if (((Flags *)pf4)->m4 == '\0') {
    pf4->m4 = 1;
  }
LAB_140adc3ba:
  return pf4->m0;
}
}   // namespace f4m_140adc350

// @f4 0x140adc3e0
// <lambda_3d413924869c3ecb8a63ab4db33e5176>::operator()   hudtargethealthmodel.cpp:239
namespace f4m_140adc3f0 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	Member8_Type2_8 k8;
};

unsigned char lambda_ff05af96_op_call(void*);
float lambda_41816e3c_op_call(void*);

float lambda_3d413924_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_ff05af96_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u4)
	{
	float r1 = lambda_41816e3c_op_call(&v1->k8);
	v1->f0 = r1;
	if (!v1->u4)
	{
	v1->u4 = 1;
	}
	}
	return v1->f0;
	}
	return 0.0f;
}
}   // namespace f4m_140adc3f0

// @f4 0x140ade1b0
// BSTCachedCalculation<<lambda_41816e3cf5b4b1ecf322eecf32d58851> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade1c0 {
class LazySource;

float lambda_41816e3c_op_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_op_call_28(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_41816e3c_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ade1c0

// @f4 0x140ade6e0
// BSTCachedCalculation<<lambda_a988cd2d637aef20d291ec56aea92228> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade6f0 {
struct OptionalFloat
{
    float value;
    bool hasValue;

    void Set(float newValue)
    {
        if (hasValue)
        {
            value = newValue;
        }
        else
        {
            value = newValue;
            hasValue = true;
        }
    }
};

struct FloatSource
{
    void* owner;
    void* settings;
};

struct CachedFloat
{
    OptionalFloat result;
    FloatSource source;
};

float lambda_a988cd2d_op_call(FloatSource* source);

const OptionalFloat& BSTCachedCalculation_op_call_40(CachedFloat* cache)
{
    if (!cache->result.hasValue)
        cache->result.Set(lambda_a988cd2d_op_call(&cache->source));
    return cache->result;
}
}   // namespace f4m_140ade6f0

// @f4 0x140adee70
// BSTCachedCalculation<<lambda_d21961f49b025846f0472e6344e735b3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adee80 {
class LazySource;

float lambda_d21961f4_op_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_op_call_45(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_d21961f4_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140adee80

// @f4 0x140adf2b0
// BSTCachedCalculation<<lambda_f736af1ea87ee67b516d19ecc41ef233> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf2c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_51();
};

uint8_t lambda_f736af1e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_51()
{
    if (!ready) {
        value = lambda_f736af1e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf2c0

// @f4 0x140adf2f0
// BSTCachedCalculation<<lambda_fc4892b8dd79df846bd920ec7491852e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf300 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_52();
};

uint8_t lambda_fc4892b8_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_52()
{
    if (!ready) {
        value = lambda_fc4892b8_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf300

// @f4 0x140adf330
// BSTCachedCalculation<<lambda_ff05af96fd66394867fb17d57c48cbed> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf340 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_53();
};

uint8_t lambda_ff05af96_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_53()
{
    if (!ready) {
        value = lambda_ff05af96_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf340

// @f4 0x140adf5c0
// BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140adf5d0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class TESObjectREFR;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class PlayerActivatePickRefEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf5d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData
BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140adf5d0

// @f4 0x140adf660
// BSTValueEventSink<PlayerAutoAimActorEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140adf670 {
// The snapshot the function fills in.  src: reasoned name
struct StateSnapshot
{
    int m_iValue;              // +0x00
    volatile unsigned char m_bValid;    // +0x04
    char pad05[0x03];
    unsigned char m_ucFlags;   // +0x08
};

// The state being read.  src: reasoned name
struct StateObject
{
    char pad0[0x08];
    int m_iField8;              // +0x08
    unsigned char m_bFieldC;    // +0x0C
    char pad0D[0x03];
    unsigned char m_ucField10;  // +0x10
    char pad11[0x03];
    BSSpinLock m_lock;          // +0x14
};

// Takes the spin lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, int aMode);

// Atomically decrements.  src: reasoned name
extern "C" long _InterlockedDecrement(volatile long* aValue);

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Reads a snapshot of the state under the lock.
// src: reasoned name
StateSnapshot& BSTValueEventSink_CopyEventData_2(StateObject* self, StateSnapshot* aOut, int aFlags)
{
    BSSpinLock* lock = &self->m_lock;
    BSSpinLock_Lock(lock, 0);

    aOut->m_bValid = 0;
    if (self->m_bFieldC)
    {
        aOut->m_iValue = self->m_iField8;
        aOut->m_bValid = 1;
    }
    aOut->m_ucFlags = self->m_ucField10;

    if (0 != (aFlags & 1))
        self->m_ucField10 = 0;

    if (0 != (aFlags & 2))
    {
        if (self->m_bFieldC)
            self->m_bFieldC = 0;
    }

    if (lock)
    {
        long count = lock->lockCount;
        long next = count - 1;
        if (next == 0)
        {
            lock->owningThread = (unsigned int)next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return *aOut;
}
}   // namespace f4m_140adf670

// @f4 0x140adf700
// BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140adf710 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class TESObjectREFR;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class VATSCommandTargetEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf710
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData
BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140adf710
