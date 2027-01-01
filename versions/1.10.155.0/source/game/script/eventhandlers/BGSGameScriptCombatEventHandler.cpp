#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.local.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptCombatEventHandler.cpp"

namespace GameScript { namespace {

const BSFixedString sOnHitEventC("OnHit");
const BSFixedString sOnMagicEffectApplyEventC("OnMagicEffectApply");
const BSFixedString sOnRadiationDamageEventC("OnRadiationDamage");

// Without a list: whether the form is the one of the filter, or belongs to it if that is a faction or a keyword.
//# shared/formcomponents/bgskeywordform.h
//# shared/tesforms/world/tesobjectrefr.h
//# game/ai/actor.h
//# shared/extradata/extradatalist.h
//# shared/tesforms/character/tesactorbase.h
bool SimpleFormPassesFilter(const TESForm &aFormToCheck, const TESForm *apFormToCheckAgainst) {
    bool bRetVal = apFormToCheckAgainst != 0;
    if (bRetVal) {
        const unsigned int uiFormIDToCheckAgainst = apFormToCheckAgainst->GetFormID();
        bRetVal = aFormToCheck.GetFormID() == uiFormIDToCheckAgainst;

        if (!bRetVal) {
            switch (apFormToCheckAgainst->GetFormType()) {
            case FACT_ID: {
                const Actor *const pActor = aFormToCheck.IsActor();
                if (pActor)
                    bRetVal = pActor->IsInFaction(static_cast<const TESFaction *>(apFormToCheckAgainst));
                break;
            }
            case KYWD_ID: {
                const TESObjectREFR *const pRefr = aFormToCheck.IsReference();
                if (pRefr)
                    bRetVal = pRefr->HasKeywordDirect(static_cast<const BGSKeyword *>(apFormToCheckAgainst));
                if (!bRetVal) {
                    const BGSKeywordForm *const pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&aFormToCheck);
                    if (pKeywordForm)
                        bRetVal = pKeywordForm->HasKeyword(static_cast<const BGSKeyword *>(apFormToCheckAgainst), 0);
                }
                break;
            }
            default: {
                const TESObjectREFR *const pRefr = aFormToCheck.IsReference();
                if (pRefr) {
                    TESActorBase *const pLeveledBase = pRefr->QExtra().GetLevCreaOriginalBase();
                    bRetVal = pLeveledBase && pLeveledBase->GetFormID() == uiFormIDToCheckAgainst;
                    if (!bRetVal) {
                        TESBoundObject *const pBase = pRefr->GetObjectReference();
                        bRetVal = pBase && pBase->GetFormID() == uiFormIDToCheckAgainst;
                    }
                }
                break;
            }
            }
        }
    }
    return bRetVal;
}

inline bool FormPassesFilter(const TESForm *apFormToCheck, const TESForm *apFormToCheckAgainst) {
    bool bRetVal = apFormToCheckAgainst == 0;
    if (!bRetVal && apFormToCheck) {
        if (apFormToCheckAgainst->GetFormType() == FLST_ID) {
            const BGSListForm *const pListForm = static_cast<const BGSListForm *>(apFormToCheckAgainst);
            pListForm->ForEachIDAndItemInList(
                [&bRetVal, &apFormToCheck](unsigned int, const TESForm *apForm) -> BSContainer::ForEachResult {
                    bRetVal = SimpleFormPassesFilter(*apFormToCheck, apForm);
                    return bRetVal ? BSContainer::Stop : BSContainer::Continue;
                });
        } else {
            bRetVal = SimpleFormPassesFilter(*apFormToCheck, apFormToCheckAgainst);
        }
    }
    return bRetVal;
}

// The filter can also be an alias, which the reference has to be in.
//# shared/tesforms/character/tesquest.h
//# shared/tesforms/character/bgsrefalias.h
//# shared/tesforms/character/bgsrefcollectionalias.h
//# bsmain/bspointerhandlemanager.h
bool FormPassesFilter(const TESForm *apFormToCheck, unsigned __int64 ahFormToCheckAgainst,
                      const BSScript::IObjectHandlePolicy &aHandlePolicy) {
    bool bRetVal = ahFormToCheckAgainst == aHandlePolicy.EmptyHandle();
    if (!bRetVal && apFormToCheck) {
        const TESForm *const pForm =
            static_cast<const TESForm *>(aHandlePolicy.GetObjectForHandle(TESForm::uiTypeID, ahFormToCheckAgainst));
        if (pForm) {
            bRetVal = FormPassesFilter(apFormToCheck, pForm);
        } else {
            const TESObjectREFR *const pRef = apFormToCheck->IsReference();
            if (pRef) {
                unsigned int eHandleType = 0;
                if (aHandlePolicy.GetHandleType(ahFormToCheckAgainst, eHandleType)) {
                    if (eHandleType == BGSRefAlias::uiTypeID) {
                        const BGSRefAlias *const pAlias = static_cast<const BGSRefAlias *>(
                            aHandlePolicy.GetObjectForHandle(BGSRefAlias::uiTypeID, ahFormToCheckAgainst));
                        TESQuest *const pQuest = pAlias ? pAlias->QOwningQuest() : 0;
                        if (pQuest) {
                            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pAliasedObj(
                                pQuest->GetAliasedRef(pAlias->QID()));
                            if (pAliasedObj)
                                bRetVal = pAliasedObj->GetFormID() == pRef->GetFormID();
                        }
                    } else if (eHandleType == BGSRefCollectionAlias::uiTypeID) {
                        const BGSRefCollectionAlias *const pAlias = static_cast<const BGSRefCollectionAlias *>(
                            aHandlePolicy.GetObjectForHandle(BGSRefCollectionAlias::uiTypeID, ahFormToCheckAgainst));
                        TESQuest *const pQuest = pAlias ? pAlias->QOwningQuest() : 0;
                        if (pQuest) {
                            TESObjectREFR *pNonConstRef = TESForm::GetFormByNumericID(pRef->GetFormID())->IsReference();
                            bRetVal = pQuest->FindRefInCollectionAlias(*pAlias, *pNonConstRef) != 0xFFFFFFFF;
                        }
                    }
                }
            }
        }
    }
    return bRetVal;
}

bool BoolPassesFilter(bool abValue, CombatEventHandler::BoolFilter aeFilter) {
    return aeFilter == CombatEventHandler::FILTER_DO_NOT_CARE || (abValue && aeFilter == CombatEventHandler::FILTER_TRUE_ONLY) ||
           (!abValue && aeFilter == CombatEventHandler::FILTER_FALSE_ONLY);
}

// Takes an object out of the list of one target, or out of all lists if there is no target.
template <class T>
void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget,
                            const BSScript::IObjectHandlePolicy &aHandlePolicy,
                            BSTHashMap<unsigned __int64, BSTSmartPointer<T>, BSTDefaultScatterTable> &arMap) {
    if (ahTarget != aHandlePolicy.EmptyHandle()) {
        BSTSmartPointer<T> pList;
        if (arMap.GetAt(ahTarget, pList)) {
            bool bCleanup = pList == 0;
            if (!bCleanup) {
                pList->RemoveAllRegistrations(apObject);
                bCleanup = pList->QEmpty();
            }
            if (bCleanup)
                arMap.Remove(ahTarget);
        }
    } else {
        arMap.ConditionalRemove(
            [&apObject](unsigned __int64, const BSTSmartPointer<T> &apList, bool &arbRemove) -> BSContainer::ForEachResult {
                arbRemove = true;
                if (apList) {
                    apList->RemoveAllRegistrations(apObject);
                    arbRemove = apList->QEmpty();
                }
                return BSContainer::Continue;
            });
    }
}

unsigned __int64 HitFilter::QCause() const {
    return hCauseHandle;
}

void HitFilter::ChangeCause(unsigned __int64 aNewCause) {
    hCauseHandle = aNewCause;
}

HitFilter::HitFilter()
    : uiSourceFormID(0), uiProjectileFormID(0), ePowerHit(CombatEventHandler::FILTER_DO_NOT_CARE),
      eSneakHit(CombatEventHandler::FILTER_DO_NOT_CARE), eBashHit(CombatEventHandler::FILTER_DO_NOT_CARE),
      eBlockHit(CombatEventHandler::FILTER_DO_NOT_CARE), bMatchFilter(true) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    hCauseHandle = pVM->GetObjectHandlePolicy().EmptyHandle();
}

HitFilter::HitFilter(unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter, const TESForm *apProjectileFilter,
                     CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                     CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter)
    : hCauseHandle(ahCauseFilter), uiSourceFormID(apSourceFilter ? apSourceFilter->GetFormID() : 0),
      uiProjectileFormID(apProjectileFilter ? apProjectileFilter->GetFormID() : 0), ePowerHit(aePowerHitFilter),
      eSneakHit(aeSneakHitFilter), eBashHit(aeBashHitFilter), eBlockHit(aeBlockHitFilter), bMatchFilter(abMatchFilter) {}

bool HitFilter::Save(const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    bool bRetVal = aHandleReaderWriter.WriteHandle(arStorage, hCauseHandle);
    bRetVal = bRetVal && WriteFormIDToSave(arStorage, uiSourceFormID);
    bRetVal = bRetVal && WriteFormIDToSave(arStorage, uiProjectileFormID);
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(ePowerHit)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(eSneakHit)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(eBashHit)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(eBlockHit)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(bMatchFilter ? 1 : 0)) == BSStorageDefs::NONE;
    return bRetVal;
}

bool HitFilter::Load(const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage) {
    bool bRetVal = aHandleReaderWriter.ReadHandle(aStorage, hCauseHandle);
    bRetVal = bRetVal && ReadFormIDFromSave(aStorage, uiSourceFormID);
    bRetVal = bRetVal && ReadFormIDFromSave(aStorage, uiProjectileFormID);

    auto readBoolFilter = [&bRetVal, &aStorage]() -> CombatEventHandler::BoolFilter {
        CombatEventHandler::BoolFilter eReadBoolValue = CombatEventHandler::FILTER_DO_NOT_CARE;
        if (bRetVal) {
            unsigned char bFilterBoolValue = 0;
            bRetVal = aStorage.Read(bFilterBoolValue) == BSStorageDefs::NONE && bFilterBoolValue < CombatEventHandler::FILTER_COUNT;
            if (bRetVal)
                eReadBoolValue = static_cast<CombatEventHandler::BoolFilter>(bFilterBoolValue);
        }
        return eReadBoolValue;
    };

    ePowerHit = readBoolFilter();
    eSneakHit = readBoolFilter();
    eBashHit = readBoolFilter();
    eBlockHit = readBoolFilter();

    unsigned char bMatch = 0;
    bRetVal = bRetVal && aStorage.Read(bMatch) == BSStorageDefs::NONE;
    bMatchFilter = bMatch != 0;
    return bRetVal;
}

bool HitFilterSet::QEmpty() const {
    return Filters.QSize() == 0;
}

void HitFilterSet::AddFilter(unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter, const TESForm *apProjectileFilter,
                             CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                             CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                             bool abMatchFilter) {
    HitFilter newFilter(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter,
                        aeBlockHitFilter, abMatchFilter);
    AddUnique(Filters, newFilter);
}

void HitFilterSet::RemoveFilter(unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter, const TESForm *apProjectileFilter,
                                CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                                CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                                bool abMatchFilter) {
    HitFilter filterToRemove(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter,
                             aeBlockHitFilter, abMatchFilter);
    Filters.ConditionalRemove(
        [&filterToRemove](const HitFilter &aFilter, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = aFilter == filterToRemove;
            return arbRemove ? BSContainer::Stop : BSContainer::Continue;
        },
        true);
}

bool HitFilterSet::CheckFilterAndRemove(const TESObjectREFR *apCause, const TESForm *apSource, const BGSProjectile *apProjectile,
                                        bool abPowerHit, bool abSneakHit, bool abBashHit, bool abBlockHit,
                                        const BSScript::IObjectHandlePolicy &aHandlePolicy) {
    bool bRetVal = false;
    Filters.ConditionalRemove(
        [&bRetVal, &apCause, &apSource, &apProjectile, &abPowerHit, &abSneakHit, &abBashHit, &abBlockHit,
         &aHandlePolicy](const HitFilter &aFilter, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = bRetVal =
                aFilter.PassesFilter(apCause, apSource, apProjectile, abPowerHit, abSneakHit, abBashHit, abBlockHit, aHandlePolicy);
            return arbRemove ? BSContainer::Stop : BSContainer::Continue;
        },
        true);
    return bRetVal;
}

bool HitFilterSet::Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                        BSStorage &arStorage) const {
    bool bRetVal = arStorage.Write(Filters.QSize()) == BSStorageDefs::NONE;

    if (bRetVal) {
        Filters.ForEach([&bRetVal, &aHandleReaderWriter, &arStorage](const HitFilter &aFilter) -> BSContainer::ForEachResult {
            bRetVal = aFilter.Save(aHandleReaderWriter, arStorage);
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        });
    }
    return bRetVal;
}

bool HitFilterSet::SaveEmpty(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

bool HitFilterSet::Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                        const BSStorage &aStorage, bool &) {
    unsigned int filterCount = 0;
    bool retVal = aStorage.Read(filterCount) == BSStorageDefs::NONE;

    Filters.Clear(true);
    for (unsigned int curFilter = 0; retVal && curFilter < filterCount; ++curFilter) {
        HitFilter newFilter;
        retVal = newFilter.Load(aHandleReaderWriter, aStorage);
        if (retVal)
            Filters.Add(newFilter);
    }
    return retVal;
}

void HitFilterSet::ForceReleaseObject(unsigned __int64 aObject) {
    Filters.ConditionalRemove([aObject](const HitFilter &aFilter, bool &arRemove) -> BSContainer::ForEachResult {
        arRemove = aFilter.QCause() == aObject;

        return BSContainer::Continue;
    });
}

void HitFilterSet::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    Filters.ForEach([aOldHandle, aNewHandle](HitFilter &arFilter) -> BSContainer::ForEachResult {
        if (arFilter.QCause() == aOldHandle)
            arFilter.ChangeCause(aNewHandle);

        return BSContainer::Continue;
    });
}

unsigned __int64 MagicEffectApplyFilter::QCaster() const {
    return hCasterHandle;
}

void MagicEffectApplyFilter::ChangeCaster(unsigned __int64 aNewCaster) {
    hCasterHandle = aNewCaster;
}

MagicEffectApplyFilter::MagicEffectApplyFilter() : uiEffectFormID(0), bMatchFilter(true) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    hCasterHandle = pVM->GetObjectHandlePolicy().EmptyHandle();
}

MagicEffectApplyFilter::MagicEffectApplyFilter(unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter, bool abMatchFilter)
    : hCasterHandle(ahCasterFilter), uiEffectFormID(apEffectFilter ? apEffectFilter->GetFormID() : 0), bMatchFilter(abMatchFilter) {}

bool MagicEffectApplyFilter::PassesFilter(const TESObjectREFR &aCaster, const EffectSetting *apEffect,
                                          const BSScript::IObjectHandlePolicy &aHandlePolicy) const {
    bool bRetVal = FormPassesFilter(&aCaster, hCasterHandle, aHandlePolicy) &&
                   FormPassesFilter(apEffect, TESForm::GetFormByNumericID(uiEffectFormID));
    if (bMatchFilter)
        return bRetVal;
    else
        return !bRetVal;
}

bool MagicEffectApplyFilter::Save(const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    bool bRetVal = aHandleReaderWriter.WriteHandle(arStorage, hCasterHandle);
    bRetVal = bRetVal && WriteFormIDToSave(arStorage, uiEffectFormID);
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(bMatchFilter ? 1 : 0)) == BSStorageDefs::NONE;
    return bRetVal;
}

bool MagicEffectApplyFilter::Load(const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage) {
    bool bRetVal = aHandleReaderWriter.ReadHandle(aStorage, hCasterHandle);
    bRetVal = bRetVal && ReadFormIDFromSave(aStorage, uiEffectFormID);
    unsigned char bMatch = 0;
    bRetVal = bRetVal && aStorage.Read(bMatch) == BSStorageDefs::NONE;
    bMatchFilter = bMatch != 0;
    return bRetVal;
}

bool MagicEffectApplyFilterSet::QEmpty() const {
    return Filters.QSize() == 0;
}

void MagicEffectApplyFilterSet::AddFilter(unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter, bool abMatchFilter) {
    MagicEffectApplyFilter newFilter(ahCasterFilter, apEffectFilter, abMatchFilter);
    AddUnique(Filters, newFilter);
}

void MagicEffectApplyFilterSet::RemoveFilter(unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter, bool abMatchFilter) {
    MagicEffectApplyFilter filterToRemove(ahCasterFilter, apEffectFilter, abMatchFilter);
    Filters.ConditionalRemove(
        [&filterToRemove](const MagicEffectApplyFilter &aFilter, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = aFilter == filterToRemove;
            return arbRemove ? BSContainer::Stop : BSContainer::Continue;
        },
        true);
}

bool MagicEffectApplyFilterSet::CheckFilterAndRemove(const TESObjectREFR &aCaster, const EffectSetting *apEffect,
                                                     const BSScript::IObjectHandlePolicy &aHandlePolicy) {
    bool bRetVal = false;
    Filters.ConditionalRemove(
        [&bRetVal, &aCaster, &apEffect, &aHandlePolicy](const MagicEffectApplyFilter &aFilter,
                                                        bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = bRetVal = aFilter.PassesFilter(aCaster, apEffect, aHandlePolicy);
            return arbRemove ? BSContainer::Stop : BSContainer::Continue;
        },
        true);
    return bRetVal;
}

bool MagicEffectApplyFilterSet::Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                                     BSStorage &arStorage) const {
    bool bRetVal = arStorage.Write(Filters.QSize()) == BSStorageDefs::NONE;

    if (bRetVal) {
        Filters.ForEach(
            [&bRetVal, &aHandleReaderWriter, &arStorage](const MagicEffectApplyFilter &aFilter) -> BSContainer::ForEachResult {
                bRetVal = aFilter.Save(aHandleReaderWriter, arStorage);
                return bRetVal ? BSContainer::Continue : BSContainer::Stop;
            });
    }
    return bRetVal;
}

bool MagicEffectApplyFilterSet::SaveEmpty(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

bool MagicEffectApplyFilterSet::Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                                     const BSStorage &aStorage, bool &) {
    unsigned int filterCount = 0;
    bool retVal = aStorage.Read(filterCount) == BSStorageDefs::NONE;

    Filters.Clear(true);
    for (unsigned int curFilter = 0; retVal && curFilter < filterCount; ++curFilter) {
        MagicEffectApplyFilter newFilter;
        retVal = newFilter.Load(aHandleReaderWriter, aStorage);
        if (retVal)
            Filters.Add(newFilter);
    }
    return retVal;
}

void MagicEffectApplyFilterSet::ForceReleaseObject(unsigned __int64 aObject) {
    Filters.ConditionalRemove([aObject](const MagicEffectApplyFilter &aFilter, bool &arRemove) -> BSContainer::ForEachResult {
        arRemove = aFilter.QCaster() == aObject;

        return BSContainer::Continue;
    });
}

void MagicEffectApplyFilterSet::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    Filters.ForEach([aOldHandle, aNewHandle](MagicEffectApplyFilter &arFilter) -> BSContainer::ForEachResult {
        if (arFilter.QCaster() == aOldHandle)
            arFilter.ChangeCaster(aNewHandle);

        return BSContainer::Continue;
    });
}

void OutputEventRegistrationToLog(const char *apLinePrefix, const char *apEventType, const unsigned __int64 aEventTarget,
                                  const BSTSmartPointer<BSScript::Object> &aspRegisteredObj, const BSScript::IVirtualMachine &aVM) {
    aVM.GetErrorLogger().PostError(
        [apLinePrefix, apEventType, aEventTarget, &aspRegisteredObj, &aVM](BSFixedString &arMessage) {
            char pObjName[1024];
            aspRegisteredObj->CastToString(pObjName, sizeof(pObjName), false);

            BSFixedString eventSourceName;
            aVM.GetObjectHandlePolicy().ConvertHandleToString(aEventTarget, eventSourceName);

            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%s%s is registered for %s events from %s", apLinePrefix, pObjName, apEventType, eventSourceName.QString());

            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);
}

}}  // namespace GameScript

namespace GameScript { namespace Internal {

void HitRegistrationList::AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister, unsigned __int64 ahCauseFilter,
                                          const TESForm *apSourceFilter, const TESForm *apProjectileFilter,
                                          CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                                          CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                                          bool abMatchFilter) {
    AddToMapAndCall(RegistrationMap, apObjToRegister, [&ahCauseFilter, &apSourceFilter, &apProjectileFilter, &aePowerHitFilter,
                                                       &aeSneakHitFilter, &aeBashHitFilter, &aeBlockHitFilter,
                                                       &abMatchFilter](const BSTSmartPointer<HitFilterSet> &apFilterSet) {
        apFilterSet->AddFilter(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter,
                               aeBlockHitFilter, abMatchFilter);
    });
}

void HitRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister, unsigned __int64 ahCauseFilter,
                                             const TESForm *apSourceFilter, const TESForm *apProjectileFilter,
                                             CombatEventHandler::BoolFilter aePowerHitFilter,
                                             CombatEventHandler::BoolFilter aeSneakHitFilter,
                                             CombatEventHandler::BoolFilter aeBashHitFilter,
                                             CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter) {
    GetFromMapCallAndClear(RegistrationMap, apObjToUnregister, [&ahCauseFilter, &apSourceFilter, &apProjectileFilter, &aePowerHitFilter,
                                                                &aeSneakHitFilter, &aeBashHitFilter, &aeBlockHitFilter,
                                                                &abMatchFilter](const BSTSmartPointer<HitFilterSet> &apFilterSet) {
        apFilterSet->RemoveFilter(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter,
                                  aeBlockHitFilter, abMatchFilter);
    });
}

void HitRegistrationList::HandleEvent(BSScript::IVirtualMachine &aVM, const TESObjectREFR &aTarget, const TESObjectREFR *apCause,
                                      const TESForm *apSource, const BGSProjectile *apProjectile, bool abPowerHit, bool abSneakHit,
                                      bool abBashHit, bool abBlockHit, const BSFixedString &arMaterial) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 988);
    RegistrationMap.ConditionalRemove(
        [&apCause, &apSource, &apProjectile, &abPowerHit, &abSneakHit, &abBashHit, &abBlockHit, &aVM, &aTarget, &arMaterial](
            const BSTSmartPointer<BSScript::Object> &apObj, const BSTSmartPointer<HitFilterSet> &apFilterSet,
            bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = true;
            if (apFilterSet) {
                if (apFilterSet->CheckFilterAndRemove(apCause, apSource, apProjectile, abPowerHit, abSneakHit, abBashHit, abBlockHit,
                                                      aVM.GetObjectHandlePolicy())) {
                    aVM.DispatchMethodCall(apObj, sOnHitEventC, [&aTarget, &aVM, &apCause, &apSource, &apProjectile, &abPowerHit,
                                                                 &abSneakHit, &abBashHit, &abBlockHit, &arMaterial](
                        BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 998);

                        arArgs.SetSize(9);

                        arArgs[0] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(&aTarget, aVM);
                        arArgs[1] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(apCause, aVM);
                        arArgs[2] = BSScript::TypeTraits<const TESForm *>::CreateVarFromValue(apSource, aVM);
                        arArgs[3] = BSScript::TypeTraits<const BGSProjectile *>::CreateVarFromValue(apProjectile, aVM);
                        arArgs[4] = BSScript::TypeTraits<bool>::CreateVarFromValue(abPowerHit, aVM);
                        arArgs[5] = BSScript::TypeTraits<bool>::CreateVarFromValue(abSneakHit, aVM);
                        arArgs[6] = BSScript::TypeTraits<bool>::CreateVarFromValue(abBashHit, aVM);
                        arArgs[7] = BSScript::TypeTraits<bool>::CreateVarFromValue(abBlockHit, aVM);
                        arArgs[8] = BSScript::TypeTraits<const BSFixedString &>::CreateVarFromValue(arMaterial, aVM);
                        return true;
                    });
                }
                arbRemove = apFilterSet->QEmpty();
            }
            return BSContainer::Continue;
        });
}

bool HitRegistrationList::Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                               BSStorage &arStorage) const {
    return SaveMap(RegistrationMap, SortBySaveIDFunctor(aSaveLoadInterface),
        [&arStorage, &aSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &apObj) -> bool {
            return arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObj.GetPtr())) == BSStorageDefs::NONE;
        },
        aSaveLoadInterface, aHandleReaderWriter, arStorage);
}

bool HitRegistrationList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptyMap(arStorage);
}

bool HitRegistrationList::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                               const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1059);
    return LoadMap(
        RegistrationMap,
        [&aStorage, &aSaveLoadInterface](BSTSmartPointer<BSScript::Object> &arpObj, bool &arKeyValid) -> bool {
            unsigned __int64 uiObjectID = 0;
            bool bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
            if (bRetVal) {
                if (!aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, arpObj)) {
                    arKeyValid = false;

                    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
                    QGlobalScriptVM(pVM);
                    pVM->PostErrorToLogger(
                        [&uiObjectID](BSFixedString &arsError) {
                            BSStaticStringT<1024> sBuffer;
                            sBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding hit registrations", uiObjectID);
                            arsError << sBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            return bRetVal;
        },
        aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
}

void HitRegistrationList::ForceReleaseObject(unsigned __int64 aObject) {
    ForceReleaseObjectMap(aObject, RegistrationMap);
}

void HitRegistrationList::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    HandleChangedMap(aOldHandle, aNewHandle, RegistrationMap);
}

void HitRegistrationList::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aEventTarget,
                                                    unsigned __int64 aObjToFind, const BSFixedString &aScriptName,
                                                    const BSScript::IVirtualMachine &aVM) const {
    RegistrationMap.ForEach([apLinePrefix, aEventTarget, aObjToFind, &aScriptName,
                             &aVM](
                                 const BSTSmartPointer<BSScript::Object> &aspRegisteredObj,
                                 const BSTSmartPointer<HitFilterSet> &) -> BSContainer::ForEachResult {
        if (aspRegisteredObj && aspRegisteredObj->GetHandle() == aObjToFind) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspRegisteredObj))
                OutputEventRegistrationToLog(apLinePrefix, "hit", aEventTarget, aspRegisteredObj, aVM);
        }
        return BSContainer::Continue;
    });
}

void MagicEffectApplyRegistrationList::AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister,
                                                       unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter, bool abMatchFilter) {
    AddToMapAndCall(RegistrationMap, apObjToRegister, [&ahCasterFilter, &apEffectFilter,
                                                       &abMatchFilter](
        const BSTSmartPointer<MagicEffectApplyFilterSet> &apFilterSet) {
        apFilterSet->AddFilter(ahCasterFilter, apEffectFilter, abMatchFilter);
    });
}

void MagicEffectApplyRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister,
                                                          unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter,
                                                          bool abMatchFilter) {
    GetFromMapCallAndClear(RegistrationMap, apObjToUnregister, [&ahCasterFilter, &apEffectFilter,
                                                                &abMatchFilter](
        const BSTSmartPointer<MagicEffectApplyFilterSet> &apFilterSet) {
        apFilterSet->RemoveFilter(ahCasterFilter, apEffectFilter, abMatchFilter);
    });
}

void MagicEffectApplyRegistrationList::HandleEvent(BSScript::IVirtualMachine &aVM, const TESObjectREFR &aTarget,
                                                   const TESObjectREFR &aCaster, const EffectSetting *apEffect) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1194);
    RegistrationMap.ConditionalRemove(
        [&aCaster, &apEffect, &aVM, &aTarget](
            const BSTSmartPointer<BSScript::Object> &apObj, const BSTSmartPointer<MagicEffectApplyFilterSet> &apFilterSet,
            bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = true;
            if (apFilterSet) {
                if (apFilterSet->CheckFilterAndRemove(aCaster, apEffect, aVM.GetObjectHandlePolicy())) {
                    aVM.DispatchMethodCall(apObj, sOnMagicEffectApplyEventC, [&aTarget, &aVM, &aCaster, &apEffect](
                        BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1205);

                        arArgs.SetSize(3);

                        arArgs[0] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(&aTarget, aVM);
                        arArgs[1] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(&aCaster, aVM);
                        arArgs[2] = BSScript::TypeTraits<const EffectSetting *>::CreateVarFromValue(apEffect, aVM);
                        return true;
                    });
                }
                arbRemove = apFilterSet->QEmpty();
            }
            return BSContainer::Continue;
        });
}

bool MagicEffectApplyRegistrationList::Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                            const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                                            BSStorage &arStorage) const {
    return SaveMap(RegistrationMap, SortBySaveIDFunctor(aSaveLoadInterface),
        [&arStorage, &aSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &apObj) -> bool {
            return arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObj.GetPtr())) == BSStorageDefs::NONE;
        },
        aSaveLoadInterface, aHandleReaderWriter, arStorage);
}

bool MagicEffectApplyRegistrationList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptyMap(arStorage);
}

bool MagicEffectApplyRegistrationList::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                            const BSScript::IHandleReaderWriter &aHandleReaderWriter,
                                            const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1254);
    return LoadMap(
        RegistrationMap,
        [&aStorage, &aSaveLoadInterface](BSTSmartPointer<BSScript::Object> &arpObj, bool &arKeyValid) -> bool {
            unsigned __int64 uiObjectID = 0;
            bool bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
            if (bRetVal) {
                if (!aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, arpObj)) {
                    arKeyValid = false;

                    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
                    QGlobalScriptVM(pVM);
                    pVM->PostErrorToLogger(
                        [&uiObjectID](BSFixedString &arsError) {
                            BSStaticStringT<1024> sBuffer;
                            sBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding magic effect apply registrations",
                                            uiObjectID);
                            arsError << sBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            return bRetVal;
        },
        aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
}

void MagicEffectApplyRegistrationList::ForceReleaseObject(unsigned __int64 aObject) {
    ForceReleaseObjectMap(aObject, RegistrationMap);
}

void MagicEffectApplyRegistrationList::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    HandleChangedMap(aOldHandle, aNewHandle, RegistrationMap);
}

void MagicEffectApplyRegistrationList::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aEventTarget,
                                                                 unsigned __int64 aObjToFind, const BSFixedString &aScriptName,
                                                                 const BSScript::IVirtualMachine &aVM) const {
    RegistrationMap.ForEach([apLinePrefix, aEventTarget, aObjToFind, &aScriptName,
                             &aVM](
                                 const BSTSmartPointer<BSScript::Object> &aspRegisteredObj,
                                 const BSTSmartPointer<MagicEffectApplyFilterSet> &) -> BSContainer::ForEachResult {
        if (aspRegisteredObj && aspRegisteredObj->GetHandle() == aObjToFind) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspRegisteredObj))
                OutputEventRegistrationToLog(apLinePrefix, "magic effect apply", aEventTarget, aspRegisteredObj, aVM);
        }
        return BSContainer::Continue;
    });
}

void RadiationDamageRegistrationList::AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister) {
    RegistrationSet.AddElement(apObjToRegister);
}

void RadiationDamageRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister) {
    RegistrationSet.RemoveElement(apObjToUnregister);
}

void RadiationDamageRegistrationList::HandleEvent(BSScript::IVirtualMachine &aVM, const TESObjectREFR &aTarget, bool abIngested) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1370);
    RegistrationSet.ForEach([&aVM, &aTarget, &abIngested](const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
        if (apObj) {
            aVM.DispatchMethodCall(
                apObj, sOnRadiationDamageEventC, [&aTarget, &aVM, &abIngested](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1378);

                    arArgs.SetSize(2);

                    arArgs[0] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(&aTarget, aVM);
                    arArgs[1] = BSScript::TypeTraits<bool>::CreateVarFromValue(abIngested, aVM);
                    return true;
                });
        }
        return BSContainer::Continue;
    });
    RegistrationSet.Clear(false);
}

bool RadiationDamageRegistrationList::Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &,
                                               BSStorage &arStorage) const {
    return SaveSet(
        RegistrationSet, SortBySaveIDFunctor(aSaveLoadInterface),
        [&arStorage, &aSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
            return arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObj.GetPtr())) == BSStorageDefs::NONE ? BSContainer::Continue
                                                                                                         : BSContainer::Stop;
        },
        arStorage);
}

bool RadiationDamageRegistrationList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptySet(arStorage);
}

bool RadiationDamageRegistrationList::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &,
                                               const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1423);
    return LoadSet(
        RegistrationSet,
        [&aStorage, &aSaveLoadInterface](BSTSmartPointer<BSScript::Object> &arpObj, bool &arValueValid) -> bool {
            unsigned __int64 uiObjectID = 0;
            bool bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
            if (bRetVal) {
                if (!aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, arpObj)) {
                    arValueValid = false;

                    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
                    QGlobalScriptVM(pVM);
                    pVM->PostErrorToLogger(
                        [&uiObjectID](BSFixedString &arsError) {
                            BSStaticStringT<1024> sBuffer;
                            sBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding radiation damage registrations",
                                            uiObjectID);
                            arsError << sBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            return bRetVal;
        },
        aStorage, arDataValid);
}

void RadiationDamageRegistrationList::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aEventTarget,
                                                                unsigned __int64 aObjToFind, const BSFixedString &aScriptName,
                                                                const BSScript::IVirtualMachine &aVM) const {
    RegistrationSet.ForEach([apLinePrefix, aEventTarget, aObjToFind, &aScriptName,
                             &aVM](const BSTSmartPointer<BSScript::Object> &aspRegisteredObj) -> BSContainer::ForEachResult {
        if (aspRegisteredObj && aspRegisteredObj->GetHandle() == aObjToFind) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspRegisteredObj))
                OutputEventRegistrationToLog(apLinePrefix, "radiation", aEventTarget, aspRegisteredObj, aVM);
        }
        return BSContainer::Continue;
    });
}

}}  // namespace GameScript::Internal

namespace GameScript {

CombatEventHandler::CombatEventHandler() {
    QGlobalScriptVM(pVM);
}

CombatEventHandler::~CombatEventHandler() {}

void CombatEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events::RegisterForHit(this);
    TESObjectREFR_Events::RegisterForMagicEffectApply(this);
    TESObjectREFR_Events::RegisterForRadiationDamage(this);
}

void CombatEventHandler::UnregisterForAllGameEvents() {
    TESObjectREFR_Events::UnregisterForHit(this);
    TESObjectREFR_Events::UnregisterForMagicEffectApply(this);
    TESObjectREFR_Events::UnregisterForRadiationDamage(this);
}

void CombatEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1501);

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        HitEvents.Clear(false);
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        MagicEffectApplyEvents.Clear(false);
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        RadiationDamageEvents.Clear(false);
    }
}

bool CombatEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                  const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1523);

    auto handleCompare = [](unsigned __int64 ahHandleA, unsigned __int64 ahHandleB) -> __int64 {
        return ahHandleA - ahHandleB;
    };
    auto handleSave = [&aHandleReaderWriter, &arStorage](unsigned __int64 ahHandle) -> bool {
        return aHandleReaderWriter.WriteHandle(arStorage, ahHandle);
    };

    bool bRetVal = true;
    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        bRetVal = SaveMap(HitEvents, handleCompare, handleSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    if (bRetVal) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        bRetVal = SaveMap(MagicEffectApplyEvents, handleCompare, handleSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    if (bRetVal) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        bRetVal = SaveMap(RadiationDamageEvents, handleCompare, handleSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    return bRetVal;
}

bool CombatEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                  const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage,
                                  unsigned short aLoadVersion, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1561);

    auto handleLoad = [&aHandleReaderWriter, &aStorage](unsigned __int64 &arhHandle, bool &) -> bool {
        return aHandleReaderWriter.ReadHandle(aStorage, arhHandle);
    };

    bool bRetVal = true;
    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        bRetVal = LoadMap(HitEvents, handleLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    if (bRetVal) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        bRetVal = LoadMap(MagicEffectApplyEvents, handleLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    if (bRetVal && aLoadVersion >= 4) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        bRetVal = LoadMap(RadiationDamageEvents, handleLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    return bRetVal;
}

void CombatEventHandler::RegisterForHitEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget,
                                             unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter,
                                             const TESForm *apProjectileFilter, BoolFilter aePowerHitFilter, BoolFilter aeSneakHitFilter,
                                             BoolFilter aeBashHitFilter, BoolFilter aeBlockHitFilter, bool abMatchFilter) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1602);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        AddToMapAndCall(HitEvents, ahTarget, [&apObject, &ahCauseFilter, &apSourceFilter, &apProjectileFilter, &aePowerHitFilter,
                                              &aeSneakHitFilter, &aeBashHitFilter, &aeBlockHitFilter, &abMatchFilter](
            const BSTSmartPointer<Internal::HitRegistrationList> &apHitList) {
            apHitList->AddRegistration(apObject, ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter,
                                       aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
        });
    }
}

void CombatEventHandler::UnregisterForHitEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget,
                                               unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter,
                                               const TESForm *apProjectileFilter, BoolFilter aePowerHitFilter, BoolFilter aeSneakHitFilter,
                                               BoolFilter aeBashHitFilter, BoolFilter aeBlockHitFilter, bool abMatchFilter) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1628);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        GetFromMapCallAndClear(HitEvents, ahTarget, [&apObject, &ahCauseFilter, &apSourceFilter, &apProjectileFilter, &aePowerHitFilter,
                                                     &aeSneakHitFilter, &aeBashHitFilter, &aeBlockHitFilter, &abMatchFilter](
            const BSTSmartPointer<Internal::HitRegistrationList> &apHitList) {
            apHitList->RemoveRegistration(apObject, ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter,
                                          aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
        });
    }
}

void CombatEventHandler::UnregisterForAllHitEvents(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1644);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        UnregisterForAllEvents(apObject, ahTarget, pVM->GetObjectHandlePolicy(), HitEvents);
    }
}

bool CombatEventHandler::ValidHitTarget(unsigned __int64 ahTarget) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    bool bRetVal = ahTarget != rHandlePolicy.EmptyHandle();
    if (bRetVal) {
        bRetVal = rHandlePolicy.HandleIsType(TESObjectREFR::uiTypeID, ahTarget) ||
                  rHandlePolicy.HandleIsType(BGSRefAlias::uiTypeID, ahTarget) ||
                  rHandlePolicy.HandleIsType(BGSRefCollectionAlias::uiTypeID, ahTarget);
    }
    return bRetVal;
}

bool CombatEventHandler::ValidHitCauseFilter(unsigned __int64 ahFilter) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    bool bRetVal = ahFilter == rHandlePolicy.EmptyHandle();
    if (!bRetVal) {
        const TESForm *const pForm = static_cast<const TESForm *>(rHandlePolicy.GetObjectForHandle(TESForm::uiTypeID, ahFilter));
        if (pForm) {
            // a list, or something that a reference can be or belong to
            ENUM_FORM_ID uiFormType = pForm->GetFormType();
            bRetVal = uiFormType == FLST_ID || uiFormType == KYWD_ID || uiFormType == FACT_ID || pForm->IsBoundObject() ||
                      pForm->IsReference() != 0;
        } else {
            unsigned int eHandleType = 0;
            if (rHandlePolicy.GetHandleType(ahFilter, eHandleType))
                bRetVal = eHandleType == BGSRefAlias::uiTypeID || eHandleType == BGSRefCollectionAlias::uiTypeID;
        }
    }
    return bRetVal;
}

bool CombatEventHandler::ValidHitSourceFilter(const TESForm *apFilter) {
    bool bRetVal = apFilter == 0;
    if (!bRetVal) {
        ENUM_FORM_ID uiFormType = apFilter->GetFormType();
        bRetVal = uiFormType == FLST_ID || uiFormType == KYWD_ID || uiFormType == WEAP_ID || uiFormType == SPEL_ID ||
                  uiFormType == ENCH_ID || uiFormType == ALCH_ID || uiFormType == INGR_ID || uiFormType == EXPL_ID;
    }
    return bRetVal;
}

bool CombatEventHandler::ValidHitProjectileFilter(const TESForm *apFilter) {
    bool bRetVal = apFilter == 0;
    if (!bRetVal) {
        ENUM_FORM_ID uiFormType = apFilter->GetFormType();
        bRetVal = uiFormType == FLST_ID || uiFormType == KYWD_ID || uiFormType == PROJ_ID;
    }
    return bRetVal;
}

void CombatEventHandler::RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget,
                                                          unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter,
                                                          bool abMatchFilter) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1738);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        AddToMapAndCall(MagicEffectApplyEvents, ahTarget, [&apObject, &ahCasterFilter, &apEffectFilter, &abMatchFilter](
            const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList> &apEffectList) {
            apEffectList->AddRegistration(apObject, ahCasterFilter, apEffectFilter, abMatchFilter);
        });
    }
}

void CombatEventHandler::UnregisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget,
                                                            unsigned __int64 ahCasterFilter, const TESForm *apEffectFilter,
                                                            bool abMatchFilter) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1758);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        GetFromMapCallAndClear(MagicEffectApplyEvents, ahTarget, [&apObject, &ahCasterFilter, &apEffectFilter, &abMatchFilter](
            const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList> &apEffectList) {
            apEffectList->RemoveRegistration(apObject, ahCasterFilter, apEffectFilter, abMatchFilter);
        });
    }
}

void CombatEventHandler::UnregisterForAllMagicEffectApplyEvents(const BSTSmartPointer<BSScript::Object> &apObject,
                                                                unsigned __int64 ahTarget) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1774);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        UnregisterForAllEvents(apObject, ahTarget, pVM->GetObjectHandlePolicy(), MagicEffectApplyEvents);
    }
}

bool CombatEventHandler::ValidMagicEffectApplyTarget(unsigned __int64 ahTarget) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    bool bRetVal = ahTarget != rHandlePolicy.EmptyHandle();
    if (bRetVal) {
        bRetVal = rHandlePolicy.HandleIsType(TESObjectREFR::uiTypeID, ahTarget) ||
                  rHandlePolicy.HandleIsType(BGSRefAlias::uiTypeID, ahTarget) ||
                  rHandlePolicy.HandleIsType(BGSRefCollectionAlias::uiTypeID, ahTarget);
    }
    return bRetVal;
}

bool CombatEventHandler::ValidMagicEffectApplyCasterFilter(unsigned __int64 ahFilter) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    bool bRetVal = ahFilter == rHandlePolicy.EmptyHandle();
    if (!bRetVal) {
        const TESForm *const pForm = static_cast<const TESForm *>(rHandlePolicy.GetObjectForHandle(TESForm::uiTypeID, ahFilter));
        if (pForm) {
            // a list, or something that a reference can be or belong to
            ENUM_FORM_ID uiFormType = pForm->GetFormType();
            bRetVal = uiFormType == FLST_ID || uiFormType == KYWD_ID || uiFormType == FACT_ID || pForm->IsBoundObject() ||
                      pForm->IsReference() != 0;
        } else {
            unsigned int eHandleType = 0;
            if (rHandlePolicy.GetHandleType(ahFilter, eHandleType))
                bRetVal = eHandleType == BGSRefAlias::uiTypeID || eHandleType == BGSRefCollectionAlias::uiTypeID;
        }
    }
    return bRetVal;
}

bool CombatEventHandler::ValidMagicEffectApplyEffectFilter(const TESForm *apFilter) {
    bool bRetVal = apFilter == 0;
    if (!bRetVal) {
        ENUM_FORM_ID uiFormType = apFilter->GetFormType();
        bRetVal = uiFormType == FLST_ID || uiFormType == KYWD_ID || uiFormType == MGEF_ID;
    }
    return bRetVal;
}

void CombatEventHandler::RegisterForRadiationDamageEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1846);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        AddToMapAndCall(RadiationDamageEvents, ahTarget, [&apObject](
            const BSTSmartPointer<Internal::RadiationDamageRegistrationList> &apDamageList) {
            apDamageList->AddRegistration(apObject);
        });
    }
}

void CombatEventHandler::UnregisterForRadiationDamageEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahTarget) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1862);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        GetFromMapCallAndClear(RadiationDamageEvents, ahTarget, [&apObject](
            const BSTSmartPointer<Internal::RadiationDamageRegistrationList> &apDamageList) {
            apDamageList->RemoveRegistration(apObject);
        });
    }
}

void CombatEventHandler::UnregisterForAllRadiationDamageEvents(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1877);
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        const BSScript::IObjectHandlePolicy &handlePolicy = pVM->GetObjectHandlePolicy();
        UnregisterForAllEvents(apObject, handlePolicy.EmptyHandle(), handlePolicy, RadiationDamageEvents);
    }
}

bool CombatEventHandler::ValidRadiationDamageTarget(unsigned __int64 ahTarget) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    bool bRetVal = ahTarget != rHandlePolicy.EmptyHandle();
    if (bRetVal) {
        bRetVal = rHandlePolicy.HandleIsType(Actor::uiTypeID, ahTarget) ||
                  rHandlePolicy.HandleIsType(BGSRefAlias::uiTypeID, ahTarget) ||
                  rHandlePolicy.HandleIsType(BGSRefCollectionAlias::uiTypeID, ahTarget);
    }
    return bRetVal;
}

BSEventNotifyControl CombatEventHandler::ProcessEvent(const TESMagicEffectApplyEvent &arEvt, BSTEventSource<TESMagicEffectApplyEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1969);

    const TESObjectREFR &rTarget = *arEvt.hTarget;
    const TESObjectREFR &rCaster = *arEvt.hCaster;
    const EffectSetting *pEffect = 0;
    if (arEvt.uiMagicEffectFormID) {
        TESForm *const pTemp = TESForm::GetFormByNumericID(arEvt.uiMagicEffectFormID);
        if (pTemp && pTemp->GetFormType() == MGEF_ID)
            pEffect = static_cast<EffectSetting *>(pTemp);
    }

    const BSScript::IObjectHandlePolicy &handlePolicy = pVM->GetObjectHandlePolicy();
    unsigned __int64 hTargetHandle = handlePolicy.GetHandleForObject(rTarget.GetFormType(), &rTarget);

    auto dispatchFunctor = [this, &rTarget, &rCaster,
                            &pEffect](const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList> &apEffectList) {
        apEffectList->HandleEvent(*pVM, rTarget, rCaster, pEffect);
    };
    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        GetFromMapCallAndClear(MagicEffectApplyEvents, hTargetHandle, dispatchFunctor);

        // the lists of the aliases that the target is in get the event, too
        if (rTarget.HasAlias()) {
            DispatchAndClean<Internal::MagicEffectApplyRegistrationList> aliasFunctor(
                handlePolicy, MagicEffectApplyEvents, dispatchFunctor);
            rTarget.ForEachAlias(aliasFunctor);
        }
    }
    return Continue;
}

BSEventNotifyControl CombatEventHandler::ProcessEvent(const BGSRadiationDamageEvent &arEvt, BSTEventSource<BGSRadiationDamageEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2010);

    const TESObjectREFR &rTarget = *arEvt.hRef;

    const BSScript::IObjectHandlePolicy &handlePolicy = pVM->GetObjectHandlePolicy();
    const unsigned __int64 hTargetHandle = handlePolicy.GetHandleForObject(rTarget.GetFormType(), &rTarget);

    auto dispatchFunctor = [this, &rTarget, &arEvt](const BSTSmartPointer<Internal::RadiationDamageRegistrationList> &apEffectList) {
        apEffectList->HandleEvent(*pVM, rTarget, arEvt.bIngested);
    };
    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        GetFromMapCallAndClear(RadiationDamageEvents, hTargetHandle, dispatchFunctor);

        // the lists of the aliases that the target is in get the event, too
        if (rTarget.HasAlias()) {
            DispatchAndClean<Internal::RadiationDamageRegistrationList> aliasFunctor(handlePolicy, RadiationDamageEvents, dispatchFunctor);
            rTarget.ForEachAlias(aliasFunctor);
        }
    }
    return Continue;
}

void CombatEventHandler::ForceReleaseObject(unsigned __int64 aObject) {
    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        ForceReleaseObjectMap(aObject, HitEvents);
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        ForceReleaseObjectMap(aObject, MagicEffectApplyEvents);
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        RadiationDamageEvents.ConditionalRemove(
            [aObject](unsigned __int64 aTarget, const BSTSmartPointer<Internal::RadiationDamageRegistrationList> &,
                      bool &arRemove) -> BSContainer::ForEachResult {
                arRemove = aTarget == aObject;
                return BSContainer::Continue;
            });
    }
}

void CombatEventHandler::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        HandleChangedMap(aOldHandle, aNewHandle, HitEvents);
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        HandleChangedMap(aOldHandle, aNewHandle, MagicEffectApplyEvents);
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        BSTSmartPointer<Internal::RadiationDamageRegistrationList> spList;
        if (RadiationDamageEvents.GetAt(aOldHandle, spList)) {
            RadiationDamageEvents.Remove(aOldHandle);
            if (spList)
                RadiationDamageEvents.SetAt(aNewHandle, spList);
        }
    }
}

void CombatEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                   const BSScript::IVirtualMachine &aVM) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    aVM.GetErrorLogger().PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sCombat Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(HitLock);
        HitEvents.ForEach([&indentedPrefix, aObject, &aScriptName,
                           &aVM](
                unsigned __int64 aHitTarget, const BSTSmartPointer<Internal::HitRegistrationList> &aspList)
                -> BSContainer::ForEachResult {
            if (aspList)
                aspList->DumpEventInformationToLog(indentedPrefix.QString(), aHitTarget, aObject, aScriptName, aVM);
            return BSContainer::Continue;
        });
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(MagicEffectApplyLock);
        MagicEffectApplyEvents.ForEach([&indentedPrefix, aObject, &aScriptName,
                                        &aVM](
                unsigned __int64 aEffectTarget, const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList> &aspList)
                -> BSContainer::ForEachResult {
            if (aspList)
                aspList->DumpEventInformationToLog(indentedPrefix.QString(), aEffectTarget, aObject, aScriptName, aVM);
            return BSContainer::Continue;
        });
    }

    {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(RadiationDamageLock);
        RadiationDamageEvents.ForEach([&indentedPrefix, aObject, &aScriptName,
                                       &aVM](
                unsigned __int64 aDamageTarget, const BSTSmartPointer<Internal::RadiationDamageRegistrationList> &aspList)
                -> BSContainer::ForEachResult {
            if (aspList)
                aspList->DumpEventInformationToLog(indentedPrefix.QString(), aDamageTarget, aObject, aScriptName, aVM);
            return BSContainer::Continue;
        });
    }
}

}  // namespace GameScript
