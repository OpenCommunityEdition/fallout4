#include <intrin.h>
#include <string.h>
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESActorBaseData.cpp"

SettingT<GameSettingCollection> TESActorBaseData::iBaseDisposition("iBaseDisposition", 35);
SettingT<GameSettingCollection> TESActorBaseData::fAlignEvilMaxKarma("fAlignEvilMaxKarma", -250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignGoodMinKarma("fAlignGoodMinKarma", 250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryEvilMaxKarma("fAlignVeryEvilMaxKarma", -750.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryGoodMinKarma("fAlignVeryGoodMinKarma", 750.0f);
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);

BGSDefaultObject FallBackLeveledActorBase("FallBackLeveledActorBase_DO", 45,
    "If a leveled actor fails to calculate a base object in game, use this instead.");

TESActorBaseData::TESActorBaseData() {
    actorData.iActorBaseFlags = 0;
    actorData.sXPValueOffset = 0;
    actorData.sLevel = 1;
    actorData.usCalcLevelMin = 0;
    actorData.usCalcLevelMax = 0;
    actorData.usBaseDisposition = iBaseDisposition.Bool();
    pVoiceType = 0;
    pDeathItem = 0;
    pBaseTemplateForm = 0;
    ppTemplateFormA = 0;
    pLegendTemplate = 0;
    pLegendChance = 0;
    actorData.sTemplateUseFlags = 0;
    actorData.sBleedoutOverride = 0;
    iChangeFlags = 0;
}

void TESActorBaseData::InitializeDataComponent() {
    actorData.sXPValueOffset = 0;
    actorData.sLevel = 1;
    actorData.usCalcLevelMin = 0;
    actorData.usCalcLevelMax = 0;
    actorData.iActorBaseFlags = 0;
    unsigned int uiValue = iBaseDisposition.uValue.b;
    pVoiceType = 0;
    pDeathItem = 0;
    pBaseTemplateForm = 0;
    ppTemplateFormA = 0;
    actorData.usBaseDisposition = uiValue;
    pLegendTemplate = 0;
    pLegendChance = 0;
    actorData.sTemplateUseFlags = 0;
    actorData.sBleedoutOverride = 0;
    iChangeFlags = 0;
}

void TESActorBaseData::ClearFactions() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 173);
    FactionsA.Clear();
}

bool TESActorBaseData::QCopiedTemplate() {
    return actorData.sTemplateUseFlags >> 15 != 0;
}

void TESActorBaseData::SetCopiedTemplate(bool abVal) {
    if (abVal)
        actorData.sTemplateUseFlags |= 0x8000;
    else
        actorData.sTemplateUseFlags &= 0x7FFF;
}

void TESActorBaseData::SetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag, bool abVal) {
    if (aeFlag >= TU_TRAITS) {
        if (abVal)
            actorData.sTemplateUseFlags |= 1 << aeFlag;
        else
            actorData.sTemplateUseFlags &= ~(1 << aeFlag);
    }
}

bool TESActorBaseData::GetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) const {
    if (aeFlag >= TU_TRAITS)
        return actorData.sTemplateUseFlags & static_cast<unsigned short>(1 << aeFlag) ? true : false;
    return true;
}

TESForm *TESActorBaseData::QBaseTemplateForm() const {
    return pBaseTemplateForm;
}

TESForm *TESActorBaseData::GetTemplateForm(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) const {
    TESForm *pretform = 0;
    bool bretVal = true;
    if (aeFlag >= TU_TRAITS)
        bretVal = (actorData.sTemplateUseFlags & static_cast<unsigned short>(1 << aeFlag)) != 0;
    if (bretVal) {
        if (ppTemplateFormA)
            pretform = ppTemplateFormA[aeFlag];
        if (!pretform)
            pretform = pBaseTemplateForm;
    }
    return pretform;
}

void TESActorBaseData::SetBaseTemplateForm(TESForm *apTemplate) {
    pBaseTemplateForm = apTemplate;
}

void TESActorBaseData::SetTemplateForm(TESForm *apTemplate, TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) {
    if (aeFlag >= TU_COUNT)
        return;
    if (apTemplate) {
        if (!ppTemplateFormA) {
            ppTemplateFormA = new TESForm *[13];
            BSmemset(ppTemplateFormA, 0, 104);
        }
        ppTemplateFormA[aeFlag] = apTemplate;
        return;
    }
    if (!ppTemplateFormA)
        return;
    ppTemplateFormA[aeFlag] = 0;
    bool bkeep = false;
    for (unsigned int i = 0; i < 13 && !bkeep; ++i)
        bkeep = ppTemplateFormA[i] != 0;
    if (bkeep)
        return;
    TESForm **ppOldForms = ppTemplateFormA;
    delete[] ppOldForms;
    ppTemplateFormA = 0;
}

unsigned short TESActorBaseData::QTemplateUseFlags() {
    return actorData.sTemplateUseFlags;
}

void TESActorBaseData::SetTemplateUseFlags(unsigned short asVal) {
    actorData.sTemplateUseFlags = asVal;
}

bool TESActorBaseData::GetUsesTemplate() const {
    bool btemplated = false;
    if (actorData.sTemplateUseFlags) {
        btemplated = pBaseTemplateForm != 0;
        if (!btemplated) {
            TESForm **pData = ppTemplateFormA;
            if (pData) {
                for (unsigned int i = 0; i < 13 && !btemplated; ++i)
                    btemplated = pData[i] != 0;
            }
        }
    }
    return btemplated;
}

bool TESActorBaseData::IsTemplateLeveled(unsigned int aCheckFlags) const {
    if (actorData.sTemplateUseFlags) {
        if (aCheckFlags == 0xFFFFFFFF && pBaseTemplateForm && pBaseTemplateForm->GetFormTypeAsChar() == 46)
            return true;
        TESForm **slots = ppTemplateFormA;
        bool blev = false;
        if (slots) {
            unsigned int i = 0;
            unsigned int bit = 1;
            for (; i < 13; ++i) {
                if (blev)
                    break;
                blev = (aCheckFlags & bit) > 0 && *slots && (*slots)->GetFormTypeAsChar() == 46;
                bit = _rotl(bit, 1);
                ++slots;
            }
        }
        return blev;
    }
    return false;
}

bool TESActorBaseData::HasCircularTemplateHierarchy(TESActorBase *apBase) {
    static NiTMap<TESForm *, bool> checkedmap(37);
    static int idepth = 0;
    bool bretval = false;
    if (apBase->pBaseTemplateForm || apBase->ppTemplateFormA) {
        ++idepth;
        checkedmap.SetAt(apBase, true);
        auto checktemplatefunc = [&](TESForm *apTemplate) {
            bool bchecked = false;
            if (checkedmap.GetAt(apTemplate, bchecked) && bchecked)
                bretval = true;
            else
                bretval = HasCircularTemplateHierarchy(static_cast<TESActorBase *>(apTemplate));
        };
        if (apBase->pBaseTemplateForm)
            checktemplatefunc(apBase->pBaseTemplateForm);
        if (apBase->ppTemplateFormA) {
            for (unsigned int i = 0; i < 13; ++i) {
                TESActorBase *ptestbase = static_cast<TESActorBase *>(apBase->ppTemplateFormA[i]);
                if (ptestbase)
                    checktemplatefunc(ptestbase);
            }
        }
        --idepth;
        if (idepth == 0)
            checkedmap.RemoveAll();
    }
    return bretval;
}

bool TESActorBaseData::IsActorBaseInTemplateHierarchy(TESActorBase *apCheckBase, TESActorBase *apBase) {
    bool bretval = false;
    TESForm *child = apBase->pBaseTemplateForm;
    if (child) {
        if (child == apCheckBase) {
            bretval = true;
        } else if (child->IsActorBase())
            bretval = IsActorBaseInTemplateHierarchy(apCheckBase, static_cast<TESActorBase *>(child));
    }
    if (apBase->ppTemplateFormA) {
        for (unsigned int i = 0; i < 13; ++i) {
            if (bretval)
                break;
            TESForm *slot = apBase->ppTemplateFormA[i];
            if (slot) {
                if (slot == apCheckBase) {
                    bretval = true;
                } else if (slot->IsActorBase())
                    bretval = IsActorBaseInTemplateHierarchy(apCheckBase, static_cast<TESActorBase *>(slot));
            }
        }
    }
    return bretval;
}

bool TESActorBaseData::IsInCombatantFaction() const {
    bool bretval = false;
    for (const FACTION_RANK &rank : GetFactionRanks()) {
        bretval = rank.pFaction->GetSpecialCombat();
        if (bretval)
            break;
    }
    return bretval;
}

unsigned short TESActorBaseData::GetLevel() const {
    bool pcLevelMult = (static_cast<unsigned int>(actorData.iActorBaseFlags) & 0x80) != 0;
    unsigned short slevel = GetLevelExact();
    if (pcLevelMult) {
        float fmult = slevel * 0.001f;
        TESNPC *npc = static_cast<TESNPC *>(pPlayer->GetObjectReference());
        TESActorBaseData *pPlayerNPC = npc;
        if (pPlayerNPC)
            slevel = static_cast<unsigned short>(pPlayerNPC->GetLevelExact() * fmult);
        if (actorData.usCalcLevelMin && slevel < actorData.usCalcLevelMin)
            return actorData.usCalcLevelMin;
        if (actorData.usCalcLevelMax && slevel > actorData.usCalcLevelMax)
            slevel = actorData.usCalcLevelMax;
    }
    return slevel;
}

void TESActorBaseData::AddChangeFlags(int aiChangeFlags) {
    iChangeFlags |= aiChangeFlags;
}

void TESActorBaseData::RemoveChangeFlags(int aiChangeFlags) {
    iChangeFlags &= ~aiChangeFlags;
}

namespace {

void SetFactionPCAttack(TESFaction *apfac) {
    apfac->SetPCAttack(true);
}

void SetFactionPCMurder(TESFaction *apfac) {
    apfac->SetPCMurder(true);
}

void SetFactionPCAnEnemy(TESFaction *apfac) {
    apfac->SetPCAnEnemy(true, true);
}

}  // namespace

void TESActorBaseData::SetVoiceType(BGSVoiceType *apVoiceType) {
    pVoiceType = apVoiceType;
}
