#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class TESForm;
class TESHitEvent;
struct BGSRadiationDamageEvent;
struct TESMagicEffectApplyEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { class CombatEventHandler; }
namespace GameScript { namespace Internal { class HitRegistrationList; class MagicEffectApplyRegistrationList; class RadiationDamageRegistrationList; }}

namespace GameScript {

class CombatEventHandler : public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESHitEvent>, private BSTEventSink<TESMagicEffectApplyEvent>, private BSTEventSink<BGSRadiationDamageEvent> {
public:
    enum BoolFilter {
        FILTER_DO_NOT_CARE,
        FILTER_TRUE_ONLY,
        FILTER_FALSE_ONLY,
        FILTER_COUNT,
    };
private:
    CombatEventHandler(const CombatEventHandler &);
public:
    CombatEventHandler();
    virtual ~CombatEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage, unsigned short aLoadVersion, bool &arDataValid);
    void RegisterForHitEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget, unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter, const TESForm *apProjectileFilter, BoolFilter aePowerHitFilter, BoolFilter aeSneakHitFilter, BoolFilter aeBashHitFilter, BoolFilter aeBlockHitFilter, bool abMatchFilter);
    void UnregisterForHitEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget, unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter, const TESForm *apProjectileFilter, BoolFilter aePowerHitFilter, BoolFilter aeSneakHitFilter, BoolFilter aeBashHitFilter, BoolFilter aeBlockHitFilter, bool abMatchFilter);
    void UnregisterForAllHitEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget);
    bool ValidHitTarget(unsigned __int64 ahTarget);
    bool ValidHitCauseFilter(unsigned __int64 ahFilter);
    bool ValidHitSourceFilter(const TESForm *apFilter);
    bool ValidHitProjectileFilter(const TESForm *apFilter);
    void RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter, bool abMatchFilter);
    void UnregisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter, bool abMatchFilter);
    void UnregisterForAllMagicEffectApplyEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget);
    bool ValidMagicEffectApplyTarget(unsigned __int64 ahTarget);
    bool ValidMagicEffectApplyCasterFilter(unsigned __int64 ahFilter);
    bool ValidMagicEffectApplyEffectFilter(const TESForm *apFilter);
    void RegisterForRadiationDamageEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget);
    void UnregisterForRadiationDamageEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahTarget);
    void UnregisterForAllRadiationDamageEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    bool ValidRadiationDamageTarget(unsigned __int64 ahTarget);
    virtual BSEventNotifyControl ProcessEvent(const BGSRadiationDamageEvent &, BSTEventSource<BGSRadiationDamageEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESMagicEffectApplyEvent &, BSTEventSource<TESMagicEffectApplyEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent &, BSTEventSource<TESHitEvent> *);
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, const BSScript::IVirtualMachine &aVM) const;
private:
    CombatEventHandler &operator=(const CombatEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock HitLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> HitEvents;
    BSSpinLock MagicEffectApplyLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MagicEffectApplyEvents;
    BSSpinLock RadiationDamageLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RadiationDamageEvents;
};

}  // namespace GameScript
