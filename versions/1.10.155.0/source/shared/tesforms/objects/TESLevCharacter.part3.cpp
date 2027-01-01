#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"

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
