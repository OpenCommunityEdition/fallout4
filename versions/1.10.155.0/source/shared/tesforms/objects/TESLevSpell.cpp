#include "bscore/bstarrayalg.inl"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/spellitem.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/teslevspell.h"

namespace MagicSystem { MagicSystem::School MagicSkillToSchool(const ActorValueInfo *apSkill); }

TESLevSpell::~TESLevSpell() {
    TESForm::ClearData();
}

void TESLevSpell::CalculateCurrentForm(MagicSystem::School aeSchool, unsigned short asLevel, TESForm *&apOutForm,
    unsigned short &asOutCount, bool abRecurse) {
    apOutForm = 0;
    asOutCount = 0;
    unsigned char chancenone = GetChanceNone();
    if (chancenone && static_cast<int>(BSRandom::UnsignedInt(0xFFFFFFFF) % 100) < static_cast<int>(chancenone))
        return;
    unsigned int uifirstvalid = 0xFFFFFFFF;
    unsigned short uslastvalid = 0;
    unsigned char ucvalidcount = 1;
    LEVELED_OBJECT *plist = GetLeveledList();
    for (unsigned int ui = 0; ui < ucBaseListCount; ++ui) {
        MagicItem *pmagicItem = dynamic_cast<MagicItem *>(plist[ui].pForm);
        unsigned short usthislevel = plist[ui].sLevel;
        if (usthislevel > asLevel || (pmagicItem && MagicSystem::MagicSkillToSchool(pmagicItem->GetAssociatedSkill()) != aeSchool))
            break;
        if (usthislevel > uslastvalid && (!uslastvalid || !GetCalcAllBelow())) {
            ucvalidcount = 1;
            uifirstvalid = ui;
            uslastvalid = usthislevel;
        } else {
            ++ucvalidcount;
        }
    }
    if (uifirstvalid > 255)
        return;
    LEVELED_OBJECT &obj = plist[uifirstvalid + BSRandom::UnsignedInt(0xFFFFFFFF) % ucvalidcount];
    TESForm *poutform = obj.pForm;
    unsigned short usoutcount = obj.sCount;
    TESLevSpell *plevlist = dynamic_cast<TESLevSpell *>(poutform);
    if (plevlist && abRecurse) {
        TESForm *psubform = 0;
        unsigned short ussubcount = 0;
        plevlist->CalculateCurrentForm(aeSchool, asLevel, psubform, ussubcount, abRecurse);
        poutform = psubform;
        usoutcount *= ussubcount;
    }
    apOutForm = poutform;
    asOutCount = usoutcount;
}

SpellItem *TESLevSpell::GetLeveledSpell(MagicSystem::School aeSchool, short asLevel) {
    TESForm *pForm = 0;
    unsigned short usValue;
    CalculateCurrentForm(aeSchool, asLevel, pForm, usValue, true);
    if (pForm)
        return dynamic_cast<SpellItem *>(pForm);
    return 0;
}

bool TESLevSpell::GetCanContainFormsOfType(ENUM_FORM_ID aucType) const {
    return aucType == SPEL_ID || aucType == LVSP_ID;
}

void TESLevSpell::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESLeveledList::SaveGame(apSaveGameBuffer);
}

void TESLevSpell::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESLeveledList::LoadGame(apLoadGameBuffer);
}

void TESLevSpell::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    TESLeveledList::Revert(apLoadGameBuffer);
}
