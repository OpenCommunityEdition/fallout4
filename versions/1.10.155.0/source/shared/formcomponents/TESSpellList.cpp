#include "bscore/memorymanager.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/objects/teslevspell.h"

TESSpellList::TESSpellList() : pSpellData(0) {}

void TESSpellList::InitializeDataComponent() {}

void TESSpellList::ClearDataComponent() {
    SpellData *pSpellData = this->pSpellData;
    if (pSpellData) {
        delete pSpellData;
        this->pSpellData = 0;
    }
}

void TESSpellList::FreeSpellList() {
    SpellData *pSpellData = this->pSpellData;
    if (pSpellData) {
        delete pSpellData;
        this->pSpellData = 0;
    }
}

bool TESSpellList::AddSpell(SpellItem *apSpellIn) {
    bool bresult = false;
    if (apSpellIn && !HasSpell(apSpellIn)) {
        bool bexpandarray = true;
        if (!pSpellData) {
            pSpellData = new SpellData;
        } else if (pSpellData->pSpellsA) {
            for (unsigned int i = 0; i < pSpellData->uiNumSpells; ++i) {
                if (!pSpellData->pSpellsA[i]) {
                    pSpellData->pSpellsA[i] = apSpellIn;
                    bexpandarray = false;
                    i = pSpellData->uiNumSpells;
                }
            }
        }

        if (bexpandarray) {
            SpellItem **ppnewspells = new SpellItem *[pSpellData->uiNumSpells + 1];
            if (pSpellData->pSpellsA) {
                for (unsigned int i = 0; i < pSpellData->uiNumSpells; ++i)
                    ppnewspells[i] = pSpellData->pSpellsA[i];
            }
            ppnewspells[pSpellData->uiNumSpells] = apSpellIn;
            delete[] pSpellData->pSpellsA;
            pSpellData->pSpellsA = ppnewspells;
            ++pSpellData->uiNumSpells;
        }
        bresult = true;
    }
    return bresult;
}

bool TESSpellList::AddSpell(TESShout *apShoutIn) {
    bool bresult = false;
    if (apShoutIn && !HasShout(apShoutIn)) {
        if (!pSpellData)
            pSpellData = new SpellData;
        TESShout **ppnewshouts = new TESShout *[pSpellData->uiNumShouts + 1];
        for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i)
            ppnewshouts[i] = pSpellData->pShoutsA[i];
        ppnewshouts[pSpellData->uiNumShouts] = apShoutIn;
        delete[] pSpellData->pShoutsA;
        pSpellData->pShoutsA = ppnewshouts;
        ++pSpellData->uiNumShouts;
        bresult = true;
    }
    return bresult;
}

bool TESSpellList::HasSpell(SpellItem *apSpell) const {
    bool bresult = false;
    if (pSpellData) {
        for (unsigned int i = 0; i < pSpellData->uiNumSpells; ++i) {
            if (pSpellData->pSpellsA[i] == apSpell) {
                bresult = true;
                i = pSpellData->uiNumSpells;
            }
        }
    }
    return bresult;
}

bool TESSpellList::HasLeveledSpell(TESLevSpell *apSpell) const {
    bool bresult = false;
    if (pSpellData) {
        for (unsigned int i = 0; i < pSpellData->uiNumLevSpells; ++i) {
            if (pSpellData->pLevSpellsA[i] == apSpell) {
                bresult = true;
                i = pSpellData->uiNumLevSpells;
            }
        }
    }
    return bresult;
}

bool TESSpellList::HasShout(TESShout *apShout) const {
    bool bresult = false;
    if (pSpellData) {
        for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i) {
            if (apShout == pSpellData->pShoutsA[i]) {
                bresult = true;
                i = pSpellData->uiNumShouts;
            }
        }
    }
    return bresult;
}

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

void TESSpellList::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    if (!apSaveGameBuffer->GetChangeFlags().CheckFlags(0x10))
        return;
    unsigned int isaveCount = pSpellData ? pSpellData->uiNumSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(isaveCount);
    for (unsigned int i = 0; i < isaveCount; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pSpellsA[i], 0);
    isaveCount = pSpellData ? pSpellData->uiNumLevSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(isaveCount);
    for (unsigned int j = 0; j < isaveCount; ++j)
        apSaveGameBuffer->SaveFormID(pSpellData->pLevSpellsA[j], 0);
    isaveCount = pSpellData ? pSpellData->uiNumShouts : 0;
    apSaveGameBuffer->SaveVariableSizedValue(isaveCount);
    for (unsigned int k = 0; k < isaveCount; ++k)
        apSaveGameBuffer->SaveFormID(pSpellData->pShoutsA[k], 0);
}
