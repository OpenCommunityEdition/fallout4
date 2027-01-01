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

// @f4 0x1405fd040
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405fd050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405fd050

// @f4 0x1405fd090
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405fd0a0 {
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

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405fd0a0

// @f4 0x1405fd100
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1405fd110 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405fd110

// @f4 0x1405fd160
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1405fd170 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1405fd170;

class Checker_1405fd170 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1405fd170* a_item);  // 20
};

struct Callback_1405fd170 {
    bool*              result;   // 00
    Checker_1405fd170* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1405fd170* a_item);
};

uint32_t Callback_1405fd170::lambda_8070c6ed_op_call(void* a_key, Item_1405fd170* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1405fd170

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

// @f4 0x1405fde50
// TESRace::TESRace   tesrace.cpp:198
namespace f4m_1405fde60 {
// TESRace and its component bases are named by their RTTI vtables.
class TESForm;
class TESDescription;
class TESSpellList;
class BGSSkinForm;
class BGSBipedObjectForm;
class BaseFormComponent;
class BGSAttackDataForm;
class BSFixedString;

void TESForm_ctor(TESForm*) throw();
void TESDescription_ctor(TESDescription*) throw();
void TESSpellList_ctor(TESSpellList*) throw();
void BGSSkinForm_ctor(BGSSkinForm*) throw();
void BGSBipedObjectForm_ctor(BGSBipedObjectForm*) throw();
void BGSKeywordForm_ctor(BaseFormComponent*) throw();
void BGSAttackDataForm_ctor(BGSAttackDataForm*) throw();
void BGSLocalizedString_ctor(BSFixedString*) throw();
void BSFixedString_ctor(BSFixedString*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw() { TESForm_ctor(this); }
    virtual void InitializeForm() = 0;
protected:
    unsigned char formState[0x12];
    uint8_t formType;
    unsigned char formTail[5];
};

class BSFixedString {
public:
    BSFixedString() throw() { BSFixedString_ctor(this); }
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { BGSLocalizedString_ctor(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw() { TESDescription_ctor(this); }
    virtual void Describe() = 0;
private:
    unsigned char descriptionState[0x10];
};

class __declspec(novtable) TESSpellList {
public:
    TESSpellList() throw() { TESSpellList_ctor(this); }
    virtual void InitializeSpells() = 0;
private:
    void* spells;
};

class __declspec(novtable) BGSSkinForm {
public:
    BGSSkinForm() throw() { BGSSkinForm_ctor(this); }
    virtual void InitializeSkin() = 0;
private:
    void* skin;
};

class __declspec(novtable) BGSBipedObjectForm {
public:
    BGSBipedObjectForm() throw() { BGSBipedObjectForm_ctor(this); }
    virtual void InitializeBiped() = 0;
private:
    uint32_t bipedFlags;
};

class __declspec(novtable) IKeywordFormBase {
public:
    virtual bool HasKeyword(const void*) = 0;
private:
    unsigned char keywordState[0x10];
};

class __declspec(novtable) BaseFormComponent {
public:
    BaseFormComponent() throw() { BGSKeywordForm_ctor(this); }
    virtual void InitializeKeywords() = 0;
};

class __declspec(novtable) BGSAttackDataForm {
public:
    BGSAttackDataForm() throw() { BGSAttackDataForm_ctor(this); }
    virtual void InitializeAttacks() = 0;
private:
    void* attackData;
};

class __declspec(novtable) BGSPropertySheet {
public:
    BGSPropertySheet() throw() : properties(0) {}
    virtual void InitializeProperties() = 0;
private:
    void* properties;
};

class __declspec(novtable) BGSPreloadable {
public:
    virtual void Preload() = 0;
};

class __declspec(novtable) Model_FUN_14015fd20 {
public:
    Model_FUN_14015fd20() throw();
    virtual void LoadModel();
private:
    unsigned char modelState[0x28];
};

class BGSTextureModel : public Model_FUN_14015fd20 {
public:
    void LoadModel();
};

class BGSBehaviorGraphModel : public Model_FUN_14015fd20 {
public:
    void LoadModel();
};

class BGSSoundTagComponent {
public:
    BGSSoundTagComponent() throw();
private:
    void* soundTag;
};

class RaceData_FUN_140046dd0 {
public:
    RaceData_FUN_140046dd0() throw();
private:
    unsigned char raceData[0x18];
};

class RaceData_FUN_140169080 {
public:
    RaceData_FUN_140169080() throw();
private:
    unsigned char raceData[0x10];
};

class RaceArray {
    class Allocator_FUN_141b10fd0 : public BSTArrayHeapAllocator {
    public:
        Allocator_FUN_141b10fd0() throw();
    };
    class Count_FUN_141b10d00 : public BSTArrayBase {
    public:
        Count_FUN_141b10d00() throw();
    };

    Allocator_FUN_141b10fd0 allocator;
    Count_FUN_141b10d00 count;
};

extern const char DAT_143716084[];

#pragma pack(push, 4)
struct RaceBehaviorDefaults {
    uint32_t flags[3];
    const char* behaviorName;
    unsigned char behaviorState[8];
    void* resolvedBehavior;

    RaceBehaviorDefaults() throw()
    {
        behaviorName = DAT_143716084;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
        resolvedBehavior = 0;
    }
};
#pragma pack(pop)

// The keyword interface is represented as a separate base to preserve the RTTI subobject layout.
class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BaseFormComponent, public IKeywordFormBase,
                public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    TESRace() throw();
    void InitializeForm();
    void Describe();
    void InitializeSpells();
    void InitializeSkin();
    void InitializeBiped();
    void InitializeKeywords();
    bool HasKeyword(const void*);
    void InitializeAttacks();
    void InitializeProperties();
    void Preload();

private:
    Model_FUN_14015fd20 skeletonModels[2];
    Model_FUN_14015fd20 bodyModels[2];
    unsigned char modelOverrides[0x108];
    BGSTextureModel textureModels[2];
    BGSBehaviorGraphModel behaviorGraphs[2];
    BSFixedString firstModelNames[2];

    BSFixedString secondModelNames[2];
    unsigned char secondModelState[0x18];
    BGSSoundTagComponent soundTag;
    RaceData_FUN_140046dd0 soundData;
    BSFixedString firstRaceName;
    unsigned char raceStateA[0x30];
    BSFixedString secondRaceNames[32];
    unsigned char raceStateB[0x100];
    RaceArray firstRaceArray;
    unsigned char raceStateC[0x28];
    RaceArray secondRaceArray;
    RaceArray thirdRaceArray;
    unsigned char raceStateD[0xc];
    RaceBehaviorDefaults behaviorDefaults;
    unsigned char raceStateF[0x40];
    RaceData_FUN_140169080 firstBehaviorData;
    RaceData_FUN_140169080 secondBehaviorData;
};

extern const char DAT_143716084[];
void TESRace_InitializeData(TESRace*) throw();

// src: RTTI for the derived and component classes.
TESRace::TESRace() throw()

{
    enum { kRaceFormType = 0x11 };
    formType = kRaceFormType;
    TESRace_InitializeData(this);
}
}   // namespace f4m_1405fde60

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

// @f4 0x140602900
// TESRace::GetBoneBaseScales   tesrace.cpp:3218
namespace f4m_140602910 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BGSCharacterMorph
{
    struct BoneBaseScales;
    struct BONE_MODIFIER_MIN_MAX;
}

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
    unsigned int uiPad;       // 0x00
    unsigned int uiSize;      // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiLastFree;  // 0x0c
    void* pSentinel;          // 0x10
    void* pAlloc;             // 0x18
    void* pTable;             // 0x20

    unsigned int size() const { return uiSize - uiFree; }
    bool empty() const { return size() == 0; }
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    unsigned char pad00[0x8];
    TTable<TKey, TValue> Table;  // 0x08

    unsigned int size() const { return Table.size(); }
    bool empty() const { return Table.empty(); }
};

class TESRace : public TESForm
{
public:
    struct BodyMorphData
    {
        BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable> BoneBaseScales;         // 0x00
        BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*, BSTDefaultScatterTable> BoneModifiers;   // 0x30
    };

    unsigned char pad20[0x688];
    BodyMorphData* pBodyMorphData[2];  // 0x6a8
    unsigned char pad6b8[0x20];        // 0x6b8 (size 0x6d8 = 1752)

    // Q14: conditional slot pointer keeps the female-slot null check and subsequent dereference as two loads.
    BodyMorphData* const* GetBodyMorphDataSlot(SEX aeSex) const
    {
        return (aeSex == SEX_MALE || aeSex == SEX_FEMALE) ? &pBodyMorphData[aeSex] : 0;
    }

    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>*
    GetBoneBaseScales(SEX aeSex) const;
};

// src: PC_PDB_2019 0x140602910
BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>*
TESRace::GetBoneBaseScales(SEX aeSex) const
{
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* pRet = 0;

    if (aeSex == SEX_FEMALE)
    {
        if (!*GetBodyMorphDataSlot(aeSex) || (*GetBodyMorphDataSlot(aeSex))->BoneBaseScales.empty())
        {
            aeSex = SEX_MALE;
        }
    }

    if (pBodyMorphData[aeSex])
    {
        pRet = &pBodyMorphData[aeSex]->BoneBaseScales;
    }

    return pRet;
}
}   // namespace f4m_140602910

// @f4 0x140602940
// TESRace::GetWeight   tesrace.cpp:4185
namespace f4m_140602950 {
// One 12-byte slot.  src: reasoned name
struct Slot {
    char unknown000[0xc];
};

// src: reasoned name
struct Object {
    char unknown000[0x188];
    Slot slots[2];

    Slot* TESRace_GetWeight(int index);
};

Slot* TESNPC_QDefaultMorphWeight(Object* object, int index);

// One of the two built-in slots, or the general lookup for other indexes.
Slot* Object::TESRace_GetWeight(int index)
{
    if ((uint32_t)index <= 1)
        return &slots[index];
    return TESNPC_QDefaultMorphWeight(this, index);
}
}   // namespace f4m_140602950

// @f4 0x140602960
// TESRace::GetBodyPartData   tesrace.cpp:1873
namespace f4m_140602970 {
extern "C" {
    extern void* BGSBodyPartData_pDefaultBodyPartData;
}

struct FUN_140602970_Struct {
    uint8_t unk000[0x378];
    void* unk378;
};

extern "C" void* TESRace_GetBodyPartData(FUN_140602970_Struct* self)
{
    void* p = self->unk378;
    void* fallback = BGSBodyPartData_pDefaultBodyPartData;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace f4m_140602970

// @f4 0x140602980
// TESRace::SetBodyPartData   tesrace.cpp:1880
namespace f4m_140602990 {
// An object with a pointer-sized member at offset 0x378.
struct Object140602990 {
    uint8_t unk000[0x378];
    void* unk378;

    void TESRace_SetBodyPartData(void* value);
};

// Stores the given pointer in the member at 0x378.
void Object140602990::TESRace_SetBodyPartData(void* value)
{
    unk378 = value;
}
}   // namespace f4m_140602990

// @f4 0x140602990
// TESRace::GetSoundTagComponent   tesrace.cpp:3839
namespace f4m_1406029a0 {
struct Obj { char m_pad[1]; };
Obj* TESRace_GetSoundTagComponent(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1406029a0

// @f4 0x1406029a0
// TESRace::GetSoundForTag   tesrace.cpp:3847
namespace f4m_1406029b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x380];
    unsigned char m8; // +0x8
};

void BGSSoundTagComponent_LookupTag(void*);

void TESRace_GetSoundForTag(Object* apArg1)
{
    BGSSoundTagComponent_LookupTag(&apArg1->m8);
}
}   // namespace f4m_1406029b0

// @f4 0x1406029c0
// TESRace::GetMovementTypeDataForMovementType   tesrace.cpp:2096
namespace f4m_1406029d0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRhs);
    const char* pData;
};

namespace Movement {
struct MaxSpeeds { float fSpeeds[28]; };
struct TypeData
{
    BSFixedString sTypeName;
    MaxSpeeds kSpeeds;
    float fRotateWhileMoving;
    float fFloatHeight;
};
}

class BGSMovementType
{
public:
    char pad0[0x20];
    BSFixedString sTypeName;
    char pad28[0x98 - 0x28];
    float fRotateWhileMoving;
    float fFloatHeight;
};

class TESRace
{
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* apMoveType, Movement::TypeData& arRetTypeData) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType* apMoveType, Movement::MaxSpeeds& arRetSpeeds) const;
};

// src: PC_PDB_2019 0x1406029d0
bool TESRace::GetMovementTypeDataForMovementType(const BGSMovementType* apMoveType, Movement::TypeData& arRetTypeData) const
{
    bool bResult = apMoveType != 0;
    if (bResult)
    {
        arRetTypeData.sTypeName = apMoveType->sTypeName;
        arRetTypeData.fRotateWhileMoving = apMoveType->fRotateWhileMoving;
        arRetTypeData.fFloatHeight = apMoveType->fFloatHeight;
        bResult = GetMaxSpeedsForMovementType(apMoveType, arRetTypeData.kSpeeds);
    }
    return bResult;
}
}   // namespace f4m_1406029d0

// @f4 0x140602a30
// TESRace::GetMaxSpeedsForMovementType   tesrace.cpp:2118
namespace f4m_140602a40 {
namespace Movement {
struct MaxSpeeds {
    float speed[7][4];

    MaxSpeeds& operator=(const MaxSpeeds& other) {
        for (unsigned direction = 0; direction < 7; ++direction)
            for (unsigned gait = 0; gait < 4; ++gait)
                speed[direction][gait] = other.speed[direction][gait];
        return *this;
    }
};
}

class BGSMovementType {
public:
    uint8_t formFields[0x28];
    Movement::MaxSpeeds defaultMaxSpeeds;
};

class TESRace {
    bool GetMovementTypeSpeedOverrides(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const;
public:
    bool GetMaxSpeedsForMovementType(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const;
};

// src: PC_PDB_2019 0x140602a40
bool TESRace::GetMaxSpeedsForMovementType(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const {
    const bool found = type != nullptr;
    if (found && !GetMovementTypeSpeedOverrides(type, speeds))
        speeds = type->defaultMaxSpeeds;
    return found;
}
}   // namespace f4m_140602a40

// @f4 0x140602ab0
// TESRace::GetBaseMovementType   tesrace.cpp:2198
namespace f4m_140602ac0 {
void* BGSMovementType_GetDefaultMovementType(int32_t index); // creates the entry

// Reasoned: the cached entry i (table at 0x678), created on demand.
struct FUN_140602ac0_Cache
{
    void* TESRace_GetBaseMovementType(int32_t index);

    uint8_t unk000[0x678];
    void*   entries[1]; // 0x678
};

void* FUN_140602ac0_Cache::TESRace_GetBaseMovementType(int32_t index)
{
    void* entry = entries[index];
    if (entry)
        return entry;
    return BGSMovementType_GetDefaultMovementType(index);
}
}   // namespace f4m_140602ac0

// @f4 0x140602ad0
// TESRace::SetDefaultVoiceType   tesrace.cpp:389
namespace f4m_140602ae0 {
extern "C" void* BGSVoiceType_QDefaultVoiceType(uint32_t id);

extern "C" void TESRace_SetDefaultVoiceType(void* self, int32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (value == nullptr) {
        void* result = BGSVoiceType_QDefaultVoiceType(static_cast<uint32_t>(index));
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(index) * 8) = result;
    } else {
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(index) * 8) = value;
    }
}
}   // namespace f4m_140602ae0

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

// @f4 0x140603130
// TESRace::GetHasDefaultHeadPart   tesrace.cpp:3093
namespace f4m_140603140 {
struct Arr8 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

struct Holder {
    uint8_t unk00[0x30];
    Arr8* arr30;
};

struct TESRace {
    uint8_t unk00[0x698];
    Holder* holders698[1];
};

// src: PC_PDB_2019 0x140603140
bool target_140603140(TESRace* self, int32_t idx, void* target) {
    bool found = false;
    Holder* h = self->holders698[idx];
    if (h && h->arr30) {
        uint32_t n = h->arr30->size;
        uint32_t res = 0xffffffffu;
        for (uint32_t i = 0; i < n && res == 0xffffffffu; ++i) {
            if (h->arr30->data[i] == target) {
                res = i;
            }
        }
        if (res < 0xffffffffu) {
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_140603140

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

// @f4 0x140603410
// TESRace::SetDefaultHairColor   tesrace.cpp:1889
namespace f4m_140603420 {
// TESRace::SetDefaultHairColor  // src: PDB 1.10.155

enum SEX : int  // src: PDB 1.10.155
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

struct BGSColorForm;  // src: PDB 1.10.155

struct FaceRelatedData  // src: PDB 1.10.155
{
    char pad00[0x28];
    BGSColorForm* pDefaultHairColor;  // 0x28
    char pad30[0x38];
};
static_assert(sizeof(FaceRelatedData) == 0x68, "FaceRelatedData size");

struct TESRace  // src: PDB 1.10.155
{
    char pad00[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// TESRace::FaceRelatedData::FaceRelatedData  // src: PDB 1.10.155
extern "C" void* TESRace_FaceRelatedData_ctor(void* aThis);

// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* aPool, unsigned int aSize, unsigned int aAlign, bool aZeroed);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// TESRace_SetDefaultHairColor  // src: PDB 1.10.155
extern "C" void TESRace_SetDefaultHairColor(TESRace* this_ptr, SEX aeSex, BGSColorForm* apCol)
{
    if (apCol != nullptr)
    {
        if (this_ptr->pFaceRelatedData[aeSex] == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            FaceRelatedData* v7 = (FaceRelatedData*)MemoryManager_Allocate(DAT_1438cc980, sizeof(FaceRelatedData), 0, false);
            if (v7 != nullptr)
                v7 = (FaceRelatedData*)TESRace_FaceRelatedData_ctor(v7);
            this_ptr->pFaceRelatedData[aeSex] = v7;
        }
    }

    FaceRelatedData* faceData = this_ptr->pFaceRelatedData[aeSex];
    if (faceData != nullptr)
        faceData->pDefaultHairColor = apCol;
}
}   // namespace f4m_140603420

// @f4 0x1406034c0
// TESRace::SetDefaultFaceDetailsTextureSet   tesrace.cpp:1900
namespace f4m_1406034d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct HandlerSlot {
    uint8_t unk00[0x10];
    void* target;
};

HandlerSlot* TESRace_FaceRelatedData_ctor(void* memory);

struct HandlerTable {
    void TESRace_SetDefaultFaceDetailsTextureSet(int32_t index, void* target);

    uint8_t unk000[0x698];
    HandlerSlot* slots[1];
};

// Points slot index at the target, creating the slot on first use.
void HandlerTable::TESRace_SetDefaultFaceDetailsTextureSet(int32_t index, void* target) {
    if (target && !slots[index]) {
        void* memory = GetMemoryManager()->Allocate(0x68, 0, false);
        slots[index] = memory ? TESRace_FaceRelatedData_ctor(memory) : 0;
    }
    HandlerSlot* slot = slots[index];
    if (slot) {
        slot->target = target;
    }
}
}   // namespace f4m_1406034d0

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

// @f4 0x140603990
// TESRace::GetBloodImpactMaterial   tesrace.cpp:3115
namespace f4m_1406039a0 {
extern "C" void* BGSBodyPartData_pDefaultBodyPartData;
extern "C" void* BGSBodyPartData_GetBodyPart(void* self, int32_t id);

struct Object_1406039a0 {
    uint8_t unk000[0x378];
    void* unk378;
    uint8_t unk380[0x28];
    void* unk3a8;
};

extern "C" void* TESRace_GetBloodImpactMaterial(Object_1406039a0* self, int32_t id)
{
    void* result = self->unk3a8;
    if (id != -1) {
        void* candidate = self->unk378;
        void* base = BGSBodyPartData_pDefaultBodyPartData;
        if (candidate != nullptr) {
            base = candidate;
        }
        if (base != nullptr) {
            void* obj = BGSBodyPartData_GetBodyPart(base, id);
            if (obj != nullptr) {
                void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x130);
                if (value != nullptr) {
                    result = value;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1406039a0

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

// @f4 0x140603e90
// TESRace::GetSubsegmentExplosion   tesrace.cpp:3543
namespace f4m_140603ea0 {
// An object with a pointer-sized member at offset 0x268.
struct Object140603ea0 {
    uint8_t unk000[0x268];
    void* unk268;

    void* TESRace_GetSubsegmentExplosion();
};

// Returns the member at 0x268.
void* Object140603ea0::TESRace_GetSubsegmentExplosion()
{
    return unk268;
}
}   // namespace f4m_140603ea0

// @f4 0x140603ea0
// TESRace::AddEquipSlot   tesrace.cpp:2229
namespace f4m_140603eb0 {
class BGSEquipSlot;

struct EquipSlotData
{
    bool operator==(const BGSEquipSlot* slot) const { return equipSlot == slot; }

    BGSEquipSlot* equipSlot;  // 00
    void* node;               // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class K>
    uint32_t Add(K item);

    template <class K>
    uint32_t GetItemIndex(const K& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t GetSize() const { return this->size; }
};

class TESRace
{
public:
    void AddEquipSlot(BGSEquipSlot* slot);

    char pad000[0x5D8];
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> equipSlots;  // 5D8
};

// src: PC_PDB_2019 0x140603eb0
void TESRace::AddEquipSlot(BGSEquipSlot* slot)
{
    if (equipSlots.GetItemIndex(slot) == (uint32_t)-1 && equipSlots.GetSize() + 1 < 16) {
        equipSlots.Add(slot);
    }
}
}   // namespace f4m_140603eb0

// @f4 0x140603f80
// TESRace::QCanUseWeaponType   tesrace.cpp:2280
namespace f4m_140603f90 {
struct FlagsHolder_140603f90 {
    uint8_t unk00[0x5f0];
    int flags;
};

bool TESRace_QCanUseWeaponType(const FlagsHolder_140603f90* holder, int bit)
{
    return (holder->flags & (1 << bit)) != 0;
}
}   // namespace f4m_140603f90

// @f4 0x140603fa0
// TESRace::QCanUseWeapons   tesrace.cpp:2287
namespace f4m_140603fb0 {
// The object holding the flag word tested here.  src: reasoned name
struct FlagHolder {
    char pad00[0x5f0];
    uint32_t flags;     // +0x5f0
};

// Tells whether any of the low selection bits is set.  src: reasoned name
bool TESRace_QCanUseWeapons(FlagHolder* self)
{
    return (self->flags & 0x1fe) > 0;
}
}   // namespace f4m_140603fb0

// @f4 0x140603fc0
// TESRace::QCanUseMeleeWeapons   tesrace.cpp:2295
namespace f4m_140603fd0 {
// src: RTTI
class TESRace {
public:
    bool QCanUseMeleeWeapons();

    uint8_t pad00[0x5F0];
    uint8_t flags;
};

// Whether flag 0x7E is set.  src: modding community (Buffout 4 PDB)
bool TESRace::QCanUseMeleeWeapons()
{
    return (flags & 0x7E) > 0;
}
}   // namespace f4m_140603fd0

// @f4 0x140603fe0
// TESRace::SetCanUseEquipType   tesrace.cpp:2304
namespace f4m_140603ff0 {
extern "C" void TESRace_SetCanUseEquipType(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x5f0];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace f4m_140603ff0

// @f4 0x140604010
// TESRace::QCanUseEquipType   tesrace.cpp:2315
namespace f4m_140604020 {
struct FlagsHolder_140604020 {
    uint8_t unk00[0x5f0];
    int flags;
};

bool TESRace_QCanUseEquipType(const FlagsHolder_140604020* holder, int bit)
{
    return (holder->flags & (1 << bit)) != 0;
}
}   // namespace f4m_140604020

// @f4 0x140604130
// TESRace::GetTintingTemplateEntryByID   tesrace.cpp:2746
namespace f4m_140604140 {
// The result of a ForEach functor: kContinue keeps iterating, kStop ends the pass.
namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSCharacterTint {
    namespace Template {
        class Entry;       // an entry of the tint template (has Name, ChargenConditions, eSlot, usUniqueID)
        class Group;       // the entries of one slot group
        class Groups;      // the template itself: the BSTArray<Group*> with AddGroup / GetFirstEntryForSlot
    }
}

// The two nested lambdas of GetTintingTemplateEntryByID, by what they capture (their closure types have no name):
// the inner one looks an entry up by ID and remembers it, the outer one runs it over a group and reports eResult.
struct FindEntryByIDFunctor {
    unsigned short* pusID;                           // the ID looked for
    BGSCharacterTint::Template::Entry** ppEntry;      // the entry found (null while not found)
};
struct ForEachGroupFunctor {
    BSContainer::ForEachResult* peResult;
    FindEntryByIDFunctor* pFindEntry;
};

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>::ForEach<lambda> (the functor is taken by reference)
BSContainer::ForEachResult BSTArray_ForEach(BGSCharacterTint::Template::Groups* apGroups, ForEachGroupFunctor& arFunctor);

// src: PC_PDB_2019 (class layout); TESForm at 0, then nine more bases up to 0xC0 (TESFullName, TESDescription,
// TESSpellList, BGSSkinForm, BGSBipedObjectForm, BGSKeywordForm, BGSAttackDataForm, BGSPropertySheet,
// BGSPreloadable) and the race's own data. Members whose type is not in include/ yet keep their size under their
// own name.
class TESRace : public TESForm
{
public:
    struct FaceRelatedData;

    BGSCharacterTint::Template::Entry* GetTintingTemplateEntryByID(unsigned short ausID) const;

private:
    unsigned char tesFullName[16];                                       // 0x020  TESFullName (base)
    unsigned char tesDescription[24];                                    // 0x030  TESDescription (base)
    unsigned char tesspellList[16];                                      // 0x048  TESSpellList (base)
    unsigned char bgsSkinForm[16];                                       // 0x058  BGSSkinForm (base)
    unsigned char bgsBipedObjectForm[16];                                // 0x068  BGSBipedObjectForm (base)
    unsigned char bgsKeywordForm[32];                                    // 0x078  BGSKeywordForm (base)
    unsigned char bgsAttackDataForm[16];                                 // 0x098  BGSAttackDataForm (base)
    unsigned char bgsPropertySheet[16];                                  // 0x0A8  BGSPropertySheet (base)
    unsigned char bgsPreloadable[8];                                     // 0x0B8  BGSPreloadable (base)
    unsigned char pSkeletonModel[96];                                    // 0x0C0  TESModel
    unsigned char pSkeletonChargenModel[96];                             // 0x120  TESModel
    unsigned char Data[256];                                             // 0x180  RACE_DATA
    float fClampFaceGeoValue;                                            // 0x280
    float fClampFaceGeoValue2;                                           // 0x284
    unsigned char pBodyTextureModels[96];                                // 0x288  BGSTextureModel
    unsigned char pBehaviorGraph[96];                                    // 0x2E8  BGSBehaviorGraphModel
    BSFixedString pRootBehaviorGraphName[2];                             // 0x348
    BSFixedString pBehaviorGraphProjectName[2];                          // 0x358
    class BGSVoiceType* pDefaultVoiceType[2];                            // 0x368
    class BGSBodyPartData* pBodyPartData;                                // 0x378
    void* SoundTagComponent;                                             // 0x380  BGSSoundTagComponent
    unsigned char AttachParents[24];                                     // 0x388  BGSAttachParentArray
    BSFixedString cFormEditorID;                                         // 0x3A0
    class BGSMaterialType* pBloodImpactMaterial;                         // 0x3A8
    class BGSArtObject* pDismemberBlood;                                 // 0x3B0
    class BGSTextureSet* pMeatCapTextureSet;                             // 0x3B8
    class BGSTextureSet* pMeatCollarTextureSet;                          // 0x3C0
    class BGSSoundDescriptorForm* pCorpseOpenSound;                      // 0x3C8
    class BGSSoundDescriptorForm* pCorpseCloseSound;                     // 0x3D0
    BSFixedString cBipedObjectNameA[32];                                 // 0x3D8
    class ActorValueInfo* pBipedObjectConditionA[32];                    // 0x4D8
    unsigned char EquipSlotArray[24];                                    // 0x5D8  BSTArray<EquipSlotData, BSTArrayHeapAllocator>
    unsigned int uiValidEquipTypes;                                      // 0x5F0
    class TESObjectWEAP* pUnarmedWeapon;                                 // 0x5F8
    TESRace* pMorphRace;                                                 // 0x600
    TESRace* pArmorParentRace;                                           // 0x608
    class TESQuest* pDialogueQuest;                                      // 0x610
    unsigned char SpeedOverrideA[24];                                    // 0x618  BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
    unsigned char pPhonemeTargetsA[24];                                  // 0x630  BSTArray<BSFixedString, BSTArrayHeapAllocator>
    unsigned char MorphSliders[48];                                      // 0x648  BSTHashMap<unsigned int, BGSCharacterMorph::Slider*, BSTDefaultScatterTable>
    class BGSMovementType* pBaseMoveTypesA[4];                           // 0x678
    FaceRelatedData* pFaceRelatedData[2];                                // 0x698  male, female
    struct BodyMorphData* pBodyMorphData[2];                             // 0x6A8
    unsigned char HairColorLookupTexture[16];                            // 0x6B8  TESTexture
    unsigned char HairColorLookupTextureExt[16];                         // 0x6C8  TESTexture
};

// The per-sex face data of a race; its tint template (reasoned name) is what this function searches.
struct TESRace::FaceRelatedData {
    BGSCharacterTint::Template::Groups* pTintingTemplate;                // 0x00
};

// src: PC_PDB_2019 0x140604140
BGSCharacterTint::Template::Entry* TESRace::GetTintingTemplateEntryByID(unsigned short ausID) const
{
    BGSCharacterTint::Template::Entry* pret = 0;
    BSContainer::ForEachResult eResult;
    // Q14: a signed counter with an unsigned bound: the loop then walks the array by pointer and keeps the 32-bit test
    for (int i = 0; !pret && i < 2u; ++i) {
        FindEntryByIDFunctor kFindEntry = { &ausID, &pret };
        ForEachGroupFunctor kForEachGroup = { &eResult, &kFindEntry };
        BSContainer::ForEachResult eGroupResult = BSContainer::kContinue;
        FaceRelatedData* pData = pFaceRelatedData[i];
        if (pData && pData->pTintingTemplate)
            eGroupResult = BSTArray_ForEach(pData->pTintingTemplate, kForEachGroup);
        eResult = eGroupResult;
    }
    return pret;
}
}   // namespace f4m_140604140

// @f4 0x1406041d0
// TESRace::GetApplicableMorphSliders   tesrace.cpp:3792
namespace f4m_1406041e0 {
struct ObjectData
{
    uint32_t* values;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};
struct Object
{
    void* dispatch;
    void* parent;
    uint64_t flags;
    void* name;
    ObjectData data;
};

struct ObjectList
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Object** At(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }
};

struct ObjectGroup
{
    uint8_t groupState[0x38];
    ObjectList* objects;
};

struct ObjectCollection
{
    uint8_t collectionState[0x698];
    ObjectGroup* groups[1];
};

struct SelectionBuffer
{
    void* allocator;
    uint32_t* allocation;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(SelectionBuffer* output);
void BSTArray_AppendTo(ObjectData* objectData, SelectionBuffer* output);

void TESRace_GetApplicableMorphSliders(ObjectCollection* collection, int32_t groupIndex, SelectionBuffer* output)
{
    if (output->allocation)
    {
        BSScrapArrayAllocator_Deallocate(output);
        output->count = 0;
    }

    ObjectGroup* group = collection->groups[groupIndex];
    if (group && group->objects)
    {
        ObjectList* objects = group->objects;
        Object** current = objects->At(0);
        Object** end = objects->At(objects->count);
        for (; current != end; ++current)
        {
            Object* object = *current;
            BSTArray_AppendTo(&object->data, output);
        }
    }
}
}   // namespace f4m_1406041e0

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

// @f4 0x140604920
// TESRace::GetFacialBoneRegion   tesrace.cpp:4221
namespace f4m_140604930 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

// src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion; its ID at 0x88, from the offsets this function reads)
class BGSCharacterMorph
{
public:
    class FacialBoneRegion
    {
    public:
        char cData[0x88];
        unsigned int uiID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its facial bone regions at 0x40).
    struct FaceRelatedData
    {
        char cData[0x40];
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegions;
    };

    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: keeps the region with the ID.
class FindFacialBoneRegionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterMorph::FacialBoneRegion* apRegion) const
    {
        if (apRegion->uiID == ruiID)
            rpRegion = apRegion;
        return rpRegion ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiID;
    BGSCharacterMorph::FacialBoneRegion*& rpRegion;
};

// The facial bone region with the ID, from either sex's face data.
// src: PC_PDB_2019 0x140604930
BGSCharacterMorph::FacialBoneRegion* TESRace::GetFacialBoneRegion(unsigned int auiID) const
{
    BGSCharacterMorph::FacialBoneRegion* pRegion = 0;
    for (unsigned int uiSex = 0; !pRegion && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pFacialBoneRegions)
        {
            const FindFacialBoneRegionFunctor func = { auiID, pRegion };
            pData->pFacialBoneRegions->ForEach(func);
        }
    }
    return pRegion;
}
}   // namespace f4m_140604930

// @f4 0x1406049b0
// TESRace::GetFacialBoneRegionSex   tesrace.cpp:4235
namespace f4m_1406049c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

// A facial bone region of a race (its ID at 0x88).  src: layout from the offsets this function reads
class BGSFacialBoneRegion
{
public:
    char cData[0x88];
    unsigned int uiID;
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its facial bone regions at 0x40).
    struct FaceRelatedData
    {
        char cData[0x40];
        BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegions;
    };

    SEX GetFacialBoneRegionSex(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: notes the sex whose face data has the region.
class FindFacialBoneRegionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSFacialBoneRegion* apRegion) const
    {
        if (apRegion->uiID == ruiID)
            reSex = static_cast<SEX>(ruiSex);
        return reSex == SEX_COUNT ? BSContainer::Continue : BSContainer::Stop;
    }

    const unsigned int& ruiID;
    SEX& reSex;
    const unsigned int& ruiSex;
};

// The sex whose face data has the facial bone region with the ID (SEX_COUNT if none).
// src: PC_PDB_2019 0x1406049c0
SEX TESRace::GetFacialBoneRegionSex(unsigned int auiID) const
{
    SEX eSex = SEX_COUNT;
    for (unsigned int uiSex = 0; eSex == SEX_COUNT && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pFacialBoneRegions)
        {
            const FindFacialBoneRegionFunctor func = { auiID, eSex, uiSex };
            pData->pFacialBoneRegions->ForEach(func);
        }
    }
    return eSex;
}
}   // namespace f4m_1406049c0

// @f4 0x140604a40
// TESRace::GetFacialBoneRegionByIndex   tesrace.cpp:4255
namespace f4m_140604a50 {
uint64_t TESRace_GetFacialBoneRegionByIndex(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 8) + 0x698);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x40);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x10);
            if (!(static_cast<uint32_t>(arg3) >= value3)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8));
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140604a50

// @f4 0x140604a80
// TESRace::GetFacialBoneRegion   tesrace.cpp:4270
namespace f4m_140604a90 {
extern "C" __declspec(dllimport) int _stricmp(const char*, const char*);

namespace detail
{
    template <class T, bool B> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& arString);

enum SEX_140604a90 { SEX_MALE = 0, SEX_FEMALE = 1 };

namespace BGSCharacterMorph
{
    class FacialBoneRegion_140604a90
    {
    public:
        char pad00[0x28];
        char Name[8];    // 0x28
    };
}

struct RegionIter_140604a90
{
    BGSCharacterMorph::FacialBoneRegion_140604a90** p;
    RegionIter_140604a90(BGSCharacterMorph::FacialBoneRegion_140604a90** ap) : p(ap) {}
    bool operator!=(const RegionIter_140604a90& o) const { return p != o.p; }
    RegionIter_140604a90& operator++() { ++p; return *this; }
    BGSCharacterMorph::FacialBoneRegion_140604a90* operator*() const { return *p; }
};

struct RegionList_140604a90
{
    BGSCharacterMorph::FacialBoneRegion_140604a90** data;    // 0x00
    uint32_t capacity;                             // 0x08
    uint32_t pad0c;
    uint32_t size;                                 // 0x10

    RegionIter_140604a90 begin() const { return RegionIter_140604a90(size == 0 ? 0 : data); }
    RegionIter_140604a90 end() const { return RegionIter_140604a90(size == 0 ? 0 : data + size); }
};

struct FaceRelatedData_140604a90
{
    char pad00[0x40];
    RegionList_140604a90* pRegions;     // 0x40
};

class TESRace_140604a90
{
public:
    BGSCharacterMorph::FacialBoneRegion_140604a90* TESRace_GetFacialBoneRegion(SEX_140604a90 aeSex, const char* apName) const;

    char pad00[0x698];
    FaceRelatedData_140604a90* pFaceRelatedData[2];     // 0x698
};

// addr: 0x140604a90
// src: reasoned from PC_PDB_2019 0x140604a90 (TESRace::GetFacialBoneRegion)
BGSCharacterMorph::FacialBoneRegion_140604a90* TESRace_140604a90::TESRace_GetFacialBoneRegion(SEX_140604a90 aeSex, const char* apName) const
{
    FaceRelatedData_140604a90* face = pFaceRelatedData[aeSex];
    BGSCharacterMorph::FacialBoneRegion_140604a90* result = 0;
    if (face && face->pRegions)
    {
        const RegionList_140604a90& list = *face->pRegions;
        for (RegionIter_140604a90 it = list.begin(), last = list.end(); it != last; ++it)
        {
            BGSCharacterMorph::FacialBoneRegion_140604a90* region = *it;
            if (_stricmp(apName, GetTextAfterLocalizationId_1401b2e10(*reinterpret_cast<const detail::BSFixedString<char, true>*>(region->Name))) == 0)
            {
                result = region;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140604a90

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

// @f4 0x140604d90
// TESRace::GetOwnerMorphGroupForPreset   tesrace.cpp:3713
namespace f4m_140604da0 {
namespace BGSCharacterMorph
{
    struct Group
    {
        BSFixedString Name;   // 0x00
        char PresetsA[0x18];  // 0x08
        char SlidersA[0x18];  // 0x20
        unsigned short usPresetMaskID;  // 0x38
    };
}

// The closure of the lambda the original passes to ForEach: [&auiPresetID, &pret]
struct FindPresetGroup_140604da0
{
    FindPresetGroup_140604da0(unsigned int& arPresetID, const BGSCharacterMorph::Group*& arRet) throw()
        : pPresetID(&arPresetID), ppRet(&arRet) {}

    unsigned int* pPresetID;
    const BGSCharacterMorph::Group** ppRet;
};

struct GroupArray_140604da0
{
    // BSTArray<BGSCharacterMorph::Group*>::ForEach<lambda>; the lambda type cannot be named in a declaration
    void BSTArray_ForEach_2(FindPresetGroup_140604da0& arFunctor) const;
};

class TESRace
{
public:
    struct FaceRelatedData
    {
        char pad00[0x38];
        GroupArray_140604da0* pMorphGroups;  // 0x38
    };

    const BGSCharacterMorph::Group* GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const;

    char pad000[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

// src: PC_PDB_2019 0x140604da0
const BGSCharacterMorph::Group* TESRace::GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const
{
    const BGSCharacterMorph::Group* pret = 0;
    for (int i = 0; !pret && i < 2u; ++i)
    {
        FindPresetGroup_140604da0 fn(auiPresetID, pret);
        if (pFaceRelatedData[i] && pFaceRelatedData[i]->pMorphGroups)
            pFaceRelatedData[i]->pMorphGroups->BSTArray_ForEach_2(fn);
    }
    return pret;
}
}   // namespace f4m_140604da0

// @f4 0x140604e10
// TESRace::GetOwnerMorphGroupForPreset   tesrace.cpp:3737
namespace f4m_140604e20 {
// TESRace::GetOwnerMorphGroupForPreset  // src: PDB 1.10.155

struct FaceRelatedData;  // src: PDB 1.10.155

struct TESRace {  // src: PDB 1.10.155
    char pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

struct FaceRelatedData {  // src: PDB 1.10.155
    char pad0[0x38];
    void* pMorphGroupsA;
};

extern "C" void BSTArray_ForEach_3(void* morphGroups, void* visitor);

extern "C" void* TESRace_GetOwnerMorphGroupForPreset(void* pThis, int aeSex, unsigned int aPresetID)
{
    void* found = nullptr;

    auto visitor = [&aPresetID, &found](void* group) {
        if (group != nullptr && aPresetID != 0)
            found = group;
    };

    FaceRelatedData* faceData = ((TESRace*)pThis)->pFaceRelatedData[aeSex];
    void* morphGroups = nullptr;
    if (faceData != nullptr)
        morphGroups = faceData->pMorphGroupsA;
    if (morphGroups != nullptr)
        BSTArray_ForEach_3(morphGroups, &visitor);

    return found;
}
}   // namespace f4m_140604e20

// @f4 0x140604e70
// TESRace::GetOwnerMorphGroupForSlider   tesrace.cpp:3758
namespace f4m_140604e80 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // The index of the first element equal to the item, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

// src: PC_PDB_2019 (BGSCharacterMorph::Group, 64 bytes: its slider IDs at 0x20)
class BGSCharacterMorph
{
public:
    class Group
    {
    public:
        char cName[0x20];
        BSTArray<unsigned int> SlidersA;
        unsigned short usPresetMaskID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its morph groups at 0x38).
    struct FaceRelatedData
    {
        char cData[0x38];
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroups;
    };

    const BGSCharacterMorph::Group* GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const;

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The morph group of one sex's face data that owns the slider.
// src: PC_PDB_2019 0x140604e80
const BGSCharacterMorph::Group* TESRace::GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const
{
    FaceRelatedData* pData = pFaceRelatedData[aeSex];
    if (!pData || !pData->pMorphGroups)
        return 0;

    const BSTArray<BGSCharacterMorph::Group*>& kGroups = *pData->pMorphGroups;
    for (BSTArray<BGSCharacterMorph::Group*>::const_iterator it = kGroups.begin(), itEnd = kGroups.end(); it != itEnd; ++it)
    {
        if ((*it)->SlidersA.GetItemIndex(auiSliderID) != 0xffffffff)
            return *it;
    }
    return 0;
}
}   // namespace f4m_140604e80

// @f4 0x140605470
// TESRace::GetBodyMorphBoneModifierFilename   tesrace.cpp:3912
namespace f4m_140605480 {
// Stand-in for the form base class; only the editor ID accessor (vtable slot 0x3A) is used here.
struct TESForm
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    // src: modding community
    virtual const char* GetFormEditorID();
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Sex names, "Male" and "Female".
extern const char* sexName[2];

// Builds the bone modifier text file path for this form and the given sex.
// src: reasoned name (formats the "%sBoneModifiers%s.txt" path)
void BuildBoneModifiersPath(TESForm* form, int sex, char* buffer, size_t bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
        form->GetFormEditorID(), sexName[sex]);
}
}   // namespace f4m_140605480

// @f4 0x140605a30
// TESRace::GetBodyMorphBoneBaseScalesFilename   tesrace.cpp:4002
namespace f4m_140605a40 {
enum SEX {};
class TESRace;
namespace BGSCharacterMorph {
enum WeightComponent {};
}
int BSsprintf(char *, unsigned __int64, char const *, ...);
char const * GetBodyMorphName(int);
class TESRace {
public:
    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const;
};

extern uint8_t* sexName;

// src: PC_PDB_2019 0x140605a40
void TESRace::GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeSex;
    uint32_t a2 = (uint32_t)aeComponent;
    char *v1;

    v1 = ((char *)(GetBodyMorphName(a2)));
    BSsprintf(apBuffer, auiBufferSize, (char const *)("Meshes\\Actors\\Character\\CharacterAssets\\%sBoneScales%s%s.txt"), ((*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self)), (&sexName)[(int)a1], v1);
    return;
}
}   // namespace f4m_140605a40

// @f4 0x140606470
// TESRace::GetFacialBoneRegionsFilename   tesrace.cpp:4164
namespace f4m_140606480 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

enum SEX { SEX_MALE, SEX_FEMALE };

extern const char* sexName[];
extern const char DAT_142cbcb50[];

class TESRace {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetEditorID() const;
    void GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const;
};

// src: PC_PDB_2019 0x140606480
void TESRace::GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const
{
    FormatTextBuffer(apBuffer, auiBufferSize, DAT_142cbcb50, GetEditorID(), sexName[aeSex]);
}
}   // namespace f4m_140606480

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

// @f4 0x140606580
// TESRace::GetMorphPreset   tesrace.cpp:3623
namespace f4m_140606590 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

class BGSTextureSet;

// src: PC_PDB_2019 (BGSCharacterMorph::Preset, 32 bytes; BGSCharacterMorph::Group, 64 bytes)
class BGSCharacterMorph
{
public:
    class Preset
    {
    public:
        BSFixedString Name;   // BGSLocalizedString
        BSFixedString cMorph;
        BGSTextureSet* pTextureSet;
        unsigned char cFlags;
        unsigned int uiID;
    };

    class Group
    {
    public:
        BSFixedString strName;
        BSTArray<Preset> PresetsA;
        BSTArray<unsigned int> SlidersA;
        unsigned short usPresetMaskID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its morph groups at 0x38).
    struct FaceRelatedData
    {
        char cData[0x38];
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroups;
    };

    BGSCharacterMorph::Preset* GetMorphPreset(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: keeps the preset with the ID from a morph group.
class FindMorphPresetFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Preset>::iterator it = apGroup->PresetsA.begin(), itEnd = apGroup->PresetsA.end(); it != itEnd; ++it)
        {
            if (it->uiID == ruiID)
            {
                rpPreset = &*it;
                break;
            }
        }
        return rpPreset ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiID;
    BGSCharacterMorph::Preset*& rpPreset;
};

// The morph preset with the ID, from either sex's morph groups.
// src: PC_PDB_2019 0x140606590
BGSCharacterMorph::Preset* TESRace::GetMorphPreset(unsigned int auiID) const
{
    BGSCharacterMorph::Preset* pPreset = 0;
    for (unsigned int uiSex = 0; !pPreset && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pMorphGroups)
        {
            const FindMorphPresetFunctor func = { auiID, pPreset };
            pData->pMorphGroups->ForEach(func);
        }
    }
    return pPreset;
}
}   // namespace f4m_140606590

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

// @f4 0x140607eb0
// <lambda_3c743d7c2b0950ffccdc3eec887af5ab>::operator()   bgsbasealias.h:166
namespace f4m_140607ec0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_3c743d7c_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140607ec0

// @f4 0x140607ee0
// <lambda_3c743d7c2b0950ffccdc3eec887af5ab>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140607ef0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_3c743d7c(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140607ef0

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

// @f4 0x140608770
// <lambda_ac5f70a003205d741bf2866848f53ee4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140608780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ac5f70a0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140608780

// @f4 0x1406087f0
// <lambda_b132adadb155ff268512dcb549c39507>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140608800 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b132adad_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140608800

// @f4 0x140608870
// <lambda_d366d922d6b37e932c63e494c02df37f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140608880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d366d922_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140608880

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

// @f4 0x140608980
// <lambda_abee441b1a51db705b327ca1f2a7fe16>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140608990 {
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

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_abee441b_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140608990

// @f4 0x1406089d0
// <lambda_abee441b1a51db705b327ca1f2a7fe16>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406089e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_abee441b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406089e0

// @f4 0x140608a50
// <lambda_cacd1e6bc11fc57408cfbef86a8c9a7d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140608a60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_cacd1e6b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140608a60

// @f4 0x140608a70
// <lambda_cacd1e6bc11fc57408cfbef86a8c9a7d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140608a80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_cacd1e6b(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140608a80

// @f4 0x140608ae0
// <lambda_422f8350e474d2442d65cfffd617b352>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140608af0 {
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

extern Dispatcher* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_422f8350_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140608af0

// @f4 0x140608b30
// <lambda_422f8350e474d2442d65cfffd617b352>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140608b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_422f8350(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140608b40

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

// @f4 0x140608c00
// <lambda_3c077d4d8a7ec5945656d14d7328199f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140608c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c077d4d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140608c10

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

// @f4 0x140608d40
// <lambda_d338042db94dd5e8591e09e2d1f78db0>::operator()   tesrace.h:910
namespace f4m_140608d50 {
struct IdentifiedEntry {
    uint8_t unknown00[0x1c];
    uint16_t id;
};

struct IdentifiedEntryList {
    uint8_t unknown00[0x10];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        IdentifiedEntry** current;
        Iterator(IdentifiedEntry** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        IdentifiedEntry* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(entryCount.size == 0 ? 0 : static_cast<IdentifiedEntry**>(entries.data)); }
    Iterator end() { return Iterator(entryCount.size == 0 ? 0 : static_cast<IdentifiedEntry**>(entries.data) + entryCount.size); }
};

struct FindEntryByIdQuery {
    const uint16_t* id;
    IdentifiedEntry** found;
};

struct FindEntryByIdVisitor {
    uint32_t* keepGoing;
    FindEntryByIdQuery* query;

    uint32_t Visit(IdentifiedEntryList* list);
};

// src: reasoned name (scans the list for the entry with the wanted id; keeps going while nothing is found)
uint32_t FindEntryByIdVisitor::Visit(IdentifiedEntryList* list)
{
    uint32_t* result = keepGoing;
    FindEntryByIdQuery* search = query;
    for (IdentifiedEntryList::Iterator it = list->begin(), end = list->end(); it != end; ++it) {
        IdentifiedEntry* entry = *it;
        if (entry->id == *search->id)
            *search->found = entry;
        *result = *search->found == 0;
        if (*result != 1)
            break;
    }
    return *keepGoing;
}
}   // namespace f4m_140608d50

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

// @f4 0x140608fc0
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::Add<BGSEquipSlot *>   bstarray.inl:629
namespace f4m_140608fd0 {
struct Element_140608fd0
{
    void* object;              
    uint64_t name;             
};

struct ElementArray_140608fd0 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct VtableSlot_140608fd0
{
    void* vtable;              
};

extern "C" int DAT_1458d4178;
extern "C" char DAT_142c4bb83;
extern "C" uint64_t DAT_1458d4170;
extern "C" void* QEmptyString_2_destroy_empty;
extern "C" void* DAT_142c496c8;

extern "C" void BSFixedString_ctor_2(void* dest, const char* text);
extern "C" void BSFixedString_ctor_3(void* dest, const void* src);
extern "C" void atexit_f(void* target);

uint32_t BSTArray_Add(ElementArray_140608fd0* array, void* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(Element_140608fd0));
    reinterpret_cast<VtableSlot_140608fd0*>(&allocator)->vtable = &DAT_142c496c8;
    if (index != uint32_t(-1))
    {
        Element_140608fd0* element = static_cast<Element_140608fd0*>(array->data) + index;
        if (element != 0)
        {
            if ((DAT_1458d4178 & 1) == 0)
            {
                DAT_1458d4178 |= 1;
                BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
                atexit_f(&QEmptyString_2_destroy_empty);
            }
            element->object = object;
            BSFixedString_ctor_3(&element->name, &DAT_1458d4170);
        }
    }
    return index;
}
}   // namespace f4m_140608fd0

// @f4 0x140609090
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<char const *>   bstarray.inl:629
namespace f4m_1406090a0 {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void BSFixedString_ctor_2(void* self, const char* str);
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;

struct FUN_1406090a0_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" uint32_t BSTArray_Add_2(FUN_1406090a0_Array* self, const char* str)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(&self->size), functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        void* elem = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (elem != nullptr) {
            BSFixedString_ctor_2(elem, str);
        }
    }
    return index;
}
}   // namespace f4m_1406090a0

// @f4 0x140609150
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESObjectWEAP const *>   bstarray.inl:629
namespace f4m_140609160 {
// addr: 0x140609160
// src: public symbol BSTArray Add of a keyword form base pointer, PC_PDB_2019 0x140609160
extern unsigned char DAT_142c49db8[];
extern "C" unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, unsigned int);

struct IKeywordFormBase_140609160 { void* vtbl; };
struct TESObjectWEAP_140609160 {
    char pad[0x158];
    IKeywordFormBase_140609160 keywordBase;
};

struct AllocatorFunctor_140609160 {
    void* vtbl;
    void* allocator;
};

struct KeywordArray_140609160 {
    void* allocator;
    const IKeywordFormBase_140609160** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

unsigned int BSTArray_Add_3(KeywordArray_140609160* self, const TESObjectWEAP_140609160* obj) {
    AllocatorFunctor_140609160 functor;
    functor.vtbl = DAT_142c49db8;
    functor.allocator = self;
    unsigned int idx = BSTArrayBase_AddUninitialized(&self->size, &functor, self->capacity, 8);
    if (idx != 0xffffffff) {
        new (&self->data[idx]) const IKeywordFormBase_140609160*(obj ? &obj->keywordBase : 0);
    }
    return idx;
}
}   // namespace f4m_140609160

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

// @f4 0x140609230
// AddUnique<BGSTextureSet *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140609240 {
// Adds a pointer to an array unless it is already there; returns the pointer's index (or -1 when it could not be
// added).

struct PointerArray
{
	uint32_t AddUnique_f(void* const& a_item);

	uint32_t PushBack(void* const& a_item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF) {
			void** slot = &static_cast<void**>(allocator.data)[index];
			if (slot)
				*slot = a_item;
		}
		return index;
	}

	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

uint32_t PointerArray::AddUnique_f(void* const& a_item)
{
	uint32_t index = IndexOf(a_item);
	if (index == 0xFFFFFFFF)
		index = PushBack(a_item);
	return index;
}
}   // namespace f4m_140609240

// @f4 0x1406093e0
// BSCRC32::CRC<TESRace const *>   bscrc32.h:107
namespace f4m_1406093f0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1406093f0

// @f4 0x140609400
// BSCRC32::CRC<TESRace const *>   bscrc32.h:96
namespace f4m_140609410 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140609410

// @f4 0x1406094a0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_19af4e964407d1855ddf9d17090f2eaf> >   bstarray.h:614
namespace f4m_1406094b0 {
struct Item_1406094b0 {
    uint8_t pad00[0x88];
    uint32_t id;
};

struct Ctx_1406094b0 {
    uint32_t* targetId;
    bool* foundOut;
};

struct Array_1406094b0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Item_1406094b0** Data() const { return static_cast<Item_1406094b0**>(data); }

    Item_1406094b0** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Item_1406094b0*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Item_1406094b0** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item_1406094b0*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_1406094b0* ctx, bool fastRemove);
};

struct EndIter_1406094b0 {
    Item_1406094b0** ptr;
    EndIter_1406094b0(const Array_1406094b0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1406094b0() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x1406094b0
void Array_1406094b0::ForEachRemovable(Ctx_1406094b0* ctx, bool fastRemove) {
    (void)ctx;
    Item_1406094b0** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1406094b0(this).ptr && result == 1) {
        bool removeItem = ((*it)->id == *ctx->targetId);
        *ctx->foundOut = removeItem;
        result = !(*ctx->foundOut);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1406094b0

// @f4 0x140609620
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:606
namespace f4m_140609630 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140609630(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140609630

// @f4 0x140609860
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::ConstructItems<BGSCharacterMorph::Preset const &>   bstarray.inl:1352
namespace f4m_140609870 {
struct ChainTarget;

void BSFixedStringCS_ctor(void* dest, void* src);
void BSFixedString_ctor_3(ChainTarget*,void*);

struct Entry32_140609870
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint32_t unk1c;
};

struct Owner32_140609870
{
    Entry32_140609870* entries;
};

void BSTArray_ConstructItems(Owner32_140609870* owner, uint32_t index, uint32_t count, Entry32_140609870* source)
{
    Entry32_140609870* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            BSFixedStringCS_ctor(entry, source);
            BSFixedString_ctor_3((ChainTarget*)&entry->unk08, (void*)&source->unk08);
            entry->unk10 = source->unk10;
            entry->unk18 = source->unk18;
            entry->unk1c = source->unk1c;
        }
        ++entry;
    }
}
}   // namespace f4m_140609870

// @f4 0x1406098d0
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::ConstructItems<BGSEquipSlot *>   bstarray.inl:1352
namespace f4m_1406098e0 {
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty;

void BSFixedString_ctor_2(void* str, const char* text);
void BSFixedString_ctor_3(void* str, const void* other);
void atexit_f(void* object);

extern uint8_t DAT_1458d4170[];

struct Slot16_1406098e0
{
    void* unk00;
    uint8_t name[8];
};

struct SlotArrayOwner_1406098e0
{
    Slot16_1406098e0* slots;
};

void BSTArray_ConstructItems_2(SlotArrayOwner_1406098e0* owner, uint32_t index, uint32_t count, void* arg1)
{
    Slot16_1406098e0* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            uint32_t flags = DAT_1458d4178;
            if ((flags & 1) == 0)
            {
                DAT_1458d4178 = flags | 1;
                BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
                atexit_f(&QEmptyString_2_destroy_empty);
            }
            slot->unk00 = arg1;
            BSFixedString_ctor_3(&slot->name, &DAT_1458d4170);
        }
        ++slot;
    }
}
}   // namespace f4m_1406098e0

// @f4 0x140609960
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ConstructItems<char const *>   bstarray.inl:1352
namespace f4m_140609970 {
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const char*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140609970
void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructItems<const char*>(
    unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    BSFixedString* next = static_cast<BSFixedString*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            BSFixedString_ctor_2(next, aP0);
    }
}
}   // namespace f4m_140609970

// @f4 0x140609a20
// Find<BGSCharacterMorph::Group *,ArrayEqualFunctor<BGSCharacterMorph::Group *,BGSCharacterMorph::Group *>,BSTArrayHeapAllocator,BGSCharacterMorph::Group *>   bstarrayalg.h:197
namespace f4m_140609a30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609a30

// @f4 0x140609a70
// Find<BGSCharacterMorph::Group *,ArrayEqualFunctor<BGSCharacterMorph::Group *,BGSCharacterMorph::Group const *>,BSTArrayHeapAllocator,BGSCharacterMorph::Group const *>   bstarrayalg.h:197
namespace f4m_140609a80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609a80

// @f4 0x140609ac0
// Find<BGSCharacterMorph::Group *,BSTArrayHeapAllocator,BGSCharacterMorph::Group *>   bstarrayalg.h:220
namespace f4m_140609ad0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609ad0

// @f4 0x140609b10
// Find<BGSCharacterMorph::Group *,BSTArrayHeapAllocator,BGSCharacterMorph::Group const *>   bstarrayalg.h:220
namespace f4m_140609b20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609b20

// @f4 0x140609b60
// Find<BGSHeadPart *,BSTArrayHeapAllocator,BGSHeadPart *>   bstarrayalg.h:220
namespace f4m_140609b70 {
struct SceneNode;

struct SceneNodeArray
{
    SceneNode** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_5(SceneNode* const& target) const;
};

uint32_t SceneNodeArray::Find_5(SceneNode* const& target) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == target)
            found = index;
    }
    return found;
}
}   // namespace f4m_140609b70

// @f4 0x140609bb0
// Find<BGSTextureSet *,ArrayEqualFunctor<BGSTextureSet *,BGSTextureSet *>,BSTArrayHeapAllocator,BGSTextureSet *>   bstarrayalg.h:197
namespace f4m_140609bc0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_6(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609bc0

// @f4 0x140609c00
// Find<BGSTextureSet *,BSTArrayHeapAllocator,BGSTextureSet *>   bstarrayalg.h:220
namespace f4m_140609c10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_7(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609c10

// @f4 0x140609c90
// Find<EquipSlotData,ArrayEqualFunctor<EquipSlotData,BGSEquipSlot *>,BSTArrayHeapAllocator,BGSEquipSlot *>   bstarrayalg.h:197
namespace f4m_140609ca0 {
// The equipment-slot array of a TESRace.  src: PDB 1.10.155
struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Find<EquipSlotData, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const*>,
//      BSTArrayHeapAllocator, BGSEquipSlot const*>  src: PDB 1.10.155
uint32_t Find_8(
    const EquipSlotArray* arArray,
    void* const* arValue,
    uint32_t aiStartIndex)
{
    uint32_t iSize = arArray->size;
    uint32_t result = 0xFFFFFFFFu;
    if (aiStartIndex < iSize)
    {
        do
        {
            if (result != 0xFFFFFFFFu)
                break;
            if (*(void**)((const char*)arArray->data + (uint64_t)aiStartIndex * 16) == *arValue)
                result = aiStartIndex;
            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace f4m_140609ca0

// @f4 0x140609ce0
// Find<EquipSlotData,BSTArrayHeapAllocator,BGSEquipSlot *>   bstarrayalg.h:220
namespace f4m_140609cf0 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_9(SearchArray* array, SearchValue* target)
{
    int found = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i].value == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140609cf0

// @f4 0x140609da0
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::ForEach<<lambda_4936ae545f1ec5573e3431b7a815821d> >   bstarray.h:700
namespace f4m_140609db0 {
namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry
        {
        public:
            uint64_t unknown00, unknown08, unknown10;
            uint32_t unknown18;
            uint16_t usID;
        };
    };
}

typedef BGSCharacterTint::Template::Entry Element;
enum ForEachResult { kStop, kContinue };

struct FindByIDVisitor
{
    const uint16_t& id;
    Element*& found;

    ForEachResult operator()(Element* apElement) const
    {
        if (apElement->usID == id)
            found = apElement;
        return found ? kStop : kContinue;
    }
};

struct ForwardingFunctor
{
    ForEachResult& result;
    const FindByIDVisitor& visitor;

    ForEachResult operator()(Element* const& apElement) const
    {
        result = visitor(apElement);
        return result;
    }
};

class TintTemplateEntryArray
{
public:
    class iterator
    {
    public:
        iterator(Element** apEntry) : entry(apEntry) {}
        Element*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        Element** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_4(const ForwardingFunctor& functor) const;

    Element** data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x140609db0 (BSTArray<BGSCharacterTint::Template::Entry*>::ForEach<lambda>; placeholder name)
ForEachResult TintTemplateEntryArray::BSTArray_ForEach_4(const ForwardingFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140609db0

// @f4 0x140609e20
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_51f05ed01b1cd20cba0b985521da50b2> >   bstarray.h:700
namespace f4m_140609e30 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

namespace BGSCharacterMorph
{
struct Preset
{
    BSFixedString kName;
    BSFixedString kMorphName;
    void* pTextureSet;
    uint8_t uiFlags;
    uint32_t uiID;
};

struct Group
{
    BSFixedString kName;
    BSTArray<Preset> kPresets;
};
}

// Finds the preset with the requested ID in a morph group.
struct FindPresetByIDFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Preset>::const_iterator it = apGroup->kPresets.begin(), last = apGroup->kPresets.end(); it != last; ++it)
        {
            if ((*it).uiID == auiID)
            {
                rpPreset = &*it;
                break;
            }
        }
        return rpPreset == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    const uint32_t& auiID;
    BGSCharacterMorph::Preset*& rpPreset;
};

class GroupArray : public BSTArray<BGSCharacterMorph::Group*>
{
public:
    BSContainer::ForEachResult BSTArray_ForEach_5(const FindPresetByIDFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140609e30
BSContainer::ForEachResult GroupArray::BSTArray_ForEach_5(const FindPresetByIDFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), last = end(); it != last; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140609e30

// @f4 0x140609ec0
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_5363602d4628a4ef0aa1d3fa8bbf8fe7> >   bstarray.h:700
namespace f4m_140609ed0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}

        T& operator*() const { return *pElement; }
        T* operator->() const { return pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)this->data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class BGSCharacterMorph
{
public:
    struct Morph
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t uiID;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Morph, BSTArrayHeapAllocator> MorphArray;
    };
};

// Finds the morph group that holds the morph with a given ID.
struct FindMorphGroupFunctor_140609ed0
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Morph, BSTArrayHeapAllocator>::iterator it = apGroup->MorphArray.begin(), itEnd = apGroup->MorphArray.end(); it != itEnd; ++it)
        {
            if (it->uiID == *pMorphID)
            {
                *ppFoundGroup = apGroup;
                break;
            }
        }
        return (BSContainer::ForEachResult)(*ppFoundGroup == 0);
    }

    const uint32_t* pMorphID;
    BGSCharacterMorph::Group** ppFoundGroup;
};

// src: PC_PDB_2019 0x140609ff0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::ForEach<FindMorphGroupFunctor_140609ed0>(const FindMorphGroupFunctor_140609ed0& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140609ed0

// @f4 0x140609fe0
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_a449e39ff5bbaf02bf547ffde4aabf4a> >   bstarray.h:700
namespace f4m_140609ff0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}

        T& operator*() const { return *pElement; }
        T* operator->() const { return pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)this->data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class BGSCharacterMorph
{
public:
    struct Morph
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t uiID;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Morph, BSTArrayHeapAllocator> MorphArray;
    };
};

// Finds the morph group that holds the morph with a given ID.
struct FindMorphGroupFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Morph, BSTArrayHeapAllocator>::iterator it = apGroup->MorphArray.begin(), itEnd = apGroup->MorphArray.end(); it != itEnd; ++it)
        {
            if (it->uiID == *pMorphID)
            {
                *ppFoundGroup = apGroup;
                break;
            }
        }
        return (BSContainer::ForEachResult)(*ppFoundGroup == 0);
    }

    const uint32_t* pMorphID;
    BGSCharacterMorph::Group** ppFoundGroup;
};

// src: PC_PDB_2019 0x140609ff0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::ForEach<FindMorphGroupFunctor>(const FindMorphGroupFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140609ff0

// @f4 0x14060a090
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_d338042db94dd5e8591e09e2d1f78db0> >   bstarray.h:712
namespace f4m_14060a0a0 {
struct CharacterTintEntry14060a0a0
{
    uint8_t unknown00[0x1c];
    uint16_t key;
};

struct CharacterTintGroup14060a0a0
{
    uint8_t unknown00[0x10];
    uint64_t entries;
    uint8_t unknown18[0x8];
    uint32_t entryCount;
};

struct CharacterTintGroupArray14060a0a0
{
    uint64_t entries;
    uint8_t unknown08[0x8];
    uint32_t entryCount;
};

struct CharacterTintQuery14060a0a0
{
    const uint16_t* key;
    CharacterTintEntry14060a0a0** found;
};

struct CharacterTintFunctor14060a0a0
{
    uint32_t* keepGoing;
    CharacterTintQuery14060a0a0* query;
};

struct CharacterTintGroupIterator14060a0a0
{
    CharacterTintGroup14060a0a0** current;
    CharacterTintGroupIterator14060a0a0(CharacterTintGroup14060a0a0** at) : current(at) {}
    bool operator!=(const CharacterTintGroupIterator14060a0a0& other) const { return current != other.current; }
    void operator++() { ++current; }
    CharacterTintGroup14060a0a0* operator*() const { return *current; }
};

struct CharacterTintEntryIterator14060a0a0
{
    CharacterTintEntry14060a0a0** current;
    CharacterTintEntryIterator14060a0a0(CharacterTintEntry14060a0a0** at) : current(at) {}
    bool operator!=(const CharacterTintEntryIterator14060a0a0& other) const { return current != other.current; }
    void operator++() { ++current; }
    CharacterTintEntry14060a0a0* operator*() const { return *current; }
};

// src: PC_PDB_2019 0x14060a0a0
uint32_t BSTArray_ForEach(CharacterTintGroupArray14060a0a0* groups, CharacterTintFunctor14060a0a0* functor)
{
    CharacterTintGroupIterator14060a0a0 it = CharacterTintGroupIterator14060a0a0(groups->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintGroup14060a0a0**>(groups->entries));
    CharacterTintGroupIterator14060a0a0 end = CharacterTintGroupIterator14060a0a0(groups->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintGroup14060a0a0**>(groups->entries) + groups->entryCount);
    if (it != end) {
        uint32_t result;
        do {
            CharacterTintGroup14060a0a0* group = *it;
            uint32_t* keepGoing = functor->keepGoing;
            CharacterTintQuery14060a0a0* query = functor->query;
            CharacterTintEntryIterator14060a0a0 entryIt = CharacterTintEntryIterator14060a0a0(group->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintEntry14060a0a0**>(group->entries));
            CharacterTintEntryIterator14060a0a0 entryEnd = CharacterTintEntryIterator14060a0a0(group->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintEntry14060a0a0**>(group->entries) + group->entryCount);
            for (; entryIt != entryEnd; ++entryIt) {
                CharacterTintEntry14060a0a0* entry = *entryIt;
                if (entry->key == *query->key)
                    *query->found = entry;
                *keepGoing = *query->found == 0;
                if (*keepGoing != 1)
                    break;
            }
            result = *functor->keepGoing;
            if (result != 1)
                break;
            ++it;
        } while (it != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_14060a0a0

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

// @f4 0x14060a270
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_e12c3a214ae48ce8625e359578f0fb9c> >   bstarray.h:712
namespace f4m_14060a280 {
struct VisitorNode;
struct VisitContext
{
    void* firstArgument;
    void* secondArgument;
};

struct VisitorNodes
{
    VisitorNode** entries;
    uint64_t allocationState;
    uint32_t count;

    VisitorNode** GetIterator(uint32_t index, uint32_t entryCount) const
    {
        VisitorNode** result = 0;
        if (entryCount)
            result = entries + index;
        return result;
    }
};

int32_t BGSEquipSlot_ForEachBaseSlot(VisitorNode* node, void* firstArgument, void* secondArgument);

int32_t BSTArray_ForEach_8(const VisitorNodes* nodes, const VisitContext* context)
{
    uint32_t count = nodes->count;
    VisitorNode** current = nodes->GetIterator(0, count);
    VisitorNode** end = nodes->GetIterator(count, count);
    int32_t result = 1;
    for (; current != end; ++current)
    {
        int32_t status = BGSEquipSlot_ForEachBaseSlot(*current, context->firstArgument, context->secondArgument);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14060a280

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

// @f4 0x14060a3f0
// BGSEquipSlot::ForEachBaseSlot<<lambda_51077e0a8d7ac1c901e4304088cea0e4>,<lambda_c06472bfda283ef14ae5e743a25c0dc8> >   bgsequipslot.h:126
namespace f4m_14060a400 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14060a400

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

// @f4 0x14060a7a0
// TESRace::ForEachTintGroupEntry<<lambda_19096be81d9fd67d04d78c0be5ee66dd> >   tesrace.h:909
namespace f4m_14060a7b0 {
struct TintContext {
    uint32_t* buffer;
    uint64_t value;
};

extern uint64_t BSTArray_ForEach(uint64_t, TintContext*);

uint64_t TESRace_ForEachTintGroupEntry(int64_t argument1, uint64_t argument2, int argument3)
{
    uint32_t buffer;
    TintContext context;

    context.value = argument2;
    context.buffer = &buffer;

    int64_t* group = *(int64_t**)(argument1 + 0x698 + (int64_t)argument3 * 8);
    if (!group || !*group)
        return 1;

    return BSTArray_ForEach((uint64_t)*group, &context);
}
}   // namespace f4m_14060a7b0

// @f4 0x14060a7f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:342
namespace f4m_14060a800 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14060a800

// @f4 0x14060a860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:342
namespace f4m_14060a870 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14060a870

// @f4 0x14060a8d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_14060a8e0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14060a8e0

// @f4 0x14060a960
// TESFile::GetChunkDataStructStream<RACE_DATA>   tesfile.h:638
namespace f4m_14060a970 {
// A scratch-heap buffer with a write cursor.
struct ScrapBuffer14060a970 {
    void* data;
    uint32_t size;
    void* cursor;
    uint16_t count;
};

struct Object14060a970 {
    uint8_t unk000[0x2b0];
    uint16_t count;
    uint8_t unk2B2[0x6];
    uint32_t bufferSize;
};

struct Output14060a970;

void BSStreamer_ScrapAllocator_Allocate(ScrapBuffer14060a970* buffer);
void BSStreamer_ScrapAllocator_Free(ScrapBuffer14060a970* buffer);
bool TESFile_GetChunkData(Object14060a970* object, void* data, uint32_t size);
void RACE_DATA_LoadFrom(Output14060a970* output, ScrapBuffer14060a970* buffer);

// Writes the object into a scratch buffer and, if that worked, hands the buffer to the output.
bool TESFile_GetChunkDataStructStream(Object14060a970* object, Output14060a970* output)
{
    ScrapBuffer14060a970 buffer;
    buffer.size = object->bufferSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.cursor = buffer.data;
    buffer.count = object->count;
    bool written = TESFile_GetChunkData(object, buffer.data, buffer.size);
    if (written)
        RACE_DATA_LoadFrom(output, &buffer);
    BSStreamer_ScrapAllocator_Free(&buffer);
    return written;
}
}   // namespace f4m_14060a970

// @f4 0x14060aa70
// TESForm::InitItemTT<BGSDebris,TESForm::DefaultFormIDResolver<BGSDebris> >   tesform.h:1165
namespace f4m_14060aa80 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSDebris : public TESForm
{
public:
    virtual ~BGSDebris();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(BGSDebris** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSDebris*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14060aa80

// @f4 0x14060aaf0
// TESForm::InitItemTT<BGSMovementType,TESForm::DefaultFormIDResolver<BGSMovementType> >   tesform.h:1165
namespace f4m_14060ab00 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSMovementType : public TESForm
{
public:
    virtual ~BGSMovementType();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_2(BGSMovementType** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSMovementType*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14060ab00

// @f4 0x14060ab70
// TESForm::InitItemTT<TESRace,TESForm::DefaultFormIDResolver<TESRace> >   tesform.h:1165
namespace f4m_14060ab80 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESRace : public TESForm
{
public:
    virtual ~TESRace();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_3(TESRace** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<TESRace*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14060ab80

// @f4 0x14060abf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:962
namespace f4m_14060ac00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14060ac00

// @f4 0x14060acb0
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_14060acc0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14060acc0

// @f4 0x14060ad70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:962
namespace f4m_14060ad80 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_3(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14060ad80

// @f4 0x14060ae30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:962
namespace f4m_14060ae40 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_4(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14060ae40

// @f4 0x14060aef0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_14060af00 {
// One slot in the tracked-handle array.  The link field keeps the owner of the
// handle alive until the slot is released.  // src: reasoned name from the handle-release pattern
struct TrackedHandleSlot {
    void* handle;          // +0x00
    uint64_t reserved;     // +0x08
    void* link;            // +0x10
};

// Owner of the tracked-handle array.  // src: reasoned name from the field layout
struct TrackedHandleList {
    uint32_t unused0;      // +0x00
    uint32_t count;        // +0x04
    uint32_t mark8;        // +0x08
    uint32_t markC;        // +0x0c
    uint64_t unused10;     // +0x10
    uint64_t unused18;     // +0x18
    TrackedHandleSlot* slots; // +0x20
};

extern "C" {
void BSFixedString_dtor(TrackedHandleSlot* slot);
void MemoryManager_Deallocate(void* manager, void* list, int flags);
void MemoryManager_UpdateInitState(void* manager, void* state);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

// Releases every live slot, optionally tearing the array down entirely.
// src: reasoned name from the slot-release and teardown behaviour
void BSTScatterTableBase_KillTable_5(TrackedHandleList* self, void (*releaseSlot)(TrackedHandleSlot*, void*), bool tearDown)
{
    TrackedHandleSlot* slot = self->slots;
    if (slot) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (slot->link) {
                releaseSlot(slot, &slot->reserved);
                slot->link = nullptr;
                BSFixedString_dtor(slot);
            }
            ++slot;
        }
        if (tearDown) {
            TrackedHandleSlot* const slots = self->slots;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, slots, 0);
            self->count = 0;
            self->slots = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t finalCount = self->count;
    self->mark8 = finalCount;
    self->markC = finalCount;
}
}   // namespace f4m_14060af00

// @f4 0x14060afb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:962
namespace f4m_14060afc0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14060afc0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Node_14060afc0 {
    uint64_t unk00;
    void* ptr08;
    void* ptr10;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_6(Cls_14060afc0* self, uint32_t unused, uint8_t flag)
{
    Node_14060afc0* node = static_cast<Node_14060afc0*>(self->data);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->ptr10 != nullptr) {
                    void* p = node->ptr08;
                    if (DAT_1438cce00 != 2U) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
                    node->ptr10 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node_14060afc0*>(reinterpret_cast<uint8_t*>(node) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* p = self->data;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
    return c;
}
}   // namespace f4m_14060afc0

// @f4 0x14060b0a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:962
namespace f4m_14060b0b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14060afc0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Node_14060afc0 {
    uint64_t unk00;
    void* ptr08;
    void* ptr10;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_7(Cls_14060afc0* self, uint32_t unused, uint8_t flag)
{
    Node_14060afc0* node = static_cast<Node_14060afc0*>(self->data);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->ptr10 != nullptr) {
                    void* p = node->ptr08;
                    if (DAT_1438cce00 != 2U) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
                    node->ptr10 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node_14060afc0*>(reinterpret_cast<uint8_t*>(node) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* p = self->data;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
    return c;
}
}   // namespace f4m_14060b0b0

// @f4 0x14060b190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:438
namespace f4m_14060b1a0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14060b1a0

// @f4 0x14060b300
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_14060b310 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14060b310

// @f4 0x14060b470
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:438
namespace f4m_14060b480 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14060b480
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14060b480* m_next;     // 10

	ScatterEntry_14060b480(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14060b480* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14060b480* a_entry, ScatterEntry_14060b480* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14060b480
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14060b480* m_eolPtr;   // 10

	ScatterEntry_14060b480* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry_14060b480* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14060b480* Find(ScatterEntry_14060b480* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14060b480* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_3(ScatterEntry_14060b480* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14060b480::BSTScatterTableKernel_SetAt_3(ScatterEntry_14060b480* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14060b480* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14060b480(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14060b480* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14060b480* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14060b480* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14060b480* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14060b480), entry, sizeof(ScatterEntry_14060b480));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14060b480

// @f4 0x14060b5e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:438
namespace f4m_14060b5f0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14060b5f0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14060b5f0* m_next;     // 10

	ScatterEntry_14060b5f0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14060b5f0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_14060b5f0* a_entry, ScatterEntry_14060b5f0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14060b5f0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14060b5f0* m_eolPtr;   // 10

	ScatterEntry_14060b5f0* BSTScatterTableKernel_GetNewEntry_4(ScatterEntry_14060b5f0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14060b5f0* Find(ScatterEntry_14060b5f0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14060b5f0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_4(ScatterEntry_14060b5f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14060b5f0::BSTScatterTableKernel_SetAt_4(ScatterEntry_14060b5f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14060b5f0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14060b5f0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14060b5f0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14060b5f0* freeEntry = BSTScatterTableKernel_GetNewEntry_4(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14060b5f0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14060b5f0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14060b5f0), entry, sizeof(ScatterEntry_14060b5f0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14060b5f0

// @f4 0x14060b750
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1058
namespace f4m_14060b760 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14060b760

// @f4 0x14060b7e0
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_14060b7f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14060b7f0

// @f4 0x14060b870
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1058
namespace f4m_14060b880 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_14060b880

// @f4 0x14060b900
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1058
namespace f4m_14060b910 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_14060b910

// @f4 0x14060b9a0
// BSScrapArray<BGSKeyword *>::BSScrapArray<BGSKeyword *>   bsscraparray.inl:35
namespace f4m_14060b9b0 {
class BGSKeyword;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSKeyword*>: a BSTArray<BGSKeyword*, BSScrapArrayAllocator>.
class BGSKeywordPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSKeywordPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSKeywordPtrScrapArray* BGSKeywordPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSKeyword*));
    return this;
}
}   // namespace f4m_14060b9b0

// @f4 0x14060ba10
// BSScrapArray<IKeywordFormBase const *>::BSScrapArray<IKeywordFormBase const *>   bsscraparray.inl:23
namespace f4m_14060ba20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14060ba20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14060ba20* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls14060ba20* Cls14060ba20::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14060ba20

// @f4 0x14060ba40
// BSScrapArray<InteractionUtils::InteractionCombatData>::BSScrapArray<InteractionUtils::InteractionCombatData>   bsscraparray.inl:23
namespace f4m_14060ba50 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14060ba50 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14060ba50* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14060ba50* Cls14060ba50::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14060ba50

// @f4 0x14060ba70
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060ba80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060ba80

// @f4 0x14060ba90
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::BSTArray<BGSColorForm *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060baa0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060baa0

// @f4 0x14060bab0
// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::BSTArray<BGSKeyword *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14060bac0 {
class ScrapHeap;

// src: PDB 1.10.155
struct BSTArrayAllocatorFunctor_BSScrapArrayAllocator
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, BSTArrayAllocatorFunctor_BSScrapArrayAllocator* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<BGSKeyword *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_BGSKeyword_BSScrapArrayAllocator
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::BSTArray<BGSKeyword *,BSScrapArrayAllocator>  // src: PDB 1.10.155
BSTArray_BGSKeyword_BSScrapArrayAllocator* BSTArray_ctor_3(BSTArray_BGSKeyword_BSScrapArrayAllocator* this_, unsigned int aiReserveSize)
{
    this_->allocator.heap = nullptr;
    this_->allocator.data = nullptr;
    this_->allocator.capacity = 0;
    BSTArrayBase_ctor(&this_->base);
    BSTArrayAllocatorFunctor_BSScrapArrayAllocator arFunctor;
    arFunctor.__vftable = (const void*)DAT_142c49db8;
    arFunctor.pAllocator = &this_->allocator;
    BSTArrayBase_InitialReserve(&this_->base, &arFunctor, aiReserveSize, 8);
    return this_;
}
}   // namespace f4m_14060bac0

// @f4 0x14060bb20
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bb30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bb30

// @f4 0x14060bb40
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bb50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bb50

// @f4 0x14060bb60
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bb70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bb70

// @f4 0x14060bb80
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::BSTArray<TESNPC *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bb90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bb90

// @f4 0x14060bba0
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14060bbb0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14060bbb0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14060bbb0* BSTArray_ctor_8();
};

extern void BSTArrayBase_ctor(void*);

Cls14060bbb0* Cls14060bbb0::BSTArray_ctor_8()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14060bbb0

// @f4 0x14060bbd0
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bbe0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bbe0

// @f4 0x14060bbf0
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::BSTArray<EquipSlotData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bc00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bc00

// @f4 0x14060bc10
// BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14060bc20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14060bc20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14060bc20* BSTArray_ctor_11();
};

extern void BSTArrayBase_ctor(void*);

Cls14060bc20* Cls14060bc20::BSTArray_ctor_11()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14060bc20

// @f4 0x14060bc40
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bc50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bc50

// @f4 0x14060bc60
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14060bc70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_13(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060bc70

// @f4 0x14060c040
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>   bstscattertable.h:1611
namespace f4m_14060c050 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14060c050

// @f4 0x14060c070
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSCharacterMorph::BoneBaseScales *>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSCharacterMorph::BoneBaseScales *>   bstscattertable.h:1611
namespace f4m_14060c080 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14060c080

// @f4 0x14060c0e0
// BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatter   bstscattertable.h:70
namespace f4m_14060c0f0 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14060c0f0

// @f4 0x14060c120
// BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_14060c130 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14060c130

// @f4 0x14060c260
// ConcreteFormFactory<TESRace,17>::ConcreteFormFactory<TESRace,17>   tesform.h:206
namespace f4m_14060c270 {
class TESForm;
class TESRace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRace, 17>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(17, this);
}
}   // namespace f4m_14060c270

// @f4 0x14060c310
// BShkbHkxDB::DBTraits::ArgsType::ArgsType   bshkbhkxdb.h:143
namespace f4m_14060c320 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t DBTraits_ArgsType_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    BSFixedString_ctor_3((arg1 + 8), arg3);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint8_t*>(value3) = 0;
    return arg1;
}
}   // namespace f4m_14060c320

// @f4 0x14060c340
// BGSBehaviorGraphModel::BGSBehaviorGraphModel
namespace f4m_14060c350 {
extern char DAT_142cbc038;

struct VtableObject {
    void* vtable;
};

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BGSBehaviorGraphModel_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &DAT_142cbc038;
    return object;
}
}   // namespace f4m_14060c350

// @f4 0x14060c370
// BGSTextureModel::BGSTextureModel
namespace f4m_14060c380 {
extern char DAT_142cbbfd8;

struct VtableObject {
    void* vtable;
};

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BGSTextureModel_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &DAT_142cbbfd8;
    return object;
}
}   // namespace f4m_14060c380

// @f4 0x14060c410
// EquipSlotData::EquipSlotData   tesrace.h:349
namespace f4m_14060c420 {
void BSFixedString_ctor_3(void*, void*);

void* EquipSlotData_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_3(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14060c420

// @f4 0x14060c440
// TESRace::FaceRelatedData::FaceRelatedData   tesrace.h:1134
namespace f4m_14060c450 {
struct Object;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	float f50;
	float f54;
	float f58;
	char pad5c[0x4];
	Member60_Object k60;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void BSFixedString_ctor(void*, float);

Object* TESRace_FaceRelatedData_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->f50 = NiPoint3_ZERO;
	float v0 = DAT_145c08da4;
	apThis->f54 = v0;
	float v1 = DAT_145c08da8;
	apThis->f58 = v1;
	BSFixedString_ctor(&apThis->k60, v0);
	return apThis;
}
}   // namespace f4m_14060c450

// @f4 0x14060c4b0
// BGSCharacterMorph::FacialBoneRegion::FacialBoneRegion   bgscharactermorph.h:186
namespace f4m_14060c4c0 {
// The transform the regions default to and the empty scatter-table sentinel, as the executable names them.
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_14371607c[];

// The engine constructors this one calls, by the placeholders the symbol map resolves.
extern "C" void BGSLocalizedString_ctor(void* string);                       // BGSLocalizedString::BGSLocalizedString
extern "C" void BSFixedString_ctor(void* string);                       // BSFixedString::BSFixedString
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase

namespace BGSCharacterTint {
    // BGSCharacterTint::EntrySlot
    enum EntrySlot {
        kEntrySlot_Invalid = 0x1a
    };
}

namespace BGSHeadPart {
    // BGSHeadPart::HeadPartType
    enum HeadPartType {
        kHeadPartType_Invalid = 0xa
    };
}

// The engine's interned string handle (PC_PDB_2019: 8 bytes).
class BSFixedString {
public:
    BSFixedString()
    {
        BSFixedString_ctor(this);
    }

    void* pData;              // 0x0
};

// A localized string: an interned string handle, set up by the engine's own constructor.
class BGSLocalizedString {
public:
    BGSLocalizedString()
    {
        BGSLocalizedString_ctor(this);
    }

    void* pData;              // 0x0
};

namespace BGSCharacterMorph {

// A bone region's default transform: three rows of the region's default axes and its scale.
class Transform {
public:
    Transform()
    {
        fRotation[0] = NiPoint3_ZERO;
        fRotation[1] = DAT_145c08da4;
        fRotation[2] = DAT_145c08da8;
        fRotation[3] = NiPoint3_ZERO;
        fRotation[4] = DAT_145c08da4;
        fRotation[5] = DAT_145c08da8;
        fRotation[6] = NiPoint3_ZERO;
        fRotation[7] = DAT_145c08da4;
        fRotation[8] = DAT_145c08da8;
    }

    float fRotation[9];       // 0x00
    float fScale;             // 0x24
};

// A bone's morph range table in the state a fresh region starts in: no entries, no free slots, no
// sentinel chain, and the engine's empty sentinel entry.
class BoneMinMaxMap {
public:
    BoneMinMaxMap()
        : pEmpty(DAT_14371607c)
        , uiCapacity(0)
        , uiScatterHash(0)
        , uiFreeCount(0)
        , pSentinel(0)
    {
    }

    void* pEntries;           // 0x00
    uint32_t uiSize;          // 0x08
    uint32_t uiCapacity;      // 0x0c
    uint32_t uiScatterHash;   // 0x10
    uint32_t uiFreeCount;     // 0x14
    const void* pEmpty;       // 0x18
    void* pTable;             // 0x20
    void* pSentinel;          // 0x28
};

// BSTArray<unsigned int, BSTArrayHeapAllocator>: an empty heap block and an empty element count.
class MorphSlidersArray {
public:
    MorphSlidersArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

// A bone region of the character morph system: the transform its bones default to, its two names, the
// tint slot and head part it is attached to, its bone ranges, the morph sliders it drives and its ID.
class FacialBoneRegion {
public:
    FacialBoneRegion(unsigned int auiID);

    Transform DefaultTransform;                          // 0x00
    BGSLocalizedString Name;                             // 0x28
    BSFixedString cAssociatedMorphGroupName;             // 0x30
    BGSCharacterTint::EntrySlot AssociatedTintSlot;      // 0x38
    BGSHeadPart::HeadPartType eAssociatedHeadPartType;   // 0x3c
    BoneMinMaxMap BoneMinMaxMap;                         // 0x40
    MorphSlidersArray AssociatedMorphSlidersA;           // 0x70
    const uint32_t uiID;                                 // 0x88
};

// src: PC_PDB_2019 0x14060c4c0
FacialBoneRegion::FacialBoneRegion(unsigned int auiID)
    : AssociatedTintSlot(BGSCharacterTint::kEntrySlot_Invalid)
    , eAssociatedHeadPartType(BGSHeadPart::kHeadPartType_Invalid)
    , uiID(auiID)
{
}

}
}   // namespace f4m_14060c4c0

// @f4 0x14060c5a0
// BGSCharacterMorph::Group::Group   bgscharactermorph.h:107
namespace f4m_14060c5b0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14060c5b0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_14060c5b0() throw() {}
};

struct BSFixedString_14060c5b0
{
    const char* data;
};
void BSFixedString_ctor(BSFixedString_14060c5b0* self) throw();

struct FixedStringDefault_14060c5b0 : BSFixedString_14060c5b0
{
    FixedStringDefault_14060c5b0() throw() { BSFixedString_ctor(this); }
};

struct Record_14060c5b0
{
    Record_14060c5b0() throw();

    FixedStringDefault_14060c5b0 name;      // 0x00
    BSTArray_14060c5b0<void*> first;        // 0x08
    BSTArray_14060c5b0<void*> second;       // 0x20
    uint16_t id;                            // 0x38
};

Record_14060c5b0::Record_14060c5b0() throw()
{
    id = 0xffff;
}
}   // namespace f4m_14060c5b0

// @f4 0x14060c5f0
// BGSCharacterTint::Template::Groups::Groups   bgscharactertint.h:189
namespace f4m_14060c600 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* Template_Groups_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14060c600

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

// @f4 0x14060c780
// TESRace::MOVEMENT_SPEED_OVERRIDE::MOVEMENT_SPEED_OVERRIDE   tesrace.h:1074
namespace f4m_14060c790 {
extern "C" void* memset_f(void* dest, int value, size_t count);

struct Cls_14060c790 {
    uint64_t unk00;
    uint8_t unk08[0x70];
};

extern "C" Cls_14060c790* TESRace_MOVEMENT_SPEED_OVERRIDE_ctor(Cls_14060c790* self)
{
    self->unk00 = 0;
    uint32_t* p = reinterpret_cast<uint32_t*>(self->unk08);
    for (int i = 0; i < 0x1C; ++i) {
        p[i] = 0;
    }
    memset_f(self->unk08, 0, 0x70);
    return self;
}
}   // namespace f4m_14060c790

// @f4 0x14060c810
// BGSCharacterMorph::Preset::Preset
namespace f4m_14060c820 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct Cls_14060c820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

extern "C" Cls_14060c820* BGSCharacterMorph_Preset_ctor(Cls_14060c820* self, Cls_14060c820* other)
{
    BSFixedStringCS_ctor(self, other);
    BSFixedString_ctor_3(&self->unk08, &other->unk08);
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    return self;
}
}   // namespace f4m_14060c820

// @f4 0x14060c860
// BGSCharacterMorph::Preset::Preset   bgscharactermorph.h:62
namespace f4m_14060c870 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x3];
	unsigned int u1c;
};

void BGSLocalizedString_ctor();
void BSFixedString_ctor(void*);

Object* BGSCharacterMorph_Preset_ctor_2(Object* apThis, unsigned int auiArg1)
{
	BGSLocalizedString_ctor();
	BSFixedString_ctor(&apThis->k8);
	apThis->u1c = (unsigned int)auiArg1;
	apThis->u10 = 0;
	apThis->u18 = 1;
	return apThis;
}
}   // namespace f4m_14060c870

// @f4 0x14060c8b0
// BGSCharacterMorph::Slider::Slider   bgscharactermorph.h:84
namespace f4m_14060c8c0 {
extern "C" void BSFixedString_ctor(void* self);

struct Cls_14060c8c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" Cls_14060c8c0* BGSCharacterMorph_Slider_ctor(Cls_14060c8c0* self, uint32_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int i = 1;
    do {
        BSFixedString_ctor(p);
        p += 8;
        --i;
    } while (i >= 0);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_14060c8c0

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

// @f4 0x14060c960
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060c970 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_14060c970

// @f4 0x14060c9a0
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::~BSTArray<BGSColorForm *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060c9b0 {
struct BGSColorForm;  // BGSColorForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSColorFormPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14060c9b0

// @f4 0x14060c9e0
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::~BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060c9f0 {
struct BGSTextureSet;  // BGSTextureSet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTextureSetPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14060c9f0

// @f4 0x14060ca20
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060ca30 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterMorph_FacialBoneRegionPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14060ca30

// @f4 0x14060ca60
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::~BSTArray<TESNPC *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060ca70 {
struct TESNPC;  // TESNPC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESNPCPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14060ca70

// @f4 0x14060caa0
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060cab0 {
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The array's heap block, ended by the engine's destructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    ~HeapBlock() throw() { BSTArrayHeapAllocator_dtor(this); }
};

// The array's element count, ended by the engine's destructor for it.
struct ElementCount : BSTArrayBase {
    ~ElementCount() throw() { BSTArrayBase_dtor(this); }
};

struct ItemPart;
void AnimationStanceNodeLocationData_dtor(ItemPart* part) throw();

// The part of an element that needs ending; 36 bytes.
struct ItemPart {
    ~ItemPart() throw() { AnimationStanceNodeLocationData_dtor(this); }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
};

// A 40-byte element: a number and the part after it.
struct Item {
    uint32_t unk00;
    ItemPart part;
};

// An array of the elements, laid out as the engine's dynamic array.
struct ItemArray : HeapBlock, ElementCount {
    ~ItemArray() throw();

    // Ends a run of elements.
    static void Destroy(Item* items, uint32_t count) throw()
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Item();
        }
    }
};

// Ends the elements and frees the storage, then ends the count and the heap block.
ItemArray::~ItemArray() throw()
{
    if (data) {
        Destroy(static_cast<Item*>(data), size);
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14060cab0

// @f4 0x14060cb10
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::~BSTArray<EquipSlotData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060cb20 {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// An element of the array; its fields are not identified yet.
struct EquipSlotData
{
    uint64_t unk00;
    BSFixedString unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14060cb20
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<EquipSlotData, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_14060cb20

// @f4 0x14060cb80
// BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::~BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14060cb90 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct _14060cb90_Elem {
    uint8_t pad0[0x18];
    void* name;
    uint8_t tail[0x8];
};

struct _14060cb90_Arr {
    uint64_t pad0;
    _14060cb90_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14060cb90_Arr::Clear() {
    _14060cb90_Elem* p = data;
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
}   // namespace f4m_14060cb90

// @f4 0x14060cbe0
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::~BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060cbf0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor_6(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_14060cbf0

// @f4 0x14060cc20
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14060cc30 {
void BSFixedString_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_7(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14060cc30

// @f4 0x14060ce10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1024
namespace f4m_14060ce20 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14060ce20

// @f4 0x14060ced0
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1024
namespace f4m_14060cee0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14060cee0

// @f4 0x14060cf90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1024
namespace f4m_14060cfa0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_3(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14060cfa0

// @f4 0x14060d060
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1024
namespace f4m_14060d070 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_4(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14060d070

// @f4 0x14060d130
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:1024
namespace f4m_14060d140 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_5(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_5(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14060d140

// @f4 0x14060d350
// ConcreteFormFactory<TESRace,17>::~ConcreteFormFactory<TESRace,17>   tesform.h:207
namespace f4m_14060d360 {
class TESForm;
class TESRace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(17);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14060d360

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

// @f4 0x14060d480
// BGSCharacterMorph::Preset::~Preset
namespace f4m_14060d490 {
struct FixedString14060d490 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString14060d490* string);
// Destructor of the member at +8.
void BSFixedString_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry14060d490 {
    FixedString14060d490 name;  // 00
    char data[8];               // 08

    void BGSCharacterMorph_Preset_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry14060d490::BGSCharacterMorph_Preset_dtor()
{
    BSFixedString_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace f4m_14060d490

// @f4 0x14060d680
// TESForm::DefaultFormIDResolver<BGSDebris>::operator()   tesform.h:1147
namespace f4m_14060d690 {
// src: RTTI
class BGSDebris : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSDebris.
BGSDebris* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSDebris*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14060d690

// @f4 0x14060d6b0
// TESForm::DefaultFormIDResolver<BGSMovementType>::operator()   tesform.h:1147
namespace f4m_14060d6c0 {
// src: RTTI
class BGSMovementType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMovementType.
BGSMovementType* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMovementType*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14060d6c0

// @f4 0x14060d6e0
// TESForm::DefaultFormIDResolver<TESRace>::operator()   tesform.h:1147
namespace f4m_14060d6f0 {
// src: RTTI
class TESRace : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESRace.
TESRace* TESForm_DefaultFormIDResolver_op_call_3(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14060d6f0

// @f4 0x14060d720
// BSContainer::HashMapDeleter<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::operator()   bsthashmaputils.h:36
namespace f4m_14060d730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_14060d730

// @f4 0x14060d770
// BSContainer::HashMapDeleter<BSFixedString,BGSCharacterMorph::BoneBaseScales *>::operator()   bsthashmaputils.h:36
namespace f4m_14060d780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_14060d780

// @f4 0x14060d840
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14060d850 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_2(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d850

// @f4 0x14060d8c0
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14060d8d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_3(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d8d0

// @f4 0x14060d940
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14060d950 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_4(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d950

// @f4 0x14060d9c0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14060d9d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_5(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d9d0

// @f4 0x14060da40
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14060da50 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_6(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060da50

// @f4 0x14060dac0
// BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14060dad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14060dad0

// @f4 0x14060db10
// BSTScatterTableEntry<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14060db20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060db20

// @f4 0x14060db60
// BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14060db70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14060db70

// @f4 0x14060dbc0
// BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14060dbd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14060dbd0

// @f4 0x14060dc20
// BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14060dc30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14060dc30

// @f4 0x14060dc80
// BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >::`scalar deleting destructor'
namespace f4m_14060dc90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member4
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4 k4;
};
void AnimationStanceNodeLocationData_dtor(void* apThis);

Object* BSTTuple_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	AnimationStanceNodeLocationData_dtor(&apThis->k4);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14060dc90

// @f4 0x14060dce0
// ConcreteFormFactory<TESRace,17>::`scalar deleting destructor'
namespace f4m_14060dcf0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cbc6b8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESRace; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESRace(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbc6b8;
    IFormFactory_UnregisterFormFactory(17);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14060dcf0

// @f4 0x14060dd50
// ConcreteObjectFormFactory<TESRace,17,50,5>::`scalar deleting destructor'
namespace f4m_14060dd60 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cbc6b8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESRace; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESRace(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbc6b8;
    IFormFactory_UnregisterFormFactory(17);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14060dd60

// @f4 0x14060ddc0
// BGSBehaviorGraphModel::`scalar deleting destructor'
namespace f4m_14060ddd0 {
class BGSBehaviorGraphModel;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void TESModel_dtor(BGSBehaviorGraphModel* model);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

class BGSBehaviorGraphModel
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    BGSBehaviorGraphModel* BGSBehaviorGraphModel_scalar_deleting_destructor(uint32_t deleteFlags);
};

BGSBehaviorGraphModel* BGSBehaviorGraphModel::BGSBehaviorGraphModel_scalar_deleting_destructor(uint32_t deleteFlags)
{
    TESModel_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_14060ddd0

// @f4 0x14060de20
// BGSTextureModel::`scalar deleting destructor'
namespace f4m_14060de30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTextureModel_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESModel_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060de30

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

// @f4 0x14060dee0
// EquipSlotData::`scalar deleting destructor'
namespace f4m_14060def0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EquipSlotData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14060def0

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

// @f4 0x14060dfa0
// BGSCharacterTint::Template::Groups::`scalar deleting destructor'
namespace f4m_14060dfb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct RecordArray;
void Template_Groups_dtor(RecordArray* array);

RecordArray* Template_Groups_scalar_deleting_destructor(RecordArray* array, uint32_t deleteFlags)
{
    Template_Groups_dtor(array);
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_14060dfb0

// @f4 0x14060e000
// InteractionUtils::InteractionCombatData::`scalar deleting destructor'
namespace f4m_14060e010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* InteractionUtils_InteractionCombatData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x18);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14060e010

// @f4 0x14060e060
// BGSCharacterMorph::Preset::`scalar deleting destructor'
namespace f4m_14060e070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* BGSCharacterMorph_Preset_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14060e070

// @f4 0x14060e0d0
// TESRace::`scalar deleting destructor'
namespace f4m_14060e0e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESRace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRace_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESRace_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060e0e0

// @f4 0x14060e130
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e140 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14060e140

// @f4 0x14060e190
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e1a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14060e1a0

// @f4 0x14060e1f0
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14060e200 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_7(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14060e200

// @f4 0x14060e250
// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_14060e260 {
// BSTArray<BGSKeyword *, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155

extern const unsigned char DAT_142c49db8[];

class ScrapHeap;        // src: PDB 1.10.155
struct BGSKeyword;      // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct ScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    BGSKeyword** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<BGSKeyword *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordScrapArray {
    ScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const void* __vftable;
    ScrapArrayAllocator* pAllocator;
};

int BSTArrayBase_AddUninitialized(BSTArrayBase* array, ScrapAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

uint32_t BSTArray_Add_8(KeywordScrapArray* self, BGSKeyword** amValue)
{
    ScrapAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &self->allocator;
    uint32_t uiAllocSize = self->allocator.uiAllocSize;
    uint32_t result = BSTArrayBase_AddUninitialized(&self->base, &functor, uiAllocSize, 8);
    BGSKeyword** dest = &self->allocator.pBuffer[result];
    if (dest != nullptr)
        *dest = *amValue;
    return result;
}
}   // namespace f4m_14060e260

// @f4 0x14060e2b0
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14060e2c0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray_14060e2c0
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_9(KeywordPointerArray_14060e2c0* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14060e2c0

// @f4 0x14060e310
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e320 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_10(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14060e320

// @f4 0x14060e370
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e380 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_11(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14060e380

// @f4 0x14060e3d0
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e3e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_12(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14060e3e0

// @f4 0x14060e430
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e440 {
// addr: 0x14060e440
// src: PC_PDB_2019 0x14060e440
// src: reasoned from disassembly and shared BSTArray RTTI

struct M14060e440 { void* pMoveType; float s[7][4]; };
struct A14060e440 : public BSTArrayHeapAllocator { BSTArrayBase base; };

uint32_t BSTArray_Add_13(A14060e440* arr, M14060e440 const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, arr->capacity, sizeof(M14060e440));
    if (index != 0xffffffff)
    {
        M14060e440* pEntry = (M14060e440*)arr->data + index;
        if (pEntry)
        {
            pEntry->pMoveType = aValue->pMoveType;
            float (*d)[4] = pEntry->s;
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    d[i][j] = aValue->s[i][j];
        }
    }
    return index;
}
}   // namespace f4m_14060e440

// @f4 0x14060e4e0
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14060e4f0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void BSFixedStringCS_ctor(void* pDst, const void* pSrc);
extern void BSFixedString_ctor_3(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Heap_14060e4f0 {
    void* m_o00;
    void* m_o08;
};

struct Elem_14060e4f0 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint64_t m_o10;
    uint8_t m_o18;
    uint8_t m_o19[3];
    uint32_t m_o1c;
};

struct Array_14060e4f0 {
    Elem_14060e4f0* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add_14(Array_14060e4f0* pThis, const Elem_14060e4f0* pItem) {
    BSTArrayAllocatorFunctor_Heap_14060e4f0 functor;
    functor.m_o00 = &DAT_142c4a948;
    functor.m_o08 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x20);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_14060e4f0* pElem = &pThis->m_o00[(uint64_t)idx];
        if (pElem) {
            BSFixedStringCS_ctor(&pElem->m_o00, &pItem->m_o00);
            BSFixedString_ctor_3(&pElem->m_o08, &pItem->m_o08);
            pElem->m_o10 = pItem->m_o10;
            pElem->m_o18 = pItem->m_o18;
            pElem->m_o1c = pItem->m_o1c;
        }
    }
    return idx;
}
}   // namespace f4m_14060e4f0

// @f4 0x14060e5a0
// BGSCharacterMorph::FacialBoneRegion::AddAssociatedMorphSlider   bgscharactermorph.h:210
namespace f4m_14060e5b0 {
struct Array_14060e5b0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct Owner_14060e5b0
{
    char pad00[0x70];
    Array_14060e5b0 values;     // 0x70

    void BGSCharacterMorph_FacialBoneRegion_AddAssociatedMorphSlider(uint32_t value);
};

void Owner_14060e5b0::BGSCharacterMorph_FacialBoneRegion_AddAssociatedMorphSlider(uint32_t value)
{
    Array_14060e5b0* array = &values;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        uint32_t* item = (uint32_t*)array->data + index;
        if (item)
            *item = value;
    }
}
}   // namespace f4m_14060e5b0

// @f4 0x14060e600
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e610 {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_Group*));
}
}   // namespace f4m_14060e610

// @f4 0x14060e640
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e650 {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSColorFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSColorForm*));
}
}   // namespace f4m_14060e650

// @f4 0x14060e680
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e690 {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTextureSetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTextureSet*));
}
}   // namespace f4m_14060e690

// @f4 0x14060e6c0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e6d0 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_FacialBoneRegionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_FacialBoneRegion*));
}
}   // namespace f4m_14060e6d0

// @f4 0x14060e700
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e710 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace f4m_14060e710

// @f4 0x14060e740
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e750 {
struct EquipSlotData;  // EquipSlotData

// BSTArray<EquipSlotData, BSTArrayHeapAllocator>
struct EquipSlotDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquipSlotDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EquipSlotData) */);
}
}   // namespace f4m_14060e750

// @f4 0x14060e780
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e790 {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRace_MOVEMENT_SPEED_OVERRIDEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 120  /* sizeof(TESRace::MOVEMENT_SPEED_OVERRIDE) */);
}
}   // namespace f4m_14060e790

// @f4 0x14060e7c0
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14060e7d0 {
struct BGSCharacterMorph_Preset;  // BGSCharacterMorph::Preset

// BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>
struct BGSCharacterMorph_PresetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_PresetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSCharacterMorph::Preset) */);
}
}   // namespace f4m_14060e7d0

// @f4 0x14060e800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14060e810 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e810

// @f4 0x14060e850
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14060e860 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e860

// @f4 0x14060e8a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14060e8b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e8b0

// @f4 0x14060e8f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14060e900 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14060e900

// @f4 0x14060e940
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060e950 {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterMorph_GroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e950

// @f4 0x14060e970
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060e980 {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSColorFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e980

// @f4 0x14060e9a0
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060e9b0 {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTextureSetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e9b0

// @f4 0x14060e9d0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060e9e0 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterMorph_FacialBoneRegionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060e9e0

// @f4 0x14060ea00
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060ea10 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESNPCPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060ea10

// @f4 0x14060ea30
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060ea40 {
extern "C" void AnimationStanceNodeLocationData_dtor(void* member);

struct _14060ea40_Elem {
    uint8_t pad00[0x4];
    uint8_t member[0x24];
    ~_14060ea40_Elem() { AnimationStanceNodeLocationData_dtor(member); }
};

struct _ElementArray_14060ea40 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14060ea40_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14060ea40_Elem();
            ++p;
        }
    }

    void ClearElements_14060ea40(bool dealloc);
};

// Destroys all array elements via AnimationStanceNodeLocationData_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14060ea40::ClearElements_14060ea40(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14060ea40_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060ea40

// @f4 0x14060eaa0
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060eab0 {
extern "C" void BSFixedString_dtor(void* member);

struct _14060eab0_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_14060eab0_Elem() { BSFixedString_dtor(member); }
};

struct _ElementArray_14060eab0 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14060eab0_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14060eab0_Elem();
            ++p;
        }
    }

    void ClearElements_14060eab0(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14060eab0::ClearElements_14060eab0(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14060eab0_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060eab0

// @f4 0x14060eb10
// BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060eb20 {
struct FixedString
{
    const char* text;
};

struct Entry
{
    uint64_t recordKey;
    void* record;
    uint64_t recordFlags;
    FixedString name;
    uint64_t recordState;
};

struct ScrapEntryArray
{
    void* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t countPadding;
    uint32_t count;

    void BSTArray_Clear(bool releaseStorage);
};

void BSFixedString_dtor(FixedString* name);
void BSScrapArrayAllocator_Deallocate(ScrapEntryArray* array);

void ScrapEntryArray::BSTArray_Clear(bool releaseStorage)
{
    Entry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
        {
            BSScrapArrayAllocator_Deallocate(this);
        }
        count = 0;
    }
}
}   // namespace f4m_14060eb20

// @f4 0x14060eb80
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060eb90 {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRace_MOVEMENT_SPEED_OVERRIDEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14060eb90

// @f4 0x14060ebb0
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14060ebc0 {
void BSFixedString_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_2(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_14060ebc0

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

// @f4 0x14060ede0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:209
namespace f4m_14060edf0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_3(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_3(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14060edf0

// @f4 0x14060ee30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:209
namespace f4m_14060ee40 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_2(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_3(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_14060ee40

// @f4 0x14060ee80
// ConcreteFormFactory<TESRace,17>::Create   tesform.h:210
namespace f4m_14060ee90 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

class TESForm;

// TESRace: a form class (0x6D8 bytes).
class TESRace {
public:
    // TESRace::TESRace  // src: modding community (Buffout 4 PDB)
    TESForm* TESRace_ctor();
};

// ConcreteFormFactory<TESRace, 17>: makes the forms of type 17.
class TESRaceFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESRace.
TESForm* TESRaceFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x6D8, 0, false);  // sizeof(TESRace)
    if (memory) {
        return static_cast<TESRace*>(memory)->TESRace_ctor();
    }
    return nullptr;
}
}   // namespace f4m_14060ee90

// @f4 0x14060eed0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14060eee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060eee0

// @f4 0x14060ef10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14060ef20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060ef20

// @f4 0x14060ef50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14060ef60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060ef60

// @f4 0x14060ef90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14060efa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14060efa0

// @f4 0x14060f070
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14060f080 {
class NiPoint3 {
public:
    float x, y, z;
};
template <class T> class AnimationStanceNodeLocationData {
public:
    T nodeLocationArray[3];
};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

extern void AnimationStanceNodeLocationData_dtor(AnimationStanceNodeLocationData<NiPoint3>* locations);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x14060f080
void BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        AnimationStanceNodeLocationData_dtor(&first[i].second);
}
}   // namespace f4m_14060f080

// @f4 0x14060f0c0
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14060f0d0 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString_14060f0d0 { void* key; BSFixedString value; };
struct KeyedStringArray_14060f0d0 { KeyedString_14060f0d0* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray_14060f0d0::DestroyRange(uint32_t index, uint32_t count) { KeyedString_14060f0d0* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~KeyedString_14060f0d0(); }
}   // namespace f4m_14060f0d0

// @f4 0x14060f100
// BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14060f110 {
class BSFixedString { const void* entry; };
namespace InteractionUtils {
    struct InteractionCombatData {
        unsigned char interactionData[24];
        BSFixedString name;
        unsigned char combatData[8];
    };
}

class ScrapHeap;
extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x14060f110
void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    InteractionUtils::InteractionCombatData* first = static_cast<InteractionUtils::InteractionCombatData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BSFixedString_dtor(&first[i].name);
    }
}
}   // namespace f4m_14060f110

// @f4 0x14060f160
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14060f170 {
class BSFixedString;
class BGSLocalizedString;
extern void BSFixedString_dtor(BSFixedString* morph) throw();
extern void BSFixedStringCS_dtor(BGSLocalizedString* name) throw();

class BGSLocalizedString {
    const void* entry;
public:
    ~BGSLocalizedString() { BSFixedStringCS_dtor(this); }
};
class BSFixedString {
    const void* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};
class BGSTextureSet;
class BGSCharacterMorph {
public:
    struct Preset {
        BGSLocalizedString name;
        BSFixedString morph;
        BGSTextureSet* textureSet;
        signed char flags;
        unsigned int id;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x14060f170
void BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSCharacterMorph::Preset Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_14060f170

// @f4 0x14060f240
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:301
namespace f4m_14060f250 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14060f250

// @f4 0x14060f2a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_14060f2b0 {
struct InternedName;

struct NameEntry
{
    const InternedName* key;
    void* value;
    NameEntry* next;
};

struct NameMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    NameEntry* chainEnd;

    NameEntry* BSTScatterTableKernel_GetAt_5(NameEntry* entries, uint32_t hash, const InternedName* const& key) const;
};

NameEntry* NameMap::BSTScatterTableKernel_GetAt_5(NameEntry* entries, uint32_t hash, const InternedName* const& key) const
{
    NameEntry* found = 0;
    if (entries)
    {
        NameEntry* entry = entries + (size_t(capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_14060f2b0

// @f4 0x14060f300
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:301
namespace f4m_14060f310 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_6(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14060f310

// @f4 0x14060f360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1133
namespace f4m_14060f370 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14060f370
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14060f370* next;
};

struct HashMap_14060f370
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14060f370* sentinel;
    uint64_t unk18;
    HashMapEntry_14060f370* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_14060f370* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_14060f370* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14060f370* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14060f370

// @f4 0x14060f3f0
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_14060f400 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14060f400
{
    uint64_t key;
    uint64_t value;
    HashEntry_14060f400* next;
};

struct HashMap_14060f400
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14060f400* sentinel;
    uint64_t unk18;
    HashEntry_14060f400* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_14060f400* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14060f400* found = nullptr;
    if (map->entries) {
        HashEntry_14060f400* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14060f400

// @f4 0x14060f490
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1133
namespace f4m_14060f4a0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14060f4a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_14060f4a0* next;
};

struct HashMap_14060f4a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14060f4a0* sentinel;
    uint64_t unk18;
    HashEntry_14060f4a0* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_14060f4a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14060f4a0* found = nullptr;
    if (map->entries) {
        HashEntry_14060f4a0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14060f4a0

// @f4 0x14060f590
// TESRace::GetFormEditorID   tesrace.h:1009
namespace f4m_14060f5a0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" uint8_t DAT_142c4bb83;

extern "C" void* TESRace_GetFormEditorID(void* self)
{
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x3A0;
    void* result = BSFixedString_QString(sub);
    if (result != nullptr) {
        return BSFixedString_QString(sub);
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_14060f5a0

// @f4 0x14060f5d0
// TESRace::GetFormEditorIDLength   tesrace.h:1007
namespace f4m_14060f5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x3a0];
    unsigned char m8; // +0x8
};

void BSFixedString_QLength(void*);

void TESRace_GetFormEditorIDLength(Object* apArg1)
{
    BSFixedString_QLength(&apArg1->m8);
}
}   // namespace f4m_14060f5e0

// @f4 0x14060f5e0
// ConcreteFormFactory<TESRace,17>::GetFormID   tesform.h:219
namespace f4m_14060f5f0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESRace;

const ENUM_FORM_ID kRACE = static_cast<ENUM_FORM_ID>(0x11);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESRace, kRACE>*)
{
    return kRACE;
}
}   // namespace f4m_14060f5f0

// @f4 0x14060f5f0
// ConcreteFormFactory<TESRace,17>::GetFormName   tesform.h:215
namespace f4m_14060f600 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14060f600

// @f4 0x14060f600
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_14060f610 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_14060f610

// @f4 0x14060f610
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_14060f620 {
struct FUN_14060f620_Entry
{
    uint8_t data[0x10];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_14060f620_Array
{
    FUN_14060f620_Entry* BSTArray_GetLast();

    FUN_14060f620_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

FUN_14060f620_Entry* FUN_14060f620_Array::BSTArray_GetLast()
{
    return &data[size - 1];
}
}   // namespace f4m_14060f620

// @f4 0x14060f620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:236
namespace f4m_14060f630 {
struct ScatterEntry
{
    uintptr_t key;
    uintptr_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry(ScatterEntry* entries)
{
    ScatterEntry* available = 0;
    const uint32_t freeSlots = freeCount;
    if (freeSlots)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (!candidate->next)
                available = candidate;
        } while (!available);
        freeCount = freeSlots - 1;
    }
    return available;
}
}   // namespace f4m_14060f630

// @f4 0x14060f680
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_14060f690 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14060f690

// @f4 0x14060f6e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:236
namespace f4m_14060f6f0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_3(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14060f6f0

// @f4 0x14060f740
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:236
namespace f4m_14060f750 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_4(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14060f750

// @f4 0x14060f7a0
// ConcreteObjectFormFactory<TESRace,17,50,5>::GetObjectCategory   tesform.h:235
namespace f4m_14060f7b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESRace;

const OBJECT_CATEGORY_TYPE kTESRaceObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESRace, static_cast<ENUM_FORM_ID>(0x11),
    static_cast<OBJECT_TYPE>(50), kTESRaceObjectCategory> TESRaceObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESRaceObjectFactory*)
{
    return kTESRaceObjectCategory;
}
}   // namespace f4m_14060f7b0

// @f4 0x14060f7b0
// ConcreteObjectFormFactory<TESRace,17,50,5>::GetObjectName   tesform.h:233
namespace f4m_14060f7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14060f7c0

// @f4 0x14060f7c0
// ConcreteObjectFormFactory<TESRace,17,50,5>::GetObjectType   tesform.h:234
namespace f4m_14060f7d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESRace;

const OBJECT_TYPE kTESRaceObjectType = static_cast<OBJECT_TYPE>(50);
typedef ConcreteObjectFormFactory<
    TESRace, static_cast<ENUM_FORM_ID>(0x11),
    kTESRaceObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESRaceObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESRaceObjectFactory*)
{
    return kTESRaceObjectType;
}
}   // namespace f4m_14060f7d0

// @f4 0x14060f7d0
// BGSBodyPart::GetOnCrippleDecalCount   bgsbodypart.h:195
namespace f4m_14060f7e0 {
// An object with a byte flag at offset 0x11E.
struct Object14060f7e0 {
    uint8_t unk000[0x11E];
    bool unk11E;

    bool BGSBodyPart_GetOnCrippleDecalCount();
};

// Returns the byte flag at 0x11E.
bool Object14060f7e0::BGSBodyPart_GetOnCrippleDecalCount()
{
    return unk11E;
}
}   // namespace f4m_14060f7e0

// @f4 0x14060f7e0
// BGSBodyPart::GetOnCrippleGenericDebrisCount   bgsbodypart.h:192
namespace f4m_14060f7f0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x11B.
uint8_t BGSBodyPart_GetOnCrippleGenericDebrisCount(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x11B);
}
}   // namespace f4m_14060f7f0

// @f4 0x14060f7f0
// BGSBodyPart::GetOnCrippleGenericDebrisScale   bgsbodypart.h:193
namespace f4m_14060f800 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xC8.
float BGSBodyPart_GetOnCrippleGenericDebrisScale(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xC8);
}
}   // namespace f4m_14060f800

// @f4 0x14060f800
// TESRace::GetPlayable   tesrace.h:487
namespace f4m_14060f810 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1A0By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[104]) & 0x1;
}
}   // namespace f4m_14060f810

// @f4 0x14060f810
// TESRace::GetTESModel   tesrace.h:448
namespace f4m_14060f820 {
// src: reasoned name. Selects an indexed entry or a fallback entry.
int BSFixedString_QLength(void* field);

struct Item
{
    uint8_t pad[8];
    uint32_t field8;
};

void* TESRace_GetTESModel(uint8_t* self, int32_t index, bool flag)
{
    int64_t n = index;
    if (flag)
        n += 6;
    else
        n += 4;
    Item* item = (Item*)(self + n * 48);
    if (!BSFixedString_QLength(&item->field8))
        return self + 0xc0;
    return item;
}
}   // namespace f4m_14060f820

// @f4 0x14060f860
// BSTScatterTableDefaultHashPolicy<TESRace const *>::Hash   bstscattertable.h:1634
namespace f4m_14060f870 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14060f870

// @f4 0x14060f990
// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14060f9a0 {
struct DispatchView14060f9a0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14060f9a0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView14060f9a0 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14060f9a0

// @f4 0x14060fa50
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fa60 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14060fa60

// @f4 0x14060fa80
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fa90 {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSColorFormPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSColorForm*));
}
}   // namespace f4m_14060fa90

// @f4 0x14060fab0
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fac0 {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSTextureSetPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSTextureSet*));
}
}   // namespace f4m_14060fac0

// @f4 0x14060fae0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060faf0 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterMorph_FacialBoneRegionPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSCharacterMorph_FacialBoneRegion*));
}
}   // namespace f4m_14060faf0

// @f4 0x14060fb10
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fb20 {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESNPCPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESNPC*));
}
}   // namespace f4m_14060fb20

// @f4 0x14060fb40
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fb50 {
struct EquipSlotData;  // EquipSlotData

// BSTArray<EquipSlotData, BSTArrayHeapAllocator>
struct EquipSlotDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EquipSlotDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(EquipSlotData) */);
}
}   // namespace f4m_14060fb50

// @f4 0x14060fb70
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14060fb80 {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESRace_MOVEMENT_SPEED_OVERRIDEArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 120  /* sizeof(TESRace::MOVEMENT_SPEED_OVERRIDE) */);
}
}   // namespace f4m_14060fb80

// @f4 0x14060fba0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:148
namespace f4m_14060fbb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14060fbb0

// @f4 0x14060fbb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_14060fbc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14060fbc0

// @f4 0x14060fbc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:148
namespace f4m_14060fbd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14060fbd0

// @f4 0x14060fbd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:148
namespace f4m_14060fbe0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14060fbe0

// @f4 0x14060fbe0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloca   bstscattertable.h:148
namespace f4m_14060fbf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_14060fbf0

// @f4 0x14060fbf0
// AnimationClipDataSingleton::AnimationClipData::QAnimData   animationclipdatasingleton.h:88
namespace f4m_14060fc00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* AnimationClipDataSingleton_AnimationClipData_QAnimData(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14060fc00

// @f4 0x14060fc00
// BGSAttackData::QAttackChance   bgsattackdata.h:66
namespace f4m_14060fc10 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_14060fc10
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint32_t unk18;    // 18
    float unk1C;       // 1C
};

float BGSAttackData_QAttackChance(UnkFloatSource_14060fc10* self)
{
    return self->unk1C;
}
}   // namespace f4m_14060fc10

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

// @f4 0x14060fc20
// BGSBodyPart::QBloodImpactMaterial   bgsbodypart.h:219
namespace f4m_14060fc30 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* BGSBodyPart_QBloodImpactMaterial(Obj* self) { return self->m_value; }
}   // namespace f4m_14060fc30

// @f4 0x14060fc30
// BGSCharacterMorph::FacialBoneRegion::QBoneMinMaxMap   bgscharactermorph.h:202
namespace f4m_14060fc40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* BGSCharacterMorph_FacialBoneRegion_QBoneMinMaxMap(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_14060fc40

// @f4 0x14060fc40
// BGSMovementType::QDefaultMaxSpeeds   bgsmovementtype.h:63
namespace f4m_14060fc50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BGSMovementType_QDefaultMaxSpeeds(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_14060fc50

// @f4 0x14060fc50
// BGSBodyPart::QDismemberBloodArt   bgsbodypart.h:217
namespace f4m_14060fc60 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* BGSBodyPart_QDismemberBloodArt(Obj* self) { return self->m_value; }
}   // namespace f4m_14060fc60

// @f4 0x14060fc60
// BoundAnimationData::QDuration   animationclipdatasingleton.h:345
namespace f4m_14060fc70 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_14060fc70
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t unk20;    // 20
    uint64_t unk28;    // 28
    float unk30;       // 30
};

float BoundAnimationData_QDuration(UnkFloatSource_14060fc70* self)
{
    return self->unk30;
}
}   // namespace f4m_14060fc70

// @f4 0x14060fc70
// BGSAttackData::QFlag   bgsattackdata.h:93
namespace f4m_14060fc80 {
struct Record_14060fc80
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
};
bool BGSAttackData_QFlag(const Record_14060fc80* record, unsigned int mask)
{
    return (record->unk28 & mask) != 0;
}
}   // namespace f4m_14060fc80

// @f4 0x14060fc80
// BGSMovementType::QFlightAngleGain   bgsmovementtype.h:65
namespace f4m_14060fc90 {
float BGSMovementType_QFlightAngleGain(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_14060fc90

// @f4 0x14060fc90
// BGSMovementType::QFloatHeight   bgsmovementtype.h:64
namespace f4m_14060fca0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x98.
float BGSMovementType_QFloatHeight(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x98);
}
}   // namespace f4m_14060fca0

// @f4 0x14060fca0
// BGSCharacterMorph::Slider::QID   bgscharactermorph.h:86
namespace f4m_14060fcb0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14060fcb0 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int BGSCharacterMorph_Slider_QID(Owner_14060fcb0* p) { return p->value; }
}   // namespace f4m_14060fcb0

// @f4 0x14060fcb0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterMorph::Slider *>::QKey   bstscattertable.h:1615
namespace f4m_14060fcc0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14060fcc0

// @f4 0x14060fcc0
// BSTScatterTableDefaultKVStorage<TESRace const *,IDLE_CHATTER_VALUE>::QKey   bstscattertable.h:1615
namespace f4m_14060fcd0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_14060fcd0

// @f4 0x14060fcd0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::QKey   bstscattertable.h:1615
namespace f4m_14060fce0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_14060fce0

// @f4 0x14060fce0
// BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14060fcf0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14060fcf0

// @f4 0x14060fcf0
// BSTScatterTableEntry<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14060fd00 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_14060fd00

// @f4 0x14060fd00
// BSTScatterTableEntry<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14060fd10 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_14060fd10

// @f4 0x14060fd10
// ActorValue::QMASS   actorvalue.h:232
namespace f4m_14060fd20 {
// ActorValue_QMASS: the pointer at +0x148 of the object BSTSingletonImplicit_QInstance_2 returns.
// src: reasoned (name unknown)
struct Inner_14060fd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    void*    value;  // 148
};

Inner_14060fd20* BSTSingletonImplicit_QInstance_2();

void* ActorValue_QMASS()
{
    return BSTSingletonImplicit_QInstance_2()->value;
}
}   // namespace f4m_14060fd20

// @f4 0x14060fd90
// ActorValue::QRESTORE_AP_RATE   actorvalue.h:277
namespace f4m_14060fda0 {
// ActorValue_QRESTORE_AP_RATE: the pointer at +0x2A8 of the object BSTSingletonImplicit_QInstance_2 returns.
// src: reasoned (name unknown)
struct Inner_14060fda0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    void*    value;  // 2A8
};

Inner_14060fda0* BSTSingletonImplicit_QInstance_2();

void* ActorValue_QRESTORE_AP_RATE()
{
    return BSTSingletonImplicit_QInstance_2()->value;
}
}   // namespace f4m_14060fda0

// @f4 0x14060fdb0
// ActorValue::QRESTORE_CONDITION_RATE   actorvalue.h:254
namespace f4m_14060fdc0 {
// ActorValue_QRESTORE_CONDITION_RATE: the pointer at +0x1F0 of the object BSTSingletonImplicit_QInstance_2 returns.
// src: reasoned (name unknown)
struct Inner_14060fdc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    void*    value;  // 1F0
};

Inner_14060fdc0* BSTSingletonImplicit_QInstance_2();

void* ActorValue_QRESTORE_CONDITION_RATE()
{
    return BSTSingletonImplicit_QInstance_2()->value;
}
}   // namespace f4m_14060fdc0

// @f4 0x14060fdd0
// ActorValue::QRESTORE_HEALTH_RATE   actorvalue.h:276
namespace f4m_14060fde0 {
// ActorValue_QRESTORE_HEALTH_RATE: the pointer at +0x2A0 of the object BSTSingletonImplicit_QInstance_2 returns.
// src: reasoned (name unknown)
struct Inner_14060fde0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    void*    value;  // 2A0
};

Inner_14060fde0* BSTSingletonImplicit_QInstance_2();

void* ActorValue_QRESTORE_HEALTH_RATE()
{
    return BSTSingletonImplicit_QInstance_2()->value;
}
}   // namespace f4m_14060fde0

// @f4 0x14060ff30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:916
namespace f4m_14060ff40 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_5(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14060ff40

// @f4 0x140610040
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
namespace f4m_140610050 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140610050

// @f4 0x140610150
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:916
namespace f4m_140610160 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_7(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_7(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140610160

// @f4 0x140610260
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:916
namespace f4m_140610270 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_8(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_4();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_4() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_8(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140610270

// @f4 0x1406103b0
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406103c0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1406103c0

// @f4 0x140610410
// BSTArray<BGSColorForm *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140610420 {
void BSTArray_Remove_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140610420

// @f4 0x140610470
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140610480 {
void BSTArray_Remove_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140610480

// @f4 0x1406104d0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406104e0 {
void BSTArray_Remove_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1406104e0

// @f4 0x140610530
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140610540 {
void BSTArray_Remove_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140610540

// @f4 0x140610590
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406105a0 {
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

class BGSEquipSlot;
struct EquipSlotData {
    BGSEquipSlot* equipSlot;
    BSFixedString name;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x1406105a0
void BSTArray<EquipSlotData, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        EquipSlotData* item = static_cast<EquipSlotData*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~EquipSlotData();
            size = 0;
        }
    } else {
        EquipSlotData* item = static_cast<EquipSlotData*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~EquipSlotData();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(EquipSlotData));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1406105a0

// @f4 0x140610660
// BSTHashMapBase<BSTHashMapTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTDefaultScatterTable<TESRace const *,IDLE_CHATTER_VALUE> > >::Remove   bsthashmap.h:238
namespace f4m_140610670 {
struct UnkTable_140610670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140610670
{
    uint64_t unk00;
    UnkTable_140610670 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140610670* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140610670* owner, uint64_t* key)
{
    UnkTable_140610670* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140610670

// @f4 0x1406106b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:691
namespace f4m_1406106c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1406106c0

// @f4 0x1406106d0
// BGSCharacterMorph::FacialBoneRegion::RemoveAllBones   bgscharactermorph.h:206
namespace f4m_1406106e0 {
extern "C" void BSTScatterTableKernel_NoOpFunctor_5(void* self, void* other);
extern "C" void BSFixedString_dtor(void* self);

struct Cls_1406106e0 {
    uint8_t unk00[0x4c];
    uint32_t count;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58[0x10];
    void* data;
};

struct Elem_1406106e0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BGSCharacterMorph_FacialBoneRegion_RemoveAllBones(Cls_1406106e0* self)
{
    Elem_1406106e0* rbx = static_cast<Elem_1406106e0*>(self->data);
    if (rbx != nullptr) {
        uint32_t edi = self->count;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_5(rbx, &rbx->unk08);
                    rbx->unk10 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rbx = reinterpret_cast<Elem_1406106e0*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
    } else {
        self->count = 0;
    }
    uint32_t eax = self->count;
    self->unk50 = eax;
    self->unk54 = eax;
}
}   // namespace f4m_1406106e0

// @f4 0x140610750
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140610760 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140610760

// @f4 0x1406107f0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140610800 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140610800

// @f4 0x140610880
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140610890 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140610890

// @f4 0x1406108e0
// BSTArray<EquipSlotData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406108f0 {
class BSFixedString {
public:
    ~BSFixedString();
    uint64_t data;
};

struct Elem_1406108f0 {
    uint64_t unk00;
    BSFixedString str;
};

struct Arr_1406108f0 {
    Elem_1406108f0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_RemoveFast_3(Arr_1406108f0* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    Elem_1406108f0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            it->str.~BSFixedString();
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, index, arr->base.size - moveCount, moveCount, sizeof(Elem_1406108f0));
    arr->base.size -= count;
}
}   // namespace f4m_1406108f0

// @f4 0x140610990
// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406109a0 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 120);
    array->elements.size -= count;
}
}   // namespace f4m_1406109a0

// @f4 0x1406109f0
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1159
namespace f4m_140610a00 {
struct HashedNameTable
{
    char pad00[0x20];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned int* hash, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned int hash, const char** name, bool* inserted);

// src: reasoned name (hashes the name and inserts it into the table)
void InsertHashedName(HashedNameTable* table, const char** name)
{
    unsigned int hash;
    bool inserted;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140610a00

// @f4 0x140610a40
// BSTArray<BGSTextureSet *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140610a50 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140610a50

// @f4 0x140610a80
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140610a90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_140610a90

// @f4 0x140610b50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:370
namespace f4m_140610b60 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140610b60

// @f4 0x140610ca0
// BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_140610cb0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140610cb0

// @f4 0x140610df0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:370
namespace f4m_140610e00 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_7(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140610e00

// @f4 0x140610f40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:370
namespace f4m_140610f50 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_8(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140610f50

// @f4 0x140611090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1077
namespace f4m_1406110a0 {
// The hash table this insert walks; the bucket block sits at 0x20.  src: reasoned name
typedef struct
{
    char pad00[0x20];
    void* field20;   // 0x20
} HashTable;

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt(HashTable* table, void* field20, uint32_t hash,
                             uint32_t* key, void* value, void* out);
extern "C" void BSTScatterTableBase_Rehash(HashTable* table);

// Inserts one keyed entry, growing the table until the insert reports success.
// src: reasoned name
void AddEntry(HashTable* table, uint32_t* key, void* value)
{
    // An eight-byte slot the hash function writes its 32-bit hash into.
    double hashSlot;
    BSCRC32_GenerateCRC_2((uint32_t*)&hashSlot, *key, 0);
    uint32_t hash = *(uint32_t*)&hashSlot;

    uint32_t result;
    while (!BSTScatterTableKernel_SetAt(table, table->field20, hash, key, value, &result))
        BSTScatterTableBase_Rehash(table);
}
}   // namespace f4m_1406110a0

// @f4 0x140611120
// BSTScatterTableBase<BSTScatterTableTraits<TESRace const *,IDLE_CHATTER_VALUE,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESRace const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_140611130 {
struct HashMap_140611130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140611130* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140611130* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_140611130* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140611130

// @f4 0x1406111b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1077
namespace f4m_1406111c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_3(void* self, void* table, uint32_t hash, const void* key, const void* value, void* result);
extern "C" void BSTScatterTableBase_Rehash_3(void* self);

// The hash table this insert walks; the bucket block sits at 0x20.  src: reasoned name
struct InsertTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// Inserts one key/value pair, growing the table until the insert succeeds.  src: reasoned name
void InsertTable_Insert(InsertTable* self, const uint64_t* key, const void* value)
{
    uint32_t result;

    // An eight-byte slot the hash function writes its 32-bit hash into.
    double hashSlot;
    BSCRC32_GenerateCRC((uint32_t*)&hashSlot, *key, 0);
    uint32_t hash = *(uint32_t*)&hashSlot;

    while (!BSTScatterTableKernel_SetAt_3(self, self->buckets, hash, key, value, &result))
        BSTScatterTableBase_Rehash_3(self);
}
}   // namespace f4m_1406111c0

// @f4 0x140611240
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_140611250 {
struct HashMap_140611250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_140611250* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_140611250* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_140611250* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_140611250

// @f4 0x140611780
// TESRace::SetNeckFatAdjustmentScales   tesrace.h:783
namespace f4m_140611790 {
// src: PC_PDB_2019 0x140611790
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void* MemoryManager_Allocate(void* buffer, uint64_t size, uint32_t align, bool zero);
extern "C" void* TESRace_FaceRelatedData_ctor(void* self);
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;

struct FaceData { uint8_t pad[0x50]; float a, b, c; };
struct Race { uint8_t pad[0x698]; FaceData* slots[2]; };

void TESRace_SetNeckFatAdjustmentScales(Race* self, int32_t sex, const NiPoint3& scales)
{
    FaceData* d = self->slots[sex];
    if (!d) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x68, 0, false);
        d = mem ? (FaceData*)TESRace_FaceRelatedData_ctor(mem) : nullptr;
        { FaceData** slot = &self->slots[sex]; *slot = d; }
    }
    d->a = scales.x;
    d->b = scales.y;
    d->c = scales.z;
}
}   // namespace f4m_140611790

// @f4 0x1429d7940
// `dynamic initializer for 'TESRace::AllIdleChatterMinMaxMap''   tesrace.cpp:194
namespace f4m_1429d7950 {
extern uint8_t destroy_AllIdleChatterMinMaxMap;
void* atexit_f(void*);

void* init_AllIdleChatterMinMaxMap(void) {
    return atexit_f(&destroy_AllIdleChatterMinMaxMap);
}
}   // namespace f4m_1429d7950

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

// @f4 0x1429d7990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d79a0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d79a0

// @f4 0x1429d79a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d79b0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d79b0

// @f4 0x1429d79b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d79c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d79c0

// @f4 0x1429d79c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_1429d79d0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d79d0

// @f4 0x1429d79d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_1429d79e0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d79e0

// @f4 0x1429d79e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d79f0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d79f0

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

// @f4 0x1429d7ba0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d7bb0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d7bb0

// @f4 0x1429d7bc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d7bd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d7bd0

// @f4 0x1429d7be0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d7bf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d7bf0

// @f4 0x1429d7bf0
// `dynamic initializer for 'bValidateStanceData''   tesrace.cpp:101
namespace f4m_1429d7c00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bValidateStanceData_f;   // INISetting "bValidateStanceData:Animation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bValidateStanceData();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bValidateStanceData:Animation": registers it with the INISettingCollection.
// src: STRING "bValidateStanceData:Animation" (the key of the setting at bValidateStanceData_f)
void InitINISetting_bValidateStanceData_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bValidateStanceData_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bValidateStanceData);
}
}   // namespace f4m_1429d7c00

// @f4 0x1429d7c50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d7c60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d7c60

// @f4 0x1429d7e30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d7e40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d7e40

// @f4 0x1429d7e50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d7e60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d7e60

// @f4 0x1429d7e70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d7e80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d7e80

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

// @f4 0x1429d7ec0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d7ed0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db3f4;
extern float DAT_1459db3f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db3f4 = fBS2HkScaleSC_f;
	DAT_1459db3f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d7ed0

// @f4 0x1429d7ef0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d7f00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db3e4;
extern float DAT_1459db3e8;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float coordinate = fHk2BSScaleSC;
    vHk2BSScaleSC_f = coordinate;
    DAT_1459db3e4 = coordinate;
    DAT_1459db3e8 = coordinate;
}
}   // namespace f4m_1429d7f00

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

// @f4 0x142b6f490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6f4a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6f4a0

// @f4 0x142b6f4a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6f4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6f4b0

// @f4 0x142b6f4b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6f4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6f4c0

// @f4 0x142b6f4c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142b6f4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6f4d0

// @f4 0x142b6f4d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142b6f4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6f4e0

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

// @f4 0x142b6f560
// `dynamic atexit destructor for 'bValidateStanceData''
namespace f4m_142b6f570 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bValidateStanceData:Animation".
extern SettingT<INISettingCollection> bValidateStanceData_f;

// Exit-time destructor of the INI setting "bValidateStanceData:Animation".  src: STRING "bValidateStanceData:Animation" (the setting's key)
void DestroyINISetting_bValidateStanceData_Animation()
{
    bValidateStanceData_f.~SettingT();
}
}   // namespace f4m_142b6f570
