#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include <stdarg.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14055efd0
// BGSBodyPartData::BGSBodyPartData   bgsbodypartdata.cpp:51
namespace f4m_14055efe0 {
extern uint8_t DAT_142cb2618[];
extern uint8_t DAT_142cb2878[];
extern uint8_t DAT_142cb28d8[];
void TESForm_ctor();
void TESModel_ctor(uint64_t);
void BSFixedString_ctor(uint64_t);
void memset_f(uint64_t, uint64_t, uint64_t);

uint64_t * BGSBodyPartData_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  TESModel_ctor((uint64_t)(argument1 + 4));
  *argument1 = (uint64_t)DAT_142cb2618;
  argument1[4] = (uint64_t)DAT_142cb2878;
  argument1[10] = (uint64_t)DAT_142cb28d8;
  BSFixedString_ctor((uint64_t)(argument1 + 0x25));
  BSFixedString_ctor((uint64_t)(argument1 + 0x26));
  BSFixedString_ctor((uint64_t)(argument1 + 0x27));
  BSFixedString_ctor((uint64_t)(argument1 + 0x28));
  BSFixedString_ctor((uint64_t)(argument1 + 0x29));
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x60;
  memset_f((uint64_t)(argument1 + 0xb),(uint64_t)(0),(uint64_t)(0xd0));
  return argument1;
}
}   // namespace f4m_14055efe0

// @f4 0x14055f150
// BGSBodyPartData::Load   bgsbodypartdata.cpp:112
namespace f4m_14055f160 {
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
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_BPTN = 0x4E545042,
    CHUNK_BPNN = 0x4E4E5042,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_RAGA = 0x41474152,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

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
    virtual void vf009();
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

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedStringCopy : public BSFixedString
{
public:
    void BSFixedString_op_assign(const BSFixedString& other);               // assigns another string
};

// src: RTTI (BGSBodyPart)
class BGSBodyPart
{
public:
    BGSBodyPart* BGSBodyPart_ctor();                                 // constructor
    void BGSBodyPart_dtor();                                         // destructor
    bool BGSBodyPart_Load(TESFile* file);                            // loads the part from its chunks

    uint8_t pad000[0x18];
    BSFixedStringCopy m_names[5];   // 018
    uint8_t pad040[0x114 - 0x40];
    uint8_t m_flags;                // 114
    uint8_t m_type;                 // 115
    uint8_t pad116[0x150 - 0x116];
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

// src: RTTI (BGSBodyPartData)
class BGSBodyPartData : public TESForm, public TESModel, public BGSPreloadable
{
public:
    bool Load(TESFile* file);

    BGSBodyPart* m_parts[26];               // 058
    BSFixedStringCopy m_names[5];           // 128
};

// src: RTTI (BGSBodyPartData vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSBodyPartData::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x60)
        return false;
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        bool skipNext = false;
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
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->TESModel_LoadModelChunk(file);
            break;
        case CHUNK_BPTN:
        case CHUNK_BPNN:
        case CHUNK_PNAM: {
            BGSBodyPart* part;
            void* memory = GetMemoryManager().Allocate(sizeof(BGSBodyPart), 0, false);
            if (memory)
                part = static_cast<BGSBodyPart*>(memory)->BGSBodyPart_ctor();
            else
                part = 0;
            if (!part->BGSBodyPart_Load(file)) {
                if (part) {
                    part->BGSBodyPart_dtor();
                    GetMemoryManager().Deallocate(part, false);
                }
                return false;
            }
            const ChunkID next = file->TESFile_GetTESChunk();
            if (next == CHUNK_RAGA || next == CHUNK_PNAM || next == CHUNK_BPNN || next == CHUNK_BPTN)
                skipNext = true;
            if (part) {
                const uint32_t type = part->m_type;
                if (type <= 25) {
                    BGSBodyPart* old = m_parts[type];
                    if (old) {
                        old->BGSBodyPart_dtor();
                        GetMemoryManager().Deallocate(old, false);
                    }
                    m_parts[type] = part;
                }
            }
            if ((part->m_flags & 2) && (part->m_flags & 4)) {
                m_names[0].BSFixedString_op_assign(part->m_names[0]);
                m_names[1].BSFixedString_op_assign(part->m_names[1]);
                m_names[2].BSFixedString_op_assign(part->m_names[2]);
                m_names[3].BSFixedString_op_assign(part->m_names[3]);
                m_names[4].BSFixedString_op_assign(part->m_names[4]);
            }
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!skipNext && !file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_14055f160

// @f4 0x14055f500
// BGSBodyPartData::InitItemImpl   bgsbodypartdata.cpp:82
namespace f4m_14055f510 {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t BGSBodyPart_InitItem(uint64_t, uint64_t);

void BGSBodyPartData_InitItemImpl(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value61 >> 3)) & 1) != 0) {
        return;
    } else {
        uint64_t loopValue1 = arg1 + 0x58;
        uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
        for (;;) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value381 == 0)) {
                BGSBodyPart_InitItem(value381, arg1);
            }
            loopValue1 = (loopValue1 + 8);
            loopValue2 = (loopValue2 - 1);
            if (loopValue2 != 0) {
                continue;
            } else {
                TESForm_SetInitialized(arg1, 1);
                return;
            }
        }
    }
}
}   // namespace f4m_14055f510

// @f4 0x14055f610
// BGSBodyPartData::GetBodyPart   bgsbodypartdata.cpp:222
namespace f4m_14055f620 {
class ActorValueInfo;

struct PART_DATA
{
    uint8_t pad0[0x80];
    ActorValueInfo* pActorValue;
};

class BGSBodyPart
{
public:
    uint8_t pad0[0x80];
    PART_DATA Data;
};

class BGSBodyPartData
{
public:
    uint8_t pad0[0x58];
    BGSBodyPart* pPartArray[26];

    BGSBodyPart* GetBodyPart(const ActorValueInfo* apInfo) const;
};

// src: PC_PDB_2019 0x14055f620
BGSBodyPart* BGSBodyPartData::GetBodyPart(const ActorValueInfo* apInfo) const
{
    BGSBodyPart* pResult = 0;
    if (apInfo)
    {
        for (__int64 i = 0; i < 26; ++i)
        {
            if (pPartArray[i] && pPartArray[i]->Data.pActorValue == apInfo)
            {
                pResult = pPartArray[i];
                break;
            }
        }
    }
    return pResult;
}
}   // namespace f4m_14055f620

// @f4 0x14055f650
// BGSBodyPartData::GetBodyPart   bgsbodypartdata.cpp:256
namespace f4m_14055f660 {
struct FilterKey;
struct FilterSet;

struct FilterEntry
{
    static const size_t keyOffset = 0x40;

    const FilterKey* Key() const
    {
        return *reinterpret_cast<FilterKey* const*>(reinterpret_cast<const char*>(this) + keyOffset);
    }
};

struct FilterSlot
{
    static const size_t keyOffset = 0x100;

    const FilterKey* Key() const
    {
        return *reinterpret_cast<FilterKey* const*>(reinterpret_cast<const char*>(this) + keyOffset);
    }
};

const FilterEntry* BGSEquipSlot_GetBaseSlot(const FilterSet* filters, uint32_t index);

struct FilterLookup
{
    static const size_t slotsOffset = 0x58;
    static const ptrdiff_t slotCount = 26;

    FilterSlot* const* Slots() const
    {
        return reinterpret_cast<FilterSlot* const*>(reinterpret_cast<const char*>(this) + slotsOffset);
    }

    FilterSlot* BGSBodyPartData_GetBodyPart_2(const FilterSet* filters) const;
};

FilterSlot* FilterLookup::BGSBodyPartData_GetBodyPart_2(const FilterSet* filters) const
{
    const FilterKey* key;
    if (filters)
        key = BGSEquipSlot_GetBaseSlot(filters, 0)->Key();
    else
        key = 0;
    FilterSlot* result = 0;
    if (key)
    {
        for (ptrdiff_t index = 0; index < slotCount; ++index)
        {
            FilterSlot* slot = Slots()[index];
            if (slot && slot->Key() == key)
            {
                result = slot;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_14055f660

// @f4 0x14055f6c0
// BGSBodyPartData::AddBodyPart   bgsbodypartdata.cpp:283
namespace f4m_14055f6d0 {
struct FormData
{
    uint8_t formData[0x115];
    uint8_t category;
};

struct FormDataRegistry
{
    uint8_t registryState[0x58];
    FormData* categories[26];
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSBodyPart_dtor(FormData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BGSBodyPartData_AddBodyPart(FormDataRegistry* registry, FormData* data)
{
    if (data)
    {
        const uint32_t category = data->category;
        if (category <= 25)
        {
            FormData* previous = registry->categories[category];
            if (previous)
            {
                BGSBodyPart_dtor(previous);
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
            }
            registry->categories[category] = data;
        }
    }
}
}   // namespace f4m_14055f6d0

// @f4 0x14055f790
// BGSBodyPartData::GenerateDefaultBodyPartData   bgsbodypartdata.cpp:453
namespace f4m_14055f7a0 {
// src: RTTI (class key); only the virtual slots this code calls are named
class TESForm
{
public:
    virtual ~TESForm();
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
    virtual void Unk29(bool value);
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
    virtual void Unk3A();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void SetFormID(uint32_t formID, bool updateFile);
};

// src: RTTI (class key)
class BGSBodyPartData : public TESForm
{
};

struct TESDataHandler;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern TESDataHandler* DAT_1458cf080;
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;
extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
BGSBodyPartData* BGSBodyPartData_ctor(void* memory);
void TESDataHandler_AddFormToDataHandler(TESDataHandler* handler, TESForm* form);

// Looks up the default and player body part data forms, creating them when the data files do not supply them.
void BGSBodyPartData_GenerateDefaultBodyPartData()
{
    BGSBodyPartData_pDefaultBodyPartData = dynamic_cast<BGSBodyPartData*>(TESForm_GetFormByNumericID(0x1D));
    if (!BGSBodyPartData_pDefaultBodyPartData) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = DAT_1438cc980.Allocate(0x150, 0, false);
        BGSBodyPartData_pDefaultBodyPartData = memory ? BGSBodyPartData_ctor(memory) : 0;
        BGSBodyPartData_pDefaultBodyPartData->SetFormID(0x1D, true);
        BGSBodyPartData_pDefaultBodyPartData->SetFormEditorID("DefaultBodyPartData");
        TESDataHandler_AddFormToDataHandler(DAT_1458cf080, BGSBodyPartData_pDefaultBodyPartData);
        BGSBodyPartData_pDefaultBodyPartData->Unk29(false);
    }

    BGSBodyPartData_pPlayerBodyPartData = dynamic_cast<BGSBodyPartData*>(TESForm_GetFormByNumericID(0x1C));
    if (!BGSBodyPartData_pPlayerBodyPartData) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = DAT_1438cc980.Allocate(0x150, 0, false);
        BGSBodyPartData_pPlayerBodyPartData = memory ? BGSBodyPartData_ctor(memory) : 0;
        BGSBodyPartData_pPlayerBodyPartData->SetFormID(0x1C, true);
        BGSBodyPartData_pPlayerBodyPartData->SetFormEditorID("PlayerBodyPartData");
        TESDataHandler_AddFormToDataHandler(DAT_1458cf080, BGSBodyPartData_pPlayerBodyPartData);
        BGSBodyPartData_pPlayerBodyPartData->Unk29(false);
        BGSBodyPartData_pPlayerBodyPartData = 0;
    }
}
}   // namespace f4m_14055f7a0

// @f4 0x14055fd60
// BGSEquipSlot::ForEachBaseSlot<<lambda_eadcb05430f10866c3b2afd171a7ba99>,<lambda_8b3960bda88e8a022c6c1cdf2c078c50> >   bgsequipslot.h:126
namespace f4m_14055fd70 {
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
}   // namespace f4m_14055fd70

// @f4 0x1429d2cb0
// `anonymous namespace'::`dynamic initializer for 'sBodyPartDataFactory''   bgsbodypartdata.cpp:45
namespace f4m_1429d2cc0 {
extern void* sBodyPartDataFactory_f;
extern void* DAT_142cb2978[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sBodyPartDataFactory();
int atexit_f(void (*apFunc)());

void init_sBodyPartDataFactory()
{
	IFormFactory_RegisterFormFactory(0x60, &sBodyPartDataFactory_f);
	sBodyPartDataFactory_f = DAT_142cb2978;
	atexit_f(destroy_sBodyPartDataFactory);
}
}   // namespace f4m_1429d2cc0
