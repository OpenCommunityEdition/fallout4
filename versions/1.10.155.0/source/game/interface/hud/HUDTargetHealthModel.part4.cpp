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
