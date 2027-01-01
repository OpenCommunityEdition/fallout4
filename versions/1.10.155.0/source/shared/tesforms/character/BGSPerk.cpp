#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14056f1b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14056f1c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14056f1c0

// @f4 0x14056f1d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14056f1e0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14056f1e0

// @f4 0x14056f210
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14056f220 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14056f220

// @f4 0x14056f220
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14056f230 {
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
}   // namespace f4m_14056f230

// @f4 0x14056f270
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14056f280 {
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
}   // namespace f4m_14056f280

// @f4 0x14056f2c0
// PerkAdded::RegisterSink   bgsperk.cpp:101
namespace f4m_14056f2d0 {
struct Object;
struct Owner;
Owner* PerkAdded_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PerkAdded_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(PerkAdded_QEventSource(object), object);
}
}   // namespace f4m_14056f2d0

// @f4 0x14056f2f0
// PerkAdded::UnregisterSink   bgsperk.cpp:106
namespace f4m_14056f300 {
struct Object;
struct Owner;
Owner* PerkAdded_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PerkAdded_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(PerkAdded_QEventSource(object), object);
}
}   // namespace f4m_14056f300

// @f4 0x14056f320
// PerkAdded::NotifyOfAddedPerk   bgsperk.cpp:111
namespace f4m_14056f330 {
// The lookup key handed to the registry call.  src: reasoned name
struct RegistryKey {
    void* owner;    // +0x00
    void* value;    // +0x08
    uint8_t kind;   // +0x10
};

void* PerkAdded_QEventSource(void);
void BSTEventSource_Notify(void* registry, RegistryKey* key);

// Builds a lookup key and hands it to the registry.  src: reasoned name
void PerkAdded_NotifyOfAddedPerk(void* owner, void* value, uint8_t kind)
{
    RegistryKey key;
    key.owner = owner;
    key.value = value;
    key.kind = kind;
    BSTEventSource_Notify(PerkAdded_QEventSource(), &key);
}
}   // namespace f4m_14056f330

// @f4 0x14056f520
// BGSPerkEntry::SetParent   bgsperk.cpp:237
namespace f4m_14056f530 {
// Does nothing (an empty override or callback).
void BGSPerkEntry_SetParent()
{
}
}   // namespace f4m_14056f530

// @f4 0x14056f530
// BGSPerkEntry::GetID   bgsperk.cpp:244
namespace f4m_14056f540 {
class BGSPerkEntry;

unsigned int BGSPerkEntry_GetID(const BGSPerkEntry*)
{
    return 0xffffu;
}
}   // namespace f4m_14056f540

// @f4 0x14056f540
// QuestPerkEntryData::LoadFrom   bgsperk.cpp:1391
namespace f4m_14056f550 {
struct ByteStream_14056f550 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;   
};

struct ParsedValue_14056f550 {
    uint64_t value;    
    uint8_t unk08;     
    uint8_t unk09;     
};

void QuestPerkEntryData_LoadFrom(ParsedValue_14056f550* out, ByteStream_14056f550* stream)
{
    uint8_t* cursor = stream->cursor;
    ParsedValue_14056f550* result = out;

    uint32_t packed = 0;
    uint8_t* bytes = (uint8_t*)&packed;

    bytes[0] = *cursor;
    cursor++;
    stream->cursor = cursor;

    bytes[1] = *cursor;
    cursor++;
    stream->cursor = cursor;

    bytes[2] = *cursor;
    cursor++;
    stream->cursor = cursor;

    bytes[3] = *cursor;

    uint8_t* next = cursor + 1;
    stream->cursor = next;

    result->unk08 = *next;
    stream->cursor++;

    uint8_t* after = stream->cursor;
    uint8_t byte9 = *after;
    result->unk09 = byte9;
    stream->cursor++;

    result->value = packed;
}
}   // namespace f4m_14056f550

// @f4 0x14056f5c0
// BGSQuestPerkEntry::BGSQuestPerkEntry   bgsperk.cpp:253
namespace f4m_14056f5d0 {
struct TESQuest;

class BGSPerkEntry
{
public:
    BGSPerkEntry() : rank(0), priority(0) {}
    virtual ~BGSPerkEntry();

    uint8_t rank;     // 0x08
    uint8_t priority; // 0x09
};

// Reasoned: a perk entry that sets a quest stage.
class BGSQuestPerkEntry : public BGSPerkEntry
{
public:
    BGSQuestPerkEntry();
    virtual ~BGSQuestPerkEntry();

    TESQuest* quest;  // 0x10
    uint16_t  stage;  // 0x18
};

BGSQuestPerkEntry::BGSQuestPerkEntry() : quest(NULL), stage(0)
{
}
}   // namespace f4m_14056f5d0

// @f4 0x14056f5f0
// BGSQuestPerkEntry::InitItem   bgsperk.cpp:263
namespace f4m_14056f600 {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef_14056f600
{
    void* item;
    unsigned int id;
};

struct Holder_14056f600
{
    char unk00[0x10];
    CompiledRef_14056f600 ref;
};

// The game's own type descriptors: TESForm (the source type) and TESQuest (the target).
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436d1598[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void BGSQuestPerkEntry_InitItem(Holder_14056f600* a_self, TESForm* a_form)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = a_form->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = (void*)RTDynamicCast(TESForm_GetFormByNumericID(id), 0,
                                               (const void*)DAT_1436cb140,
                                               (const void*)DAT_1436d1598, 0);
        if (a_self->ref.item == nullptr) {
            a_form->vt1c8();
        }
    }
}
}   // namespace f4m_14056f600

// @f4 0x14056f680
// BGSQuestPerkEntry::Load   bgsperk.cpp:291
namespace f4m_14056f690 {
// Scrap buffer holding one record chunk while it is parsed.
struct ChunkBuffer_14056f690
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    uint8_t* data;      // 0x10: read cursor
    uint16_t id;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *data++;
    }
};

ChunkBuffer_14056f690* BSStreamer_ScrapAllocator_Allocate(ChunkBuffer_14056f690* self) throw();
void BSStreamer_ScrapAllocator_Free(ChunkBuffer_14056f690* self) throw();

class TESFile
{
public:
    uint32_t TESFile_GetTESChunk() throw();                       // current chunk type
    bool TESFile_NextChunk() throw();                           // next chunk
    bool TESFile_GetChunkData(void* buffer, uint32_t size) throw(); // read chunk data

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

class TESQuest;

class BGSQuestPerkEntry     // src: RTTI (owner of virtual slot 7)
{
public:
    bool BGSQuestPerkEntry_Load(TESFile* file);

    char pad00[0x10];
    TESQuest* quest;        // 0x10: form ID until resolved
    uint8_t stage;          // 0x18
    uint8_t pad19;          // 0x19
};

bool BGSQuestPerkEntry::BGSQuestPerkEntry_Load(TESFile* file)
{
    uint32_t type = file->TESFile_GetTESChunk();
    while (type) {
        switch (type) {
        case 'ATAD': {
            ChunkBuffer_14056f690 buffer;
            buffer.count = file->chunkSize;
            BSStreamer_ScrapAllocator_Allocate(&buffer);
            buffer.data = static_cast<uint8_t*>(buffer.ptr);
            buffer.id = file->id;
            if (file->TESFile_GetChunkData(buffer.ptr, buffer.count)) {
                uint32_t questID = 0;
                buffer.Read(&questID);
                buffer.Read(&stage);
                buffer.Read(&pad19);
                quest = reinterpret_cast<TESQuest*>(static_cast<uint64_t>(questID));
            }
            BSStreamer_ScrapAllocator_Free(&buffer);
            break;
        }
        case 'FKRP':
            return true;
        }
        if (!file->TESFile_NextChunk())
            break;
        type = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_14056f690

// @f4 0x14056f7a0
// BGSQuestPerkEntry::ApplyPerkEntry   bgsperk.cpp:321
namespace f4m_14056f7b0 {
struct Quest;
struct ObjectiveState;
struct QuestObjective
{
    void* dispatch;
    const char* text;
    Quest* quest;
    uint16_t objectiveIndex;
};

struct QuestUpdate
{
    uint32_t actorHandle;
    QuestObjective* objective;
};

struct Actor
{
    unsigned char referenceAndActorState[0x220];
    ObjectiveState* objectives;
};

bool TESQuest_EnsureQuestStarted(Quest* quest, bool* changed, bool activate);
void TESQuest_SetStage(Quest* quest, uint16_t objectiveIndex);
uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTEventSource_Notify_2(ObjectiveState** objectives, const QuestUpdate* update);

void BGSQuestPerkEntry_ApplyPerkEntry(QuestObjective* objective, Actor* actor)
{
    Quest* quest = objective->quest;
    if (quest)
    {
        bool changed = false;
        if (TESQuest_EnsureQuestStarted(quest, &changed, true))
        {
            TESQuest_SetStage(objective->quest, objective->objectiveIndex);
            uint32_t handle;
            QuestUpdate update = { *Actor_GetActorHandle(actor, &handle), objective };
            BSTEventSource_Notify_2(&actor->objectives, &update);
        }
    }
}
}   // namespace f4m_14056f7b0

// @f4 0x14056f820
// BGSQuestPerkEntry::RemovePerkEntry   bgsperk.cpp:336
namespace f4m_14056f830 {
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" void BSTEventSource_Notify_2(void* self, void* out, uint32_t value);

struct Cls_14056f830 {
    uint8_t unk00[0x220];
};

extern "C" void BGSQuestPerkEntry_RemovePerkEntry(Cls_14056f830* self, void* arg)
{
    void* out;
    uint32_t value = *static_cast<uint32_t*>(Actor_GetActorHandle(arg, &out));
    struct {
        uint32_t value;
        uint32_t pad04;
        void* ptr;
    } local;
    local.value = value;
    local.ptr = self;
    BSTEventSource_Notify_2(reinterpret_cast<uint8_t*>(arg) + 0x220, &local, value);
}
}   // namespace f4m_14056f830

// @f4 0x14056f8a0
// BGSAbilityPerkEntry::InitItem   bgsperk.cpp:353
namespace f4m_14056f8b0 {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef_14056f8b0
{
    void* item;
    unsigned int id;
};

struct Holder_14056f8b0
{
    char unk00[0x10];
    CompiledRef_14056f8b0 ref;
};

// The game's own type descriptors: TESForm (the source type) and SpellItem (the target).
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436cec50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void BGSAbilityPerkEntry_InitItem(Holder_14056f8b0* a_self, TESForm* a_form)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = a_form->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = (void*)RTDynamicCast(TESForm_GetFormByNumericID(id), 0,
                                               (const void*)DAT_1436cb140,
                                               (const void*)DAT_1436cec50, 0);
        if (a_self->ref.item == nullptr) {
            a_form->vt1c8();
        }
    }
}
}   // namespace f4m_14056f8b0

// @f4 0x14056f930
// BGSAbilityPerkEntry::Load   bgsperk.cpp:383
namespace f4m_14056f940 {
// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_DATA = 0x41544144,
    CHUNK_PRKF = 0x464b5250
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown14056f940Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown14056f940FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown14056f940FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown14056f940Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

class SpellItem;

// A perk entry.  src: PC_PDB_2019 BGSPerkEntry
class BGSPerkEntry {
public:
    virtual bool Load(TESFile* apFile);

    uint8_t cRank;
    uint8_t cPriority;
};

// A perk entry that grants an ability.  src: PC_PDB_2019 BGSAbilityPerkEntry
class BGSAbilityPerkEntry : public BGSPerkEntry {
public:
    virtual bool Load(TESFile* apFile);

    SpellItem* pAbility;
};

// Reads the entry's chunks up to the end-of-entry marker: the ability's form ID, resolved later.
// src: PC_PDB_2019 0x14056f940
bool BGSAbilityPerkEntry::Load(TESFile* apFile)
{
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_DATA: {
            if (apFile->m_actualChunkSize != 4) {
                return false;
            }
            uint32_t iabilityID = 0;
            apFile->GetChunkData(&iabilityID, 4);
            pAbility = reinterpret_cast<SpellItem*>(static_cast<uintptr_t>(iabilityID));
            break;
        }
        case CHUNK_PRKF:
            return true;
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_14056f940

// @f4 0x14056f9e0
// BGSAbilityPerkEntry::ApplyPerkEntry   bgsperk.cpp:419
namespace f4m_14056f9f0 {
struct Object_14056f9f0;
struct Object2_14056f9f0;
struct Object3_14056f9f0;

struct Object_14056f9f0
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2_14056f9f0
{
    uint8_t pad0[0x220];
    unsigned char m220; // +0x220
};

struct Object3_14056f9f0
{
    int m0; // +0x0
};

struct StackObj20_14056f9f0
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void BSTEventSource_Notify_2(void*, void*, int);
Object3_14056f9f0* Actor_GetActorHandle(void*, void*);
void Actor_AddSpell(void*, void*);

void BGSAbilityPerkEntry_ApplyPerkEntry(Object_14056f9f0* apArg1, Object2_14056f9f0* apArg2)
{
    __int64 tmp;
    StackObj20_14056f9f0 tmp2;
    if (apArg1->m10 != 0)
    {
        Actor_AddSpell(apArg2, apArg1->m10);
        int value = (Actor_GetActorHandle(apArg2, &tmp))->m0;
        tmp2.m8 = apArg1;
        tmp2.m0 = value;
        BSTEventSource_Notify_2(&apArg2->m220, &tmp2, value);
    }
}
}   // namespace f4m_14056f9f0

// @f4 0x14056fa40
// BGSAbilityPerkEntry::RemovePerkEntry   bgsperk.cpp:430
namespace f4m_14056fa50 {
// src: PC_PDB_2019 0x14056fa50

class Actor;
class SpellItem;
class BGSAbilityPerkEntry;

void Actor_RemoveSpell(Actor* apActor, SpellItem* apSpell);
uint32_t* Actor_GetActorHandle(Actor* apActor, uint32_t* apOut);
void BSTEventSource_Notify_2(void* apSource, void* apEvent);

struct PerkEntryUpdatedEvent {
    uint32_t handle;
    BGSAbilityPerkEntry* entry;
};

class BGSAbilityPerkEntry {
public:
    virtual void RemovePerkEntry(Actor* apActor);

    char pad_08[8];
    SpellItem* pAbility; // +0x10
};

void BGSAbilityPerkEntry::RemovePerkEntry(Actor* apActor) {
    if (pAbility) {
        Actor_RemoveSpell(apActor, pAbility);
        uint32_t tmp;
        PerkEntryUpdatedEvent evt;
        evt.handle = *Actor_GetActorHandle(apActor, &tmp);
        evt.entry = this;
        BSTEventSource_Notify_2(reinterpret_cast<char*>(apActor) + 0x220, &evt);
    }
}
}   // namespace f4m_14056fa50

// @f4 0x14056fad0
// BGSEntryPointPerkEntry::~BGSEntryPointPerkEntry   bgsperk.cpp:453
namespace f4m_14056fae0 {
extern void* DAT_142cb6258[];
extern void* DAT_142cb6108[];
void BGSEntryPointPerkEntry_ClearData(void* apThis);

void BGSEntryPointPerkEntry_dtor(void** apThis)
{
	*apThis = DAT_142cb6258;
	BGSEntryPointPerkEntry_ClearData(apThis);
	*apThis = DAT_142cb6108;
}
}   // namespace f4m_14056fae0

// @f4 0x14056fe50
// BGSEntryPointPerkEntry::ClearData   bgsperk.cpp:582
namespace f4m_14056fe60 {
// src: PC_PDB_2019 0x14056fe60
// BGSEntryPointPerkEntry::ClearData  --  virtual function slot 5
struct TESCondition {
    void* unused;
    ~TESCondition();
};

class MemoryManager {
    friend class BGSEntryPointPerkEntry;
public:
    void Deallocate(void* block, bool release);
protected:
    static void UpdateInitState(char* context, unsigned int* state);
};

struct BGSEntryPointFunctionData {
    virtual ~BGSEntryPointFunctionData();
};

struct EntryPointPerkEntryData {
    unsigned char bytes[8];
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class BGSEntryPointPerkEntry {
public:
    virtual void ClearData();
private:
    char base[8];
    EntryPointPerkEntryData Data;
    BGSEntryPointFunctionData* pFunctionData;
    TESCondition* pConditionsArray;
    void* pParent;
};

void BGSEntryPointPerkEntry::ClearData()
{
    if (pConditionsArray) {
        TESCondition* conditions = pConditionsArray;
        char* block = reinterpret_cast<char*>(conditions) - 8;
        int count = *reinterpret_cast<int*>(block);
        TESCondition* item = conditions + count;
        while (--count >= 0)
            (--item)->~TESCondition();

        if (DAT_1438cce00 != 2u)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

        DAT_1438cc980.Deallocate(block, false);
    }

    if (pFunctionData)
        delete pFunctionData;

    Data.bytes[0] = 0;
    Data.bytes[1] = 0;
    Data.bytes[2] = 0;
    pConditionsArray = nullptr;
    pFunctionData = nullptr;
}
}   // namespace f4m_14056fe60

// @f4 0x14056ff10
// BGSEntryPointPerkEntry::InitItem   bgsperk.cpp:596
namespace f4m_14056ff20 {
// A perk-entry effect object.  src: reasoned name
class Effect
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00
    virtual void Unused1();                     // 0x08
    virtual void Apply(void* pArg);             // 0x10
    virtual void Unused3();                     // 0x18
    virtual Effect* Clone(bool bFlag);          // 0x20
};

// One per-entry data item.  src: reasoned name
struct EntryData
{
    void* m_pValue;  // 0x00
};

// The perk entry point.  src: RTTI owner (BGSEntryPointPerkEntry)
class BGSEntryPointPerkEntry
{
public:
    virtual void Unused0();      // 0x00
    virtual bool ShouldRun();    // 0x08

    uint8_t m_auUnk008[0x0a];    // 0x08
    uint8_t m_uiCount;           // 0x12
    uint8_t m_auUnk013[0x05];    // 0x13
    Effect* m_pEffect;           // 0x18
    EntryData* m_pData;          // 0x20
};

// Applies the per-entry data and runs the effect.  src: reasoned name
extern "C" void TESCondition_InitItem(EntryData* pData, void* pArg);

// Runs the perk entry point.  src: reasoned name
void BGSEntryPointPerkEntry_InitItem(BGSEntryPointPerkEntry* pThis, void* pArg)
{
    for (uint32_t i = 0; i < pThis->m_uiCount; ++i)
        TESCondition_InitItem(&pThis->m_pData[i], pArg);
    if (pThis->m_pEffect != NULL)
    {
        Effect* pNew = pThis->m_pEffect->Clone(pThis->ShouldRun());
        if (pNew != NULL)
        {
            if (pThis->m_pEffect != NULL)
                pThis->m_pEffect->DeleteThis(1);
            pThis->m_pEffect = pNew;
        }
        pThis->m_pEffect->Apply(pArg);
    }
}
}   // namespace f4m_14056ff20

// @f4 0x140570220
// BGSEntryPointPerkEntry::SetParent   bgsperk.cpp:726
namespace f4m_140570230 {
// Sets the entry's perk, and the perk of its function data when it has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSPerk)
class BGSPerk;

// src: RTTI (BGSEntryPointFunctionData)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    void BGSEntryPointFunctionData_SetParentPerk(BGSPerk* perk);   // sets the data's perk
};

// src: RTTI (BGSPerkEntry)
class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();

    unsigned char unknown008[0x10];
};

// src: RTTI (BGSEntryPointPerkEntry); the function data and perk fields are named in our own words
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    void BGSEntryPointPerkEntry_SetParent(BGSPerk* newPerk);

    BGSEntryPointFunctionData* functionData;   // 018
    unsigned char unknown020[0x8];
    BGSPerk* perk;                             // 028
};

void BGSEntryPointPerkEntry::BGSEntryPointPerkEntry_SetParent(BGSPerk* newPerk)
{
    perk = newPerk;
    if (functionData)
        functionData->BGSEntryPointFunctionData_SetParentPerk(newPerk);
}
}   // namespace f4m_140570230

// @f4 0x140570240
// BGSEntryPointPerkEntry::GetID   bgsperk.cpp:736
namespace f4m_140570250 {
// The ID of the entry's function data, or 0xFFFF without function data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSPerk)
class BGSPerk;

// src: RTTI (BGSEntryPointFunctionData)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    uint16_t BGSEntryPointFunctionData_GetID() const;   // the data's ID
};

// src: RTTI (BGSPerkEntry)
class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();

    unsigned char unknown008[0x10];
};

// src: RTTI (BGSEntryPointPerkEntry); the function data and perk fields are named in our own words
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    uint16_t BGSEntryPointPerkEntry_GetID() const;

    BGSEntryPointFunctionData* functionData;   // 018
    unsigned char unknown020[0x8];
    BGSPerk* perk;                             // 028
};

uint16_t BGSEntryPointPerkEntry::BGSEntryPointPerkEntry_GetID() const
{
    if (functionData)
        return functionData->BGSEntryPointFunctionData_GetID();
    return 0xFFFF;
}
}   // namespace f4m_140570250

// @f4 0x140570260
// BGSEntryPointPerkEntry::SetConditionParams   bgsperk.cpp:769
namespace f4m_140570270 {
struct Record_140570270
{
    unsigned __int64 field00, field08;
    unsigned char index;
};

extern void BGSEntryPoint_SetConditionParams(int index, void* context, void* const* values);

void BGSEntryPointPerkEntry_SetConditionParams(const Record_140570270* record, void* context, void* const* values)
{
    BGSEntryPoint_SetConditionParams(record->index, context, values);
}
}   // namespace f4m_140570270

// @f4 0x140570270
// BGSEntryPointPerkEntry::ApplyPerkEntry   bgsperk.cpp:745
namespace f4m_140570280 {
struct Context_140570280
{
    char pad000[0x220];
    char list[0x10];                // 0x220
};

class PerkEffect_140570280
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Apply(Context_140570280* context, void* entry);    // 0x18
};

struct ListItem_140570280
{
    uint32_t value;
    void* entry;
};

// src: RTTI (BGSEntryPointPerkEntry, virtual slot 11)
class BGSEntryPointPerkEntry
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual PerkEffect_140570280* GetEffect();                       // 0x10
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    void BGSEntryPointPerkEntry_ApplyPerkEntry(Context_140570280* context);
};

void Actor_AddPerkEntry(Context_140570280* context, void* entry);
uint32_t* Actor_GetActorHandle(Context_140570280* context, uint32_t* out);
void BSTEventSource_Notify_2(void* list, ListItem_140570280* item);

void BGSEntryPointPerkEntry::BGSEntryPointPerkEntry_ApplyPerkEntry(Context_140570280* context)
{
    Actor_AddPerkEntry(context, this);
    uint32_t tmp;
    ListItem_140570280 item;
    item.value = *Actor_GetActorHandle(context, &tmp);
    item.entry = this;
    BSTEventSource_Notify_2(context->list, &item);
    PerkEffect_140570280* effect = GetEffect();
    if (effect)
        effect->Apply(context, this);
}
}   // namespace f4m_140570280

// @f4 0x1405702f0
// BGSEntryPointPerkEntry::RemovePerkEntry   bgsperk.cpp:758
namespace f4m_140570300 {
// The handle templates the actor API returns.  src: RTTI (specialisations)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t m_uHandle;
};

template <class T, class H>
class BSPointerHandle {
public:
    H m_handle;
};

class Actor;
class BGSEntryPointPerkEntry;

namespace PerkValueEvents {

// The event sent when a perk entry changes.  src: reasoned name
struct PerkEntryUpdatedEvent {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actor;   // +0x00
    BGSEntryPointPerkEntry* entry;                                  // +0x08
};

}

// The event source that delivers the event.  src: RTTI (template argument)
template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

// The actor (only the two members this function touches).  src: reasoned name
class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    uint8_t m_pad000[0x220];
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> m_perkEntryUpdatedEventSource;   // +0x220
};

// The actor-side half of the removal.  src: traced callee
extern "C" void Actor_RemovePerkEntry(Actor* apActor, BGSEntryPointPerkEntry* pEntry);

// A perk entry at one of the entry points.  src: PC_PDB_2019 0x140570300
class BGSEntryPointPerkEntry {
public:
    virtual void RemovePerkEntry(Actor* apActor);
};

// Removes the entry from the actor and tells the perk-value listeners.
void BGSEntryPointPerkEntry::RemovePerkEntry(Actor* apActor)
{
    Actor_RemovePerkEntry(apActor, this);

    PerkValueEvents::PerkEntryUpdatedEvent event;
    event.actor = apActor->GetActorHandle();
    event.entry = this;
    apActor->m_perkEntryUpdatedEventSource.Notify(event);
}
}   // namespace f4m_140570300

// @f4 0x140570350
// PerkRankData::LoadFrom   bgsperk.cpp:1400
namespace f4m_140570360 {
struct Reader
{
    uint64_t unk00;
    uint64_t unk08;
    unsigned char* cursor;
};

struct PackedResult
{
    uint64_t packed;
    unsigned char tail;
};

union Acc
{
    uint32_t value;
    unsigned char bytes[4];
};

void PerkRankData_LoadFrom(PackedResult* out, Reader* reader)
{
    Acc acc;
    acc.value = 0;
    acc.bytes[0] = *reader->cursor++;
    acc.bytes[1] = *reader->cursor++;
    acc.bytes[2] = *reader->cursor++;
    acc.bytes[3] = *reader->cursor++;
    out->tail = *reader->cursor++;
    out->packed = acc.value;
}
}   // namespace f4m_140570360

// @f4 0x1405703c0
// PerkRankData::operator==   bgsperk.cpp:173
namespace f4m_1405703d0 {
struct Key
{
    uint64_t unknown000;
    uint8_t unknown008;
};

bool PerkRankData_op_equals(const Key* left, const Key* right)
{
    uint64_t value = right->unknown000;
    if (left->unknown000 == value && left->unknown008 == right->unknown008)
        return true;
    return false;
}
}   // namespace f4m_1405703d0

// @f4 0x1405704b0
// BGSPerk::~BGSPerk   bgsperk.cpp:790
namespace f4m_1405704c0 {
// Base class subobject vtable fields of BGSPerk.  src: PDB 1.10.155
extern const unsigned char DAT_142cb62c8[]; // BGSPerk vftable for TESForm
extern const unsigned char DAT_142cb6528[]; // BGSPerk vftable for TESFullName
extern const unsigned char DAT_142cb6578[]; // BGSPerk vftable for TESDescription
extern const unsigned char DAT_142cb65b8[]; // BGSPerk vftable for TESIcon
extern const unsigned char DAT_142c4bf38[]; // BaseFormComponent vftable

struct BSFixedString
{
    void* data;
};

struct TESForm
{
    void* vftable;
    unsigned char formData[0x18];
};

struct TESFullName
{
    void* vftable;
    BSFixedString strFullName;
};

struct TESDescription
{
    void* vftable;
    unsigned char description[0x10];
};

struct TESTexture
{
    void* vftable;
    unsigned char texture[0x10];
};

struct TESIcon : TESTexture
{
};

struct TESCondition
{
    void* conditionList;
};

// BGSPerk, laid out as the PDB records it.  src: PDB 1.10.155
class BGSPerk
{
public:
    TESForm form;
    TESFullName fullName;
    TESDescription description;
    TESIcon icon;
    TESCondition perkConditions;
    BSTArrayHeapAllocator perkEntries;
    BSTArrayBase entryCount;
    void* pNextPerk;
    void* pSound;
    BSFixedString swfFile;
};

void TESForm_dtor(void* form);
void TESTexture_dtor(void* texture);
void BGSPerk_ClearData(void* perk);
void TESCondition_dtor(void* condition);
void BSTArrayBase_dtor(void* arrayBase);
void BSTArrayHeapAllocator_Deallocate(void* allocator);
void BSTArrayHeapAllocator_dtor(void* allocator);
void BSFixedStringCS_dtor(void* fixedString);

// BGSPerk::~BGSPerk  src: PDB 1.10.155
void BGSPerk_dtor(BGSPerk* perk)
{
    perk->form.vftable = (void*)DAT_142cb62c8;
    perk->fullName.vftable = (void*)DAT_142cb6528;
    perk->description.vftable = (void*)DAT_142cb6578;
    perk->icon.vftable = (void*)DAT_142cb65b8;
    BGSPerk_ClearData(perk);
    BSFixedStringCS_dtor(&perk->swfFile);
    if (perk->perkEntries.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&perk->perkEntries);
        perk->entryCount.size = 0;
    }
    BSTArrayBase_dtor(&perk->entryCount);
    BSTArrayHeapAllocator_dtor(&perk->perkEntries);
    TESCondition_dtor(&perk->perkConditions);
    TESTexture_dtor(&perk->icon);
    perk->description.vftable = (void*)DAT_142c4bf38;
    BSFixedStringCS_dtor(&perk->fullName.strFullName);
    perk->fullName.vftable = (void*)DAT_142c4bf38;
    TESForm_dtor(perk);
}
}   // namespace f4m_1405704c0

// @f4 0x140570570
// BGSPerk::Init   bgsperk.cpp:496
namespace f4m_140570580 {
extern uint8_t DAT_143713f10;
void* MainStatus_RegisterForStageEvents(void*);

void* BGSPerk_Init(void) {
    return MainStatus_RegisterForStageEvents(&DAT_143713f10);
}
}   // namespace f4m_140570580

// @f4 0x140570590
// BGSPerk::Kill   bgsperk.cpp:506
namespace f4m_1405705a0 {
struct TESObjectREFR; // src: PDB 1.10.155

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int handle;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 0x08
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject; // 0x20
};

extern "C" BSPointerHandle *__fastcall TESObjectREFR_GetHandle(TESObjectREFR *a_refr, BSPointerHandle *a_handle);
extern "C" void __fastcall BSPointerHandleManagerInterface_Destroy(BSPointerHandle *a_handle);

extern TESObjectREFR *DAT_1459da658; // src: PDB 1.10.155 spTempConditionsRefG.m_pObject

// BGSPerk::Kill  // src: PDB 1.10.155
void __fastcall BGSPerk_Kill()
{
    if (DAT_1459da658 != nullptr)
    {
        {
            BSPointerHandle handle;
            BSPointerHandleManagerInterface_Destroy(TESObjectREFR_GetHandle(DAT_1459da658, &handle));
        }

        if (DAT_1459da658 != nullptr)
        {
            BSHandleRefObject *ref = &DAT_1459da658->handleRefObject;
            DAT_1459da658 = nullptr;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1405705a0

// @f4 0x140570600
// BGSPerk::ValidatePerkChains   bgsperk.cpp:1409
namespace f4m_140570610 {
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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

// src: PC_PDB_2019 (TESForm: its flags at 0x10, form ID at 0x14, form type at 0x1a)
class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char cTESForm[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSPerk: the next perk of its chain at 0x80)
class BGSPerk : public TESForm
{
public:
    static void ValidatePerkChains();

    char cPerkData[0x80 - sizeof(TESForm)];
    BGSPerk* pNextPerk;   // 0x80
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68, so the perks at 0x950)
class TESDataHandler
{
public:
    char cData00[0x950];
    BSTArray<BGSPerk*> kPerks;   // 0x950
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// Checks the rank chain of every perk: a valid chain leads back round to the perk itself. A chain that runs out
// (after at least one link) or is longer than 100 links is cut at the perk.
// src: PC_PDB_2019 0x140570610
void BGSPerk::ValidatePerkChains()
{
    const BSTArray<BGSPerk*>& kPerks = DAT_1458cf080->kPerks;
    for (BSTArray<BGSPerk*>::const_iterator it = kPerks.begin(), itEnd = kPerks.end(); it != itEnd; ++it)
    {
        BGSPerk* pPerk = *it;
        if (!pPerk || pPerk->IsDeleted())
            continue;
        BGSPerk* pNext = pPerk->pNextPerk;
        unsigned int uiLength = 0;
        while (pNext && pNext != pPerk && uiLength < 100)
        {
            pNext = pNext->pNextPerk;
            ++uiLength;
        }
        if (uiLength >= 100 || (!pNext && uiLength))
            pPerk->pNextPerk = 0;
    }
}
}   // namespace f4m_140570610

// @f4 0x1405706a0
// BGSPerk::InitializeData   bgsperk.cpp:796
namespace f4m_1405706b0 {
// Sets a perk form's data to its defaults: one rank, playable, no next perk and no sound.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSSoundDescriptorForm;

struct PerkData
{
    bool trait;
    int8_t level;
    int8_t numRanks;
    bool playable;
    bool hidden;
};

// src: RTTI (BGSPerk)
class BGSPerk
{
public:
    void BGSPerk_InitializeData();

    unsigned char unknown000[0x58];
    PerkData data;
    unsigned char unknown05D[0x23];
    BGSPerk* nextPerk;
    BGSSoundDescriptorForm* sound;
};

void BGSPerk::BGSPerk_InitializeData()
{
    data.trait = false;
    data.level = 0;
    data.numRanks = 1;
    data.playable = true;
    data.hidden = false;
    nextPerk = 0;
    sound = 0;
}
}   // namespace f4m_1405706b0

// @f4 0x1405706d0
// BGSPerk::ClearData   bgsperk.cpp:812
namespace f4m_1405706e0 {
class NiObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void DeleteThis(uint32_t flags);
};

struct NiPointer {
    NiObject* object;
};

template <class T>
struct Array_1405706e0 : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

struct ConditionItem1405706e0 {
    NiPointer item;
};

class TESCondition {
};

class BSFixedStringCS {
};

extern "C" void TESCondition_ClearAllConditionItems(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
extern "C" void BSFixedStringCS_ctor(char*, const char*);
extern "C" void BSFixedStringCS_op_assign(void*, void*);
extern "C" void QEmptyString_2_destroy_empty();
extern "C" int atexit(void (*callback)());

extern uint32_t DAT_1458d0688;
extern char DAT_1458d0680[];
extern char DAT_142c4bb83[];

struct BGSPerk {
    uint8_t pad[0x60];
    TESCondition PerkConditions;
    Array_1405706e0<ConditionItem1405706e0> PerkEntries;
    uint8_t pad2[0x10];
    BSFixedStringCS SWFFile;

    void BGSPerk_ClearData();
};

void BGSPerk::BGSPerk_ClearData()
{
    Array_1405706e0<ConditionItem1405706e0>& arr = PerkEntries;
    ConditionItem1405706e0* it = arr.begin();
    ConditionItem1405706e0* last = arr.end();
    for (; it != last; ++it) {
        if (it->item.object)
            it->item.object->DeleteThis(1);
    }
    if (arr.data) {
        BSTArrayHeapAllocator_Deallocate(&arr);
        arr.size = 0;
    }
    TESCondition_ClearAllConditionItems(&PerkConditions);
    if (!(DAT_1458d0688 & 1)) {
        DAT_1458d0688 |= 1;
        BSFixedStringCS_ctor(DAT_1458d0680, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    BSFixedStringCS_op_assign(&SWFFile, DAT_1458d0680);
}
}   // namespace f4m_1405706e0

// @f4 0x1405707b0
// BGSPerk::InitItemImpl   bgsperk.cpp:920
namespace f4m_1405707c0 {
struct BGSPerk;
struct Object2;
struct Object3;

struct BGSPerk
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0x4c];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
    uint8_t pad7c[0x4];
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(BGSPerk*);
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cfbb0[];
extern unsigned char DAT_1436e0428[];
void* TESForm_GetFormByNumericID(int);
void* TESForm_GetFile(BGSPerk*, int);
void* TESForm_SetInitialized(BGSPerk*, unsigned char);
void* TESForm_AddCompileIndex(void*, void*);
void* TESCondition_InitItem(void*, BGSPerk*);
void* RTDynamicCast(void*, int, void*, void*, int);

void BGSPerk_InitItemImpl(BGSPerk* apThis)
{
    int tmp;
    if ((((uint8_t)(apThis->m10 >> 3) & 1)) == 0)
    {
        TESCondition_InitItem(&apThis->m60, apThis);
        void* value2;
        if (apThis->m78 == 0)
        {
            value2 = 0;
        }
        else
        {
            value2 = apThis->m68;
        }
        void* value4;
        if (apThis->m78 == 0)
        {
            value4 = 0;
        }
        else
        {
            value4 = (uint8_t*)apThis->m68 + ((unsigned __int64)(unsigned int)apThis->m78) * 8;
        }
        Object2* value7 = (Object2*)value2;
        if ((void*)value2 != (void*)value4)
        {
            Object2* cur = (Object2*)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    cur->m0->vf6(apThis);
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
            } while (((void*)(cur)) != (void*)value4);
            value7 = cur;
        }
        tmp = apThis->m80;
        if (apThis->m80 != 0)
        {
            void* result3 = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(&tmp, result3);
            void* result5 = TESForm_GetFormByNumericID(tmp);
            void* result6 = RTDynamicCast(result5, 0, DAT_1436cb140, DAT_1436cfbb0, 0);
            (*(void**)&apThis->m80) = result6;
        }
        tmp = apThis->m88;
        if (apThis->m88 != 0)
        {
            void* result7 = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(&tmp, result7);
            void* result9 = TESForm_GetFormByNumericID(tmp);
            void* result10 = RTDynamicCast(result9, 0, DAT_1436cb140, DAT_1436e0428, 0);
            (*(void**)&apThis->m88) = result10;
        }
        TESForm_SetInitialized(apThis, 1);
    }
}
}   // namespace f4m_1405707c0

// @f4 0x1405708f0
// BGSPerk::Load   bgsperk.cpp:960
namespace f4m_140570900 {
// Loads a form record from the plugin file: reads every chunk (bounds, name,
// description, icon, colour data, perk-style entries, conditions).

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class AVFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};


class AVFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class AVDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class AVIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

struct EntryData
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
    uint8_t e;
};

class LoadedEntry
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06();
    virtual bool Load(TESFile* file);    // +0x38

    uint8_t rank;                // +0x08
    uint8_t priority;            // +0x09
};

class EntryForm : public AVFormPart, public AVFullName, public AVDescription, public AVIcon
{
public:
    bool BGSPerk_Load(TESFile* file);

    EntryData data;              // +0x58
    uint8_t   unk5d[3];
    uint8_t   conditions[0x20];  // +0x60
    uint64_t  nextID;            // +0x80
    uint64_t  soundID;           // +0x88
    uint64_t  modelName;         // +0x90
};

struct Bytes3
{
    uint8_t v[3];
};

struct Bytes4
{
    uint8_t v[4];
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(EntryForm* form, TESFile* file);
void    TESForm_SetInitialized(EntryForm* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(AVDescription* description, TESFile* file);
void    TESForm_LoadVMData(EntryForm* form, TESFile* file);
void    TESCondition_Load(void* conditions, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
LoadedEntry* BGSPerkEntry_CreatePerkEntryOfType(uint8_t type, EntryForm* owner);
void    BGSPerk_AddPerkEntry(EntryForm* form, LoadedEntry* entry);
void    TESFullName_LoadFullNameChunk(AVFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(AVIcon* icon, TESFile* file);
void    BSFixedStringCS_op_shift_left(uint64_t* name, const char* text);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(EntryForm* form, TESFile* file);

bool EntryForm::BGSPerk_Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x5f)
        return false;
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x43534544:
            TESDescription_LoadDescriptionData(static_cast<AVDescription*>(this), file);
            break;
        case 0x41544144:
            {
                uint32_t size = file->chunkSize;
                if (size != 5) {
                if (size == 3) {
                    Bytes3 value;
                    value.v[0] = 0;
                    value.v[1] = 0;
                    value.v[2] = 1;
                    TESFile_GetChunkData(file, &value, size);
                    data.a = value.v[0];
                    data.b = value.v[1];
                    data.c = value.v[2];
                } else if (size == 4) {
                    Bytes4 value;
                    value.v[0] = 0;
                    value.v[1] = 0;
                    value.v[2] = 1;
                    value.v[3] = 1;
                    TESFile_GetChunkData(file, &value, size);
                    data.a = value.v[0];
                    data.b = value.v[1];
                    data.c = value.v[2];
                    data.d = value.v[3];
                } else {
                    return false;
                }
                } else {
                    TESFile_GetChunkData(file, &data, 5);
                }
            }
            break;
        case 0x41445443:
            TESCondition_Load(conditions, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x454b5250:
            {
                if (file->chunkSize != 3)
                    return false;
                Bytes3 value;
                TESFile_GetChunkData(file, &value, 3);
                LoadedEntry* entry = BGSPerkEntry_CreatePerkEntryOfType(value.v[0], this);
                if (!entry)
                    return false;
                entry->rank = value.v[1];
                entry->priority = value.v[2];
                if (!entry->Load(file))
                    return false;
                BGSPerk_AddPerkEntry(this, entry);
            }
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(static_cast<AVFullName*>(this), file);
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(static_cast<AVIcon*>(this), file);
            break;
        case 0x4d414e46:
            {
                char text[0x104];
                TESFile_GetChunkData(file, text, 0x104);
                BSFixedStringCS_op_shift_left(&modelName, text);
            }
            break;
        case 0x4d414e4e:
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                nextID = value;
            }
            break;
        case 0x4d414e53:
            {
                uint32_t value;
                TESFile_GetChunkData(file, &value, 4);
                soundID = value;
            }
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_140570900

// @f4 0x140570e50
// BGSPerk::RemovePerkEntry   bgsperk.cpp:1126
namespace f4m_140570e60 {
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(uint32_t auiNumArgs, void** apArgs);  // slot 0 (names as in the Skyrim layout)
    virtual uint8_t GetFunction();
    virtual void* GetFunctionData();
    virtual ~BGSPerkEntry();                                                  // slot 3

    unsigned char cRank;      // 0x08
    unsigned char cPriority;  // 0x09
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }

    template <class U>
    uint32_t Find(const U& arItem)
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

template <class T, class Allocator, class U>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const U& arItem)
{
    uint32_t uiIndex = arArray.Find(arItem);
    if (uiIndex != (uint32_t)-1)
        arArray.RemoveFast(uiIndex);
    return uiIndex != (uint32_t)-1;
}

class BGSPerk
{
public:
    void RemovePerkEntry(BGSPerkEntry* apPerkEntry);

    char pad00[0x68];
    BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator> PerkEntries;  // 0x68
};

// src: PC_PDB_2019 0x140570e60
void BGSPerk::RemovePerkEntry(BGSPerkEntry* apPerkEntry)
{
    RemoveFirstEqual(PerkEntries, apPerkEntry);
    delete apPerkEntry;
}
}   // namespace f4m_140570e60

// @f4 0x140570e90
// BGSPerk::GetIsPlayable   bgsperk.cpp:1181
namespace f4m_140570ea0 {
extern uint64_t pPlayer;
uint64_t TESConditionItem_IsTrue(uint64_t, uint64_t, uint64_t);

void BGSPerk_GetIsPlayable(int64_t argument1)

{
  char value1;
  uint64_t *value2;
  
  value1 = *(char *)(argument1 + 0x5b);
  if (value1 != '\0') {
    value2 = *(uint64_t **)(argument1 + 0x60);
    do {
      if (value2 == (uint64_t *)0x0) {
        return;
      }
      if (*(short *)(value2 + 3) == 0x46) {
        value1 = (char)(TESConditionItem_IsTrue((uint64_t)(value2),(uint64_t)(pPlayer),(uint64_t)(0)));
      }
      value2 = (uint64_t *)*value2;
    } while (value1 != '\0');
  }
  return;
}
}   // namespace f4m_140570ea0

// @f4 0x140570f90
// BGSPerk::PerkEntryRankSortFunction   bgsperk.cpp:1142
namespace f4m_140570fa0 {
struct CompareItem_140570fa0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20();
    uint8_t priority;   
    uint8_t subPriority; 
};

int BGSPerk_PerkEntryRankSortFunction(CompareItem_140570fa0* a, CompareItem_140570fa0* b)
{
    if (a->priority < b->priority)
        return -1;
    if (a->priority > b->priority)
        return 1;
    if (a->subPriority > b->subPriority)
        return -1;
    if (a->subPriority < b->subPriority)
        return 1;
    int va = a->unk20();
    int vb = b->unk20();
    if (va < vb)
        return -1;
    va = a->unk20();
    vb = b->unk20();
    return va > vb ? 1 : 0;
}
}   // namespace f4m_140570fa0

// @f4 0x140571040
// BGSPerk::PerkEntryPrioritySortFunction   bgsperk.cpp:1164
namespace f4m_140571050 {
struct Entry_140571050
{
    unsigned char unknown[8];
    unsigned char index, priority;
};

int BGSPerk_PerkEntryPrioritySortFunction(const Entry_140571050* left, const Entry_140571050* right)
{
    if (left->priority > right->priority) return -1;
    if (left->priority < right->priority) return 1;
    if (left->index < right->index) return -1;
    return left->index > right->index;
}
}   // namespace f4m_140571050

// @f4 0x140571080
// BGSPerk::ApplyPerk   bgsperk.cpp:1210
namespace f4m_140571090 {
class Actor
{
public:
    void ResetCachedValuesForPerk();
};

class BGSPerk;

namespace PerkAdded
{
    struct Event
    {
        Actor* pActor;
        BGSPerk* pPerk;
        unsigned char cRank;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

extern "C" BSTEventSource<PerkAdded::Event>* PerkAdded_QEventSource();

class BGSPerkEntry
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void ApplyPerkEntry(Actor* apActor);
    virtual void RemovePerkEntry(Actor* apActor);

    unsigned char cRank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSPerk : public TESForm
{
public:
    void ApplyPerk(Actor* apActor, unsigned char acOldRank, unsigned char acNewRank);

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t kData;
    void* pPerkConditions;
    BSTArray<BGSPerkEntry*> PerkEntries;
};

// src: PC_PDB_2019 0x140571090
void BGSPerk::ApplyPerk(Actor* apActor, unsigned char acOldRank, unsigned char acNewRank)
{
    for (BSTArray<BGSPerkEntry*>::iterator it = PerkEntries.begin(), itEnd = PerkEntries.end(); it != itEnd; ++it)
    {
        BGSPerkEntry* pEntry = *it;
        if (pEntry)
        {
            unsigned int uiEntryRank = static_cast<unsigned int>(pEntry->cRank) + 1;
            if (uiEntryRank == acOldRank)
                pEntry->RemovePerkEntry(apActor);
            else if (uiEntryRank == acNewRank)
                pEntry->ApplyPerkEntry(apActor);
        }
    }

    apActor->ResetCachedValuesForPerk();

    PerkAdded::Event kEvent;
    kEvent.pActor = apActor;
    kEvent.pPerk = this;
    kEvent.cRank = acNewRank;
    PerkAdded_QEventSource()->Notify(kEvent);
}
}   // namespace f4m_140571090

// @f4 0x140571180
// BGSPerk::RemovePerk   bgsperk.cpp:1240
namespace f4m_140571190 {
struct Child
{
    virtual ~Child();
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
    virtual void Unk0C(void* arg);
};

struct ChildArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Child** begin()
    {
        Child** first = 0;
        if (size)
            first = static_cast<Child**>(data);
        return first;
    }

    Child** end()
    {
        Child** last = 0;
        if (size)
            last = static_cast<Child**>(data) + size;
        return last;
    }
};

struct Container
{
    void* vtable;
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
    ChildArray children;

    void BGSPerk_RemovePerk(void* arg);
};

// Passes the argument to every child in the array (slot 12), skipping empty entries.
void Container::BGSPerk_RemovePerk(void* arg)
{
    for (Child* child : children) {
        if (child)
            child->Unk0C(arg);
    }
}
}   // namespace f4m_140571190

// @f4 0x1405711e0
// BGSPerk::AddPerkEntryPoints   bgsperk.cpp:1249
namespace f4m_1405711f0 {
class Actor;

class BGSPerkEntry {
public:
    virtual ~BGSPerkEntry();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int GetType();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void ApplyToActor(Actor* apActor);
    uint8_t cRank;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator ibegin() { iterator it = { begin() }; return it; }
    iterator iend() { iterator it = { end() }; return it; }
    T* begin() { T* p = 0; if (size) p = (T*)data; return p; }
    T* end() { T* p = 0; if (size) p = (T*)data + size; return p; }
};

class BGSPerk {
public:
    void AddPerkEntryPoints(Actor* apActor, unsigned char acRank);
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t u30;
    uint64_t u38;
    uint64_t u40;
    uint64_t u48;
    uint64_t u50;
    uint64_t Data;
    void* PerkConditions;
    BSTArray<BGSPerkEntry*> PerkEntries;
};

// src: PC_PDB_2019 0x1405711f0
void BGSPerk::AddPerkEntryPoints(Actor* apActor, unsigned char acRank)
{
    for (BSTArray<BGSPerkEntry*>::iterator it = PerkEntries.ibegin(), end = PerkEntries.iend(); it != end; ++it) {
        BGSPerkEntry* entry = *it;
        if (entry && entry->cRank + 1 == acRank && entry->GetType() == 2)
            entry->ApplyToActor(apActor);
    }
}
}   // namespace f4m_1405711f0

// @f4 0x140571280
// BGSPerk::BuildDescriptionString   bgsperk.cpp:1290
namespace f4m_140571290 {
struct FixedString {
  const char *entry;
  void BSFixedString_ctor(const char *) throw();
  void BSFixedString_dtor();
  const char *BSFixedString_QString() const;
  explicit FixedString(const char *text) { BSFixedString_ctor(text); }
  ~FixedString() { BSFixedString_dtor(); }
};
struct BSString {
  BSString() : text(0), length(0), capacity(0) {}
  char *text;
  unsigned short length, capacity;
  void BSStringT_Set(const char *, unsigned);
  void BSStringT_op_add(const char *);
};
extern void BSsprintf(char *, unsigned, const char *, ...);
extern const char *DAT_143731330;
extern const char *DAT_1437312d0;
struct ActorValueInfo {
  const char *ActorValueInfo_QAbbreviation() const;
};
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
};
struct Player {
  unsigned char reference[0x58];
  ActorValueOwner values;
  unsigned short Actor_GetLevel() const;
};
extern Player *pPlayer;
struct Condition {
  Condition *next;
  unsigned char comparisonAndRunOn[16];
  unsigned short function;
  ActorValueInfo *value;
  void *secondParameter;
  unsigned char flags;
  float TESConditionItem_GetComparisonValue() const;
};
struct Description {
  void TESDescription_GetDescription(BSString &, void *) const;
};
struct BGSPerk {
  unsigned char form[0x30];
  Description description;
  unsigned char perkData[0x28];
  signed char requiredLevel;
  Condition *conditions;
  void BGSPerk_BuildDescriptionString(BSString &) const;
};
enum { GetBaseAV = 277, GetPermanentAV = 494 };

// src: PC_PDB_2019 0x140571290
void BGSPerk::BGSPerk_BuildDescriptionString(BSString &out) const {
  static const FixedString gray("<font color='#888888'>");
  static const FixedString close("</font>");
  Condition *condition = conditions;
  char level[64] = "";
  char requirement[64] = "";
  out.BSStringT_Set("", 0);
  signed char needed = requiredLevel;
  if (needed > 0) {
    if (needed <= pPlayer->Actor_GetLevel())
      BSsprintf(level, sizeof(level), "%s %d", DAT_143731330,
                    requiredLevel);
    else {
      const char *suffix = close.BSFixedString_QString();
      signed char displayLevel = requiredLevel;
      BSsprintf(level, sizeof(level), "%s%s %d%s", gray.BSFixedString_QString(),
                    DAT_143731330, displayLevel, suffix);
    }
  }
  for (; condition; condition = condition->next) {
    if (condition->function != GetBaseAV &&
        condition->function != GetPermanentAV)
      continue;
    unsigned char op = condition->flags >> 5;
    if (static_cast<unsigned char>(op - 2) > 1)
      continue;
    ActorValueInfo *value = condition->value;
    if (!value)
      continue;
    const char *name = value->ActorValueInfo_QAbbreviation();
    if (!name)
      continue;
    bool met = (condition->function == GetBaseAV &&
                pPlayer->values.GetBaseActorValue(*value) >=
                    condition->TESConditionItem_GetComparisonValue()) ||
               (condition->function == GetPermanentAV &&
                pPlayer->values.GetPermanentActorValue(*value) >=
                    condition->TESConditionItem_GetComparisonValue());
    int amount = static_cast<int>(condition->TESConditionItem_GetComparisonValue());
    if (met)
      BSsprintf(requirement, sizeof(requirement), "%s %d", name, amount);
    else
      BSsprintf(requirement, sizeof(requirement), "%s%s %d%s",
                    gray.BSFixedString_QString(), name, amount, close.BSFixedString_QString());
  }
  if (level[0] || requirement[0]) {
    out.BSStringT_op_add(DAT_1437312d0);
    if (level[0]) {
      out.BSStringT_op_add(level);
      if (requirement[0])
        out.BSStringT_op_add(", ");
    }
    if (requirement[0])
      out.BSStringT_op_add(requirement);
    out.BSStringT_op_add("\n");
  }
  BSString body;
  description.TESDescription_GetDescription(body, 0);
  out.BSStringT_op_add(body.text ? body.text : "");
  char *allocation = body.text;
  if (allocation) {
    MemoryManager::Instance().Deallocate(allocation, false);
  }
}
}   // namespace f4m_140571290

// @f4 0x140571680
// BGSPerk::GetSPECIALForPerk   bgsperk.cpp:1360
namespace f4m_140571690 {
// src: PC_PDB_2019 0x140571690

struct ActorValueInfo;

struct TESConditionItem
{
    TESConditionItem* next;              // 0x00
    char pad0[0x18 - 0x08];
    unsigned short comparisonType;       // 0x18
    char pad1[0x20 - 0x1a];
    ActorValueInfo* value;               // 0x20
    char pad2[0x30 - 0x28];
    unsigned char comparisonOp;          // 0x30

    float GetComparisonValue() const;
};

struct BGSPerk
{
    char pad0[0x60];
    TESConditionItem* conditions;        // 0x60

    void GetSPECIALForPerk(ActorValueInfo*& arSPECIALInfo, unsigned int& aSPECIALValue) const;
};

void BGSPerk::GetSPECIALForPerk(ActorValueInfo*& arSPECIALInfo, unsigned int& aSPECIALValue) const
{
    TESConditionItem* item = conditions;
    arSPECIALInfo = 0;
    aSPECIALValue = 0;

    if (!item)
        return;

    for (; item; item = item->next)
    {
        if (arSPECIALInfo)
            break;

        unsigned short type = item->comparisonType;
        if (type == 0x1ee || type == 0x115)
        {
            arSPECIALInfo = item->value;

            unsigned char op = item->comparisonOp;
            op = (unsigned char)((op >> 5) - 2);
            if (op > 1)
                aSPECIALValue = 0;
            else
                aSPECIALValue = (unsigned int)(long long)item->GetComparisonValue();
        }
    }
}
}   // namespace f4m_140571690

// @f4 0x140571730
// BGSPerk::FindPerkInRanksVisitor::operator()   bgsperk.cpp:121
namespace f4m_140571740 {
uint32_t BGSPerk_FindPerkInRanksVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value2 != value1)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140571740

// @f4 0x140571760
// BGSPerk::AddPerkVisitor::operator()   bgsperk.cpp:139
namespace f4m_140571770 {
struct Manager140571770;

extern Manager140571770* TaskQueueInterface_pInstance;

struct Owner140571770 {
    uint8_t unk00[0x5a];
    uint8_t maxLevel;
};

struct Source140571770 {
    void* unk00;
    void* target;
    Owner140571770* owner;
    uint8_t level;
    bool changed;
};

struct Record140571770 {
    Owner140571770* owner;
    uint8_t level;
};

void TaskQueueInterface_QueueApplyPerk(Manager140571770* manager, void* target, Owner140571770* owner, uint8_t oldLevel, uint8_t newLevel);

// Moves the record to the source's level when it belongs to the same owner and the level is allowed.
uint32_t BGSPerk_AddPerkVisitor_op_call(Source140571770* source, Record140571770* record)
{
    if (record && record->owner == source->owner && record->level != source->level &&
        source->level <= source->owner->maxLevel) {
        TaskQueueInterface_QueueApplyPerk(TaskQueueInterface_pInstance, source->target, source->owner, record->level, source->level);
        record->level = source->level;
        source->changed = true;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140571770

// @f4 0x1405717e0
// BGSPerk::ApplyPerksVisitor::operator()   bgsperk.cpp:161
namespace f4m_1405717f0 {
uint64_t TaskQueueInterface_QueueApplyPerk(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

extern uint64_t TaskQueueInterface_pInstance;

uint32_t BGSPerk_ApplyPerksVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value4 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueApplyPerk(value4, value3, value1, 0, static_cast<uint8_t>(static_cast<uint32_t>(value2)));
    return 1;
}
}   // namespace f4m_1405717f0

// @f4 0x140571820
// <lambda_750c1e7bf1534f1a17e4fe50cfa50ff7>::operator()   bgsbasealias.h:166
namespace f4m_140571830 {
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
int lambda_750c1e7b_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140571830

// @f4 0x140571850
// <lambda_750c1e7bf1534f1a17e4fe50cfa50ff7>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140571860 {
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
int lambda_750c1e7b(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140571860

// @f4 0x140571880
// PerkAdded::`anonymous namespace'::QEventSource   bgsperk.cpp:94
namespace f4m_140571890 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140571890 {
public:
    BSTEventSource_140571890() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459da6d8;
extern BSTEventSource_140571890 evtSource_f;
void QEventSource_2_destroy_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140571890* GetEventSource_140571890()
{
    if (!(DAT_1459da6d8 & 1)) {
        DAT_1459da6d8 |= 1;
        evtSource_f.BSTEventSource_140571890::BSTEventSource_140571890();
        atexit_f(QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140571890

// @f4 0x1405719b0
// <lambda_7e127bf08498a390ac8a05e6243c2bac>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405719c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7e127bf0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405719c0

// @f4 0x140571a30
// <lambda_1e33c37cc625901f499a857be07c8619>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140571a40 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1e33c37c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140571a40

// @f4 0x140571ab0
// <lambda_483b34115f5e5d3aee36ec18f8f02e5b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140571ac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_483b3411_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140571ac0

// @f4 0x140571b60
// <lambda_1d3acd34dbb31a63ec20dbe1ad3348ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140571b70 {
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

bool lambda_1d3acd34_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140571b70

// @f4 0x140571bb0
// <lambda_1d3acd34dbb31a63ec20dbe1ad3348ac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140571bc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1d3acd34(ManagedObject* const& object)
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
}   // namespace f4m_140571bc0

// @f4 0x140571c30
// <lambda_41a1a38055b24380b755dfc123e7afdd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140571c40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_41a1a380_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140571c40

// @f4 0x140571c50
// <lambda_41a1a38055b24380b755dfc123e7afdd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140571c60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_41a1a380(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140571c60

// @f4 0x140571c80
// <lambda_c4dbb8ce8e04ee78b7382d52110486c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140571c90 {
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

bool lambda_c4dbb8ce_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140571c90

// @f4 0x140571cd0
// <lambda_c4dbb8ce8e04ee78b7382d52110486c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140571ce0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4dbb8ce(ManagedObject* const& object)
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
}   // namespace f4m_140571ce0

// @f4 0x140571d30
// ClearArray<BGSPerkEntry,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140571d40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int);
};

void BSTArrayHeapAllocator_Deallocate(Object*);

void ClearArray_f(Object* apArg1, unsigned char apArg2)
{
    void* value;
    if (apArg1->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m0;
    }
    void* value3;
    if (apArg1->m10 == 0)
    {
        value3 = 0;
    }
    else
    {
        value3 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    Object2* value5 = (Object2*)value;
    if ((void*)value != (void*)value3)
    {
        Object2* cur = (Object2*)value;
        do
        {
            if (cur->m0 != 0)
            {
                cur->m0->vf3(1);
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value3);
        value5 = cur;
    }
    if (apArg1->m0 != 0)
    {
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
    }
}
}   // namespace f4m_140571d40

// @f4 0x140571e50
// Find<BSTEventSink<PerkAdded::Event> *,ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *,BSTEventSink<PerkAdded::Event> *>,BSTArrayHeapAllocator,BSTEventSink<PerkAdded::Event> *>   bstarrayalg.h:197
namespace f4m_140571e60 {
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
}   // namespace f4m_140571e60

// @f4 0x140571ea0
// Find<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator,BSTEventSink<PerkAdded::Event> *>   bstarrayalg.h:220
namespace f4m_140571eb0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140571eb0

// @f4 0x140571ef0
// Find<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>,BSTArrayHea   bstarrayalg.h:197
namespace f4m_140571f00 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140571f00

// @f4 0x140571f40
// Find<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>   bstarrayalg.h:220
namespace f4m_140571f50 {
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
}   // namespace f4m_140571f50

// @f4 0x140571f90
// Find<BGSPerkEntry *,ArrayEqualFunctor<BGSPerkEntry *,BGSPerkEntry *>,BSTArrayHeapAllocator,BGSPerkEntry *>   bstarrayalg.h:197
namespace f4m_140571fa0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140571fa0

// @f4 0x140571fe0
// Find<BGSPerkEntry *,BSTArrayHeapAllocator,BGSPerkEntry *>   bstarrayalg.h:220
namespace f4m_140571ff0 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t unknown0c;
    uint32_t count;

    uint32_t Find_6(void* const& value) const;
};

uint32_t PointerArray::Find_6(void* const& value) const
{
    const uint32_t notFound = uint32_t(-1);
    uint32_t found = notFound;
    uint32_t index = 0;
    const uint32_t length = count;
    if (length)
    {
        do
        {
            if (found != notFound)
                break;
            if (entries[index] == value)
                found = index;
            ++index;
        } while (index < length);
    }
    return found;
}
}   // namespace f4m_140571ff0

// @f4 0x140572030
// FindFirstGreaterEqualSorted<BGSPerkEntry *,int __cdecl(BGSPerkEntry *,BGSPerkEntry *),BSTArrayHeapAllocator,BGSPerkEntry *>   bstarrayalg.inl:262
namespace f4m_140572040 {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct BSTArray_140cf51f0 {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_140572040

// @f4 0x1405720d0
// FindFirstGreaterEqualSorted<BGSPerkEntry *,int __cdecl(BGSPerkEntry *,BGSPerkEntry *),BSTArrayHeapAllocator,BGSPerkEntry *>   bstarrayalg.inl:210
namespace f4m_1405720e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1405720e0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_1405720e0(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted_1405720e0<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1405720e0

// @f4 0x140572170
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSPerkEntry> >   bstarray.h:676
namespace f4m_140572180 {
// src: PC_PDB_2019 0x140572180

class BGSPerkEntry
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(uint32_t auiFlags);
};

struct PerkEntryAllocator_140572180
{
    BGSPerkEntry** data;     // +0x00
    uint32_t capacity;       // +0x08
};

struct PerkEntryArray_140572180 : PerkEntryAllocator_140572180
{
    uint32_t size;           // +0x10

    BGSPerkEntry** begin()
    {
        BGSPerkEntry** first = 0;
        if (size)
            first = data;
        return first;
    }

    BGSPerkEntry** end()
    {
        BGSPerkEntry** last = 0;
        if (size)
            last = data + size;
        return last;
    }

    int BSTArray_ForEach(void* arFunctor);
};

// Deletes every perk entry held by the array.
int PerkEntryArray_140572180::BSTArray_ForEach(void* arFunctor)
{
    BGSPerkEntry** it = begin();
    BGSPerkEntry** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->DeleteThis(1);
    }
    return 1;
}
}   // namespace f4m_140572180

// @f4 0x1405721d0
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ApplyPerkEntryPointsVisitor>   bstarray.h:676
namespace f4m_1405721e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class Actor;

enum PERK_ENTRY_TYPE
{
    kPerkEntryQuest = 0,
    kPerkEntryAbility = 1,
    kPerkEntryEntryPoint = 2
};

// One effect of a perk rank: a quest stage, an ability or an entry point.
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(uint32_t auiArgCount, void** appArgs) = 0;
    virtual uint8_t GetFunction() = 0;
    virtual void* GetFunctionData() = 0;
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() = 0;
    // The next six slots are not called here; their names are provisional and only their positions matter.
    virtual void ReleaseReferences();
    virtual void InitItem();
    virtual void SaveEntry();
    virtual void LoadEntry();
    virtual void PostLoad();
    virtual void RemovePerkEntry(Actor* apOwner);
    virtual void ApplyPerkEntry(Actor* apOwner);

    uint8_t cRank;
    uint8_t cPriority;
};

namespace
{
    // Applies the entry points of one perk rank to an actor.
    struct ApplyPerkEntryPointsVisitor
    {
        BSContainer::ForEachResult operator()(BGSPerkEntry* apEntry)
        {
            if (apEntry && apEntry->cRank + 1 == cRank && apEntry->GetType() == kPerkEntryEntryPoint)
            {
                apEntry->ApplyPerkEntry(pOwner);
            }
            return BSContainer::kContinue;
        }

        Actor* pOwner;
        uint8_t cRank;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_2(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1405721e0
// BSTArray<BGSPerkEntry*>::ForEach<ApplyPerkEntryPointsVisitor>: calls the functor for each element until it stops.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>::BSTArray_ForEach_2<ApplyPerkEntryPointsVisitor>(
    ApplyPerkEntryPointsVisitor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSPerkEntry* const& rpEntry : *this)
    {
        eResult = arFunctor(rpEntry);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1405721e0

// @f4 0x140572260
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ApplyPerkVisitor>   bstarray.h:676
namespace f4m_140572270 {
class Listener2 {
public:
    virtual void v00(void* a);
    virtual void v01(void* a);
    virtual void v02(void* a);
    virtual void v03(void* a);
    virtual void v04(void* a);
    virtual void v05(void* a);
    virtual void v06(void* a);
    virtual void v07(void* a);
    virtual void v08(void* a);
    virtual void v09(void* a);
    virtual void v10(void* a);
    virtual void v11(void* a);
    virtual void v12(void* a);
    virtual void v13(void* a);
};

struct Event {
    void* data;
    uint8_t kind;
    uint8_t other;
};

class ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Listener2** begin() const { return empty() ? 0 : static_cast<Listener2**>(data); }
    Listener2** end() const { return empty() ? 0 : static_cast<Listener2**>(data) + size; }
};

class Dispatcher {
public:
    int Dispatch(Event* ev);

    ListenerArray listeners;
};

int Dispatcher::Dispatch(Event* ev)
{
    for (Listener2* l : listeners) {
        if (l) {
            uint32_t k = (uint32_t)*((uint8_t*)l + 8) + 1;
            if (k == ev->kind) {
                (*(void (**)(Listener2*, void*))(*(uint8_t**)l + 0x60))(l, ev->data);
            } else if (k == ev->other) {
                (*(void (**)(Listener2*, void*))(*(uint8_t**)l + 0x58))(l, ev->data);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140572270

// @f4 0x1405722e0
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::InitItemsPerkVisitor>   bstarray.h:676
namespace f4m_1405722f0 {
class Item
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030(void* value);
};

class ItemList
{
public:
    uint32_t BSTArray_ForEach_3(void* const& target);

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::BSTArray_ForEach_3(void* const& target)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        Item* item = *begin;
        if (item)
            item->unknown030(target);
    }
    return 1;
}
}   // namespace f4m_1405722f0

// @f4 0x140572340
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::RemovePerkVisitor>   bstarray.h:676
namespace f4m_140572350 {
struct Target {
    virtual ~Target();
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
    virtual void Unk0C(void* value);
};

struct TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    Target** begin()
    {
        Target** first = 0;
        if (size)
            first = static_cast<Target**>(data);
        return first;
    }
    Target** end()
    {
        Target** last = 0;
        if (size)
            last = static_cast<Target**>(data) + size;
        return last;
    }
};

// Passes the value to every target in the array.
int BSTArray_ForEach_4(TargetArray& targets, void* const& value)
{
    for (Target* target : targets) {
        if (target)
            target->Unk0C(value);
    }
    return 1;
}
}   // namespace f4m_140572350

// @f4 0x1405723a0
// TESDataHandler::ForEachFormOfType<<lambda_545ed3d35397db87eb91348196afd2cc> >   tesdatahandler.h:413
namespace f4m_1405723b0 {
class BGSPerk : public TESForm
{
public:
    bool IsDeletedFlagSet() const { return (static_cast<uint8_t>(iFormFlags >> 5) & 1) != 0; }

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
    uint64_t unk70;
    uint64_t unk78;
    BGSPerk* pNextPerk;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct TESDataHandlerHeader
{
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
    void* pObjectList;
};

struct PerkCycleCheckLambda
{
    const uint32_t* pMaxDepth;

    bool operator()(TESForm* apForm) const
    {
        BGSPerk* pPerk = static_cast<BGSPerk*>(apForm);
        if (pPerk && !pPerk->IsDeletedFlagSet())
        {
            BGSPerk* pCur = pPerk->pNextPerk;
            uint32_t uiDepth = 0;
            while (pCur && pCur != pPerk && uiDepth < *pMaxDepth)
            {
                pCur = pCur->pNextPerk;
                ++uiDepth;
            }
            if (uiDepth >= *pMaxDepth || (!pCur && uiDepth != 0))
            {
                pPerk->pNextPerk = 0;
            }
        }
        return true;
    }
};

class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, const PerkCycleCheckLambda& arFunc);

    TESDataHandlerHeader kHeader;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1405723b0
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const PerkCycleCheckLambda& arFunc)
{
    BSTArray<TESForm*>& rArray = pFormArrayA[static_cast<int32_t>(aeType)];
    BSTArray<TESForm*>::iterator it = rArray.begin();
    BSTArray<TESForm*>::iterator itEnd = rArray.end();
    for (; it != itEnd; ++it)
    {
        if (!arFunc(*it))
            break;
    }
}
}   // namespace f4m_1405723b0

// @f4 0x140572440
// TESFile::GetChunkDataStructStream<QuestPerkEntryData>   tesfile.h:638
namespace f4m_140572450 {
// A temporary buffer of a given size, allocated and freed by the two routines.
struct ScratchBuffer {
    ScratchBuffer(uint32_t bytes) throw() : size(bytes) { BSStreamer_ScrapAllocator_Allocate(); }
    ~ScratchBuffer() throw() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate() throw();
    void BSStreamer_ScrapAllocator_Free() throw();

    uint8_t* data;
    uint32_t size;
};

// A temporary buffer together with the position reading has reached in it.
struct ChunkReader : ScratchBuffer {
    ChunkReader(uint32_t bytes, const uint16_t& fileVersion) throw() : ScratchBuffer(bytes), cursor(data), version(fileVersion)
    {
    }

    // Copies the next bytes of the buffer into the value.
    template <class Type>
    void Read(Type& value) throw()
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (uint32_t i = 0; i < sizeof(Type); ++i) {
            bytes[i] = *cursor++;
        }
    }

    const uint8_t* cursor;
    uint16_t version;
};

// What the chunk holds: a form (stored as its id until it is resolved) and a 16-bit value.
struct ChunkData {
    void* form;
    uint16_t unk08;
};

struct File {
    bool TESFile_GetChunkData(void* buffer, uint32_t size) throw();
    bool TESFile_GetChunkDataStructStream(ChunkData* data);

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t chunkSize;
};

// Reads the current chunk into a temporary buffer and takes the form id and the 16-bit value from it. Returns whether
// the chunk could be read.
bool File::TESFile_GetChunkDataStructStream(ChunkData* data)
{
    ChunkReader reader(chunkSize, version);
    bool read = TESFile_GetChunkData(reader.data, reader.size);
    if (read) {
        uint32_t formID = 0;
        reader.Read(formID);
        reader.Read(data->unk08);
        data->form = reinterpret_cast<void*>(static_cast<uintptr_t>(formID));
    }
    return read;
}
}   // namespace f4m_140572450

// @f4 0x140572520
// IsInArray<BSTEventSink<PerkAdded::Event> *,ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *,BSTEventSink<PerkAdded::Event> *>,BSTArrayHeapAllocator,BSTEventSink<PerkAdded::Event> *>   bstarrayalg.h:305
namespace f4m_140572530 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140572530

// @f4 0x140572580
// IsInArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator,BSTEventSink<PerkAdded::Event> *>   bstarrayalg.h:310
namespace f4m_140572590 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140572590

// @f4 0x1405725e0
// IsInArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>,BSTArr   bstarrayalg.h:305
namespace f4m_1405725f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405725f0

// @f4 0x140572640
// IsInArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator,BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>   bstarrayalg.h:310
namespace f4m_140572650 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool IsInArray_4(void* const& value) const;
};

bool PointerArray::IsInArray_4(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace f4m_140572650

// @f4 0x1405726a0
// RemoveFirstEqual<BGSPerkEntry *,ArrayEqualFunctor<BGSPerkEntry *,BGSPerkEntry *>,BSTArrayHeapAllocator,BGSPerkEntry *>   bstarrayalg.h:409
namespace f4m_1405726b0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405726b0

// @f4 0x140572740
// RemoveFirstEqual<BGSPerkEntry *,BSTArrayHeapAllocator,BGSPerkEntry *>   bstarrayalg.h:417
namespace f4m_140572750 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140572750

// @f4 0x1405727e0
// SortedInsert<BGSPerkEntry *,int __cdecl(BGSPerkEntry *,BGSPerkEntry *),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1405727f0 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1405727f0

// @f4 0x140572830
// BSScrapArray<ExtraInstanceData>::BSScrapArray<ExtraInstanceData>   bsscraparray.inl:23
namespace f4m_140572840 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140572840 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140572840* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140572840* Cls140572840::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140572840

// @f4 0x140572860
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140572870 {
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
}   // namespace f4m_140572870

// @f4 0x140572880
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140572890 {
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
}   // namespace f4m_140572890

// @f4 0x1405728a0
// BSTArray<ExtraInstanceData,BSScrapArrayAllocator>::BSTArray<ExtraInstanceData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1405728b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405728b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405728b0* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls1405728b0* Cls1405728b0::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1405728b0

// @f4 0x140572930
// BSTEventSource<PerkAdded::Event>::BSTEventSource<PerkAdded::Event>   bstevent.h:126
namespace f4m_140572940 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140572940 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140572940();
};

// Starts unlocked with empty lists.
LockedLists140572940::LockedLists140572940() : flag(false)
{
}
}   // namespace f4m_140572940

// @f4 0x1405729a0
// ConcreteFormFactory<BGSPerk,95>::ConcreteFormFactory<BGSPerk,95>   tesform.h:206
namespace f4m_1405729b0 {
class TESForm;
class BGSPerk;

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
ConcreteFormFactory<BGSPerk, 95>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(95, this);
}
}   // namespace f4m_1405729b0

// @f4 0x140572a80
// BSScrapArray<ExtraInstanceData>::~BSScrapArray<ExtraInstanceData>
namespace f4m_140572a90 {
extern "C" {
void BSScrapArrayAllocator_Deallocate(void* self);
void BSTArrayBase_dtor(uint32_t* self);
}

struct Element {
    virtual void Destroy(uint32_t flag) = 0;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

struct Container {
    uint64_t f00;
    Element* elements;
    uint64_t f10;
    uint32_t count;
};

// BSScrapArray_dtor: destroy the elements, then release the array block.
void BSScrapArray_dtor(Container* self)
{
    Element* p = self->elements;
    if (p) {
        uint32_t c = self->count;
        if (c) {
            uint64_t n = c;
            do {
                p->Destroy(0);
                ++p;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace f4m_140572a90

// @f4 0x140572ae0
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140572af0 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkAdded_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140572af0

// @f4 0x140572b20
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::~BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140572b30 {
struct BGSPerkEntry;  // BGSPerkEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSPerkEntryPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140572b30

// @f4 0x140572b60
// BSTArray<ExtraInstanceData,BSScrapArrayAllocator>::~BSTArray<ExtraInstanceData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140572b70 {
struct Entry
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x20];
};

struct Object
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_3(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_140572b70

// @f4 0x140572c20
// BSTEventSource<PerkAdded::Event>::~BSTEventSource<PerkAdded::Event>
namespace f4m_140572c30 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140572c30

// @f4 0x140572cc0
// ConcreteFormFactory<BGSPerk,95>::~ConcreteFormFactory<BGSPerk,95>   tesform.h:207
namespace f4m_140572cd0 {
class TESForm;
class BGSPerk;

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
ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(95);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140572cd0

// @f4 0x140572e20
// BSContainer::ArrayElementDeleter<BGSPerkEntry>::operator()   bstarrayalg.h:114
namespace f4m_140572e30 {
struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* context, Interface* target)
{
    if (target != NULL)
    {
        target->unknown018(1);
    }
    return 1;
}
}   // namespace f4m_140572e30

// @f4 0x140572e80
// `anonymous namespace'::ApplyPerkEntryPointsVisitor::operator()   bgsperk.cpp:897
namespace f4m_140572e90 {
class Node_140572e90
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t GetType();                 // 0x20
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Attach(void* value);          // 0x58

    uint8_t depth;              // 0x08
};

// Visit callback: attaches the value to direct children (one level deeper) of type 2.
struct AttachVisitor_140572e90
{
    uint32_t ApplyPerkEntryPointsVisitor_op_call(Node_140572e90* node);

    void* value;                // 0x00
    uint8_t depth;              // 0x08
};

uint32_t AttachVisitor_140572e90::ApplyPerkEntryPointsVisitor_op_call(Node_140572e90* node)
{
    if (node && node->depth + 1 == depth && node->GetType() == 2)
        node->Attach(value);
    return 1;
}
}   // namespace f4m_140572e90

// @f4 0x140572ed0
// `anonymous namespace'::ApplyPerkVisitor::operator()   bgsperk.cpp:849
namespace f4m_140572ee0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);

uint64_t ApplyPerkVisitor_op_call(uint64_t *argument1,int64_t *argument2)



{

  if (argument2 != (int64_t *)0x0) {

    if (*(uint8_t *)(argument2 + 1) + 1 == (uint32_t)*(uint8_t *)(argument1 + 1)) {

      (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x60)))((uint64_t)(argument2), (uint64_t)(*argument1));

      return 1;

    }

    if (*(uint8_t *)(argument2 + 1) + 1 == (uint32_t)*(uint8_t *)((int64_t)argument1 + 9)) {

      (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*argument1));

    }

  }

  return 1;

}
}   // namespace f4m_140572ee0

// @f4 0x140572f20
// `anonymous namespace'::InitItemsPerkVisitor::operator()   bgsperk.cpp:827
namespace f4m_140572f30 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030(uint64_t value) = 0;
};

struct Source
{
    uint64_t unknown000;
};

uint32_t InitItemsPerkVisitor_op_call(Source* source, Object* object)
{
    if (object != NULL)
    {
        object->unknown030(source->unknown000);
    }
    return 1;
}
}   // namespace f4m_140572f30

// @f4 0x140572f50
// `anonymous namespace'::RemovePerkVisitor::operator()   bgsperk.cpp:877
namespace f4m_140572f60 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(void* value) = 0;
};

struct Owner
{
    void* unknown000;
};

int RemovePerkVisitor_op_call(Owner* owner, Object* object)
{
    if (object != NULL)
    {
        object->unknown060(owner->unknown000);
    }
    return 1;
}
}   // namespace f4m_140572f60

// @f4 0x140572fa0
// TESCondition::`vector deleting destructor'
namespace f4m_140572fb0 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;

    void* TESCondition_vector_deleting_destructor(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESCondition_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeStringStorage(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

void* FixedString::TESCondition_vector_deleting_destructor(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        FixedString* end = this + count;
        while (--count >= 0)
        {
            TESCondition_dtor(--end);
        }
        if (flags & 1)
        {
            FreeStringStorage(header);
        }
        return header;
    }

    TESCondition_dtor(this);
    if (flags & 1)
    {
        FreeStringStorage(this);
    }
    return this;
}
}   // namespace f4m_140572fb0

// @f4 0x140573080
// ConcreteFormFactory<BGSPerk,95>::`scalar deleting destructor'
namespace f4m_140573090 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb6618[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSPerk; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSPerk(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb6618;
    IFormFactory_UnregisterFormFactory(95);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140573090

// @f4 0x1405730f0
// ConcreteObjectFormFactory<BGSPerk,95,39,0>::`scalar deleting destructor'
namespace f4m_140573100 {
// ConcreteObjectFormFactory_scalar_deleting_destructor: virtual slot 0 of ?$ConcreteObjectFormFactory@VBGSPerk@@$0FP@$0CH@$0A@ (src: RTTI).
// The stored vftable belongs to ?$ConcreteFormFactory@VBGSPerk@@$0FP@@ (src: RTTI).

extern "C" {
    void IFormFactory_UnregisterFormFactory(unsigned char a);
    void IFormFactory_dtor(void* self);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142cb6618;

struct ConcreteFormFactoryBase {
    void* vftable;
};

ConcreteFormFactoryBase* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactoryBase* self, int flags)
{
    self->vftable = (void*)&DAT_142cb6618;
    IFormFactory_UnregisterFormFactory(0x5f);
    IFormFactory_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140573100

// @f4 0x140573160
// BGSAbilityPerkEntry::`scalar deleting destructor'
namespace f4m_140573170 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb6108;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSAbilityPerkEntry_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb6108;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140573170

// @f4 0x1405731b0
// BGSEntryPointPerkEntry::`scalar deleting destructor'
namespace f4m_1405731c0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142cb6258[];
    extern char DAT_142cb6108[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void BGSEntryPointPerkEntry_ClearData(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSEntryPointPerkEntry_scalar_deleting_destructor {
    void* vptr;

    BGSEntryPointPerkEntry_scalar_deleting_destructor(int flag);
};

BGSEntryPointPerkEntry_scalar_deleting_destructor::BGSEntryPointPerkEntry_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142cb6258;
    BGSEntryPointPerkEntry_ClearData(this);
    vptr = DAT_142cb6108;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1405731c0

// @f4 0x140573220
// BGSPerk::`scalar deleting destructor'
namespace f4m_140573230 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSPerk_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPerk_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSPerk_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140573230

// @f4 0x140573280
// BGSPerkEntry::`scalar deleting destructor'
namespace f4m_140573290 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb6108;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPerkEntry_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb6108;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140573290

// @f4 0x1405732d0
// BGSQuestPerkEntry::`scalar deleting destructor'
namespace f4m_1405732e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb6108;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSQuestPerkEntry_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb6108;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405732e0

// @f4 0x140573320
// `anonymous namespace'::MainStatusHandler::`scalar deleting destructor'
namespace f4m_140573330 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4df38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* MainStatusHandler_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4df38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140573330

// @f4 0x140573370
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140573380 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140573380

// @f4 0x1405733d0
// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405733e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405733e0

// @f4 0x140573430
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140573440 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkAdded_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkAdded_Event*));
}
}   // namespace f4m_140573440

// @f4 0x140573470
// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140573480 {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent*));
}
}   // namespace f4m_140573480

// @f4 0x1405734b0
// BGSPerkEntry::CheckConditionFilters   bgsperk.h:116
namespace f4m_1405734c0 {
class BGSPerkEntry;

bool BGSPerkEntry_CheckConditionFilters(const BGSPerkEntry*)
{
    return false;
}
}   // namespace f4m_1405734c0

// @f4 0x1405734c0
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405734d0 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkAdded_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405734d0

// @f4 0x1405734f0
// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140573500 {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140573500

// @f4 0x140573520
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140573530 {
struct BGSPerkEntry;  // BGSPerkEntry

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSPerkEntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140573530

// @f4 0x140573550
// BSTArray<ExtraInstanceData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140573560 {
struct Element_140573560
{
    virtual ~Element_140573560();
    char pad08[0x20];
};

struct Container_140573560
{
    char pad00[8];
    Element_140573560* data;          // 0x08
    char pad10[8];
    uint32_t size;                    // 0x18

    void BSTArray_Clear(bool freeMemory);
};

void BSScrapArrayAllocator_Deallocate(Container_140573560* self);

void Container_140573560::BSTArray_Clear(bool freeMemory)
{
    Element_140573560* p = data;
    if (p)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t k = n;
            Element_140573560* e = p;
            do { e->~Element_140573560(); ++e; --k; } while (k);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
}
}   // namespace f4m_140573560

// @f4 0x1405735c0
// BGSPerkEntry::ClearData   bgsperk.h:125
namespace f4m_1405735d0 {
// Does nothing (an empty override or callback).
void BGSPerkEntry_ClearData()
{
}
}   // namespace f4m_1405735d0

// @f4 0x1405735d0
// BSTArray<ExtraInstanceData,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1405735e0 {
// ExtraInstanceData (40 bytes)
struct ExtraInstanceData {
    // ExtraInstanceData::ExtraInstanceData  // src: modding community (Buffout 4 PDB)
    void ExtraInstanceData_ctor();

    uint8_t bytes[40];
};
class ScrapHeap;

// BSTArray<ExtraInstanceData, BSScrapArrayAllocator>
struct ExtraInstanceDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void ExtraInstanceDataArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    ExtraInstanceData* item = &static_cast<ExtraInstanceData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->ExtraInstanceData_ctor();
        }
        ++item;
    }
}
}   // namespace f4m_1405735e0

// @f4 0x140573620
// ConcreteFormFactory<BGSPerk,95>::Create   tesform.h:210
namespace f4m_140573630 {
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

// BGSPerk: a form class (0x98 bytes).
class BGSPerk {
public:
    // BGSPerk::BGSPerk  // src: modding community (Buffout 4 PDB)
    TESForm* BGSPerk_ctor();
};

// ConcreteFormFactory<BGSPerk, 95>: makes the forms of type 95.
class BGSPerkFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSPerk.
TESForm* BGSPerkFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x98, 0, false);  // sizeof(BGSPerk)
    if (memory) {
        return static_cast<BGSPerk*>(memory)->BGSPerk_ctor();
    }
    return nullptr;
}
}   // namespace f4m_140573630

// @f4 0x140573670
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140573680 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140573680

// @f4 0x140573680
// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140573690 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140573690

// @f4 0x140573690
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405736a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1405736a0

// @f4 0x1405736a0
// BSTArray<ExtraInstanceData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1405736b0 {
struct Element_1405736b0
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Owner_1405736b0
{
    void* field00;
    Element_1405736b0* elements;
};

void BSTArray_DestructItems_4(Owner_1405736b0* owner, uint32_t index, uint32_t count)
{
    Element_1405736b0* element = (Element_1405736b0*)((char*)owner->elements + (uint64_t)index * 40);
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_1405736b0

// @f4 0x140573720
// ConcreteFormFactory<BGSPerk,95>::GetFormID   tesform.h:219
namespace f4m_140573730 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSPerk;

const ENUM_FORM_ID kPERK = static_cast<ENUM_FORM_ID>(0x5F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSPerk, kPERK>*)
{
    return kPERK;
}
}   // namespace f4m_140573730

// @f4 0x140573730
// ConcreteFormFactory<BGSPerk,95>::GetFormName   tesform.h:215
namespace f4m_140573740 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140573740

// @f4 0x140573740
// BGSEntryPointPerkEntry::GetFunction   bgsperk.h:296
namespace f4m_140573750 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
};

unsigned int BGSEntryPointPerkEntry_GetFunction(UnkObject* self) {
    return self->unk11;
}
}   // namespace f4m_140573750

// @f4 0x140573750
// BGSPerkEntry::GetFunction   bgsperk.h:117
namespace f4m_140573760 {
class BGSPerkEntry;

bool BGSPerkEntry_GetFunction(const BGSPerkEntry*)
{
    return false;
}
}   // namespace f4m_140573760

// @f4 0x140573760
// BGSEntryPointPerkEntry::GetFunctionData   bgsperk.h:297
namespace f4m_140573770 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointPerkEntry_GetFunctionData(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140573770

// @f4 0x140573770
// BGSPerkEntry::GetFunctionData   bgsperk.h:118
namespace f4m_140573780 {
class BGSPerkEntry;

int BGSPerkEntry_GetFunctionData(const BGSPerkEntry*)
{
    return 0;
}
}   // namespace f4m_140573780

// @f4 0x140573780
// BGSPerk::GetLevel   bgsperk.h:457
namespace f4m_140573790 {
struct ObjectWithByte59 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  uint8_t unk58;
  uint8_t value59;
};

int BGSPerk_GetLevel(const ObjectWithByte59 *object) { return object->value59; }
}   // namespace f4m_140573790

// @f4 0x140573790
// BGSPerk::GetNumRanks   bgsperk.h:453
namespace f4m_1405737a0 {
struct UnkObject {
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
    uint16_t unk58;
    uint8_t unk5A;
};

unsigned int BGSPerk_GetNumRanks(UnkObject* self) {
    return self->unk5A;
}
}   // namespace f4m_1405737a0

// @f4 0x1405737a0
// ConcreteObjectFormFactory<BGSPerk,95,39,0>::GetObjectCategory   tesform.h:235
namespace f4m_1405737b0 {
int ConcreteObjectFormFactory_GetObjectCategory(void* self)
{
    return 0;
}
}   // namespace f4m_1405737b0

// @f4 0x1405737b0
// ConcreteObjectFormFactory<BGSPerk,95,39,0>::GetObjectName   tesform.h:233
namespace f4m_1405737c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405737c0

// @f4 0x1405737c0
// ConcreteObjectFormFactory<BGSPerk,95,39,0>::GetObjectType   tesform.h:234
namespace f4m_1405737d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSPerk;

const OBJECT_TYPE kBGSPerkObjectType = static_cast<OBJECT_TYPE>(39);
typedef ConcreteObjectFormFactory<
    BGSPerk, static_cast<ENUM_FORM_ID>(0x5F),
    kBGSPerkObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSPerkObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSPerkObjectFactory*)
{
    return kBGSPerkObjectType;
}
}   // namespace f4m_1405737d0

// @f4 0x1405737d0
// BGSPerkEntry::GetPriority   bgsperk.h:143
namespace f4m_1405737e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
};

unsigned int BGSPerkEntry_GetPriority(UnkObject* self) {
    return self->unk09;
}
}   // namespace f4m_1405737e0

// @f4 0x1405737e0
// BGSPerkEntry::GetRank   bgsperk.h:142
namespace f4m_1405737f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int BGSPerkEntry_GetRank(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405737f0

// @f4 0x1405737f0
// BGSAbilityPerkEntry::GetType   bgsperk.h:242
namespace f4m_140573800 {
// src: RTTI .?AVBGSAbilityPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSAbilityPerkEntry {
public:
    virtual uint32_t BGSAbilityPerkEntry_GetType();  // vtable slot 4
};

// Returns the constant 1 for this class.
uint32_t BGSAbilityPerkEntry::BGSAbilityPerkEntry_GetType()
{
    return 1;
}
}   // namespace f4m_140573800

// @f4 0x140573800
// BGSEntryPointPerkEntry::GetType   bgsperk.h:294
namespace f4m_140573810 {
// src: RTTI .?AVBGSEntryPointPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointPerkEntry {
public:
    virtual uint32_t BGSEntryPointPerkEntry_GetType();  // vtable slot 4
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointPerkEntry::BGSEntryPointPerkEntry_GetType()
{
    return 2;
}
}   // namespace f4m_140573810

// @f4 0x140573810
// BGSQuestPerkEntry::GetType   bgsperk.h:201
namespace f4m_140573820 {
class BGSQuestPerkEntry;

int BGSQuestPerkEntry_GetType(const BGSQuestPerkEntry*)
{
    return 0;
}
}   // namespace f4m_140573820

// @f4 0x140573820
// BGSPerkEntry::InitItem   bgsperk.h:126
namespace f4m_140573830 {
// src: RTTI .?AVBGSPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPerkEntry {
public:
    virtual void BGSPerkEntry_InitItem();  // vtable slot 6
    virtual bool BGSPerkEntry_Load();  // vtable slot 7
};

// Does nothing in this class.
void BGSPerkEntry::BGSPerkEntry_InitItem()
{
}
}   // namespace f4m_140573830

// @f4 0x140573830
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140573840 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140573840

// @f4 0x1405738a0
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1405738b0 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_1405738b0

// @f4 0x1405738e0
// BGSPerkEntry::Load   bgsperk.h:133
namespace f4m_1405738f0 {
// src: RTTI .?AVBGSPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPerkEntry {
public:
    virtual void BGSPerkEntry_InitItem();  // vtable slot 6
    virtual bool BGSPerkEntry_Load();  // vtable slot 7
};

// Always answers true for this class.
bool BGSPerkEntry::BGSPerkEntry_Load()
{
    return true;
}
}   // namespace f4m_1405738f0

// @f4 0x1405738f0
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140573900 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkAdded_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkAdded_Event*));
}
}   // namespace f4m_140573900

// @f4 0x140573920
// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140573930 {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent*));
}
}   // namespace f4m_140573930

// @f4 0x140573950
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140573960 {
struct BGSPerkEntry;  // BGSPerkEntry

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPerkEntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSPerkEntry*));
}
}   // namespace f4m_140573960

// @f4 0x140573980
// BSTEventSource<PerkAdded::Event>::Notify   bstevent.h:207
namespace f4m_140573990 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140573990Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140573990Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140573990;
class Unknown140573990;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140573990 {
public:
    virtual ~UnknownSink140573990();
    virtual int ProcessEvent(const UnknownEvent140573990* event, Unknown140573990* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140573990 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140573990*> sinks;
    BSTArray<UnknownSink140573990*> pendingRegisters;
    BSTArray<UnknownSink140573990*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140573990* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140573990::BSTEventSource_Notify(const UnknownEvent140573990* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140573990

// @f4 0x140573c80
// BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::Notify   bstevent.h:207
namespace f4m_140573c90 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140573c90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140573c90Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140573c90;
class Unknown140573c90;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140573c90 {
public:
    virtual ~UnknownSink140573c90();
    virtual int ProcessEvent(const UnknownEvent140573c90* event, Unknown140573c90* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140573c90 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140573c90*> sinks;
    BSTArray<UnknownSink140573c90*> pendingRegisters;
    BSTArray<UnknownSink140573c90*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140573c90* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140573c90::BSTEventSource_Notify_2(const UnknownEvent140573c90* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140573c90

// @f4 0x140573f80
// `anonymous namespace'::MainStatusHandler::ProcessEvent   bgsperk.cpp:78
namespace f4m_140573f90 {
void BGSPerk_ValidatePerkChains(void* object, const uint32_t& value);

int MainStatusHandler_ProcessEvent(void* object, const uint32_t& value)
{
    if (value == 2)
        BGSPerk_ValidatePerkChains(object, value);
    return 0;
}
}   // namespace f4m_140573f90

// @f4 0x140573fd0
// BSTEventSource<PerkAdded::Event>::RegisterSink   bstevent.h:131
namespace f4m_140573fe0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140573fe0

// @f4 0x140574180
// BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140574190 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140574190

// @f4 0x1405741e0
// BSTArray<BSTEventSink<PerkAdded::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405741f0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1405741f0

// @f4 0x140574240
// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140574250 {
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
}   // namespace f4m_140574250

// @f4 0x1405742a0
// BGSPerkEntry::SetConditionParams   bgsperk.h:134
namespace f4m_1405742b0 {
// Does nothing (an empty override or callback).
void BGSPerkEntry_SetConditionParams()
{
}
}   // namespace f4m_1405742b0

// @f4 0x1405742b0
// BGSPerk::SetNextPerk   bgsperk.h:464
namespace f4m_1405742c0 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void BGSPerk_SetNextPerk(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405742c0

// @f4 0x1405742c0
// BSTArray<ExtraInstanceData,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405742d0 {
// An element of the array; 40 bytes, with a virtual destroy function at offset 0.
struct ExtraInstanceData // src: PDB 1.10.155
{
    virtual void Destroy(unsigned int flags) = 0; // src: reasoned
    unsigned char unused[32];
};

// The scratch allocator lives at offset 0 of the array.
struct BSScrapArrayAllocator // src: PDB 1.10.155
{
    void* unk00;
    void* data;
    unsigned int capacity;
    unsigned int unk14;
};

// Layout: allocator at 0, count at 0x18. // src: PDB 1.10.155
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    bool SetSize(unsigned int aiNewSize);
};

bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* self, unsigned int count, unsigned int itemSize);
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* self, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
void BSTArray_ConstructDefaultItems(BSTArray<ExtraInstanceData, BSScrapArrayAllocator>* self, unsigned int index, unsigned int count);
void BSTArray_DestructItems_4(BSTArray<ExtraInstanceData, BSScrapArrayAllocator>* self, unsigned int index, unsigned int count);

// Change the number of elements, growing or shrinking the backing block as needed.
bool BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize) // src: PC_PDB_2019 0x1405742d0
{
    bool result = true;

    if (aiNewSize == 0)
    {
        char* pBuffer = static_cast<char*>(this->data);
        if (pBuffer != nullptr)
        {
            unsigned int iSize = this->size;
            if (iSize != 0)
            {
                for (uint64_t i = iSize; i != 0; --i)
                {
                    reinterpret_cast<ExtraInstanceData*>(pBuffer)->Destroy(0);
                    pBuffer += sizeof(ExtraInstanceData);
                }
            }
            this->size = 0;
        }
    }
    else
    {
        unsigned int iSize = this->size;
        if (aiNewSize == iSize)
        {
            result = true;
        }
        else
        {
            unsigned int uiAllocSize = this->capacity;
            if (aiNewSize > uiAllocSize)
            {
                bool allocated;
                if (uiAllocSize == 0)
                    allocated = BSScrapArrayAllocator_Allocate(this, aiNewSize, uiAllocSize + sizeof(ExtraInstanceData));
                else
                    allocated = BSScrapArrayAllocator_Reallocate(this, aiNewSize, iSize, 0, 0, sizeof(ExtraInstanceData));

                result = allocated;
                if (allocated)
                {
                    BSTArray_ConstructDefaultItems(this, this->size, aiNewSize - this->size);
                }
            }
            else if (aiNewSize < iSize)
            {
                BSTArray_DestructItems_4(this, aiNewSize, iSize - aiNewSize);
            }
            else
            {
                BSTArray_ConstructDefaultItems(this, this->size, aiNewSize - this->size);
            }
        }
    }

    if (result)
        this->size = aiNewSize;
    return result;
}
}   // namespace f4m_1405742d0

// @f4 0x1405743b0
// BSTEventSource<PerkAdded::Event>::UnregisterSink   bstevent.h:166
namespace f4m_1405743c0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405743c0

// @f4 0x1429d3fe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d3ff0 {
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
}   // namespace f4m_1429d3ff0

// @f4 0x1429d4010
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d4020 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d4020

// @f4 0x1429d4020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d4030 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429d4030

// @f4 0x1429d4030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d4040 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d4040

// @f4 0x1429d4040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d4050 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d4050

// @f4 0x1429d4050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d4060 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d4060

// @f4 0x1429d4060
// `anonymous namespace'::`dynamic initializer for 'ConditionLock''   bgsperk.cpp:490
namespace f4m_1429d4070 {
extern int DAT_1459da654;

void init_ConditionLock()
{
    DAT_1459da654 = 0;
}
}   // namespace f4m_1429d4070

// @f4 0x1429d4070
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d4080 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d4080

// @f4 0x1429d4090
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d40a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d40a0

// @f4 0x1429d40b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d40c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d40c0

// @f4 0x1429d40c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d40d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d40d0

// @f4 0x1429d40e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d40f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d40f0

// @f4 0x1429d4100
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d4110 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d4110

// @f4 0x1429d4120
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d4130 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d4130

// @f4 0x1429d4140
// `anonymous namespace'::`dynamic initializer for 'sPerkFactory''   bgsperk.cpp:53
namespace f4m_1429d4150 {
extern void* sPerkFactory_f;
extern void* DAT_142cb6668[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sPerkFactory();
int atexit_f(void (*apFunc)());

void init_sPerkFactory()
{
	IFormFactory_RegisterFormFactory(0x5f, &sPerkFactory_f);
	sPerkFactory_f = DAT_142cb6668;
	atexit_f(destroy_sPerkFactory);
}
}   // namespace f4m_1429d4150

// @f4 0x1429d4170
// `anonymous namespace'::`dynamic initializer for 'spTempConditionsRefG''   bgsperk.cpp:491
namespace f4m_1429d4180 {
extern uint8_t destroy_spTempConditionsRefG;
void* atexit_f(void*);

void* init_spTempConditionsRefG(void) {
    return atexit_f(&destroy_spTempConditionsRefG);
}
}   // namespace f4m_1429d4180

// @f4 0x1429d4180
// `anonymous namespace'::`dynamic initializer for 'theMainStatusHandler''   bgsperk.cpp:86
namespace f4m_1429d4190 {
void destroy_theMainStatusHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143713f10 is statically initialised with the `anonymous namespace'::MainStatusHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MainStatusHandler object.
int RegisterExitDestructor_MainStatusHandler()
{
    return atexit_f(destroy_theMainStatusHandler);
}
}   // namespace f4m_1429d4190

// @f4 0x1429d4190
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d41a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da674;
extern float DAT_1459da678;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da674 = fBS2HkScaleSC_f;
	DAT_1459da678 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d41a0

// @f4 0x1429d41c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d41d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da664;
extern float DAT_1459da668;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da664 = fHk2BSScaleSC;
	DAT_1459da668 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d41d0

// @f4 0x142b6d580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6d590 {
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
void DestroyNiPtrArray_142b6d590() {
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
}   // namespace f4m_142b6d590

// @f4 0x142b6d5e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6d5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6d5f0

// @f4 0x142b6d5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6d600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6d600

// @f4 0x142b6d600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6d610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6d610

// @f4 0x142b6d610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6d620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6d620

// @f4 0x142b6d620
// `PerkAdded::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b6d630 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459da6b8;
extern ElementArray DAT_1459da6a0;
extern ElementArray DAT_1459da688;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1459da6b8);
    DestroyArray(&DAT_1459da6a0);
    DestroyArray(&DAT_1459da688);
}
}   // namespace f4m_142b6d630

// @f4 0x142b6d740
// `anonymous namespace'::`dynamic atexit destructor for 'spTempConditionsRefG''
namespace f4m_142b6d750 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> DAT_1459da658;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spTempConditionsRefG_2()
{
    DAT_1459da658.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142b6d750

// @f4 0x142b6d770
// `BGSPerk::BuildDescriptionString'::`2'::`dynamic atexit destructor for 'strGreyOutTagEnd''
namespace f4m_142b6d780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strGreyOutTagEnd_f;
void BSFixedString_dtor(void *object);

void BuildDescriptionString_2_destroy_strGreyOutTagEnd() { BSFixedString_dtor(&strGreyOutTagEnd_f); }
}   // namespace f4m_142b6d780

// @f4 0x142b6d780
// `BGSPerk::BuildDescriptionString'::`2'::`dynamic atexit destructor for 'strGreyOutTagStart''
namespace f4m_142b6d790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strGreyOutTagStart_f;
void BSFixedString_dtor(void *object);

void BuildDescriptionString_2_destroy_strGreyOutTagStart() { BSFixedString_dtor(&strGreyOutTagStart_f); }
}   // namespace f4m_142b6d790

// @f4 0x142b6d790
// `anonymous namespace'::`dynamic atexit destructor for 'theMainStatusHandler''
namespace f4m_142b6d7a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_143713f10;

void destroy_theMainStatusHandler_2()
{
    DAT_143713f10 = &DAT_142c4df38;
}
}   // namespace f4m_142b6d7a0
