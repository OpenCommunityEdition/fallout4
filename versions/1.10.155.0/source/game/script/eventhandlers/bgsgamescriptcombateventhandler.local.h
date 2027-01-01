#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"

class BGSProjectile;
class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
class EffectSetting;
class TESForm;
class TESObjectREFR;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; struct IObjectHandlePolicy; }
namespace GameScript { namespace Internal { class HitRegistrationList; class MagicEffectApplyRegistrationList; class RadiationDamageRegistrationList; }}

namespace GameScript {

namespace `anonymous-namespace' {

class HitFilter {
public:
    HitFilter(unsigned __int64, const TESForm *, const TESForm *, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, bool);
    HitFilter();
    bool PassesFilter(const TESObjectREFR *, const TESForm *, const BGSProjectile *, bool, bool, bool, bool, const BSScript::IObjectHandlePolicy &) const;
    bool operator==(const GameScript::`anonymous-namespace'::HitFilter &) const;
    bool operator!=(const GameScript::`anonymous-namespace'::HitFilter &) const;
    bool Save(const BSScript::IHandleReaderWriter &, BSStorage &) const;
    bool Load(const BSScript::IHandleReaderWriter &, const BSStorage &);
    unsigned __int64 QCause() const;
    void ChangeCause(unsigned __int64);
private:
    unsigned __int64 hCauseHandle;  // 0x0
    unsigned int uiSourceFormID;  // 0x8
    unsigned int uiProjectileFormID;  // 0xc
    GameScript::CombatEventHandler::BoolFilter ePowerHit;  // 0x10
    GameScript::CombatEventHandler::BoolFilter eSneakHit;  // 0x14
    GameScript::CombatEventHandler::BoolFilter eBashHit;  // 0x18
    GameScript::CombatEventHandler::BoolFilter eBlockHit;  // 0x1c
    bool bMatchFilter;  // 0x20
};

class HitFilterSet : public BSIntrusiveRefCounted {
    HitFilterSet(const GameScript::`anonymous-namespace'::HitFilterSet &);
public:
    HitFilterSet();
    void AddFilter(unsigned __int64, const TESForm *, const TESForm *, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, bool);
    void RemoveFilter(unsigned __int64, const TESForm *, const TESForm *, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, GameScript::CombatEventHandler::BoolFilter, bool);
    bool QEmpty() const;
    bool CheckFilterAndRemove(const TESObjectREFR *, const TESForm *, const BGSProjectile *, bool, bool, bool, bool, const BSScript::IObjectHandlePolicy &);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage &);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void ForceReleaseObject(unsigned __int64);
    void HandleChanged(unsigned __int64, unsigned __int64);
private:
    GameScript::`anonymous-namespace'::HitFilterSet & operator=(const GameScript::`anonymous-namespace'::HitFilterSet &);
    BSTArray<HitFilter, BSTArrayHeapAllocator> Filters;  // 0x8
};

class MagicEffectApplyFilter {
public:
    MagicEffectApplyFilter(unsigned __int64, const TESForm *, bool);
    MagicEffectApplyFilter();
    bool PassesFilter(const TESObjectREFR &, const EffectSetting *, const BSScript::IObjectHandlePolicy &) const;
    bool operator==(const GameScript::`anonymous-namespace'::MagicEffectApplyFilter &) const;
    bool operator!=(const GameScript::`anonymous-namespace'::MagicEffectApplyFilter &) const;
    bool Save(const BSScript::IHandleReaderWriter &, BSStorage &) const;
    bool Load(const BSScript::IHandleReaderWriter &, const BSStorage &);
    unsigned __int64 QCaster() const;
    void ChangeCaster(unsigned __int64);
private:
    unsigned __int64 hCasterHandle;  // 0x0
    unsigned int uiEffectFormID;  // 0x8
    bool bMatchFilter;  // 0xc
};

class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted {
    MagicEffectApplyFilterSet(const GameScript::`anonymous-namespace'::MagicEffectApplyFilterSet &);
public:
    MagicEffectApplyFilterSet();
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
    GameScript::`anonymous-namespace'::MagicEffectApplyFilterSet & operator=(const GameScript::`anonymous-namespace'::MagicEffectApplyFilterSet &);
    BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator> Filters;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace Internal {

class HitRegistrationList : public BSIntrusiveRefCounted {
    HitRegistrationList(const GameScript::Internal::HitRegistrationList &);
public:
    HitRegistrationList();
    void AddRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToRegister, unsigned __int64 ahCauseFilter, const TESForm * apSourceFilter, const TESForm * apProjectileFilter, GameScript::CombatEventHandler::BoolFilter aePowerHitFilter, GameScript::CombatEventHandler::BoolFilter aeSneakHitFilter, GameScript::CombatEventHandler::BoolFilter aeBashHitFilter, GameScript::CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister, unsigned __int64 ahCauseFilter, const TESForm * apSourceFilter, const TESForm * apProjectileFilter, GameScript::CombatEventHandler::BoolFilter aePowerHitFilter, GameScript::CombatEventHandler::BoolFilter aeSneakHitFilter, GameScript::CombatEventHandler::BoolFilter aeBashHitFilter, GameScript::CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister);
    bool QEmpty() const;
    void HandleEvent(BSScript::IVirtualMachine & aVM, const TESObjectREFR & aTarget, const TESObjectREFR * apCause, const TESForm * apSource, const BGSProjectile * apProjectile, bool abPowerHit, bool abSneakHit, bool abBashHit, bool abBlockHit, const BSFixedString & arMaterial);
    bool Save(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSStorage & arStorage) const;
    static bool SaveEmpty(BSStorage & arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, const BSStorage & aStorage, bool & arDataValid);
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpEventInformationToLog(const char * apLinePrefix, const unsigned __int64 aEventTarget, unsigned __int64 aObjToFind, const BSFixedString & aScriptName, const BSScript::IVirtualMachine & aVM) const;
private:
    GameScript::Internal::HitRegistrationList & operator=(const GameScript::Internal::HitRegistrationList &);
    BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 0x8
};

class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted {
    MagicEffectApplyRegistrationList(const GameScript::Internal::MagicEffectApplyRegistrationList &);
public:
    MagicEffectApplyRegistrationList();
    void AddRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToRegister, unsigned __int64 ahCasterFilter, const TESForm * apEffectFilter, bool abMatchFilter);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister, unsigned __int64 ahCasterFilter, const TESForm * apEffectFilter, bool abMatchFilter);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister);
    bool QEmpty() const;
    void HandleEvent(BSScript::IVirtualMachine & aVM, const TESObjectREFR & aTarget, const TESObjectREFR & aCaster, const EffectSetting * apEffect);
    bool Save(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSStorage & arStorage) const;
    static bool SaveEmpty(BSStorage & arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, const BSStorage & aStorage, bool & arDataValid);
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpEventInformationToLog(const char * apLinePrefix, const unsigned __int64 aEventTarget, unsigned __int64 aObjToFind, const BSFixedString & aScriptName, const BSScript::IVirtualMachine & aVM) const;
private:
    GameScript::Internal::MagicEffectApplyRegistrationList & operator=(const GameScript::Internal::MagicEffectApplyRegistrationList &);
    BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 0x8
};

class RadiationDamageRegistrationList : public BSIntrusiveRefCounted {
    RadiationDamageRegistrationList(const GameScript::Internal::RadiationDamageRegistrationList &);
public:
    RadiationDamageRegistrationList();
    void AddRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToRegister);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister);
    bool QEmpty() const;
    void HandleEvent(BSScript::IVirtualMachine & aVM, const TESObjectREFR & aTarget, bool abIngested);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage & arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void DumpEventInformationToLog(const char * apLinePrefix, const unsigned __int64 aEventTarget, unsigned __int64 aObjToFind, const BSFixedString & aScriptName, const BSScript::IVirtualMachine & aVM) const;
private:
    GameScript::Internal::RadiationDamageRegistrationList & operator=(const GameScript::Internal::RadiationDamageRegistrationList &);
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> RegistrationSet;  // 0x8
};

}  // namespace Internal

}  // namespace GameScript
