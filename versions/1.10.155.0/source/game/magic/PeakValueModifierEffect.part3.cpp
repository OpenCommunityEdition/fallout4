#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <typeinfo>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSimpleList.h"

// @f4 0x140c797f0
// PeakValueModifierEffect::PeakValueModifierEffect   peakvaluemodifiereffect.cpp:42
namespace f4m_140c79800 {
struct Object
{
	void** pVtable;
	char pad08[0xa0];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142d311c8[];
void ValueModifierEffect_ctor(Object* apThis);

Object* PeakValueModifierEffect_ctor(Object* apThis)
{
	ValueModifierEffect_ctor(apThis);
	apThis->pVtable = DAT_142d311c8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c79800

// @f4 0x140c79830
// PeakValueModifierEffect::~PeakValueModifierEffect   peakvaluemodifiereffect.cpp:47
namespace f4m_140c79840 {
// A reference-counted engine object: the vtable, then the shared count.  src: reasoned name
class RefObject {
public:
    virtual void Destroy(int32_t flag);

    volatile long refCount;   // 0x08
};

// A strong reference that releases the object when the last reference goes away.  src: reasoned name
struct SmartRef {
    RefObject* object;

    ~SmartRef()
    {
        RefObject* obj = object;
        if (obj && _InterlockedDecrement(&obj->refCount) == 0)
            obj->Destroy(1);
    }
};

// The effect object; the reference is the last member.   src: RTTI (??_7PeakValueModifierEffect@@6B@)
struct PeakValueModifierEffect {
    void* vtable;            // 0x00
    uint8_t unknown08[0xa0];
    SmartRef peakValue;      // 0xa8
};

void ActiveEffect_ClearTarget(void* self);
void ActiveEffect_dtor(void* self);
extern uint8_t DAT_142d311c8[];   // vtable of PeakValueModifierEffect

// Destroying the effect releases its detach point, drops the peak value reference, then destroys the base.
// src: RTTI (??_7PeakValueModifierEffect@@6B@)
void destroyPeakValueModifierEffect(PeakValueModifierEffect* self)
{
    self->vtable = DAT_142d311c8;
    ActiveEffect_ClearTarget(self);
    self->peakValue.~SmartRef();
    ActiveEffect_dtor(self);
}
}   // namespace f4m_140c79840

// @f4 0x140c79880
// PeakValueModifierEffect::ClearTargetImpl   peakvaluemodifiereffect.cpp:53
namespace f4m_140c79890 {
template <class T>
class BSTSmartPointer
{
public:
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    bool operator==(const T* apOther) const { return pPtr == apOther; }

    T* pPtr;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

class ActiveEffect;

class ActiveEffectList
{
public:
    typedef BSTArrayIterator<ActiveEffect*> iterator;
    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    ActiveEffect** pData;          // +00
    unsigned int uiCapacity;       // +08
    char pad0C[0x10 - 0x0c];
    unsigned int uiSize;           // +10
    char pad14[0x18 - 0x14];
    char cIterating;               // +18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual ActiveEffectList* GetActiveEffects();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long uiRefCount;      // +08
    char pad0C[0x58 - 0x0c];
    MagicTarget* pTarget;          // +58
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
    char pad60[0xa8 - 0x60];
};

class PeakValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void ClearTargetImpl();

    BSTSmartPointer<ActiveEffect> spPeakOwner;   // +A8
};

// src: PC_PDB_2019 0x140c79890
void PeakValueModifierEffect::ClearTargetImpl()
{
    if (pTarget)
    {
        ActiveEffectList* pList = pTarget->GetActiveEffects();
        if (pList)
        {
            ++pList->cIterating;
            for (ActiveEffectList::iterator it = pList->begin(), itEnd = pList->end(); it != itEnd; ++it)
            {
                PeakValueModifierEffect* pPeak = 0;
                auto Matches = [&]() -> bool
                {
                    pPeak = dynamic_cast<PeakValueModifierEffect*>(*it);
                    return pPeak && pPeak->spPeakOwner == this;
                };
                if (Matches())
                {
                    pPeak->spPeakOwner = spPeakOwner;
                    break;
                }
            }
            --pList->cIterating;
        }
    }
    ValueModifierEffect::ClearTargetImpl();
}
}   // namespace f4m_140c79890

// @f4 0x140c799a0
// PeakValueModifierEffect::Instantiate   peakvaluemodifiereffect.cpp:82
namespace f4m_140c799b0 {
struct PeakValueModifierEffect {
    void* volatile vtable;
    uint8_t pad8[0xa0];
    void* volatile ma8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d311c8[];
extern __declspec(thread) int etMemContextS;
void ValueModifierEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

PeakValueModifierEffect* PeakValueModifierEffect_Instantiate(void* apActor, void* apMagicItem, void* apEffectItem)
{
    ContextGuard guard(0x5c);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    PeakValueModifierEffect* obj = (PeakValueModifierEffect*)MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    if (obj)
    {
        ValueModifierEffect_ctor(obj, apActor, apMagicItem, apEffectItem);
        obj->vtable = DAT_142d311c8;
        obj->ma8 = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_140c799b0

// @f4 0x140c79a70
// PeakValueModifierEffect::OnAdd   peakvaluemodifiereffect.cpp:177
namespace f4m_140c79a80 {
void PeakValueModifierEffect_FindListPosition(void*, void*);
void ValueModifierEffect_OnAdd(void*, void*);

void PeakValueModifierEffect_OnAdd(void* apArg1, void* apArg2)
{
    PeakValueModifierEffect_FindListPosition(apArg1, apArg2);
    ValueModifierEffect_OnAdd(apArg1, apArg2);
}
}   // namespace f4m_140c79a80

// @f4 0x140c79aa0
// PeakValueModifierEffect::OnRemove   peakvaluemodifiereffect.cpp:187
namespace f4m_140c79ab0 {
class ActiveEffect;
class EffectSetting;
class PeakValueModifierEffect;
class TESObjectREFR;

// Intrusive reference-counted smart pointer; the count lives in the pointee.
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* newPtr = rhs.ptr;
        T* old = ptr;
        if (newPtr != old) {
            if (newPtr) {
                newPtr->IncRef();
            }
            ptr = newPtr;
            if (old) {
                old->DecRef();
            }
        }
        return *this;
    }

    void reset()
    {
        T* old = ptr;
        if (old) {
            ptr = nullptr;
            old->DecRef();
        }
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != nullptr; }

    T* ptr;
};

struct BSTSmartPointerIntrusiveRefCount;

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

// The effects currently applied to a magic target.  src: RTTI
class ActiveEffectList {
public:
    BSTArrayHeapAllocator allocator;   // block of ActiveEffectPtr
    BSTArrayBase base;
    uint32_t pad14;
    uint8_t iterating;   // nonzero while a pass over the list is running
};

// src: RTTI; virtual function names src: modding community
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(void* data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable();
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: RTTI; layout src: PC_PDB_2019
class ActiveEffect {
public:
    enum {
        kFlag_PeakHolder = 1 << 10,   // this effect currently holds the peak value
    };

    virtual ~ActiveEffect();

    bool IsPeakHolder() const { return (flags >> 10) & 1; }

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    EffectSetting* QEffectSetting() const;

protected:
    void UpdateEffect(float elapsedSeconds);

    friend class PeakValueModifierEffect;

    volatile long refCount;
    uint32_t pad0C;
    uint8_t unk10[0x58 - 0x10];
    MagicTarget* target;
    uint8_t unk60[0x84 - 0x60];
    uint32_t flags;
    uint8_t unk88[0xa8 - 0x88];
};

// src: RTTI; layout src: PC_PDB_2019
class ValueModifierEffect : public ActiveEffect {
};

// The search OnRemove runs over its target's effects: finds the effect whose chain leads to self.
struct FindPeakRelative {
    bool operator()(const ActiveEffectPtr& effect) const;

    PeakValueModifierEffect* self;
    PeakValueModifierEffect** prelative;
};

// ActiveEffectList ForEach, instantiated for FindPeakRelative.
bool BSTArray_ForEach(ActiveEffectList* list, FindPeakRelative& functor);

// src: PC_PDB_2019
class PeakValueModifierEffect : public ValueModifierEffect {
public:
    virtual void OnRemove();

    bool IsPeakValueMatch(PeakValueModifierEffect* other);

    ActiveEffectPtr spNext;
};

// src: PC_PDB_2019 0x140c79ab0
void PeakValueModifierEffect::OnRemove()
{
    if (IsPeakHolder()) {
        // Hand the peak to the next effect in the chain and refresh it.
        flags &= ~kFlag_PeakHolder;
        ActiveEffect* next = spNext.get();
        if (!next) {
            return;
        }
        next->flags |= kFlag_PeakHolder;
        next->UpdateEffect(0.0f);
        spNext.reset();
    } else {
        if (!target) {
            return;
        }
        PeakValueModifierEffect* prelative = nullptr;
        FindPeakRelative findRelative = { this, &prelative };
        ActiveEffectList* list = target->GetActiveEffectList();
        if (list) {
            ++list->iterating;
            BSTArray_ForEach(list, findRelative);
            --list->iterating;
        }
        // Unlink this effect from the chain of the effect that points at it.
        while (prelative) {
            if (prelative->spNext.get() == this) {
                prelative->spNext = spNext;
                spNext.reset();
                return;
            }
            prelative = static_cast<PeakValueModifierEffect*>(prelative->spNext.get());
        }
    }
}
}   // namespace f4m_140c79ab0

// @f4 0x140c79bd0
// PeakValueModifierEffect::FinishLoadGame   peakvaluemodifiereffect.cpp:285
namespace f4m_140c79be0 {
void ActiveEffect_FinishLoadGame(void*, void*);
void PeakValueModifierEffect_FindListPosition(void*, void*);

void PeakValueModifierEffect_FinishLoadGame(void* apArg1, void* apArg2)
{
    PeakValueModifierEffect_FindListPosition(apArg1, apArg2);
    ActiveEffect_FinishLoadGame(apArg1, apArg2);
}
}   // namespace f4m_140c79be0

// @f4 0x140c79c00
// PeakValueModifierEffect::Compare   peakvaluemodifiereffect.cpp:295
namespace f4m_140c79c10 {
// src: reasoned layout from this function: the effect's setting (its archetype at +0xD0; 0x22 is peak value)
struct PeakValueEffectSetting {
    uint8_t unk00[0xd0];
    uint32_t archetype;   // D0
};

class ActiveEffect;
PeakValueEffectSetting* ActiveEffect_QEffectSetting(ActiveEffect* effect);              // the effect's setting
float ActiveEffect_GetMagnitude(ActiveEffect* effect);                                // the effect's magnitude
bool PeakValueModifierEffect_IsPeakValueMatch(ActiveEffect* effect, ActiveEffect* other);            // whether the two compare
int32_t ActiveEffect_Compare(ActiveEffect* effect, ActiveEffect* other);         // the base comparison

// src: RTTI (slot 15 of PeakValueModifierEffect's vtable); the function's name is not known. Compares two peak-value
// effects by magnitude (the other's minus this one's, truncated); other effects use the base comparison.
int32_t PeakValueModifierEffect_Compare(ActiveEffect* effect, ActiveEffect* other)
{
    if (ActiveEffect_QEffectSetting(other)->archetype == 0x22 && PeakValueModifierEffect_IsPeakValueMatch(effect, other)) {
        return static_cast<int32_t>(ActiveEffect_GetMagnitude(other) - ActiveEffect_GetMagnitude(effect));
    }
    return ActiveEffect_Compare(effect, other);
}
}   // namespace f4m_140c79c10

// @f4 0x140c79c80
// PeakValueModifierEffect::EvaluateActiveStatus   peakvaluemodifiereffect.cpp:243
namespace f4m_140c79c90 {
class ActiveEffect;

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void EffectActiveStatusChanged(ActiveEffect* apEffect);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);

    enum
    {
        kFlag_Dispelled = 0x400,
        kFlag_PeakSuppressed = 0x800,
        kFlag_Inactive = 0x8000,
        kFlag_HasRecovered = 0x10000,
        kFlag_RecoverPending = 0x20000,
    };

    bool GetFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    bool IsInactive() const { return GetFlag(15); }
    bool IsActive() const { return !IsInactive(); }

    uint8_t uiHeader[0x50];
    MagicTarget* pTarget;
    uint8_t uiTiming[0x24];
    uint32_t uiFlags;
    int32_t iConditionCount;
};

class ValueModifierEffect : public ActiveEffect
{
public:
    uint8_t uiValueData[0x18];
};

class PeakValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);

    PeakValueModifierEffect* spNext;
};

// src: PC_PDB_2019 0x140c79c90
void PeakValueModifierEffect::EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate)
{
    const bool bWasActive = IsActive();
    EvaluateConditions(afTimeDelta, abForceUpdate);
    const bool bSuppressed = (uiFlags & (kFlag_Dispelled | kFlag_PeakSuppressed)) != 0;
    PeakValueModifierEffect* pNext = spNext;
    if (bSuppressed && iConditionCount == 0 && pNext)
        pNext->uiFlags |= kFlag_PeakSuppressed;
    if (bSuppressed && iConditionCount != 0)
    {
        if (!IsActive())
        {
            for (PeakValueModifierEffect* pEffect = pNext; pEffect; pEffect = pEffect->spNext)
                pEffect->uiFlags &= ~kFlag_PeakSuppressed;
            if (GetFlag(17) && !GetFlag(18))
                uiFlags &= ~(kFlag_HasRecovered | kFlag_RecoverPending);
        }
        uiFlags &= ~kFlag_Inactive;
    }
    else
    {
        uiFlags |= kFlag_Inactive;
    }
    if (pTarget && IsActive() != bWasActive)
        pTarget->EffectActiveStatusChanged(this);
}
}   // namespace f4m_140c79c90

// @f4 0x140c79d80
// PeakValueModifierEffect::GetKeyword   peakvaluemodifiereffect.cpp:90
namespace f4m_140c79d90 {
struct Arg;
struct Result;
Result* ActiveEffect_QEffectSetting(Arg* arg);
void EffectSetting_GetAssociatedKeyword(Result* result);

// Passes what the first helper finds for the argument to the second.
void PeakValueModifierEffect_GetKeyword(Arg* arg)
{
    EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(arg));
}
}   // namespace f4m_140c79d90

// @f4 0x140c79da0
// PeakValueModifierEffect::HasMatchingKeyword   peakvaluemodifiereffect.cpp:98
namespace f4m_140c79db0 {
void* EffectSetting_GetAssociatedKeyword(void*);
void* ActiveEffect_QEffectSetting(void*);

bool PeakValueModifierEffect_HasMatchingKeyword(void* object, void* object2)
{
    if (object2 != 0) {
        void* result = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(object2));
        if (result != 0) {
            if (result == EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(object))) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140c79db0

// @f4 0x140c79e00
// PeakValueModifierEffect::IsPeakValueMatch   peakvaluemodifiereffect.cpp:107
namespace f4m_140c79e10 {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* EffectSetting_GetAssociatedKeyword(void* self);

struct Cls_140c79e10 {
    uint8_t unk00[0x98];
    void* unk98;
};

extern "C" bool PeakValueModifierEffect_IsPeakValueMatch(Cls_140c79e10* self, Cls_140c79e10* other)
{
    if (other != nullptr) {
        void* rsi = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(other));
        if (rsi != nullptr) {
            void* rax = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(self));
            if (rsi == rax && self->unk98 == other->unk98) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140c79e10

// @f4 0x140c7a110
// <lambda_3101fc7cb63ebc25e95b01dee629b5b3>::operator()   peakvaluemodifiereffect.cpp:59
namespace f4m_140c7a120 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class ActiveEffect;

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        T* pOld = m_pObject;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const T* apObject) const { return m_pObject == apObject; }

    T* m_pObject;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    volatile long m_uiRefCount;            // 0x08
    char unknown010[0xa8 - 0x10];
    NiPointer<ActiveEffect> spSourceEffect;  // 0xa8
};

class PeakValueModifierEffect : public ActiveEffect
{
};

// Lambda: finds the peak value modifier driven by this effect and hands it this effect's source.
struct FindPeakValueModifierFromSource
{
    PeakValueModifierEffect*& rpFound;
    ActiveEffect* pThis;

    BSContainer::ForEachResult lambda_3101fc7c_op_call(ActiveEffect* const& arpEffect) const;
};

// src: PC_PDB_2019 0x140c7a120 (<lambda>::operator(), PeakValueModifierEffect.cpp)
BSContainer::ForEachResult FindPeakValueModifierFromSource::lambda_3101fc7c_op_call(ActiveEffect* const& arpEffect) const
{
    ActiveEffect* pEffect = arpEffect;
    rpFound = dynamic_cast<PeakValueModifierEffect*>(pEffect);
    if (rpFound)
    {
        if (rpFound->spSourceEffect == pThis)
            rpFound->spSourceEffect = pThis->spSourceEffect;
        else
            rpFound = 0;
    }
    return static_cast<BSContainer::ForEachResult>(rpFound == 0);
}
}   // namespace f4m_140c7a120

// @f4 0x140c7a2c0
// <lambda_0ee65758b76473e8bdbcda8174991d83>::operator()   peakvaluemodifiereffect.cpp:209
namespace f4m_140c7a2d0 {
// addr: 0x140c7a2d0
// src: public symbol name, PC_PDB_2019 0x140c7a2d0
// Predicate applied to each active effect: records a peak value modifier
// effect that either has the same owner field or matches the peak value.
struct EffectSetting_140c7a2d0 {
    char pad0[0xd0];
    int archetype;
};
struct ActiveEffect_140c7a2d0 {
    char pad0[0x84];
    unsigned int flags;
    char pad88[0x20];
    void* target;
    bool CheckFlag(unsigned int f) const // inlined accessor
    {
        return (flags >> f) & 1;
    }
};
extern "C" EffectSetting_140c7a2d0* ActiveEffect_QEffectSetting(ActiveEffect_140c7a2d0*);
extern "C" bool PeakValueModifierEffect_IsPeakValueMatch(void*, ActiveEffect_140c7a2d0*);
struct PeakLambda_140c7a2d0 {
    void* self;
    ActiveEffect_140c7a2d0** result;
};
enum ForEachResult_140c7a2d0 { kStop_140c7a2d0, kContinue_140c7a2d0 };
struct Ptr_140c7a2d0 {
    ActiveEffect_140c7a2d0* p;
    ActiveEffect_140c7a2d0* get() const // inlined accessor
    {
        return p;
    }
    operator bool() const // inlined accessor
    {
        return p != 0;
    }
};
ForEachResult_140c7a2d0 lambda_0ee65758_op_call(PeakLambda_140c7a2d0* l, const Ptr_140c7a2d0& arspEffect) {
    if (arspEffect && ActiveEffect_QEffectSetting(arspEffect.get())->archetype == 0x22) {
        ActiveEffect_140c7a2d0* e = arspEffect.get();
        bool found = e->target == l->self;
        found |= (e->CheckFlag(10) && PeakValueModifierEffect_IsPeakValueMatch(l->self, e));
        if (found) *l->result = e;
    }
    return (ForEachResult_140c7a2d0)(*l->result == 0);
}
}   // namespace f4m_140c7a2d0

// @f4 0x140c7a370
// <lambda_d6de77e81a12a7d17b2a00703f4b0dd8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7a380 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d6de77e8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7a380

// @f4 0x140c7a3f0
// <lambda_312f44d89e478c605155122b8bf1b3b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7a400 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_312f44d8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7a400

// @f4 0x140c7a470
// <lambda_d112c1005fb0b4df7c881557a579de6e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7a480 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d112c100_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7a480

// @f4 0x140c7a500
// <lambda_5e19e354dc1290611aa0e04d497e6220>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7a510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5e19e354_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7a510

// @f4 0x140c7a550
// <lambda_5e19e354dc1290611aa0e04d497e6220>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7a560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5e19e354(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7a560

// @f4 0x140c7a5d0
// <lambda_27f99532e0b3a124c717cfc8de4310fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7a5e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_27f99532_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7a5e0

// @f4 0x140c7a5f0
// <lambda_27f99532e0b3a124c717cfc8de4310fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7a600 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_27f99532(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7a600

// @f4 0x140c7a620
// <lambda_e03105815624c1448a713c34e82f58a9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7a630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7a630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7a630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7a630* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c7a630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e0310581_op_call(void* context, Entry140c7a630** item)
{
    EntryManager140c7a630* manager = DAT_1458cd0a0;
    Entry140c7a630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7a630

// @f4 0x140c7a670
// <lambda_e03105815624c1448a713c34e82f58a9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7a680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e0310581(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7a680

// @f4 0x140c7a6e0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_0ee65758b76473e8bdbcda8174991d83> >   bstarray.h:700
namespace f4m_140c7a6f0 {
namespace BSContainer {
// src: PC_PDB_2019 for the type, reasoned names for the results.
enum ForEachResult {
    Stop,
    Continue
};
}

class Actor;
class ActorValueInfo;
class EffectItem;
class MagicItem;
class MagicTarget;
class NiNode;
class ReferenceEffect;
class TESBoundObject;
class BGSKeyword;

// src: modding community for the effect archetype.
namespace EffectArchetypes {
enum ArchetypeID {
    PeakValueModifier = 34
};
}

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

class BGSMenuDisplayObject {
public:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();

    BGSKeyword** keywords;
    uint32_t keywordCount;
    const BGSKeywordForm* keywordBase;
};

// src: modding community for the form layout and reasoned names for the effect data.
class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    bool (*conditionFilter)(const EffectSetting*, void*);
    void* conditionFilterData;

    struct EffectSettingData {
        uint32_t flags;
        float baseCost;
        TESForm* associatedForm;
        ActorValueInfo* magicSkill;
        ActorValueInfo* resistance;
        uint16_t counterEffectCount;
        TESForm* light;
        float taperWeight;
        TESForm* hitShader;
        TESForm* enchantShader;
        uint32_t minimumSkill;
        uint32_t spellmakingArea;
        float spellmakingCastingTime;
        float taperCurve;
        float taperDuration;
        float secondaryValueWeight;
        EffectArchetypes::ArchetypeID archetype;
    };

    EffectSettingData effectData;
};

class ActiveEffect;

// src: modding-community type names and reasoned names for the sound and hit-effect state.
class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();

    ActiveEffect* activeEffect;
    NiNode* attachRoot;
    ReferenceEffect* hitEffect;
};

struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint32_t state;
};

// src: PC_PDB_2019 0x140c4eb80 for QEffectSetting, modding-community layout.
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;

    ActiveEffectReferenceEffectController hitEffectController;
    BSSoundHandle persistentSound;
    uint32_t casterHandle;
    NiNode* magicNode;
    MagicItem* spell;
    EffectItem* effect;
    MagicTarget* target;
    TESBoundObject* source;
    BSSimpleList<ReferenceEffect*> hitEffects;
    MagicItem* displacementSpell;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
    uint32_t conditionStatus;
    uint16_t uniqueID;
    uint16_t castingSource;
};

// src: PC_PDB_2019 type in the array's element declaration.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x140c8a820 for the type, reasoned names for the actor-value state.
class ValueModifierEffect : public ActiveEffect {
public:
    Actor* targetActor;
    ActorValueInfo* actorValue;
    float appliedMagnitude;
};

// src: PC_PDB_2019 0x140c79e10 for IsPeakValueMatch, reasoned name for the chain link.
class PeakValueModifierEffect : public ValueModifierEffect {
public:
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> nextPeak;

    bool IsPeakValueMatch(PeakValueModifierEffect* candidate);
};

// src: reasoned name for the predicate that finds a match in the peak effect chain.
struct FindMatchingPeakEffect {
    PeakValueModifierEffect* source;
    PeakValueModifierEffect*& match;

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& entry) const
    {
        ActiveEffect* effect = entry.get();
        if (effect && effect->QEffectSetting()->effectData.archetype == EffectArchetypes::PeakValueModifier) {
            PeakValueModifierEffect* peak = static_cast<PeakValueModifierEffect*>(entry.get());
            const bool linksToSource = peak->nextPeak.get() == source;
            // Q14: Test the low byte after shifting the flag into place.
            const unsigned int peakMatchFlagBit = 10;
            const uint8_t shiftedFlags = static_cast<uint8_t>(peak->flags >> peakMatchFlagBit);
            const int matchesSource = (shiftedFlags & 1) && source->IsPeakValueMatch(peak) ? 1 : 0;
            if (static_cast<uint8_t>(linksToSource) | static_cast<uint8_t>(matchesSource)) {
                match = peak;
            }
        }
        return static_cast<BSContainer::ForEachResult>(match == nullptr);
    }
};

// src: PC_PDB_2019 for BSTArray and ForEach, reasoned iterator names.
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        if (!size) {
            return BSTArrayConstIterator<T>();
        }
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* end() const
    {
        if (!size) {
            return nullptr;
        }
        return static_cast<const T*>(this->data) + size;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x140c7a6f0
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::
    ForEach<FindMatchingPeakEffect>(const FindMatchingPeakEffect& functor)
{
    const BSTArrayConstIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> > first = begin();
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* const finish = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (auto current = first; current != finish; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c7a6f0

// @f4 0x140c7a7d0
// ActiveEffectList::ForEach<<lambda_0ee65758b76473e8bdbcda8174991d83> >   magictarget.h:69
namespace f4m_140c7a7e0 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c7a7e0

// @f4 0x140c7a7f0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_3101fc7cb63ebc25e95b01dee629b5b3> >   bstarray.h:700
namespace f4m_140c7a800 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_3101fc7c_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_3101fc7c_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c7a800

// @f4 0x140c7a860
// ActiveEffectList::ForEach<<lambda_3101fc7cb63ebc25e95b01dee629b5b3> >   magictarget.h:69
namespace f4m_140c7a870 {
class TESObjectREFR;

void BSTArray_ForEach_2(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_2();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_2()
{
    unk18++;
    BSTArray_ForEach_2(this);
    unk18--;
}
}   // namespace f4m_140c7a870

// @f4 0x140c7a880
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_6dce76752f5a016611f7cf4c7cbef3ba> >   bstarray.h:700
namespace f4m_140c7a890 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_6dce7675_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_6dce7675_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c7a890

// @f4 0x140c7a8f0
// ActiveEffectList::ForEach<<lambda_6dce76752f5a016611f7cf4c7cbef3ba> >   magictarget.h:69
namespace f4m_140c7a900 {
class TESObjectREFR;

void BSTArray_ForEach_3(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_3();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_3()
{
    unk18++;
    BSTArray_ForEach_3(this);
    unk18--;
}
}   // namespace f4m_140c7a900

// @f4 0x140c7a910
// MagicTarget::ForEachActiveEffect<<lambda_0ee65758b76473e8bdbcda8174991d83> >   magictarget.h:260
namespace f4m_140c7a920 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c7a920

// @f4 0x140c7a950
// MagicTarget::ForEachActiveEffect<<lambda_3101fc7cb63ebc25e95b01dee629b5b3> >   magictarget.h:260
namespace f4m_140c7a960 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_2(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_2(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_2(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c7a960

// @f4 0x140c7a990
// MagicTarget::ForEachActiveEffect<<lambda_6dce76752f5a016611f7cf4c7cbef3ba> >   magictarget.h:260
namespace f4m_140c7a9a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_3(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_3(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_3(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c7a9a0

// @f4 0x140c7a9d0
// PeakValueModifierEffect::`scalar deleting destructor'
namespace f4m_140c7a9e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    Object2* ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d311c8[];
extern unsigned char DAT_1438cc980[];
void* ActiveEffect_dtor(void*);
void* ActiveEffect_ClearTarget(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PeakValueModifierEffect_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d311c8;
    ActiveEffect_ClearTarget(apArg1, apArg2);
    if (apArg1->ma8 != 0)
    {
        Object2* value2 = apArg1->ma8;
        if (_InterlockedDecrement((long*)&apArg1->ma8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    ActiveEffect_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c7a9e0

// @f4 0x142a979d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a979e0 {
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
}   // namespace f4m_142a979e0

// @f4 0x142a97a00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97a10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97a10

// @f4 0x142a97a10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97a20 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97a20

// @f4 0x142a97a20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97a30 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97a30

// @f4 0x142a97a30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97a40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a97a40

// @f4 0x142a97a40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97a50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97a50

// @f4 0x142a97a50
// `anonymous namespace'::`dynamic initializer for 'peakValueRegistrar''   peakvaluemodifiereffect.cpp:33
namespace f4m_142a97a60 {
extern unsigned char DAT_145a6ac18[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void PeakValueModifierEffect_Instantiate();
void ValueModifierEffect_CheckTarget();

void init_peakValueRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ac18, 34, PeakValueModifierEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a97a60

// @f4 0x142bd5ba0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5bb0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd5bb0

// @f4 0x142bd5c00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5c10

// @f4 0x142bd5c10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5c20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5c20

// @f4 0x142bd5c20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5c30
