// @f4 0x140167e10
// TESSpellList::LoadGame   tesspelllist.cpp:1350
#include <stddef.h>

class TESForm {
public:
  virtual ~TESForm();
};
class SpellItem : public TESForm {};
class TESLevSpell : public TESForm {};
class TESShout : public TESForm {};
class BGSLoadGameBuffer;
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *, unsigned &);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
class BGSLoadGameBuffer {
public:
  template <class T> T *LoadForm() {
    unsigned formID = 0;
    BGSLoadGameBuffer_LoadFormID(this, formID);
    return dynamic_cast<T *>(TESForm_GetFormByNumericID(formID));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
  char bufferState[0x40];
  unsigned changeFlags;
  bool HasChange(unsigned bit) const { return ((changeFlags >> bit) & 1) != 0; }
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
inline MemoryManager *SpellMemory() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern void op_delete_array(void *);
extern void *op_new_array(size_t);
enum FormAllocation { formArray };
inline void *operator new[](size_t bytes, FormAllocation) {
  return op_new_array(bytes);
}
enum SpellAllocation { spellArray };
inline void *operator new[](size_t bytes, SpellAllocation) {
  return MemoryManager_Allocate(SpellMemory(), bytes, 0, false);
}
inline void FreeSpellArray(void *block) {
  MemoryManager_Deallocate(SpellMemory(), block, false);
}
class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
};
class TESSpellList : public BaseFormComponent {
public:
  struct SpellData {
    SpellItem **spells;
    TESLevSpell **leveledSpells;
    TESShout **shouts;
    unsigned spellCount, leveledSpellCount, shoutCount;
  };
  SpellData *pSpellData;
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140167e20
void TESSpellList::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  if (!apLoadGameBuffer->HasChange(4))
    return;
  unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  if (!count) {
    if (pSpellData) {
      op_delete_array(pSpellData->spells);
      pSpellData->spells = 0;
      pSpellData->spellCount = 0;
    }
  } else {
    if (count != pSpellData->spellCount) {
      op_delete_array(pSpellData->spells);
      pSpellData->spells = new (formArray) SpellItem *[count];
      pSpellData->spellCount = count;
    }
    for (unsigned i = 0; i < count; ++i) {
      SpellItem *&slot = pSpellData->spells[i];
      slot = apLoadGameBuffer->LoadForm<SpellItem>();
    }
  }
  count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  if (!count) {
    if (pSpellData) {
      FreeSpellArray(pSpellData->leveledSpells);
      pSpellData->leveledSpells = 0;
      pSpellData->leveledSpellCount = 0;
    }
  } else {
    if (count != pSpellData->leveledSpellCount) {
      FreeSpellArray(pSpellData->leveledSpells);
      pSpellData->leveledSpells = new (spellArray) TESLevSpell *[count];
      pSpellData->leveledSpellCount = count;
    }
    for (unsigned i = 0; i < count; ++i) {
      TESLevSpell *&slot = pSpellData->leveledSpells[i];
      slot = apLoadGameBuffer->LoadForm<TESLevSpell>();
    }
  }
  count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  if (!count) {
    if (pSpellData) {
      FreeSpellArray(pSpellData->shouts);
      pSpellData->shouts = 0;
      pSpellData->shoutCount = 0;
    }
  } else {
    if (count != pSpellData->shoutCount) {
      FreeSpellArray(pSpellData->shouts);
      pSpellData->shouts = new (spellArray) TESShout *[count];
      pSpellData->shoutCount = count;
    }
    for (unsigned i = 0; i < count; ++i) {
      TESShout *&slot = pSpellData->shouts[i];
      slot = apLoadGameBuffer->LoadForm<TESShout>();
    }
  }
}
