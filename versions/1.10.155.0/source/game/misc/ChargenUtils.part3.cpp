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
