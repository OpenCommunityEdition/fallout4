#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "Setting.h"

// @f4 0x140cac860
// BGSChargenUtils::ClearMetadata   chargenutils.cpp:100
namespace f4m_140cac870 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern int BSTArray_ForEach(void *, void *);

class BSFixedString {
public:
  void *entry;
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  void *entry;
  ~BSFixedStringCS();
};
struct Preset {
  BSFixedStringCS name;
  BSFixedString displayName;
  unsigned __int64 values[2];
};
template <class T>
class MetadataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *items() { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : items(); }
  T *end() { return empty() ? 0 : items() + size; }
  void clear() {
    if (data) {
      T *entry = items();
      if (size) {
        size_t n = size;
        do {
          entry->~T();
          ++entry;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
  ~MetadataArray() {
    clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void *mem) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), mem, false);
  }
};
struct TintEntry {
  virtual ~TintEntry();
};
struct PresetTable {
  struct Slot {
    void *key;
    MetadataArray<Preset> *value;
    Slot *next;
  };
  unsigned control[3], capacity, freeCount, freeOffset;
  Slot *sentinel;
  void *allocator;
  Slot *entries;
};
class BGSChargenUtils {
public:
  char customization[752];
  PresetTable MorphPresets;
  MetadataArray<void *> FacePartCustomizationGroupsA;
  MetadataArray<MetadataArray<TintEntry *> *>
      FacePartCustomizationGroupEntriesA;
  void *pSkinToneCustomizationPalette;
  MetadataArray<void *> FaceExtraGroupsA;
  MetadataArray<MetadataArray<TintEntry *> *> FaceExtraEntriesA;
  void ClearMetadata();
};
struct GroupIterator { MetadataArray<TintEntry *> **p; };
// src: PC_PDB_2019 0x140cac870
void BGSChargenUtils::ClearMetadata() {
  FacePartCustomizationGroupsA.clear();
  FaceExtraGroupsA.clear();
  struct ArrayElementDeleter {
  } deleter;
  BSTArray_ForEach(&FacePartCustomizationGroupEntriesA, &deleter);
  FacePartCustomizationGroupEntriesA.clear();
  for (unsigned i = 0; i < FaceExtraEntriesA.size; ++i) {
    MetadataArray<TintEntry *> *group = FaceExtraEntriesA.items()[i];
    for (TintEntry *item : *group)
      delete item;
    group->clear();
  }
  GroupIterator it = { FaceExtraEntriesA.begin() };
  MetadataArray<TintEntry *> **end = FaceExtraEntriesA.end();
  for (; it.p != end; ++it.p)
    delete *it.p;
  FaceExtraEntriesA.clear();
  if (MorphPresets.entries) {
    PresetTable::Slot *slot = MorphPresets.entries;
    for (unsigned n = MorphPresets.capacity; n--; ++slot) {
      if (slot->next) {
        delete slot->value;
        slot->next = 0;
      }
    }
  } else
    MorphPresets.capacity = 0;
  MorphPresets.freeOffset = MorphPresets.freeCount = MorphPresets.capacity;
}
}   // namespace f4m_140cac870

// @f4 0x140cacb00
// BGSChargenUtils::ChangeSex   chargenutils.cpp:114
namespace f4m_140cacb10 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

class BGSHeadPart;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() throw()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;          // 0x18
};

struct TESActorBaseData
{
    void SetFlag(uint32_t bit, bool value, bool unk) throw();
    char data[0x1c];
};

class TESObjectREFR;

class TESNPC
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void MarkChanged(uint32_t flags) throw();           // 0x68
    virtual void MarkUnchanged(uint32_t flags) throw();         // 0x70

    SEX GetSex() throw();
    void ClearHeadParts() throw();
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& parts) const throw();
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& parts) throw();
    void ReplaceInvalidFacePresets(bool b) throw();

    char pad08[0x60];
    TESActorBaseData actorData;                                 // 0x68
    uint32_t formFlags;                                         // 0x84
};

class BGSChargenUtils
{
public:
    enum EditMode { EDIT_MODE_0 = 0, EDIT_MODE_1 = 1 };

    void ChangeSex(SEX aeSex);
    void Initialize(TESObjectREFR* ref, EditMode mode) throw();

    char pad00[0x60];
    TESNPC* pTargetNPC;                                         // 0x60
    char pad68[0x518 - 0x68];
    bool bNeedsFullUpdate;                                      // 0x518
};

// src: PC_PDB_2019 0x140cacb10
void BGSChargenUtils::ChangeSex(SEX aeSex)
{
    if (aeSex != pTargetNPC->GetSex())
    {
        pTargetNPC->actorData.SetFlag(1, aeSex == SEX_FEMALE, true);
        pTargetNPC->ClearHeadParts();
        BSScrapArray<BGSHeadPart*> defaultPartsA;
        pTargetNPC->GenerateFlattenedHeadPartArray(defaultPartsA);
        pTargetNPC->CopyHeadPartsFrom(defaultPartsA);
        pTargetNPC->ReplaceInvalidFacePresets(false);
        bNeedsFullUpdate = true;
        Initialize(0, EDIT_MODE_1);
        pTargetNPC->MarkChanged(0x800);
        pTargetNPC->MarkChanged(0x4000);
        if (pTargetNPC->formFlags & 0x1000000)
            pTargetNPC->MarkUnchanged(0x1000000);
        else
            pTargetNPC->MarkChanged(0x1000000);
    }
}
}   // namespace f4m_140cacb10

// @f4 0x140cb3cd0
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_baecf9f4a96ef290c0566aff9971b37b> >   bsresourceentrydb.h:1641
namespace f4m_140cb3ce0 {

extern unsigned int DAT_143788d50;

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}

    NiPointer(T* apObject) : pObject(apObject) {
        if (pObject) {
            pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& arPtr) : pObject(arPtr.pObject) {
        if (pObject) {
            pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arPtr) {
        T* pOld = pObject;
        if (pOld != arPtr.pObject) {
            if (arPtr.pObject) {
                arPtr.pObject->IncRefCount();
            }
            pObject = arPtr.pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

class NiTexture : public NiRefObject {
};

namespace BSTextureArray {
    class StaticTextureIndexed : public NiTexture {
    public:
        StaticTextureIndexed(unsigned int auiSize, unsigned int auiCount, bool abFlag);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        uint8_t pad10[0x78 - sizeof(NiTexture)];
    };
}

namespace BSTextureDB {
    struct DBTraits {
    };
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kRequestAction_None = 0,
            kRequestAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TTraits>
    class EntryDB {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {
        };
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct CreateStaticTextureLambda {
    int iType;

    BSTextureArray::StaticTextureIndexed* operator()() const {
        return new BSTextureArray::StaticTextureIndexed(DAT_143788d50, 1, iType == 1);
    }
};

// src: PC_PDB_2019 0x140cb3ce0
bool BSResource_EntryDB_DemandUserCreate(
    BSResource::EntryDB<BSTextureDB::DBTraits>*,
    const BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<
                BSTextureDB::DBTraits,
                BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> >& arHandle,
    const CreateStaticTextureLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kRequestAction_Create) {
            NiPointer<NiTexture> spData;
            spData = new BSTextureArray::StaticTextureIndexed(DAT_143788d50, 1, arCreate.iType == 1);
            arHandle.pEntry->data = spData;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}

}   // namespace f4m_140cb3ce0

// @f4 0x140cb51b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_140cb51c0 {
struct FixedStr_140cb51c0 { void* pData; };

struct ScatterEntry_140cb51c0 {
    const FixedStr_140cb51c0* key;
    uint32_t value;
    ScatterEntry_140cb51c0* next;
    ScatterEntry_140cb51c0(const FixedStr_140cb51c0* newKey, const uint32_t& newValue, ScatterEntry_140cb51c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140cb51c0;
extern ScatterEntry_140cb51c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140cb51c0* table, ScatterEntry_140cb51c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_140cb51c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cb51c0* sentinel;
    bool SetAt(ScatterEntry_140cb51c0* entries, uint32_t hash, const FixedStr_140cb51c0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140cb51c0
bool ScatterTable_140cb51c0::SetAt(ScatterEntry_140cb51c0* entries, uint32_t hash, const FixedStr_140cb51c0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cb51c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cb51c0(key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cb51c0* cur = entry;
            do {
                if (cur->key->pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cb51c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key->pData, 0);
                    ScatterEntry_140cb51c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140cb51c0(key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cb51c0), entry, sizeof(ScatterEntry_140cb51c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140cb51c0(key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb51c0

// @f4 0x140cb5610
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:438
namespace f4m_140cb5620 {
struct AxisRemap_140cb5620 {
    uint32_t a, b, c, d, e, f;
};

struct ScatterEntry_140cb5620;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140cb5620* dst, ScatterEntry_140cb5620* next, const uint32_t* key, const AxisRemap_140cb5620* value);

struct ScatterEntry_140cb5620 {
    uint32_t key;
    AxisRemap_140cb5620 value;
    ScatterEntry_140cb5620* next;
    __forceinline ScatterEntry_140cb5620(ScatterEntry_140cb5620* nextEntry, const uint32_t& newKey, const AxisRemap_140cb5620& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140cb5620;
extern ScatterEntry_140cb5620* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140cb5620* table, ScatterEntry_140cb5620* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cb5620 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cb5620* sentinel;
    bool SetAt(ScatterEntry_140cb5620* entries, uint32_t hash, const uint32_t* key, const AxisRemap_140cb5620* value);
};

// src: PC_PDB_2019 0x140cb5620
bool ScatterTable_140cb5620::SetAt(ScatterEntry_140cb5620* entries, uint32_t hash, const uint32_t* key, const AxisRemap_140cb5620* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cb5620* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cb5620(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cb5620* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cb5620* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140cb5620* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cb5620), entry, sizeof(ScatterEntry_140cb5620));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb5620

// @f4 0x142a9b200
// `dynamic initializer for 'uiMaxNumberFaceGenDetailsTextures''   chargenutils.cpp:27
namespace f4m_142a9b210 {
// src: PC_PDB_2019 0x142a9b210: uiMaxNumberFaceGenDetailsTextures. One definition, two functions: its dynamic initializer 0x142a9b210 and its atexit
// destructor 0x142bd75f0.
SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);
}   // namespace f4m_142a9b210

// @f4 0x142bd75e0
// `dynamic atexit destructor for 'uiMaxNumberFaceGenDetailsTextures''
namespace f4m_142bd75f0 {
// src: PC_PDB_2019 0x142a9b210: uiMaxNumberFaceGenDetailsTextures. One definition, two functions: its dynamic initializer 0x142a9b210 and its atexit
// destructor 0x142bd75f0.
SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);
}   // namespace f4m_142bd75f0
