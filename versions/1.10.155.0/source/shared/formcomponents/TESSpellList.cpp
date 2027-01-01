#include "shared/formcomponents/tesspelllist.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/objects/teslevspell.h"

TESSpellList::TESSpellList() : pSpellData(0) {}

void TESSpellList::InitializeDataComponent() {}

void TESSpellList::RemoveSpell(SpellItem *apSpell, bool abMaintainOrder) {
    if (pSpellData) {
        for (unsigned int i = 0; i < pSpellData->uiNumSpells; ++i) {
            if (pSpellData->pSpellsA[i] == apSpell) {
                if (abMaintainOrder) {
                    for (unsigned int j = i; j < pSpellData->uiNumSpells - 1; ++j)
                        pSpellData->pSpellsA[j] = pSpellData->pSpellsA[j + 1];
                } else {
                    pSpellData->pSpellsA[i] = pSpellData->pSpellsA[pSpellData->uiNumSpells - 1];
                }
                i = pSpellData->uiNumSpells--;
            }
        }
    }
}

void TESSpellList::RemoveSpell(TESLevSpell *apSpell, bool abMaintainOrder) {
    if (!pSpellData)
        return;
    for (unsigned int i = 0; i < pSpellData->uiNumLevSpells; ++i) {
        if (pSpellData->pLevSpellsA[i] == apSpell) {
            TESLevSpell **pSlot = &pSpellData->pLevSpellsA[i];
            if (abMaintainOrder) {
                for (unsigned int j = i; j < pSpellData->uiNumLevSpells - 1; ++j) {
                    i = j + 1;
                    pSpellData->pLevSpellsA[j] = pSpellData->pLevSpellsA[i];
                }
            } else {
                *pSlot = pSpellData->pLevSpellsA[pSpellData->uiNumLevSpells - 1];
            }
            i = pSpellData->uiNumLevSpells--;
        }
    }
}

void TESSpellList::RemoveSpell(TESShout *apSpell, bool abMaintainOrder) {
    if (!pSpellData)
        return;
    for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i) {
        if (pSpellData->pShoutsA[i] == apSpell) {
            if (abMaintainOrder) {
                for (unsigned int j = i; j < pSpellData->uiNumShouts - 1; ++j)
                    pSpellData->pShoutsA[j] = pSpellData->pShoutsA[j + 1];
            } else {
                pSpellData->pShoutsA[i] = pSpellData->pShoutsA[pSpellData->uiNumShouts - 1];
            }
            i = pSpellData->uiNumShouts--;
        }
    }
}
