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
