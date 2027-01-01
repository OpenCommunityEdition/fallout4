#include "bscore/bsscraparray.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/controlmap.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/ai/powerarmor.h"
#include "game/interface/uiutils.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

namespace { extern const ActorValueInfo *pSPECIAL_ActorValues[7]; }
namespace UIUtils { extern NiAVObject *pScreenTarget; }
namespace UIUtils { extern bool bMouseOverScreen; }
namespace UIUtils { extern float fMouseScreenX; }
namespace UIUtils { extern float fMouseScreenY; }
namespace UIUtils { extern float fRefractionOffsetX; }
namespace UIUtils { extern float fRefractionOffsetY; }
namespace nsUIUtils {
extern const TESBoundObject *pModdedObject;
}
namespace nsUIUtils {
extern const TBO_InstanceData *pModdedInstanceData;
}
namespace { bool HasNullMods(TESObjectREFR *apWorkbenchRef, TESObjectREFR *apInventoryRef, const BGSInventoryItem &arItem, BGSAttachParentArray *apArray); }

namespace {

bool PlayerHasWeapons(TESObjectREFR *apWorkbenchRef) {
    bool bhasWeap = false;
    pPlayer->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        bhasWeap = arItem.QObject()->GetFormType() == WEAP_ID;
        if (bhasWeap) {
            BGSAttachParentArray *parray = arItem.QObject()->GetFormComponentT<BGSAttachParentArray>();
            if (!parray || !parray->QSize())
                bhasWeap = false;
            else
                bhasWeap = HasNullMods(apWorkbenchRef, pPlayer, arItem, parray);
        }
        return bhasWeap ? BSContainer::Stop : BSContainer::Continue;
    });
    return bhasWeap;
}

bool ReferenceHasArmor(TESObjectREFR *apInventoryRef, bool aPowerArmor, TESObjectREFR *apWorkbenchRef) {
    bool bhasArmor = false;
    apInventoryRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        bhasArmor = arItem.QObject()->GetFormType() == ARMO_ID;
        BGSAttachParentArray *parray = bhasArmor ? arItem.QObject()->GetFormComponentT<BGSAttachParentArray>() : nullptr;
        if (parray && parray->QSize())
            bhasArmor = HasNullMods(apWorkbenchRef, apInventoryRef, arItem, parray);
        else
            bhasArmor = false;
        if (bhasArmor) {
            TESObjectARMO *parmo = static_cast<TESObjectARMO *>(arItem.QObject());
            bhasArmor = aPowerArmor == parmo->HasKeyword(PowerArmor::GetArmorKeyword(), nullptr);
        }
        return bhasArmor ? BSContainer::Stop : BSContainer::Continue;
    });
    return bhasArmor;
}

}  // namespace

namespace UIUtils {

bool ShouldShowModSlot(const BGSKeyword *apKeyword, const BGSInventoryItem *apItem, const BGSInventoryItem::Stack *apStack,
                       const BSScrapArray<NiPointer<TESObjectREFR> > &arLooseModContainersA) {
    bool bretVal = false;
    arLooseModContainersA.ForEach([&](const NiPointer<TESObjectREFR> &arspContainerRef) -> BSContainer::ForEachResult {
        if (arspContainerRef) {
            arspContainerRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESBoundObject *pobj = arItem.QObject();
                if (pobj && pobj->IsLooseMod()) {
                    TESDataHandler::QInstance().ForEachFormOfType(OMOD_ID, [&](const TESForm *apForm) -> BSContainer::ForEachResult {
                        const BGSMod::Attachment::Mod *pmod = static_cast<const BGSMod::Attachment::Mod *>(apForm);
                        bool canBeUsedOnForm = pmod->CanBeUsedOnForm(apItem->QObject(), apItem->QTopStack().QExtra());
                        bretVal = pmod->GetLooseMod() == pobj && pmod->QAttachPoint().GetKeyword() == apKeyword;
                        return canBeUsedOnForm && bretVal ? BSContainer::Stop : BSContainer::Continue;
                    });
                } else {
                    return BSContainer::Stop;
                }
                return bretVal ? BSContainer::Stop : BSContainer::Continue;
            });
        }
        return bretVal ? BSContainer::Stop : BSContainer::Continue;
    });

    if (!bretVal) {
        auto lambda = [&](TESForm *apForm) -> BSContainer::ForEachResult {
            BGSConstructibleObject *precipe = GetFormAsTypeChecked<BGSConstructibleObject>(apForm);
            if (precipe && !precipe->GetDeleted()) {
                TESForm *pcreated = precipe->QCreatedItem();
                if (pcreated && pcreated->GetFormType() == OMOD_ID && apStack) {
                    BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(precipe->QCreatedItem());
                    if (pmod->QAttachPoint().GetKeyword() == apKeyword) {
                        bool busable = true;
                        if (!precipe->QConditions().IsEmpty()) {
                            nsUIUtils::pModdedObject = apItem->QObject();
                            nsUIUtils::pModdedInstanceData = apItem->GetInstanceData(0);
                            ConditionCheckParams params(pPlayer, pPlayer, nullptr);
                            busable = precipe->QConditions().IsTrueForAllButFunction(params, 0x11C0);
                            nsUIUtils::pModdedObject = nullptr;
                            nsUIUtils::pModdedInstanceData = nullptr;
                        }
                        bool canBeUsedOnForm = pmod->CanBeUsedOnForm(apItem->QObject(), apItem->QTopStack().QExtra());
                        bool isNullMod = pmod->HasFilterKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CRAFTING_NULL_MOD)));
                        if (busable && canBeUsedOnForm && !isNullMod)
                            bretVal = true;
                    }
                }
            }
            return bretVal ? BSContainer::Stop : BSContainer::Continue;
        };
        TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, lambda);
    }
    return bretVal;
}

void ShowTrainingMenu(Actor *apTrainer) {}

bool GetButtonFromUserEvent(const BSFixedString &arEventName, BSFixedStringCS &arOutButtonName, unsigned int aInputContextIdx) {
    if (BSInputDeviceManager::QInstance().QUsingGamepad())
        ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_GAMEPAD, aInputContextIdx, arOutButtonName);
    else if (!ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_KEYBOARD, aInputContextIdx, arOutButtonName))
        ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_MOUSE, aInputContextIdx, arOutButtonName);
    return arOutButtonName.QLength() != 0;
}

void GetAllButtonsForUserEvent(const BSFixedString &arEventName, BSFixedStringCS &arOutPCKey, BSFixedStringCS &arOutGamepadButton) {
    if (!ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_KEYBOARD, 0xFFFFFFFF, arOutPCKey))
        ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_MOUSE, 0xFFFFFFFF, arOutPCKey);
    ControlMap::QInstance().GetButtonNameFromUserEvent(arEventName, ID_GAMEPAD, 0xFFFFFFFF, arOutGamepadButton);
}

const ActorValueInfo &GetSPECIALActorValueInfo(unsigned int auiIndex) {
    return *pSPECIAL_ActorValues[auiIndex];
}

const ActorValueInfo &GetSPECIALActorValueInfoByFormID(unsigned int auiActorValueFormID) {
    unsigned int uiindex = 0xFFFFFFFF;
    unsigned int i = 0;
    do {
        if (uiindex != 0xFFFFFFFF)
            break;
        if (pSPECIAL_ActorValues[i]->GetFormID() == auiActorValueFormID)
            uiindex = i;
        ++i;
    } while (i < 7);
    return *pSPECIAL_ActorValues[uiindex];
}

unsigned int GetSPECIALIndex(const ActorValueInfo *apInfo) {
    int iValue = -1;
    const ActorValueInfo **array = pSPECIAL_ActorValues;
    unsigned int i = 0;
    do {
        if (iValue != -1)
            break;
        if (*array == apInfo)
            iValue = i;
        ++i;
        ++array;
    } while (i < 7);
    return iValue;
}

#ifdef BETAVERSION
SettingT<INISettingCollection> bDebugMouseScreenPick("bDebugMouseScreenPick:Interface", false);
#endif

void SetScreenGeometry(NiAVObject *apMouseTarget) {
    pScreenTarget = apMouseTarget;
}

bool GetMouseScreenPos(float &afU, float &afV) {
    afV = 0.0f;
    afU = 0.0f;
    if (!pScreenTarget)
        return false;
    if (MenuCursor::QInstance().QCursorsRegistered()) {
        afU = fMouseScreenX;
        afV = fMouseScreenY;
        return bMouseOverScreen;
    }
    return false;
}

bool GetRefractionOffset(float &aX, float &aY) {
    aY = 0.0f;
    aX = 0.0f;
    if (!pScreenTarget)
        return false;
    if (MenuCursor::QInstance().QCursorsRegistered()) {
        aX = fRefractionOffsetX;
        aY = fRefractionOffsetY;
        return bMouseOverScreen;
    }
    return false;
}

void DisplayMouseScreenPos(IDebugText *apDebugText) {}

}  // namespace UIUtils

UpdateHPGainFunctor::UpdateHPGainFunctor() : fHPGain(0.0f) {}

float UpdateHPGainFunctor::QHPGain() const {
    return fHPGain;
}
