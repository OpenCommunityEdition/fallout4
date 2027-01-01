#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// @f4 0x140a0f3c0
// <lambda_464fb8545ad2d1e4b5b55fcc0eb34869>::operator()   hudammocounter.cpp:81
namespace f4m_140a0f3d0 {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};

struct PlayerAmmoCountEvent {};

template <class T>
struct BSTValueEventSink {
    struct BSTEventValueData {
        uint32_t clipCount;
        uint32_t reserveCount;
        bool bShowAmmo;
    };
};

struct PlayerAmmoCountCalculation {
    typedef BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ResultType;
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

template <>
class BSTCachedCalculation<PlayerAmmoCountCalculation> {
public:
    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData& operator()();
};

struct ShowAmmoCalculation {
    typedef bool ResultType;
    BSTCachedCalculation<PlayerAmmoCountCalculation>* pAmmoCalc;

    bool operator()() const {
        return (*pAmmoCalc)().bShowAmmo;
    }
};

extern "C" uint32_t lambda_e0edfe61_op_call(const void* apCalculation);

struct AmmoCountCalculation {
    typedef uint32_t ResultType;
    void* pSource;

    uint32_t operator()() const {
        return lambda_e0edfe61_op_call(this);
    }
};

// Base UI display object (0x50 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct BSGFxDisplayObject {
    void* vftable;
    uint64_t movieImpl;
    uint64_t gfxValue[5];
    uint64_t parentObject;
    uint64_t displayState[2];
};

// Base HUD component (0xf8 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct HUDComponentBase : public BSGFxDisplayObject {
    void* applyColorSinkVftable;
    uint64_t componentFields[20];
};

class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
};

struct AmmoDisplayCheckFunctor {
    BSTCachedCalculation<ShowAmmoCalculation>* pbShowAmmo;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<AmmoCountCalculation>* puAmmoCount;
};

// src: PC_PDB_2019 0x140a0f3d0
extern "C" bool lambda_464fb854_op_call(const AmmoDisplayCheckFunctor* apContext) {
    return (*apContext->pbShowAmmo)() &&
           apContext->pCounter->cachedClipCount.SetValueIfDifferent((*apContext->puAmmoCount)());
}
}   // namespace f4m_140a0f3d0

// @f4 0x140a0f4b0
// <lambda_2a04e074e365a5cb3761d51edc823ce2>::operator()   hudammocounter.cpp:82
namespace f4m_140a0f4c0 {
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData: only the flag at +8 is read here.
struct PlayerAmmoCountEventValueData
{
    void* pad00;
    bool  bValue;   // 08
};

// Stand-in for BSTCachedCalculation<PlayerAmmoCountCalculation> (0x140a145c0).
struct PlayerAmmoCountCachedCalculation;
PlayerAmmoCountEventValueData& BSTCachedCalculation_op_call(PlayerAmmoCountCachedCalculation* apCalc);

// Stand-in for <lambda_8a64afcbe7eaa393d672becf32ca09da> (0x140a0f090).
struct AmmoCountLambda
{
    uint32_t lambda_8a64afcb_op_call() const;
    uint32_t operator()() const { return lambda_8a64afcb_op_call(); }

    void* pCapture;
};

// Stand-in for the lambda the cached flag is built on.
struct ShownLambda
{
    bool operator()() const { return BSTCachedCalculation_op_call(pCalc).bValue; }

    PlayerAmmoCountCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1a0];
    BSTOptional<uint32_t> optAmmoCount;   // 1a0
};

// Stand-in for <lambda_2a04e074e365a5cb3761d51edc823ce2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool lambda_2a04e074_op_call() const;

    BSTCachedCalculation<bool, ShownLambda>&         rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, AmmoCountLambda>& rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f4c0 (<lambda_2a04e074e365a5cb3761d51edc823ce2>::operator())
bool UpdateAmmoCountLambda::lambda_2a04e074_op_call() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace f4m_140a0f4c0

// @f4 0x140a0fa60
// <lambda_6f50c1c681271c464a4aef2ba94a2a43>::operator()   hudammocounter.cpp:108
namespace f4m_140a0fa70 {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object_140a0fa70;
struct Object2_140a0fa70;
struct Object3_140a0fa70;
struct Object4_140a0fa70;
struct Object5_140a0fa70;
struct Object6_140a0fa70;
struct Object7_140a0fa70;
struct Object8_140a0fa70;
struct Object9_140a0fa70;
struct Object10_140a0fa70;

struct Object_140a0fa70
{
    Object2_140a0fa70* m0; // +0x0
    Object3_140a0fa70* m8; // +0x8
    Object5_140a0fa70* m10; // +0x10
    Object6_140a0fa70* m18; // +0x18
    Object7_140a0fa70* m20; // +0x20
    Object8_140a0fa70* m28; // +0x28
    Object9_140a0fa70* m30; // +0x30
    Object10_140a0fa70* m38; // +0x38
};

struct Object2_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4_140a0fa70
{
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
};

struct Object5_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object6_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object7_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object9_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object10_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char lambda_1a1f376f_op_call(void*);
unsigned char lambda_e2dcf18f_op_call(void*);
unsigned char lambda_464fb854_op_call(void*);
unsigned char lambda_2a04e074_op_call(void*);
unsigned char lambda_f729c8d8_op_call(void*);
unsigned char lambda_ba15a9ef_op_call(void*);
unsigned char lambda_d6ba5849_op_call(void*);
Object4_140a0fa70* BSTCachedCalculation_op_call(void*);

bool lambda_6f50c1c6_op_call(Object_140a0fa70* apArg1)
{
    Object2_140a0fa70* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140a0fa70* value = apArg1->m0;
        unsigned char result = lambda_d6ba5849_op_call(&apArg1->m0->m8);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object3_140a0fa70* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3_140a0fa70* value4 = apArg1->m8;
            Object4_140a0fa70* result2 = (Object4_140a0fa70*)BSTCachedCalculation_op_call(apArg1->m8->m8);
            value4->m0 = result2->mc;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value31 = value7;
        if (value7->m0 == 0)
        {
            Object5_140a0fa70* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5_140a0fa70* value8 = apArg1->m10;
                unsigned char result3 = lambda_e2dcf18f_op_call(&apArg1->m10->m8);
                value8->m0 = result3;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value10 = value8;
            }
            void* value30 = value10;
            if (value10->m0 == 0)
            {
                Object6_140a0fa70* value13 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6_140a0fa70* value11 = apArg1->m18;
                    unsigned char result4 = lambda_f729c8d8_op_call(&apArg1->m18->m8);
                    value11->m0 = result4;
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value13 = value11;
                }
                void* value29 = value13;
                if (value13->m0 == 0)
                {
                    Object7_140a0fa70* value16 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7_140a0fa70* value14 = apArg1->m20;
                        unsigned char result5 = lambda_ba15a9ef_op_call(&apArg1->m20->m8);
                        value14->m0 = result5;
                        if (value14->m1 == 0)
                        {
                            value14->m1 = 1;
                        }
                        value16 = value14;
                    }
                    void* value28 = value16;
                    if (value16->m0 == 0)
                    {
                        Object8_140a0fa70* value19 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object8_140a0fa70* value17 = apArg1->m28;
                            unsigned char result6 = lambda_1a1f376f_op_call(&apArg1->m28->m8);
                            value17->m0 = result6;
                            if (value17->m1 == 0)
                            {
                                value17->m1 = 1;
                            }
                            value19 = value17;
                        }
                        void* value27 = value19;
                        if (value19->m0 == 0)
                        {
                            Object9_140a0fa70* value22 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                Object9_140a0fa70* value20 = apArg1->m30;
                                unsigned char result7 = lambda_464fb854_op_call(&apArg1->m30->m8);
                                value20->m0 = result7;
                                if (value20->m1 == 0)
                                {
                                    value20->m1 = 1;
                                }
                                value22 = value20;
                            }
                            void* value26 = value22;
                            if (value22->m0 == 0)
                            {
                                Object10_140a0fa70* value25 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    Object10_140a0fa70* value23 = apArg1->m38;
                                    unsigned char result8 = lambda_2a04e074_op_call(&apArg1->m38->m8);
                                    value23->m0 = result8;
                                    if (value23->m1 == 0)
                                    {
                                        value23->m1 = 1;
                                    }
                                    value25 = value23;
                                }
                                if (value25->m0 == 0)
                                {
                                    return false;
                                }
                                value26 = value25;
                            }
                            value27 = value26;
                        }
                        value28 = value27;
                    }
                    value29 = value28;
                }
                value30 = value29;
            }
            value31 = value30;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140a0fa70

// @f4 0x140a14a30
// BSTCachedCalculation<<lambda_8a64afcbe7eaa393d672becf32ca09da> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14a40 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_8a64afcb_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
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
CachedWord* BSTCachedCalculation_op_call_18(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_8a64afcb_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14a40

// @f4 0x140a14ae0
// BSTCachedCalculation<<lambda_ba15a9ef8b732efa56b580080b2ad0c3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14af0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_ba15a9ef_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* BSTCachedCalculation_op_call_19(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_ba15a9ef_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14af0

// @f4 0x140a14ba0
// BSTCachedCalculation<<lambda_e0edfe61a2006653a6065c1530e0757c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14bb0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_e0edfe61_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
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
CachedWord* BSTCachedCalculation_op_call_22(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_e0edfe61_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bb0

// @f4 0x140a14be0
// BSTCachedCalculation<<lambda_e2dcf18fb68f1d629dcc12ee96553cee> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14bf0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_e2dcf18f_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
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
CachedByte* BSTCachedCalculation_op_call_23(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_e2dcf18f_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bf0

// @f4 0x140a15e50
// BSTValueEventSink<PlayerAmmoCountEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a15e60 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct PlayerAmmoCounts {
    uint32_t ClipAmmo;
    uint32_t ReserveAmmo;
};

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
    bool hasValue;       // +0x08
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts> {};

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
        BSTOptional<PlayerAmmoCounts> OptionalValue;     // +0x00
        bool EventReceived;     // +0x0c
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x18
};

// src: PC_PDB_2019 0x140a15e60
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData
BSTValueEventSink<PlayerAmmoCountEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a15e60

// @f4 0x140a15ef0
// BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a15f00 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

enum CrosshairMode { kCrosshairModeNone = 0 };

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

class PlayerCrosshairModeEvent : public BSTValueEvent<CrosshairMode> {};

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
        BSTOptional<CrosshairMode> OptionalValue;     // +0x00
        bool EventReceived;                           // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a15f00
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData
BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a15f00

// @f4 0x140a15f90
// BSTValueEventSink<PlayerSetWeaponStateEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a15fa0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

enum WEAPON_STATE { kWeaponStateSheathed = 0 };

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

class PlayerSetWeaponStateEvent : public BSTValueEvent<WEAPON_STATE> {};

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
        BSTOptional<WEAPON_STATE> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a15fa0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData
BSTValueEventSink<PlayerSetWeaponStateEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a15fa0

// @f4 0x140a16030
// BSTValueEventSink<PlayerWeaponReloadEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a16040 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a16040

// @f4 0x142a78490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a784a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a784a0

// @f4 0x142a784c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a784d0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a784d0

// @f4 0x142a784d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a784e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a784e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a784e0

// @f4 0x142bc8020
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8030 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc8030() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc8030
