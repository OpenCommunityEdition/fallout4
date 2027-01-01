#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140588110
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140588120 {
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
}   // namespace f4m_140588120

// @f4 0x140588160
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140588170 {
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
}   // namespace f4m_140588170

// @f4 0x1405881b0
// BGSRelationship::BGSRelationship   bgsrelationship.cpp:110
namespace f4m_1405881c0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};
extern void* DAT_142cb6cd8[];
void TESForm_ctor(Object* apThis);

Object* BGSRelationship_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142cb6cd8;
	apThis->u1a = 0x7d;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 3;
	return apThis;
}
}   // namespace f4m_1405881c0

// @f4 0x1405881f0
// BGSRelationship::BGSRelationship   bgsrelationship.cpp:117
namespace f4m_140588200 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern void* DAT_142cb6cd8[];
void TESForm_ctor();

Object* BGSRelationship_ctor_2(Object* apThis, unsigned __int64 auiArg1)
{
	TESForm_ctor();
	apThis->u20 = auiArg1;
	apThis->pVtable = DAT_142cb6cd8;
	apThis->u1a = 0x7d;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 3;
	return apThis;
}
}   // namespace f4m_140588200

// @f4 0x140588240
// BGSRelationship::~BGSRelationship   bgsrelationship.cpp:127
namespace f4m_140588250 {
class BGSRelationship;

// A form as the relationship reads it: its id at +0x14.
struct R8250Form {
    char unk00[0x14];   // 00
    uint32_t formID;    // 14
};

// One entry of the relationship table (24 bytes): the pair key, the relationship and the chain link.
struct R8250Entry {
    uint64_t key;              // 00
    BGSRelationship* value;    // 08
    R8250Entry* next;          // 10
};

// The game state flags: whether the game is shutting down at +0x100D.
struct R8250GameState {
    char unk0000[0x100D];      // 0000
    bool shuttingDown;         // 100D
};

extern R8250GameState* DAT_1458cf080;    // the game state
extern uint32_t DAT_1437144fc;           // the relationship table's capacity
extern uint32_t DAT_143714500;           // its free count
extern R8250Entry* DAT_143714508;        // its sentinel
extern R8250Entry* DAT_143714518;        // its entries

bool TESForm_IsCreated(BGSRelationship* relationship);  // whether the form was registered
void TESForm_ClearData(BGSRelationship* relationship);  // clears the form's components
void TESForm_dtor(BGSRelationship* relationship);  // the base form destructor
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a key

// src: RTTI .?AVBGSRelationship@@ (a TESForm); the destructor's body.
class BGSRelationship {
public:
    virtual ~BGSRelationship();

    char unk08[0x18];          // 08
    R8250Form* parent;         // 20
    R8250Form* child;          // 28
};

// Unfiles the relationship from the pair table (keyed by the two form ids, larger one high), then destroys the form.
__forceinline BGSRelationship::~BGSRelationship()
{
    if (TESForm_IsCreated(this) && !DAT_1458cf080->shuttingDown && parent && child) {
        uint32_t low = child->formID;
        uint32_t high = parent->formID;
        if (high < low) {
            const uint32_t swap = low;
            low = high;
            high = swap;
        }
        const uint64_t key = (static_cast<uint64_t>(high) << 32) | low;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        R8250Entry* entries = DAT_143714518;
        if (entries) {
            R8250Entry* entry = &entries[hash & (DAT_1437144fc - 1)];
            if (entry->next) {
                R8250Entry* previous = NULL;
                do {
                    if (entry->key == key) {
                        goto found;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143714508);
                goto done;
            found:
                R8250Entry* next = entry->next;
                if (next == DAT_143714508) {
                    if (previous) {
                        previous->next = DAT_143714508;
                    }
                    entry->next = NULL;
                } else {
                    entry->next = NULL;
                    memcpy_s(entry, sizeof(R8250Entry), next, sizeof(R8250Entry));
                    next->next = NULL;
                }
                ++DAT_143714500;
            }
        }
    }
done:
    TESForm_ClearData(this);
    TESForm_dtor(this);
}

// src: RTTI .?AVBGSRelationship@@; the destructor (not the deleting one).
void BGSRelationship_dtor(BGSRelationship* relationship)
{
    relationship->BGSRelationship::~BGSRelationship();
}
}   // namespace f4m_140588250

// @f4 0x140588370
// BGSRelationship::InitializeData   bgsrelationship.cpp:142
namespace f4m_140588380 {
// Sets a relationship form's data to its defaults: no NPCs, no association type, packed data 3.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESNPC;
class BGSAssociationType;

// src: RTTI (BGSRelationship)
class BGSRelationship
{
public:
    void BGSRelationship_InitializeData();

    unsigned char unknown000[0x20];
    TESNPC* npc1;
    TESNPC* npc2;
    BGSAssociationType* assocType;
    uint32_t packedData;
};

void BGSRelationship::BGSRelationship_InitializeData()
{
    npc1 = 0;
    npc2 = 0;
    assocType = 0;
    packedData = 3;
}
}   // namespace f4m_140588380

// @f4 0x140588390
// BGSRelationship::Load   bgsrelationship.cpp:193
namespace f4m_1405883a0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESNPC;
class BGSAssociationType;

// The DATA chunk as stored in the file.  src: reasoned name
struct RelationshipData
{
    uint32_t uiNPC1FormID;          // 00
    uint32_t uiNPC2FormID;          // 04
    uint32_t uiPackedData;          // 08
    uint32_t uiAssocTypeFormID;     // 0c
};

// src: PC_PDB_2019
class BGSRelationship : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESNPC* pNPC1;                          // 20
    TESNPC* pNPC2;                          // 28
    BGSAssociationType* pAssocType;         // 30
    uint32_t uiPackedData;                  // 38
};

// src: PC_PDB_2019 (BGSRelationship::Load)
bool BGSRelationship::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->TESFile_GetTESForm() != 0x7d) {
        outer.Restore();
        return false;
    }
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_DATA: {
            RelationshipData data;
            file->TESFile_GetChunkData_2(&data, sizeof(data));
            pNPC1 = (TESNPC*)(uintptr_t)data.uiNPC1FormID;
            pNPC2 = (TESNPC*)(uintptr_t)data.uiNPC2FormID;
            pAssocType = (BGSAssociationType*)(uintptr_t)data.uiAssocTypeFormID;
            uiPackedData = data.uiPackedData;
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1405883a0

// @f4 0x140588590
// BGSRelationship::InitItemImpl   bgsrelationship.cpp:235
namespace f4m_1405885a0 {
class TESFile;
class TESForm;
struct RegionLocationHandleMapTag;

template <class Key, class Value, class Tag>
class BSTScatterTable
{
public:
    void Grow();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);   // CRC32 of a 64-bit key

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSRelationship;

class TESNPC : public TESForm
{
public:
    void TESNPC_AddRelationship(BGSRelationship* relationship);            // adds the relationship to the NPC
};

class BGSAssociationType : public TESForm
{
};

class BGSRelationship : public TESForm
{
public:
    void InitItemImpl();

    TESNPC* m_npc1;                     // 20
    TESNPC* m_npc2;                     // 28
    BGSAssociationType* m_association;  // 30
};

inline uint32_t CalcHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// The global map of relationships, keyed by the two NPC form IDs (larger one in the high half).
class RelationshipMap : public BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>
{
public:
    bool BSTScatterTableKernel_SetAt(void* entries, uint32_t hash, uint64_t& key, BGSRelationship*& value, bool& inserted);

    __forceinline void Insert(uint64_t key, BGSRelationship* value)
    {
        const uint32_t hash = CalcHash(key);
        bool inserted;
        while (!BSTScatterTableKernel_SetAt(m_entries, hash, key, value, inserted))
            Grow();
    }

    uint8_t pad00[0x20];
    void* m_entries;    // 20
};

extern RelationshipMap DAT_1437144f8;
extern __declspec(thread) uint32_t etMemContextS;  // form type being initialized on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: RTTI (BGSRelationship vtable slot 22 = TESForm::InitItemImpl in the modding community's TESForm layout)
void BGSRelationship::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        if (m_npc1) {
            uint32_t formID = (uint32_t)(uintptr_t)m_npc1;
            AddCompileIndex(formID, GetFile(-1));
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->m_formType == 0x2d)
                m_npc1 = (TESNPC*)form;
            else
                m_npc1 = 0;
        }
        if (m_npc2) {
            uint32_t formID = (uint32_t)(uintptr_t)m_npc2;
            AddCompileIndex(formID, GetFile(-1));
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->m_formType == 0x2d)
                m_npc2 = (TESNPC*)form;
            else
                m_npc2 = 0;
        }
        if (m_association) {
            uint32_t formID = (uint32_t)(uintptr_t)m_association;
            AddCompileIndex(formID, GetFile(-1));
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->m_formType == 0x7f)
                m_association = (BGSAssociationType*)form;
            else
                m_association = 0;
        }
        if (m_npc1 && m_npc2) {
            uint32_t low = m_npc2->m_formID;
            uint32_t high = m_npc1->m_formID;
            if (high < low) { const uint32_t t = low; low = high; high = t; }
            DAT_1437144f8.Insert(((uint64_t)high << 32) | low, this);
            m_npc1->TESNPC_AddRelationship(this);
            if (m_npc1 != m_npc2) m_npc2->TESNPC_AddRelationship(this);
        }
        TESForm_SetInitialized(true);
    }
    scope.Restore();
}
}   // namespace f4m_1405885a0

// @f4 0x1405887a0
// BGSRelationship::GetRelationshipLevel   bgsrelationship.cpp:352
namespace f4m_1405887b0 {
struct Record_1405887b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned int value;
};
unsigned int BGSRelationship_GetRelationshipLevel(const Record_1405887b0* record)
{
    return record->value & 0x7fffffffu;
}
}   // namespace f4m_1405887b0

// @f4 0x1405887b0
// BGSRelationship::SetRelationshipLevel   bgsrelationship.cpp:359
namespace f4m_1405887c0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x30];
	unsigned int u38;
};



void BGSRelationship_SetRelationshipLevel(Object* apThis, unsigned int auiArg1)
{
	apThis->u38 = apThis->u38 & 0x80000000;
	apThis->u38 = apThis->u38 | (unsigned int)auiArg1;
	apThis->V13(2);
}
}   // namespace f4m_1405887c0

// @f4 0x1405887d0
// BGSRelationship::GetSecret   bgsrelationship.cpp:373
namespace f4m_1405887e0 {
struct Record_1405887e0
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
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
};
unsigned int BGSRelationship_GetSecret(const Record_1405887e0* record)
{
    return record->unk38 >> 0x1fu;
}
}   // namespace f4m_1405887e0

// @f4 0x1405887e0
// BGSRelationship::SetSecret   bgsrelationship.cpp:380
namespace f4m_1405887f0 {
struct FUN_1405887f0_Obj {
    void* vtable;
    uint8_t unk08[0x30];
    uint32_t flags;
};

extern "C" void BGSRelationship_SetSecret(FUN_1405887f0_Obj* self, uint8_t dl)
{
    if (dl != 0)
    {
        self->flags |= 0x80000000U;
    }
    else
    {
        self->flags &= 0x7FFFFFFFU;
    }

    void* vtable = self->vtable;
    typedef void (*VFunc)(void*, uint32_t);
    VFunc fn = *reinterpret_cast<VFunc*>(reinterpret_cast<uint8_t*>(vtable) + 0x68);
    fn(self, 2);
}
}   // namespace f4m_1405887f0

// @f4 0x140588810
// BGSRelationship::GetParentAssociationLabel   bgsrelationship.cpp:394
namespace f4m_140588820 {
uint64_t TESActorBase_GetSex(uint64_t);
uint64_t BGSAssociationType_GetAssociationLabel(uint64_t, uint32_t, uint32_t);

uint64_t BGSRelationship_GetParentAssociationLabel(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = TESActorBase_GetSex(value1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
            return BGSAssociationType_GetAssociationLabel(value4, 0, static_cast<uint32_t>(callResult1));
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140588820

// @f4 0x140588850
// BGSRelationship::GetChildAssociationLabel   bgsrelationship.cpp:406
namespace f4m_140588860 {
extern "C" int TESActorBase_GetSex(void* self);
extern "C" int BGSAssociationType_GetAssociationLabel(void* self, int a, int b);

struct FUN_140588860_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

extern "C" int BGSRelationship_GetChildAssociationLabel(FUN_140588860_Struct* self)
{
    if (self->unk28 == nullptr || self->unk30 == nullptr) {
        return 0;
    }
    int sex = TESActorBase_GetSex(self->unk28);
    return BGSAssociationType_GetAssociationLabel(self->unk30, 1, sex);
}
}   // namespace f4m_140588860

// @f4 0x1405888a0
// BGSRelationship::GetFamilyRelationship   bgsrelationship.cpp:418
namespace f4m_1405888b0 {
struct FUN_1405888b0_Data
{
    uint8_t unk00[0x40];
    uint8_t flag : 1; // 0x40
    uint8_t unkHigh : 7;
};

// Reasoned: flag bit 0 of the data at 0x30 (false without data).
struct FUN_1405888b0_Object
{
    bool BGSRelationship_GetFamilyRelationship() const;

    uint8_t             unk00[0x30];
    FUN_1405888b0_Data* data; // 0x30
};

bool FUN_1405888b0_Object::BGSRelationship_GetFamilyRelationship() const
{
    if (data)
        return data->flag ? true : false;
    return false;
}
}   // namespace f4m_1405888b0

// @f4 0x1405888c0
// BGSRelationship::NumericValueToRelationship   bgsrelationship.cpp:508
namespace f4m_1405888d0 {
extern uint32_t BGSRelationship_iNumericValueForRelationShip[];

uint32_t BGSRelationship_NumericValueToRelationship(uint32_t value)
{
    bool found = false;
    uint32_t result = 4;
    const uint32_t* current = BGSRelationship_iNumericValueForRelationShip;
    uint32_t index = 0;

    do
    {
        if (found)
            break;
        if (*current == value)
        {
            result = index;
            found = true;
        }
        ++index;
        ++current;
    } while (index < 9);

    return result;
}
}   // namespace f4m_1405888d0

// @f4 0x140588c10
// BGSRelationship::GetRelationshipLevel   bgsrelationship.cpp:595
namespace f4m_140588c20 {
// The rank of the relationship between two NPCs (its packed data without the top bit), or 4 when they have none.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESNPC;

// src: RTTI (BGSRelationship), members after CommonLibF4 TESForms.h
class BGSRelationship
{
public:
    virtual ~BGSRelationship();

    unsigned char unknown008[0x18];
    TESNPC* npc1;               // 20
    TESNPC* npc2;               // 28
    void* assocType;            // 30 (BGSAssociationType)
    uint32_t packedData;        // 38
};

BGSRelationship* BGSRelationship_GetRelationship(TESNPC* first, TESNPC* second);

int32_t BGSRelationship_GetRelationshipLevel_2(TESNPC* first, TESNPC* second)
{
    BGSRelationship* relationship = BGSRelationship_GetRelationship(first, second);
    if (relationship)
        return relationship->packedData & 0x7FFFFFFF;
    return 4;
}
}   // namespace f4m_140588c20

// @f4 0x140588c40
// BGSRelationship::GetRelationshipLevelValue   bgsrelationship.cpp:610
namespace f4m_140588c50 {
extern "C" void* BGSRelationship_GetRelationship();
extern "C" void* DAT_143714400;
extern "C" void* RelationshipValue;

extern "C" uint32_t BGSRelationship_GetRelationshipLevelValue()
{
    uint32_t saved = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(DAT_143714400) + 8);
    void* result = BGSRelationship_GetRelationship();
    if (result != nullptr) {
        uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x38);
        index &= 0x7FFFFFFFU;
        void* entry = reinterpret_cast<void**>(&RelationshipValue)[index];
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(entry) + 8);
    }
    return saved;
}
}   // namespace f4m_140588c50

// @f4 0x140588c90
// BGSRelationship::GetRelationshipFavorPointsValue   bgsrelationship.cpp:634
namespace f4m_140588ca0 {
// Returns the id (+8) of the table entry selected by the current object's index (+0x38, top bit masked off), or the
// default entry's (index 4) id when there is no current object. Real name unknown.

struct TableEntry140588ca0
{
    void* unk00;
    uint32_t id;   // 08
};

struct Current140588ca0
{
    char unk00[0x38];
    uint32_t index;   // 38 (top bit is a flag)
};

extern TableEntry140588ca0* FavorPointsValue[];
Current140588ca0* BGSRelationship_GetRelationship();

uint32_t BGSRelationship_GetRelationshipFavorPointsValue()
{
    TableEntry140588ca0* fallback = FavorPointsValue[4];
    uint32_t fallbackID = fallback ? fallback->id : 0;
    Current140588ca0* current = BGSRelationship_GetRelationship();
    if (current) {
        TableEntry140588ca0* entry = FavorPointsValue[current->index & 0x7fffffff];
        return entry ? entry->id : 0;
    }
    return fallbackID;
}
}   // namespace f4m_140588ca0

// @f4 0x140588d00
// BGSRelationship::GetRelationshipValue   bgsrelationship.cpp:625
namespace f4m_140588d10 {
extern "C" {
    extern void* RelationshipValue[];
}

int32_t BGSRelationship_GetRelationshipValue(int32_t index) {
    void* ptr = RelationshipValue[index];
    struct Target {
        uint64_t unk00;
        uint32_t val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_140588d10

// @f4 0x140588d20
// BGSRelationship::GetFavorPointsValue   bgsrelationship.cpp:648
namespace f4m_140588d30 {
struct DataEntry
{
    uint8_t unk00[0x8];
    int32_t value;
};

extern "C" {
    extern DataEntry* FavorPointsValue[];
}

extern "C" int32_t BGSRelationship_GetFavorPointsValue(int32_t index)
{
    DataEntry* entry = FavorPointsValue[index];

    if (entry != nullptr)
    {
        return entry->value;
    }

    return 0;
}
}   // namespace f4m_140588d30

// @f4 0x140588d40
// BGSRelationship::SaveGame   bgsrelationship.cpp:660
namespace f4m_140588d50 {
struct Source_140588d50 {
    uint8_t unk00[0x20];    
    uint64_t value1;        
    uint64_t value2;        
    uint64_t value3;        
    uint32_t value4;        
};

struct Object_140588d50 {
    void* unk00;            
    uint8_t* data;          
    uint32_t capacity;      
    uint32_t size;          
    uint8_t unk18[3];       
    uint8_t flagBytes[4];   
};

void TESForm_SaveGame(Source_140588d50* source, Object_140588d50* array);
bool TESForm_IsCreated(Source_140588d50* source);
void BGSSaveGameBuffer_SaveFormID(Object_140588d50* array, uint64_t value, int options);
void BGSSaveGameBuffer_ExpandBuffer(Object_140588d50* array, uint32_t capacity);

void BGSRelationship_SaveGame(Source_140588d50* source, Object_140588d50* array)
{
    TESForm_SaveGame(source, array);

    if (TESForm_IsCreated(source))
    {
        BGSSaveGameBuffer_SaveFormID(array, source->value1, 0);
        BGSSaveGameBuffer_SaveFormID(array, source->value2, 0);
        BGSSaveGameBuffer_SaveFormID(array, source->value3, 0);
    }

    uint32_t flags = *(uint32_t*)array->flagBytes;
    if (((uint8_t)(flags >> 1) & 1) != 0)
    {
        uint32_t value = source->value4;
        uint32_t newSize = array->size + 4;
        if (newSize > array->capacity)
            BGSSaveGameBuffer_ExpandBuffer(array, newSize);
        uint32_t index = array->size;
        *(uint32_t*)(index + array->data) = value;
        array->size = newSize;
    }
}
}   // namespace f4m_140588d50

// @f4 0x140588fd0
// BGSRelationship::InitLoadGame   bgsrelationship.cpp:705
namespace f4m_140588fe0 {
class TESFile;
class BGSLoadFormBuffer;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
}

class TESForm {
public:
  virtual ~TESForm();
  virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  TESFile *GetFile(int aiIndex) throw();
  static void AddCompileIndex(unsigned &aiID, TESFile *apFile) throw();
  static TESForm *GetFormByNumericID(unsigned aiSearchID) throw();
  char pad08[0x18];
};
extern void TESForm_InitLoadGame(TESForm *self, BGSLoadFormBuffer *) throw();
class TESNPC : public TESForm {};
class BGSAssociationType;

class BGSRelationship : public TESForm {
public:
  virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  TESNPC *pNPC1;
  TESNPC *pNPC2;
  BGSAssociationType *pAssocType;
  unsigned uiPackedData;
};

struct RelationMap {
  struct Entry {
    unsigned __int64 key;
    BGSRelationship *value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(unsigned __int64 key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline void Erase(unsigned __int64 key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern RelationMap DAT_1437144f8;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) throw() : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140588fe0
void BGSRelationship::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  MemoryContext context(0x62);
  TESForm_InitLoadGame(this, apLoadGameBuffer);
  unsigned uitempID1 = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(pNPC1));
  if (uitempID1) {
    AddCompileIndex(uitempID1, GetFile(-1));
    pNPC1 = dynamic_cast<TESNPC *>(GetFormByNumericID(uitempID1));
  }
  unsigned uitempID2 = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(pNPC2));
  if (uitempID2) {
    AddCompileIndex(uitempID2, GetFile(-1));
    pNPC2 = dynamic_cast<TESNPC *>(GetFormByNumericID(uitempID2));
  }
  if (!pNPC1 || !pNPC2) {
    unsigned id2 = uitempID2;
    unsigned id1 = uitempID1;
    if (id1 < id2) {
      unsigned t = id2;
      id2 = id1;
      id1 = t;
    }
    unsigned __int64 key = (unsigned __int64(id1) << 32) | id2;
    DAT_1437144f8.Erase(key);
  }
}
}   // namespace f4m_140588fe0

// @f4 0x140589190
// BGSRelationship::GetRelationship   bgsrelationship.cpp:475
namespace f4m_1405891a0 {
struct Entry_1405891a0
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_1405891a0* next;            // 0x10: null when the slot is empty
};

struct Object_1405891a0
{
    char pad00[0x14];
    uint32_t id;                      // 0x14
};

extern Entry_1405891a0* DAT_143714518;
extern uint32_t DAT_1437144fc;
extern Entry_1405891a0* DAT_143714508;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

static Entry_1405891a0* Find_1405891a0(uint32_t hash, uint64_t key)
{
    Entry_1405891a0* result = 0;
    Entry_1405891a0* entries = DAT_143714518;
    if (entries)
    {
        Entry_1405891a0* entry = &entries[hash & (DAT_1437144fc - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_143714508);
        }
    }
    return result;
}

void* BGSRelationship_GetRelationship(Object_1405891a0* a, Object_1405891a0* b)
{
    void* result = 0;
    if (a && b)
    {
        uint32_t lo = b->id;
        uint32_t hi = a->id;
        if (hi < lo)
        {
            uint32_t t = lo;
            lo = hi;
            hi = t;
        }
        uint64_t key = ((uint64_t)hi << 32) | lo;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1405891a0* found = Find_1405891a0(hash, key);
        if (found)
            result = found->value;
    }
    return result;
}
}   // namespace f4m_1405891a0

// @f4 0x140589290
// <lambda_255561d021b732b5186f9f8d0a8753ba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405892a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_255561d0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405892a0

// @f4 0x140589310
// <lambda_d6f5579a6b794aecf8a19a38cc507410>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140589320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d6f5579a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140589320

// @f4 0x1405893a0
// <lambda_a46d01c507c5949455e678aec706589a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405893b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a46d01c5_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405893b0

// @f4 0x1405893c0
// <lambda_a46d01c507c5949455e678aec706589a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405893d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a46d01c5(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405893d0

// @f4 0x140589410
// <lambda_bc5d60b415bd447ec5235e81ef3acf80>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140589420 {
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

bool lambda_bc5d60b4_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140589420

// @f4 0x140589460
// <lambda_bc5d60b415bd447ec5235e81ef3acf80>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140589470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc5d60b4(ManagedObject* const& object)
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
}   // namespace f4m_140589470

// @f4 0x1405894c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:606
namespace f4m_1405894d0 {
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
bool ScatterTable64_Remove_1405894d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405894d0

// @f4 0x140589590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_1405895a0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1405895a0

// @f4 0x140589610
// BGSLoadGameBuffer::LoadFormID<BGSAssociationType>   bgsloadgamebuffer.h:123
namespace f4m_140589620 {
// src: RTTI
class BGSAssociationType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSAssociationType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSAssociationType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSAssociationType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140589620

// @f4 0x140589670
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:438
namespace f4m_140589680 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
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
}   // namespace f4m_140589680

// @f4 0x1405897e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1058
namespace f4m_1405897f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1405897f0

// @f4 0x140589980
// ConcreteFormFactory<BGSRelationship,125>::ConcreteFormFactory<BGSRelationship,125>   tesform.h:206
namespace f4m_140589990 {
class TESForm;
class BGSRelationship;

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
ConcreteFormFactory<BGSRelationship, 125>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(125, this);
}
}   // namespace f4m_140589990

// @f4 0x140589a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1024
namespace f4m_140589a40 {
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
void BSTScatterTableBase_dtor(Collection* object)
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
}   // namespace f4m_140589a40

// @f4 0x140589b10
// ConcreteFormFactory<BGSRelationship,125>::~ConcreteFormFactory<BGSRelationship,125>   tesform.h:207
namespace f4m_140589b20 {
class TESForm;
class BGSRelationship;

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
ConcreteFormFactory<BGSRelationship, 125>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(125);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140589b20

// @f4 0x140589b90
// ConcreteFormFactory<BGSRelationship,125>::`scalar deleting destructor'
namespace f4m_140589ba0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb6f38[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSRelationship; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSRelationship(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb6f38;
    IFormFactory_UnregisterFormFactory(125);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140589ba0

// @f4 0x140589c00
// ConcreteObjectFormFactory<BGSRelationship,125,80,5>::`scalar deleting destructor'
namespace f4m_140589c10 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb6f38[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSRelationship; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSRelationship(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb6f38;
    IFormFactory_UnregisterFormFactory(125);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140589c10

// @f4 0x140589c70
// BGSRelationship::`scalar deleting destructor'
namespace f4m_140589c80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSRelationship_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSRelationship_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSRelationship_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140589c80

// @f4 0x140589cd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140589ce0 {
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
}   // namespace f4m_140589ce0

// @f4 0x140589d40
// ConcreteFormFactory<BGSRelationship,125>::Create   tesform.h:210
namespace f4m_140589d50 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb6cd8[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x40, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x7d;
	r1->pVtable = DAT_142cb6cd8;
	r1->u38 = 3;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140589d50

// @f4 0x140589dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:301
namespace f4m_140589de0 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140589de0

// @f4 0x140589e30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1133
namespace f4m_140589e40 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140589e40

// @f4 0x140589ed0
// ConcreteFormFactory<BGSRelationship,125>::GetFormID   tesform.h:219
namespace f4m_140589ee0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSRelationship;

const ENUM_FORM_ID kRELA = static_cast<ENUM_FORM_ID>(0x7D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSRelationship, kRELA>*)
{
    return kRELA;
}
}   // namespace f4m_140589ee0

// @f4 0x140589ee0
// ConcreteFormFactory<BGSRelationship,125>::GetFormName   tesform.h:215
namespace f4m_140589ef0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140589ef0

// @f4 0x140589ef0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:236
namespace f4m_140589f00 {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_140589f00

// @f4 0x140589f50
// ConcreteObjectFormFactory<BGSRelationship,125,80,5>::GetObjectCategory   tesform.h:235
namespace f4m_140589f60 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSRelationship;

const OBJECT_CATEGORY_TYPE kBGSRelationshipObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSRelationship, static_cast<ENUM_FORM_ID>(0x7D),
    static_cast<OBJECT_TYPE>(80), kBGSRelationshipObjectCategory> BGSRelationshipObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSRelationshipObjectFactory*)
{
    return kBGSRelationshipObjectCategory;
}
}   // namespace f4m_140589f60

// @f4 0x140589f60
// ConcreteObjectFormFactory<BGSRelationship,125,80,5>::GetObjectName   tesform.h:233
namespace f4m_140589f70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140589f70

// @f4 0x140589f70
// ConcreteObjectFormFactory<BGSRelationship,125,80,5>::GetObjectType   tesform.h:234
namespace f4m_140589f80 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSRelationship;

const OBJECT_TYPE kBGSRelationshipObjectType = static_cast<OBJECT_TYPE>(80);
typedef ConcreteObjectFormFactory<
    BGSRelationship, static_cast<ENUM_FORM_ID>(0x7D),
    kBGSRelationshipObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSRelationshipObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSRelationshipObjectFactory*)
{
    return kBGSRelationshipObjectType;
}
}   // namespace f4m_140589f80

// @f4 0x140589f80
// BGSRelationship::GetRelationshipKey   bgsrelationship.h:133
namespace f4m_140589f90 {
// Reasoned: a 64-bit key for an unordered pair of ids (larger id in the high half).
uint64_t BGSRelationship_GetRelationshipKey(uint32_t a, uint32_t b)
{
    if (a < b)
    {
        uint32_t t = b;
        b = a;
        a = t;
    }
    return ((uint64_t)a << 32) | b;
}
}   // namespace f4m_140589f90

// @f4 0x140589fa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:217
namespace f4m_140589fb0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140589fb0

// @f4 0x140589fc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:215
namespace f4m_140589fd0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140589fd0

// @f4 0x140589fe0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:213
namespace f4m_140589ff0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140589ff0

// @f4 0x140589ff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:701
namespace f4m_14058a000 {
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
}   // namespace f4m_14058a000

// @f4 0x14058a010
// BGSAssociationType::QFamilyAssociation   bgsassociationtype.h:62
namespace f4m_14058a020 {
struct Record_14058a020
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
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
};
unsigned int BGSAssociationType_QFamilyAssociation(const Record_14058a020* record)
{
    return record->unk40 & 0x1u;
}
}   // namespace f4m_14058a020

// @f4 0x14058a020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:163
namespace f4m_14058a030 {
extern void* DAT_143714560;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714560.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_143714560;
}
}   // namespace f4m_14058a030

// @f4 0x14058a030
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:916
namespace f4m_14058a040 {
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

// src: reasoned
struct RegionLocationHandleMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag> RegionLocationScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    RegionLocationScatterTable* table,
    RegionLocationScatterTable::Entry* entries,
    uint32_t hash,
    RegionLocationScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14058a040

// @f4 0x14058a140
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BGSRelationship *,BSTDefaultScatterTable<unsigned __int64,BGSRelationship *> > >::Remove   bsthashmap.h:238
namespace f4m_14058a150 {
struct UnkTable_14058a150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14058a150
{
    uint64_t unk00;
    UnkTable_14058a150 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14058a150* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14058a150* owner, uint64_t* key)
{
    UnkTable_14058a150* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14058a150

// @f4 0x14058a190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:691
namespace f4m_14058a1a0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14058a1a0

// @f4 0x14058a1b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1159
namespace f4m_14058a1c0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14058a1c0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14058a1c0

// @f4 0x14058a210
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:370
namespace f4m_14058a220 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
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
}   // namespace f4m_14058a220

// @f4 0x14058a360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BGSRelationship *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1077
namespace f4m_14058a370 {
struct HashMap_14058a370
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14058a370* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14058a370* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14058a370* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14058a370

// @f4 0x1429d4970
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d4980 {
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
}   // namespace f4m_1429d4980

// @f4 0x1429d49a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d49b0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d49b0

// @f4 0x1429d49b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d49c0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d49c0

// @f4 0x1429d49c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d49d0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d49d0

// @f4 0x1429d49d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d49e0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d49e0

// @f4 0x1429d49e0
// `dynamic initializer for 'BGSRelationship::RelationshipMap''   bgsrelationship.cpp:44
namespace f4m_1429d49f0 {
extern uint8_t destroy_RelationshipMap;
void* atexit_f(void*);

void* init_RelationshipMap(void) {
    return atexit_f(&destroy_RelationshipMap);
}
}   // namespace f4m_1429d49f0

// @f4 0x1429d49f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d4a00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d4a00

// @f4 0x1429d4a10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d4a20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d4a20

// @f4 0x1429d4a30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d4a40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d4a40

// @f4 0x1429d4a40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d4a50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d4a50

// @f4 0x1429d4a60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d4a70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d4a70

// @f4 0x1429d4a80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d4a90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d4a90

// @f4 0x1429d4aa0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d4ab0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d4ab0

// @f4 0x1429d4ac0
// `anonymous namespace'::`dynamic initializer for 'sRelationshipFactory''   bgsrelationship.cpp:25
namespace f4m_1429d4ad0 {
extern void* sRelationshipFactory_f;
extern void* DAT_142cb6f88[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sRelationshipFactory();
int atexit_f(void (*apFunc)());

void init_sRelationshipFactory()
{
	IFormFactory_RegisterFormFactory(0x7d, &sRelationshipFactory_f);
	sRelationshipFactory_f = DAT_142cb6f88;
	atexit_f(destroy_sRelationshipFactory);
}
}   // namespace f4m_1429d4ad0

// @f4 0x1429d4af0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d4b00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da8a4;
extern float DAT_1459da8a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da8a4 = fBS2HkScaleSC_f;
	DAT_1459da8a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d4b00

// @f4 0x1429d4b20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d4b30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da894;
extern float DAT_1459da898;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da894 = fHk2BSScaleSC;
	DAT_1459da898 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d4b30

// @f4 0x142b6dbe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6dbf0 {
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
void DestroyNiPtrArray_142b6dbf0() {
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
}   // namespace f4m_142b6dbf0

// @f4 0x142b6dc40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6dc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6dc50

// @f4 0x142b6dc50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6dc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6dc60

// @f4 0x142b6dc60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6dc70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6dc70

// @f4 0x142b6dc70
// `dynamic atexit destructor for 'BGSRelationship::RelationshipMap''
namespace f4m_142b6dc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437144f8;
void BSTScatterTableBase_dtor(void *object);

void destroy_RelationshipMap_2() { BSTScatterTableBase_dtor(&DAT_1437144f8); }
}   // namespace f4m_142b6dc80
