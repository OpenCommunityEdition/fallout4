#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"

class BGSProjectile;
class BSFixedString;
class BSStorage;
class EffectSetting;
class TESForm;
class TESObjectREFR;

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
struct IHandleReaderWriter;
struct IObjectHandlePolicy;
}

namespace GameScript {
namespace Internal {
class HitRegistrationList;
class MagicEffectApplyRegistrationList;
class RadiationDamageRegistrationList;
}}

namespace GameScript {

namespace {

class HitFilter {
public:
    HitFilter(unsigned __int64, const TESForm *, const TESForm *, CombatEventHandler::BoolFilter, CombatEventHandler::BoolFilter,
              CombatEventHandler::BoolFilter, CombatEventHandler::BoolFilter, bool);
    HitFilter();
    bool PassesFilter(const TESObjectREFR *, const TESForm *, const BGSProjectile *, bool, bool, bool, bool,
                      const BSScript::IObjectHandlePolicy &) const;
    bool operator==(const HitFilter &aOther) const {
        return hCauseHandle == aOther.hCauseHandle && uiSourceFormID == aOther.uiSourceFormID &&
               uiProjectileFormID == aOther.uiProjectileFormID && ePowerHit == aOther.ePowerHit && eSneakHit == aOther.eSneakHit &&
               eBashHit == aOther.eBashHit && eBlockHit == aOther.eBlockHit && bMatchFilter == aOther.bMatchFilter;
    }
    bool operator!=(const HitFilter &) const;
    bool Save(const BSScript::IHandleReaderWriter &, BSStorage &) const;
    bool Load(const BSScript::IHandleReaderWriter &, const BSStorage &);
    unsigned __int64 QCause() const;
    void ChangeCause(unsigned __int64 ahNewCause);
private:
    unsigned __int64 hCauseHandle;
    unsigned int uiSourceFormID;
    unsigned int uiProjectileFormID;
    CombatEventHandler::BoolFilter ePowerHit;
    CombatEventHandler::BoolFilter eSneakHit;
    CombatEventHandler::BoolFilter eBashHit;
    CombatEventHandler::BoolFilter eBlockHit;
    bool bMatchFilter;
};

class HitFilterSet : public BSIntrusiveRefCounted {
    HitFilterSet(const HitFilterSet &);
public:
    HitFilterSet() {}
    void AddFilter(unsigned __int64, const TESForm *, const TESForm *, CombatEventHandler::BoolFilter, CombatEventHandler::BoolFilter,
                   CombatEventHandler::BoolFilter, CombatEventHandler::BoolFilter, bool);
    void RemoveFilter(unsigned __int64, const TESForm *, const TESForm *, CombatEventHandler::BoolFilter, CombatEventHandler::BoolFilter,
                      CombatEventHandler::BoolFilter, CombatEventHandler::BoolFilter, bool);
    bool QEmpty() const;
    bool CheckFilterAndRemove(const TESObjectREFR *, const TESForm *, const BGSProjectile *, bool, bool, bool, bool,
                              const BSScript::IObjectHandlePolicy &);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage &);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void ForceReleaseObject(unsigned __int64);
    void HandleChanged(unsigned __int64, unsigned __int64);
private:
    HitFilterSet &operator=(const HitFilterSet &);
    BSTArray<HitFilter> Filters;
};

class MagicEffectApplyFilter {
public:
    MagicEffectApplyFilter(unsigned __int64, const TESForm *, bool);
    MagicEffectApplyFilter();
    bool PassesFilter(const TESObjectREFR &, const EffectSetting *, const BSScript::IObjectHandlePolicy &) const;
    bool operator==(const MagicEffectApplyFilter &aOther) const {
        return hCasterHandle == aOther.hCasterHandle && uiEffectFormID == aOther.uiEffectFormID && bMatchFilter == aOther.bMatchFilter;
    }
    bool operator!=(const MagicEffectApplyFilter &) const;
    bool Save(const BSScript::IHandleReaderWriter &, BSStorage &) const;
    bool Load(const BSScript::IHandleReaderWriter &, const BSStorage &);
    unsigned __int64 QCaster() const;
    void ChangeCaster(unsigned __int64 ahNewCaster);
private:
    unsigned __int64 hCasterHandle;
    unsigned int uiEffectFormID;
    bool bMatchFilter;
};

class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted {
    MagicEffectApplyFilterSet(const MagicEffectApplyFilterSet &);
public:
    MagicEffectApplyFilterSet() {}
    void AddFilter(unsigned __int64, const TESForm *, bool);
    void RemoveFilter(unsigned __int64, const TESForm *, bool);
    bool QEmpty() const;
    bool CheckFilterAndRemove(const TESObjectREFR &, const EffectSetting *, const BSScript::IObjectHandlePolicy &);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage &);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void ForceReleaseObject(unsigned __int64);
    void HandleChanged(unsigned __int64, unsigned __int64);
private:
    MagicEffectApplyFilterSet &operator=(const MagicEffectApplyFilterSet &);
    BSTArray<MagicEffectApplyFilter> Filters;
};

}  // namespace

namespace Internal {

class HitRegistrationList : public BSIntrusiveRefCounted {
    HitRegistrationList(const HitRegistrationList &);
public:
    HitRegistrationList() {}
    void AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister, unsigned __int64 ahCauseFilter,
                         const TESForm *apSourceFilter, const TESForm *apProjectileFilter, CombatEventHandler::BoolFilter aePowerHitFilter,
                         CombatEventHandler::BoolFilter aeSneakHitFilter, CombatEventHandler::BoolFilter aeBashHitFilter,
                         CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister, unsigned __int64 ahCauseFilter,
                            const TESForm *apSourceFilter, const TESForm *apProjectileFilter,
                            CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                            CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                            bool abMatchFilter);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object> &apObjToUnregister) {
        RegistrationMap.Remove(apObjToUnregister);
    }
    bool QEmpty() const { return RegistrationMap.QSize() == 0; }
    void HandleEvent(BSScript::IVirtualMachine &aVM, const TESObjectREFR &aTarget, const TESObjectREFR *apCause, const TESForm *apSource,
                     const BGSProjectile *apProjectile, bool abPowerHit, bool abSneakHit, bool abBashHit, bool abBlockHit,
                     const BSFixedString &arMaterial);
    bool Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
              BSStorage &arStorage) const;
    static bool SaveEmpty(BSStorage &arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
              const BSStorage &aStorage, bool &arDataValid);
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aEventTarget, unsigned __int64 aObjToFind,
                                   const BSFixedString &aScriptName, const BSScript::IVirtualMachine &aVM) const;
private:
    HitRegistrationList &operator=(const HitRegistrationList &);
    BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>, BSTDefaultScatterTable> RegistrationMap;
};

class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted {
    MagicEffectApplyRegistrationList(const MagicEffectApplyRegistrationList &);
public:
    MagicEffectApplyRegistrationList() {}
    void AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister, unsigned __int64 ahCasterFilter,
                         const TESForm *apEffectFilter, bool abMatchFilter);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister, unsigned __int64 ahCasterFilter,
                            const TESForm *apEffectFilter, bool abMatchFilter);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object> &apObjToUnregister) {
        RegistrationMap.Remove(apObjToUnregister);
    }
    bool QEmpty() const { return RegistrationMap.QSize() == 0; }
    void HandleEvent(BSScript::IVirtualMachine &aVM, const TESObjectREFR &aTarget, const TESObjectREFR &aCaster,
                     const EffectSetting *apEffect);
    bool Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
              BSStorage &arStorage) const;
    static bool SaveEmpty(BSStorage &arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
              const BSStorage &aStorage, bool &arDataValid);
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aEventTarget, unsigned __int64 aObjToFind,
                                   const BSFixedString &aScriptName, const BSScript::IVirtualMachine &aVM) const;
private:
    MagicEffectApplyRegistrationList &operator=(const MagicEffectApplyRegistrationList &);
    BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>, BSTDefaultScatterTable> RegistrationMap;
};

class RadiationDamageRegistrationList : public BSIntrusiveRefCounted {
    RadiationDamageRegistrationList(const RadiationDamageRegistrationList &);
public:
    RadiationDamageRegistrationList() {}
    void AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object> &apObjToUnregister) {
        RegistrationSet.RemoveElement(apObjToUnregister);
    }
    bool QEmpty() const { return RegistrationSet.QSize() == 0; }
    void HandleEvent(BSScript::IVirtualMachine &aVM, const TESObjectREFR &aTarget, bool abIngested);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage &arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aEventTarget, unsigned __int64 aObjToFind,
                                   const BSFixedString &aScriptName, const BSScript::IVirtualMachine &aVM) const;
private:
    RadiationDamageRegistrationList &operator=(const RadiationDamageRegistrationList &);
    BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> RegistrationSet;
};

}  // namespace Internal

}  // namespace GameScript
