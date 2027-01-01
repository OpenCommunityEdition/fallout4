#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"

// @f4 0x1403278e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403278f0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403278f0

// @f4 0x140327930
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140327940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140327940

// @f4 0x1403279a0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1403279b0 {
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
}   // namespace f4m_1403279b0

// @f4 0x140327a00
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140327a10 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140327a10;

class Checker_140327a10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140327a10* a_item);  // 20
};

struct Callback_140327a10 {
    bool*              result;   // 00
    Checker_140327a10* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140327a10* a_item);
};

uint32_t Callback_140327a10::lambda_8070c6ed_op_call(void* a_key, Item_140327a10* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140327a10

// @f4 0x140327a40
// TESObjectACTIDefs::RadioReceiverData::LoadFrom   tesobjectacti.cpp:702
namespace f4m_140327a50 {
struct Stream_140327a50
{
    char pad00[0x10];
    const uint8_t* cursor;      // 0x10
    uint16_t version;           // 0x18
};

struct Color_140327a50
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    void Load(Stream_140327a50* stream)
    {
        r = *stream->cursor++;
        g = *stream->cursor++;
        b = *stream->cursor++;
        a = *stream->cursor++;
    }
};

struct Tail_140327a50
{
    uint8_t value;
    uint8_t extra;

    void Load(Stream_140327a50* stream)
    {
        value = *stream->cursor++;
        if (stream->version >= 0x79)
            extra = *stream->cursor++;
    }
};

struct Record_140327a50
{
    uint64_t id;
    Color_140327a50 colorA;
    Color_140327a50 colorB;
    Tail_140327a50 tail;

    void TESObjectACTIDefs_RadioReceiverData_LoadFrom(Stream_140327a50* stream);
};

void Record_140327a50::TESObjectACTIDefs_RadioReceiverData_LoadFrom(Stream_140327a50* stream)
{
    uint32_t value = 0;
    if (stream->version >= 0x5c)
    {
        uint8_t* p = (uint8_t*)&value;
        p[0] = *stream->cursor++;
        p[1] = *stream->cursor++;
        p[2] = *stream->cursor++;
        p[3] = *stream->cursor++;
    }
    id = value;
    colorA.Load(stream);
    colorB.Load(stream);
    tail.Load(stream);
}
}   // namespace f4m_140327a50

// @f4 0x140327cc0
// TESObjectACTI::~TESObjectACTI   tesobjectacti.cpp:108
namespace f4m_140327cd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct TESObjectACTI;
struct Object2_140327cd0;

struct TESObjectACTI
{
    ~TESObjectACTI();
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    unsigned char m70; // +0x70
    uint8_t pad71[0x7];
    void* m78; // +0x78
    uint8_t pad80[0x38];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    uint8_t pade0[0x10];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    void* m100; // +0x100
    uint8_t pad108[0x8];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    Object2_140327cd0* m120; // +0x120
};

struct Object2_140327cd0
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_142c790c8[];
extern unsigned char DAT_142c7a738[];
extern unsigned char DAT_142c7aa78[];
extern unsigned char DAT_142c7aac8[];
extern unsigned char DAT_142c7ab28[];
extern unsigned char DAT_142c7ab68[];
extern unsigned char DAT_142c7ab98[];
extern unsigned char DAT_142c7abe0[];
extern unsigned char DAT_142c7ac08[];
extern unsigned char DAT_142c7ac48[];
extern unsigned char DAT_142c7ac88[];
void* BGSModelMaterialSwap_dtor(void*);
void* BGSPropertySheet_dtor(void*);
void* BGSDestructibleObjectForm_dtor(void*);
void* BGSKeywordForm_dtor(void*);
void TESBoundAnimObject_dtor(void*);
void* BSFixedStringCS_dtor(void*);

// src: PC_PDB_2019 0x140327cd0
TESObjectACTI::~TESObjectACTI()
{
    this->m0 = DAT_142c7a738;
    this->m68 = DAT_142c7aa78;
    this->m78 = DAT_142c7aac8;
    this->mb8 = DAT_142c7ab28;
    this->mc8 = DAT_142c7ab68;
    this->md0 = DAT_142c7ab98;
    this->md8 = DAT_142c7abe0;
    this->mf0 = DAT_142c7ac08;
    this->m100 = DAT_142c7ac48;
    this->m110 = DAT_142c7ac88;
    if (this->m120 != 0)
    {
        Object2_140327cd0* value = this->m120;
        if (_InterlockedDecrement((long*)&this->m120->m30) == 0)
        {
            value->vf0(1);
        }
    }
    this->m110 = DAT_142c4bf38;
    this->m100 = DAT_142c4bf38;
    BGSPropertySheet_dtor(&this->mf0);
    BGSKeywordForm_dtor(&this->md0);
    this->mc8 = DAT_142c790c8;
    BGSDestructibleObjectForm_dtor(&this->mb8);
    BGSModelMaterialSwap_dtor(&this->m78);
    BSFixedStringCS_dtor(&this->m70);
    this->m68 = DAT_142c4bf38;
    TESBoundAnimObject_dtor(this);
}
}   // namespace f4m_140327cd0

// @f4 0x140327e00
// TESObjectACTI::InitializeData   tesobjectacti.cpp:113
namespace f4m_140327e10 {
// Sets an activator form's data to its defaults: no sounds, no water form, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESWaterForm;

// src: RTTI (TESObjectACTI)
class TESObjectACTI
{
public:
    void TESObjectACTI_InitializeData();

    unsigned char unknown000[0x128];
    BGSSoundDescriptorForm* soundLoop;
    BGSSoundDescriptorForm* soundActivate;
    TESWaterForm* waterForm;
    uint16_t flags;
};

void TESObjectACTI::TESObjectACTI_InitializeData()
{
    soundLoop = 0;
    soundActivate = 0;
    waterForm = 0;
    flags = 0;
}
}   // namespace f4m_140327e10

// @f4 0x140327e30
// TESObjectACTI::ClearData   tesobjectacti.cpp:126
namespace f4m_140327e40 {
struct TalkingActivatorRecord {
  void *formMethods;
  void *sourceFiles;
  unsigned flags, formID;
};
struct ActivatorEntry {
  unsigned key;
  void *value;
  ActivatorEntry *next;
};
struct FormEntryMap {
  unsigned tableState, capacity, freeCount, lastFree;
  ActivatorEntry *sentinel;
  void *allocator;
  ActivatorEntry *entries;
};
extern FormEntryMap DAT_1436e3db0, DAT_1436e3e10, DAT_1436e3e40;
extern void BSCRC32_GenerateCRC(unsigned *, unsigned, unsigned);
extern void BSFixedStringCS_dtor(void **);
extern void TESCondition_dtor(void *);
extern unsigned DAT_1438cce00;
struct FormHeap {
  void MemoryManager_UpdateInitState(unsigned *);
  void MemoryManager_Deallocate(void *, bool);
};
extern FormHeap DAT_1438cc980;
// src: RTTI BGSTalkingActivator, virtual slot 8
void TESObjectACTI_ClearData(TalkingActivatorRecord *form) {
  {
    unsigned key = form->formID;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    FormEntryMap &map = DAT_1436e3db0;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;

            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;
              BSFixedStringCS_dtor(&entry->value);
            } else {
              entry->next = 0;
              BSFixedStringCS_dtor(&entry->value);
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;

            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
  {
    unsigned key = form->formID;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    FormEntryMap &map = DAT_1436e3e10;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;
            void *removed = entry->value;
            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;

            } else {
              entry->next = 0;

              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;
            if (DAT_1438cce00 != 2)
              DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
            DAT_1438cc980.MemoryManager_Deallocate(removed, false);
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
  {
    unsigned key = form->formID;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    FormEntryMap &map = DAT_1436e3e40;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;
            void *removed = entry->value;
            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;

            } else {
              entry->next = 0;

              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;
            if (removed) {
              TESCondition_dtor(removed);
              if (DAT_1438cce00 != 2)
                DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
              DAT_1438cc980.MemoryManager_Deallocate(removed, false);
            }
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
}
}   // namespace f4m_140327e40

// @f4 0x1403280c0
// TESObjectACTI::Load   tesobjectacti.cpp:291
namespace f4m_1403280d0 {
// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_NONE = 0
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
};

// A form read from a plugin.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (methods)
class TESForm {
public:
    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);

    virtual void Unk000();

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The bases of an activator up to its navmesh base.  src: PC_PDB_2019 TESObjectACTI (BGSNavmeshableObject at +288)
class Unknown1403280d0Bases : public TESForm {
public:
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
};

// src: f4decomp_symbols.json (BGSNavmeshableObject::LoadEmbeddedNavmesh)
class BGSNavmeshableObject {
public:
    void LoadEmbeddedNavmesh(TESFile* apFile);

    virtual void Unk000();

    void* pEmbeddedNavmesh;
};

class BGSSoundDescriptorForm;
class TESWaterForm;

// An activator.  src: PC_PDB_2019 TESObjectACTI
class TESObjectACTI : public Unknown1403280d0Bases, public BGSNavmeshableObject {
public:
    virtual bool Load(TESFile* apFile);
    void LoadActivatorData(TESFile* apFile);

    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    uint16_t uiFlags;
};

// Reads the activator: the common form chunks, then its own data and its embedded navmesh per chunk.
// src: PC_PDB_2019 0x1403280d0
bool TESObjectACTI::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        LoadActivatorData(apFile);
        LoadEmbeddedNavmesh(apFile);
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_1403280d0

// @f4 0x140328830
// TESObjectACTI::InitItemImpl   tesobjectacti.cpp:173
namespace f4m_140328840 {
// Finishes initializing an activator form the first time: unless form flag bit 3 is already set, initializes its
// components and then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void TESForm_SetInitialized(bool value);

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

// src: RTTI (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void TESObjectACTI_InitItemImpl();
    void TESObjectACTI_InitActivatorData();
};

void TESObjectACTI::TESObjectACTI_InitItemImpl()
{
    if (!TestFlag(3))
    {
        TESObjectACTI_InitActivatorData();
        TESForm_SetInitialized(true);
    }
}
}   // namespace f4m_140328840

// @f4 0x140328870
// TESObjectACTI::InitActivatorData   tesobjectacti.cpp:143
namespace f4m_140328880 {
class TESFile;
class TESCondition;

class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
};

class TESWaterForm : public TESForm
{
};

class BGSSoundOutput : public TESForm
{
};

class BGSSoundDescriptorForm;

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiStart);
}

class TESCondition
{
public:
    void InitItem(TESForm* apForm);
};

class TESObjectACTI : public TESForm
{
public:
    void InitActivatorData();
    TESCondition* GetConditions();

    char cBaseData[0x110];
    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    unsigned short uiFlags;
};

struct ActivatorSoundData
{
    union
    {
        unsigned int uiOutputModelID;
        BGSSoundOutput* pOutputModel;
    };
};

struct ActivatorSoundEntry
{
    unsigned int uiKey;
    ActivatorSoundData* pValue;
    ActivatorSoundEntry* pNext;
};

extern unsigned int DAT_1436e3e14;
extern ActivatorSoundEntry* DAT_1436e3e20;
extern ActivatorSoundEntry* DAT_1436e3e30;

inline bool GetActivatorSoundData(unsigned int auiKey, ActivatorSoundData*& arValue)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    ActivatorSoundEntry* pFound = 0;
    if (DAT_1436e3e30)
    {
        ActivatorSoundEntry* pEntry = &DAT_1436e3e30[uiHash & (DAT_1436e3e14 - 1)];
        if (pEntry && pEntry->pNext != 0)
        {
            ActivatorSoundEntry* pSentinel = DAT_1436e3e20;
            do
            {
                if (pEntry->uiKey == auiKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
    }
    bool bFound = pFound != 0;
    if (bFound)
        arValue = pFound->pValue;
    return bFound;
}

// src: PC_PDB_2019 0x140328880
void TESObjectACTI::InitActivatorData()
{
    unsigned int uiID = (unsigned int)(unsigned __int64)pSoundLoop;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pSoundLoop = BGSAudio::GetSoundDescriptor(uiID);
    }
    uiID = (unsigned int)(unsigned __int64)pSoundActivate;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pSoundActivate = BGSAudio::GetSoundDescriptor(uiID);
    }
    uiID = (unsigned int)(unsigned __int64)pWaterForm;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pWaterForm = dynamic_cast<TESWaterForm*>(TESForm::GetFormByNumericID(uiID));
    }

    ActivatorSoundData* pData;
    if (GetActivatorSoundData(uiFormID, pData) && pData)
    {
        uiID = pData->uiOutputModelID;
        if (uiID)
        {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pData->pOutputModel = dynamic_cast<BGSSoundOutput*>(TESForm::GetFormByNumericID(uiID));
        }
    }

    TESCondition* pConditions = GetConditions();
    if (pConditions)
        pConditions->InitItem(this);
}
}   // namespace f4m_140328880

// @f4 0x140328a70
// TESObjectACTI::IsSwitch   tesobjectacti.cpp:341
namespace f4m_140328a80 {
extern void* DAT_1458e38a8;

struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* context, bool flag);
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0xbd];
    Interface unknown0d8;
};

bool TESObjectACTI_IsSwitch(Object* object)
{
    if (DAT_1458e38a8 != NULL && object != NULL)
    {
        uint8_t value = object->unknown01a;
        if (value == 0x1b || value == 0x2a)
        {
            if (object->unknown0d8.unknown008(DAT_1458e38a8, false))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140328a80

// @f4 0x140328ac0
// TESObjectACTI::GetConditions   tesobjectacti.cpp:347
namespace f4m_140328ad0 {
struct IdEntry {
    uint32_t key;
    uint32_t field04;
    void* value;
    IdEntry* next;
};

extern IdEntry* DAT_1436e3e60;
extern uint32_t DAT_1436e3e44;
extern IdEntry* DAT_1436e3e50;

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);

void* TESObjectACTI_GetConditions(uint8_t* self)
{
    uint32_t key = *(uint32_t*)(self + 0x14);
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* value = 0;
    IdEntry* found = 0;
    if (DAT_1436e3e60) {
        IdEntry* e = DAT_1436e3e60 + (size_t(hash) & (DAT_1436e3e44 - 1));
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != DAT_1436e3e50);
        }
    }
    {
        IdEntry* target = 0;
        if (found) {
            target = found;
        }
        if (target) {
            value = target->value;
        }
    }
    return value;
}
}   // namespace f4m_140328ad0

// @f4 0x140328b40
// TESObjectACTI::GetConditions   tesobjectacti.cpp:359
namespace f4m_140328b50 {
struct Entry { uint32_t id; void* value; Entry* next; };
struct Subject { uint64_t u0; uint32_t u8, uC, u10; uint32_t key; };
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern Entry* DAT_1436e3e60;
extern uint32_t DAT_1436e3e44;
extern Entry* DAT_1436e3e50;

// src: PC_PDB_2019 0x140328b50
void* TESObjectACTI_GetConditions_2(Subject* self)
{
    uint32_t key = self->key;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* value = 0;
    Entry* result = 0;
    if (DAT_1436e3e60) {
        Entry* e = DAT_1436e3e60 + ((size_t)hash & (DAT_1436e3e44 - 1));
        if (e && e->next != result) {
            do {
                if (e->id == key) { result = e; break; }
                e = e->next;
            } while (e && e != DAT_1436e3e50);
        }
    }
    Entry* found = result;
    if (found) value = found->value;
    return value;
}
}   // namespace f4m_140328b50

// @f4 0x140328c50
// TESObjectACTI::GetFullNameLength   tesobjectacti.cpp:630
namespace f4m_140328c60 {
struct TESObjectACTI_140328c60;

extern "C" uint32_t BGSLocalizedString_QLength(const void* name);

struct TESObjectACTI_140328c60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual const char* GetFullName() const;
    uint32_t TESObjectACTI_GetFullNameLength() const;
};

uint32_t TESObjectACTI_140328c60::TESObjectACTI_GetFullNameLength() const {
    uint32_t len = BGSLocalizedString_QLength(reinterpret_cast<const char*>(this) + 8);
    if (len == 0) {
        const char* name = GetFullName();
        if (name && *name != static_cast<char>(len)) {
            len = static_cast<uint32_t>(strlen(name));
        }
    }
    return len;
}
}   // namespace f4m_140328c60

// @f4 0x140328cb0
// TESObjectACTI::GetFullName   tesobjectacti.cpp:644
namespace f4m_140328cc0 {
namespace detail {
template <class CharT, bool CaseSensitive>
class BSFixedString {
public:
    void* data;
};
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

class NameSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetName();
};

struct NamedBase {
    uint8_t unk00[0x20];
    NameSource source;
};

extern const char* DAT_1436e3d78;

struct NamedEntry {
    const char* TESObjectACTI_GetFullName();

    uint64_t unk00;
    detail::BSFixedString<char, true> name;
    uint8_t unk10[0xc0];
    NamedBase* base;
};

// The entry's own localized name, else its base's name.
const char* NamedEntry::TESObjectACTI_GetFullName() {
    if (GetTextAfterLocalizationId_1401b2e10(name) && *GetTextAfterLocalizationId_1401b2e10(name)) {
        return GetTextAfterLocalizationId_1401b2e10(name);
    }
    if (base) {
        const char* baseName = base->source.GetName();
        if (baseName && *baseName) {
            return baseName;
        }
        return DAT_1436e3d78;
    }
    return 0;
}
}   // namespace f4m_140328cc0

// @f4 0x140328d40
// TESObjectACTI::Activate   tesobjectacti.cpp:486
namespace f4m_140328d50 {
class TESObjectREFR;
class TESBoundObject;
class Actor;
class BGSSoundDescriptorForm;
class BGSDialogueBranch;
class AIProcess;
class ProcessLists;

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7  // guess: the misc dialogue group (value from this call)
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_ACTIVATE = 122  // guess: the activate greeting (value from this call)
};

// Only the members this function needs. The virtual functions before Activate (slot 64)
// are not called here and were not identified: their names are slot numbers only.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

enum FORM_TYPE
{
    FORM_TYPE_ACTOR = 0x41  // ACHR
};

// The base classes below are declared so that the fields this function reads are at their real offsets.
// The pack's PC_PDB_2019 layouts cover TESObjectACTI, TESObjectREFR and TESBoundObject only. The TESForm
// fields, the Actor bases and the Actor fields at +2D0 to +300 are reasoned (names as the modding community
// uses them); their offsets are checked against this function's accesses and the static_asserts. Member names
// inside the small components are guesses where marked.

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool IsCrimeToActivate();
    TESForm* GetOwner() const;
    bool GetReceiverActive();
    bool SetReceiverActive(bool abActive);

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwner, int aiCrimeType);

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class AIProcess
{
public:
    bool ProcessGreet(Actor* apSpeaker, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubType, TESObjectREFR* apTarget,
                      BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQueue, bool abSayCallback);
};

class ProcessLists
{
public:
    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& auiLOSCount);
};

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSKeyword;
class BGSLocationRefType;
class BGSTerminal;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};

class TESMagicTargetForm
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;  // +08 guess
};

class BGSOpenCloseForm : public BaseFormComponent
{
public:
    static void HandleActivate(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    void* pProperties;  // +08 guess
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    BGSLocationRefType* pForcedType;  // +08 guess
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    BGSTerminal* pTerminal;  // +08 guess
};

class BGSNavmeshableObject
{
};

class TESWaterForm : public TESForm
{
};

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);

    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

void PlaySoundAtActi(const BGSSoundDescriptorForm& arSound, const TESObjectREFR& arRef);

BGSSoundDescriptorForm* BGSAudio_QRadioOnSound();  // BGSAudio::QRadioOnSound
BGSSoundDescriptorForm* BGSAudio_QRadioOffSound();  // BGSAudio::QDefaultTerminalLoop

extern Actor* TESObjectREFR_pPlayerRefr;  // guess: the player actor
extern ProcessLists* DAT_1458cee98;  // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140328d50
bool TESObjectACTI::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount)
{
    Actor* pActor = 0;
    if (apActionRef)
    {
        pActor = apActionRef->cFormType == FORM_TYPE_ACTOR ? static_cast<Actor*>(apActionRef) : 0;
    }
    if (pActor && pActor == TESObjectREFR_pPlayerRefr)
    {
        pActor->pCurrentProcess->ProcessGreet(pActor, DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_ACTIVATE, apItemActivated, 0,
                                             false, false, false, false);
    }

    unsigned int uiLOSCount = 1;
    if (pActor && apItemActivated->IsCrimeToActivate()
        && DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(pActor, uiLOSCount) > 0)
    {
        pActor->TrespassAlarm(apItemActivated, apItemActivated->GetOwner(), -1);
    }

    if (pSoundActivate)
    {
        PlaySoundAtActi(*pSoundActivate, *apItemActivated);
    }

    if (pWaterForm)
    {
        pWaterForm->Activate(apItemActivated, apActionRef, apObjecttoGet, aicount);
    }

    BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);

    bool bIsRadio = (uiFlags >> 4) & 1;
    if (bIsRadio)
    {
        bool bActive = !apItemActivated->GetReceiverActive();
        BGSSoundDescriptorForm* pSound = bActive ? BGSAudio_QRadioOnSound() : BGSAudio_QRadioOffSound();
        if (pSound)
        {
            PlaySoundAtActi(*pSound, *apItemActivated);
        }
        apItemActivated->SetReceiverActive(bActive);
    }

    return true;
}
}   // namespace f4m_140328d50

// @f4 0x140328eb0
// TESObjectACTI::GetActivateOverrideText   tesobjectacti.cpp:525
namespace f4m_140328ec0 {
struct Entry {
    uint32_t key;
    uint8_t pad4[0x4];
    uint64_t value;
    Entry* next;
};

extern "C" Entry* DAT_1436e3dd0;
extern "C" uint32_t DAT_1436e3db4;
extern "C" Entry* DAT_1436e3dc0;

extern "C" void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, int seed);
extern "C" void BSFixedStringCS_op_assign(void* dst, void* src);

class Owner {
public:
    bool Lookup(void* dst);

    uint8_t pad0[0x14];
    uint32_t id;
};

bool Owner::Lookup(void* dst)
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry* found = 0;
    Entry* table = DAT_1436e3dd0;
    if (table) {
        Entry* e = table + (uint64_t)((DAT_1436e3db4 - 1) & hash);
        if (e && e->next) {
            Entry* sentinel = DAT_1436e3dc0;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_op_assign(dst, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace f4m_140328ec0

// @f4 0x140328f50
// TESObjectACTI::GetActivateText   tesobjectacti.cpp:534
namespace f4m_140328f60 {
class TESBoundObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR;
class ExtraDataList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
struct Event;
}

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;

    enum { kActorReference = 0x41 };
};

// src: modding community
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw()
    {
        const unsigned int count =
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: RTTI
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
template <class Event>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community
struct OBJ_REFR {
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 location;
    TESBoundObject* objectReference;
};

// src: PC_PDB_2019 0x140328f60
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

// src: PC_PDB_2019 0x140328f60
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    int GetInventoryCount(bool includeQuestItems, bool includeEquipped) const throw();
    const char* GetDisplayFullName() throw();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x14008db30
template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

// src: modding community
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    explicit NiPointer(const BSPointerHandle<T>& handle) throw();
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw();
};

template <class T>
inline NiPointer<T>::NiPointer(const BSPointerHandle<T>& handle) throw() : ptr(0)
{
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

// src: PC_PDB_2019 0x14008db30
class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetAshPileRef() throw();
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& weapon, const TESBoundObject* baseObject) throw();
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& object) throw();
};

// src: PC_PDB_2019 0x14006e490
template <class Char, int Capacity>
class DynamicMemoryManagementPol {};

template <class Char, int Capacity, template <class, int> class Policy>
class BSStringT : public Policy<Char, Capacity> {
public:
    int SPrintF(const Char* format, ...) throw();

private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x141b427e0
class BSFixedStringCS {
public:
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs) throw();

private:
    const char* data;
};

// src: PC_PDB_2019 0x1401b2cf0
class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString();
    const char* QString() const throw();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed) throw();
}

// src: reasoned names for the form ID to activation text lookup
struct ActivateTextEntry {
    unsigned int key;
    BGSLocalizedString value;
    const ActivateTextEntry* next;
};

struct ActivateTextTable {
    void* allocatorContext;
    unsigned int initialCapacity;
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int lastFreeEntry;
    const ActivateTextEntry* sentinel;
    void* allocatorState;
    const ActivateTextEntry* entries;

    const ActivateTextEntry* Find(unsigned int key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const ActivateTextEntry* found = 0;
        if (entries) {
            const ActivateTextEntry* entry = entries + (hash & (capacity - 1));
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
        return found;
    }
};

extern const ActivateTextTable DAT_1436e3da8;
extern const char DAT_142c72c24[];
extern const char DAT_142c7adc8[];

// src: strings sSearch, sEmpty and sActivate
extern SettingT<GameSettingCollection> sSearch;
extern SettingT<GameSettingCollection> sEmpty;
extern SettingT<GameSettingCollection> sActivate;

// src: PC_PDB_2019 0x140328f60
class TESObjectACTI : public TESForm {
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString);

private:
    bool GetActivateOverrideText(BGSLocalizedString& text) const
    {
        const ActivateTextEntry* entry = DAT_1436e3da8.Find(formID);
        const bool found = entry != 0;
        if (found)
            text = entry->value;
        return found;
    }
};

// src: PC_PDB_2019 0x140328f60
bool TESObjectACTI::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    BGSLocalizedString altText;
    const bool hasAltText = GetActivateOverrideText(altText);

    NiPointer<TESObjectREFR> spref(apItemActivated->spExtraList->GetAshPileRef());

    if (spref) {
        const bool empty = spref->GetInventoryCount(false, false) == 0;
        bool hasDroppedEquipment = false;
        if (empty) {
            NiPointer<TESObjectREFR> spdroppedWeapon;
            NiPointer<TESObjectREFR> spdroppedShieldTorchStaff;
            TESObjectREFR* actor = spref->formType == TESForm::kActorReference ? static_cast<TESObjectREFR*>(spref) : 0;
            if (actor) {
                actor->spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);
                actor->spExtraList->GetDroppedShieldTorchStaff(spdroppedShieldTorchStaff);
                hasDroppedEquipment = spdroppedWeapon || spdroppedShieldTorchStaff;
            }
        }

        if (!empty || hasDroppedEquipment) {
            arstrResultString.SPrintF(DAT_142c72c24, apItemActivated->GetDisplayFullName(),
                                     sSearch.uValue.str);
        } else {
            arstrResultString.SPrintF(DAT_142c7adc8, apItemActivated->GetDisplayFullName(),
                                     sSearch.uValue.str, sEmpty.uValue.str);
        }
    } else {
        const char* verb = hasAltText ? altText.QString() : sActivate.uValue.str;
        arstrResultString.SPrintF(DAT_142c72c24, apItemActivated->GetDisplayFullName(), verb);
    }
    return true;
}
}   // namespace f4m_140328f60

// @f4 0x1403291c0
// TESObjectACTI::CalculateDoFavor   tesobjectacti.cpp:680
namespace f4m_1403291d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

extern unsigned __int64 pPlayer;
void AIProcess_ProcessGreet(unsigned __int64, Arg1*, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned char TESObjectACTI_GetCanInteract(Arg1*, unsigned __int64);
void AIProcess_SetDoingCommand(unsigned __int64, unsigned int);

unsigned int TESObjectACTI_CalculateDoFavor(void*, Arg1* apArg1, unsigned char auiArg2, unsigned __int64 auiArg3, float afArg4)
{
	if ((unsigned char)auiArg2)
	{
	if (afArg4 > 2.0f)
	{
	AIProcess_ProcessGreet(apArg1->u300, apArg1, 4, 0x16, pPlayer, 0, 0, 0, 1, 0);
	return 3;
	}
	}
	unsigned char r1 = TESObjectACTI_GetCanInteract(apArg1, auiArg3);
	if (!(unsigned char)r1)
	{
	AIProcess_ProcessGreet(apArg1->u300, apArg1, 4, 0x14, pPlayer, 0, (unsigned char)r1, (unsigned char)r1, 1, (unsigned char)r1);
	AIProcess_SetDoingCommand(apArg1->u300, 0);
	return 2;
	}
	return 0;
}
}   // namespace f4m_1403291d0

// @f4 0x1403292a0
// TESObjectACTI::SaveGame   tesobjectacti.cpp:575
namespace f4m_1403292b0 {
#pragma pack(push, 1)
struct Buffer_1403292b0 {
    char pad[0x1b];
    uint32_t flags;      // 0x1b (unaligned)
    bool HasFlag() const { return (flags >> 2) & 1; }
};
#pragma pack(pop)

class Sub_1403292b0 {
public:
    virtual void Sub00();
    virtual void Sub08();
    virtual void Sub10();
    virtual void Sub18();
    virtual void Sub20();
    virtual void Sub28();
    virtual void Sub30();
    virtual void Sub38();
    virtual void* GetValue();   // 0x40
};

class TESFlora;
void TESForm_SaveGame(TESFlora* self, Buffer_1403292b0* buffer);
void BGSSaveGameBuffer_SaveString(Buffer_1403292b0* buffer, void* value, int flag);

// src: RTTI (TESFlora, virtual slot 17)
class TESFlora {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Unknown78();
    virtual void Unknown80();
    char pad[0x68 - 8];
    Sub_1403292b0 sub;   // 0x68
    void TESObjectACTI_SaveGame(Buffer_1403292b0* buffer);
};

void TESFlora::TESObjectACTI_SaveGame(Buffer_1403292b0* buffer)
{
    TESForm_SaveGame(this, buffer);
    if (buffer->HasFlag())
        BGSSaveGameBuffer_SaveString(buffer, sub.GetValue(), 0);
}
}   // namespace f4m_1403292b0

// @f4 0x1403292f0
// TESObjectACTI::LoadGame   tesobjectacti.cpp:588
namespace f4m_140329300 {
struct Arg1;
struct Localm118;
struct Object;

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
};

struct Localm118
{
	char pad00[0x110];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x70];
	Member70_Object k70;
};

extern __declspec(thread) unsigned int etMemContextS;
void TESForm_LoadGame();
void BGSLoadGameBuffer_LoadStringA(Arg1*, void*);
void BGSLocalizedString_SetString(void*, void*);

void TESObjectACTI_LoadGame(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	TESForm_LoadGame();
	if (((unsigned char)(apArg1->u40 >> 2) & 1))
	{
	BGSLoadGameBuffer_LoadStringA(apArg1, &kLocalm118);
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x62;
	BGSLocalizedString_SetString(&apThis->k70, &kLocalm118);
	etMemContextS = v0;
	}
}
}   // namespace f4m_140329300

// @f4 0x140329380
// TESObjectACTI::IsWater   tesobjectacti.cpp:330
namespace f4m_140329390 {
struct Obj {
    char m_pad_0x0[0x138];
    void* m_value;
};

bool TESObjectACTI_IsWater(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140329390

// @f4 0x1403293a0
// TESObjectACTI::QReceiverData   tesobjectacti.cpp:374
namespace f4m_1403293b0 {
struct Object;
struct Value2;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned int& arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};


struct Value2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern HashTable0 DAT_1436e3e08;

void TESObjectACTI_QReceiverData(Object* apThis, Value2* apArg1)
{
	unsigned int v0 = apThis->u14;
	Value2* hv0;
	bool r0 = Get(DAT_1436e3e08, v0, hv0);
	if (r0)
		*apArg1 = *hv0;
}
}   // namespace f4m_1403293b0

// @f4 0x140329450
// TESObjectACTI::QRadioFrequency   tesobjectacti.cpp:388
namespace f4m_140329460 {
struct Entry_140329460
{
    uint32_t key;                     // 0x00
    char pad04[4];
    struct Value_140329460* value;    // 0x08
    Entry_140329460* next;            // 0x10: null when the slot is empty
};

struct Value_140329460
{
    char pad00[8];
    float amount;                     // 0x08
};

struct Owner_140329460
{
    char pad00[0x14];
    uint32_t id;                      // 0x14

    float TESObjectACTI_QRadioFrequency();
};

extern Entry_140329460* DAT_1436e3e30;
extern uint32_t DAT_1436e3e14;
extern Entry_140329460* DAT_1436e3e20;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static Entry_140329460* Find_140329460(Entry_140329460* sentinel, uint32_t mask, Entry_140329460* table, uint32_t hash, uint32_t key)
{
    Entry_140329460* result = 0;
    if (table)
    {
        Entry_140329460* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

float Owner_140329460::TESObjectACTI_QRadioFrequency()
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry_140329460* entry = Find_140329460(DAT_1436e3e20, DAT_1436e3e14, DAT_1436e3e30, hash, key);
    bool found = entry != 0;
    float result = 0.0f;
    if (found)
        result = entry->value->amount;
    if (found)
        return result;
    return 0.0f;
}
}   // namespace f4m_140329460

// @f4 0x1403294e0
// TESObjectACTI::QRadioVolume   tesobjectacti.cpp:404
namespace f4m_1403294f0 {
struct Value_1403294f0
{
    char pad00[0xc];
    float amount;                     // 0x0c
};

struct Entry_1403294f0
{
    uint32_t key;                     // 0x00
    char pad04[4];
    Value_1403294f0* value;           // 0x08
    Entry_1403294f0* next;            // 0x10: null when the slot is empty
};

struct Table_1403294f0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry_1403294f0* sentinel;        // 0x10
    uint64_t pad18;
    Entry_1403294f0* entries;         // 0x20
};

struct Owner_1403294f0
{
    char pad00[0x14];
    uint32_t id;                      // 0x14

    float TESObjectACTI_QRadioVolume();
};

extern Table_1403294f0 DAT_1436e3e10;
extern float DAT_142c48d60;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

inline Entry_1403294f0* Find_1403294f0(Table_1403294f0* table, Entry_1403294f0* entries, uint32_t hash, const uint32_t* key)
{
    Entry_1403294f0* result = 0;
    if (entries)
    {
        Entry_1403294f0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}


float Owner_1403294f0::TESObjectACTI_QRadioVolume()
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry_1403294f0* found = Find_1403294f0(&DAT_1436e3e10, DAT_1436e3e10.entries, hash, &key);
    Value_1403294f0* value = 0;
    bool ok = found != 0;
    if (ok)
        value = found->value;
    if (ok)
        return value->amount;
    return DAT_142c48d60;
}
}   // namespace f4m_1403294f0

// @f4 0x140329580
// TESObjectACTI::QRadioStartsActive   tesobjectacti.cpp:420
namespace f4m_140329590 {
// A 32-bit-key bucket of the global map.  src: reasoned name
struct MapEntry
{
    uint32_t  m_uiKey;     // +0x00
    uint32_t  m_uiPad04;
    void*     m_pValue;    // +0x08
    MapEntry* m_pNext;     // +0x10
};

// The global map's bucket array, bucket count and end sentinel.  src: reasoned name
extern "C" MapEntry* DAT_1436e3e30;
extern "C" uint32_t  DAT_1436e3e14;
extern "C" MapEntry* DAT_1436e3e20;

extern "C" void BSCRC32_GenerateCRC(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// An object that names a row of the global map by its id at +0x14.
// src: reasoned name
struct GameObject
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uiKey;      // +0x14
};

// The value a map row points at: its enabled flag sits at +0x10.
// src: reasoned name
struct MapValue
{
    uint8_t m_auGap00[0x10];
    bool    m_bEnabled;    // +0x10
};

// Walks one bucket chain and reports the matching bucket.  src: reasoned name
static __forceinline bool FindEntry(uint32_t uiHash, uint32_t uiKey, MapEntry** ppFound)
{
    MapEntry* pEntry = DAT_1436e3e30;
    MapEntry* pMatch = 0;
    if (pEntry != 0)
    {
        pEntry += (DAT_1436e3e14 - 1) & uiHash;
        if (pEntry != 0 && pEntry->m_pNext != 0)
        {
            do
            {
                if (pEntry->m_uiKey == uiKey)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->m_pNext;
            } while (pEntry != 0 && pEntry != DAT_1436e3e20);
        }
    }

    bool bFound = pMatch != 0;
    if (bFound)
        *ppFound = pMatch;
    return bFound;
}

// Returns the enabled flag of the row this object names, true when absent.
// src: reasoned name
bool TESObjectACTI_QRadioStartsActive(GameObject* self)
{
    uint32_t uiKey = self->m_uiKey;

    uint32_t uiHash;
    BSCRC32_GenerateCRC(&uiHash, uiKey, 0);

    MapEntry* pFound = 0;
    if (FindEntry(uiHash, uiKey, &pFound))
        return ((MapValue*)pFound->m_pValue)->m_bEnabled;

    return true;
}
}   // namespace f4m_140329590

// @f4 0x140329610
// TESObjectACTI::GetRadioDoesntPlayStatic   tesobjectacti.cpp:437
namespace f4m_140329620 {
struct Object;
struct Value1;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value1* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value1*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

struct Value1
{
	char pad00[0x11];
	unsigned char u11;
};

extern HashTable0 DAT_1436e3e08;

unsigned char TESObjectACTI_GetRadioDoesntPlayStatic(Object* apThis)
{
	unsigned int v0 = apThis->u14;
	Value1* hv0;
	bool r0 = Get(DAT_1436e3e08, v0, hv0);
	if (r0)
	{
	return (unsigned char)hv0->u11;
	}
	return 0;
}
}   // namespace f4m_140329620

// @f4 0x1403296a0
// TESObjectACTI::QRadioOutputOverride   tesobjectacti.cpp:455
namespace f4m_1403296b0 {
struct Object;
struct Value1;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value1* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value1*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

struct Value1
{
	unsigned __int64 u0;
};

extern HashTable0 DAT_1436e3e08;

unsigned __int64 TESObjectACTI_QRadioOutputOverride(Object* apThis)
{
	unsigned int v0 = apThis->u14;
	Value1* hv0;
	bool r0 = Get(DAT_1436e3e08, v0, hv0);
	if (r0)
	{
	return hv0->u0;
	}
	return 0;
}
}   // namespace f4m_1403296b0

// @f4 0x140329730
// TESObjectACTI::ClearStaticData   tesobjectacti.cpp:665
namespace f4m_140329740 {
class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
    ~BSFixedStringCS();
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};
class BGSKeyword;
class TESCondition;
namespace TESObjectACTIDefs { struct RadioReceiverData; }

extern void BSTScatterTableKernel_NoOpFunctor(const unsigned&, const BGSLocalizedString&);
extern void BSTScatterTableKernel_NoOpFunctor_2(const unsigned&, BGSKeyword* const&);

template<class K, class V> struct BSTScatterTableDefaultKVStorage { K key; V value; };
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, template<class,class> class Storage> struct BSTScatterTableEntry : Storage<K,V> {
    BSTScatterTableEntry* pNext;
};
template<class E> struct BSTScatterTableHeapAllocator { typedef E Entry; };
template<class K, class V, template<class,class> class Storage, class Hash, class A, int Minimum>
struct BSTScatterTableTraits { typedef typename A::Entry Entry; typedef V Value; };

class TESCondition {
public:
    ~TESCondition();
    static void operator delete(void* data) { MemoryManager::Instance().Deallocate(data, false); }
};
namespace TESObjectACTIDefs {
    struct RadioReceiverData {
        static void operator delete(void* data) { MemoryManager::Instance().Deallocate(data, false); }
    };
}
namespace BSContainer {
    template<class Key, class Value> class HashMapDeleter {
    public:
        void operator()(const Key&, Value const& value) const { delete value; }
    };
}
template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Value Value;
    unsigned tableState, uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    void* allocator;
    Entry* pTable;

    template<class F> void KillTable(F& aFunctor, bool abFreeMemory) {
        if (pTable) {
            Entry* entry = pTable;
            for (unsigned remaining = uiSize; remaining--; ++entry) {
                if (entry->pNext) {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->value.~Value();
                }
            }
            if (abFreeMemory) {
                Entry* storage = pTable;
                MemoryManager::Instance().Deallocate(storage, false);
                uiSize = 0;
                pTable = 0;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }
public:
    template<class F> __forceinline void Clear(F functor) { KillTable(functor, true); }
};
template<class V> struct ActivatorMap {
    typedef BSTScatterTableEntry<unsigned,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned>,BSTScatterTableHeapAllocator<Entry>,8> > Type;
};
extern ActivatorMap<BGSLocalizedString>::Type DAT_1436e3db0;
extern ActivatorMap<BGSKeyword*>::Type DAT_1436e3de0;
extern ActivatorMap<TESObjectACTIDefs::RadioReceiverData*>::Type DAT_1436e3e10;
extern ActivatorMap<TESCondition*>::Type DAT_1436e3e40;

class TESObjectACTI {
public:
    static void ClearStaticData();
};

// src: PC_PDB_2019 0x140329740
void TESObjectACTI::ClearStaticData() {
    DAT_1436e3db0.Clear(BSTScatterTableKernel_NoOpFunctor);
    DAT_1436e3de0.Clear(BSTScatterTableKernel_NoOpFunctor_2);
    DAT_1436e3e10.Clear(BSContainer::HashMapDeleter<unsigned, TESObjectACTIDefs::RadioReceiverData*>());
    DAT_1436e3e40.Clear(BSContainer::HashMapDeleter<unsigned, TESCondition*>());
}
}   // namespace f4m_140329740

// @f4 0x140329950
// <lambda_4eb2ea2ac9f7c20820e699e3da0db890>::operator()   aiprocess.h:1380
namespace f4m_140329960 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4eb2ea2a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140329960

// @f4 0x140329980
// <lambda_5cb748445ab60b8b1e1c971376c91e6c>::operator()   aiprocess.h:1395
namespace f4m_140329990 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5cb74844_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140329990

// @f4 0x1403299a0
// GetComponentsTESObjectACTI   tesobjectacti.cpp:55
namespace f4m_1403299b0 {
struct FormSubobjectOwner_1403299b0 {
    uint8_t unk000[0x68];
    uint8_t fltrData[0x10];     
    uint8_t smmcData[0x40];     
    uint8_t unk0b8[0x18];
    uint8_t unk0d0[0x20];
    uint8_t unk0f0[0x10];
    uint8_t unk100[0x10];
    uint8_t unk110[0x10];
};

uint8_t* GetComponentsTESObjectACTI_f(FormSubobjectOwner_1403299b0* owner, uint32_t tag)
{
    uint8_t* result = 0;
    if (tag == 0x4e4c4643) {
        if (owner != 0)
            result = owner->fltrData;
    } else if (tag == 0x534d4d43) {
        if (owner != 0)
            result = owner->smmcData;
    } else if (tag == 0x464f4443) {
        if (owner != 0)
            result = owner->unk0b8;
    } else if (tag == 0x44574b43) {
        if (owner != 0)
            result = owner->unk0d0;
    } else if (tag == 0x53525043) {
        if (owner != 0)
            result = owner->unk0f0;
    } else if (tag == 0x524c4643) {
        if (owner != 0)
            result = owner->unk100;
    } else if (tag == 0x52544e43) {
        if (owner != 0)
            result = owner->unk110;
    }
    return result;
}
}   // namespace f4m_1403299b0

// @f4 0x140329a40
// `anonymous namespace'::PlaySoundAtActi   tesobjectacti.cpp:476
namespace f4m_140329a50 {
extern BSFixedString FixedStrings_strAttachSound;

class NiAVObject
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    char pad08[0x98];
    NiPoint3 world;                     // 0xa0
};

class BGSSoundDescriptorForm;

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;
    char pad08[0xc8];
    NiPoint3 position;                  // 0xd0
};

namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* sound, uint32_t id, const NiPoint3* position, NiAVObject* object);
}

// src: PC_PDB_2019 0x140329a50
void PlaySoundAtActi(const BGSSoundDescriptorForm& arSoundForm, const TESObjectREFR& arActiRef)
{
    NiAVObject* node = arActiRef.Get3D();
    NiAVObject* found = node ? node->GetObjectByName(FixedStrings_strAttachSound) : 0;
    node = found ? found : node;
    const NiPoint3* position = node ? &node->world : &arActiRef.position;
    BGSAudio::PlayOneShot(&arSoundForm, 0, position, node);
}
}   // namespace f4m_140329a50

// @f4 0x140329ad0
// <lambda_f65b16e3927e11d68d0f0db85f1e8183>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140329ae0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f65b16e3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140329ae0

// @f4 0x140329b50
// <lambda_e6ed76d18fc682e2cd28135b7bd5bf30>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140329b60 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e6ed76d1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140329b60

// @f4 0x140329be0
// <lambda_c72a8852a8737289afa52fa2bb0141e4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140329bf0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c72a8852_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140329bf0

// @f4 0x140329c00
// <lambda_c72a8852a8737289afa52fa2bb0141e4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140329c10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c72a8852(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140329c10

// @f4 0x140329c50
// <lambda_108f7b0b7bb2487e0ffce0004fd19eee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140329c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_108f7b0b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140329c60

// @f4 0x140329ca0
// <lambda_108f7b0b7bb2487e0ffce0004fd19eee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140329cb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_108f7b0b(ManagedObject* const& object)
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
}   // namespace f4m_140329cb0

// @f4 0x140329d40
// <lambda_afa4033bcffea9274e8017b5fe0493a2>::operator()   aiprocess.h:1441
namespace f4m_140329d50 {
class TESForm;
class FormEntryArray;

struct FormEntry140329d50 {
    TESForm* form;
};

struct FormTypeCollector140329d50 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140329d50* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140329d50(FormTypeCollector140329d50* collector, const FormEntry140329d50& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140329d50

// @f4 0x140329d80
// <lambda_bb5420f377096d575abbff5418e44559>::operator()   aiprocess.h:1453
namespace f4m_140329d90 {
void BSTArray_Add_2(void* apArg1);

int lambda_bb5420f3_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140329d90

// @f4 0x140329dc0
// <lambda_11375f0b6b4d9f56f66f0c78563f69e0>::operator()   aiprocess.h:1441
namespace f4m_140329dd0 {
struct Form_140329dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140329dd0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140329dd0** form);

struct Functor_140329dd0
{
    const uint8_t* formType;
    Collector_140329dd0** collector;

    uint32_t operator()(Form_140329dd0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_11375f0b_op_call(Functor_140329dd0* self, Form_140329dd0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140329dd0

// @f4 0x140329e70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:606
namespace f4m_140329e80 {
struct ScatterTableEntry140329e80
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140329e80* next;
};

struct ScatterTable140329e80
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140329e80* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140329e80(ScatterTable140329e80* table, ScatterTableEntry140329e80* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140329e80* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140329e80* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140329e80* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140329e80

// @f4 0x140329f40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_140329f50 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
};

uint32_t BSTScatterTableKernel_ConditionalRemoveAt(LookupTable* table, Entry* entries, uint32_t hash,
    const uint32_t& key, void** const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        Entry* entry = &entries[size_t(table->capacity - 1) & size_t(hash)];
        if (entry->next)
        {
            const uint32_t wanted = key;
            Entry* previous = 0;
            do
            {
                if (entry->key == wanted)
                {
                    removed = true;
                    *removedValue = entry->value;
                    Entry* next = entry->next;
                    Entry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_140329f50

// @f4 0x14032a010
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:606
namespace f4m_14032a020 {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue14032a020 { void* data; };
extern void BSFixedStringCS_dtor(ScatterTableValue14032a020* value);

struct ScatterTableEntry14032a020
{
    uint32_t key;
    ScatterTableValue14032a020 value;
    ScatterTableEntry14032a020* next;
};

struct ScatterTable14032a020
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14032a020* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14032a020(ScatterTable14032a020* table, ScatterTableEntry14032a020* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14032a020* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14032a020* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14032a020* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                    } else {
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14032a020

// @f4 0x14032a110
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:342
namespace f4m_14032a120 {
struct Form;
struct FormEntry
{
    uint32_t id;
    Form* form;
    FormEntry* next;
};

struct FormTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const FormEntry* chainEnd;

    const FormEntry* Find(const FormEntry* entries, uint32_t hash, const uint32_t& id) const
    {
        const FormEntry* found = 0;
        if (entries)
        {
            const size_t bucket = static_cast<size_t>(hash) & (capacity - 1);
            const FormEntry* entry = entries + bucket;
            if (entry && entry->next)
            {
                do
                {
                    if (entry->id == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt(const FormTable* table, const FormEntry* entries, uint32_t hash,
                   const uint32_t& id, Form*& form)
{
    const FormEntry* found = table->Find(entries, hash, id);
    const bool success = found != 0;
    if (success)
        form = found->form;
    return success;
}
}   // namespace f4m_14032a120

// @f4 0x14032a180
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_14032a190 {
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
}   // namespace f4m_14032a190

// @f4 0x14032a1f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:342
namespace f4m_14032a200 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSFixedStringCS_op_assign(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_3(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSFixedStringCS_op_assign(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_14032a200

// @f4 0x14032a330
// TESForm::InitItemTT<TESWaterForm,TESForm::DefaultFormIDResolver<TESWaterForm> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWaterForm_DEFINED")
namespace f4m_14032a340 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWaterForm_DEFINED
#define F4_FORM_REFERENCE_TESWaterForm_DEFINED
class TESWaterForm : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESWaterForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESWaterForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14032a340
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWaterForm_DEFINED")

// @f4 0x14032a3b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_14032a3c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

typedef void (*ClearEntry)(TableEntry* entry, void** value);

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_KillTable(HashTable* table, ClearEntry clearEntry, bool freeEntries)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                clearEntry(entry, &entry->value);
                entry->next = 0;
            }
        }
        if (freeEntries)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeIndex = table->capacity;
}
}   // namespace f4m_14032a3c0

// @f4 0x14032a470
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032a480 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14032a480
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032a530
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032a540 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_3(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14032a540
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032a5f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
namespace f4m_14032a600 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct HashMapValue_14032a600 {
    uint64_t data;
};

void BSFixedStringCS_dtor(HashMapValue_14032a600* value);

struct HashMapEntry_14032a600 {
    uint64_t key;
    HashMapValue_14032a600 value;
    HashMapEntry_14032a600* next;
};

struct HashMap_14032a600 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry_14032a600* sentinel;
    HashMapEntry_14032a600* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry_14032a600* entry, HashMapValue_14032a600* value);

void BSTScatterTableBase_KillTable_4(HashMap_14032a600* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry_14032a600* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry_14032a600* block = map->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_14032a600

// @f4 0x14032a6d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_14032a6e0 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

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

namespace TESObjectACTIDefs {
// src: PC_PDB_2019
struct RadioReceiverData {
    static void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

namespace BSContainer {
// Deletes the value of every entry.  src: PC_PDB_2019
template <class Key, class Value>
class HashMapDeleter {
public:
    void operator()(const Key&, const Value& value) const { delete value; }
};
}

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x14032a6e0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<unsigned int, TESObjectACTIDefs::RadioReceiverData*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<unsigned int, TESObjectACTIDefs::RadioReceiverData*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    BSContainer::HashMapDeleter<unsigned int, TESObjectACTIDefs::RadioReceiverData*>& functor, bool freeEntries);
}   // namespace f4m_14032a6e0

// @f4 0x14032a7b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_14032a7c0 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void TESCondition_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_5(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        TESCondition_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14032a7c0

// @f4 0x14032a8b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:438
namespace f4m_14032a8c0 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14032a8c0

// @f4 0x14032aa20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_14032aa30 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14032aa30

// @f4 0x14032ab90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_14032aba0 {
struct FixedStr_1401b4d80 { void* pData; };
extern "C" {
void BSFixedStringCS_ctor(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
void BSFixedStringCS_op_assign(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
}

struct ScatterEntry_1401b4d80;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1401b4d80* dst, ScatterEntry_1401b4d80* next, const uint32_t* key, const FixedStr_1401b4d80* value);

struct ScatterEntry_1401b4d80 {
    uint32_t key;
    FixedStr_1401b4d80 value;
    ScatterEntry_1401b4d80* next;
    __forceinline ScatterEntry_1401b4d80(ScatterEntry_1401b4d80* nextEntry, const uint32_t& newKey, const FixedStr_1401b4d80& newValue) {
        key = newKey;
        BSFixedStringCS_ctor(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1401b4d80;
extern ScatterEntry_1401b4d80* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1401b4d80* table, ScatterEntry_1401b4d80* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401b4d80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401b4d80* sentinel;
    bool BSTScatterTableKernel_SetAt_3(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value);
};

// src: PC_PDB_2019 0x1401b4d80
bool ScatterTable_1401b4d80::BSTScatterTableKernel_SetAt_3(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401b4d80* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401b4d80(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401b4d80* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401b4d80* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1401b4d80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4d80), entry, sizeof(ScatterEntry_1401b4d80));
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
}   // namespace f4m_14032aba0

// @f4 0x14032ad00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:1058
namespace f4m_14032ad10 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14032ad10

// @f4 0x14032ad90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_14032ada0 {
struct FormEntry;
struct FormKeyPolicy;
struct FormInsertPolicy;

struct FormTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FormEntry* chainEnd;
    void* allocator;
    FormEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(FormTable* table, FormEntry* entries, uint32_t hash,
                   const uint32_t* formId, const FormKeyPolicy* keyPolicy,
                   const FormInsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_2(FormTable* table);

void BSTScatterTableBase_SetAtImpl_2(FormTable* table, const uint32_t* formId,
                   const FormKeyPolicy* keyPolicy, const FormInsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, *formId, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, formId, keyPolicy, insertPolicy))
        BSTScatterTableBase_Rehash_2(table);
}
}   // namespace f4m_14032ada0

// @f4 0x14032ae20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_14032ae30 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_14032ae30

// @f4 0x14032b150
// BSTScatterTableDefaultKVStorage<unsigned int,BGSLocalizedString>::BSTScatterTableDefaultKVStorage<unsigned int,BGSLocalizedString>   bstscattertable.h:1611
namespace f4m_14032b160 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedStringCS_ctor(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTScatterTableDefaultKVStorage_ctor(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedStringCS_ctor((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_14032b160

// @f4 0x14032b1c0
// BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14032b1d0 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor(void*, unsigned __int64);

Object* BSTScatterTableEntry_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = apArg2->u0;
	BSFixedStringCS_ctor(&apThis->k8, auiArg3);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_14032b1d0

// @f4 0x14032b2c0
// ConcreteFormFactory<TESObjectACTI,27>::ConcreteFormFactory<TESObjectACTI,27>   tesform.h:206
namespace f4m_14032b2d0 {
class TESForm;
class TESObjectACTI;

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
ConcreteFormFactory<TESObjectACTI, 27>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(27, this);
}
}   // namespace f4m_14032b2d0

// @f4 0x14032b460
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:1024
namespace f4m_14032b470 {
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

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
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
}   // namespace f4m_14032b470

// @f4 0x14032b520
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1024
namespace f4m_14032b530 {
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
void BSTScatterTableBase_dtor_2(Collection* object)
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
}   // namespace f4m_14032b530

// @f4 0x14032b5e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1024
namespace f4m_14032b5f0 {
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

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->owner);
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
}   // namespace f4m_14032b5f0

// @f4 0x14032b6a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_14032b6b0 {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_4(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedStringCS_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_14032b6b0

// @f4 0x14032b860
// ConcreteFormFactory<TESObjectACTI,27>::~ConcreteFormFactory<TESObjectACTI,27>   tesform.h:207
namespace f4m_14032b870 {
class TESForm;
class TESObjectACTI;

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
ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(27);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14032b870

// @f4 0x14032b890
// ConcreteObjectFormFactory<TESObjectACTI,27,0,3>::~ConcreteObjectFormFactory<TESObjectACTI,27,0,3>
namespace f4m_14032b8a0 {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DAT_142c7acd8[];

uint64_t ConcreteObjectFormFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7acd8);
    IFormFactory_UnregisterFormFactory(0x1b);
    return IFormFactory_dtor(arg1);
}
}   // namespace f4m_14032b8a0

// @f4 0x14032b910
// TESForm::DefaultFormIDResolver<TESWaterForm>::operator()   tesform.h:1147
namespace f4m_14032b920 {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d1368[];
extern unsigned char DAT_1436cb140[];

uint64_t TESForm_DefaultFormIDResolver_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1368), 0);
    return callResult2;
}
}   // namespace f4m_14032b920

// @f4 0x14032b940
// BSContainer::HashMapDeleter<unsigned int,TESObjectACTIDefs::RadioReceiverData *>::operator()   bsthashmaputils.h:36
namespace f4m_14032b950 {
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
}   // namespace f4m_14032b950

// @f4 0x14032b990
// BSContainer::HashMapDeleter<unsigned int,TESCondition *>::operator()   bsthashmaputils.h:36
namespace f4m_14032b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESCondition_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        TESCondition_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_14032b9a0

// @f4 0x14032ba70
// BSTScatterTableEntry<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14032ba80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ObjectLink
{
    void* vtable;
    void* owner;
    void* target;
};

ObjectLink* BSTScatterTableEntry_scalar_deleting_destructor(ObjectLink* link, unsigned int flags)
{
    link->target = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, link, false);
    }
    return link;
}
}   // namespace f4m_14032ba80

// @f4 0x14032bac0
// BSTScatterTableEntry<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14032bad0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, BGSKeyword*>: one slot of the hash table.
struct UintBGSKeywordEntry {
    uint32_t key;
    void* value;
    UintBGSKeywordEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSKeywordEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSKeywordEntry* UintBGSKeywordEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14032bad0

// @f4 0x14032bb10
// BSTScatterTableEntry<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14032bb20 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESConditionEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESConditionEntry* UintTESConditionEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14032bb20

// @f4 0x14032bb60
// BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14032bb70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14032bb70

// @f4 0x14032bbd0
// ConcreteFormFactory<TESObjectACTI,27>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14032bbe0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectACTI;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectACTI, 27>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectACTI, 27>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032bbe0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032bc40
// ConcreteObjectFormFactory<TESObjectACTI,27,0,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14032bc50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectACTI;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectACTI, 27>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectACTI, 27>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032bc50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032bcb0
// TESCondition::`scalar deleting destructor'
namespace f4m_14032bcc0 {
struct ManagedObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESCondition_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* TESCondition_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    TESCondition_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032bcc0

// @f4 0x14032bd10
// TESObjectACTI::`scalar deleting destructor'
namespace f4m_14032bd20 {
class TESObjectACTI;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESObjectACTI_dtor(TESObjectACTI*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

TESObjectACTI* TESObjectACTI_scalar_deleting_destructor(TESObjectACTI* activator, uint32_t deleteFlags)
{
    TESObjectACTI_dtor(activator);
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, activator, false);
    }
    return activator;
}
}   // namespace f4m_14032bd20

// @f4 0x14032bd70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14032bd80 {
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

// BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>: one slot of the hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntry {
    uint32_t key;
    void* value;
    UintTESObjectACTIDefs_RadioReceiverDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>>
struct UintTESObjectACTIDefs_RadioReceiverDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESObjectACTIDefs_RadioReceiverDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESObjectACTIDefs_RadioReceiverDataEntry), 0, false);
}
}   // namespace f4m_14032bd80

// @f4 0x14032bdc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14032bdd0 {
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

// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESCondition*>>
struct UintTESConditionEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESConditionEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESConditionEntry), 0, false);
}
}   // namespace f4m_14032bdd0

// @f4 0x14032be10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14032be20 {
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

// BSTScatterTableEntry<uint, BGSLocalizedString>: one slot of the hash table.
struct UintBGSLocalizedStringEntry {
    uint32_t key;
    void* value;
    UintBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSLocalizedString>>
struct UintBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSLocalizedStringEntryAllocator::BSTScatterTableHeapAllocator_Allocate_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSLocalizedStringEntry), 0, false);
}
}   // namespace f4m_14032be20

// @f4 0x14032bf00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_14032bf10 {
uint64_t BSFixedStringCS_ctor(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1) = value151;
        BSFixedStringCS_ctor((arg1 + 8), arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace f4m_14032bf10

// @f4 0x14032bf40
// ConcreteFormFactory<TESObjectACTI,27>::Create   tesform.h:210
namespace f4m_14032bf50 {
class MemoryManager;
class TESObjectACTI;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectACTI* TESObjectACTI_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectACTI, static_cast<ENUM_FORM_ID>(27)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectACTI* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectACTI* ConcreteFormFactory<TESObjectACTI, static_cast<ENUM_FORM_ID>(27)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x148;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectACTI_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14032bf50

// @f4 0x14032bf90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14032bfa0 {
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
}   // namespace f4m_14032bfa0

// @f4 0x14032bfd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14032bfe0 {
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
}   // namespace f4m_14032bfe0

// @f4 0x14032c010
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14032c020 {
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
}   // namespace f4m_14032c020

// @f4 0x14032c050
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14032c060 {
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
}   // namespace f4m_14032c060

// @f4 0x14032c120
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:301
namespace f4m_14032c130 {
// One entry of the hash map: key, value, chain link.
struct Entry14032c130 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14032c130* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14032c130 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14032c130* sentinel;   // 10 (end of chain)

    Entry14032c130* BSTScatterTableKernel_GetAt_4(Entry14032c130* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14032c130* ScatterTable14032c130::BSTScatterTableKernel_GetAt_4(Entry14032c130* entries, uint32_t hash, const uint32_t& key)
{
    Entry14032c130* result = NULL;
    if (entries != NULL)
    {
        Entry14032c130* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14032c130

// @f4 0x14032c180
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_14032c190 {
struct StringEntry
{
    uint32_t key;
    const wchar_t* text;
    StringEntry* next;
};

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    StringEntry* endOfChain;
};

StringEntry* BSTScatterTableKernel_GetAt_5(const WideStringTable* table, StringEntry* entries,
    uint32_t hash, const uint32_t& key)
{
    StringEntry* found = 0;
    if (entries)
    {
        StringEntry* entry = entries + (size_t(table->capacity - 1) & size_t(hash));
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
            } while (entry && entry != table->endOfChain);
        }
    }
    return found;
}
}   // namespace f4m_14032c190

// @f4 0x14032c1e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:301
namespace f4m_14032c1f0 {
// One entry of the hash map: key, value, chain link.
struct Entry14032c1f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14032c1f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14032c1f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14032c1f0* sentinel;   // 10 (end of chain)

    Entry14032c1f0* BSTScatterTableKernel_GetAt_6(Entry14032c1f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14032c1f0* ScatterTable14032c1f0::BSTScatterTableKernel_GetAt_6(Entry14032c1f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry14032c1f0* result = NULL;
    if (entries != NULL)
    {
        Entry14032c1f0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14032c1f0

// @f4 0x14032c240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:1133
namespace f4m_14032c250 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14032c250

// @f4 0x14032c2d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_14032c2e0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14032c2e0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14032c2e0* next;
};

struct HashMap_14032c2e0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14032c2e0* sentinel;
    uint64_t unk18;
    HashMapEntry_14032c2e0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_14032c2e0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_14032c2e0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14032c2e0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14032c2e0

// @f4 0x14032c360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_14032c370 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedStringCS_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_3(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedStringCS_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_14032c370

// @f4 0x14032c400
// ConcreteFormFactory<TESObjectACTI,27>::GetFormID   tesform.h:219
namespace f4m_14032c410 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectACTI factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectACTIFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1b);
}
}   // namespace f4m_14032c410

// @f4 0x14032c410
// ConcreteFormFactory<TESObjectACTI,27>::GetFormName   tesform.h:215
namespace f4m_14032c420 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14032c420

// @f4 0x14032c420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:236
namespace f4m_14032c430 {
// BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>: one slot of the hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntry {
    uint32_t key;
    void* value;
    UintTESObjectACTIDefs_RadioReceiverDataEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESObjectACTIDefs::RadioReceiverData*: the counts of a hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESObjectACTIDefs_RadioReceiverDataEntry* BSTScatterTableKernel_GetNewEntry(UintTESObjectACTIDefs_RadioReceiverDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESObjectACTIDefs_RadioReceiverDataEntry* UintTESObjectACTIDefs_RadioReceiverDataEntryKernel::BSTScatterTableKernel_GetNewEntry(UintTESObjectACTIDefs_RadioReceiverDataEntry* entries)
{
    UintTESObjectACTIDefs_RadioReceiverDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14032c430

// @f4 0x14032c480
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_14032c490 {
// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESCondition*: the counts of a hash table.
struct UintTESConditionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESConditionEntry* BSTScatterTableKernel_GetNewEntry_2(UintTESConditionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESConditionEntry* UintTESConditionEntryKernel::BSTScatterTableKernel_GetNewEntry_2(UintTESConditionEntry* entries)
{
    UintTESConditionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14032c490

// @f4 0x14032c4e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_14032c4f0 {
// BSTScatterTableEntry<uint, BGSLocalizedString>: one slot of the hash table.
struct UintBGSLocalizedStringEntry {
    uint32_t key;
    void* value;
    UintBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSLocalizedString: the counts of a hash table.
struct UintBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSLocalizedStringEntry* BSTScatterTableKernel_GetNewEntry_3(UintBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSLocalizedStringEntry* UintBGSLocalizedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_3(UintBGSLocalizedStringEntry* entries)
{
    UintBGSLocalizedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14032c4f0

// @f4 0x14032c540
// ConcreteObjectFormFactory<TESObjectACTI,27,0,3>::GetObjectCategory   tesform.h:235
namespace f4m_14032c550 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectACTI factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectACTIFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_14032c550

// @f4 0x14032c550
// ConcreteObjectFormFactory<TESObjectACTI,27,0,3>::GetObjectName   tesform.h:233
namespace f4m_14032c560 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14032c560

// @f4 0x14032c560
// ConcreteObjectFormFactory<TESObjectACTI,27,0,3>::GetObjectType   tesform.h:234
namespace f4m_14032c570 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI and CommonLibF4, activator factory GetObjectType, slot 5.
// The activator factory specializes the object-type template argument to zero.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0);
}
}   // namespace f4m_14032c570

// @f4 0x14032c570
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:217
namespace f4m_14032c580 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c580

// @f4 0x14032c590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:215
namespace f4m_14032c5a0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_2(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c5a0

// @f4 0x14032c5b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:217
namespace f4m_14032c5c0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_3(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c5c0

// @f4 0x14032c5d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:215
namespace f4m_14032c5e0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_4(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c5e0

// @f4 0x14032c5f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:217
namespace f4m_14032c600 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_5(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c600

// @f4 0x14032c610
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:215
namespace f4m_14032c620 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_6(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c620

// @f4 0x14032c630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:213
namespace f4m_14032c640 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14032c640

// @f4 0x14032c640
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:213
namespace f4m_14032c650 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14032c650

// @f4 0x14032c650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:213
namespace f4m_14032c660 {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_3(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_3(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_14032c660

// @f4 0x14032c660
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:701
namespace f4m_14032c670 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14032c670

// @f4 0x14032c680
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:701
namespace f4m_14032c690 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14032c690 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14032c690 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_14032c690* a_entries);
};

void Table_14032c690::BSTScatterTableKernel_InitializeTable_2(Entry_14032c690* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14032c690

// @f4 0x14032c6a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:701
namespace f4m_14032c6b0 {
// BSTScatterTableKernel_InitializeTable_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14032c6b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14032c6b0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_3(Entry_14032c6b0* a_entries);
};

void Table_14032c6b0::BSTScatterTableKernel_InitializeTable_3(Entry_14032c6b0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14032c6b0

// @f4 0x14032c6c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:148
namespace f4m_14032c6d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14032c6d0

// @f4 0x14032c6d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:148
namespace f4m_14032c6e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14032c6e0

// @f4 0x14032c6e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_14032c6f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14032c6f0

// @f4 0x14032c6f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_14032c700 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14032c700

// @f4 0x14032c700
// FixedStrings::QAttachSound   globalfunc.h:526
namespace f4m_14032c710 {
// src: reasoned name

extern unsigned char FixedStrings_strAttachSound[];

void* FixedStrings_QAttachSound()
{
    return FixedStrings_strAttachSound;
}
}   // namespace f4m_14032c710

// @f4 0x14032c710
// TESObjectACTI::QIsRadio   tesobjectacti.h:235
namespace f4m_14032c720 {
struct Object;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
};



unsigned int TESObjectACTI_QIsRadio(Object* apThis)
{

	return (apThis->u140 >> 4) & 1;
}
}   // namespace f4m_14032c720

// @f4 0x14032c720
// BSTScatterTableDefaultKVStorage<unsigned int,TESObjectACTIDefs::RadioReceiverData *>::QKey   bstscattertable.h:1615
namespace f4m_14032c730 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_14032c730

// @f4 0x14032c730
// BSTScatterTableDefaultKVStorage<unsigned int,BGSKeyword *>::QKey   bstscattertable.h:1615
namespace f4m_14032c740 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_14032c740

// @f4 0x14032c740
// BSTScatterTableDefaultKVStorage<unsigned int,TESCondition *>::QKey   bstscattertable.h:1615
namespace f4m_14032c750 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_14032c750

// @f4 0x14032c750
// BSTScatterTableDefaultKVStorage<unsigned int,BGSLocalizedString>::QKey   bstscattertable.h:1615
namespace f4m_14032c760 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_4(void* self) { return self; }
}   // namespace f4m_14032c760

// @f4 0x14032c760
// BSTScatterTableEntry<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14032c770 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14032c770

// @f4 0x14032c770
// BSTScatterTableEntry<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14032c780 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_14032c780

// @f4 0x14032c780
// BSTScatterTableEntry<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14032c790 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_14032c790

// @f4 0x14032c790
// BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14032c7a0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_4(void* self) { return self; }
}   // namespace f4m_14032c7a0

// @f4 0x14032c7a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:163
namespace f4m_14032c7b0 {
// src: reasoned name

extern unsigned char DAT_1436e3e70[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e3e70;
}
}   // namespace f4m_14032c7b0

// @f4 0x14032c7b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:163
namespace f4m_14032c7c0 {
// src: reasoned name

extern unsigned char DAT_1436e3e6c[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436e3e6c;
}
}   // namespace f4m_14032c7c0

// @f4 0x14032c7c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:163
namespace f4m_14032c7d0 {
// src: reasoned name

extern unsigned char DAT_1436e3e74[];

void* BSTScatterTableKernel_QTerminatorAddr_3()
{
    return DAT_1436e3e74;
}
}   // namespace f4m_14032c7d0

// @f4 0x14032c7d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:163
namespace f4m_14032c7e0 {
// src: reasoned name

extern unsigned char DAT_1436e3e68[];

void* BSTScatterTableKernel_QTerminatorAddr_4()
{
    return DAT_1436e3e68;
}
}   // namespace f4m_14032c7e0

// @f4 0x14032c7e0
// BSTScatterTableDefaultKVStorage<unsigned int,TESObjectACTIDefs::RadioReceiverData *>::QValue   bstscattertable.h:1616
namespace f4m_14032c7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c7f0

// @f4 0x14032c7f0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSKeyword *>::QValue   bstscattertable.h:1616
namespace f4m_14032c800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c800

// @f4 0x14032c800
// BSTScatterTableDefaultKVStorage<unsigned int,TESCondition *>::QValue   bstscattertable.h:1616
namespace f4m_14032c810 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c810

// @f4 0x14032c810
// BSTScatterTableDefaultKVStorage<unsigned int,BGSLocalizedString>::QValue   bstscattertable.h:1616
namespace f4m_14032c820 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c820

// @f4 0x14032c820
// BSTScatterTableEntry<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14032c830 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c830

// @f4 0x14032c830
// BSTScatterTableEntry<unsigned int,BGSKeyword *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14032c840 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c840

// @f4 0x14032c840
// BSTScatterTableEntry<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14032c850 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c850

// @f4 0x14032c850
// BSTScatterTableEntry<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14032c860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c860

// @f4 0x14032c860
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032c870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14032c870
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032c970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032c980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_5(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14032c980
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032ca80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032ca90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_6(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14032ca90
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032cb90
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSLocalizedString,BSTDefaultScatterTable<unsigned int,BGSLocalizedString> > >::Remove   bsthashmap.h:238
namespace f4m_14032cba0 {
struct UnkMap_14032cba0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14032cba0
{
    uint64_t unk00;
    UnkMap_14032cba0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14032cba0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_14032cba0* a_this, const uint32_t* a_key)
{
    UnkMap_14032cba0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14032cba0

// @f4 0x14032cbe0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:691
namespace f4m_14032cbf0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, hash, key, removed);
}
}   // namespace f4m_14032cbf0

// @f4 0x14032cc00
// BSTHashMapBase<BSTHashMapTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTDefaultScatterTable<unsigned int,TESObjectACTIDefs::RadioReceiverData *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14032cc10 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_14032cc10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_3(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_14032cc10
{
	void*           vtbl;   // 00
	Table_14032cc10 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_14032cc10::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_14032cc10* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_3(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cc10

// @f4 0x14032cc60
// BSTHashMapBase<BSTHashMapTraits<unsigned int,TESCondition *,BSTDefaultScatterTable<unsigned int,TESCondition *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14032cc70 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_14032cc70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_14032cc70
{
	void*           vtbl;   // 00
	Table_14032cc70 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_14032cc70::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_14032cc70* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cc70

// @f4 0x14032ccc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:681
namespace f4m_14032ccd0 {
void BSTScatterTableKernel_ConditionalRemoveAt_3(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_3(object, source, count, context, copy);
}
}   // namespace f4m_14032ccd0

// @f4 0x14032ccf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_14032cd00 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_2(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt(object, source, count, context, copy);
}
}   // namespace f4m_14032cd00

// @f4 0x14032cd20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:1150
namespace f4m_14032cd30 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_14032cd30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_3(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_14032cd30::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_14032cd30* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_3(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cd30

// @f4 0x14032cd80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1150
namespace f4m_14032cd90 {
// BSTScatterTableBase_RemoveAtImpl_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_14032cd90
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value);
};

void Table_14032cd90::BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value)
{
	Table_14032cd90* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cd90

// @f4 0x14032cde0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1159
namespace f4m_14032cdf0 {
struct Bucket;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    bool BSTScatterTableKernel_ConditionalRemoveAt_2(Bucket* storage, uint32_t hash, const uint32_t& key, bool* movedEntry);
    bool BSTScatterTableBase_RemoveImpl(const uint32_t& key);
};

bool WideStringTable::BSTScatterTableBase_RemoveImpl(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    bool movedEntry;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(buckets, hash, key, &movedEntry);
}
}   // namespace f4m_14032cdf0

// @f4 0x14032ce70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloca   bstscattertable.h:370
namespace f4m_14032ce80 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14032ce80

// @f4 0x14032cfc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_14032cfd0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14032cfd0

// @f4 0x14032d110
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_14032d120 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14032d120

// @f4 0x14032d260
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESObjectACTIDefs::RadioReceiverData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:1077
namespace f4m_14032d270 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14032d270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14032d270* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14032d270* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_14032d270* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14032d270

// @f4 0x14032d2f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_14032d300 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14032d300
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14032d300* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_14032d300* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14032d300* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_14032d300

// @f4 0x14032d380
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_14032d390 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14032d390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14032d390* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_14032d390* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14032d390* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_14032d390

// @f4 0x1429c4b40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c4b50 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429c4b50

// @f4 0x1429c4b70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c4b80 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c4b80

// @f4 0x1429c4b80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c4b90 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c4b90

// @f4 0x1429c4b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c4ba0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c4ba0

// @f4 0x1429c4ba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c4bb0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c4bb0

// @f4 0x1429c4bb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c4bc0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c4bc0

// @f4 0x1429c4bc0
// `anonymous namespace'::`dynamic initializer for 'AltActivateTextMap''   tesobjectacti.cpp:87
namespace f4m_1429c4bd0 {
extern uint8_t destroy_AltActivateTextMap;
void* atexit_f(void*);

void* init_AltActivateTextMap(void) {
    return atexit_f(&destroy_AltActivateTextMap);
}
}   // namespace f4m_1429c4bd0

// @f4 0x1429c4bd0
// `anonymous namespace'::`dynamic initializer for 'ConditionsMap''   tesobjectacti.cpp:90
namespace f4m_1429c4be0 {
extern uint8_t destroy_ConditionsMap;
void* atexit_f(void*);

void* init_ConditionsMap(void) {
    return atexit_f(&destroy_ConditionsMap);
}
}   // namespace f4m_1429c4be0

// @f4 0x1429c4be0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c4bf0 {
extern float DEG_1_f;
extern const float DAT_142c494e8;
extern float DEG_15_f;

// Static initialiser: derives one value from another by a constant scale.
void init_DEG_15()
{
    DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c4bf0

// @f4 0x1429c4c00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c4c10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c4c10

// @f4 0x1429c4c20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c4c30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c4c30

// @f4 0x1429c4c30
// `anonymous namespace'::`dynamic initializer for 'KeywordMap''   tesobjectacti.cpp:88
namespace f4m_1429c4c40 {
extern uint8_t destroy_KeywordMap;
void* atexit_f(void*);

void* init_KeywordMap(void) {
    return atexit_f(&destroy_KeywordMap);
}
}   // namespace f4m_1429c4c40

// @f4 0x1429c4c40
// `anonymous namespace'::`dynamic initializer for 'RadioReceiverDataMap''   tesobjectacti.cpp:89
namespace f4m_1429c4c50 {
extern uint8_t destroy_RadioReceiverDataMap;
void* atexit_f(void*);

void* init_RadioReceiverDataMap(void) {
    return atexit_f(&destroy_RadioReceiverDataMap);
}
}   // namespace f4m_1429c4c50

// @f4 0x1429c4c50
// `anonymous namespace'::`dynamic initializer for 'TESObjectACTIregister''   tesobjectacti.cpp:81
namespace f4m_1429c4c60 {
extern unsigned char DAT_1458e3884[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTESObjectACTI_f();

void init_TESObjectACTIregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3884, 0x1b, GetComponentsTESObjectACTI_f);
}
}   // namespace f4m_1429c4c60

// @f4 0x1429c4c70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c4c80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c4c80

// @f4 0x1429c4c90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c4ca0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c4ca0

// @f4 0x1429c4cb0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c4cc0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c4cc0

// @f4 0x1429c4cd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c4ce0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c4ce0

// @f4 0x1429c4cf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c4d00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c4d00

// @f4 0x1429c4d10
// `dynamic initializer for 'kActivatorIsSwitch''   tesobjectacti.cpp:335
namespace f4m_1429c4d20 {
extern unsigned char kActivatorIsSwitch_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_kActivatorIsSwitch();

void init_kActivatorIsSwitch()
{
    BGSDefaultObject_ctor(kActivatorIsSwitch_f, "ActivatorIsSwitch", 4, "Keyword to signify whether an Activator is a switch.");
    atexit_f(destroy_kActivatorIsSwitch);
}
}   // namespace f4m_1429c4d20

// @f4 0x1429c4d50
// `anonymous namespace'::`dynamic initializer for 'sActivatorFactory''   tesobjectacti.cpp:79
namespace f4m_1429c4d60 {
extern void* sActivatorFactory_f;
extern void* DAT_142c7ad28[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sActivatorFactory();
int atexit_f(void (*apFunc)());

void init_sActivatorFactory()
{
	IFormFactory_RegisterFormFactory(0x1b, &sActivatorFactory_f);
	sActivatorFactory_f = DAT_142c7ad28;
	atexit_f(destroy_sActivatorFactory);
}
}   // namespace f4m_1429c4d60

// @f4 0x1429c4de0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c4df0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e38d4;
extern "C" float DAT_1458e38d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e38d4 = v;
    DAT_1458e38d8 = v;
}
}   // namespace f4m_1429c4df0

// @f4 0x1429c4e10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c4e20 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e38c4;
extern "C" float DAT_1458e38c8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e38c4 = v;
    DAT_1458e38c8 = v;
}
}   // namespace f4m_1429c4e20

// @f4 0x142b64790
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b647a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b647a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b647a0

// @f4 0x142b647f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b64800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b64800

// @f4 0x142b64800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b64810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b64810

// @f4 0x142b64810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b64820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b64820

// @f4 0x142b64820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b64830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b64830

// @f4 0x142b64830
// `anonymous namespace'::`dynamic atexit destructor for 'AltActivateTextMap''
namespace f4m_142b64840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3db0;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AltActivateTextMap_2() { BSTScatterTableBase_dtor_4(&DAT_1436e3db0); }
}   // namespace f4m_142b64840

// @f4 0x142b64840
// `anonymous namespace'::`dynamic atexit destructor for 'ConditionsMap''
namespace f4m_142b64850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3e40;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_ConditionsMap_2() { BSTScatterTableBase_dtor_3(&DAT_1436e3e40); }
}   // namespace f4m_142b64850

// @f4 0x142b64850
// `anonymous namespace'::`dynamic atexit destructor for 'KeywordMap''
namespace f4m_142b64860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3de0;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_KeywordMap_2() { BSTScatterTableBase_dtor_2(&DAT_1436e3de0); }
}   // namespace f4m_142b64860

// @f4 0x142b64860
// `anonymous namespace'::`dynamic atexit destructor for 'RadioReceiverDataMap''
namespace f4m_142b64870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3e10;
void BSTScatterTableBase_dtor(void *object);

void destroy_RadioReceiverDataMap_2() { BSTScatterTableBase_dtor(&DAT_1436e3e10); }
}   // namespace f4m_142b64870

// @f4 0x142b64870
// `dynamic atexit destructor for 'kActivatorIsSwitch''
namespace f4m_142b64880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kActivatorIsSwitch_f;
void BGSDefaultObject_dtor(void *object);

void destroy_kActivatorIsSwitch() { BGSDefaultObject_dtor(&kActivatorIsSwitch_f); }
}   // namespace f4m_142b64880
