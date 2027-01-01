#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <malloc.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x1405fd1a0
// RACE_DATA::LoadFrom   tesrace.cpp:427
namespace f4m_1405fd1b0 {
struct SavedRecordReader
{
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    inline void ReadBytes(void* buffer, uint32_t size)
    {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }

    void ReadFormID(uint32_t& formID)
    {
        ReadBytes(&formID, sizeof(formID));
    }
};

struct SavedRecord
{
    unsigned char header[8];
    unsigned char extendedHeader[24];
    unsigned char coreData[24];
    unsigned char extendedFlags[4];
    unsigned char coreTail[8];
    unsigned char attributes[64];
    unsigned char attributeFlags[2];
    uint64_t additionalForms[3];
    unsigned char additionalFlags[6];
    uint64_t baseForms[3];
    unsigned char baseFlags[6];
    uint64_t extraForm;
    uint64_t neighboringForms[2];
    unsigned char trailingFlags[6];
    uint64_t finalForm;
    unsigned char extension[4];
    unsigned char finalExtension[4];

    void RACE_DATA_LoadFrom(SavedRecordReader* reader);
};

void SavedRecord::RACE_DATA_LoadFrom(SavedRecordReader* reader)
{
    reader->ReadBytes(header, 4);
    reader->ReadBytes(header + 4, 4);
    if (reader->version < 109) {
        reader->cursor += 8;
    } else {
        reader->ReadBytes(extendedHeader, 4);
        reader->ReadBytes(extendedHeader + 4, 4);
        reader->ReadBytes(extendedHeader + 8, 4);
        reader->ReadBytes(extendedHeader + 12, 4);
        reader->ReadBytes(extendedHeader + 16, 4);
        reader->ReadBytes(extendedHeader + 20, 4);
    }

    reader->ReadBytes(coreData, 4);
    reader->ReadBytes(coreData + 4, 4);
    reader->ReadBytes(coreData + 8, 4);
    reader->ReadBytes(coreData + 12, 4);
    reader->ReadBytes(coreData + 16, 4);
    reader->ReadBytes(coreData + 20, 4);
    reader->ReadBytes(coreTail, 4);
    reader->ReadBytes(coreTail + 4, 4);
    if (reader->version >= 124)
        reader->ReadBytes(extendedFlags, 4);
    if (reader->version < 89)
        reader->cursor += 12;
    reader->ReadBytes(attributes, 4);
    reader->ReadBytes(attributes + 4, 4);
    reader->ReadBytes(attributes + 8, 4);
    reader->ReadBytes(attributes + 12, 4);
    reader->ReadBytes(attributes + 16, 4);
    reader->ReadBytes(attributes + 20, 4);
    reader->ReadBytes(attributes + 24, 4);
    reader->ReadBytes(attributes + 28, 4);
    reader->ReadBytes(attributes + 32, 4);
    reader->ReadBytes(attributes + 36, 4);
    reader->ReadBytes(attributes + 40, 4);
    reader->ReadBytes(attributes + 44, 4);
    reader->ReadBytes(attributes + 48, 4);
    reader->ReadBytes(attributes + 52, 4);
    reader->ReadBytes(attributes + 56, 4);
    reader->ReadBytes(attributes + 60, 4);
    reader->ReadBytes(attributeFlags, 2);

    if (reader->version >= 83) {
        reader->ReadBytes(baseFlags, 4);
        reader->ReadBytes(baseFlags + 4, 1);
        reader->ReadBytes(baseFlags + 5, 1);
        reader->ReadBytes(trailingFlags, 4);
        reader->ReadBytes(trailingFlags + 4, 1);
        reader->ReadBytes(trailingFlags + 5, 1);
        uint32_t baseID1, baseID2, baseID3, extraID, neighborID1, neighborID2;
        reader->ReadFormID(baseID1);
        reader->ReadFormID(baseID2);
        reader->ReadFormID(baseID3);
        reader->ReadFormID(extraID);
        reader->ReadFormID(neighborID1);
        reader->ReadFormID(neighborID2);
        baseForms[0] = baseID1;
        baseForms[1] = baseID2;
        baseForms[2] = baseID3;
        extraForm = extraID;
        neighboringForms[0] = neighborID1;
        neighboringForms[1] = neighborID2;
    }

    if (reader->version >= 96) {
        reader->ReadBytes(additionalFlags, 4);
        reader->ReadBytes(additionalFlags + 4, 1);
        reader->ReadBytes(additionalFlags + 5, 1);
        uint32_t additionalID1, additionalID2, additionalID3;
        reader->ReadFormID(additionalID1);
        reader->ReadFormID(additionalID2);
        reader->ReadFormID(additionalID3);
        additionalForms[0] = additionalID1;
        additionalForms[1] = additionalID2;
        additionalForms[2] = additionalID3;
    }

    if (reader->version >= 118) {
        uint32_t formID;
        reader->ReadFormID(formID);
        finalForm = formID;
    }
    if (reader->version >= 98)
        reader->ReadBytes(extension, 4);
    if (reader->version >= 101)
        reader->ReadBytes(finalExtension, 4);
}
}   // namespace f4m_1405fd1b0

// @f4 0x1405fe3e0
// TESRace::GetModelLength   tesrace.cpp:2210
namespace f4m_1405fe3f0 {
class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* pData;
};

class TESModel
{
public:
    virtual void Slot00();
    BSFixedString name;             // 0x08
    char pad10[0x30 - 0x10];
};

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class TESRace
{
public:
    unsigned int GetModelLength(SEX aeSex) const;

    char pad00[0xc0];
    TESModel pSkeletonModel[2];     // 0xc0
};

// src: PC_PDB_2019 0x1405fe3f0
unsigned int TESRace::GetModelLength(SEX aeSex) const
{
    const TESModel* model = &pSkeletonModel[aeSex];
    if (model->name.QLength() == 0)
        model = &pSkeletonModel[0];
    if (model)
        return model->name.QLength();
    return 0;
}
}   // namespace f4m_1405fe3f0

// @f4 0x1405fe440
// TESRace::GetModel   tesrace.cpp:2220
namespace f4m_1405fe450 {
struct Entry_1405fe450
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int Apply();
    uint8_t pad08[0x28];
};

int BSFixedString_QLength(void* text);

struct Table_1405fe450
{
    Entry_1405fe450 entries[8];

    int TESRace_GetModel(int index, bool alt);
};

int Table_1405fe450::TESRace_GetModel(int index, bool alt)
{
    int64_t i = index;
    if (alt)
        i += 6;
    else
        i += 4;
    Entry_1405fe450* entry = &entries[i];
    if (!BSFixedString_QLength((char*)entry + 8))
        entry = &entries[4];
    if (entry)
        return entry->Apply();
    return 0;
}
}   // namespace f4m_1405fe450

// @f4 0x1405fe900
// TESRace::ClearData   tesrace.cpp:335
namespace f4m_1405fe910 {
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
};
class TESModel {
public:
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void CopyComponent();
  virtual void ClearData();
  char modelData[40];
};
struct EquipSlotData {
  void *equipSlot;
  BSFixedString name;
};
template <class T>
class RaceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager;
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class RaceHeapObject {
public:
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(&DAT_1438cc980), p, false);
  }
};
class BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;
extern void BGSAnimationSubGraphDataSingleton_ClearSubGraphData(BGSAnimationSubGraphDataSingleton *, unsigned);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
class TESRace;
struct RaceEntry {
  TESRace *key;
  void *value;
  RaceEntry *next;
};
extern RaceEntry *DAT_143715fe8;
extern RaceEntry *DAT_143715fd8;
extern unsigned DAT_143715fcc, DAT_143715fd0;
class TESRace {
public:
  struct BodyMorphData : RaceHeapObject {
    ~BodyMorphData();
  };
  struct FaceRelatedData : RaceHeapObject {
    ~FaceRelatedData();
  };
  virtual void ClearData();
  char formHeader[8];
  unsigned formFlags, formID;
  bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
  char components[168];
  TESModel pSkeletonModel[2], pSkeletonChargenModel[2];
  char Data[256];
  float fClampFaceGeoValue, fClampFaceGeoValue2;
  TESModel pBodyTextureModels[2], pBehaviorGraph[2];
  char graphAndVoiceData[64];
  struct AttachArray {
    virtual ~AttachArray();
    virtual void InitializeData();
    virtual void CopyComponent();
    virtual void ClearData();
    char data[16];
  } AttachParents;
  BSFixedString cFormEditorID;
  void *pBloodImpactMaterial, *pDismemberBlood, *pMeatCapTextureSet,
      *pMeatCollarTextureSet;
  void *pCorpseOpenSound, *pCorpseCloseSound;
  BSFixedString cBipedObjectNameA[32];
  void *pBipedObjectConditionA[32];
  RaceArray<EquipSlotData> EquipSlotArray;
  unsigned uiValidEquipTypes;
  void *pUnarmedWeapon;
  TESRace *pMorphRace, *pArmorParentRace;
  void *pDialogueQuest;
  RaceArray<unsigned> SpeedOverrideA;
  RaceArray<BSFixedString> pPhonemeTargetsA;
  char MorphSliders[48];
  void *pBaseMoveTypesA[4];
  FaceRelatedData *pFaceRelatedData[2];
  BodyMorphData *pBodyMorphData[2];
};

// src: PC_PDB_2019 0x1405fe910
void TESRace::ClearData() {
  EquipSlotArray.Clear();
  for (int sex = 0; sex < 2; ++sex) {
    pSkeletonModel[sex].ClearData();
    pSkeletonChargenModel[sex].ClearData();
    pBodyTextureModels[sex].ClearData();
    pBehaviorGraph[sex].ClearData();
    if (pBodyMorphData[sex]) {
      delete pBodyMorphData[sex];
      pBodyMorphData[sex] = 0;
    }
  }
  SpeedOverrideA.Clear();
  pPhonemeTargetsA.Clear();
  pMeatCapTextureSet = 0;
  pMeatCollarTextureSet = 0;
  delete pFaceRelatedData[0];
  pFaceRelatedData[0] = 0;
  delete pFaceRelatedData[1];
  pFaceRelatedData[1] = 0;
  pMorphRace = 0;
  if (!IsTemporary())
    BGSAnimationSubGraphDataSingleton_ClearSubGraphData(DAT_1458ced70, formID);
  AttachParents.ClearData();
  unsigned hash;
  BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(this), 0);
  if (!DAT_143715fe8)
    return;
  RaceEntry *entry = DAT_143715fe8 + (hash & (DAT_143715fcc - 1));
  if (!entry->next)
    return;
  RaceEntry *prev = 0;
  do {
    if (entry->key == this) {
      RaceEntry *next = entry->next;
      if (next == DAT_143715fd8) {
        if (prev)
          prev->next = DAT_143715fd8;
        entry->next = 0;
      } else {
        entry->next = 0;
        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
        next->next = 0;
      }
      ++DAT_143715fd0;
      break;
    }
    prev = entry;
    entry = entry->next;
  } while (entry != DAT_143715fd8);
}
}   // namespace f4m_1405fe910

// @f4 0x140602be0
// TESRace::GetDefaultHeadPart   tesrace.cpp:2761
namespace f4m_140602bf0 {
struct Entry
{
    std::aligned_storage<0x74, 4>::type entryState;
    uint32_t identifier;
};

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool Get(uint32_t index, Entry*& entry) const
    {
        if (index >= count)
            return false;
        entry = entries[index];
        return true;
    }
};

struct EntryGroup
{
    std::aligned_storage<0x30, 8>::type groupState;
    EntryArray* array;
};

struct GroupCollection
{
    std::aligned_storage<0x698, 8>::type collectionState;
    EntryGroup* groups[1];

    Entry* TESRace_GetDefaultHeadPart(int32_t groupIndex, uint32_t identifier) const;
};

Entry* GroupCollection::TESRace_GetDefaultHeadPart(int32_t groupIndex, uint32_t identifier) const
{
    Entry* found = 0;
    EntryGroup* group = groups[groupIndex];
    if (group && group->array)
    {
        EntryArray* array = group->array;
        Entry* entry;
        uint32_t index = 0;
        while (!found && array->Get(index, entry))
        {
            if (entry->identifier == identifier)
                found = entry;
            ++index;
        }
    }
    return found;
}
}   // namespace f4m_140602bf0

// @f4 0x140602c40
// TESRace::AddDefaultHeadPart   tesrace.cpp:2778
namespace f4m_140602c50 {
bool IsSelectedValue(int32_t value);

struct Slotted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;
    int32_t slotType;
};

struct SlottedList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SlotGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SlottedList* items;
};

struct SlotOwner;
inline SlotGroup* GetGroup(SlotOwner* owner, int32_t slot) {
    return reinterpret_cast<SlotGroup**>(reinterpret_cast<char*>(owner) + 0x698)[slot];
}

void TESRace_RemoveDefaultHeadPart(SlotOwner* owner, int32_t slot);
bool TESRace_AddDefaultHeadPartSimple(SlotOwner* owner, int32_t slot, Slotted* item);

// Clears slot first when item's type is selected and the slot already holds an item of that type, then equips.
bool TESRace_AddDefaultHeadPart(SlotOwner* owner, int32_t slot, Slotted* item) {
    if (item) {
    if (IsSelectedValue(item->slotType)) {
        SlotGroup* group = GetGroup(owner, slot);
        Slotted* found = 0;
        int32_t type = item->slotType;
        if (group && group->items) {
            SlottedList* items = group->items;
            for (uint32_t i = 0; !found && i < items->size; ++i) {
                Slotted* candidate = static_cast<Slotted**>(items->data)[i];
                if (candidate->slotType == type) {
                    found = candidate;
                }
            }
            if (found) {
                TESRace_RemoveDefaultHeadPart(owner, slot);
            }
        }
    }
    return TESRace_AddDefaultHeadPartSimple(owner, slot, item);
    }
    return false;
}
}   // namespace f4m_140602c50

// @f4 0x140602ea0
// TESRace::SetDefaultHeadPart   tesrace.cpp:2824
namespace f4m_140602eb0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown140602eb0Allocate(size_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140602eb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The array part that can change its allocation size.
struct Unknown140602eb0ArrayBase : BSTArrayBase {
    bool BSTArrayBase_SetAllocSize(const Unknown140602eb0Functor& functor, uint32_t allocSize, uint32_t newAllocSize, uint32_t elemSize);
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class Unknown140602eb0Item;

// A BSTArray of pointers on the heap allocator.
struct Unknown140602eb0Array : BSTArrayHeapAllocator, Unknown140602eb0ArrayBase {
    Unknown140602eb0Item** Data() const { return static_cast<Unknown140602eb0Item**>(data); }

    void Reserve(uint32_t count)
    {
        Unknown140602eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(functor, capacity, count, sizeof(Unknown140602eb0Item*));
        functor.vtable = DAT_142c496c8;
    }

    void AddNull()
    {
        Unknown140602eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140602eb0Item*));
        functor.vtable = DAT_142c496c8;
        Unknown140602eb0Item** slot = Data() + index;
        if (slot) {
            *slot = nullptr;
        }
    }

    void Add(Unknown140602eb0Item* item)
    {
        Unknown140602eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140602eb0Item*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown140602eb0Item** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

};

// The 0x68-byte record that holds the array.
struct Unknown140602eb0Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Unknown140602eb0Array* items;
};

Unknown140602eb0Record* TESRace_FaceRelatedData_ctor(void* block);

// The owner of one record per slot.
struct Unknown140602eb0 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    Unknown140602eb0Record* records[1]; // indexed by slot
};

// Stores item at index in the item array of the record for slot, creating the record and the array when missing and
// growing the array when it is too short.
void TESRace_SetDefaultHeadPart(Unknown140602eb0* owner, int32_t slot, uint32_t index, Unknown140602eb0Item* item)
{
    if (item) {
        Unknown140602eb0Record*& entry = owner->records[slot];
        Unknown140602eb0Record* record = entry;
        if (!record) {
            void* block = Unknown140602eb0Allocate(0x68);
            if (block) {
                record = TESRace_FaceRelatedData_ctor(block);
            } else {
                record = nullptr;
            }
            entry = record;
        }
        if (!record->items) {
            Unknown140602eb0Array* array = static_cast<Unknown140602eb0Array*>(Unknown140602eb0Allocate(sizeof(Unknown140602eb0Array)));
            if (array) {
                BSTArrayHeapAllocator_ctor(array);
                BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
            } else {
                array = nullptr;
            }
            record->items = array;
        }
        Unknown140602eb0Array* array = record->items;
        uint32_t size = array->size;
        if (size <= index) {
            record->items->Reserve(index + 1);
            for (uint32_t i = size + 1; i < index - 1; ++i) {
                record->items->AddNull();
            }
            record->items->Add(item);
        } else {
            array->Data()[index] = item;
        }
    }
}
}   // namespace f4m_140602eb0

// @f4 0x140603090
// TESRace::RemoveDefaultHeadPart   tesrace.cpp:3074
namespace f4m_1406030a0 {
// src: reasoned (a list of pointers: data at 0x00, size at 0x10)
struct PointerList_1406030a0
{
    void BSTArray_Remove(uint32_t index, uint32_t count); // removes entries
    void BSTArray_scalar_deleting_destructor(uint32_t flags);                 // deleting destructor

    void**   data; // 0x00
    uint64_t unk08;
    uint32_t size; // 0x10
};

// src: reasoned
struct Slot_1406030a0
{
    uint8_t                unk00[0x30];
    PointerList_1406030a0* list; // 0x30
};

// src: reasoned
struct Owner_1406030a0
{
    void TESRace_RemoveDefaultHeadPart(int32_t slot, void* item);

    uint8_t         unk000[0x698];
    Slot_1406030a0* slots[1]; // 0x698
};

// Removes the item from the slot's list, deleting the list once it is empty.
void Owner_1406030a0::TESRace_RemoveDefaultHeadPart(int32_t slot, void* item)
{
    Slot_1406030a0* s = slots[slot];
    if (s && s->list)
    {
        PointerList_1406030a0* list = s->list;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < list->size && index == 0xFFFFFFFF; ++i)
        {
            if (list->data[i] == item)
                index = i;
        }
        if (index < 0xFFFFFFFF)
            list->BSTArray_Remove(index, 1);
        if (slots[slot]->list->size == 0)
        {
            PointerList_1406030a0* empty = slots[slot]->list;
            if (empty)
                empty->BSTArray_scalar_deleting_destructor(1);
            slots[slot]->list = NULL;
        }
    }
}
}   // namespace f4m_1406030a0

// @f4 0x1406031b0
// TESRace::AddAvailableHairColor   tesrace.cpp:2863
namespace f4m_1406031c0 {
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor

// A list of item pointers (0x18 bytes).
struct L31C0List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    L31C0List()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base.size);
    }
};

// A holder made per kind (0x68 bytes): its item list at +0x20.
struct L31C0Holder {
    char unk00[0x20];      // 00
    L31C0List* items;      // 20
    char unk28[0x40];      // 28
};

// The owner of the holders: one per kind at +0x698.
struct L31C0Owner {
    char unk000[0x698];        // 000
    L31C0Holder* holders[1];   // 698
};

L31C0Holder* TESRace_FaceRelatedData_ctor(void* memory);  // constructs a holder

// Allocates from the heap through the manager singleton.
__forceinline void* L31C0Allocate(size_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// src: reasoned name (adds an item to a kind's list; the real name is not known yet).
// Makes the kind's holder and its item list on first use, then appends the item.
void TESRace_AddAvailableHairColor(L31C0Owner* owner, int32_t kind, void* item)
{
    if (!item) {
        return;
    }
    L31C0Holder*& slot = owner->holders[kind];
    L31C0Holder* holder = slot;
    if (!holder) {
        void* memory = L31C0Allocate(sizeof(L31C0Holder));
        holder = memory ? TESRace_FaceRelatedData_ctor(memory) : NULL;
        slot = holder;
    }
    if (!holder->items) {
        void* memory = L31C0Allocate(sizeof(L31C0List));
        holder->items = memory ? new (memory) L31C0List : NULL;
    }
    L31C0List* list = holder->items;
    const uint32_t index = list->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&list->allocator),
                                                       list->allocator.capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(list->allocator.data)[index]) void*(item);
    }
}
}   // namespace f4m_1406031c0

// @f4 0x1406032e0
// TESRace::AddPresetNPC   tesrace.cpp:2849
namespace f4m_1406032f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x698];
    Object2* m698;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object4* m18;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object5
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1438cc980[];
void* TESRace_FaceRelatedData_ctor(Object3*);
Object3* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(Object3*);

void TESRace_AddPresetNPC(void* apThis, int aeSex, void* apNPC)
{
    StackObj20 tmp;
    if (apNPC != 0)
    {
        Object* sub = (Object*)((uint8_t*)apThis + (__int64)aeSex * 8);
        Object2* value9 = sub->m698;
        if (sub->m698 == 0)
        {
            void* value4 = sub->m698;
            if (DAT_1438cce00 != 2)
            {
                void* value2 = sub->m698;
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                value4 = value2;
            }
            Object3* result2 = (Object3*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x68, 0, 0));
            void* value8;
            if (result2 != 0)
            {
                void* result3 = TESRace_FaceRelatedData_ctor(result2);
                value8 = result3;
            }
            else
            {
                value8 = 0;
            }
            sub->m698 = (Object2*)value8;
            value9 = (Object2*)value8;
        }
        Object* value16 = sub;
        if (value9->m18 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Object3* result5 = (Object3*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x18, 0, 0));
            Object3* value15;
            if (result5 != 0)
            {
                BSTArrayHeapAllocator_ctor(result5);
                BSTArrayBase_ctor(&result5->m10);
                value15 = result5;
            }
            else
            {
                value15 = 0;
            }
            value9->m18 = (Object4*)value15;
            value16 = (Object*)value15;
        }
        Object4* value17 = value9->m18;
        int value18 = value9->m18->m8;
        void* value19 = &value9->m18->m10;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = value17;
        unsigned int result8 = BSTArrayBase_AddUninitialized(value19, &tmp, value18, 8);
        if (result8 != -1)
        {
            void* sub2 = (void*)((uint8_t*)value17->m0 + (__int64)result8 * 8);
            if (sub2 != 0)
            {
                *(void**)sub2 = apNPC;
            }
        }
    }
}
}   // namespace f4m_1406032f0

// @f4 0x140603770
// TESRace::InitializeRootBehaviorGraphNames   tesrace.cpp:2686
namespace f4m_140603780 {
// A path buffer (0x120 bytes): its storage, the text pointer and the length.
struct P3780Path {
    char storage[0x108];     // 000
    const char* text;        // 108
    uint32_t length;         // 110
    char unk114[0x0C];       // 114

    P3780Path() : text(NULL), length(0) {}

    const char* c_str() const
    {
        return text ? text : "";
    }
};

// A pooled string.
struct P3780Name {
    void* data;   // 00
};

// A model slot (0x30 bytes): slot 7 (vtable offset 0x38) gives the model's path.
class P3780Model {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const char* GetModelPath();  // 7

    char unk08[0x28];        // 08
};

// The object whose two model names are rebuilt.
struct P3780Object {
    char unk000[0x1D8];          // 000
    uint32_t flags;              // 1D8 (bit 9: one model for both)
    char unk1DC[0x10C];          // 1DC
    P3780Model models[2];        // 2E8
    P3780Name names[2];          // 348
};

void FilePathUtilities_SplitPath(const char* path, P3780Path* folder, P3780Path* file);          // splits a path
bool AnimationSystemUtils_GetRootBehaviorFilenameFromProject(const char* folder, const char* file, P3780Path* result);        // builds the name
P3780Name* BSFixedString_ctor_2(P3780Name* name, const char* text);                       // makes a pooled string
void BSFixedString_op_assign(P3780Name* name, const P3780Name* other);                       // assigns a pooled string
void BSFixedString_dtor(P3780Name* name);                                               // destroys the string

inline bool P3780Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (rebuilds the model names; the real name is not known yet).
// For each of the two models (the first for both when flag 9 is set): splits its path and stores the name built
// from the parts in the object's names at +0x348.
void TESRace_InitializeRootBehaviorGraphNames(P3780Object* object)
{
    for (uint32_t i = 0; i < 2; ++i) {
        P3780Path built;
        P3780Path folder;
        P3780Path file;
        const int32_t index = P3780Bit(object->flags, 9) ? 0 : static_cast<int32_t>(i);
        FilePathUtilities_SplitPath(object->models[index].GetModelPath(), &folder, &file);
        if (AnimationSystemUtils_GetRootBehaviorFilenameFromProject(folder.c_str(), file.c_str(), &built)) {
            P3780Name name;
            BSFixedString_op_assign(&object->names[i], BSFixedString_ctor_2(&name, built.c_str()));
            BSFixedString_dtor(&name);
        }
    }
}
}   // namespace f4m_140603780

// @f4 0x1406038b0
// TESRace::StripFacegenTextures   tesrace.cpp:2702
namespace f4m_1406038c0 {
// Gamebryo scene-graph and facegen types; the shared headers do not carry them yet.

class NiRTTI;
class NiAVObject;
class BSShaderProperty;

// The face objects a facegen node owns.
class BSFaceGenData
{
public:
    uint8_t m_unused[0x128];      // 0x000
    NiAVObject** m_faceObjects;   // 0x128
    uint8_t m_unused130[2];       // 0x130
    uint16_t m_numFaceObjects;    // 0x132
};

// One texture of a facegen texture set.
class BSFaceGenTexture
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual const NiRTTI* GetRTTI();   // vtable slot 2

    uint8_t m_unused08[0x28];      // 0x08
    uint64_t m_flags;              // 0x30
    uint8_t m_unused38[0x20];      // 0x38
    BSShaderProperty* m_property;  // 0x58
};

// The texture set a facegen node carries.
class BSFaceGenTextureSet
{
public:
    uint8_t m_unused[0x138];       // 0x000
    BSFaceGenTexture* m_texture;   // 0x138
};

// The shader property whose textures are released.
class BSShaderProperty
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void ReleaseTextures();   // vtable slot 10
};

class NiAVObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual BSFaceGenData* GetFaceGenData();       // vtable slot 4
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual BSFaceGenTextureSet* GetTextureSet();  // vtable slot 8
};

class TESRace
{
public:
    void StripFacegenTextures(NiAVObject* apObj);
};

// The RTTI record of the texture class the facegen code recognises.
extern "C" const NiRTTI BSLightingShaderProperty_ms_RTTI;

// src: PC_PDB_2019 0x1406038c0
void TESRace::StripFacegenTextures(NiAVObject* apObj)
{
    if (!apObj)
        return;

    BSFaceGenData* pData = apObj->GetFaceGenData();
    BSFaceGenTexture* pTexture = 0;
    if (pData)
    {
        for (uint32_t i = 0; i < pData->m_numFaceObjects; ++i)
            this->StripFacegenTextures(pData->m_faceObjects[i]);
    }
    else if (apObj->GetTextureSet() != 0 &&
             (pTexture = apObj->GetTextureSet()->m_texture) != 0 &&
             pTexture->GetRTTI() == &BSLightingShaderProperty_ms_RTTI &&
             ((pTexture->m_flags & 0x200000) > 0 || (pTexture->m_flags & 0x400) > 0))
    {
        pTexture->m_property->ReleaseTextures();
    }
}
}   // namespace f4m_1406038c0

// @f4 0x1406039f0
// TESRace::GetDismemberBloodArt   tesrace.cpp:3136
namespace f4m_140603a00 {
extern "C" void* BGSBodyPartData_pDefaultBodyPartData;
extern "C" void* BGSBodyPartData_GetBodyPart(void* self, uint32_t index);

struct Cls_140603a00 {
    uint8_t unk00[0x378];
    void* p378;
    uint8_t unk380[0x30];
    void* p3b0;
};

extern "C" void* TESRace_GetDismemberBloodArt(Cls_140603a00* self, uint32_t index)
{
    void* result = self->p3b0;
    if (index != 0xFFFFFFFFU) {
        void* p = self->p378;
        void* base = BGSBodyPartData_pDefaultBodyPartData;
        if (p != nullptr) {
            base = p;
        }
        if (base != nullptr) {
            void* obj = BGSBodyPartData_GetBodyPart(base, index);
            if (obj != nullptr) {
                void* v = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x128);
                if (v != nullptr) {
                    result = v;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140603a00

// @f4 0x140603a50
// TESRace::GetMeatCapTextureSet   tesrace.cpp:3157
namespace f4m_140603a60 {
struct Entry_140603a60
{
    char pad00[0x140];
    void* value;            // 0x140
};

struct Container_140603a60
{
    char pad00[0x378];
    void* source;           // 0x378
    char pad380[0x38];
    void* fallback;         // 0x3b8

    void* TESRace_GetMeatCapTextureSet(int index);
};

extern void* BGSBodyPartData_pDefaultBodyPartData;
Entry_140603a60* BGSBodyPartData_GetBodyPart(void* source, int index);

void* Container_140603a60::TESRace_GetMeatCapTextureSet(int index)
{
    void* result = fallback;
    if (index != -1)
    {
        void* src = source ? source : BGSBodyPartData_pDefaultBodyPartData;
        if (src)
        {
            Entry_140603a60* entry = BGSBodyPartData_GetBodyPart(src, index);
            if (entry && entry->value)
                result = entry->value;
        }
    }
    return result;
}
}   // namespace f4m_140603a60

// @f4 0x140603ac0
// TESRace::GetMeatCollarTextureSet   tesrace.cpp:3188
namespace f4m_140603ad0 {
extern "C" void* BGSBodyPartData_pDefaultBodyPartData;
extern "C" void* BGSBodyPartData_GetBodyPart(void* self, int index);

struct Cls_140603ad0 {
    uint8_t unk00[0x378];
    void* unk378;
    uint8_t unk380[0x40];
    void* unk3c0;
};

extern "C" void* TESRace_GetMeatCollarTextureSet(Cls_140603ad0* self, int index)
{
    void* rbx = self->unk3c0;
    if (index != -1) {
        void* rax = self->unk378;
        void* rcx = BGSBodyPartData_pDefaultBodyPartData;
        if (rax != nullptr) {
            rcx = rax;
        }
        if (rcx != nullptr) {
            void* result = BGSBodyPartData_GetBodyPart(rcx, index);
            if (result != nullptr) {
                void* rax2 = *reinterpret_cast<void**>(static_cast<uint8_t*>(result) + 0x148);
                if (rax2 != nullptr) {
                    rbx = rax2;
                }
            }
        }
    }
    return rbx;
}
}   // namespace f4m_140603ad0

// @f4 0x140603b30
// TESRace::GetOnCrippleExplosion   tesrace.cpp:3235
namespace f4m_140603b40 {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xC0];
    BGSExplosion* onCrippleExplosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetOnCrippleExplosion(BGSBodyPart* part);

    uint8_t pad000[0x208];
    BGSExplosion* onCrippleExplosion;
};

// The body part's on cripple explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetOnCrippleExplosion(BGSBodyPart* part)
{
    BGSExplosion* result = onCrippleExplosion;
    if (part && part->onCrippleExplosion) {
        result = part->onCrippleExplosion;
    }
    return result;
}
}   // namespace f4m_140603b40

// @f4 0x140603b60
// TESRace::GetOnCrippleGenericDebris   tesrace.cpp:3252
namespace f4m_140603b70 {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xB8];
    BGSDebris* onCrippleGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetOnCrippleGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x210];
    BGSDebris* onCrippleGenericDebris;
};

// The body part's on cripple generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetOnCrippleGenericDebris(BGSBodyPart* part)
{
    BGSDebris* result = onCrippleGenericDebris;
    if (part && part->onCrippleGenericDebris) {
        result = part->onCrippleGenericDebris;
    }
    return result;
}
}   // namespace f4m_140603b70

// @f4 0x140603b90
// TESRace::GetOnCrippleGenericDebrisCount   tesrace.cpp:3269
namespace f4m_140603ba0 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11B];
    uint8_t onCrippleGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetOnCrippleGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x224];
    uint8_t onCrippleGenericDebrisCount;
};

// The body part's on cripple generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetOnCrippleGenericDebrisCount(BGSBodyPart* part)
{
    uint8_t result = onCrippleGenericDebrisCount;
    if (part) {
        uint8_t partCount = part->onCrippleGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603ba0

// @f4 0x140603bf0
// TESRace::GetOnCrippleImpactDataSet   tesrace.cpp:3303
namespace f4m_140603c00 {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xF8];
    BGSImpactDataSet* onCrippleImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetOnCrippleImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x218];
    BGSImpactDataSet* onCrippleImpactDataSet;
};

// The body part's on cripple impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetOnCrippleImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = onCrippleImpactDataSet;
    if (part && part->onCrippleImpactDataSet) {
        result = part->onCrippleImpactDataSet;
    }
    return result;
}
}   // namespace f4m_140603c00

// @f4 0x140603c20
// TESRace::GetOnCrippleDecalCount   tesrace.cpp:3320
namespace f4m_140603c30 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11E];
    uint8_t onCrippleDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetOnCrippleDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x225];
    uint8_t onCrippleDecalCount;
};

// The body part's on cripple decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetOnCrippleDecalCount(BGSBodyPart* part)
{
    uint8_t result = onCrippleDecalCount;
    if (part) {
        uint8_t partCount = part->onCrippleDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603c30

// @f4 0x140603c50
// TESRace::GetDismemberExplosion   tesrace.cpp:3340
namespace f4m_140603c60 {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xA8];
    BGSExplosion* dismemberExplosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetDismemberExplosion(BGSBodyPart* part);

    uint8_t pad000[0x228];
    BGSExplosion* dismemberExplosion;
};

// The body part's dismember explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetDismemberExplosion(BGSBodyPart* part)
{
    BGSExplosion* result = dismemberExplosion;
    if (part && part->dismemberExplosion) {
        result = part->dismemberExplosion;
    }
    return result;
}
}   // namespace f4m_140603c60

// @f4 0x140603c80
// TESRace::GetDismemberGenericDebris   tesrace.cpp:3357
namespace f4m_140603c90 {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xA0];
    BGSDebris* dismemberGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetDismemberGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x230];
    BGSDebris* dismemberGenericDebris;
};

// The body part's dismember generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetDismemberGenericDebris(BGSBodyPart* part)
{
    BGSDebris* result = dismemberGenericDebris;
    if (part && part->dismemberGenericDebris) {
        result = part->dismemberGenericDebris;
    }
    return result;
}
}   // namespace f4m_140603c90

// @f4 0x140603cb0
// TESRace::GetDismemberGenericDebrisCount   tesrace.cpp:3374
namespace f4m_140603cc0 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11A];
    uint8_t dismemberGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetDismemberGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x244];
    uint8_t dismemberGenericDebrisCount;
};

// The body part's dismember generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetDismemberGenericDebrisCount(BGSBodyPart* part)
{
    uint8_t result = dismemberGenericDebrisCount;
    if (part) {
        uint8_t partCount = part->dismemberGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603cc0

// @f4 0x140603d10
// TESRace::GetDismemberImpactDataSet   tesrace.cpp:3408
namespace f4m_140603d20 {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xE8];
    BGSImpactDataSet* dismemberImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetDismemberImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x238];
    BGSImpactDataSet* dismemberImpactDataSet;
};

// The body part's dismember impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetDismemberImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = dismemberImpactDataSet;
    if (part && part->dismemberImpactDataSet) {
        result = part->dismemberImpactDataSet;
    }
    return result;
}
}   // namespace f4m_140603d20

// @f4 0x140603d40
// TESRace::GetDismemberDecalCount   tesrace.cpp:3425
namespace f4m_140603d50 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11D];
    uint8_t dismemberDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetDismemberDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x245];
    uint8_t dismemberDecalCount;
};

// The body part's dismember decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetDismemberDecalCount(BGSBodyPart* part)
{
    uint8_t result = dismemberDecalCount;
    if (part) {
        uint8_t partCount = part->dismemberDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603d50

// @f4 0x140603d70
// TESRace::GetExplosion   tesrace.cpp:3442
namespace f4m_140603d80 {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x90];
    BGSExplosion* explosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetExplosion(BGSBodyPart* part);

    uint8_t pad000[0x248];
    BGSExplosion* explosion;
};

// The body part's explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetExplosion(BGSBodyPart* part)
{
    BGSExplosion* result = explosion;
    if (part && part->explosion) {
        result = part->explosion;
    }
    return result;
}
}   // namespace f4m_140603d80

// @f4 0x140603da0
// TESRace::GetExplosionGenericDebris   tesrace.cpp:3459
namespace f4m_140603db0 {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x88];
    BGSDebris* explosionGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetExplosionGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x250];
    BGSDebris* explosionGenericDebris;
};

// The body part's explosion generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetExplosionGenericDebris(BGSBodyPart* part)
{
    BGSDebris* result = explosionGenericDebris;
    if (part && part->explosionGenericDebris) {
        result = part->explosionGenericDebris;
    }
    return result;
}
}   // namespace f4m_140603db0

// @f4 0x140603dd0
// TESRace::GetExplosionGenericDebrisCount   tesrace.cpp:3476
namespace f4m_140603de0 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11C];
    uint8_t explosionGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetExplosionGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x264];
    uint8_t explosionGenericDebrisCount;
};

// The body part's explosion generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetExplosionGenericDebrisCount(BGSBodyPart* part)
{
    uint8_t result = explosionGenericDebrisCount;
    if (part) {
        uint8_t partCount = part->explosionGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603de0

// @f4 0x140603e30
// TESRace::GetExplosionImpactDataSet   tesrace.cpp:3510
namespace f4m_140603e40 {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xF0];
    BGSImpactDataSet* explosionImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetExplosionImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x258];
    BGSImpactDataSet* explosionImpactDataSet;
};

// The body part's explosion impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetExplosionImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = explosionImpactDataSet;
    if (part && part->explosionImpactDataSet) {
        result = part->explosionImpactDataSet;
    }
    return result;
}
}   // namespace f4m_140603e40

// @f4 0x140603e60
// TESRace::GetExplosionDecalCount   tesrace.cpp:3527
namespace f4m_140603e70 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11F];
    uint8_t explosionDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetExplosionDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x265];
    uint8_t explosionDecalCount;
};

// The body part's explosion decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetExplosionDecalCount(BGSBodyPart* part)
{
    uint8_t result = explosionDecalCount;
    if (part) {
        uint8_t partCount = part->explosionDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603e70

// @f4 0x140604480
// TESRace::GetMorphSlider   tesrace.cpp:3613
namespace f4m_140604490 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140604490 { uint32_t key; void* value; Entry_140604490* next; };

struct Table_140604490 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140604490* sentinel;
    uint8_t pad18[0x8];
    Entry_140604490* entries;

    __forceinline Entry_140604490* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry_140604490* result = 0;
        if (entries) {
            Entry_140604490* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140604490 {
    uint8_t pad0[0x650];
    Table_140604490 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140604490(Owner_140604490* table, uint32_t key)
{
    void* value = 0;
    Entry_140604490* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140604490

// @f4 0x140604790
// TESRace::CreateFacialBoneRegion   tesrace.cpp:4207
namespace f4m_1406047a0 {
// src: PC_PDB_2019 0x1406047a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4a948[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* TESRace_FaceRelatedData_ctor(uint8_t*);
uint8_t* BGSCharacterMorph_FacialBoneRegion_ctor(uint8_t*, uint32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* BSTArrayBase_ctor(uint8_t*);
uint8_t* BSTArrayHeapAllocator_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* TESRace_CreateFacialBoneRegion(uint8_t* self, int32_t a1, uint32_t a2)
{
    uint64_t l18[2];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint8_t* r3;
    uint64_t t4;
    uint8_t* r5;
    uint8_t* r6;
    uint64_t t7;
    uint64_t t8;
    uint32_t t9;
    uint32_t r10;
    t0 = *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698);
    if ((t0 == (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        r1 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x68, 0, false);
        if (((uint64_t)r1 != (uint64_t)0)) {
            r2 = TESRace_FaceRelatedData_ctor(r1);
            v0 = r2;
        } else {
            v0 = 0;
        }
        *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698) = (uint64_t)v0;
        v1 = v0;
    } else {
        v1 = (uint8_t*)t0;
    }
    if ((*(uint64_t*)(v1 + 0x40) == (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        r3 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x18, 0, false);
        if (((uint64_t)r3 != (uint64_t)0)) {
            BSTArrayHeapAllocator_ctor(r3);
            BSTArrayBase_ctor((r3 + 0x10));
            v2 = r3;
        } else {
            v2 = 0;
        }
        t4 = *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698);
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x40) = (uint64_t)v2;
        v3 = (uint8_t*)t4;
    } else {
        v3 = v1;
    }
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r5 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x90, 0, false);
    if (((uint64_t)r5 != (uint64_t)0)) {
        r6 = BGSCharacterMorph_FacialBoneRegion_ctor(r5, a2);
        v4 = r6;
        v5 = r6;
    } else {
        v4 = 0;
        v5 = 0;
    }
    t7 = *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698);
    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x40);
    t9 = *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x8);
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
    *(uint64_t*)((uint8_t*)l18 + 0x8) = t8;
    r10 = BSTArrayBase_AddUninitialized((uint8_t*)(t8 + (uint64_t)0x10), ((uint8_t*)l18), t9, 8);
    if ((r10 != 0xffffffffu)) {
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)t8) + ((uint64_t)r10 * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t8) + ((uint64_t)r10 * (uint64_t)8))) = (uint64_t)v5;
        }
    }
    return v5;
}
}   // namespace f4m_1406047a0

// @f4 0x140604cc0
// TESRace::CalcFacialBoneTransform   tesrace.cpp:4312
namespace f4m_140604cd0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

class EffectTarget;
struct EffectEntry {
    uint64_t key;
    EffectTarget* value;
    EffectEntry* next;
};

// A BSTHashMap of 64-bit keys to targets.  src: modding community (BSTHashMap)
struct EffectMap {
    bool GetAt(const uint64_t& key, EffectTarget*& value) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        EffectEntry* found = 0;
        if (entries) {
            EffectEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result) {
            value = found->value;
        }
        return result;
    }

    uint8_t unk00[0x4c];
    uint32_t capacity;
    uint64_t unk50;
    EffectEntry* sentinel;
    uint64_t unk60;
    EffectEntry* entries;
};

struct EffectManager;
EffectMap* TESRace_GetFacialBoneRegion_2(EffectManager* manager, uint32_t index);
void BGSCharacterMorph_TransformMinMax_CalcWeightedTransform(EffectTarget* target, void* source, void* data, float strength);

// Applies the effect to the target stored for key in map index; false when there is none.
bool TESRace_CalcFacialBoneTransform(EffectManager* manager, void* source, const uint64_t* key, uint32_t index, void* data, float strength) {
    EffectMap* map = TESRace_GetFacialBoneRegion_2(manager, index);
    if (!map) {
        return false;
    }
    EffectTarget* target;
    if (map->GetAt(*key, target) && target) {
        BGSCharacterMorph_TransformMinMax_CalcWeightedTransform(target, source, data, strength);
        return true;
    }
    return false;
}
}   // namespace f4m_140604cd0

// @f4 0x1406064e0
// TESRace::GetBodyMorphBoneModifiers   tesrace.cpp:4174
namespace f4m_1406064f0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSFixedString_6064f0 { uint64_t pData; };

namespace BGSCharacterMorph {
    struct BONE_MODIFIER_MIN_MAX { float fMinY; float fMinZ; float fMaxY; float fMaxZ; };
}

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct Entry_1406064f0 { uint64_t key; void* value; Entry_1406064f0* next; };

struct Table_1406064f0 {
    uint8_t pad00[0x38];
    uint32_t unk38;
    uint32_t capacity;
    uint8_t pad40[0x8];
    Entry_1406064f0* sentinel;
    uint8_t pad50[0x8];
    Entry_1406064f0* entries;

    __forceinline Entry_1406064f0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1406064f0* result = 0;
        if (entries) {
            Entry_1406064f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

class TESRace {
public:
    uint8_t pad00[0x6a8];
    Table_1406064f0* pBodyMorphData[2];

    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString_6064f0& arBoneName) const;
};

// src: PC_PDB_2019 0x1406064f0
BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* TESRace::GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString_6064f0& arBoneName) const
{
    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* value = 0;
    Table_1406064f0* table = pBodyMorphData[aeSex];
    if (table) {
        Entry_1406064f0* entry = table->find(arBoneName.pData);
        if (entry)
            value = static_cast<BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*>(entry->value);
    }
    return value;
}
}   // namespace f4m_1406064f0

// @f4 0x140606650
// TESRace::SetWrinkleMapPath   tesrace.cpp:4337
namespace f4m_140606660 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* manager, int* initState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSFixedString_606660 {
    char* data;
};

extern "C" BSFixedString_606660& BSFixedString_op_shift_left(BSFixedString_606660& str, const char* value);

struct TESRaceFaceRelatedData {
    uint8_t pad00[0x60];
    BSFixedString_606660 name;
};

extern "C" TESRaceFaceRelatedData* TESRace_FaceRelatedData_ctor(TESRaceFaceRelatedData* object);

struct TESRaceFaceData {
    uint8_t pad00[0x698];
    TESRaceFaceRelatedData* entries[1];
};

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class TESRace {
public:
    void SetWrinkleMapPath(SEX aSex, char const* apPath);
};

// src: PC_PDB_2019 0x140606660
void TESRace::SetWrinkleMapPath(SEX aSex, char const* apPath)
{
    TESRaceFaceData* faceData = (TESRaceFaceData*)this;
    TESRaceFaceRelatedData* data = faceData->entries[(int)aSex];
    if (!data) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        data = (TESRaceFaceRelatedData*)MemoryManager_Allocate(DAT_1438cc980, 0x68, 0, false);
        if (data)
            data = TESRace_FaceRelatedData_ctor(data);
        faceData->entries[(int)aSex] = data;
    }
    BSFixedString_op_shift_left(data->name, apPath);
}
}   // namespace f4m_140606660

// @f4 0x1406066e0
// TESRace::GetBipedObjectCount   tesrace.cpp:2080
namespace f4m_1406066f0 {
// Table of 32 pointer slots placed after an unnamed prefix of fields.
struct SlotTable {
    unsigned char prefix[0x3d8];
    void* slots[32];
};

int BSFixedString_QLength(void** slot);

uint32_t TESRace_GetBipedObjectCount(SlotTable* table) {
    uint32_t matches = 0;
    for (uint32_t index = 0; index < 32; ++index) {
        if (BSFixedString_QLength(&table->slots[index]) != 0) {
            ++matches;
        }
    }
    return matches;
}
}   // namespace f4m_1406066f0

// @f4 0x140606770
// TESRace::SetFaceDetailsTextureSet   tesrace.cpp:2321
namespace f4m_140606780 {
struct BGSTextureSet;

struct BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct FaceRelatedData
{
    uint8_t pad0[0x8];
    BSTPointerArray* pTextureSets;
};

struct TESRace
{
    uint8_t pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c496c8[];
void* TESRace_FaceRelatedData_ctor(FaceRelatedData*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
bool BSTArrayBase_SetAllocSize(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

static inline BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>& MakeFunctor(
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f,
    void** outPtr)
{
    *outPtr = &f;
    return *(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>*)*outPtr;
}

void TESRace_SetFaceDetailsTextureSet(TESRace* apThis, int aeSex, uint32_t auiIndex, BGSTextureSet* apTextureSet)
{
    if (apTextureSet == 0)
        return;

    FaceRelatedData* faceData = apThis->pFaceRelatedData[aeSex];
    if (faceData == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x68, 0, 0);
        if (mem != 0)
            faceData = (FaceRelatedData*)TESRace_FaceRelatedData_ctor((FaceRelatedData*)mem);
        else
            faceData = 0;

        apThis->pFaceRelatedData[aeSex] = faceData;
    }

    if (faceData->pTextureSets == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, 0);
        BSTPointerArray* arr = (BSTPointerArray*)mem;
        if (mem != 0)
        {
            BSTArrayHeapAllocator_ctor((BSTArrayHeapAllocator*)arr);
            BSTArrayBase_ctor((BSTArrayBase*)arr);
        }
        else
        {
            arr = 0;
        }
        faceData->pTextureSets = arr;
    }

    uint32_t oldSize = faceData->pTextureSets->size;
    if (oldSize <= auiIndex)
    {
        BSTPointerArray* arr = faceData->pTextureSets;
        BSTArrayBase_SetAllocSize(&arr->size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), arr->capacity, auiIndex + 1, 8);

        uint32_t target = auiIndex - 1;
        uint32_t cur = oldSize + 1;
        if (cur < target)
        {
            uint64_t rem = (uint32_t)(target - cur);
            do
            {
                BSTPointerArray* curArr = faceData->pTextureSets;
                void* fPtr;
                uint32_t idx = curArr->AddUninitialized(MakeFunctor(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(curArr), &fPtr), curArr->capacity, 8);
                *(void**)fPtr = DAT_142c496c8;
                new (&((BGSTextureSet**)curArr->data)[idx]) BGSTextureSet*(0);
                --rem;
            } while (rem != 0);
        }

        BSTPointerArray* lastArr = faceData->pTextureSets;
        uint32_t idx = lastArr->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(lastArr), lastArr->capacity, 8);
        if (idx != 0xffffffff)
        {
            new (&((BGSTextureSet**)lastArr->data)[idx]) BGSTextureSet*(apTextureSet);
        }
    }
    else
    {
        ((BGSTextureSet**)faceData->pTextureSets->data)[auiIndex] = apTextureSet;
    }
}
}   // namespace f4m_140606780

// @f4 0x140606960
// TESRace::AddFaceDetailsTextureSet   tesrace.cpp:3060
namespace f4m_140606970 {
// The dynamic array created for one slot.  src: reasoned name
struct SlotList {
    char pad00[0x10];
    BSTArrayBase base;  // +0x10
};

// The control block created for one table slot.  src: reasoned name
struct SlotBlock {
    char pad00[8];
    SlotList* list;  // +0x08
};

// The table that owns the slots.  src: reasoned name
struct SlotTable {
    char pad000[0x698];
    SlotBlock* slots[1];  // +0x698
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool flag);
extern "C" SlotBlock* TESRace_FaceRelatedData_ctor(SlotBlock* block);
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" void AddUnique_f(SlotList* list, void* value);

// Returns the block of the indexed slot, creating it and its list on first
// use, then hands the value to the list.  src: reasoned name
void GetOrCreateSlot(SlotTable* self, int index, void* value)
{
    if (value == NULL)
        return;

    SlotBlock** slot = &self->slots[index];
    SlotBlock* block = *slot;
    if (block == NULL) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        SlotBlock* memory = (SlotBlock*)MemoryManager_Allocate(DAT_1438cc980, 0x68, 0, false);
        block = memory ? TESRace_FaceRelatedData_ctor(memory) : NULL;
        *slot = block;
    }

    if (block->list == NULL) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        SlotList* memory = (SlotList*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
        SlotList* list = memory;
        if (list != NULL) {
            BSTArrayHeapAllocator_ctor(list);
            BSTArrayBase_ctor(&list->base);
        } else {
            list = NULL;
        }
        block->list = list;
    }

    AddUnique_f(block->list, &value);
}
}   // namespace f4m_140606970

// @f4 0x140606a60
// TESRace::GetIsVampire   tesrace.cpp:3106
namespace f4m_140606a70 {
// Returns the engine singleton.  src: reasoned name
extern "C" void* BSTSingletonImplicit_QInstance();

// The object's virtual table.  src: reasoned name
struct InnerVtbl;

// The object's sub-object at +0x80.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;   // 0x00
};

// The virtual table.  src: reasoned name
struct InnerVtbl
{
    char pad000[8];
    bool (*m_pfn8)(Inner* self, void* a2, int a3);   // 0x08
};

// The singleton's state.  src: reasoned name
struct Singleton
{
    char pad000[0x8b0];
    void* m_p8b0;   // 0x8b0
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x80];
    Inner m_inner;   // 0x80
};

// Checks whether the sub-object accepts the singleton's value.
// src: reasoned name
bool TESRace_GetIsVampire(Self* self)
{
    BSTSingletonImplicit_QInstance();
    Singleton* p = (Singleton*)BSTSingletonImplicit_QInstance();
    if (p->m_p8b0 == NULL)
        goto fail;

    Inner* inner = (Inner*)((char*)self + 0x80);
    if (!inner->m_pVtbl->m_pfn8(inner, p->m_p8b0, 0))
        goto fail;

    return true;
fail:
    return false;
}
}   // namespace f4m_140606a70

// @f4 0x140606ab0
// TESRace::SetFormEditorID   tesrace.cpp:2059
namespace f4m_140606ac0 {
// TESRace_SetFormEditorID: TESRace, virtual function slot 59 (set editor ID). Copies a_name to a stack
// buffer; returns false when it already equals the current editor ID, otherwise stores it and
// returns true.

BSFixedString* BSFixedString_ctor_2(BSFixedString* a_string, const char* a_text);
void BSFixedString_dtor(BSFixedString* a_string);
void BSFixedString_op_shift_left(BSFixedString* a_string, const char* a_text);

class TESRace
{
public:
    virtual void Unk_00();

    bool TESRace_SetFormEditorID(const char* a_name);

    unsigned char pad008[0x398];
    BSFixedString editorID;
};

bool TESRace::TESRace_SetFormEditorID(const char* a_name)
{
    int length = static_cast<int>(strlen(a_name)) + 1;
    char* buffer = static_cast<char*>(_alloca(length));
    strcpy_s(buffer, length, a_name);
    BSFixedString name;
    bool same = editorID.pData == BSFixedString_ctor_2(&name, buffer)->pData;
    BSFixedString_dtor(&name);
    if (same) {
        return false;
    }
    BSFixedString_op_shift_left(&editorID, buffer);
    return true;
}
}   // namespace f4m_140606ac0

// @f4 0x140606dd0
// TESRace::GetMovementTypeSpeedOverrides   tesrace.cpp:2137
namespace f4m_140606de0 {
class BGSMovementType;

namespace Movement
{
    struct MaxSpeeds
    {
        float Speeds[7][4];
    };
}

class TESRace
{
    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType const* pMoveType;
        Movement::MaxSpeeds SpeedData;
    };

    uint8_t pad00[0x618];
    struct
    {
        MOVEMENT_SPEED_OVERRIDE* data;
        uint8_t pad08[8];
        unsigned int size;
    } SpeedOverrideA;

    bool GetMovementTypeSpeedOverrides(BGSMovementType const* apMoveType, Movement::MaxSpeeds& arOutSpeeds) const;
};

// src: PC_PDB_2019 0x140606de0
bool TESRace::GetMovementTypeSpeedOverrides(BGSMovementType const* apMoveType, Movement::MaxSpeeds& arOutSpeeds) const
{
    unsigned int index = 0;
    bool found = false;
    while (index < SpeedOverrideA.size && !found)
    {
        const MOVEMENT_SPEED_OVERRIDE* overrides = SpeedOverrideA.data;
        if (overrides[index].pMoveType == apMoveType)
        {
            for (unsigned int speed = 0; speed < 7; ++speed)
                for (unsigned int direction = 0; direction < 4; ++direction)
                    arOutSpeeds.Speeds[speed][direction] =
                        overrides[index].SpeedData.Speeds[speed][direction];
            found = true;
        }
        ++index;
    }
    return found;
}
}   // namespace f4m_140606de0

// @f4 0x140606e70
// TESRace::SetMovementTypeSpeedOverrides   tesrace.cpp:2156
namespace f4m_140606e80 {
class BGSMovementType;

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        MaxSpeeds(const MaxSpeeds& arSpeeds)
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = arSpeeds.Speeds[i][j];
        }

        MaxSpeeds& operator=(const MaxSpeeds& arSpeeds)
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = arSpeeds.Speeds[i][j];
            return *this;
        }

        float Speeds[7][4];
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (QData() + uiIndex) T(aItem);
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiSize = size;
        uint32_t uiRemain = uiSize - auiIndex - auiCount;
        uint32_t uiMove = (uiRemain < auiCount) ? uiRemain : auiCount;
        MoveItems(QData(), auiIndex, uiSize - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class TESRace
{
public:
    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType* pMoveType;
        Movement::MaxSpeeds OverrideData;
    };

    uint8_t pad000[0x618];
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;

private:
    void SetMovementTypeSpeedOverrides(BGSMovementType* apMoveType, const Movement::MaxSpeeds* apSpeeds);
};

// src: PC_PDB_2019 0x140606e80
void TESRace::SetMovementTypeSpeedOverrides(BGSMovementType* apMoveType, const Movement::MaxSpeeds* apSpeeds)
{
    uint32_t uiSize = SpeedOverrideA.size;
    Movement::MaxSpeeds* pFound = 0;
    uint32_t i = 0;
    for (; i < uiSize; ++i)
    {
        if (SpeedOverrideA.QData()[i].pMoveType == apMoveType)
        {
            pFound = &SpeedOverrideA.QData()[i].OverrideData;
            break;
        }
    }

    if (apSpeeds)
    {
        if (!pFound)
        {
            MOVEMENT_SPEED_OVERRIDE movedata;
            memset(&movedata.OverrideData, 0, sizeof(movedata.OverrideData));
            movedata.pMoveType = apMoveType;
            movedata.OverrideData = *apSpeeds;
            SpeedOverrideA.Add(movedata);
        }
        else
        {
            *pFound = *apSpeeds;
        }
    }
    else if (pFound)
    {
        SpeedOverrideA.RemoveFast(i);
    }
}
}   // namespace f4m_140606e80

// @f4 0x1406072a0
// TESRace::FaceRelatedData::InitItem   tesrace.cpp:2889
namespace f4m_1406072b0 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// Q14: stand-in for the engine's BSTArray template (its inline members are not in the shared headers)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    uint32_t QSize() const { return size; }

    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    T* beginPtr()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    iterator begin()
    {
        return iterator(beginPtr());
    }

    T* endPtr()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    iterator end()
    {
        return iterator(endPtr());
    }

    // Q14: the engine's inline remove (stand-in body)
    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        if (size == auiCount)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);
void TESForm_AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);
TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);

class BGSColorForm : public TESForm
{
};

class BGSTextureSet : public TESForm
{
};

class BGSHeadPart : public TESForm
{
public:
    enum HeadPartType
    {
        HPT_MISC = 0
    };

    static bool GetMustHeadPartBeUnique(HeadPartType aeType);

    bool IsMale() const      { return (static_cast<unsigned int>(cFlags) >> 1) & 1; }
    bool IsFemale() const    { return (static_cast<unsigned int>(cFlags) >> 2) & 1; }
    bool IsExtraPart() const { return (static_cast<unsigned int>(cFlags) >> 3) & 1; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    int8_t cFlags;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    HeadPartType QType() const { return eType; }

    HeadPartType eType;
};

class TESActorBaseData
{
public:
    void SetFlagBit(int aiFlag, bool abSet, bool abUpdate);
};

class TESNPC : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESActorBaseData ActorBaseData;
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            virtual ~Entry();
            virtual void Unk01();
            virtual void InitItem(TESForm* apOwnerForm);
        };

        class Group
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*> EntriesA;
        };

        class Groups : public BSTArray<Group*>
        {
        };
    }
}

namespace BGSCharacterMorph
{
    struct Preset
    {
        uint64_t unk00;
        uint64_t unk08;
        BGSTextureSet* pTextureSet;
        uint64_t unk18;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Preset> PresetsA;
    };
}

class TESRace
{
public:
    struct FaceRelatedData
    {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
        BSTArray<BGSTextureSet*>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC*>* pPresetNPCsA;
        BSTArray<BGSColorForm*>* pAvailableHairColorsA;
        BGSColorForm* pDefaultHairColor;
        BSTArray<BGSHeadPart*>* pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroupsA;
        void* pFacialBoneRegionsA;
        void* pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;

        void InitItem(TESForm* apOwnerForm, SEX aeSex);
    };
};

// Q14: the per-sex validity test as an inline helper (stand-in body)
static inline bool IsValidHeadPartForSex(BGSHeadPart* apHeadPart, SEX aeSex)
{
    bool bValid = (apHeadPart != 0);
    if (apHeadPart)
    {
        if (apHeadPart->IsExtraPart())
            return false;
        bool bSexOk = (aeSex == SEX_MALE) ? !apHeadPart->IsFemale() : !apHeadPart->IsMale();
        if (!bSexOk)
            return false;
    }
    return bValid;
}

// Q14: carries the owner form to the id-to-form helper (stand-in type)
struct InitContext
{
    TESForm** ppOwner;
};

// Q14: the id-to-form step shared by every member as one inline helper
template <class T>
static inline bool InitItemT(T*& arForm, uint32_t& aruiID, InitContext* apContext)
{
    aruiID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arForm));
    if (aruiID && *apContext->ppOwner)
    {
        TESForm_AddCompileIndex(aruiID, TESForm_GetFile(*apContext->ppOwner, -1));
        arForm = dynamic_cast<T*>(TESForm_GetFormByNumericID(aruiID));
        return arForm != 0;
    }
    return true;
}

// src: PC_PDB_2019 0x1406072b0
void TESRace::FaceRelatedData::InitItem(TESForm* apOwnerForm, SEX aeSex)
{
    InitContext kContext = { &apOwnerForm };
    InitContext* pContext = &kContext;
    uint32_t uitempint = 0;

    if (pHeadPartsA)
    {
        for (uint32_t i = 0; i < pHeadPartsA->QSize(); ++i)
        {
            if (!InitItemT((*pHeadPartsA)[i], uitempint, pContext))
            {
                pHeadPartsA->Remove(i);
                --i;
                continue;
            }

            bool bValid = true;
            if (BGSHeadPart::GetMustHeadPartBeUnique((*pHeadPartsA)[i]->QType()))
            {
                for (uint32_t j = 0; bValid && j < i; ++j)
                {
                    if ((*pHeadPartsA)[j]->eType == (*pHeadPartsA)[i]->eType)
                        bValid = false;
                }
            }
            if (bValid)
                bValid = IsValidHeadPartForSex((*pHeadPartsA)[i], aeSex);

            if (!bValid)
            {
                pHeadPartsA->Remove(i);
                --i;
            }
        }
    }

    InitItemT(pDefaultHairColor, uitempint, pContext);
    InitItemT(pDefaultFaceDetailsTextureSet, uitempint, pContext);

    if (pFaceDetailsTextureSetsA)
    {
        for (int i = 0; i < static_cast<int>(pFaceDetailsTextureSetsA->QSize()); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pFaceDetailsTextureSetsA)[i], uiid, pContext))
            {
                pFaceDetailsTextureSetsA->Remove(i);
                --i;
            }
        }
    }

    if (pTintingTemplate)
    {
        for (auto* pGroup : *pTintingTemplate)
        {
            for (auto* pEntry : pGroup->EntriesA)
            {
                pEntry->InitItem(apOwnerForm);
            }
        }
    }

    if (pPresetNPCsA)
    {
        for (uint32_t i = 0; i < pPresetNPCsA->QSize(); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pPresetNPCsA)[i], uiid, pContext))
            {
                pPresetNPCsA->Remove(i);
                --i;
            }
            else
            {
                (*pPresetNPCsA)[i]->ActorBaseData.SetFlagBit(4, true, true);
            }
        }
    }

    if (pAvailableHairColorsA)
    {
        for (uint32_t i = 0; i < pAvailableHairColorsA->QSize(); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pAvailableHairColorsA)[i], uiid, pContext))
            {
                pAvailableHairColorsA->Remove(i);
                --i;
            }
        }
    }

    if (pMorphGroupsA)
    {
        for (auto* pGroup : *pMorphGroupsA)
        {
            for (auto& preset : pGroup->PresetsA)
            {
                uint32_t uiid;
                InitItemT(preset.pTextureSet, uiid, pContext);
            }
        }
    }
}
}   // namespace f4m_1406072b0

// @f4 0x140607910
// TESRace::FaceRelatedData::ValidateData   tesrace.cpp:3007
namespace f4m_140607920 {
enum SEX {};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
};
class BGSHeadPart : public TESForm {
public:
  char partData[0x70 - sizeof(TESForm)];
  char flags;
  int type;
  bool isExtraPart() const { return ((static_cast<unsigned>(flags) >> 3) & 1) != 0; }
  bool canBeSex(int sex) const {
    if (sex == 0)
      return !((static_cast<unsigned>(flags) >> 2) & 1);
    return !((static_cast<unsigned>(flags) >> 1) & 1);
  }
};

extern bool BGSHeadPart_GetMustHeadPartBeUnique(int aeType);

template <class T> struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *&at(unsigned i) const { return static_cast<T **>(data)[i]; }
  void removeAt(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1, sizeof(T *));
      --size;
    }
  }
};

class TESRace {
public:
  struct FaceRelatedData {
    void *pTintingTemplate;
    void *pFaceDetailsTextureSetsA;
    void *pDefaultFaceDetailsTextureSet;
    void *pPresetNPCsA;
    void *pAvailableHairColorsA;
    void *pDefaultHairColor;
    PtrArray<BGSHeadPart> *pHeadPartsA;
    void ValidateData(TESForm *apOwnerForm, SEX aeSex);
  };
};

// src: PC_PDB_2019 0x140607920
void TESRace::FaceRelatedData::ValidateData(TESForm *apOwnerForm, SEX aeSex) {
  bool bAdd = true;
  if (pHeadPartsA) {
    for (unsigned i = 0; i < pHeadPartsA->size; ++i) {
      int type = pHeadPartsA->at(i)->type;
      if (BGSHeadPart_GetMustHeadPartBeUnique(type)) {
        for (unsigned j = 0; bAdd && j < i; ++j)
          if (pHeadPartsA->at(j)->type == pHeadPartsA->at(i)->type)
            bAdd = false;
      }
      bool bRemove = false;
      if (!bAdd) {
        bRemove = true;
      } else {
        BGSHeadPart *p = pHeadPartsA->at(i);
        bool bValid = p != 0;
        if (p && (p->isExtraPart() || !p->canBeSex(aeSex)))
          bValid = false;
        if (!bValid)
          bRemove = true;
      }
      if (bRemove) {
        bAdd = false;
        pHeadPartsA->removeAt(i);
        --i;
      } else {
        bAdd = true;
      }
    }
  }
}
}   // namespace f4m_140607920

// @f4 0x140607b10
// TESRace::BodyMorphData::~BodyMorphData   tesrace.cpp:4329
namespace f4m_140607b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSFixedString_dtor(void* string);    // destroys a string

// One entry of a named-block map (24 bytes): its name, a heap block and the chain link.
struct M7B20Entry {
    void* name;            // 00
    void* block;           // 08
    M7B20Entry* next;      // 10
};

// A map of names to heap blocks.
struct M7B20Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    M7B20Entry* entries;     // 20
    char unk28[0x08];        // 28
};

// The owner of the two maps.
struct M7B20Owner {
    void* unk00;             // 00
    M7B20Map first;          // 08
    M7B20Map second;         // 38
};

void BSTScatterTableBase_dtor(M7B20Map* map);   // frees the second map's table
void BSTScatterTableBase_dtor_2(M7B20Map* map);   // frees the first map's table

// Empties a map: frees every live entry's block and name, then marks every slot free.
__forceinline void M7B20Clear(M7B20Map* map)
{
    M7B20Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                void* block = entry->block;
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(block, false);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (clears two named-block maps; the real name is not known yet).
// Empties both maps, then frees their tables.
void TESRace_BodyMorphData_dtor(M7B20Owner* owner)
{
    M7B20Map* first = &owner->first;
    M7B20Clear(first);
    M7B20Map* second = &owner->second;
    M7B20Clear(second);
    BSTScatterTableBase_dtor(second);
    BSTScatterTableBase_dtor_2(first);
}
}   // namespace f4m_140607b20

// @f4 0x140607c50
// TESRace::QueueModelsImpl   tesrace.cpp:3556
namespace f4m_140607c60 {
struct QueuedFile;
struct InstanceData;
struct BGSTextureSet;
enum TaskPriority { normalPriority };

struct BGSPreloadable {
    virtual ~BGSPreloadable();
    virtual unsigned GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*, void*);
    virtual void CopyComponent(void*);
    virtual void QueueModelsImpl(void* queued, TaskPriority priority, QueuedFile* file,
                                 const InstanceData* instance);
};
struct DebrisForm {
    void* formData[4];
    BGSPreloadable preload;
};
struct ImpactDataSet {
    void* formData[4];
    BGSPreloadable preload;
};
struct ExplosionForm {
    void* boundObjectData[24];
    BGSPreloadable preload;
};
struct BodyPart {
    char dismembermentData[0x140];
    BGSTextureSet* meatCap;
    BGSTextureSet* meatCollar;
};
struct BodyPartData {
    void* modelData[11];
    BodyPart* parts[26];
};
extern BodyPartData* BGSBodyPartData_pDefaultBodyPartData;
extern void BGSTextureSet_QueueTextureSet(BGSTextureSet*, TaskPriority, QueuedFile*, const InstanceData*);

struct RaceFormComponents {
    virtual ~RaceFormComponents();
    char formComponents[0xb0];
};
struct TESRace : RaceFormComponents, BGSPreloadable {
    virtual void QueueModelsImpl(void* queued, TaskPriority priority, QueuedFile* file,
                                 const InstanceData* instance);
    char skeletonModels[4][0x30];
    char movementAndBodyParameters[0x88];
    ExplosionForm* crippleExplosion;
    DebrisForm* crippleDebris;
    struct ImpactDataSet* crippleImpact;
    float crippleScale;
    int crippleCounts;
    ExplosionForm* dismemberExplosion;
    DebrisForm* dismemberDebris;
    ImpactDataSet* dismemberImpact;
    float dismemberScale;
    int dismemberCounts;
    ExplosionForm* explosion;
    DebrisForm* explosionDebris;
    ImpactDataSet* explosionImpact;
    float explosionScale;
    int explosionCounts;
    ExplosionForm* subsegmentExplosion;
    char textureAndBehaviorModels[0x108];
    BodyPartData* bodyParts;
    void* soundAndMaterialData[7];
    BGSTextureSet* meatCap;
    BGSTextureSet* meatCollar;
};

// src: RTTI TESRace and the BGSPreloadable QueueModelsImpl slot
void TESRace::QueueModelsImpl(void* queued, TaskPriority priority,
                   QueuedFile* file, const InstanceData* instance) {
    if (explosionDebris)
        explosionDebris->preload.QueueModelsImpl(queued, priority, file, 0);
    if (explosion)
        explosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (dismemberDebris)
        dismemberDebris->preload.QueueModelsImpl(queued, priority, file, 0);
    if (dismemberExplosion)
        dismemberExplosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (dismemberImpact)
        dismemberImpact->preload.QueueModelsImpl(queued, priority, file, 0);
    if (crippleDebris)
        crippleDebris->preload.QueueModelsImpl(queued, priority, file, 0);
    if (crippleExplosion)
        crippleExplosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (crippleImpact)
        crippleImpact->preload.QueueModelsImpl(queued, priority, file, 0);
    if (explosionImpact)
        explosionImpact->preload.QueueModelsImpl(queued, priority, file, 0);
    if (subsegmentExplosion)
        subsegmentExplosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (meatCap) BGSTextureSet_QueueTextureSet(meatCap, priority, file, 0);
    if (meatCollar) BGSTextureSet_QueueTextureSet(meatCollar, priority, file, 0);
    BodyPartData* data = bodyParts ? bodyParts : BGSBodyPartData_pDefaultBodyPartData;
    if (data) {
        for (unsigned i = 0; i < 26; ++i) {
            BodyPart* part = data->parts[i];
            if (part) {
                if (part->meatCap) BGSTextureSet_QueueTextureSet(part->meatCap, priority, file, 0);
                if (part->meatCollar) BGSTextureSet_QueueTextureSet(part->meatCollar, priority, file, 0);
            }
        }
    }
}
}   // namespace f4m_140607c60

// @f4 0x140607fa0
// <lambda_883289dd00b3acab3ed2c1ca5ae5eb98>::operator()   tesrace.cpp:311
namespace f4m_140607fb0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int lambda_883289dd_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0xa8, auiArg1, 0.0f);
	return 1;
}
}   // namespace f4m_140607fb0

// @f4 0x140607fe0
// <lambda_25fa3dc765242c44e65b9e705d8cb8db>::operator()   tesrace.cpp:1111
namespace f4m_140607ff0 {
class TESFile;

// A game form.  src: RTTI (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// A keyword form.  src: RTTI (BGSKeyword)
class BGSKeyword : public TESForm {
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140607ff0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray of keywords.
struct Unknown140607ff0Array {
    BGSKeyword*& operator[](uint32_t index) const { return static_cast<BGSKeyword**>(allocator.data)[index]; }

    void Add(BGSKeyword* const& item)
    {
        Unknown140607ff0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSKeyword**>(allocator.data) + index) BGSKeyword*(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda that resolves a race's keywords: it captures the form whose file the keyword ids were read from.
struct Unknown140607ff0 {
    // Copies the keywords into the output array; while the form is being loaded, the entries still hold form ids,
    // which are resolved through the form's file first and dropped when they name no keyword.
    // src: PC_PDB_2019 0x140607ff0
    void lambda_25fa3dc7_op_call(const Unknown140607ff0Array& arKeywordToInitA, Unknown140607ff0Array& arOutputA) const;

    TESForm* form;
};

void Unknown140607ff0::lambda_25fa3dc7_op_call(const Unknown140607ff0Array& arKeywordToInitA, Unknown140607ff0Array& arOutputA) const
{
    for (uint32_t i = 0; i < arKeywordToInitA.base.size; ++i) {
        BGSKeyword* keyword = arKeywordToInitA[i];
        TESForm* owner = form;
        uint32_t uitemp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(keyword));
        if (uitemp && owner) {
            TESForm::AddCompileIndex(uitemp, owner->GetFile(-1));
            keyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uitemp));
            if (!keyword) {
                continue;
            }
        }
        arOutputA.Add(keyword);
    }
}
}   // namespace f4m_140607ff0

// @f4 0x140608150
// <lambda_dd857c46f9de98845b16e8219c9875aa>::operator()   tesrace.cpp:2950
namespace f4m_140608160 {
extern "C" {
    typedef void (*VFn_140608160_vtable_offset10)(void* param_rcx, void* param_rdx);
}

struct FUN_140608160_Object {
    void* vtable;
    uint8_t unk08[0x8];
    VFn_140608160_vtable_offset10 func;
};

int32_t lambda_dd857c46_op_call(void* param_rcx, void* param_rdx)
{
    FUN_140608160_Object* obj_rdx = (FUN_140608160_Object*)param_rdx;
    void* vtable_ptr = *(void**)obj_rdx;
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref;

    VFn_140608160_vtable_offset10* vtable = (VFn_140608160_vtable_offset10*)vtable_ptr;
    vtable[0x10 / 8](param_rdx, param_rcx_deref_2);

    return 1;
}
}   // namespace f4m_140608160

// @f4 0x1406081a0
// <lambda_d1f4dbee469856c1e44224fcff9acf2c>::operator()   tesrace.cpp:3597
namespace f4m_1406081b0 {
// The owner keeps two destination lists near the end of its record. Stand-in
// fields are declared by name at their offsets.  src: reasoned name
struct BatchOwner {
    void* unused000;  // +0x000
    void* unused008;  // +0x008
    void* unused010;  // +0x010
    void* unused018;  // +0x018
    void* unused020;  // +0x020
    void* unused028;  // +0x028
    void* unused030;  // +0x030
    void* unused038;  // +0x038
    void* unused040;  // +0x040
    void* unused048;  // +0x048
    void* unused050;  // +0x050
    void* unused058;  // +0x058
    void* unused060;  // +0x060
    void* unused068;  // +0x068
    void* unused070;  // +0x070
    void* unused078;  // +0x078
    void* unused080;  // +0x080
    void* unused088;  // +0x088
    void* unused090;  // +0x090
    void* unused098;  // +0x098
    void* unused0A0;  // +0x0A0
    void* unused0A8;  // +0x0A8
    void* unused0B0;  // +0x0B0
    void* unused0B8;  // +0x0B8
    void* unused0C0;  // +0x0C0
    void* unused0C8;  // +0x0C8
    void* unused0D0;  // +0x0D0
    void* unused0D8;  // +0x0D8
    void* unused0E0;  // +0x0E0
    void* unused0E8;  // +0x0E8
    void* unused0F0;  // +0x0F0
    void* unused0F8;  // +0x0F8
    void* unused100;  // +0x100
    void* unused108;  // +0x108
    void* unused110;  // +0x110
    void* unused118;  // +0x118
    void* unused120;  // +0x120
    void* unused128;  // +0x128
    void* unused130;  // +0x130
    void* unused138;  // +0x138
    void* primaryList;    // +0x140
    void* secondaryList;  // +0x148
};

// A counted batch of entries handed to the owner.  src: reasoned name
struct EntryBatch {
    uint32_t count;  // +0x00
    void* entries;   // +0x08

    // Copies this batch into both of the owner's destination lists.  src: reasoned name
    bool DistributeTo(BatchOwner* owner);
};

extern "C" void BGSTextureSet_QueueTextureSet(void* list, uint32_t count, void* entries, uint32_t flags);

bool EntryBatch::DistributeTo(BatchOwner* owner) {
    if (owner->primaryList) {
        BGSTextureSet_QueueTextureSet(owner->primaryList, count, entries, 0);
    }
    if (owner->secondaryList) {
        BGSTextureSet_QueueTextureSet(owner->secondaryList, count, entries, 0);
    }
    return true;
}
}   // namespace f4m_1406081b0

// @f4 0x1406083d0
// <lambda_f9b0a358d520d9722b95119b7b46e528>::operator()   tesrace.cpp:3855
namespace f4m_1406083e0 {
class MemoryManager;
void lambda_f9b0a358_op_call(int64_t *a1);
class MemoryManager {
    friend void lambda_f9b0a358_op_call(int64_t *a1);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void TESRace_BodyMorphData_dtor(uint8_t *);

void BSFixedString_dtor(uint8_t *);

inline uint8_t *&Slot_FUN_1406083e0(int64_t *a1)
{
    return *(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
}

void lambda_f9b0a358_op_call(int64_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *self;
    uint8_t *this_00;
    int v3;

    v1 = *(int64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
    if (v1 != 0) {
        this_00 = *(uint8_t **)(v1 + 0x58);
        if (this_00 != (uint8_t *)0x0) {
            v3 = *(int *)(v1 + 0x3c);
            while (v3 != 0) {
                v3 = v3 + -1;
                if (*(int64_t *)(this_00 + 0x10) != 0) {
                    v2 = *(uint8_t **)(this_00 + 8);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                    }
                    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
                    *(uint64_t *)(this_00 + 0x10) = 0;
                    BSFixedString_dtor(this_00);
                }
                this_00 = this_00 + 0x18;
            }
        }
        else {
            *(uint32_t *)(v1 + 0x3c) = 0;
        }
        *(uint32_t *)(v1 + 0x40) = *(uint32_t *)(v1 + 0x3c);
        *(uint32_t *)(v1 + 0x44) = *(uint32_t *)(v1 + 0x3c);
        if (*(int *)(Slot_FUN_1406083e0(a1) + 0xc) - *(int *)(Slot_FUN_1406083e0(a1) + 0x10) == 0) {
            self = Slot_FUN_1406083e0(a1);
            if (self != (uint8_t *)0x0) {
                TESRace_BodyMorphData_dtor(self);
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(self), false);
            }
            Slot_FUN_1406083e0(a1) = 0;
        }
    }
    return;
}
}   // namespace f4m_1406083e0

// @f4 0x140608530
// <lambda_310336ca886e3131a42358f99de74cbb>::operator()   tesrace.cpp:3921
namespace f4m_140608540 {
class MemoryManager;
void lambda_310336ca_op_call(int64_t *a1);
class MemoryManager {
public:
    void Deallocate(void *, bool);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void TESRace_BodyMorphData_dtor(uint8_t *);

void MemoryManager_UpdateInitState(char *, uint32_t *);
void BSFixedString_dtor(uint8_t *);

inline bool IsEmpty(uint8_t *p)
{
    return *(int *)(p + 0x3c) == *(int *)(p + 0x40);
}

inline void DeleteEntry(uint8_t *p)
{
    if (p != (uint8_t *)0x0) {
        TESRace_BodyMorphData_dtor(p);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(p), false);
    }
}

void lambda_310336ca_op_call(int64_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_00;
    int v3;

    v1 = *(int64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
    if (v1 != 0) {
        this_00 = *(uint8_t **)(v1 + 0x28);
        if (this_00 != (uint8_t *)0x0) {
            v3 = *(int *)(v1 + 0xc);
            while (v3 != 0) {
                v3 = v3 + -1;
                if (*(int64_t *)(this_00 + 0x10) != 0) {
                    v2 = *(uint8_t **)(this_00 + 8);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
                    }
                    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
                    *(uint64_t *)(this_00 + 0x10) = 0;
                    BSFixedString_dtor(this_00);
                }
                this_00 = this_00 + 0x18;
            }
        }
        else {
            *(uint32_t *)(v1 + 0xc) = 0;
        }
        *(uint32_t *)(v1 + 0x10) = *(uint32_t *)(v1 + 0xc);
        *(uint32_t *)(v1 + 0x14) = *(uint32_t *)(v1 + 0xc);
        if (*(int *)(*(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8) + 0x3c) - *(int *)(*(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8) + 0x40) == 0) {
            DeleteEntry(*(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8));
            *(uint64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8) = 0;
        }
    }
    return;
}
}   // namespace f4m_140608540

// @f4 0x1406088f0
// <lambda_1ab77c0217e86ba323b5900eda894429>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140608900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1ab77c02_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140608900

// @f4 0x140608bb0
// <lambda_3c077d4d8a7ec5945656d14d7328199f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140608bc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_3c077d4d_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140608bc0

// @f4 0x140608cd0
// <lambda_2bb257a65c33cff7f53be1948c30b811>::operator()   actorvalue.h:345
namespace f4m_140608ce0 {
struct Target_140608ce0
{
    char pad000[0x16c];
    uint32_t flags;         // 0x16c
    uint32_t type;          // 0x170

    bool IsDisabled() const { return (flags >> 1) & 1; }
};

struct Source_140608ce0
{
    uint32_t type;          // 0x00
};

struct Owner_140608ce0
{
    char pad000[0xa8];
    char member[1];         // 0xa8
};

struct Holder_140608ce0
{
    Owner_140608ce0* owner;     // 0x00
};

void BGSPropertySheet_SetPropertyValue(void* member, Target_140608ce0* target, float value);

struct Context_140608ce0
{
    Source_140608ce0* source;   // 0x00
    Holder_140608ce0* holder;   // 0x08
};

int lambda_2bb257a6_op_call(Context_140608ce0* context, Target_140608ce0* target)
{
    if (target)
    {
        uint32_t type = context->source->type;
        if (type == 10 || target->type == type)
        {
            if (!target->IsDisabled())
                BGSPropertySheet_SetPropertyValue(context->holder->owner->member, target, 0.0f);
        }
    }
    return 1;
}
}   // namespace f4m_140608ce0

// @f4 0x140608de0
// <lambda_df889c6879e79c6a09d8e88334df9ee7>::operator()   bgscharactertint.h:220
namespace f4m_140608df0 {
typedef uint64_t code_t(...);

struct Array
{
    uint64_t** data;    // +0x10
    uint32_t capacity;  // +0x18
    uint32_t reserved;  // +0x1c
    uint32_t size;      // +0x20
    bool empty() const { return size == 0; }
    uint64_t** begin() const { return empty() ? 0 : data; }
    uint64_t** end() const { return empty() ? 0 : data + size; }
};

uint64_t lambda_df889c68_op_call(uint64_t* a1, void* a2)
{
    Array* arr = (Array*)((uint8_t*)a2 + 0x10);
    uint64_t* target = (uint64_t*)*a1;
    uint64_t result = 1;
    for (uint64_t* element : *arr)
    {
        ((code_t**)*element)[2](element, *(uint64_t*)*target);
    }
    return result;
}
}   // namespace f4m_140608df0

// @f4 0x1406091d0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::Add<enum `TESRace::InitItemImpl'::`108'::FaceMorphSliderValue>   bstarray.inl:629
namespace f4m_1406091e0 {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_Add_4(int value);
};

uint32_t IntArray::BSTArray_Add_4(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_1406091e0

// @f4 0x14060a160
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::ForEach<<lambda_dd857c46f9de98845b16e8219c9875aa> >   bstarray.h:700
namespace f4m_14060a170 {
struct BGSCharacterTintEntry14060a170
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void method(void* target) = 0;
};

struct LambdaTarget14060a170
{
    void* value;
};

struct Lambda14060a170
{
    LambdaTarget14060a170* target;
};

struct EntryArray14060a170
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator
    {
        BGSCharacterTintEntry14060a170** current;
        Iterator(BGSCharacterTintEntry14060a170** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        BGSCharacterTintEntry14060a170* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSCharacterTintEntry14060a170**>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSCharacterTintEntry14060a170**>(items.data) + itemCount.size); }
};

// src: PC_PDB_2019 0x14060a170
int BSTArray_ForEach_6(EntryArray14060a170* array, Lambda14060a170 const& functor)
{
    for (EntryArray14060a170::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        (*it)->method(functor.target->value);
    }
    return 1;
}
}   // namespace f4m_14060a170

// @f4 0x14060a1c0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_df889c6879e79c6a09d8e88334df9ee7> >   bstarray.h:712
namespace f4m_14060a1d0 {
// addr: 0x14060a1d0
// src: public symbol PC_PDB_2019 0x14060a1d0
// BSTArray<BGSCharacterTint::Template::Group*,BSTArrayHeapAllocator>::ForEach<<lambda_df889c6879e79c6a09d8e88334df9ee7> >

namespace BSContainer {
enum ForEachResult_14060a1d0 { kStop = 0, kContinue = 1 };
}

template <class T>
class BSTArrayIterator_14060a1d0
{
public:
    T* p;
    BSTArrayIterator_14060a1d0(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    BSTArrayIterator_14060a1d0& operator++() { ++p; return *this; }
    bool operator!=(const BSTArrayIterator_14060a1d0& o) const { return p != o.p; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray_14060a1d0 : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator_14060a1d0<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const
    {
        if (empty())
            return iterator(0);
        return iterator(static_cast<T*>(data));
    }
    iterator end() const
    {
        if (empty())
            return iterator(0);
        return iterator(static_cast<T*>(data) + size);
    }
    template <class F>
    BSContainer::ForEachResult_14060a1d0 ForEach(const F& functor) const
    {
        iterator it = begin();
        const iterator last = end();
        for (; it != last; ++it)
        {
            if (functor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

namespace BGSCharacterTint {
namespace Template {
    class Entry_14060a1d0
    {
    public:
        virtual ~Entry_14060a1d0();
        virtual void V1();
        virtual void InitItem(void* apForm);
    };
    class Group_14060a1d0
    {
    public:
        char pad[0x10];
        BSTArray_14060a1d0<Entry_14060a1d0*> Entries;
    };
}
}

struct InnerLambda_14060a1d0
{
    void*** pppTarget;
    BSContainer::ForEachResult_14060a1d0 operator()(BGSCharacterTint::Template::Entry_14060a1d0* apEntry) const
    {
        apEntry->InitItem(**pppTarget);
        return BSContainer::kContinue;
    }
};

struct Lambda_14060a1d0
{
    void*** pppTarget;
    BSContainer::ForEachResult_14060a1d0 operator()(BGSCharacterTint::Template::Group_14060a1d0* apGroup) const
    {
        InnerLambda_14060a1d0 f = { pppTarget };
        apGroup->Entries.ForEach(f);
        return BSContainer::kContinue;
    }
};

struct GroupArray_14060a1d0 : public BSTArray_14060a1d0<BGSCharacterTint::Template::Group_14060a1d0*>
{
    BSContainer::ForEachResult_14060a1d0 BSTArray_ForEach_7(const Lambda_14060a1d0& functor) const;
};

BSContainer::ForEachResult_14060a1d0 GroupArray_14060a1d0::BSTArray_ForEach_7(const Lambda_14060a1d0& functor) const
{
    iterator it = begin();
    const iterator last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14060a1d0

// @f4 0x14060a2f0
// ActorValue::ForEachActorValue<<lambda_883289dd00b3acab3ed2c1ca5ae5eb98> >   actorvalue.h:330
namespace f4m_14060a300 {
class ActorValueInfo
{
	public:
		uint8_t unk000[0x16c];   // 000
		uint32_t uiFlags;        // 16c
		uint32_t eType;          // 170
};

class BGSPropertySheet
{
	public:
		void SetPropertyValue( const ActorValueInfo& arInfo, float afValue );
};

template <class T> class BSTSingletonImplicit
{
	public:
		static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
	public:
		enum AVType { AVTYPE_ALL = 0xa };


		ActorValueInfo* pInfoA[0x87];                              // 000
		BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AllA;      // 438
};

class TESDataHandler
{
	public:
		uint8_t unk000[0x998];                                     // 000
		BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AVInfoA;   // 998
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

class TESRace
{
	public:
		uint8_t unk000[0xa8];               // 000
		BGSPropertySheet PropertySheet;     // a8
};

// The lambda TESRace.cpp passes (<lambda_883289dd00b3acab3ed2c1ca5ae5eb98>): it captures the race.
struct ResetRacePropertyFunctor
{
	void operator()( ActorValueInfo* apInfo ) const { pRace->PropertySheet.SetPropertyValue( *apInfo, 0.0f ); }

	TESRace* pRace;   // 00
};

typedef BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AVInfoArray;
inline ActorValueInfo** AVBegin( AVInfoArray& arArray ) { ActorValueInfo** p = 0; if ( arArray.size ) p = static_cast<ActorValueInfo**>( arArray.data ); return p; }
inline ActorValueInfo** AVEnd( AVInfoArray& arArray ) { ActorValueInfo** p = 0; if ( arArray.size ) p = static_cast<ActorValueInfo**>( arArray.data ) + arArray.size; return p; }

// src: PC_PDB_2019 0x14060a300
// Real name: ActorValue::ForEachActorValue<<lambda_883289dd00b3acab3ed2c1ca5ae5eb98> >, the lambda TESRace.cpp passes;
// a lambda's type cannot be named in source, so the instance is written out with the functor above.
void ActorValue_ForEachActorValue( const ResetRacePropertyFunctor& arFunctor, ActorValue::AVType aeType )
{
	ActorValueInfo** pBegin;
	ActorValueInfo** pEnd;
	if ( aeType == 5 )
	{
		AVInfoArray& rArray = ActorValue::QInstance().AllA;
		pBegin = AVBegin( rArray );
		pEnd = AVEnd( rArray );
	}
	else
	{
		AVInfoArray& rArray = DAT_1458cf080->AVInfoA;
		pBegin = AVBegin( rArray );
		pEnd = AVEnd( rArray );
	}
	if ( aeType != 5 )
	{
		for ( ActorValueInfo** p = pBegin; p != pEnd; ++p )
		{
			ActorValueInfo* pInfo = *p;
			if ( pInfo && ( aeType == ActorValue::AVTYPE_ALL || pInfo->eType == aeType ) && ( (uint8_t)( pInfo->uiFlags >> 1 ) & 1 ) == 0 )
			{
				arFunctor( pInfo );
			}
		}
	}
	else
	{
		for ( ActorValueInfo** p = pBegin; p != pEnd; ++p )
		{
			if ( *p )
			{
				arFunctor( *p );
			}
		}
	}
}
}   // namespace f4m_14060a300

// @f4 0x14060a4d0
// BGSCharacterTint::Template::Group::ForEachEntry<<lambda_dd857c46f9de98845b16e8219c9875aa> >   bgscharactertint.h:449
namespace f4m_14060a4e0 {
class Interface;

class Source
{
public:
    Interface** unknown000;
};

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(Interface* other);
};

class Container
{
public:
    uint32_t Template_Group_ForEachEntry(Source* source);

    uint8_t unknown000[0x10];
    Interface** items;
    uint8_t unknown018[0x8];
    uint32_t count;
};

uint32_t Container::Template_Group_ForEachEntry(Source* source)
{
    Interface** begin = count == 0 ? 0 : items;
    Interface** end = count == 0 ? 0 : items + count;
    for (Interface** item = begin; item != end; ++item)
    {
        Interface* element = *item;
        Interface** target = source->unknown000;
        element->unknown010(*target);
    }
    return 1;
}
}   // namespace f4m_14060a4e0

// @f4 0x14060a530
// BGSCharacterTint::Template::Groups::ForEachEntry<<lambda_dd857c46f9de98845b16e8219c9875aa> >   bgscharactertint.h:219
namespace f4m_14060a540 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_7(void*, void*);

void Template_Groups_ForEachEntry(void* a, void* b)
{
    void* first = a;
    void* value = b;
    BSTArray_ForEach_7(first, &value);
}
}   // namespace f4m_14060a540

// @f4 0x14060a5b0
// TESDataHandler::ForEachFormOfType<<lambda_2bb257a65c33cff7f53be1948c30b811> >   tesdatahandler.h:413
namespace f4m_14060a5c0 {
// One item in a group.  src: reasoned name
struct GroupItem
{
    char pad0[0x16C];
    unsigned int m_uiFlags16C;  // +0x16C
    unsigned int m_iField170;   // +0x170
};

// One group of items.  src: reasoned name
struct ItemGroup
{
    GroupItem** m_pItems;     // +0x00
    char pad8[0x10 - 0x08];
    unsigned int m_uiCount;   // +0x10
};

// The object holding the groups.  src: reasoned name
struct GroupHolder
{
    char pad0[0x68];
    ItemGroup m_groups[1];    // +0x68
};

// The arguments of the update.  src: reasoned name
struct UpdateArgs
{
    int* m_pId;       // +0x00
    void** m_pOwner;  // +0x08
};

// Applies the value to one item.  src: reasoned name
extern "C" void BGSPropertySheet_SetPropertyValue(void* aTarget, GroupItem* aItem, float aValue);

// Applies the value to every matching item of the group.
// src: reasoned name
void TESDataHandler_ForEachFormOfType(GroupHolder* self, int aIndex, UpdateArgs* aArgs)
{
    ItemGroup& group = self->m_groups[aIndex];
    GroupItem** end = NULL;
    GroupItem** it = NULL;
    if (group.m_uiCount)
        it = group.m_pItems;
    if (group.m_uiCount)
        end = group.m_pItems + group.m_uiCount;

    for (; it != end; ++it)
    {
        GroupItem* item = *it;
        if (item == NULL)
            continue;
        int id = *aArgs->m_pId;
        if (id != 10 && item->m_iField170 != id)
            continue;
        unsigned char flagged = (unsigned char)(item->m_uiFlags16C >> 1);
        if ((flagged & 1) != 0)
            continue;
        BGSPropertySheet_SetPropertyValue((char*)*aArgs->m_pOwner + 0xa8, item, 0.0f);
    }
}
}   // namespace f4m_14060a5c0

// @f4 0x14060a6f0
// BGSBodyPartData::ForEachPart<<lambda_d1f4dbee469856c1e44224fcff9acf2c> >   bgsbodypartdata.h:75
namespace f4m_14060a700 {
struct SlotUpdate {
    uint32_t type;
    void* data;
};

struct SlotEntry {
    char header[0x140];
    void* primary;
    void* secondary;
};

struct SlotOwner {
    char header[0x58];
    SlotEntry* slots[26];
};

void BGSTextureSet_QueueTextureSet(void* target, uint32_t type, void* data, void* extra);

// src: reasoned name (forwards an update to both targets of every slot)
void ForwardUpdateToAllSlots(SlotOwner* owner, SlotUpdate* update)
{
    for (int i = 0; i < 26; ++i) {
        SlotEntry* entry = owner->slots[i];
        if (entry) {
            if (entry->primary)
                BGSTextureSet_QueueTextureSet(entry->primary, update->type, update->data, 0);
            if (entry->secondary)
                BGSTextureSet_QueueTextureSet(entry->secondary, update->type, update->data, 0);
        }
    }
}
}   // namespace f4m_14060a700

// @f4 0x14060c620
// `anonymous namespace'::LoadedSubGraphData::LoadedSubGraphData   tesrace.cpp:411
namespace f4m_14060c630 {
struct LoadedSubGraphData;
struct Object2;
struct Object3;

struct LoadedSubGraphData
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
    uint8_t pad19[0x7];
    uint8_t pad21[0x1f];
    unsigned char m20;
    unsigned char m40;
    uint8_t pad41[0x7];
    unsigned char m48;
    uint8_t pad49[0x7];
    unsigned char m50;
    uint8_t pad51[0x7];
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    int m80;
    void* LoadedSubGraphData_ctor();
};

struct Object2
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    void* __restrict m0;
    void* m8;
};

extern int DAT_143715f60;
extern unsigned char DAT_142c49db8[];
void LoadedSubGraphData_Clear(void*);
void BSTArrayBase_ctor(void*) throw();
void BSTArrayBase_InitialReserve(void*, void*, int, int32_t);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void BSFixedString_ctor(void*);

void* LoadedSubGraphData::LoadedSubGraphData_ctor()
{
    StackObj20 tmp;
    uint32_t value = DAT_143715f60;
    void* zero = 0;
    this->m0 = zero;
    this->m8 = zero;
    this->m10 = 0;
    BSTArrayBase_ctor((uint8_t*)this + 0x18);
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = this;
    auto t1 = (uint8_t*)this;
    BSTArrayBase_InitialReserve(t1 + 0x18, &tmp, value, 8);
    int value2 = DAT_143715f60;
    Object2* sub;
    sub = (Object2*)(0x20 + (uint8_t*)this);
    sub->m0 = zero;
    sub->m8 = zero;
    sub->m10 = 0;
    BSTArrayBase_ctor((uint8_t*)sub + 0x18);
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = sub;
    auto t3 = (uint8_t*)sub;
    BSTArrayBase_InitialReserve(t3 + 0x18, &tmp, value2, 8);
    auto t4 = (uint8_t*)this;
    BSFixedString_ctor((t4) + 0x40);
    auto t2 = (uint8_t*)this;
    BSTObjectArenaScrapAllocBase_ctor(t2 + 0x48);
    Object3* __restrict sub2 = (Object3*)(0x50 + (uint8_t*)this);
    void* rcxValue = this;
    this->m60 = zero;
    this->m68 = zero;
    this->m70 = zero;
    sub2->m0 = zero;
    this->m58 = sub2;
    this->m78 = zero;
    this->m80 = 0;
    LoadedSubGraphData_Clear(rcxValue);
    return this;
}
}   // namespace f4m_14060c630

// @f4 0x14060c900
// BSScrapArray<InteractionUtils::InteractionCombatData>::~BSScrapArray<InteractionUtils::InteractionCombatData>
namespace f4m_14060c910 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct _14060c910_Elem {
    uint8_t pad0[0x18];
    void* name;
    uint8_t tail[0x8];
};

struct _14060c910_Arr {
    uint64_t pad0;
    _14060c910_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14060c910_Arr::Clear() {
    _14060c910_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_14060c910

// @f4 0x14060d410
// `anonymous namespace'::LoadedSubGraphData::~LoadedSubGraphData
namespace f4m_14060d420 {
struct Allocator_14060d420
{
    void* unk00;                     
    void* data;                      
    uint32_t capacity;               
    uint32_t unk14;                  
};

struct Base_14060d420
{
    uint32_t size;                   
};

struct Object_14060d420
{
    Allocator_14060d420 allocator;   
    Base_14060d420 base;             
};

struct String_14060d420
{
    void* unk00;                     
};

struct Owner_14060d420
{
    Object_14060d420 first;           
    Object_14060d420 second;          
    String_14060d420 string;         
    uint64_t unk48;                  
};

void BSTObjectArena_dtor(void* field);
void BSFixedString_dtor(String_14060d420* str);
void BSScrapArrayAllocator_Deallocate(Object_14060d420* array);
void BSTArrayBase_dtor(Base_14060d420* base);

static inline void ClearArray_14060d420(Object_14060d420* array)
{
    if (array->allocator.data)
    {
        BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}

void LoadedSubGraphData_dtor(Owner_14060d420* owner)
{
    BSTObjectArena_dtor(&owner->unk48);
    BSFixedString_dtor(&owner->string);
    ClearArray_14060d420(&owner->second);
    BSTArrayBase_dtor(&owner->second.base);
    ClearArray_14060d420(&owner->first);
    BSTArrayBase_dtor(&owner->first.base);
}
}   // namespace f4m_14060d420

// @f4 0x14060de80
// TESRace::BodyMorphData::`scalar deleting destructor'
namespace f4m_14060de90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESRace_BodyMorphData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRace_BodyMorphData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESRace_BodyMorphData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060de90

// @f4 0x14060df40
// TESRace::FaceRelatedData::`scalar deleting destructor'
namespace f4m_14060df50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESRace_FaceRelatedData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRace_FaceRelatedData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESRace_FaceRelatedData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060df50

// @f4 0x14060ec50
// `anonymous namespace'::LoadedSubGraphData::Clear   tesrace.cpp:415
namespace f4m_14060ec60 {
extern "C" {
void __fastcall BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
extern const char DAT_142c4bb83[];
void* __fastcall BSFixedString_op_shift_left(void* s, const char* rhs);
void __fastcall BSFixedString_dtor(void* s);
}

struct FStrItem {
    const char* s;
    __forceinline ~FStrItem() { BSFixedString_dtor(this); }
};
struct FStrPage {
    FStrItem items[32];
    FStrPage* next;
};
struct FStrArena {
    uint64_t unk00;
    FStrPage* head;
    FStrPage** tailNext;
    FStrPage* tail;
    FStrPage* freeList;
    FStrItem* headPtr;
    FStrItem* curItem;
    uint32_t count;
    void PopFrontPage(FStrPage* cur, FStrPage* next) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }
    __forceinline void ClearAll() {
        while (count != 0) {
            curItem->~FStrItem();
            FStrPage* cur = head;
            ++curItem;
            if (curItem >= &cur->items[32]) {
                PopFrontPage(cur, cur->next);
            }
            --count;
        }
        while (head != 0) {
            PopFrontPage(head, head->next);
        }
        tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
        while (freeList != 0) {
            FStrPage* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
};
struct LocalScrapArr {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
};
struct ArenaOwner {
    LocalScrapArr arr0;
    LocalScrapArr arr1;
    const char* label;
    FStrArena arena;
    // src: PC_PDB_2019 0x14060ec60
    void ResetOwner();
};
void ArenaOwner::ResetOwner() {
    if (arr0.data) {
        BSScrapArrayAllocator_Deallocate(&arr0);
        arr0.size = 0;
    }
    if (arr1.data) {
        BSScrapArrayAllocator_Deallocate(&arr1);
        arr1.size = 0;
    }
    BSFixedString_op_shift_left(&label, DAT_142c4bb83);
    arena.ClearAll();
}
}   // namespace f4m_14060ec60

// @f4 0x14060fc10
// FixedStrings::QAttackWinStart   globalfunc.h:633
namespace f4m_14060fc20 {
extern uint8_t FixedStrings_strAttackWinStart[];

// Returns the address of a static object.
void* FixedStrings_QAttackWinStart()
{
    return FixedStrings_strAttackWinStart;
}
}   // namespace f4m_14060fc20

// @f4 0x1429d7950
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d7960 {
struct RegistrySlot
{
    void* entry;
    uint64_t state;
};

extern RegistrySlot DAT_1438cd038[];
void destroy_HandleEntries();
void atexit_f(void (*cleanup)());

void init_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    RegistrySlot* slot = DAT_1438cd038;
    do
    {
        slot->entry = 0;
        ++slot;
    } while (--remaining >= 0);

    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d7960

// @f4 0x1429d7980
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d7990 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d7990

// @f4 0x1429d79f0
// `dynamic initializer for 'TESRace::strUnknownBipedObjectName''   tesrace.cpp:191
namespace f4m_1429d7a00 {
class BSFixedString;

extern BSFixedString TESRace_strUnknownBipedObjectName;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_strUnknownBipedObjectName();
extern int atexit_f(void (*cleanup)());

void init_strUnknownBipedObjectName()
{
    BSFixedString_ctor_2(&TESRace_strUnknownBipedObjectName, "Unnamed");
    atexit_f(destroy_strUnknownBipedObjectName);
}
}   // namespace f4m_1429d7a00

// @f4 0x1429d7a20
// `dynamic initializer for 'ActorTypeCreatureDLC03_DO''   tesrace.cpp:99
namespace f4m_1429d7a30 {
extern unsigned char ActorTypeCreatureDLC03_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorTypeCreatureDLC03_DO();

void init_ActorTypeCreatureDLC03_DO()
{
    BGSDefaultObject_ctor(ActorTypeCreatureDLC03_DO_f, "ActorTypeCreatureDLC03_DO", 4, "Keyword - DLC03 Creature");
    atexit_f(destroy_ActorTypeCreatureDLC03_DO);
}
}   // namespace f4m_1429d7a30

// @f4 0x1429d7a60
// `dynamic initializer for 'ActorTypeCreatureNukaWorld_DO''   tesrace.cpp:100
namespace f4m_1429d7a70 {
extern unsigned char ActorTypeCreatureNukaWorld_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorTypeCreatureNukaWorld_DO();

void init_ActorTypeCreatureNukaWorld_DO()
{
    BGSDefaultObject_ctor(ActorTypeCreatureNukaWorld_DO_f, "ActorTypeCreatureNukaWorld_DO", 4, "Keyword - Nuka-World Creature");
    atexit_f(destroy_ActorTypeCreatureNukaWorld_DO);
}
}   // namespace f4m_1429d7a70

// @f4 0x1429d7aa0
// `dynamic initializer for 'ActorTypeHuman_DO''   tesrace.cpp:96
namespace f4m_1429d7ab0 {
extern unsigned char ActorTypeHuman_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorTypeHuman_DO();

void init_ActorTypeHuman_DO()
{
    BGSDefaultObject_ctor(ActorTypeHuman_DO_f, "ActorTypeHuman_DO", 4, "Keyword - Human");
    atexit_f(destroy_ActorTypeHuman_DO);
}
}   // namespace f4m_1429d7ab0

// @f4 0x1429d7ae0
// `dynamic initializer for 'ActorTypeSynth_DO''   tesrace.cpp:97
namespace f4m_1429d7af0 {
extern unsigned char ActorTypeSynth_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorTypeSynth_DO();

void init_ActorTypeSynth_DO()
{
    BGSDefaultObject_ctor(ActorTypeSynth_DO_f, "ActorTypeSynth_DO", 4, "Keyword - Synth");
    atexit_f(destroy_ActorTypeSynth_DO);
}
}   // namespace f4m_1429d7af0

// @f4 0x1429d7b20
// `dynamic initializer for 'ActorTypeTurret_DO''   tesrace.cpp:98
namespace f4m_1429d7b30 {
extern unsigned char ActorTypeTurret_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorTypeTurret_DO();

void init_ActorTypeTurret_DO()
{
    BGSDefaultObject_ctor(ActorTypeTurret_DO_f, "ActorTypeTurret_DO", 4, "Keyword - Turret");
    atexit_f(destroy_ActorTypeTurret_DO);
}
}   // namespace f4m_1429d7b30

// @f4 0x1429d7b60
// `dynamic initializer for 'ChargenOptionSortedList_DO''   tesrace.cpp:147
namespace f4m_1429d7b70 {
extern unsigned char ChargenOptionSortedList_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ChargenOptionSortedList_DO();

void init_ChargenOptionSortedList_DO()
{
    BGSDefaultObject_ctor(ChargenOptionSortedList_DO_f, "ChargenOptionSortedList", 0x5e, "A sorted list of every option available in chargen");
    atexit_f(destroy_ChargenOptionSortedList_DO);
}
}   // namespace f4m_1429d7b70

// @f4 0x1429d7e90
// `anonymous namespace'::`dynamic initializer for 'sRaceFactory''   tesrace.cpp:114
namespace f4m_1429d7ea0 {
extern void* sRaceFactory_f;
extern void* DAT_142cbc708[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sRaceFactory();
int atexit_f(void (*apFunc)());

void init_sRaceFactory()
{
	IFormFactory_RegisterFormFactory(0x11, &sRaceFactory_f);
	sRaceFactory_f = DAT_142cbc708;
	atexit_f(destroy_sRaceFactory);
}
}   // namespace f4m_1429d7ea0

// @f4 0x142b6f420
// `dynamic atexit destructor for 'TESRace::AllIdleChatterMinMaxMap''
namespace f4m_142b6f430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715fc8;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AllIdleChatterMinMaxMap_2() { BSTScatterTableBase_dtor_4(&DAT_143715fc8); }
}   // namespace f4m_142b6f430

// @f4 0x142b6f430
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6f440 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6f440

// @f4 0x142b6f4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6f4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6f4f0

// @f4 0x142b6f4f0
// `dynamic atexit destructor for 'TESRace::strUnknownBipedObjectName''
namespace f4m_142b6f500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESRace_strUnknownBipedObjectName;
void BSFixedString_dtor(void *object);

void destroy_strUnknownBipedObjectName() { BSFixedString_dtor(&TESRace_strUnknownBipedObjectName); }
}   // namespace f4m_142b6f500

// @f4 0x142b6f500
// `dynamic atexit destructor for 'ActorTypeCreatureDLC03_DO''
namespace f4m_142b6f510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeCreatureDLC03_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorTypeCreatureDLC03_DO() { BGSDefaultObject_dtor(&ActorTypeCreatureDLC03_DO_f); }
}   // namespace f4m_142b6f510

// @f4 0x142b6f510
// `dynamic atexit destructor for 'ActorTypeCreatureNukaWorld_DO''
namespace f4m_142b6f520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeCreatureNukaWorld_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorTypeCreatureNukaWorld_DO() { BGSDefaultObject_dtor(&ActorTypeCreatureNukaWorld_DO_f); }
}   // namespace f4m_142b6f520

// @f4 0x142b6f520
// `dynamic atexit destructor for 'ActorTypeHuman_DO''
namespace f4m_142b6f530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeHuman_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorTypeHuman_DO() { BGSDefaultObject_dtor(&ActorTypeHuman_DO_f); }
}   // namespace f4m_142b6f530

// @f4 0x142b6f530
// `dynamic atexit destructor for 'ActorTypeSynth_DO''
namespace f4m_142b6f540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeSynth_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorTypeSynth_DO() { BGSDefaultObject_dtor(&ActorTypeSynth_DO_f); }
}   // namespace f4m_142b6f540

// @f4 0x142b6f540
// `dynamic atexit destructor for 'ActorTypeTurret_DO''
namespace f4m_142b6f550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeTurret_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorTypeTurret_DO() { BGSDefaultObject_dtor(&ActorTypeTurret_DO_f); }
}   // namespace f4m_142b6f550

// @f4 0x142b6f550
// `dynamic atexit destructor for 'ChargenOptionSortedList_DO''
namespace f4m_142b6f560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChargenOptionSortedList_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ChargenOptionSortedList_DO() { BGSDefaultObject_dtor(&ChargenOptionSortedList_DO_f); }
}   // namespace f4m_142b6f560
