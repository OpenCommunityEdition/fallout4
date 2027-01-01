#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"

// @f4 0x14031b690
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14031b6a0 {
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
}   // namespace f4m_14031b6a0

// @f4 0x14031b6b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14031b6c0 {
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
}   // namespace f4m_14031b6c0

// @f4 0x14031b6f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14031b700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14031b700

// @f4 0x14031b700
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031b710 {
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
}   // namespace f4m_14031b710

// @f4 0x14031b750
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031b760 {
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
}   // namespace f4m_14031b760

// @f4 0x14031b7c0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14031b7d0 {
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
}   // namespace f4m_14031b7d0

// @f4 0x14031b820
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14031b830 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14031b830;

class Checker_14031b830 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14031b830* a_item);  // 20
};

struct Callback_14031b830 {
    bool*              result;   // 00
    Checker_14031b830* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_14031b830* a_item);
};

uint32_t Callback_14031b830::lambda_8070c6ed_op_call(void* a_key, Item_14031b830* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14031b830

// @f4 0x14031b890
// TESLevCharacter::TESLevCharacter   teslevcharacter.cpp:46
namespace f4m_14031b8a0 {
// The three vtables the object installs.  src: RTTI
extern "C" char DAT_142c780a8[];  // ??_7TESLevCharacter@@6B@
extern "C" char DAT_142c783e8[];  // ??_7TESLevCharacter@@6BTESLeveledList@@@
extern "C" char DAT_142c78458[];  // ??_7TESLevCharacter@@6BBGSModelMaterialSwap@@@

// The three base initialisers.  src: reasoned name
void TESBoundAnimObject_ctor(void* aSelf);
void TESLeveledList_ctor(void* aBase);
void BGSModelMaterialSwap_ctor(void* aBase);
void TESForm_InitializeData(void* aSelf);
void TESForm_SetInitialized(void* aSelf, bool aFlag);

// Builds a leveled-character form.  src: RTTI
void* TESLevCharacter_ctor(void* self)
{
    TESBoundAnimObject_ctor(self);
    TESLeveledList_ctor((char*)self + 0x68);
    BGSModelMaterialSwap_ctor((char*)self + 0x98);
    *(void**)self = DAT_142c780a8;
    *(unsigned char*)((char*)self + 0x1A) = 0x2E;
    *(void**)((char*)self + 0x68) = DAT_142c783e8;
    *(void**)((char*)self + 0x98) = DAT_142c78458;
    TESForm_InitializeData(self);
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace f4m_14031b8a0

// @f4 0x14031b910
// TESLevCharacter::~TESLevCharacter   teslevcharacter.cpp:59
namespace f4m_14031b920 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	char pad70[0x28];
	void** pVtable98;
};
extern void* DAT_142c780a8[];
extern void* DAT_142c783e8[];
extern void* DAT_142c78458[];
void BGSModelMaterialSwap_dtor(void* apThis);
void TESLeveledList_dtor(void* apThis);
void TESBoundAnimObject_dtor(Object* apThis);

void TESLevCharacter_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c780a8;
	apThis->pVtable68 = DAT_142c783e8;
	apThis->pVtable98 = DAT_142c78458;
	BGSModelMaterialSwap_dtor(&apThis->pVtable98);
	TESLeveledList_dtor(&apThis->pVtable68);
	TESBoundAnimObject_dtor(apThis);
}
}   // namespace f4m_14031b920

// @f4 0x14031b970
// TESLevCharacter::Load   teslevcharacter.cpp:70
namespace f4m_14031b980 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};


struct EntryData { unsigned short level, reserved; unsigned form; unsigned short count; unsigned char chance,flags; };
struct ListEntry { void* form; void* ownership; };
struct ListData {
    void* entries; uint64_t global; void* conditionState; char conditions[0x13]; unsigned char flags,maxCount;
};
struct LeveledItem : ObjectForm {
    char boundState[0x48]; ListData list;
};
struct LoadableObject : LeveledItem, ModelComponent {
    bool TESLevCharacter_Load(PluginFile*);
};
extern ListEntry* plastload;
extern __declspec(thread) int32_t etMemContextS;
unsigned char TESFile_GetTESForm(PluginFile*);
void TESLeveledList_AllocateNewLeveledListArray(ListData*,unsigned char);
void TESLeveledList_SetChanceNone(ListData*,unsigned char);
void TESLeveledList_SetSpecialGlobal(ListData*,unsigned);
void BGSTypedFormValuePair_Load(void*,PluginFile*);
ListEntry* TESLeveledList_AddLeveledObject(ListData*,unsigned short,unsigned short,unsigned char,uint64_t,void*);
void MemoryManager_UpdateInitState(void*,int*);
void* MemoryManager_Allocate(void*,size_t,unsigned,bool);
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void* ContainerItemExtra_ctor(void*);
void ContainerItemExtra_Load(void*,PluginFile*);
void TESForm_LoadForm(LoadableObject*, PluginFile*);
void TESForm_SetInitialized(LoadableObject*, bool);
int32_t TESFile_GetTESChunk(PluginFile*);
bool TESFile_NextChunk(PluginFile*);
bool TESFile_GetChunkData(PluginFile*, void*, uint32_t);
void TESForm_LoadVMData(LoadableObject*, PluginFile*);
void TESModel_LoadModelChunk(ModelComponent*, PluginFile*);
void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void Template_Items_Load(void*, PluginFile*);
void TESForm_LoadSoundTagComponent(LoadableObject*, PluginFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kLLKC = 0x434b4c4c,
    kLVLD = 0x444c564c,
    kLVLF = 0x464c564c,
    kLVLM = 0x4d4c564c,
    kLVLG = 0x474c564c,
    kLVSG = 0x4753564c,
    kLLCT = 0x54434c4c,
    kLVLO = 0x4f4c564c,
    kCOED = 0x44454f43,
    kCTDA = 0x41445443,
    kLLOF = 0x464f4c4c
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool LoadableObject::TESLevCharacter_Load(PluginFile* file) {
    if(TESFile_GetTESForm(file)!=46) return false;
    TESForm_LoadForm(this,file);
    typedef void (*ReadComponent)(LoadableObject*, PluginFile*);
    typedef void (*SetEditorID)(LoadableObject*, const char*);
    typedef void* (*GetObjectTemplate)(LoadableObject*);
    do {
        switch(TESFile_GetTESChunk(file)) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
                case kMODC: {
            float colorRemap = 0.0f;
            TESFile_GetChunkData(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
                case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            TESModel_LoadModelChunk(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            MemoryManager_AutoScrapBuffer_ctor(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&text);
            context.Leave();
            break;
        }
                case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                Template_Items_Load(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            TESFile_GetChunkData(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kLLKC: BGSTypedFormValuePair_Load(&list.conditionState,file); break;
        case kLVLD: { unsigned char chance=0; TESFile_GetChunkData(file,&chance,1); TESLeveledList_SetChanceNone(&list,chance); break; }
        case kLVLF: TESFile_GetChunkData(file,&list.flags,1); break;
        case kLVLM: TESFile_GetChunkData(file,&list.maxCount,1); break;
        case kLVLG: { unsigned id=0; TESFile_GetChunkData(file,&id,4); list.global=id; break; }
        case kLVSG: { unsigned id=0; TESFile_GetChunkData(file,&id,4); TESLeveledList_SetSpecialGlobal(&list,id); break; }
        case kLLCT: case kLVLO: case kCOED: case kCTDA: case kLLOF:
            switch(TESFile_GetTESChunk(file)) {
            case kLLCT: { unsigned char count=0; TESFile_GetChunkData(file,&count,1); TESLeveledList_AllocateNewLeveledListArray(&list,count); break; }
            case kLVLO: {
                EntryData record={};
                TESFile_GetChunkData(file,&record,sizeof(record));
                if(file->formVersion<69) record.chance=0;
                plastload=TESLeveledList_AddLeveledObject(&list,record.level,record.count,record.chance,record.form,0);
                break;
            }
            case kCOED:
                if(plastload) {
                    AllocationContext allocation;
                    allocation.Enter(98);
                    if(DAT_1438cce00!=2) MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
                    void* memory=MemoryManager_Allocate(&DAT_1438cc980,24,0,false);
                    void* ownership=memory ? ContainerItemExtra_ctor(memory) : 0;
                    ContainerItemExtra_Load(ownership,file);
                    plastload->ownership=ownership;
                    allocation.Leave();
                }
                break;
            }
            break;
        }
    } while(TESFile_NextChunk(file));
    TESForm_SetInitialized(this,false);
    return true;
}
}   // namespace f4m_14031b980

// @f4 0x14031be80
// TESLevCharacter::Clone3D   teslevcharacter.cpp:139
namespace f4m_14031be90 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk01();

    long refCount;
};

void TESLevCharacter_Clone3D(void* unusedRdx, void* unusedRcx, RefCountedObject** handle)
{
    RefCountedObject* object = *handle;
    if (object != 0)
    {
        *handle = 0;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk01();
    }
}
}   // namespace f4m_14031be90

// @f4 0x14031beb0
// TESLevCharacter::UnClone3D   teslevcharacter.cpp:151
namespace f4m_14031bec0 {
// Does nothing (an empty override or callback).
void TESLevCharacter_UnClone3D()
{
}
}   // namespace f4m_14031bec0

// @f4 0x14031bec0
// TESLevCharacter::GetMaxLevelDifference   teslevcharacter.cpp:158
namespace f4m_14031bed0 {
// mov eax, dword ptr [rip -> DAT_1436e3770]. // src: reasoned name

extern "C" { extern int DAT_1436e3770; }

int TESLevCharacter_GetMaxLevelDifference(void)
{
    return DAT_1436e3770;
}
}   // namespace f4m_14031bed0

// @f4 0x14031bed0
// TESLevCharacter::GetCanContainFormsOfType   teslevcharacter.cpp:194
namespace f4m_14031bee0 {
// TESLevCharacter virtual slot 11: checks a value close to 0x2d. // src: RTTI (owner in pack.json)

struct TESLevCharacter {
    bool GetLevel(unsigned int value);
};

bool TESLevCharacter::GetLevel(unsigned int value)
{
    bool result = false;
    if ((value - 0x2d) <= 1)
        result = true;
    return result;
}
}   // namespace f4m_14031bee0

// @f4 0x14031bef0
// TESLevCharacter::SaveGame   teslevcharacter.cpp:167
namespace f4m_14031bf00 {
void TESForm_SaveGame(void*, void*);
void TESLeveledList_SaveGame(void*, void*);

void TESLevCharacter_SaveGame(void* apArg1, void* apArg2)
{
    TESForm_SaveGame(apArg1, apArg2);
    TESLeveledList_SaveGame((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031bf00

// @f4 0x14031bf30
// TESLevCharacter::LoadGame   teslevcharacter.cpp:175
namespace f4m_14031bf40 {
void TESForm_LoadGame(void*, void*);
void TESLeveledList_LoadGame(void*, void*);

void TESLevCharacter_LoadGame(void* apArg1, void* apArg2)
{
    TESForm_LoadGame(apArg1, apArg2);
    TESLeveledList_LoadGame((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031bf40

// @f4 0x14031bf70
// TESLevCharacter::Revert   teslevcharacter.cpp:183
namespace f4m_14031bf80 {
void TESForm_Revert(void*, void*);
void TESLeveledList_Revert(void*, void*);

void TESLevCharacter_Revert(void* apArg1, void* apArg2)
{
    TESForm_Revert(apArg1, apArg2);
    TESLeveledList_Revert((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031bf80

// @f4 0x14031bfc0
// <lambda_8bd7cb81ae05d411f3743146937bd484>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031bfd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8bd7cb81_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031bfd0

// @f4 0x14031c040
// <lambda_7d23d08486b88e334280c89d78f6af97>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031c050 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7d23d084_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031c050

// @f4 0x14031c0d0
// <lambda_2be00a2af33d220a1f6d5da48317cead>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031c0e0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2be00a2a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14031c0e0

// @f4 0x14031c0f0
// <lambda_2be00a2af33d220a1f6d5da48317cead>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14031c100 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2be00a2a(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14031c100

// @f4 0x14031c140
// <lambda_34809c826500081eb70470baa8509bea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031c150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34809c82_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14031c150

// @f4 0x14031c190
// <lambda_34809c826500081eb70470baa8509bea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14031c1a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34809c82(ManagedObject* const& object)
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
}   // namespace f4m_14031c1a0

// @f4 0x14031c230
// ConcreteFormFactory<TESLevCharacter,46>::ConcreteFormFactory<TESLevCharacter,46>   tesform.h:206
namespace f4m_14031c240 {
class TESForm;
class TESLevCharacter;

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
ConcreteFormFactory<TESLevCharacter, 46>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(46, this);
}
}   // namespace f4m_14031c240

// @f4 0x14031c2a0
// ConcreteFormFactory<TESLevCharacter,46>::~ConcreteFormFactory<TESLevCharacter,46>   tesform.h:207
namespace f4m_14031c2b0 {
class TESForm;
class TESLevCharacter;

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
ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(46);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14031c2b0

// @f4 0x14031c310
// ConcreteFormFactory<TESLevCharacter,46>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031c320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevCharacter;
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

ConcreteFormFactory<TESLevCharacter, 46>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevCharacter, 46>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031c320
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031c380
// ConcreteObjectFormFactory<TESLevCharacter,46,14,0>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031c390 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevCharacter;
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

ConcreteFormFactory<TESLevCharacter, 46>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevCharacter, 46>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031c390
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031c3f0
// TESLevCharacter::`scalar deleting destructor'
namespace f4m_14031c400 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x28];
    unsigned char m98; // +0x98
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c780a8[];
extern unsigned char DAT_142c783e8[];
extern unsigned char DAT_142c78458[];
extern unsigned char DAT_1438cc980[];
void* BGSModelMaterialSwap_dtor(Object2*, int);
void* TESLeveledList_dtor(void*);
void* TESBoundAnimObject_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESLevCharacter_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c780a8;
    apArg1->m68 = DAT_142c783e8;
    Object2* sub = (Object2*)&apArg1->m98;
    sub->m0 = DAT_142c78458;
    BGSModelMaterialSwap_dtor(sub, apArg2);
    TESLeveledList_dtor(&apArg1->m68);
    TESBoundAnimObject_dtor(apArg1);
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
}   // namespace f4m_14031c400

// @f4 0x14031c580
// ConcreteFormFactory<TESLevCharacter,46>::Create   tesform.h:210
namespace f4m_14031c590 {
class MemoryManager;
class TESLevCharacter;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESLevCharacter* TESLevCharacter_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESLevCharacter, static_cast<ENUM_FORM_ID>(46)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESLevCharacter* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESLevCharacter* ConcreteFormFactory<TESLevCharacter, static_cast<ENUM_FORM_ID>(46)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xd8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESLevCharacter_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14031c590

// @f4 0x14031c5d0
// ConcreteFormFactory<TESLevCharacter,46>::GetFormID   tesform.h:219
namespace f4m_14031c5e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevCharacter factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevCharacterFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2e);
}
}   // namespace f4m_14031c5e0

// @f4 0x14031c5e0
// ConcreteFormFactory<TESLevCharacter,46>::GetFormName   tesform.h:215
namespace f4m_14031c5f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031c5f0

// @f4 0x14031c5f0
// ConcreteObjectFormFactory<TESLevCharacter,46,14,0>::GetObjectCategory   tesform.h:235
namespace f4m_14031c600 {
// src: RTTI, virtual slot 6 of the ConcreteObjectFormFactory<VTESLevCharacter> vtable; a no-op stub that always returns zero.
int ConcreteObjectFormFactory_GetObjectCategory()
{
    return 0;
}
}   // namespace f4m_14031c600

// @f4 0x14031c600
// ConcreteObjectFormFactory<TESLevCharacter,46,14,0>::GetObjectName   tesform.h:233
namespace f4m_14031c610 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031c610

// @f4 0x14031c610
// ConcreteObjectFormFactory<TESLevCharacter,46,14,0>::GetObjectType   tesform.h:234
namespace f4m_14031c620 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevCharacter factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevCharacterFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xe);
}
}   // namespace f4m_14031c620

// @f4 0x1429c3e70
// `dynamic initializer for 'TESLevCharacter::iLevCharLevelDifferenceMax''   teslevcharacter.cpp:41
namespace f4m_1429c3e80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESLevCharacter_iLevCharLevelDifferenceMax[];
void SettingT_InitCollection();
void destroy_iLevCharLevelDifferenceMax();
int atexit_f(void (*callback)());

// src: string iLevCharLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevCharLevelDifferenceMax() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESLevCharacter_iLevCharLevelDifferenceMax);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLevCharLevelDifferenceMax);
}
}   // namespace f4m_1429c3e80

// @f4 0x1429c3ed0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c3ee0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c3ee0

// @f4 0x1429c3ef0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c3f00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c3f00

// @f4 0x1429c3f10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c3f20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c3f20

// @f4 0x1429c3f20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c3f30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c3f30

// @f4 0x1429c3f40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c3f50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c3f50

// @f4 0x1429c3f60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c3f70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c3f70

// @f4 0x1429c3f80
// `anonymous namespace'::`dynamic initializer for 'sLeveledCharacterFactory''   teslevcharacter.cpp:38
namespace f4m_1429c3f90 {
extern void* sLeveledCharacterFactory_f;
extern void* DAT_142c78508[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLeveledCharacterFactory();
int atexit_f(void (*apFunc)());

void init_sLeveledCharacterFactory()
{
	IFormFactory_RegisterFormFactory(0x2e, &sLeveledCharacterFactory_f);
	sLeveledCharacterFactory_f = DAT_142c78508;
	atexit_f(destroy_sLeveledCharacterFactory);
}
}   // namespace f4m_1429c3f90

// @f4 0x142b64150
// `dynamic atexit destructor for 'TESLevCharacter::iLevCharLevelDifferenceMax''
namespace f4m_142b64160 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLevCharLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESLevCharacter_iLevCharLevelDifferenceMax;

void SettingDestructor_iLevCharLevelDifferenceMax()
{
    TESLevCharacter_iLevCharLevelDifferenceMax = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESLevCharacter_iLevCharLevelDifferenceMax);

    Setting_dtor(&TESLevCharacter_iLevCharLevelDifferenceMax);
}
}   // namespace f4m_142b64160
