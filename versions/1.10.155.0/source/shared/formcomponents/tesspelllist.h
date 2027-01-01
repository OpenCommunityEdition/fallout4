#pragma once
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
        SpellData();
        ~SpellData();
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
    unsigned int QSpellCount() const;
    bool HasLeveledSpell(TESLevSpell *apSpell) const;
    unsigned int QLeveledSpellCount() const;
    bool HasShout(TESShout *apShout) const;
    unsigned int QShoutCount() const;
    SpellItem *GetSpellItem(unsigned int auiIndex) const;
    TESLevSpell *GetLeveledSpell(unsigned int auiIndex) const;
    TESShout *GetShout(unsigned int auiIndex) const;
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    void AllocateNewSpellList(unsigned int auiCount);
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
