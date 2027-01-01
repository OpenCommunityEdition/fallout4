#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Setting.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"

// @f4 0x140338c00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140338c10 {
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
}   // namespace f4m_140338c10

// @f4 0x140338c50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140338c60 {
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
}   // namespace f4m_140338c60

// @f4 0x140338ca0
// TESObjectCONT::TESObjectCONT   tesobjectcont.cpp:97
namespace f4m_140338cb0 {
uint64_t TESBoundAnimObject_ctor();
uint64_t TESContainer_ctor(uint64_t);
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t TESWeightForm_ctor(uint64_t);
uint64_t BGSDestructibleObjectForm_ctor(uint64_t);
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BGSForcedLocRefType_ctor(uint64_t);
uint64_t BGSNativeTerminalForm_ctor(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c790c8[];
extern unsigned char DAT_142c4c508[];
extern unsigned char DAT_142c7cca8[];
extern unsigned char DAT_142c7cfe8[];
extern unsigned char DAT_142c7d028[];
extern unsigned char DAT_142c7d078[];
extern unsigned char DAT_142c7d0d8[];
extern unsigned char DAT_142c7d118[];
extern unsigned char DAT_142c7d158[];
extern unsigned char DAT_142c7d188[];
extern unsigned char DAT_142c7d1d0[];
extern unsigned char DAT_142c7d1f8[];
extern unsigned char DAT_142c7d238[];
extern unsigned char DAT_142c7d278[];

uint64_t TESObjectCONT_ctor(uint64_t arg1)
{
    TESBoundAnimObject_ctor();
    TESContainer_ctor(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    BGSLocalizedString_ctor(arg1 + 0x88);
    BGSModelMaterialSwap_ctor(arg1 + 0x90);
    TESWeightForm_ctor(arg1 + 0xd0);
    BGSDestructibleObjectForm_ctor(arg1 + 0xe0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c790c8);
    BGSKeywordForm_ctor(arg1 + 0xf8);
    BGSForcedLocRefType_ctor(arg1 + 0x118);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = reinterpret_cast<uintptr_t>(DAT_142c4c508);
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = 0;
    BGSNativeTerminalForm_ctor(arg1 + 0x138);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x1f;
    *reinterpret_cast<uint8_t*>(arg1 + 0x149) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7cca8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c7cfe8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142c7d028);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = reinterpret_cast<uintptr_t>(DAT_142c7d078);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c7d0d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe0) = reinterpret_cast<uintptr_t>(DAT_142c7d118);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c7d158);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = reinterpret_cast<uintptr_t>(DAT_142c7d188);
    *reinterpret_cast<uint64_t*>(arg1 + 0x100) = reinterpret_cast<uintptr_t>(DAT_142c7d1d0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x118) = reinterpret_cast<uintptr_t>(DAT_142c7d1f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = reinterpret_cast<uintptr_t>(DAT_142c7d238);
    *reinterpret_cast<uint64_t*>(arg1 + 0x138) = reinterpret_cast<uintptr_t>(DAT_142c7d278);
    *reinterpret_cast<uint64_t*>(arg1 + 0x150) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x158) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x160) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_140338cb0

// @f4 0x140338e50
// TESObjectCONT::~TESObjectCONT   tesobjectcont.cpp:106
namespace f4m_140338e60 {
struct BaseFormComponent;
void ConstructBaseFormComponent_14016a200(BaseFormComponent *);
void TESObjectCONT_dtor(uint8_t *self);

extern uint8_t DAT_142c4bf38;
extern uint8_t DAT_142c790c8;
extern uint8_t DAT_142c7cca8;
extern uint8_t DAT_142c7cfe8;
extern uint8_t DAT_142c7d028;
extern uint8_t DAT_142c7d078;
extern uint8_t DAT_142c7d0d8;
extern uint8_t DAT_142c7d118;
extern uint8_t DAT_142c7d158;
extern uint8_t DAT_142c7d188;
extern uint8_t DAT_142c7d1d0;
extern uint8_t DAT_142c7d1f8;
extern uint8_t DAT_142c7d238;
void BGSModelMaterialSwap_dtor(uint8_t *);
void BGSPropertySheet_dtor(uint8_t *);
void BGSDestructibleObjectForm_dtor(uint8_t *);
void BGSKeywordForm_dtor(uint8_t *);
void TESContainer_dtor(uint8_t *);

void TESBoundAnimObject_dtor(uint8_t *);
void BSFixedStringCS_dtor(uint8_t *);

void TESObjectCONT_dtor(uint8_t *self)
{
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c7cca8);
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&DAT_142c7cfe8);
    *(uint8_t ***)(self + 0x80) = (uint8_t **)(&DAT_142c7d028);
    *(uint8_t ***)(self + 0x90) = (uint8_t **)(&DAT_142c7d078);
    *(uint8_t ***)(self + 0xd0) = (uint8_t **)(&DAT_142c7d0d8);
    *(uint8_t ***)(self + 0xe0) = (uint8_t **)(&DAT_142c7d118);
    *(uint8_t ***)(self + 0xf0) = (uint8_t **)(&DAT_142c7d158);
    *(uint8_t ***)(self + 0xf8) = (uint8_t **)(&DAT_142c7d188);
    *(uint8_t ***)(self + 0x100) = (uint8_t **)(&DAT_142c7d1d0);
    *(uint8_t ***)(self + 0x118) = (uint8_t **)(&DAT_142c7d1f8);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&DAT_142c7d238);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&DAT_142c4bf38);
    BGSPropertySheet_dtor((uint8_t *)(self + 0x128));
    *(uint8_t ***)(self + 0x118) = (uint8_t **)(&DAT_142c4bf38);
    BGSKeywordForm_dtor((uint8_t *)(self + 0xf8));
    *(uint8_t ***)(self + 0xf0) = (uint8_t **)(&DAT_142c790c8);
    BGSDestructibleObjectForm_dtor((uint8_t *)(self + 0xe0));
    ConstructBaseFormComponent_14016a200((BaseFormComponent *)((uint8_t *)(self + 0xd0)));
    BGSModelMaterialSwap_dtor((uint8_t *)(self + 0x90));
    BSFixedStringCS_dtor((uint8_t *)(self + 0x88));
    *(uint8_t ***)(self + 0x80) = (uint8_t **)(&DAT_142c4bf38);
    TESContainer_dtor((uint8_t *)(self + 0x68));
    TESBoundAnimObject_dtor((uint8_t *)self);
    return;
}
}   // namespace f4m_140338e60

// @f4 0x140338fa0
// TESObjectCONT::InitializeData   tesobjectcont.cpp:112
namespace f4m_140338fb0 {
// Sets a container form's data to its defaults: no container flags, no sounds, no contains-only list.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h and TESBoundAnimObjects.h.
class BGSSoundDescriptorForm;
class BGSListForm;

struct CONT_DATA
{
    int8_t contFlags;
};

// src: RTTI (TESObjectCONT)
class TESObjectCONT
{
public:
    void TESObjectCONT_InitializeData();

    unsigned char unknown000[0x149];
    CONT_DATA data;
    unsigned char unknown14A[0x6];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* takeAllSound;
    BGSListForm* containsOnlyList;
};

void TESObjectCONT::TESObjectCONT_InitializeData()
{
    data.contFlags = 0;
    openSound = 0;
    closeSound = 0;
    takeAllSound = 0;
    containsOnlyList = 0;
}
}   // namespace f4m_140338fb0

// @f4 0x140338fd0
// TESObjectCONT::Load   tesobjectcont.cpp:152
namespace f4m_140338fe0 {
// src: RTTI (TESObjectCONT, vtable slot 9). Loads a container record from
// the plugin file: reads every chunk, including the item list chunks.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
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

struct ContainerObjectData
{
    uint64_t value;
};

struct ContainerItemEntry
{
    uint64_t unk00;
    uint64_t unk08;
    void*    extraData;          // +0x10
};

class ContFormPart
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

    void TESForm_LoadData(TESFile* file, uint8_t* data, int count);
    void TESForm_LoadVMData(TESFile* file);
    void TESForm_LoadSoundTagComponent(TESFile* file);
    void TESForm_LoadForm(TESFile* file);
    void TESForm_SetInitialized(uint32_t value);
    void* TESForm_GetFormComponent(uint32_t type);

    uint64_t unk08[15];
};

class ContFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class ContModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t sound;              // +0x30
    float    scale;              // +0x38
    uint32_t unk3c;
    uint64_t unk40[2];
};

class ContDestructible
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class ContKeywords
{
public:
    virtual void Unk00();
    void BGSKeywordForm_Load(TESFile* file);
    uint64_t unk08[4];
    uint64_t pickupSound;        // +0x28
};

class ContPropertySheet
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class TESObjectCONT : public ContFormPart, public ContFullName, public ContModel, public ContDestructible,
                     public ContKeywords, public ContPropertySheet
{
public:
    bool TESObjectCONT_Load(TESFile* file);

    uint64_t closeSound;         // +0x140
    uint8_t  unk148;
    uint8_t  data;               // +0x149
    uint8_t  unk14a[6];
    uint64_t openSound;          // +0x150
    uint64_t lockSound;          // +0x158
    uint64_t takeAllSound;       // +0x160
    uint64_t unk168;             // +0x168
};

uint8_t TESFile_GetTESForm(TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSDestructibleObjectForm_LoadChunk(ContDestructible* destructible, TESFile* file);
void    TESFullName_LoadFullNameChunk(ContFullName* fullName, TESFile* file);
void    TESModel_LoadModelChunk(ContModel* model, TESFile* file);
void    BGSPropertySheet_Load(ContPropertySheet* sheet, TESFile* file);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESFile_GetChunkFormID(TESFile* file, uint64_t* field);
void    TESContainer_AllocateNewContainerArray(void* items, uint32_t count);
ContainerItemEntry* TESContainer_AddObject(void* items, ContainerObjectData* entry);
void*   ContainerItemExtra_ctor(void* mem);
void    ContainerItemExtra_Load(void* extra, TESFile* file);
void*   AllocateDefaultAlignedBytes(uint64_t size);
extern ContainerItemEntry* plastloaded;

bool TESObjectCONT::TESObjectCONT_Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x1f)
        return false;
    TESForm_LoadForm(file);
    TESForm_SetInitialized(0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            BGSDestructibleObjectForm_LoadChunk(static_cast<ContDestructible*>(this), file);
            break;
        case 'CDOM':
            {
                float value = 0.0f;
                TESFile_GetChunkData(file, &value, 4);
                static_cast<ContModel*>(this)->scale = value;
            }
            break;
        case 'ATAD':
            TESForm_LoadData(file, &data, 1);
            break;
        case 'DAMV':
            TESForm_LoadVMData(file);
            break;
        case 'DDOM':
        case 'LDOM':
        case 'DSOM':
        case 'TDOM':
            TESModel_LoadModelChunk(static_cast<ContModel*>(this), file);
            break;
        case 'DEOC':
        case 'OTNC':
        case 'TCOC':
            {
                ContextSave context(0x62);
                switch (TESFile_GetTESChunk(file)) {
                case 'TCOC':
                    {
                        uint32_t count = 0;
                        TESFile_GetChunkData(file, &count, 4);
                        if (count)
                            TESContainer_AllocateNewContainerArray(TESForm_GetFormComponent('TNCC'), count);
                    }
                    break;
                case 'OTNC':
                    {
                        ContainerObjectData entry = ContainerObjectData();
                        TESFile_GetChunkData(file, &entry, 8);
                        plastloaded = TESContainer_AddObject(TESForm_GetFormComponent('TNCC'), &entry);
                    }
                    break;
                case 'DEOC':
                    if (plastloaded) {
                        void* mem = AllocateDefaultAlignedBytes(0x18);
                        void* extra = mem ? ContainerItemExtra_ctor(mem) : 0;
                        plastloaded->extraData = extra;
                        ContainerItemExtra_Load(extra, file);
                        plastloaded = 0;
                    }
                    break;
                }
                context.Restore();
            }
            break;
        case 'DIDE':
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
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(static_cast<ContFullName*>(this), file);
            break;
        case 'MANO':
            TESFile_GetChunkFormID(file, &unk168);
            break;
        case 'MANQ':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                lockSound = value;
            }
            break;
        case 'MANS':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                openSound = value;
            }
            break;
        case 'MANT':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                takeAllSound = value;
            }
            break;
        case 'MRTN':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                closeSound = value;
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PYTF':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                pickupSound = value;
            }
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(file);
            break;
        case 'SDOM':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                static_cast<ContModel*>(this)->sound = value;
            }
            break;
        case 'SPRP':
            BGSPropertySheet_Load(static_cast<ContPropertySheet*>(this), file);
            break;
        case 'ZISK':
            BGSKeywordForm_Load(file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_140338fe0

// @f4 0x1403395c0
// TESObjectCONT::InitItemImpl   tesobjectcont.cpp:122
namespace f4m_1403395d0 {
struct TESFile;
struct TESForm;
struct BGSListForm;
struct BGSSoundDescriptorForm;

struct TESObjectCONT
{
    void* vftable;                    // 0x0
    unsigned char basePad[8];         // 0x8
    union
    {
        unsigned int iFormFlags;               // 0x10
        struct
        {
            unsigned int flagPad0 : 3;
            unsigned int bInitialized : 1;
            unsigned int flagPad1 : 28;
        };
    };
    unsigned char formPad[0x13C];     // 0x14
    BGSSoundDescriptorForm* pOpenSound;     // 0x150
    BGSSoundDescriptorForm* pCloseSound;    // 0x158
    BGSSoundDescriptorForm* pTakeAllSound;  // 0x160
    BGSListForm* pContainsOnlyList;         // 0x168
};

extern TESFile* TESForm_GetFile(TESObjectCONT* form, int fileIndex);
extern void TESForm_AddCompileIndex(unsigned int* formID, TESFile* file);
extern BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor(unsigned int formID);
extern TESForm* TESForm_GetFormByNumericID(unsigned int formID);
extern void TESForm_SetInitialized(TESObjectCONT* form, bool initialized);
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cfd00[];
extern __int64 RTDynamicCast(__int64 object, int vfOffset, __int64 fromType, __int64 toType, int isReference);

// src: PDB 1.10.155 - TESObjectCONT::InitItemImpl
void TESObjectCONT_InitItemImpl(TESObjectCONT* self)
{
    unsigned char initByte = (unsigned char)(self->iFormFlags >> 3);
    if ((initByte & 1) == 0)
    {
        unsigned int tempint;

        tempint = (unsigned int)self->pOpenSound;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            self->pOpenSound = BGSAudio_GetSoundDescriptor(tempint);
        }

        tempint = (unsigned int)self->pCloseSound;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            self->pCloseSound = BGSAudio_GetSoundDescriptor(tempint);
        }

        tempint = (unsigned int)self->pTakeAllSound;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            self->pTakeAllSound = BGSAudio_GetSoundDescriptor(tempint);
        }

        tempint = (unsigned int)self->pContainsOnlyList;
        if (tempint != 0)
        {
            TESFile* file = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&tempint, file);
            TESForm* form = TESForm_GetFormByNumericID(tempint);
            self->pContainsOnlyList = (BGSListForm*)RTDynamicCast(
                (__int64)form, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cfd00, 0);
        }

        TESForm_SetInitialized(self, true);
    }
}
}   // namespace f4m_1403395d0

// @f4 0x140339710
// TESObjectCONT::CanActivate   tesobjectcont.cpp:233
namespace f4m_140339720 {
struct TESForm {
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    TESForm* AsActor() { return formType == 0x41 ? this : 0; }
};

struct TargetData {
    uint8_t unk00[8];
    void* faction;
    uint8_t flags;
};

extern TESForm* TESObjectREFR_pPlayerRefr;
extern void* pLockpick;

TargetData* TESObjectREFR_GetLock(void* target);
bool TESObjectREFR_IsAnOwner(void* target, TESForm* actor, bool first, bool second);
bool Actor_HasObjects(TESForm* actor, void* faction, void* unknown, int count, int mode, uint32_t* result);

bool TESObjectCONT_CanActivate(void* owner, void* target, TESForm* form, bool checkPlayerFaction)
{
    if (!form || !form->AsActor()) {
        return false;
    }
    TargetData* data = TESObjectREFR_GetLock(target);
    if (!data || !(data->flags & 1)) {
        return true;
    }
    TESForm* actor = form->AsActor();
    if (form != TESObjectREFR_pPlayerRefr && TESObjectREFR_IsAnOwner(target, actor, true, true)) {
        return true;
    }
    uint32_t result = 0;
    if (data->faction && Actor_HasObjects(actor, data->faction, 0, 1, 0, &result)) {
        return true;
    }
    if (checkPlayerFaction && Actor_HasObjects(actor, pLockpick, 0, 1, 0, &result)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140339720

// @f4 0x140339c50
// TESObjectCONT::GetActivateText   tesobjectcont.cpp:400
namespace f4m_140339c60 {
class Actor;
class BGSLocalizedString;
class ExtraLock;
class PlayerCharacter;
class TESForm;
struct REFR_LOCK;
extern class ExtraLock *TESObjectREFR_GetExtraLock(TESObjectREFR *self);
extern struct REFR_LOCK *TESObjectREFR_GetLock(TESObjectREFR const *self);
extern int REFR_LOCK_GetLockLevel(REFR_LOCK const *self, class TESObjectREFR *apOwner);
extern int TESObjectREFR_GetInventoryCount(TESObjectREFR const *self, bool abPlayableCount,
                         bool abEquippedCount);
extern bool TESObjectREFR_IsCrimeToActivate(TESObjectREFR *self);
extern class Actor *PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter *self);
extern bool PlayerCharacter_ObjectCloseEnoughToPickUp(PlayerCharacter const *self,
                          class TESObjectREFR const *apRef);
extern class TESForm *TESObjectREFR_GetOwnerRawForm(TESObjectREFR const *self);
extern char const *TESObjectREFR_GetDisplayFullName(TESObjectREFR *self);
extern char const *TESFullName_GetFullName(class TESForm const *apObj);

extern bool TESObjectREFR_HasObjectId(TESObjectREFR const *self, unsigned int aId,
                          bool abSkipRefHandleCheck);
extern char const *BGSLocalizedString_QString(BGSLocalizedString const *self);
class BGSLocalizedString {
  const char *data;
};
class TESForm {
public:
  char record[20];
  unsigned formID;
};
class Key : public TESForm {
public:
  char properties[88];
  BGSLocalizedString fullName;
};
struct REFR_LOCK {
  unsigned char cBaseLevel;
  Key *pKey;
  unsigned char cFlags;
  bool IsLocked() const { return (cFlags & 1) != 0; }
};
class ExtraLock {
public:
  char extraData[24];
  REFR_LOCK *lock;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer;
extern const char *DAT_143730cd0, *DAT_14372f650, *DAT_14372fce0,
    *DAT_14372fb90, *DAT_14372f5c0, *DAT_143730148;
extern Setting *pLockLevelNames[];
class DynamicMemoryManagementPol;
template <class T, int Max, class Policy> class BSStringT {
public:
  T *text;
  int SPrintF(const char *, ...);
  const char *c_str() const { return text ? text : ""; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
class TESObjectCONT {
public:
  virtual bool GetActivateText(TESObjectREFR *, BSString &);
  char formState[0x141];
  struct {
    signed char cFlags;
  } Data;
};
// src: PC_PDB_2019 0x140339c60
bool TESObjectCONT::GetActivateText(TESObjectREFR *apItemActivated,
                                    BSString &arstrResultString) {
  REFR_LOCK *lock = TESObjectREFR_GetExtraLock(apItemActivated)
                        ? TESObjectREFR_GetExtraLock(apItemActivated)->lock
                        : TESObjectREFR_GetLock(apItemActivated);
  bool locked = lock && lock->IsLocked();
  int level = lock ? REFR_LOCK_GetLockLevel(lock, apItemActivated) : 9;
  bool empty = TESObjectREFR_GetInventoryCount(apItemActivated, false, false) == 0;
  bool crime = TESObjectREFR_IsCrimeToActivate(apItemActivated);
  bool command = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer) &&
                 !PlayerCharacter_ObjectCloseEnoughToPickUp(pPlayer, apItemActivated) && !locked &&
                 !crime;
  TESForm *owner = TESObjectREFR_GetOwnerRawForm(apItemActivated);
  const char *ptargetString = TESObjectREFR_GetDisplayFullName(apItemActivated);
  char buffer[260] = {0};
  if (owner &&
      (static_cast<unsigned char>(static_cast<unsigned>(Data.cFlags) >> 2) &
       1)) {
    const char *ownerMarker = strstr(DAT_143730cd0, "[$OWNER]");
    const char *containerMarker = strstr(DAT_143730cd0, "[$CONTAINER]");
    size_t length = strlen(DAT_143730cd0);
    unsigned i = 0;
    for (const char *cursor = DAT_143730cd0;
         size_t(cursor - DAT_143730cd0) < length;) {
      if (cursor == ownerMarker) {
        const char *name = TESFullName_GetFullName(owner);
        strcpy_s(buffer + i, 260 - i, name);
        i += static_cast<unsigned>(strlen(name));
        cursor += 8;
      } else if (cursor == containerMarker) {
        const char *name = TESObjectREFR_GetDisplayFullName(apItemActivated);
        strcpy_s(buffer + i, 260 - i, name);
        i += static_cast<unsigned>(strlen(name));
        cursor += 12;
      } else
        buffer[i++] = *cursor++;
    }
    buffer[i] = '\0';
    ptargetString = buffer;
  }
  if (command)
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372f650);
  else if (crime)
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372fce0);
  else if (locked)
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372fb90);
  else
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372f5c0);
  if (empty)
    arstrResultString.SPrintF("%s\n%s", arstrResultString.c_str(),
                              DAT_143730148);
  else if (locked) {
    const char *description =
        lock->pKey && TESObjectREFR_HasObjectId(pPlayer, lock->pKey->formID, true)
            ? BGSLocalizedString_QString(&lock->pKey->fullName)
            : pLockLevelNames[level]->uValue.str;
    arstrResultString.SPrintF("%s\n[%s]", arstrResultString.c_str(),
                              description);
  }
  return true;
}
}   // namespace f4m_140339c60

// @f4 0x140339fe0
// TESObjectCONT::HandleOpenStart   tesobjectcont.cpp:497
namespace f4m_140339ff0 {
uint64_t TESObjectREFR_PlayOneShotSoundAtRef(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t TESObjectCONT_HandleOpenStart(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint8_t>(arg4) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
        if (!(value1 == 0)) {
            if (!(arg2 == 0)) {
                return TESObjectREFR_PlayOneShotSoundAtRef(arg2, value1, arg3, arg4);
            }
            return arg2;
        }
        return arg2;
    }
    return arg2;
}
}   // namespace f4m_140339ff0

// @f4 0x14033a010
// TESObjectCONT::HandleCloseStart   tesobjectcont.cpp:506
namespace f4m_14033a020 {
uint64_t TESObjectREFR_PlayOneShotSoundAtRef(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t TESObjectCONT_HandleCloseStart(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint8_t>(arg4) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
        if (!(value1 == 0)) {
            if (!(arg2 == 0)) {
                return TESObjectREFR_PlayOneShotSoundAtRef(arg2, value1, arg3, arg4);
            }
            return arg2;
        }
        return arg2;
    }
    return arg2;
}
}   // namespace f4m_14033a020

// @f4 0x14033a040
// TESObjectCONT::HandleOpenFinish   tesobjectcont.cpp:515
namespace f4m_14033a050 {
extern void* TESObjectREFR_pPlayerRefr;
void BGSOpenCloseForm_AutoCloseRef(void* object);

void TESObjectCONT_HandleOpenFinish(void* unused, void* first, void* second)
{
    if (first != NULL && second != NULL && second != TESObjectREFR_pPlayerRefr && second == first)
    {
        BGSOpenCloseForm_AutoCloseRef(first);
    }
}
}   // namespace f4m_14033a050

// @f4 0x14033a1b0
// <lambda_0326e7bba4d414bd66bd2dde38969319>::operator()   aiprocess.h:1380
namespace f4m_14033a1c0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0326e7bb_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14033a1c0

// @f4 0x14033a1e0
// <lambda_864007177d41c186e36f810eef00fafd>::operator()   aiprocess.h:1395
namespace f4m_14033a1f0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_86400717_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14033a1f0

// @f4 0x14033a200
// `anonymous namespace'::GetComponentsCONT   tesobjectcont.cpp:74
namespace f4m_14033a210 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESWeightForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSOpenCloseForm
{
public:
    virtual ~BGSOpenCloseForm();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectCONT :
    public TESBoundObject,
    public TESContainer,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESWeightForm,
    public BGSDestructibleObjectForm,
    public BGSOpenCloseForm,
    public BGSKeywordForm,
    public BGSForcedLocRefType,
    public BGSPropertySheet,
    public BGSNativeTerminalForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CCNT = 0x544e4343,   // the container contents
    COMPONENT_ID_CFLR = 0x524c4643,   // the forced location reference type
    COMPONENT_ID_CNTR = 0x52544e43,   // the native terminal
    COMPONENT_ID_CPRS = 0x53525043,   // the property sheet
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a container, or null.
BaseFormComponent* GetComponentsCONT(TESForm* form, unsigned int componentID)
{
    TESObjectCONT* const item = static_cast<TESObjectCONT*>(form);
    BaseFormComponent* component = 0;
    if (componentID == COMPONENT_ID_CCNT)
        component = static_cast<TESContainer*>(item);
    else if (componentID == COMPONENT_ID_CFLR)
        component = static_cast<BGSForcedLocRefType*>(item);
    else if (componentID == COMPONENT_ID_CNTR)
        component = static_cast<BGSNativeTerminalForm*>(item);
    else if (componentID == COMPONENT_ID_CPRS)
        component = static_cast<BGSPropertySheet*>(item);
    return component;
}
}   // namespace f4m_14033a210

// @f4 0x14033a270
// <lambda_df0cad4524f9b1af22f3c1b66432a0f3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14033a280 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_df0cad45_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a280

// @f4 0x14033a2f0
// <lambda_de8984bc1e4ca277c3930e1e5d15a629>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14033a300 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_de8984bc_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a300

// @f4 0x14033a370
// <lambda_c6e5f4f4dd3212ea8a7eeb33c705fbf2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14033a380 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c6e5f4f4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a380

// @f4 0x14033a3f0
// <lambda_b8b2a12d1524cdfd407c739b6c7b01dc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14033a400 {
extern void* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b8b2a12d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a400

// @f4 0x14033a470
// <lambda_4873373a25680a66246d5284f83d254a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14033a480 {
extern void* DAT_1458cf070;

void BSResource_Streamer_RescheduleEntry_5(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4873373a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_5(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a480

// @f4 0x14033a520
// <lambda_acfab972483ba40d46de335e84a63ae2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14033a530 {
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

bool lambda_acfab972_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14033a530

// @f4 0x14033a570
// <lambda_acfab972483ba40d46de335e84a63ae2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14033a580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_acfab972(ManagedObject* const& object)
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
}   // namespace f4m_14033a580

// @f4 0x14033a5f0
// <lambda_2370a67e142e5f6ae0bc059c939064e4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14033a600 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2370a67e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14033a600

// @f4 0x14033a610
// <lambda_2370a67e142e5f6ae0bc059c939064e4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14033a620 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2370a67e(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14033a620

// @f4 0x14033a640
// <lambda_a77aeb9dac14cd2847b58b1cdf84488d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14033a650 {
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

bool lambda_a77aeb9d_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14033a650

// @f4 0x14033a690
// <lambda_a77aeb9dac14cd2847b58b1cdf84488d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14033a6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a77aeb9d(ManagedObject* const& object)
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
}   // namespace f4m_14033a6a0

// @f4 0x14033a6f0
// <lambda_5514300b4756db47022f4984ab2af175>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14033a700 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_5514300b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14033a700

// @f4 0x14033a710
// <lambda_5514300b4756db47022f4984ab2af175>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14033a720 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_5514300b(void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14033a720

// @f4 0x14033a740
// <lambda_f0ae78e4018f635e75cba9d294120a76>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14033a750 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_f0ae78e4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14033a750

// @f4 0x14033a760
// <lambda_f0ae78e4018f635e75cba9d294120a76>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14033a770 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_f0ae78e4(void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14033a770

// @f4 0x14033a7b0
// <lambda_a5be97c7a3cc369ace65e1c7b56fba22>::operator()   aiprocess.h:1441
namespace f4m_14033a7c0 {
class TESForm;
class FormEntryArray;

struct FormEntry14033a7c0 {
    TESForm* form;
};

struct FormTypeCollector14033a7c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14033a7c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14033a7c0(FormTypeCollector14033a7c0* collector, const FormEntry14033a7c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14033a7c0

// @f4 0x14033a7f0
// <lambda_9ffe05d8921c62268e915679edd1cb02>::operator()   aiprocess.h:1453
namespace f4m_14033a800 {
void BSTArray_Add_2(void* apArg1);

int lambda_9ffe05d8_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14033a800

// @f4 0x14033a830
// <lambda_ab97484f972caa4069edceec8ded5d15>::operator()   aiprocess.h:1441
namespace f4m_14033a840 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_ab97484f_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14033a840

// @f4 0x14033a860
// TESFile::GetChunkFormID<BGSListForm>   tesfile.h:600
namespace f4m_14033a870 {
bool TESFile_GetChunkData(void* source, uint32_t* out, uint32_t size);

bool TESFile_GetChunkFormID(void* source, uint64_t* out)
{
    uint32_t value = 0;
    bool ok = TESFile_GetChunkData(source, &value, 4);
    if (ok)
        *out = value;
    return ok;
}
}   // namespace f4m_14033a870

// @f4 0x14033a8a0
// ConcreteFormFactory<TESObjectCONT,31>::ConcreteFormFactory<TESObjectCONT,31>   tesform.h:206
namespace f4m_14033a8b0 {
class TESForm;
class TESObjectCONT;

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
ConcreteFormFactory<TESObjectCONT, 31>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(31, this);
}
}   // namespace f4m_14033a8b0

// @f4 0x14033a910
// ConcreteFormFactory<TESObjectCONT,31>::~ConcreteFormFactory<TESObjectCONT,31>   tesform.h:207
namespace f4m_14033a920 {
class TESForm;
class TESObjectCONT;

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
ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(31);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14033a920

// @f4 0x14033a9f0
// ConcreteFormFactory<TESObjectCONT,31>::`scalar deleting destructor'
namespace f4m_14033aa00 {
class TESObjectCONT;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

typedef ConcreteFormFactory<TESObjectCONT, 0x1f> ContainerFormFactory;

ContainerFormFactory* ConcreteFormFactory_scalar_deleting_destructor(ContainerFormFactory* factory, unsigned int flags)
{
    factory->ContainerFormFactory::~ContainerFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14033aa00

// @f4 0x14033aa60
// ConcreteObjectFormFactory<TESObjectCONT,31,3,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14033aa70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectCONT;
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

ConcreteFormFactory<TESObjectCONT, 31>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectCONT, 31>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14033aa70
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14033aad0
// TESObjectCONT::`scalar deleting destructor'
namespace f4m_14033aae0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectCONT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectCONT_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectCONT_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14033aae0

// @f4 0x14033ab30
// ConcreteFormFactory<TESObjectCONT,31>::Create   tesform.h:210
namespace f4m_14033ab40 {
class MemoryManager;
class TESObjectCONT;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCONT* TESObjectCONT_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCONT, static_cast<ENUM_FORM_ID>(31)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCONT* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCONT* ConcreteFormFactory<TESObjectCONT, static_cast<ENUM_FORM_ID>(31)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x170;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectCONT_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14033ab40

// @f4 0x14033ab90
// ConcreteFormFactory<TESObjectCONT,31>::GetFormID   tesform.h:219
namespace f4m_14033aba0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCONT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCONTFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1f);
}
}   // namespace f4m_14033aba0

// @f4 0x14033aba0
// ConcreteFormFactory<TESObjectCONT,31>::GetFormName   tesform.h:215
namespace f4m_14033abb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14033abb0

// @f4 0x14033abb0
// ConcreteObjectFormFactory<TESObjectCONT,31,3,3>::GetObjectCategory   tesform.h:235
namespace f4m_14033abc0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectCONT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectCONTFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_14033abc0

// @f4 0x14033abc0
// ConcreteObjectFormFactory<TESObjectCONT,31,3,3>::GetObjectName   tesform.h:233
namespace f4m_14033abd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14033abd0

// @f4 0x14033abd0
// ConcreteObjectFormFactory<TESObjectCONT,31,3,3>::GetObjectType   tesform.h:234
namespace f4m_14033abe0 {
class ContainerFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for TESObjectCONT.
unsigned int ContainerFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 3;
}
}   // namespace f4m_14033abe0

// @f4 0x14033abe0
// TESObjectCONT::GetOpenSound   tesobjectcont.h:132
namespace f4m_14033abf0 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* TESObjectCONT_GetOpenSound(Obj* self) { return self->m_value; }
}   // namespace f4m_14033abf0

// @f4 0x14033abf0
// TESObjectCONT::QShowOwner   tesobjectcont.h:125
namespace f4m_14033ac00 {
// Reasoned: bit 2 of the signed flag byte at 0x149.
struct FUN_14033ac00_Object
{
    uint32_t TESObjectCONT_QShowOwner() const;

    uint8_t unk000[0x149];
    char    flags; // 0x149
};

uint32_t FUN_14033ac00_Object::TESObjectCONT_QShowOwner() const
{
    return ((uint32_t)flags & 4) >> 2;
}
}   // namespace f4m_14033ac00

// @f4 0x14033ac00
// TESObjectCONT::SetCloseSound   tesobjectcont.h:141
namespace f4m_14033ac10 {
struct Obj {
    char m_pad_0x0[0x158];
    void* m_value;
};

void TESObjectCONT_SetCloseSound(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14033ac10

// @f4 0x14033ac10
// TESObjectCONT::SetOpenSound   tesobjectcont.h:135
namespace f4m_14033ac20 {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void TESObjectCONT_SetOpenSound(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::TESObjectCONT_SetOpenSound(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}
}   // namespace f4m_14033ac20

// @f4 0x14033ac20
// TESObjectCONT::SetTakeAllSound   tesobjectcont.h:147
namespace f4m_14033ac30 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void TESObjectCONT_SetTakeAllSound(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14033ac30

// @f4 0x1429c5a20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c5a30 {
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
}   // namespace f4m_1429c5a30

// @f4 0x1429c5a50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c5a60 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c5a60

// @f4 0x1429c5a60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_1429c5a70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c5a70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429c5a70

// @f4 0x1429c5ab0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c5ac0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c5ac0

// @f4 0x1429c5ac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c5ad0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c5ad0

// @f4 0x1429c5ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_1429c5ae0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c5ae0

// @f4 0x1429c5ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c5af0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c5af0

// @f4 0x1429c5af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c5b00 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429c5b00

// @f4 0x1429c5b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c5b10 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429c5b10

// @f4 0x1429c5b10
// `anonymous namespace'::`dynamic initializer for 'CONTregister''   tesobjectcont.cpp:90
namespace f4m_1429c5b20 {
extern unsigned char DAT_1458e3a14[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsCONT_f();

void init_CONTregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3a14, 0x1f, GetComponentsCONT_f);
}
}   // namespace f4m_1429c5b20

// @f4 0x1429c5b30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c5b40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c5b40

// @f4 0x1429c5b50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c5b60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c5b60

// @f4 0x1429c5b70
// `anonymous namespace'::`dynamic initializer for 'DefaultTakeAllSound''   tesobjectcont.cpp:92
namespace f4m_1429c5b80 {
extern unsigned char DAT_1458e3a50[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DefaultTakeAllSound();

void init_DefaultTakeAllSound()
{
    BGSDefaultObject_ctor(DAT_1458e3a50, "DefaultTakeAllSound", 0x84, "Sound to play for TakeAll on a container if one is not hand tagged.");
    atexit_f(destroy_DefaultTakeAllSound);
}
}   // namespace f4m_1429c5b80

// @f4 0x1429c5bb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c5bc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c5bc0

// @f4 0x1429c5bc0
// `dynamic initializer for 'LootableChestKeyword_DO''   tesobjectcont.cpp:63
namespace f4m_1429c5bd0 {
extern unsigned char LootableChestKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LootableChestKeyword_DO();

void init_LootableChestKeyword_DO()
{
    BGSDefaultObject_ctor(LootableChestKeyword_DO_f, "LootableChestKeyword_DO", 4, "Keyword indicating that a container is a lootable chest and should be tracked as such.");
    atexit_f(destroy_LootableChestKeyword_DO);
}
}   // namespace f4m_1429c5bd0

// @f4 0x1429c5c00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c5c10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c5c10

// @f4 0x1429c5c20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c5c30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c5c30

// @f4 0x1429c5c40
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c5c50 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c5c50

// @f4 0x1429c5c60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c5c70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c5c70

// @f4 0x1429c5c80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c5c90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c5c90

// @f4 0x1429c5ca0
// `anonymous namespace'::`dynamic initializer for 'sContainerFactory''   tesobjectcont.cpp:67
namespace f4m_1429c5cb0 {
extern void* sContainerFactory_f;
extern void* DAT_142c7d378[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sContainerFactory();
int atexit_f(void (*apFunc)());

void init_sContainerFactory()
{
	IFormFactory_RegisterFormFactory(0x1f, &sContainerFactory_f);
	sContainerFactory_f = DAT_142c7d378;
	atexit_f(destroy_sContainerFactory);
}
}   // namespace f4m_1429c5cb0

// @f4 0x1429c5cd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c5ce0 {
extern float fBS2HkScaleSC_f;
extern NiPoint3 vBS2HkScaleSC_f;

// Sets all three components of a static point to the same value.
void bhkConvert_init_vBS2HkScaleSC() {
    vBS2HkScaleSC_f.x = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f.y = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f.z = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429c5ce0

// @f4 0x1429c5d00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c5d10 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3a94;
extern "C" float DAT_1458e3a98;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3a94 = v;
    DAT_1458e3a98 = v;
}
}   // namespace f4m_1429c5d10

// @f4 0x142b65030
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b65040 {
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
}   // namespace f4m_142b65040

// @f4 0x142b65090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b650a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b650a0

// @f4 0x142b650a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b650b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b650b0

// @f4 0x142b650b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142b650c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b650c0

// @f4 0x142b650c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b650d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b650d0

// @f4 0x142b650d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b650e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b650e0

// @f4 0x142b650e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b650f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b650f0

// @f4 0x142b650f0
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultTakeAllSound''
namespace f4m_142b65100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3a50;
void BGSDefaultObject_dtor(void *object);

void destroy_DefaultTakeAllSound() { BGSDefaultObject_dtor(&DAT_1458e3a50); }
}   // namespace f4m_142b65100

// @f4 0x142b65100
// `dynamic atexit destructor for 'LootableChestKeyword_DO''
namespace f4m_142b65110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LootableChestKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LootableChestKeyword_DO() { BGSDefaultObject_dtor(&LootableChestKeyword_DO_f); }
}   // namespace f4m_142b65110
