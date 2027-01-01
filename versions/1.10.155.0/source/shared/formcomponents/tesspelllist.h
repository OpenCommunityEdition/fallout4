#pragma once
#include "bscore/memorymanager.h"
#include "shared/formcomponents/baseformcomponent.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class SpellItem;
class TESForm;
class TESLevSpell;
class TESShout;

class TESSpellList : public BaseFormComponent {
public:
    struct SpellData {
        SpellData() : pSpellsA(0), pLevSpellsA(0), pShoutsA(0), uiNumSpells(0), uiNumLevSpells(0), uiNumShouts(0) {}
        ~SpellData() {
            delete[] pSpellsA;
            delete[] pLevSpellsA;
            delete[] pShoutsA;
        }
        SpellItem **pSpellsA;
        TESLevSpell **pLevSpellsA;
        TESShout **pShoutsA;
        unsigned int uiNumSpells;
        unsigned int uiNumLevSpells;
        unsigned int uiNumShouts;
    };
    TESSpellList();
    virtual ~TESSpellList();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    void FreeSpellList();
    bool AddSpell(TESForm *apSpellIn);
    bool AddSpell(TESShout *apSpellIn);
    bool AddSpell(TESLevSpell *apSpellIn);
    bool AddSpell(SpellItem *apSpellIn);
    void RemoveSpell(TESForm *apSpell, bool abMaintainOrder);
    void RemoveSpell(TESShout *apSpell, bool abMaintainOrder);
    void RemoveSpell(TESLevSpell *apSpell, bool abMaintainOrder);
    void RemoveSpell(SpellItem *apSpell, bool abMaintainOrder);
    bool HasSpell(SpellItem *apSpell) const;
    unsigned int QSpellCount() const { return pSpellData ? pSpellData->uiNumSpells : 0; }
    bool HasLeveledSpell(TESLevSpell *apSpell) const;
    unsigned int QLeveledSpellCount() const;
    bool HasShout(TESShout *apShout) const;
    unsigned int QShoutCount() const { return pSpellData ? pSpellData->uiNumShouts : 0; }
    SpellItem *GetSpellItem(unsigned int auiIndex) const {
        return pSpellData ? auiIndex < pSpellData->uiNumSpells ? pSpellData->pSpellsA[auiIndex] : 0 : 0;
    }
    TESLevSpell *GetLeveledSpell(unsigned int auiIndex) const {
        return pSpellData ? auiIndex < pSpellData->uiNumLevSpells ? pSpellData->pLevSpellsA[auiIndex] : 0 : 0;
    }
    TESShout *GetShout(unsigned int auiIndex) const {
        return pSpellData && auiIndex < pSpellData->uiNumShouts ? pSpellData->pShoutsA[auiIndex] : 0;
    }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    void AllocateNewSpellList(unsigned int auiCount) {
        if (!pSpellData)
            pSpellData = new SpellData;
        if (!pSpellData->pSpellsA) {
            pSpellData->pSpellsA = new SpellItem *[auiCount];
            memset(pSpellData->pSpellsA, 0, auiCount * sizeof(SpellItem *));
            pSpellData->uiNumSpells = auiCount;
        }
    }
public:
    template <class Functor>
    void ForEachSpellItem(Functor &arVisitor) {
        if (pSpellData) {
            unsigned int uidone = pSpellData->uiNumSpells;
            for (unsigned int i = 0; i < uidone; ++i) {
                if (arVisitor(pSpellData->pSpellsA[i]) != BSContainer::Continue)
                    i = uidone;
            }
        }
    }
public:
    static const unsigned int uiComponentType = 'LPSC';
private:
    TESSpellList::SpellData *pSpellData;
};
