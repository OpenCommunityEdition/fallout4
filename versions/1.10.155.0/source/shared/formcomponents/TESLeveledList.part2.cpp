#include "f4_common.h"
#include "Setting.h"
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14015ba40
// TESLeveledList::FreeLeveledList   tesleveledlist.cpp:202
namespace f4m_14015ba50 {
// src: PC_PDB_2019 0x14015ba50
// Shared/FormComponents/TESLeveledList.cpp

// The memory context a leveled-list free runs in.
const uint32_t kContextFreeLeveledList = 0x62;

class TESForm;

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();

    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
};

struct LEVELED_OBJECT
{
    TESForm* pForm;                 // 0x00
    ContainerItemExtra* pItemExtra; // 0x08
    uint16_t usLevel;               // 0x10
    uint16_t usCount;               // 0x12
    uint8_t ucChanceNone;           // 0x14
    uint8_t ucUnk15[3];             // 0x15

    ~LEVELED_OBJECT();
};

inline LEVELED_OBJECT::~LEVELED_OBJECT()
{
    if (pItemExtra)
    {
        pItemExtra->~ContainerItemExtra();
        ::operator delete(pItemExtra);
    }
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
};

class TESLeveledList : public BaseFormComponent
{
public:
    void FreeLeveledList();

    TESForm* pChanceGlobal;              // 0x08
    void* pKeywordChanceA;               // 0x10
    LEVELED_OBJECT* pLeveledListA;       // 0x18
    LEVELED_OBJECT** pScriptAddedListA;  // 0x20
    uint8_t ucScriptListCount;           // 0x28
    uint8_t ucBaseListCount;             // 0x29
    uint8_t cChanceNone;                 // 0x2A
    uint8_t cLLFlags;                    // 0x2B
    uint8_t cMaxUseAllCount;             // 0x2C
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* pData, bool abUnk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void operator delete(void* pData)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, pData, false);
}

inline void operator delete[](void* pData)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, pData, false);
}

void TESLeveledList::FreeLeveledList()
{
    BSMemoryContext context(kContextFreeLeveledList);

    if (pLeveledListA)
        delete[] pLeveledListA;
    pLeveledListA = 0;
    ucBaseListCount = 0;

    delete[] pScriptAddedListA;
    pScriptAddedListA = 0;
    ucScriptListCount = 0;
}
}   // namespace f4m_14015ba50

// @f4 0x14015bb00
// TESLeveledList::AddLeveledObject   tesleveledlist.cpp:311
namespace f4m_14015bb10 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void *MemoryManager_Allocate(size_t, size_t, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(etMemContextS) { etMemContextS = 98; }
  void restore() { etMemContextS = previous; }
};
struct TESForm;
struct ContainerItemExtra;
struct LEVELED_OBJECT {
  TESForm *form;
  ContainerItemExtra *itemExtra;
  unsigned short count, level;
  signed char chanceNone;
  LEVELED_OBJECT() : form(0), itemExtra(0), count(1), level(1), chanceNone(0) {}
  ~LEVELED_OBJECT();
  static void *operator new[](size_t bytes) throw() {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    return DAT_1438cc980.MemoryManager_Allocate(bytes, 0, false);
  }
  void LEVELED_OBJECT_vector_deleting_destructor(unsigned);
};
// src: reasoned from leveled entries and script-added slot maintenance.
struct TESLeveledList {
  void *dispatch, *chanceGlobal, *keywordChances;
  LEVELED_OBJECT *leveledLists;
  LEVELED_OBJECT **scriptAddedLists;
  unsigned char scriptListCount, count;
  LEVELED_OBJECT *InsertLeveledEntry(unsigned short level, unsigned short amount,
                                signed char chanceNone, TESForm *form,
                                ContainerItemExtra *itemExtra);
};
LEVELED_OBJECT *TESLeveledList::InsertLeveledEntry(unsigned short level,
                                              unsigned short amount,
                                              signed char chanceNone,
                                              TESForm *form,
                                              ContainerItemExtra *itemExtra) {
  MemoryScope memory;
  unsigned char pos = 0;
  LEVELED_OBJECT *old = leveledLists;
  LEVELED_OBJECT *replacement = 0;
  if (old) {
    for (; pos < count; ++pos) {
      if (old[pos].level > level)
        break;
      if (!old[pos].form) {
        replacement = old;
        break;
      }
    }
  }
  if (!replacement)
    replacement = new LEVELED_OBJECT[count + 1];
  LEVELED_OBJECT *entry = &replacement[pos];
  entry->form = form;
  entry->level = level;
  entry->count = amount;
  entry->itemExtra = itemExtra;
  entry->chanceNone = chanceNone;
  if (replacement != old) {
    if (pos)
      memcpy_s(replacement, (count + 1) * sizeof(LEVELED_OBJECT), old,
               pos * sizeof(LEVELED_OBJECT));
    if (pos < count)
      memcpy_s(entry + 1, (count + 1) * sizeof(LEVELED_OBJECT), old + pos,
               (count - pos) * sizeof(LEVELED_OBJECT));
    for (unsigned i = 0; i < scriptListCount; ++i) {
      unsigned index =
          static_cast<unsigned>((reinterpret_cast<size_t>(scriptAddedLists[i]) -
                                 reinterpret_cast<size_t>(old)) /
                                sizeof(LEVELED_OBJECT));
      if (index >= pos)
        ++index;
      scriptAddedLists[i] = replacement + index;
    }
    memset(old, 0, count * sizeof(LEVELED_OBJECT));
    ++count;
    leveledLists = replacement;
    if (old)
      old->LEVELED_OBJECT_vector_deleting_destructor(3);
  }
  memory.restore();
  return entry;
}
}   // namespace f4m_14015bb10

// @f4 0x14015bda0
// TESLeveledList::CalculateCurrentFormList   tesleveledlist.cpp:796
namespace f4m_14015bdb0 {
class Actor;
class TESGlobal;
class TESBoundObject;
class BGSKeyword;
class TESLeveledList;
struct INSTANCE_FILTER;
enum LeveledListAllBelowForce {};

extern unsigned short Actor_GetLevel(const Actor *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);

extern void RunEpicAdjustment(unsigned short aPlayerLevel, int &arTargetLevel, INSTANCE_FILTER &arOutInstanceFilter);

template <class T, class U>
struct BSTTuple {
    T first;
    U second;
};

typedef BSTArray<BSTTuple<BGSKeyword *, unsigned>, BSScrapArrayAllocator> KeywordArray;
extern bool BSTArray_CopyTo(const KeywordArray *self, KeywordArray &dest);
extern void BSTArray_ctor(KeywordArray *self, const KeywordArray &other);

struct KeywordChances : KeywordArray {
    KeywordChances() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    KeywordChances(const KeywordChances &other) { BSTArray_ctor(this, other); }
    KeywordChances &operator=(const KeywordChances &other) {
        BSTArray_CopyTo(&other, *this);
        return *this;
    }
    ~KeywordChances() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned auiReserve) {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            T *pItem = static_cast<T *>(this->data);
            const unsigned count = this->size;
            for (unsigned i = 0; i < count; ++i, ++pItem)
                pItem->~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
    void PopBack() {
        (*this)[this->size - 1].~T();
        --this->size;
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm *pOwnerForm;
    void *pOwnerGlobal;
    float fHealthMult;
};

struct INSTANCE_FILTER {
    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
    INSTANCE_FILTER &operator=(const INSTANCE_FILTER &arOther) {
        levelOverride = arOther.levelOverride;
        tierStartLevel = arOther.tierStartLevel;
        altLevelsPerTier = arOther.altLevelsPerTier;
        keywordChances = arOther.keywordChances;
        epic = arOther.epic;
        return *this;
    }

    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    KeywordChances keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject *object;
    const char *overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};

namespace BSRandom {
unsigned UnsignedInt(unsigned aMin, unsigned aMax);
unsigned UnsignedInt(unsigned aMax);
}

struct KeywordChanceApplier {
    INSTANCE_FILTER *pFilter;
};
extern void BGSTypedFormValuePair_ForEachPair(KeywordChanceApplier *self, void *apKeywordChances);

class TESBoundObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference();
    virtual const char *GetOverrideName();

    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT> &arOutCont,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                  INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName);
    static TESLeveledList *AddCalcedObject(BSScrapArray<CALCED_OBJECT> &arCont, TESBoundObject *apObject, int aiCount,
                                           const ContainerItemExtra *apExtra, const INSTANCE_FILTER *apInstanceFilter,
                                           const char *apOverrideName);
    TESGlobal *GetSpecialGlobal() const;

protected:
    void CalculateCurrentForm(unsigned short asLevel, TESForm *&apOutForm, unsigned short &asOutCount,
                              ContainerItemExtra *&apOutExtra, INSTANCE_FILTER &arOutInstanceFilter, bool abRecurse,
                              LeveledListAllBelowForce aeAllBelowForce, bool abEpicLoot, bool abClampToPlayer);

    TESGlobal *pChanceGlobal;
    void *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA;
    LEVELED_OBJECT **pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
};

class TESLevCharacter : public TESBoundObject, public TESLeveledList {
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
};
static inline TESLeveledList *GetLeveledList(TESForm *apForm) {
    int eType = apForm->cFormType;
    if (eType == 0x2e)
        return &static_cast<TESLevCharacter &>(*apForm);
    else if (eType == 0x38)
        return &static_cast<TESLevItem &>(*apForm);
    else if (eType == 0x55)
        return &static_cast<TESLevSpell &>(*apForm);
    return 0;
}

extern Actor *pPlayer;

// src: PC_PDB_2019 0x14015bdb0
void TESLeveledList::CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount,
                                              BSScrapArray<CALCED_OBJECT> &arOutCont,
                                              LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                              INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName) {
    if (asLevel < 1)
        asLevel = 1;
    if (asCount == 0)
        return;

    INSTANCE_FILTER localfilter;
    INSTANCE_FILTER *instancefilter = apInstanceFilter ? apInstanceFilter : &localfilter;
    BSScrapArray<CALCED_OBJECT> tempcalcA(16);
    if (!apOverrideName || !*apOverrideName)
        apOverrideName = GetOverrideName();

    if (GetMultCalc()) {
        for (int i = 0; i < asCount; ++i) {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            INSTANCE_FILTER localfilter2;
            localfilter2 = *instancefilter;
            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, localfilter2, false, aeAllBelowForce, false,
                                 abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    &localfilter2, apOverrideName);
                } else if (form->IsBoundObject()) {
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, &localfilter2, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, &localfilter2, 0);
                }
            }
        }
    } else {
        {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            // The flag test follows initialization. The other path reuses all three output slots.
            if (cLLFlags & 4)
                goto useAll;

            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, *instancefilter, false, aeAllBelowForce,
                                 false, abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    instancefilter, apOverrideName);
                } else if (form->IsBoundObject()) {
                    // The single draw checks the virtual predicate again before adding the form.
                    form->IsBoundObject();
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, instancefilter, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, instancefilter, 0);
                }
            }
        }
        // Both paths join at the count loop, skipping the chance roll after a single draw.
        goto scaleCounts;

    useAll:
        {
            unsigned char ucChanceNone = GetChanceNone();
            if (BSRandom::UnsignedInt(0, 100) >= ucChanceNone) {
                {
                    KeywordChanceApplier applier;
                    applier.pFilter = instancefilter;
                    BGSTypedFormValuePair_ForEachPair(&applier, pKeywordChanceA);
                }
                TESGlobal *pSpecial = GetSpecialGlobal();
                if (pSpecial) {
                    int itargetlevel = asLevel;
                    unsigned uiRoll = BSRandom::UnsignedInt(100);
                    unsigned short usPlayerLevel = Actor_GetLevel(pPlayer);
                    if (uiRoll < static_cast<unsigned>(pSpecial->value)) {
                        RunEpicAdjustment(usPlayerLevel, itargetlevel, *instancefilter);
                        instancefilter->epic = true;
                        asLevel = static_cast<unsigned short>(itargetlevel);
                    }
                }
                LEVELED_OBJECT *pList = pLeveledListA;
                if (pList) {
                    unsigned uiAdded = 0;
                    for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                        if (asLevel < pList[i].sLevel)
                            continue;
                        if (pList[i].cChanceNone && BSRandom::UnsignedInt(0, 100) <= pList[i].cChanceNone)
                            continue;
                        TESForm *pForm = pList[i].pForm;
                        unsigned short usCount = pList[i].sCount;
                        ContainerItemExtra *pExtra = pList[i].pItemExtra;
                        if (pForm && usCount) {
                            TESLeveledList *pSubList = 0;
                            int type = pForm->cFormType;
                            if (type == 0x2e)
                                pSubList = &static_cast<TESLevCharacter &>(*pForm);
                            else if (type == 0x38)
                                pSubList = &static_cast<TESLevItem &>(*pForm);
                            else if (type == 0x55)
                                pSubList = &static_cast<TESLevSpell &>(*pForm);
                            unsigned uiOldSize = tempcalcA.size;
                            if (pSubList) {
                                INSTANCE_FILTER localfilter2(*instancefilter);
                                pSubList->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                   abClampToPlayer, &localfilter2, apOverrideName);
                            } else if (pForm->IsBoundObject()) {
                                instancefilter->levelOverride = asLevel;
                                TESLeveledList *pAdded =
                                    AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(pForm), usCount, pExtra,
                                                    instancefilter, apOverrideName);
                                if (pAdded) {
                                    INSTANCE_FILTER localfilter2(*instancefilter);
                                    pAdded->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                     abClampToPlayer, &localfilter2, 0);
                                }
                            }
                            if (uiOldSize < tempcalcA.size) {
                                uiAdded += tempcalcA.size - uiOldSize;
                                if (cMaxUseAllCount && uiAdded >= cMaxUseAllCount) {
                                    while (tempcalcA.size > cMaxUseAllCount)
                                        tempcalcA.PopBack();
                                    i = ucBaseListCount;
                                }
                            }
                        }
                    }
                }
            }
        }

    scaleCounts:
        for (unsigned i = 0; i < tempcalcA.size; ++i)
            tempcalcA[i].count *= asCount;
    }
    for (unsigned i = 0; i < tempcalcA.size; ++i)
        AddCalcedObject(arOutCont, tempcalcA[i].object, tempcalcA[i].count, &tempcalcA[i].itemExtra,
                        &tempcalcA[i].instanceFilter, tempcalcA[i].overrideName);
}
}   // namespace f4m_14015bdb0

// @f4 0x14015c680
// TESLeveledList::RemoveArrayIndices   tesleveledlist.cpp:1263
namespace f4m_14015c690 {
// Removes the entries at the given indices from a leveled list, moving the kept entries into a new array.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class TESForm;
// Files the thread's allocations under another memory context while it lives.
struct ContextScope_14015c690 {
    ContextScope_14015c690(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_14015c690() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (ContainerItemExtra)
class ContainerItemExtra {
public:
    // src: PC_PDB_2019
    ~ContainerItemExtra();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

// One entry of a leveled list.  src: PC_PDB_2019 (LEVELED_OBJECT)
struct LEVELED_OBJECT {
    LEVELED_OBJECT() : form(0), itemExtra(0), count(1), level(1), chanceNone(0) {}
    ~LEVELED_OBJECT()
    {
        ContextScope_14015c690 context(98);
        delete itemExtra;
    }

    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    TESForm* form;
    ContainerItemExtra* itemExtra;
    uint16_t count;
    uint16_t level;
    int8_t chanceNone;
};

// A BSTArray whose block comes from a scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    enum { kNotFound = 0xFFFFFFFF };  // src: reasoned name

    uint32_t size() const { return base.size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(allocator.data)[index]; }

    // Returns the index of the first item equal to value, or kNotFound.
    uint32_t Find(const T& value) const
    {
        uint32_t found = kNotFound;
        for (uint32_t i = 0; i < size() && found == kNotFound; ++i) {
            if ((*this)[i] == value) {
                found = i;
            }
        }
        return found;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (TESLeveledList)
class TESLeveledList {
public:
    void RemoveArrayIndices(const BSScrapArray<uint8_t>& indices);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LEVELED_OBJECT* leveledLists;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t baseListCount;
};

// src: PC_PDB_2019 0x14015c690
void TESLeveledList::RemoveArrayIndices(const BSScrapArray<uint8_t>& indices)
{
    uint8_t newCount = baseListCount - static_cast<uint8_t>(indices.size());
    if (newCount < baseListCount) {
        LEVELED_OBJECT* newLists = 0;
        if (newCount) {
            newLists = new LEVELED_OBJECT[newCount];
            uint32_t keptCount = 0;
            for (uint8_t i = 0; i < baseListCount; ++i) {
                if (indices.Find(i) == BSScrapArray<uint8_t>::kNotFound) {
                    LEVELED_OBJECT& kept = newLists[keptCount++];
                    LEVELED_OBJECT& old = leveledLists[i];
                    kept.form = old.form;
                    kept.count = old.count;
                    kept.level = old.level;
                    kept.chanceNone = old.chanceNone;
                    kept.itemExtra = old.itemExtra;
                    leveledLists[i].itemExtra = 0;
                }
            }
        }
        delete[] leveledLists;
        leveledLists = newLists;
        baseListCount = newCount;
    }
}
}   // namespace f4m_14015c690

// @f4 0x14015cc30
// TESLeveledList::CopyComponent   tesleveledlist.cpp:1166
namespace f4m_14015cc40 {
class TESForm;
class TESGlobal;

// src: PC_PDB_2019 0x141b0f450
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x14007e920, field names describe the ownership and condition data.
class ContainerItemExtra {
public:
    ContainerItemExtra() throw();
    void Copy(const ContainerItemExtra* source);
    bool IsDefault() const;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

private:
    TESForm* owner;
    union {
        TESGlobal* global;
        int rank;
    } ownership;
    float healthMult;
};

// src: PC_PDB_2019 0x14015b4d0, field names describe the leveled-list entry.
struct LEVELED_OBJECT {
    LEVELED_OBJECT() throw() : form(nullptr), extra(nullptr), count(1), level(1), chanceNone(0) {}
    ~LEVELED_OBJECT();

    static void* operator new[](size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    TESForm* form;
    ContainerItemExtra* extra;
    unsigned short count;
    unsigned short level;
    unsigned char chanceNone;
};

// src: PC_PDB_2019 0x14015cc40
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* form);
    virtual bool CompareComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* form);
    virtual void CopyComponent(BaseFormComponent* component);
};

// src: PC_PDB_2019 0x14015cc40
class TESLeveledList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual unsigned char GetChanceNone();
    virtual bool GetCalcForEachItemInCount();

    TESGlobal* GetSpecialGlobal() const;
    void SetSpecialGlobal(TESGlobal* global);
    void FreeLeveledList();

private:
    // src: reasoned from the list flags copied by the component.
    enum ListFlags {
        CalcFromAllLevels = 1,
        CalcForEachItemInCount = 2,
        UseAll = 4
    };

    TESGlobal* pChanceGlobal;
    // The keyword-chance array is managed separately from the base entry array.
    class KeywordChanceArray;
    KeywordChanceArray* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    LeveledListContext = 98
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x14015cc40
void TESLeveledList::CopyComponent(BaseFormComponent* apCopyFC) {
    AutoMemContext memoryContext(LeveledListContext);

    TESLeveledList* source = dynamic_cast<TESLeveledList*>(apCopyFC);
    if (source) {
        FreeLeveledList();
        if ((ucBaseListCount = source->ucBaseListCount) != 0) {
            LEVELED_OBJECT* entries = new LEVELED_OBJECT[ucBaseListCount];
            pLeveledListA = entries;
            const LEVELED_OBJECT* sourceEntries = source->pLeveledListA;
            for (unsigned char index = 0; index < ucBaseListCount; ++index) {
                LEVELED_OBJECT& entry = entries[index];
                const LEVELED_OBJECT& sourceEntry = sourceEntries[index];
                entry.form = sourceEntry.form;
                entry.count = sourceEntry.count;
                entry.level = sourceEntry.level;
                entry.chanceNone = sourceEntry.chanceNone;
                entry.extra = sourceEntry.extra;
                if (sourceEntry.extra && !sourceEntry.extra->IsDefault()) {
                    entry.extra = new ContainerItemExtra;
                    entry.extra->Copy(sourceEntry.extra);
                } else {
                    entry.extra = nullptr;
                }
            }
        }

        pChanceGlobal = source->pChanceGlobal;
        cChanceNone = source->GetChanceNone();
        if (source->cLLFlags & CalcFromAllLevels) {
            cLLFlags |= CalcFromAllLevels;
        } else {
            cLLFlags &= ~CalcFromAllLevels;
        }
        if (source->GetCalcForEachItemInCount()) {
            cLLFlags |= CalcForEachItemInCount;
        } else {
            cLLFlags &= ~CalcForEachItemInCount;
        }
        if (source->cLLFlags & UseAll) {
            cLLFlags |= UseAll;
        } else {
            cLLFlags &= ~UseAll;
        }
        SetSpecialGlobal(source->GetSpecialGlobal());
        cMaxUseAllCount = source->cMaxUseAllCount;
    }
}
}   // namespace f4m_14015cc40

// @f4 0x14015d1d0
// TESLeveledList::RemoveAllScriptAddedLeveledObjects   tesleveledlist.cpp:222
namespace f4m_14015d1e0 {
class MemoryManager;
struct LEVELED_OBJECT;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void *LEVELED_OBJECT_vector_deleting_destructor(LEVELED_OBJECT *self, unsigned flags);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
inline MemoryManager *GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
    unsigned previous;
    MemoryScope() : previous(etMemContextS) { etMemContextS = 0x62; }
    ~MemoryScope() { etMemContextS = previous; }
};
class TESForm;
class ContainerItemExtra;
struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount, sLevel;
    unsigned char cChanceNone;
    LEVELED_OBJECT() : pForm(0), pItemExtra(0), sCount(1), sLevel(1), cChanceNone(0) {}
    ~LEVELED_OBJECT();
    static void *operator new[](size_t size) throw() {
        return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
    }

};
class TESLeveledList {
public:
    void *vtable, *pChanceGlobal, *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA, **pScriptAddedListA;
    unsigned char ucScriptListCount, ucBaseListCount;
    void RemoveAllScriptAddedLeveledObjects();
};

// src: PC_PDB_2019 0x14015d1e0
void TESLeveledList::RemoveAllScriptAddedLeveledObjects() {
    MemoryScope context;
    unsigned char count = ucBaseListCount - ucScriptListCount;
    LEVELED_OBJECT *replacement = 0;
    if (count != ucBaseListCount) {
        if (count) {
            replacement = new LEVELED_OBJECT[count];
            LEVELED_OBJECT *dest = replacement;
            for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                bool found = false;
                LEVELED_OBJECT *entry = &pLeveledListA[i];
                for (unsigned j = 0; j < ucScriptListCount && !found; ++j)
                    found = entry == pScriptAddedListA[j];
                if (!found) {
                    LEVELED_OBJECT &slot = *dest++;
                    slot.pForm = entry->pForm;
                    slot.sCount = entry->sCount;
                    slot.sLevel = entry->sLevel;
                    slot.cChanceNone = entry->cChanceNone;
                    slot.pItemExtra = entry->pItemExtra;
                    entry->pItemExtra = 0;
                }
            }
        }
        if (pLeveledListA)
            LEVELED_OBJECT_vector_deleting_destructor(pLeveledListA, 3);
        pLeveledListA = replacement;
        ucBaseListCount = count;
    }
    ucScriptListCount = 0;
    LEVELED_OBJECT **scriptEntries = pScriptAddedListA;
    MemoryManager_Deallocate(GetMemoryManager(), scriptEntries, false);
    pScriptAddedListA = 0;
}
}   // namespace f4m_14015d1e0

// @f4 0x14015d3c0
// TESLeveledList::AddScriptAddedLeveledObject   tesleveledlist.cpp:269
namespace f4m_14015d3d0 {
extern __declspec(thread) uint32_t etMemContextS;

struct AutoMemoryContext {
    uint32_t uiSavedContext;
    AutoMemoryContext(uint32_t auiContext) {
        uiSavedContext = etMemContextS;
        etMemContextS = auiContext;
    }
    ~AutoMemoryContext() {
        etMemContextS = uiSavedContext;
    }
};

struct LEVELED_OBJECT;
struct ContainerItemExtra;

struct BaseFormComponent {
    virtual ~BaseFormComponent() {}
};

struct TESForm : public BaseFormComponent {
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void AddChange(uint32_t auiChangeFlags) {}
};

class TESLeveledList : public BaseFormComponent {
public:
    LEVELED_OBJECT* InsertLeveledEntry(uint16_t asLevel, uint16_t asCount, int8_t acChanceNone, TESForm* apForm, ContainerItemExtra* apExtra);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT* apEntry);
    void AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm);
};

// src: PC_PDB_2019 0x14015d3d0
void TESLeveledList::AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm) {
    AutoMemoryContext guard(0x62);
    LEVELED_OBJECT* pEntry = InsertLeveledEntry(asLevel, asCount, 0, apForm, nullptr);
    if (pEntry) {
        AppendPointerToScriptAddedList(pEntry);
        apOwner->AddChange(0x80000000);
    }
}
}   // namespace f4m_14015d3d0

// @f4 0x14015e170
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::ConstructItems<CALCED_OBJECT const &>   bstarray.inl:1352
namespace f4m_14015e180 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArray_CopyTo(void const* self, void* arDestArray);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
private:
    template<class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void ContainerItemExtra_ctor(ContainerItemExtra*);
extern void ContainerItemExtra_Copy(ContainerItemExtra* self, ContainerItemExtra const* apCopy);

class ContainerItemExtra {
    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
public:
    ContainerItemExtra() { ContainerItemExtra_ctor(this); }
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel, altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;

    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;

    CALCED_OBJECT(const CALCED_OBJECT& other) {
        object = other.object;
        overrideName = other.overrideName;
        count = other.count;
        ContainerItemExtra_Copy(&itemExtra, &other.itemExtra);
        instanceFilter.levelOverride = other.instanceFilter.levelOverride;
        instanceFilter.tierStartLevel = other.instanceFilter.tierStartLevel;
        instanceFilter.altLevelsPerTier = other.instanceFilter.altLevelsPerTier;
        BSTArray_CopyTo(&other.instanceFilter.keywordChances, &instanceFilter.keywordChances);
        instanceFilter.epic = other.instanceFilter.epic;
    }
};

template<> template<>
// src: PC_PDB_2019 0x14015e180
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::ConstructItems<const CALCED_OBJECT&>(
    unsigned aiStartIndex, unsigned aiCount, const CALCED_OBJECT& aP0)
{
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CALCED_OBJECT(aP0);
}
}   // namespace f4m_14015e180

// @f4 0x1429ac350
// `dynamic initializer for 'fSpecialLootMaxPCLevelBase''   tesleveledlist.cpp:41
namespace f4m_1429ac360 {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace f4m_1429ac360

// @f4 0x1429ac3c0
// `dynamic initializer for 'fSpecialLootMaxPCLevelMult''   tesleveledlist.cpp:42
namespace f4m_1429ac3d0 {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace f4m_1429ac3d0

// @f4 0x1429ac430
// `dynamic initializer for 'fSpecialLootMaxZoneLevelBase''   tesleveledlist.cpp:43
namespace f4m_1429ac440 {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace f4m_1429ac440

// @f4 0x1429ac4a0
// `dynamic initializer for 'fSpecialLootMaxZoneLevelMult''   tesleveledlist.cpp:44
namespace f4m_1429ac4b0 {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace f4m_1429ac4b0

// @f4 0x1429ac510
// `dynamic initializer for 'fSpecialLootMinPCLevelBase''   tesleveledlist.cpp:37
namespace f4m_1429ac520 {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace f4m_1429ac520

// @f4 0x1429ac580
// `dynamic initializer for 'fSpecialLootMinPCLevelMult''   tesleveledlist.cpp:38
namespace f4m_1429ac590 {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace f4m_1429ac590

// @f4 0x1429ac5f0
// `dynamic initializer for 'fSpecialLootMinZoneLevelBase''   tesleveledlist.cpp:39
namespace f4m_1429ac600 {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace f4m_1429ac600

// @f4 0x1429ac660
// `dynamic initializer for 'fSpecialLootMinZoneLevelMult''   tesleveledlist.cpp:40
namespace f4m_1429ac670 {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace f4m_1429ac670

// @f4 0x1429ac6d0
// `dynamic initializer for 'fSpecialLootWeighting''   tesleveledlist.cpp:45
namespace f4m_1429ac6e0 {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace f4m_1429ac6e0

// @f4 0x1429ac740
// `dynamic initializer for 'iDefaultLLKeywordChance''   tesleveledlist.cpp:47
namespace f4m_1429ac750 {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace f4m_1429ac750

// @f4 0x1429ac7a0
// `dynamic initializer for 'iSpecialLootEpicKeywordChance''   tesleveledlist.cpp:46
namespace f4m_1429ac7b0 {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace f4m_1429ac7b0

// @f4 0x142b57e70
// `dynamic atexit destructor for 'fSpecialLootMaxPCLevelBase''
namespace f4m_142b57e80 {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace f4m_142b57e80

// @f4 0x142b57eb0
// `dynamic atexit destructor for 'fSpecialLootMaxPCLevelMult''
namespace f4m_142b57ec0 {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace f4m_142b57ec0

// @f4 0x142b57ef0
// `dynamic atexit destructor for 'fSpecialLootMaxZoneLevelBase''
namespace f4m_142b57f00 {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace f4m_142b57f00

// @f4 0x142b57f30
// `dynamic atexit destructor for 'fSpecialLootMaxZoneLevelMult''
namespace f4m_142b57f40 {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace f4m_142b57f40

// @f4 0x142b57f70
// `dynamic atexit destructor for 'fSpecialLootMinPCLevelBase''
namespace f4m_142b57f80 {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace f4m_142b57f80

// @f4 0x142b57fb0
// `dynamic atexit destructor for 'fSpecialLootMinPCLevelMult''
namespace f4m_142b57fc0 {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace f4m_142b57fc0

// @f4 0x142b57ff0
// `dynamic atexit destructor for 'fSpecialLootMinZoneLevelBase''
namespace f4m_142b58000 {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace f4m_142b58000

// @f4 0x142b58030
// `dynamic atexit destructor for 'fSpecialLootMinZoneLevelMult''
namespace f4m_142b58040 {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace f4m_142b58040

// @f4 0x142b58070
// `dynamic atexit destructor for 'fSpecialLootWeighting''
namespace f4m_142b58080 {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace f4m_142b58080

// @f4 0x142b580b0
// `dynamic atexit destructor for 'iDefaultLLKeywordChance''
namespace f4m_142b580c0 {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace f4m_142b580c0

// @f4 0x142b580f0
// `dynamic atexit destructor for 'iSpecialLootEpicKeywordChance''
namespace f4m_142b58100 {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace f4m_142b58100
