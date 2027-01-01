#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>

// @f4 0x1414468f0
// GameScript::`anonymous namespace'::mem_Weapon_Fire   bgstesobjectweapbindings.cpp:31
namespace f4m_141446900 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

class TESObjectWEAP : public TESForm
{
};

class TESAmmo : public TESForm
{
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    NiPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSObjectInstanceT)
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
private:
    unsigned int iIndex;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueWeaponFire(TESObjectWEAP* apWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
};

bool TESObjectREFR_IsCellLoaded(TESObjectREFR* apRef);

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

namespace GameScript
{
// src: PC_PDB_2019 0x141446900
void mem_Weapon_Fire(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectWEAP* apSelf, TESObjectREFR* arg1, TESAmmo* arg2)
{
    if (arg1)
    {
        if (TESObjectREFR_IsCellLoaded(arg1))
        {
            Actor* pActor = arg1->cFormType == 0x41 ? static_cast<Actor*>(arg1) : 0;
            TaskQueueInterface_pInstance->QueueWeaponFire(apSelf, arg1, (apSelf && pActor) ? pActor->GetWeaponEquipIndex(apSelf) : BGSEquipIndex_DEFAULT, arg2);
        }
        else
        {
            apVM->PostErrorToLogger("Cannot fire a weapon in an unloaded cell", auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot fire a weapon from a None source"), auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_141446900
