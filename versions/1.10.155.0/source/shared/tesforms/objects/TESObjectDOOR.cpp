#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x14033ac30
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14033ac40 {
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
}   // namespace f4m_14033ac40

// @f4 0x14033ac50
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14033ac60 {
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
}   // namespace f4m_14033ac60

// @f4 0x14033ac90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14033aca0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14033aca0

// @f4 0x14033aca0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14033acb0 {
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
}   // namespace f4m_14033acb0

// @f4 0x14033acf0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14033ad00 {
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
}   // namespace f4m_14033ad00

// @f4 0x14033ad60
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14033ad70 {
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
}   // namespace f4m_14033ad70

// @f4 0x14033adc0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14033add0 {
struct Item;

// Item test; slot 4 reports whether an item passes.
class ItemCheck
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual bool Passes(Item* item);
};

// Visitor that folds an item check over every item into one result.
struct AllItemsPassVisitor
{
    bool* result;      // 0x00
    ItemCheck* check;  // 0x08

    int lambda_8070c6ed_op_call(void* unused, Item* item);
};

// Clears the result when an item fails; always continues the visit.
int AllItemsPassVisitor::lambda_8070c6ed_op_call(void* unused, Item* item)
{
    if (item)
    {
        *result &= check->Passes(item);
    }
    return 1;
}
}   // namespace f4m_14033add0

// @f4 0x14033ae00
// DoorLockpick::RegisterSink   tesobjectdoor.cpp:160
namespace f4m_14033ae10 {
struct Object;
struct Owner;
Owner* DoorLockpick_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DoorLockpick_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(DoorLockpick_QEventSource(object), object);
}
}   // namespace f4m_14033ae10

// @f4 0x14033ae30
// DoorLockpick::UnregisterSink   tesobjectdoor.cpp:165
namespace f4m_14033ae40 {
struct Object;
struct Owner;
Owner* DoorLockpick_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DoorLockpick_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(DoorLockpick_QEventSource(object), object);
}
}   // namespace f4m_14033ae40

// @f4 0x14033ae60
// TESObjectDOOR::TESObjectDOOR   tesobjectdoor.cpp:183
namespace f4m_14033ae70 {
uint64_t TESBoundAnimObject_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t BGSDestructibleObjectForm_ctor(uint64_t);
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BGSNativeTerminalForm_ctor(uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c790c8[];
extern unsigned char DAT_142c7d5c8[];
extern unsigned char DAT_142c7d908[];
extern unsigned char DAT_142c7d958[];
extern unsigned char DAT_142c7d9b8[];
extern unsigned char DAT_142c7d9f8[];
extern unsigned char DAT_142c7da28[];
extern unsigned char DAT_142c7da70[];
extern unsigned char DAT_142c7da98[];

uint64_t TESObjectDOOR_ctor(uint64_t arg1)
{
    TESBoundAnimObject_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    BGSLocalizedString_ctor(arg1 + 0x70);
    BGSModelMaterialSwap_ctor(arg1 + 0x78);
    BGSDestructibleObjectForm_ctor(arg1 + 0xb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c790c8);
    BGSKeywordForm_ctor(arg1 + 0xd0);
    BGSNativeTerminalForm_ctor(arg1 + 0xf0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7d5c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c7d908);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c7d958);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c7d9b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c7d9f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c7da28);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c7da70);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c7da98);
    BGSLocalizedString_ctor(arg1 + 0x108);
    BGSLocalizedString_ctor(arg1 + 0x110);
    BSTArrayHeapAllocator_ctor(arg1 + 0x138);
    BSTArrayBase_ctor(arg1 + 0x148);
    *reinterpret_cast<uint64_t*>(arg1 + 0x118) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x120) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x130) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x20;
    return arg1;
}
}   // namespace f4m_14033ae70

// @f4 0x14033afb0
// TESObjectDOOR::~TESObjectDOOR   tesobjectdoor.cpp:192
namespace f4m_14033afc0 {
extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c790c8[];
extern uint8_t DAT_142c7d5c8[];
extern uint8_t DAT_142c7d908[];
extern uint8_t DAT_142c7d958[];
extern uint8_t DAT_142c7d9b8[];
extern uint8_t DAT_142c7d9f8[];
extern uint8_t DAT_142c7da28[];
extern uint8_t DAT_142c7da70[];
extern uint8_t DAT_142c7da98[];
extern void BGSModelMaterialSwap_dtor(uint64_t);
extern void BGSDestructibleObjectForm_dtor(uint64_t);
extern void BGSKeywordForm_dtor(uint64_t);
extern void TESBoundAnimObject_dtor(uint64_t);
extern void TESObjectDOOR_ClearData(void);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSFixedStringCS_dtor(uint64_t);

void TESObjectDOOR_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c7d5c8);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c7d908);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c7d958);
  argument1[0x17] = reinterpret_cast<uint64_t>(DAT_142c7d9b8);
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c7d9f8);
  argument1[0x1a] = reinterpret_cast<uint64_t>(DAT_142c7da28);
  argument1[0x1b] = reinterpret_cast<uint64_t>(DAT_142c7da70);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c7da98);
  TESObjectDOOR_ClearData();
  if (argument1[0x27] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x27));
    *(uint32_t *)(argument1 + 0x29) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x29));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x27));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0x22));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0x21));
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  BGSKeywordForm_dtor((uint64_t)(argument1 + 0x1a));
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c790c8);
  BGSDestructibleObjectForm_dtor((uint64_t)(argument1 + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(argument1 + 0xf));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  TESBoundAnimObject_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14033afc0

// @f4 0x14033b100
// TESObjectDOOR::InitializeData   tesobjectdoor.cpp:199
namespace f4m_14033b110 {
// Sets a door form's data to its defaults: no sounds, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (TESObjectDOOR)
class TESObjectDOOR
{
public:
    void TESObjectDOOR_InitializeData();

    unsigned char unknown000[0x118];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* loopSound;
    int8_t flags;
};

void TESObjectDOOR::TESObjectDOOR_InitializeData()
{
    openSound = 0;
    closeSound = 0;
    loopSound = 0;
    flags = 0;
}
}   // namespace f4m_14033b110

// @f4 0x14033b240
// TESObjectDOOR::Load   tesobjectdoor.cpp:312
namespace f4m_14033b250 {
extern void* DAT_142c496c8[];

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

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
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

struct BoundDoor : ObjectForm { char boundData[0x48]; };
struct Destructible { void** dispatch; void* data; void* flags; };
struct DestinationArray : BSTArrayHeapAllocator, BSTArrayBase
{

};

struct Door : BoundDoor, FullNameComponent, ModelComponent, Destructible
{
    char keywordData[0x28];
    uint64_t terminal;
    uint64_t openingState;
    const char* openText;
    const char* closeText;
    uint64_t openSound, closeSound, loopSound;
    unsigned char flags;
    DestinationArray destinations;
    bool TESObjectDOOR_Load(PluginFile*);
};
extern __declspec(thread) int32_t etMemContextS;
unsigned char TESFile_GetTESForm(PluginFile*);
void BGSLocalizedString_LoadChunk(void*,PluginFile*);
void BGSKeywordForm_Load(void*,PluginFile*);
void BGSDestructibleObjectForm_LoadChunk(Destructible*,PluginFile*);
void TESForm_LoadForm(Door*, PluginFile*);
void TESForm_SetInitialized(Door*, bool);
int32_t TESFile_GetTESChunk(PluginFile*);
bool TESFile_NextChunk(PluginFile*);
bool TESFile_GetChunkData(PluginFile*, void*, uint32_t);
void TESForm_LoadVMData(Door*, PluginFile*);
void TESModel_LoadModelChunk(ModelComponent*, PluginFile*);
void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void TESFullName_LoadFullNameChunk(FullNameComponent*, PluginFile*);
void Template_Items_Load(void*, PluginFile*);
void TESForm_LoadSoundTagComponent(Door*, PluginFile*);
enum SubrecordType
{
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODS = 0x53444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kDAMC = 0x434d4144,
    kVMAD = 0x44414d56,
    kEDID = 0x44494445,
    kOBND = 0x444e424f,
    kDSTD = 0x44545344,
    kOBTE = 0x4554424f,
    kFULL = 0x4c4c5546,
    kOBML = 0x4c4d424f,
    kANAM = 0x4d414e41,
    kBNAM = 0x4d414e42,
    kCNAM = 0x4d414e43,
    kFNAM = 0x4d414e46,
    kONAM = 0x4d414e4f,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kNTRM = 0x4d52544e,
    kPTRN = 0x4e525450,
    kOBLT = 0x544c424f,
    kSTCP = 0x50435453,
    kDEST = 0x54534544,
    kKSIZ = 0x5a49534b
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

bool Door::TESObjectDOOR_Load(PluginFile* file)
{
    AllocationContext allocation;
    allocation.Enter(98);
    if (TESFile_GetTESForm(file) != 32) {
        allocation.Leave();
        return false;
    }
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);

    int32_t chunk = TESFile_GetTESChunk(file);

    typedef void (*ReadComponent)(Door*, PluginFile*);
    typedef void (*SetEditorID)(Door*, const char*);
    typedef void* (*GetObjectTemplate)(Door*);
    while (chunk) {
        switch (chunk) {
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
        case kFULL:
            TESFullName_LoadFullNameChunk(static_cast<FullNameComponent*>(this), file);
            break;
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

        case kANAM: {
            uint32_t id = 0;
            TESFile_GetChunkData(file, &id, sizeof(id));
            closeSound = id;
            break;
        }
        case kBNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData(file, &id, sizeof(id));
            loopSound = id;
            break;
        }
        case kSNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData(file, &id, sizeof(id));
            openSound = id;
            break;
        }
        case kNTRM: {
            uint32_t id = 0;
            TESFile_GetChunkData(file, &id, sizeof(id));
            terminal = id;
            break;
        }

        case kTNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData(file, &id, sizeof(id));
            uint64_t destination = id;
            DestinationArray& array = destinations;
            uint32_t slot;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
                slot = array.AddUninitialized(allocator, array.capacity, sizeof(destination));
                // Target temporary allocator teardown resets its base dispatch.
                *reinterpret_cast<void***>(&allocator)=DAT_142c496c8;
            }
            new (static_cast<uint64_t*>(array.data) + slot) uint64_t(destination);
            break;
        }
        case kFNAM:
            TESFile_GetChunkData(file, &flags, sizeof(flags));
            break;
        case kONAM:
            BGSLocalizedString_LoadChunk(&openText, file);
            break;
        case kCNAM:
            BGSLocalizedString_LoadChunk(&closeText, file);
            break;
        case kDAMC:
        case kDSTD:
        case kDEST:
            BGSDestructibleObjectForm_LoadChunk(static_cast<Destructible*>(this), file);
            break;
        case kKSIZ:
            BGSKeywordForm_Load(keywordData, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    allocation.Leave();
    return true;
}
}   // namespace f4m_14033b250

// @f4 0x14033c9a0
// TESObjectDOOR::GetActivateText   tesobjectdoor.cpp:1230
namespace f4m_14033c9b0 {
struct BSFixedString14033c9b0 {
    const char* text;                        
};

struct BSString14033c9b0 {
    uint64_t unk00;                          
};

struct Door14033c9b0 {
    uint8_t unk00[0x108];                    
    BSFixedString14033c9b0 name1;            
    BSFixedString14033c9b0 name2;            
    uint8_t unk118[0x18];                    
    uint8_t flags;                           
};

struct Refr14033c9b0 {
    uint8_t unk00[0x100];                    
    void* form;                              
};

struct DoorTeleport14033c9b0 {
    uint64_t unk00;                          
};

struct LockData14033c9b0 {
    uint8_t unk00[0x14];                     
    uint32_t flag;                           
    uint8_t unk18[0x58];                     
    BSFixedString14033c9b0 localized;        
};

struct Lock14033c9b0 {
    uint64_t unk00;                          
    LockData14033c9b0* data;                 
    uint8_t flags;                           
};

struct ExtraLock14033c9b0 {
    uint8_t unk00[0x18];                     
    Lock14033c9b0* lock;                     
};

struct Actor14033c9b0 {
    uint64_t unk00;                          
};

struct LocalizedName14033c9b0 {
    uint64_t unk00;                          
};

struct BGSLocalizedString14033c9b0 {
    uint64_t unk00;                          
};

struct LockLevelEntry14033c9b0 {
    uint64_t unk00;                          
    const char* label;                       
};

extern const char* DAT_14372fba8;
extern const char* DAT_14372fbc0;
extern const char* DAT_14372fb90;
extern Actor14033c9b0* pPlayer;
extern LockLevelEntry14033c9b0* pLockLevelNames[];
extern const char DAT_142c77450;
extern const char DAT_142c77458;
extern const char DAT_142c72c24;

bool TESObjectREFR_GetInaccessible(const Refr14033c9b0* refr);
bool BGSLocalizedString_QEmpty(const BSFixedString14033c9b0* str);
const char* BGSLocalizedString_QString(const BSFixedString14033c9b0* str);
DoorTeleport14033c9b0* TESObjectREFR_GetTeleport(const Refr14033c9b0* refr);
ExtraLock14033c9b0* TESObjectREFR_GetExtraLock(Refr14033c9b0* refr);
Lock14033c9b0* TESObjectREFR_GetLock(const Refr14033c9b0* refr);
bool TESObjectDOOR_CanActorIgnoreLock(Refr14033c9b0* refr, Actor14033c9b0* actor, bool first, bool second);
int REFR_LOCK_GetLockLevel(const Lock14033c9b0* lock, const Refr14033c9b0* refr);
char const* const* ExtraDataList_GetTeleportName(void* form);
void BSFixedStringCS_ctor(LocalizedName14033c9b0* name, char const* const* strings);
uint32_t BGSLocalizedString_QLength(const LocalizedName14033c9b0* name);
const BGSLocalizedString14033c9b0& DoorTeleportData_GetTeleportCellMapName(const DoorTeleport14033c9b0* teleport);
void BSFixedStringCS_op_assign(LocalizedName14033c9b0* name, const BGSLocalizedString14033c9b0& source);
bool REFR_LOCK_IsInaccessible(int level);
bool TESObjectREFR_HasObjectId(Actor14033c9b0* actor, uint32_t flag, bool check);
void BSFixedStringCS_dtor(LocalizedName14033c9b0* name);
uint32_t BGSOpenCloseForm_GetOpenState(Refr14033c9b0* refr);
const char* TESObjectREFR_GetDisplayFullName(Refr14033c9b0* refr);
int BSStringT_SPrintF(BSString14033c9b0* out, const char* format, ...);

bool TESObjectDOOR_GetActivateText(Door14033c9b0* door, Refr14033c9b0* refr, BSString14033c9b0* result)
{
    if (!TESObjectREFR_GetInaccessible(refr)) {
        const char* name1 = BGSLocalizedString_QEmpty(&door->name1)
            ? DAT_14372fba8
            : BGSLocalizedString_QString(&door->name1);
        const char* name2 = BGSLocalizedString_QEmpty(&door->name2)
            ? DAT_14372fbc0
            : BGSLocalizedString_QString(&door->name2);

        DoorTeleport14033c9b0* teleport = TESObjectREFR_GetTeleport(refr);
        ExtraLock14033c9b0* extraLock = TESObjectREFR_GetExtraLock(refr);
        Lock14033c9b0* lock;
        if (extraLock) {
            extraLock = TESObjectREFR_GetExtraLock(refr);
            lock = extraLock->lock;
        } else {
            lock = TESObjectREFR_GetLock(refr);
        }

        bool showLock = lock != 0 && (lock->flags & 1) != 0
            && !TESObjectDOOR_CanActorIgnoreLock(refr, pPlayer, true, true);
        int lockLevel = lock ? REFR_LOCK_GetLockLevel(lock, refr) : 9;

        if (teleport) {
            if ((door->flags & 0x40) == 0) {
                LocalizedName14033c9b0 localizedName;
                BSFixedStringCS_ctor(&localizedName, ExtraDataList_GetTeleportName(refr->form));
                if (BGSLocalizedString_QLength(&localizedName) == 0)
                    BSFixedStringCS_op_assign(&localizedName, DoorTeleportData_GetTeleportCellMapName(teleport));

                if (showLock) {
                    if (REFR_LOCK_IsInaccessible(lockLevel)) {
                        const char* label = pLockLevelNames[lockLevel]->label;
                        BSStringT_SPrintF(result, &DAT_142c77450,
                            BGSLocalizedString_QString((const BSFixedString14033c9b0 *)(&localizedName)), label);
                    } else {
                        const char* lockText;
                        if (lock->data && TESObjectREFR_HasObjectId(pPlayer, lock->data->flag, true))
                            lockText = BGSLocalizedString_QString(&lock->data->localized);
                        else
                            lockText = pLockLevelNames[lockLevel]->label;
                        BSStringT_SPrintF(result, &DAT_142c77458,
                            BGSLocalizedString_QString((const BSFixedString14033c9b0 *)(&localizedName)), DAT_14372fb90, lockText);
                    }
                } else {
                    BSStringT_SPrintF(result, &DAT_142c72c24,
                        BGSLocalizedString_QString((const BSFixedString14033c9b0 *)(&localizedName)), name1);
                }
                BSFixedStringCS_dtor(&localizedName);
            }
        } else {
            uint32_t kind = BGSOpenCloseForm_GetOpenState(refr);
            if (showLock) {
                if (REFR_LOCK_IsInaccessible(lockLevel)) {
                    const char* label = pLockLevelNames[lockLevel]->label;
                    BSStringT_SPrintF(result, &DAT_142c77450, TESObjectREFR_GetDisplayFullName(refr), label);
                } else {
                    const char* lockText;
                    if (lock->data && TESObjectREFR_HasObjectId(pPlayer, lock->data->flag, true))
                        lockText = BGSLocalizedString_QString(&lock->data->localized);
                    else
                        lockText = pLockLevelNames[lockLevel]->label;
                    BSStringT_SPrintF(result, &DAT_142c77458, TESObjectREFR_GetDisplayFullName(refr), DAT_14372fb90, lockText);
                }
            } else {
                uint32_t adjustedKind = kind - 1;
                if (adjustedKind > 1) {
                    BSStringT_SPrintF(result, &DAT_142c72c24, TESObjectREFR_GetDisplayFullName(refr), name1);
                } else {
                    BSStringT_SPrintF(result, &DAT_142c72c24, TESObjectREFR_GetDisplayFullName(refr), name2);
                }
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14033c9b0

// @f4 0x14033cd20
// TESObjectDOOR::HandlePlayerTeleport   tesobjectdoor.cpp:1460
#pragma push_macro("ConstructEventSource")
#pragma push_macro("NotifyQuickContainer")
namespace f4m_14033cd30 {
class TESObjectREFR;
extern const unsigned BSUntypedPointerHandle_hNull;
class TESObjectDOOR;
class TESWorldSpace {
public:
  bool CantTravelFrom() const;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned short sCellFlags;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
};
class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  unsigned hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
  TESObjectCELL *GetTeleportCell();
  TESWorldSpace *GetTeleportWorldSpace();
  const NiPoint3 &GetTeleportPosition();
  const NiPoint3 &GetTeleportRotation();
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    long refs = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(refs & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x88];
  TESObjectCELL *parentCell;
  char transform[0x20];
  TESForm *objectReference;
  bool GetInterior() const;
  TESWorldSpace *GetWorldspace();
  DoorTeleportData *GetTeleport() const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

extern const NiPoint3 NiPoint3_ZERO;
extern const unsigned BSUntypedPointerHandle_hNull;
struct PLAYER_TARGET_LOC {
  TESWorldSpace *pWorld;
  TESObjectCELL *pInterior;
  DoorTeleportData *pTransitionTel;
  NiPoint3 Location, Angle;
  TESObjectREFR *pWalkThroughDoor;
  void (*pfnArrivalFunc)(__int64);
  __int64 iArrivalFuncData;
  ObjectRefHandle hFurnitureRef, hFastTravelMarker;
  float fFastTravelDist;
  bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition,
      bIsValid;
  PLAYER_TARGET_LOC() { Reset(); }
  void Reset() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    Location = NiPoint3_ZERO;
    Angle = NiPoint3_ZERO;
    hFurnitureRef.iBits = BSUntypedPointerHandle_hNull;
    hFastTravelMarker.iBits = BSUntypedPointerHandle_hNull;
    fFastTravelDist = 0;
    bResetWeather = false;
    bAllowAutoSave = true;
    bSkyTransition = false;
    bIsValid = false;
    bPreventLoadMenu = false;
  }
};
class AIProcess {
public:
  void SetDoorActivated(ObjectRefHandle, bool);
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x218];
  AIProcess *currentProcess;
  char playerData[0xaf4];
  unsigned char bInsideMemoryHUDMode : 1, bXPSyncedWithHUDNotification : 1,
      bTravelUseDoor : 1, bTransporting : 1;
  void HaveFollowersRecheckPackages();
  void RequestPositionPlayer(const PLAYER_TARGET_LOC &);
};
struct ClearQuickContainerEvent {
  bool clear;
};
struct GlobalEvent {
  char singletonBase[16];
  char source;
};
extern GlobalEvent *DAT_1458e3c50, DAT_1458e3c60;
extern GlobalEvent *DAT_1458cec18;
#define ConstructEventSource BSTGlobalEvent_EventSource_ctor
extern GlobalEvent *ConstructEventSource(GlobalEvent *, void *);
#define NotifyQuickContainer BSTEventSource_Notify
extern void NotifyQuickContainer(void *, const ClearQuickContainerEvent &);
struct WorldState {
  char cellState[0x217];
  bool enteringInterior;
};
extern WorldState *DAT_1458cee98;
extern bool bStaticWasInInterior;
extern PlayerCharacter *pPlayer;
extern __declspec(thread) unsigned etMemContextS;

struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~AutoMemContext() { etMemContextS = previous; }
};
class TESObjectDOOR : public TESForm {
public:
  void HandlePlayerTeleport(ObjectRefHandle) throw();
  static void DoorTeleportPlayerArrivalCallback(__int64);
};

// src: PC_PDB_2019 0x14033cd30
void TESObjectDOOR::HandlePlayerTeleport(
    ObjectRefHandle ahActivatedDoor) throw() {
  AutoMemContext context(102);
  NiPointer<TESObjectREFR> resolved;
  RefrHandles::GetSmartPointer(ahActivatedDoor, resolved);
  TESObjectREFR *spdoorref = resolved.m_pObject;
  if (spdoorref) {
    if (spdoorref->objectReference == this) {
      if (!pPlayer->GetInterior() &&
          !pPlayer->GetWorldspace()->CantTravelFrom())
        pPlayer->currentProcess->SetDoorActivated(ahActivatedDoor, false);
      pPlayer->bTransporting = true;
      pPlayer->HaveFollowersRecheckPackages();
      ClearQuickContainerEvent event = {};
      if (!DAT_1458e3c50)
        DAT_1458e3c50 =
            ConstructEventSource(&DAT_1458e3c60, &DAT_1458cec18->source);
      NotifyQuickContainer(&DAT_1458e3c50->source, event);
      DoorTeleportData *teleport = spdoorref->GetTeleport();
      if (teleport) {
        TESObjectCELL *interior = teleport->GetTeleportCell();
        TESWorldSpace *world = teleport->GetTeleportWorldSpace();
        PLAYER_TARGET_LOC loc;
        loc.bIsValid = true;
        loc.Location = teleport->GetTeleportPosition();
        loc.Angle = teleport->GetTeleportRotation();
        loc.bResetWeather = false;
        loc.pfnArrivalFunc = DoorTeleportPlayerArrivalCallback;
        loc.iArrivalFuncData = reinterpret_cast<__int64>(spdoorref);
        if (interior && interior->IsInterior()) {
          loc.pInterior = interior;
          DAT_1458cee98->enteringInterior = true;
        } else
          loc.pWorld = world;
        unsigned char flags = teleport->cFlags;
        bool prevent = (flags & 2) != 0, sky = (flags & 4) != 0;
        loc.bSkyTransition = sky;
        loc.bPreventLoadMenu = prevent;
        loc.bAllowAutoSave = prevent ^ true;
        pPlayer->RequestPositionPlayer(loc);
        bStaticWasInInterior = pPlayer->parentCell &&
                        pPlayer->parentCell->IsInterior();
      }
      pPlayer->bTransporting = false;
    }
  }
}
}   // namespace f4m_14033cd30
#pragma pop_macro("ConstructEventSource")
#pragma pop_macro("NotifyQuickContainer")

// @f4 0x14033d000
// TESObjectDOOR::CalculateDoFavor   tesobjectdoor.cpp:530
namespace f4m_14033d010 {
class Actor;
class TESBoundObject;
class DoorTeleportData;
class BGSDialogueBranch;
class ActorValueInfo;
enum LOCK_LEVEL : int { KeyRequired = 4 };
enum PACKAGE_OBJECT_TYPE : int { AnyPackageObject };
enum COMMAND_REFUSAL_TYPE : int { CommandAccepted, RefuseTeleport, CannotUseDoor, RefuseCrime };
struct REFR_LOCK;
class TESObjectREFR {
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor*, bool, bool) const;
};
struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESBoundObject* pKey;
    unsigned char cFlags;
    LOCK_LEVEL GetLockLevel(TESObjectREFR*) const;
    int GetLevel(TESObjectREFR*) const;
};
enum DIALOGUE_TYPE { CommandDialogue = 4 };
enum DIALOGUE_SUBTYPE { RefuseAction = 20, RefuseOwned = 22 };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
    void SetPCapLineFired(bool);
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class ActorValue {
public:
    char beforeLockpicking[0x138];
    ActorValueInfo* pLOCKPICKING;
};
template<class T> struct BSTSingletonImplicit { static T& QInstance(); };
struct RACE_DATA {
    char attributes[0x20];
    unsigned iFlags;
    bool GetFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class TESRace {
public:
    char raceForm[0x180];
    RACE_DATA Data;
};
class Actor {
public:
    char referenceBases[0x58];
    ActorValueOwner values;
    char processState[0x300 - 0x60];
    AIProcess* pCurrentProcess;
    char actorData[0x418 - 0x308];
    TESRace* pRace;
    bool HasObjects(TESBoundObject*, PACKAGE_OBJECT_TYPE, int, unsigned, PACKAGE_OBJECT_TYPE&) const;
};
extern const float DAT_142c49180;
extern TESObjectREFR* pPlayer;
extern TESBoundObject* pLockpick;

class TESObjectDOOR {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                   float afMoralityMult) const;
};

// src: PC_PDB_2019 0x14033d010
COMMAND_REFUSAL_TYPE TESObjectDOOR::CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                       float afMoralityMult) const {
    COMMAND_REFUSAL_TYPE eUseItem = CommandAccepted;
    DoorTeleportData* teleport = apItemActivated->GetTeleport();
    REFR_LOCK* lock = apItemActivated->GetLock();
    if (apActor->pRace->Data.GetFlag(20)) {
        eUseItem = CannotUseDoor;
    } else if (lock && (lock->cFlags & 1)) {
        if (abOwned && afMoralityMult > DAT_142c49180) {
            apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseOwned, pPlayer, 0, false, false, true, false);
            eUseItem = RefuseCrime;
            goto done;
        }
        PACKAGE_OBJECT_TYPE matchId = AnyPackageObject;
        if (!lock->pKey || apActor->HasObjects(lock->pKey, AnyPackageObject, 1, 0, matchId) ||
            lock->GetLockLevel(apItemActivated) != KeyRequired) {
            if (apItemActivated->IsAnOwner(apActor, true, true))
                goto done;
            if (apActor->HasObjects(pLockpick, AnyPackageObject, 1, 0, matchId)) {
                const ActorValueInfo& lockpicking = *BSTSingletonImplicit<ActorValue>::QInstance().pLOCKPICKING;
                float skill = apActor->values.GetActorValue(lockpicking);
                if (skill >= lock->GetLevel(apItemActivated))
                    goto done;
            }
        }
        eUseItem = CannotUseDoor;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    } else if (teleport) {
        eUseItem = RefuseTeleport;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    }
done:
    return eUseItem;
}
}   // namespace f4m_14033d010

// @f4 0x14033d270
// TESObjectDOOR::HandleOpenStart   tesobjectdoor.cpp:1319
namespace f4m_14033d280 {
class Arg1;
struct Object;
struct Type2_e0;

class Arg1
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0xc];
	unsigned int u14;
	char pad18[0xc8];
	Type2_e0* pe0;
};

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

struct Type2_e0
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pPlayer;
unsigned __int64 TESObjectREFR_GetTeleport(Arg1*);
unsigned char PlayerCharacter_IsSleepingorResting(unsigned __int64);
void TESObjectREFR_PlayOneShotSoundAtRef(Arg1*, unsigned __int64);
unsigned __int64 BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(unsigned int, unsigned char);

void TESObjectDOOR_HandleOpenStart(Object* apThis, Arg1* apArg1, void*, unsigned char auiArg3)
{
	if (apArg1)
	{
	unsigned __int64 r0 = TESObjectREFR_GetTeleport(apArg1);
	unsigned __int64 v2;
	v2 = r0;
	if (!r0)
	{
	if (!(unsigned char)((unsigned char)auiArg3))
	{
	if (apThis->u50)
	{
	unsigned char r1 = PlayerCharacter_IsSleepingorResting(pPlayer);
	if (!(unsigned char)r1)
	{
	TESObjectREFR_PlayOneShotSoundAtRef(apArg1, apThis->u50);
	}
	}
	}
	unsigned __int64 r3 = apArg1->V140();
	unsigned __int64 v1;
	v1 = r3;
	if (r3)
	{
	unsigned __int64 v0;
	v0 = (unsigned __int64)apArg1->pe0;
	if (!((unsigned char)(apArg1->pe0->u10 >> 4) & 1))
	{
	unsigned __int64 r4 = BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(apArg1->u14, 1);
	v0 = r4;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	}
}
}   // namespace f4m_14033d280

// @f4 0x14033d490
// TESObjectDOOR::HandleCloseStart   tesobjectdoor.cpp:1341
namespace f4m_14033d4a0 {
extern "C" void* TESObjectREFR_GetTeleport(void* self);
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);
extern "C" void TESObjectREFR_PlayOneShotSoundAtRef(void* self, void* arg);
extern "C" void* pPlayer;

struct Cls_14033d4a0 {
    uint8_t unk00[0x58];
    void* ptr58;
};

extern "C" void TESObjectDOOR_HandleCloseStart(Cls_14033d4a0* self, void* arg, uint8_t flag, uint8_t flag2)
{
    if (flag2 != 0) {
        return;
    }
    if (self->ptr58 != nullptr && arg != nullptr) {
        if (TESObjectREFR_GetTeleport(arg) == nullptr) {
            if (!PlayerCharacter_IsSleepingorResting(pPlayer)) {
                TESObjectREFR_PlayOneShotSoundAtRef(arg, self->ptr58);
            }
        }
    }
}
}   // namespace f4m_14033d4a0

// @f4 0x14033ded0
// TESObjectDOOR::CanActorIgnoreLock   tesobjectdoor.cpp:1621
namespace f4m_14033dee0 {
struct ObjectReference;
struct Actor;
typedef std::aligned_storage<0x40, 8>::type InteractionContext;

void DoorLock_ctor(InteractionContext* context, ObjectReference* object);
bool TESObjectDOOR_CanActorIgnoreLock_2(InteractionContext* context, Actor* actor, ObjectReference* object,
                   bool allowInteraction, bool notify);

struct ObjectReference {
    bool TESObjectDOOR_CanActorIgnoreLock(Actor* actor, bool allowInteraction, bool notify);
};

bool ObjectReference::TESObjectDOOR_CanActorIgnoreLock(Actor* actor, bool allowInteraction, bool notify)
{
    InteractionContext context;
    DoorLock_ctor(&context, this);
    return TESObjectDOOR_CanActorIgnoreLock_2(&context, actor, this, allowInteraction, notify);
}
}   // namespace f4m_14033dee0

// @f4 0x14033df60
// TESObjectDOOR::CanActorOpenDoor   tesobjectdoor.cpp:1645
namespace f4m_14033df70 {
extern "C" void DoorLock_ctor(void* self, void* src);
extern "C" void DoorLock_CanActorUnlockDoorLock(void* self, void* a, void* b, void* c);

extern "C" void TESObjectDOOR_CanActorOpenDoor(void* a, void* b, void* c)
{
    uint8_t buf[0x40];
    DoorLock_ctor(buf, a);
    DoorLock_CanActorUnlockDoorLock(buf, b, a, c);
}
}   // namespace f4m_14033df70

// @f4 0x14033dfb0
// TESObjectDOOR::AutoDoorCallback   tesobjectdoor.cpp:1679
namespace f4m_14033dfc0 {
class NiAVObject;
class ExtraDataList;
class AIProcess;
class UI;
class BSInputEnableManager;
struct ObjectRefHandle {
  unsigned int value;
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    unsigned int count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class BSFixedStringCS {
public:
  const char *pData;
  BSFixedStringCS(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  ~BSFixedStringCS() throw();
};
class BGSLocalizedString {
public:
  BGSLocalizedString() throw();
  BSFixedStringCS StringData;
};
class TESObjectDOOR : public TESForm {
public:
  char components[0x110];
  unsigned char cFlags;
  static void AutoDoorCallback(NiAVObject *, unsigned, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xb0];
  TESObjectDOOR *pObjectReference;
  char loadedData[0x18];
  ExtraDataList *spExtraList;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
  bool GetInaccessible() const throw();
  void DisableInputForPlayer(const char *, unsigned) throw();
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x1f8];
  AIProcess *pCurrentProcess;
  void SetBusyActivatingTeleportDoor() throw();
};
class DoorTeleportData {
public:
  void *pTransitionCell;
  ObjectRefHandle hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
};
struct BSIntrusiveRefCounted {
  unsigned uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class __declspec(novtable) IFadeDoneCallback : public BSIntrusiveRefCounted {
public:
  virtual ~IFadeDoneCallback() {}
  virtual void OnFadeComplete() = 0;
};
namespace {
class AutoDoorFadeCallback : public IFadeDoneCallback {
public:
  ObjectRefHandle href;
  explicit AutoDoorFadeCallback(const ObjectRefHandle &handle) : href(handle) {}
  virtual void OnFadeComplete();
};
} // namespace
struct RolloverData {
  ObjectRefHandle href;
  BSFixedStringCS teleName;
};
struct AutoLoadDoorRolloverEvent {
  __declspec(align(8)) unsigned char storage[sizeof(RolloverData)];
  bool engaged;
  AutoLoadDoorRolloverEvent() : engaged(false) {}
  AutoLoadDoorRolloverEvent(const RolloverData &rhs) : engaged(false) {
    new (storage) RolloverData(rhs);
    engaged = true;
  }
  ~AutoLoadDoorRolloverEvent() {
    if (engaged)
      reinterpret_cast<RolloverData *>(storage)->~RolloverData();
  }
};
struct GlobalEvents {
  char header[16];
  char sources;
};
struct RolloverSource {
  char header[16];
  char source;
};
extern RolloverSource *DAT_1458e3c58;
extern RolloverSource DAT_1458e3cd0;
extern GlobalEvents *DAT_1458cec18;
extern UI *DAT_1458d0898;
extern BSInputEnableManager *DAT_1458d0780;
extern PlayerCharacter *pPlayer;
extern const char *DAT_143732098;
extern float DAT_1436e4a28;
extern bool Actor_IsOnMount(const PlayerCharacter *) throw();
extern void SendHUDMessage_ShowHUDMessage(const char *, const char *, bool, bool) throw();
extern int AIProcess_GetFadeState(const AIProcess *) throw();
extern bool BSInputEnableManager_OtherEventEnabled(const BSInputEnableManager *, unsigned) throw();
extern bool BSInputEnableManager_UserEventEnabled(const BSInputEnableManager *, unsigned) throw();
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *) throw();
extern ObjectRefHandle &TESObjectREFR_GetHandle(TESObjectREFR *,
                                      ObjectRefHandle *) throw();
extern void AutoDoorFadeCallback_OnFadeComplete(AutoDoorFadeCallback *) throw();
extern void UI_CloseAllMenus(UI *) throw();
extern void SendUIMessage_StartLoadingScreenFade(bool, float, IFadeDoneCallback *, float) throw();
extern const BGSLocalizedString &ExtraDataList_GetTeleportName(const ExtraDataList *) throw();
extern unsigned BGSLocalizedString_QLength(const BGSLocalizedString *) throw();
extern const BGSLocalizedString &
DoorTeleportData_GetTeleportCellMapName(const DoorTeleportData *) throw();
extern RolloverSource *BSTGlobalEvent_EventSource_ctor_2(RolloverSource *, void *) throw();
extern void BSTEventSource_Notify_2(void *, const AutoLoadDoorRolloverEvent &) throw();

// src: PC_PDB_2019 0x14033dfc0
void TESObjectDOOR::AutoDoorCallback(NiAVObject *apDoor3D,
                                     unsigned auiThreshold,
                                     bool abThresholdEntered) {
  TESObjectREFR *door = TESObjectREFR::FindReferenceFor3D(apDoor3D);
  if (!door)
    return;
  door->IncRefCount();
  if (door->pObjectReference->cFormType == 32 && !(door->TestFlag(23)) &&
      !door->GetInaccessible()) {
    if (abThresholdEntered && Actor_IsOnMount(pPlayer)) {
      SendHUDMessage_ShowHUDMessage(DAT_143732098, 0, true, true);
    } else if (pPlayer->pCurrentProcess &&
               AIProcess_GetFadeState(pPlayer->pCurrentProcess) != 4 &&
               (BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 2) ||
                !BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0x40))) {
      bool showRollover = false;
      DoorTeleportData *teleport = TESObjectREFR_GetTeleport(door);
      if (!auiThreshold) {
        if (abThresholdEntered)
          showRollover = !(door->pObjectReference->cFlags & 0x40);
      } else if (abThresholdEntered && auiThreshold == 1) {
        ObjectRefHandle href;
        TESObjectREFR_GetHandle(door, &href);
        pPlayer->SetBusyActivatingTeleportDoor();
        pPlayer->DisableInputForPlayer("BusyActivatingTeleportAutoDoor",
                                             0x924);
        if (teleport && ((teleport->cFlags & 4) || (teleport->cFlags & 2))) {
          AutoDoorFadeCallback localcall(href);
          AutoDoorFadeCallback_OnFadeComplete(&localcall);
        } else {
          UI_CloseAllMenus(DAT_1458d0898);
          AutoDoorFadeCallback *callback = static_cast<AutoDoorFadeCallback *>(
              ::operator new(sizeof(AutoDoorFadeCallback)));
          if (callback)
            new (callback) AutoDoorFadeCallback(href);
          SendUIMessage_StartLoadingScreenFade(true, DAT_1436e4a28, callback, 0.0f);
        }
      }
      BGSLocalizedString teleName;
      if (showRollover) {
        if (teleport) {
          teleName = ExtraDataList_GetTeleportName(door->spExtraList);
          if (!BGSLocalizedString_QLength(&teleName))
            teleName = DoorTeleportData_GetTeleportCellMapName(teleport);
        }
        ObjectRefHandle handle;
        RolloverData rolloverData = {TESObjectREFR_GetHandle(door, &handle),
                                     teleName.StringData};
        AutoLoadDoorRolloverEvent event(rolloverData);
        if (!DAT_1458e3c58)
          DAT_1458e3c58 =
              BSTGlobalEvent_EventSource_ctor_2(&DAT_1458e3cd0, &DAT_1458cec18->sources);
        BSTEventSource_Notify_2(&DAT_1458e3c58->source, event);
      } else {
        AutoLoadDoorRolloverEvent event;
        if (!DAT_1458e3c58)
          DAT_1458e3c58 =
              BSTGlobalEvent_EventSource_ctor_2(&DAT_1458e3cd0, &DAT_1458cec18->sources);
        BSTEventSource_Notify_2(&DAT_1458e3c58->source, event);
      }
    }
  }
  door->Release();
}
}   // namespace f4m_14033dfc0

// @f4 0x14033eca0
// TESObjectDOOR::RequestTransitionCell   tesobjectdoor.cpp:844
namespace f4m_14033ecb0 {
extern uint32_t ExtraDataList_IncTransCellCount(void *data);
extern void TES_PreloadInterior(void *manager, void *object);
extern void *tes_f;
// src: reasoned — sends objects without a data count to the current manager.
void DispatchObjectWithoutData(void *object) {
  void *data =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x48);
  if (!ExtraDataList_IncTransCellCount(data))
    TES_PreloadInterior(tes_f, object);
}
}   // namespace f4m_14033ecb0

// @f4 0x14033ece0
// TESObjectDOOR::ReleaseTransitionCell   tesobjectdoor.cpp:853
namespace f4m_14033ecf0 {
// TESObjectDOOR_ReleaseTransitionCell: unless the object's handle is already in use or the global flags have bit 1
// set, hands the object to the second manager.

struct HandleOwner;

int ExtraDataList_DecTransCellCount(HandleOwner* a_owner);

struct GlobalState
{
    unsigned char pad000[0x360];
    unsigned int flags;
};

extern GlobalState* pSaveLoadGame;

struct QueuedObject;

struct ObjectProcessor
{
    void TES_RemoveCellFromInteriorBuffer(QueuedObject* a_object);
};

extern ObjectProcessor* tes_f;

struct QueuedObject
{
    void TESObjectDOOR_ReleaseTransitionCell();

    unsigned char pad00[0x48];
    HandleOwner* owner;
};

void QueuedObject::TESObjectDOOR_ReleaseTransitionCell()
{
    if (ExtraDataList_DecTransCellCount(owner) == 0 && !(static_cast<unsigned char>(pSaveLoadGame->flags >> 1) & 1)) {
        tes_f->TES_RemoveCellFromInteriorBuffer(this);
    }
}
}   // namespace f4m_14033ecf0

// @f4 0x14033ef20
// TESObjectDOOR::IsRandomDoor   tesobjectdoor.cpp:1909
namespace f4m_14033ef30 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt148Positive(const uint32_t* fields) {
    return fields[82] > 0;
}
}   // namespace f4m_14033ef30

// @f4 0x14033efb0
// TESObjectDOOR::AddRandomTeleport   tesobjectdoor.cpp:1930
namespace f4m_14033efc0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14033efc0
{
    uint32_t saved;
    ScopedMemoryContext_14033efc0(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext_14033efc0() throw() { etMemContextS = saved; }
};

class TESForm
{
public:
    char pad00[0x10];
    char pad10[0xa];
    unsigned char cFormType;        // 0x1a
    char pad1b[0x25];
    unsigned short sCellFlags;      // 0x40 (TESObjectCELL)
};

struct TESFormArray_14033efc0
{
    TESForm** data;
    uint32_t capacity;
    uint32_t size;
};

// AddUnique<TESForm*, BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x1400a3b90
uint32_t AddUnique_f(TESFormArray_14033efc0& array, TESForm* const& item) throw();

class TESObjectDOOR
{
public:
    void AddRandomTeleport(TESForm* apSpace);

    char pad00[0x138];
    TESFormArray_14033efc0 RandomTeleports;     // 0x138
};

// src: PC_PDB_2019 0x14033efc0
void TESObjectDOOR::AddRandomTeleport(TESForm* apSpace)
{
    ScopedMemoryContext_14033efc0 scope(0x62);
    if (apSpace)
    {
        int type = apSpace->cFormType;
        switch (type)
        {
        case 0x3f:
            if (!(apSpace->sCellFlags & 1))
                break;
        case 0x4a:
            AddUnique_f(RandomTeleports, apSpace);
            break;
        }
    }
}
}   // namespace f4m_14033efc0

// @f4 0x14033f0f0
// TESObjectDOOR::ClearRandomTeleportList   tesobjectdoor.cpp:1955
namespace f4m_14033f100 {
struct FormHeader;
struct DoorTemplateItem;
struct PreviewTransform;
struct MaterialSwap;
struct DestructibleData;
struct Keyword;
struct Terminal;
struct SoundDescriptor;

struct TeleportStorage
{
    FormHeader** destinations;
    uint32_t capacity;
};

struct RandomTeleports
{
    TeleportStorage storage;
    uint32_t count;

    void Clear();
};

struct FormHeader
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct BoundedDoor
{
    FormHeader form;
    int16_t boundsMin[3];
    int16_t boundsMax[3];
    const void* templateVtable;
    DoorTemplateItem* templateItems;
    uint32_t templateCapacity;
    uint32_t templateCount;
    const char* templateName;
    const void* previewVtable;
    PreviewTransform* previewTransform;
    const void* soundTagVtable;
};

struct DoorModel
{
    const void* vtable;
    const char* path;
    void* textureResources;
    void* materialResources;
    uint32_t* addons;
    uint8_t textureCount;
    uint8_t srgbTextureCount;
    uint8_t addonCount;
    uint8_t materialCount;
    uint8_t flags;
    MaterialSwap* materialSwap;
    float colorRemap;
};

struct MagicCasterForm {};
struct MagicTargetForm {};

struct DoorForm
{
    BoundedDoor base;
    const void* nameVtable;
    const char* fullName;
    DoorModel model;
    const void* destructibleVtable;
    DestructibleData* destructibleData;
    const void* openCloseVtable;
    const void* keywordComponentVtable;
    const void* keywordInterfaceVtable;
    Keyword** keywords;
    uint32_t keywordCount;
    const void* terminalVtable;
    Terminal* terminal;
    MagicCasterForm magicCaster;
    MagicTargetForm magicTarget;
    const char* alternateOpenText;
    const char* alternateCloseText;
    SoundDescriptor* openSound;
    SoundDescriptor* closeSound;
    SoundDescriptor* loopSound;
    uint8_t doorFlags;
    RandomTeleports randomTeleports;
};

void BSTArrayHeapAllocator_Deallocate(TeleportStorage* storage);
extern __declspec(thread) int32_t etMemContextS;

inline void RandomTeleports::Clear()
{
    if (storage.destinations)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESObjectDOOR_ClearRandomTeleportList(DoorForm* door)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    door->randomTeleports.Clear();
    scope.Leave();
}
}   // namespace f4m_14033f100

// @f4 0x14033f3c0
// TESObjectDOOR::LinkRandomTeleportDoors   tesobjectdoor.cpp:2079
namespace f4m_14033f3d0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator+(const NiPoint3A &rhs) const {
    return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x));
  }
};
template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class DoorTeleportData {
public:
  void *state;
  RefHandle linkedDoor;
  void SetTeleportPosition(const NiPoint3 &);
  void SetTeleportRotation(const NiPoint3 &);
};
class TESObjectDOOR {
  char doorState[0x130];
  unsigned char cFlags;

public:
  static void LinkRandomTeleportDoors(TESObjectREFR *, TESObjectREFR *);
};
class TESObjectREFR {
public:
  char refState[0xc0];
  NiPoint3A angle, location;
  TESObjectDOOR *objectReference;
  DoorTeleportData *GetTeleport() const;
  DoorTeleportData *AddTeleport();
  RefHandle GetHandle();
  NiPoint3 GetDeltaForAngle(float);
};
extern TESObjectREFR *TESObjectREFR_GetRandomTeleportMarker(TESObjectREFR *);
extern float DAT_1436e49f8, DAT_1436e49e0, DEG_TO_RAD;

// src: PC_PDB_2019 0x14033f3d0
void TESObjectDOOR::LinkRandomTeleportDoors(TESObjectREFR *apDoor1,
                                            TESObjectREFR *apDoor2) {
  if (!apDoor1 || !apDoor2 || apDoor1 == apDoor2)
    return;
  TESObjectDOOR *base1 = apDoor1->objectReference,
                *base2 = apDoor2->objectReference;
  if (!base1 || !base2 || apDoor1->GetTeleport() || apDoor2->GetTeleport())
    return;
  DoorTeleportData *first = apDoor1->AddTeleport(),
                   *second = apDoor2->AddTeleport();
  if (!first || !second)
    return;
  float distance = DAT_1436e49e0;
  float automatic = DAT_1436e49f8 + 100.0f;
  if (distance > automatic)
    automatic = distance;
  float turn = DEG_TO_RAD * 180.0f;

  first->linkedDoor = apDoor2->GetHandle();
  if (TESObjectREFR *marker = TESObjectREFR_GetRandomTeleportMarker(apDoor2)) {
    first->SetTeleportPosition(marker->location);
    first->SetTeleportRotation(marker->angle);
  } else {
    NiPoint3 delta = apDoor2->GetDeltaForAngle(turn);
    if (base2->cFlags & 2)
      delta *= automatic;
    else
      delta *= distance;
    first->SetTeleportPosition(apDoor2->location + NiPoint3A(delta));
    first->SetTeleportRotation(NiPoint3(0, 0, apDoor2->angle.z + turn));
  }

  second->linkedDoor = apDoor1->GetHandle();
  if (TESObjectREFR *marker = TESObjectREFR_GetRandomTeleportMarker(apDoor1)) {
    second->SetTeleportPosition(marker->location);
    second->SetTeleportRotation(marker->angle);
  } else {
    NiPoint3 delta = apDoor1->GetDeltaForAngle(turn);
    if (base1->cFlags & 2)
      delta *= automatic;
    else
      delta *= distance;
    second->SetTeleportPosition(apDoor1->location + NiPoint3A(delta));
    second->SetTeleportRotation(NiPoint3(0, 0, apDoor1->angle.z + turn));
  }
}
}   // namespace f4m_14033f3d0

// @f4 0x14033f6c0
// TESObjectDOOR::BreakTeleportLink   tesobjectdoor.cpp:2142
namespace f4m_14033f6d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* TESObjectREFR_RemoveTeleport(void*);
Object* TESObjectREFR_GetTeleport(void*);

void TESObjectDOOR_BreakTeleportLink(void* apDoor)
{
    void* tmp;
    int tmp2;
    if (apDoor != 0)
    {
        Object* result = (Object*)TESObjectREFR_GetTeleport(apDoor);
        if (result != 0)
        {
            int value2 = result->m8;
            tmp = 0;
            tmp2 = value2;
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
            Object2* value6 = (Object2*)tmp;
            if (tmp != 0)
            {
                void* value4 = tmp;
                TESObjectREFR_RemoveTeleport(tmp);
                value6 = (Object2*)value4;
            }
            TESObjectREFR_RemoveTeleport(apDoor);
            if (value6 != 0)
            {
                Object3* sub = (Object3*)&value6->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
        }
    }
}
}   // namespace f4m_14033f6d0

// @f4 0x14033f760
// <lambda_4635e7ac1fce56416bec14c6fa25c3f5>::operator()   aiprocess.h:1380
namespace f4m_14033f770 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4635e7ac_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14033f770

// @f4 0x14033f790
// <lambda_3074364724567d1e613278f9c08a63a7>::operator()   aiprocess.h:1395
namespace f4m_14033f7a0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_30743647_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14033f7a0

// @f4 0x14033f7b0
// `anonymous namespace'::GetComponentsDOOR   tesobjectdoor.cpp:136
namespace f4m_14033f7c0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_14033f7c0;

struct Object_14033f7c0
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};


void* GetComponentsDOOR_f(Object_14033f7c0* apArg1, int apArg2)
{
    if (apArg2 == 0x52544e43 && apArg1 != 0)
    {
        return &apArg1->mf0;
    }
    return 0;
}
}   // namespace f4m_14033f7c0

// @f4 0x14033f7d0
// DoorLockpick::`anonymous namespace'::QEventSource   tesobjectdoor.cpp:153
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14033f7e0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_f;
extern uint32_t DAT_1458e3c48;
extern void QEventSource_2_destroy_evtSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* DoorLockpick_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e3c48 & initialized) == 0) {
        DAT_1458e3c48 |= initialized;
        evtSource_f.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_14033f7e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14033f870
// DoorLockpick::NotifyOfLockpick   tesobjectdoor.cpp:170
namespace f4m_14033f880 {
uint64_t DoorLockpick_QEventSource();
void BSTEventSource_Notify_3(uint64_t object, uint64_t* values);

void DoorLockpick_NotifyOfLockpick(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = DoorLockpick_QEventSource();
    BSTEventSource_Notify_3(object, values);
}
}   // namespace f4m_14033f880

// @f4 0x14033f8a0
// HasKeyframedDoorLayer   tesobjectdoor.cpp:218
namespace f4m_14033f8b0 {
extern "C" void BSVisit_TraverseScenegraphNPCollision(void* self, void** out);

extern "C" uint8_t HasKeyframedDoorLayer_f(void* self)
{
    uint8_t result = 0;
    if (self != nullptr) {
        void* ptr = &result;
        BSVisit_TraverseScenegraphNPCollision(self, &ptr);
        return result;
    }
    return 0;
}
}   // namespace f4m_14033f8b0

// @f4 0x14033f8f0
// <lambda_1c064025b3ccb0919fc1187ab5ab0b96>::operator()   tesobjectdoor.cpp:224
namespace f4m_14033f900 {
struct hknpBodyId  // src: symbol registry
{
	uint32_t serialAndIndex;
};

class CFilter  // src: symbol registry
{
public:
	int32_t GetCollisionLayer() const { return filter & 0x7F; }

	uint32_t filter;
};

class hknpBody  // src: symbol registry
{
public:
	uint8_t  unk00[0x40];
	uint32_t flags;  // 40
};

class bhkNPCollisionObject  // src: RTTI
{
public:
	hknpBodyId GetBodyId() const;
	CFilter GetCollisionFilterInfo() const;
	const hknpBody* GetBody() const;
};

struct BipedLayerCheck
{
	int operator()(bhkNPCollisionObject* a_object);

	bool* result;  // 00
};

int BipedLayerCheck::operator()(bhkNPCollisionObject* a_object)
{
	if (a_object && a_object->GetBodyId().serialAndIndex != 0x7FFFFFFF) {
		CFilter filter = a_object->GetCollisionFilterInfo();
		int32_t layer;
		*result = (a_object->GetBody()->flags & 4) && ((unsigned)((layer = filter.GetCollisionLayer()) - 2) <= 1);
	}
	return *result != false ? 1 : 0;
}
}   // namespace f4m_14033f900

// @f4 0x14033f9a0
// <lambda_2be1e6d6480fd45953c88bcb23b35e28>::operator()   tesobjectdoor.cpp:255
namespace f4m_14033f9b0 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);

uint32_t lambda_2be1e6d6_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value1) = value2;
    if (!(value2 == 0)) {
        if (!(value3 == 0)) {
            const uint64_t callResult1 = TESForm_GetFile(value3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(value1, callResult1);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value1);
            const uint64_t callResult3 = TESForm_GetFormByNumericID(value7);
            *reinterpret_cast<uint64_t*>(arg2) = callResult3;
            if (!(callResult3 != 0)) {
                *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_14033f9b0

// @f4 0x14033fc40
// `anonymous namespace'::ShouldRefMoveWithTransCell   tesobjectdoor.cpp:609
namespace f4m_14033fc50 {
enum ENUM_FORM_ID { FORM_ID_DUMMY };

class NiObjectNET;

class TESForm
{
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiObjectNET* Get3D();

    char pad08[0x1a - 8];
    uint8_t formType;           // 0x1a
    char pad1b[0xe0 - 0x1b];
    TESForm* pBaseForm;         // 0xe0
};

typedef TESForm TESObjectREFR;

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    bool IsFlagSet() const { return (iFlags >> 6) & 1; }

    char pad00[0x18];
    uint32_t iFlags;            // 0x18
};

namespace {

// src: PC_PDB_2019 0x14033fc50
bool ShouldRefMoveWithTransCell(TESObjectREFR& arRef)
{
    TESObjectREFR* actor = arRef.formType == 0x41 ? &arRef : 0;
    bool isActor = actor != 0;
    if (isActor)
        return isActor;
    TESForm* base = arRef.pBaseForm;
    if (!TESContainer::ContainerCanHoldType((ENUM_FORM_ID)base->formType) || arRef.pBaseForm->formType == 0x22) {
        if (!arRef.Get3D())
            return false;
        BSXFlags* xflags = BSXFlags::Find(arRef.Get3D());
        if (!xflags || !xflags->IsFlagSet())
            return false;
    }
    return true;
}

}
}   // namespace f4m_14033fc50

// @f4 0x14033ffe0
// `anonymous namespace'::DetachTransitionCell   tesobjectdoor.cpp:678
namespace f4m_14033fff0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// src: PDB 1.10.155 (DetachTransitionCell)

class TESObject {};

class TESObjectCELL;

class DoorTeleportData {
public:
    void Copy(DoorTeleportData* source);
    TESObjectCELL* GetCell() const { return cell; }

    TESObjectCELL* cell;
};

class TESObjectCELL : public TESObject {
public:
};

// the real callee, called by address (free form: same registers as the member call)
TESObject* TESObjectCELL_GetFirstRefr(TESObjectCELL* self, TESObject* filter, bool skipDisabled);

class TESObjectREFR : public TESObject {
public:
    DoorTeleportData* GetTeleport() const;
    DoorTeleportData* AddTeleport();

    uint8_t reserved[0xe0];
    TESObject* filter;
};

class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR* refr, bool open, bool playAnim);
};

namespace {

void DetachTransitionCell(TESObjectREFR* refr)
{
    DoorTeleportData* teleport = refr->GetTeleport();
    TESObjectCELL* cell = teleport ? teleport->GetCell() : nullptr;
    if (!cell)
        return;

    TESObject* first = TESObjectCELL_GetFirstRefr(cell, refr->filter, true);
    if (!first)
        return;

    TESObjectREFR* other = static_cast<TESObjectREFR*>(first);
    DoorTeleportData* target = other->AddTeleport();
    target->Copy(teleport);
    BGSOpenCloseForm::SetOpenState(other, false, true);
}

}  // namespace
}   // namespace f4m_14033fff0

// @f4 0x140340090
// <lambda_967a31034e3e0bb2cabbe4becbf0a191>::operator()   tesobjectdoor.cpp:771
namespace f4m_1403400a0 {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;

extern "C" bool ShouldRefMoveWithTransCell_f(void* ref);
extern "C" void MoveRefToLinkedCell(void* a1, void* a2, void* a3, void* a4);
extern "C" void* NiObject_Clone(void* obj);
extern "C" unsigned int BSVisit_TraverseScenegraphGeometries(void* a1, void* a2);
extern "C" void NiAVObject_Update(void* a1, void* a2);
extern "C" bool bhkWorld_AddObjects(void* world, void* obj, bool a3, bool a4, unsigned int a5, bool a6, void* a7);

struct RefVTable
{
    char pad0[8];
    void (*DeleteThis)(void* self);
    char pad1[0x460 - 0x10];
    void* (*Get3D)(void* self);
};
struct RefObj
{
    RefVTable* vtbl;
    long refCount;
};
struct CallbackVTable
{
    char pad[0x1d0];
    void (*callback)(void* self, void* obj, bool flag);
};
struct CallbackObj
{
    CallbackVTable* vtbl;
};
struct Capture
{
    void* field0;
    void** field8;
    void* field10;
    char* field18;
    CallbackObj** field20;
    void* field28;
    void** field30;
};

// <lambda_967a31034e3e0bb2cabbe4becbf0a191>::operator()  // src: PC_PDB_2019 0x1403400a0
int lambda_967a3103_op_call(Capture* cap, RefObj* ref)
{
    if ((unsigned __int64)ref == TESObjectREFR_pPlayerRefr)
        return 1;
    if (ShouldRefMoveWithTransCell_f(ref))
    {
        MoveRefToLinkedCell(cap->field0, *cap->field8, cap->field10, ref);
        return 1;
    }
    if (*cap->field18 == 0 || ref == *cap->field8)
        return 1;
    if (ref->vtbl->Get3D(ref) == nullptr)
        return 1;
    void* model = ref->vtbl->Get3D(ref);
    ref = (RefObj*)NiObject_Clone(model);
    if (ref != nullptr)
        _InterlockedIncrement(&ref->refCount);
    CallbackObj* cb = *cap->field20;
    cb->vtbl->callback(cb, ref, true);
    struct EmptyFunctor { char unused; } functor = {};
    BSVisit_TraverseScenegraphGeometries(*(CallbackObj**)cap->field20, &functor);
    NiAVObject_Update(ref, cap->field28);
    void* world = *cap->field30;
    bhkWorld_AddObjects(world, ref, true, true, 0, true, nullptr);
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0)
        ref->vtbl->DeleteThis(ref);
    return 1;
}
}   // namespace f4m_1403400a0

// @f4 0x1403402c0
// <lambda_fe9cd5630a37a607788d02a4ddd438db>::operator()   tesobjectdoor.cpp:788
namespace f4m_1403402d0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0(int value);
};

int lambda_fe9cd563_op_call(void* context, Object* object)
{
    if (object != NULL)
    {
        object->unknown1a0(0);
    }
    return 0;
}
}   // namespace f4m_1403402d0

// @f4 0x1403402f0
// <lambda_fe9cd5630a37a607788d02a4ddd438db>::<helper_func_cdecl>   tesobjectdoor.cpp:788
namespace f4m_140340300 {
struct VirtualObject_140340300 {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52(int arg);

    uint64_t data;
};

int lambda_fe9cd563(VirtualObject_140340300* object)
{
    if (object != 0)
        object->unk52(0);
    return 0;
}
}   // namespace f4m_140340300

// @f4 0x140340330
// <lambda_701ccec3dbb042656e1e437396dc23de>::operator()   tesobjectdoor.cpp:818
namespace f4m_140340340 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0(int value);
};

int lambda_701ccec3_op_call(void* context, Object* object)
{
    if (object != NULL)
    {
        object->unknown1a0(0);
    }
    return 0;
}
}   // namespace f4m_140340340

// @f4 0x140340360
// <lambda_701ccec3dbb042656e1e437396dc23de>::<helper_func_cdecl>   tesobjectdoor.cpp:818
namespace f4m_140340370 {
struct VirtualObject {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52(int arg);

    uint64_t data;
};

int lambda_701ccec3(VirtualObject* object)
{
    if (object != 0)
        object->unk52(0);
    return 0;
}
}   // namespace f4m_140340370

// @f4 0x1403403c0
// <lambda_789b5c97dff6c92b4b0561033d686ac1>::operator()   tesobjectdoor.cpp:1432
namespace f4m_1403403d0 {
extern "C" bool ShouldRefMoveWithTransCell_f(void* self);
extern "C" bool TESObjectDOOR_IsRefInTransitionCell(void* self, void* a);
extern "C" void MoveRefToLinkedCell(void* a, void* b, void* c, void* d);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Cls_1403403d0 {
    void** unk00;
    void* unk08;
    void** unk10;
};

extern "C" int lambda_789b5c97_op_call(Cls_1403403d0* self, void* arg)
{
    if (arg != nullptr && arg != TESObjectREFR_pPlayerRefr) {
        if (ShouldRefMoveWithTransCell_f(arg)) {
            if (TESObjectDOOR_IsRefInTransitionCell(arg, *self->unk00)) {
                MoveRefToLinkedCell(self->unk08, *self->unk00, *self->unk10, arg);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403403d0

// @f4 0x140340440
// <lambda_7f308c0eecae39f3f764f205ac3504af>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140340450 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7f308c0e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140340450

// @f4 0x1403404c0
// <lambda_aba1be4e9124592fb50fcd1c7095bdd8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403404d0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_aba1be4e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403404d0

// @f4 0x140340540
// <lambda_a79332e96f490ae6b78a45410e06975c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140340550 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a79332e9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140340550

// @f4 0x1403405d0
// <lambda_f470645c35bdd894afbc2e5d1fc253aa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403405e0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f470645c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403405e0

// @f4 0x1403405f0
// <lambda_f470645c35bdd894afbc2e5d1fc253aa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140340600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f470645c(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140340600

// @f4 0x140340680
// <lambda_52fcf17a3753d57a2d1c0600ba0e38e9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140340690 {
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

bool lambda_52fcf17a_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140340690

// @f4 0x1403406d0
// <lambda_52fcf17a3753d57a2d1c0600ba0e38e9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403406e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52fcf17a(ManagedObject* const& object)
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
}   // namespace f4m_1403406e0

// @f4 0x140340770
// <lambda_763898af0b4560337e645ee812548819>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140340780 {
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

extern Dispatcher* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_763898af_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140340780

// @f4 0x1403407c0
// <lambda_763898af0b4560337e645ee812548819>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403407d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_763898af(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403407d0

// @f4 0x140340860
// <lambda_fb76ba1dde7ae5309b55e5af1f5b4c9d>::operator()   aiprocess.h:1441
namespace f4m_140340870 {
class TESForm;
class FormEntryArray;

struct FormEntry140340870 {
    TESForm* form;
};

struct FormTypeCollector140340870 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140340870* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140340870(FormTypeCollector140340870* collector, const FormEntry140340870& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140340870

// @f4 0x1403408a0
// <lambda_4c9845c0fc75e6211e16809330acb563>::operator()   aiprocess.h:1453
namespace f4m_1403408b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_4c9845c0_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1403408b0

// @f4 0x1403408c0
// <lambda_8cce195315b2bcb45c86e83a904e2ddb>::operator()   niobjectnet.h:127
namespace f4m_1403408d0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_8cce1953_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403408d0

// @f4 0x140340920
// <lambda_8cce195315b2bcb45c86e83a904e2ddb>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_140340930 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_8cce1953()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140340930

// @f4 0x1403409b0
// <lambda_f36e3ac5b89b4234e55a44dc62602953>::operator()   aiprocess.h:1441
namespace f4m_1403409c0 {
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
int lambda_f36e3ac5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1403409c0

// @f4 0x1403409e0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_2be1e6d6480fd45953c88bcb23b35e28> >   bstarray.h:614
namespace f4m_1403409f0 {
extern "C" void* TESForm_GetFile(void* obj, int32_t idx);
extern "C" void TESForm_AddCompileIndex(uint32_t* outId, void* res);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

union Elem_1403409f0 { uint32_t id; void* ptr; };
struct Ctx_1403409f0 { void* obj; uint32_t* outId; };

struct Array_1403409f0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_1403409f0* Data() const { return static_cast<Elem_1403409f0*>(data); }

    Elem_1403409f0* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_1403409f0));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_1403409f0* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_1403409f0));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_1403409f0* ctx, bool fastRemove);
};

struct EndIter_1403409f0 {
    Elem_1403409f0* ptr;
    EndIter_1403409f0(const Array_1403409f0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1403409f0() {}
};

// Resolves stored handle entries and removes entries that fail to resolve.
// src: PC_PDB_2019 0x1403409f0
void Array_1403409f0::ForEachRemovable(Ctx_1403409f0* ctx, bool fastRemove) {
    Elem_1403409f0* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1403409f0(this).ptr && result == 1) {
        uint32_t val = it->id;
        uint32_t* outId = ctx->outId;
        void* obj = ctx->obj;
        *outId = val;
        bool removeItem = false;
        if (val != 0 && obj != 0) {
            void* tmp = TESForm_GetFile(obj, -1);
            TESForm_AddCompileIndex(outId, tmp);
            void* resolved = TESForm_GetFormByNumericID(*outId);
            it->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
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
}   // namespace f4m_1403409f0

// @f4 0x140340c20
// Find<BSTEventSink<AutoLoadDoorRolloverEvent> *,ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTEventSink<AutoLoadDoorRolloverEvent> *>,BSTArrayHeapAllocator,BSTEventSink<AutoLoadDoorRol   bstarrayalg.h:197
namespace f4m_140340c30 {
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
}   // namespace f4m_140340c30

// @f4 0x140340c70
// Find<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator,BSTEventSink<AutoLoadDoorRolloverEvent> *>   bstarrayalg.h:220
namespace f4m_140340c80 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340c80

// @f4 0x140340cc0
// Find<BSTEventSink<ClearQuickContainerEvent> *,ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *,BSTEventSink<ClearQuickContainerEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ClearQuickContaine   bstarrayalg.h:197
namespace f4m_140340cd0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_3(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key, uint32_t start, BSTEventSinkClearQuickContainerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340cd0

// @f4 0x140340d10
// Find<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator,BSTEventSink<ClearQuickContainerEvent> *>   bstarrayalg.h:220
namespace f4m_140340d20 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_4(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340d20

// @f4 0x140340d60
// Find<BSTEventSink<DoorLockpick::Event> *,ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *,BSTEventSink<DoorLockpick::Event> *>,BSTArrayHeapAllocator,BSTEventSink<DoorLockpick::Event> *>   bstarrayalg.h:197
namespace f4m_140340d70 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_5(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key, uint32_t start, BSTEventSinkDoorLockpick_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340d70

// @f4 0x140340db0
// Find<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator,BSTEventSink<DoorLockpick::Event> *>   bstarrayalg.h:220
namespace f4m_140340dc0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_6(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340dc0

// @f4 0x140340e00
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach<<lambda_3b9fe944f3e7d7dbcf6f51c182a6dabc> >   bstarray.h:700
namespace f4m_140340e10 {
class RefObject
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

struct RefPtr
{
    RefObject* object;

    RefPtr(const RefPtr& other)
    {
        RefObject* incoming = other.object;
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
    ~RefPtr()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct RefVisitor
{
    int lambda_3b9fe944_op_call(RefPtr item);
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPtr* begin()
    {
        RefPtr* first = 0;
        if (size)
            first = static_cast<RefPtr*>(data);
        return first;
    }
    RefPtr* end()
    {
        RefPtr* last = 0;
        if (size)
            last = static_cast<RefPtr*>(data) + size;
        return last;
    }

    int BSTArray_ForEach(RefVisitor& visitor);
};

int RefArray::BSTArray_ForEach(RefVisitor& visitor)
{
    int result = 1;
    RefPtr* it = begin();
    RefPtr* const& current = it;
    for (RefPtr* last = end(); it != last; ++it)
    {
        result = visitor.lambda_3b9fe944_op_call(*current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140340e10

// @f4 0x140340fa0
// TESObjectCELL::ForEachReference<<lambda_967a31034e3e0bb2cabbe4becbf0a191> >   tesobjectcell.h:780
namespace f4m_140340fb0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct LockedItemVisitor;

uint32_t lambda_967a3103_op_call(LockedItemVisitor* visitor, void* item) throw();  // visits one item

struct LockedItemArrayOwner {
    char pad00[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;

    void* GetItem(int index) const { return static_cast<void**>(allocator.data)[index]; }
    uint32_t VisitItemsReverse(LockedItemVisitor* visitor);
};

// src: reasoned name (visits the items from last to first under the lock until the visitor stops)
uint32_t LockedItemArrayOwner::VisitItemsReverse(LockedItemVisitor* visitor)
{
    BSAutoLock guard(&lock);
    uint32_t result = 1;
    for (int i = base.size - 1; i >= 0 && result == 1; --i) {
        result = lambda_967a3103_op_call(visitor, GetItem(i));
    }
    return result;
}
}   // namespace f4m_140340fb0

// @f4 0x140341100
// NiObjectNET::GetOrCreateExtraData<<lambda_8cce195315b2bcb45c86e83a904e2ddb> >   niobjectnet.h:107
namespace f4m_140341110 {
struct SubMap_140341110 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140341110* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_140341110* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_140341110* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140341110() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140341110 {
    void* lock;
    AutoWriteLock_140341110(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140341110() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140341110 {
    uint32_t prev;
    AutoTag_140341110(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_140341110() {
        etMemContextS = prev;
    }
};

struct Handler_140341110 {
    uint64_t unk00[4];
    SubMap_140341110* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_140341110::Dispatch(void* a2, void* a3) {
    AutoTag_140341110 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140341110(), sizeof(SubMap_140341110), 0, false);
        SubMap_140341110* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_140341110 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140341110(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_140341110

// @f4 0x140341240
// BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140341250 {
extern unsigned char DAT_1458e3cd0[];
extern void* DAT_1458e3c58;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_1458e3c58 == 0)
    {
        DAT_1458e3c58 = BSTGlobalEvent_EventSource_ctor_2(DAT_1458e3cd0, apArg1);
    }
}
}   // namespace f4m_140341250

// @f4 0x140341270
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140341280 {
extern unsigned char DAT_1458e3c60[];
extern void* DAT_1458e3c50;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_1458e3c50 == 0)
    {
        DAT_1458e3c50 = BSTGlobalEvent_EventSource_ctor(DAT_1458e3c60, apArg1);
    }
}
}   // namespace f4m_140341280

// @f4 0x1403412a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> > > >::InitSDM<BSTGlobalEve   bstsingleton.h:111
namespace f4m_1403412b0 {
extern unsigned char DAT_1458e3cd0[];
extern void* DAT_1458e3c58;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_1458e3c58 == 0)
    {
        DAT_1458e3c58 = BSTGlobalEvent_EventSource_ctor_2(DAT_1458e3cd0, apArg1);
    }
}
}   // namespace f4m_1403412b0

// @f4 0x1403412d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_1403412e0 {
extern unsigned char DAT_1458e3c60[];
extern void* DAT_1458e3c50;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_1458e3c50 == 0)
    {
        DAT_1458e3c50 = BSTGlobalEvent_EventSource_ctor(DAT_1458e3c60, apArg1);
    }
}
}   // namespace f4m_1403412e0

// @f4 0x140341300
// IsInArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTEventSink<AutoLoadDoorRolloverEvent> *>,BSTArrayHeapAllocator,BSTEventSink<AutoLoadDo   bstarrayalg.h:305
namespace f4m_140341310 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTEventSink<AutoLoadDoorRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkAutoLoadDoorRolloverEvent* a, const BSTEventSinkAutoLoadDoorRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key, BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341310

// @f4 0x140341360
// IsInArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator,BSTEventSink<AutoLoadDoorRolloverEvent> *>   bstarrayalg.h:310
namespace f4m_140341370 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341370

// @f4 0x1403413c0
// IsInArray<BSTEventSink<ClearQuickContainerEvent> *,ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *,BSTEventSink<ClearQuickContainerEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ClearQuickCon   bstarrayalg.h:305
namespace f4m_1403413d0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key, BSTEventSinkClearQuickContainerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403413d0

// @f4 0x140341420
// IsInArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator,BSTEventSink<ClearQuickContainerEvent> *>   bstarrayalg.h:310
namespace f4m_140341430 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341430

// @f4 0x140341480
// IsInArray<BSTEventSink<DoorLockpick::Event> *,ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *,BSTEventSink<DoorLockpick::Event> *>,BSTArrayHeapAllocator,BSTEventSink<DoorLockpick::Event> *>   bstarrayalg.h:305
namespace f4m_140341490 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_5(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key, BSTEventSinkDoorLockpick_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140341490

// @f4 0x1403414e0
// IsInArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator,BSTEventSink<DoorLockpick::Event> *>   bstarrayalg.h:310
namespace f4m_1403414f0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_6(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403414f0

// @f4 0x140341540
// BSTGlobalEvent::Notify<AutoLoadDoorRolloverEvent>   bstglobalevent.h:86
namespace f4m_140341550 {
struct Cache_140341550
{
    char pad00[0x10];
    char member[1];             // 0x10
};

extern Cache_140341550* DAT_1458e3c58;
extern char* DAT_1458cec18;
extern char DAT_1458e3cd0;

Cache_140341550* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify_2(void* member, void* arg);

void BSTGlobalEvent_Notify(void* arg)
{
    Cache_140341550* cache = DAT_1458e3c58;
    if (!cache)
    {
        cache = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458e3cd0, DAT_1458cec18 + 0x10);
        DAT_1458e3c58 = cache;
    }
    BSTEventSource_Notify_2(cache->member, arg);
}
}   // namespace f4m_140341550

// @f4 0x140341590
// BSTGlobalEvent::Notify<ClearQuickContainerEvent>   bstglobalevent.h:86
namespace f4m_1403415a0 {
struct Manager1403415a0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source1403415a0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager1403415a0* DAT_1458e3c50;
extern Source1403415a0* DAT_1458cec18;
extern char DAT_1458e3c60[];
Manager1403415a0* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_2(void* item)
{
    Manager1403415a0* manager = DAT_1458e3c50;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_1458e3c60, DAT_1458cec18->data);
        DAT_1458e3c50 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_1403415a0

// @f4 0x1403415e0
// BSVisit::TraverseScenegraphGeometries<<lambda_701ccec3dbb042656e1e437396dc23de> >   bsnodevisitation.h:165
namespace f4m_1403415f0 {
// addr: 0x1403415f0
// src: public symbol PC_PDB_2019 0x1403415f0

struct NiNode_1403415f0;
struct BSGeometry_1403415f0;

struct NiAVObject_1403415f0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode_1403415f0* IsNode();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual BSGeometry_1403415f0* IsGeometry();
};

struct BSGeometry_1403415f0 : NiAVObject_1403415f0 {
    virtual void v09();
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
    virtual void v52(bool);
};

struct NiNode_1403415f0 : NiAVObject_1403415f0 {
    uint8_t pad08[0x120];
    NiAVObject_1403415f0** children;
    uint16_t capacity;
    uint16_t childCount;
};

enum BSVisitControl_1403415f0 {
    VisitContinue_1403415f0 = 0,
    VisitStop_1403415f0 = 1
};

struct Visitor_1403415f0 {
    uint8_t dummy;
};

BSVisitControl_1403415f0 BSVisit_TraverseScenegraphGeometries_2(NiAVObject_1403415f0* apAVObject, const Visitor_1403415f0& visitor)
{
    BSVisitControl_1403415f0 result = VisitContinue_1403415f0;
    if (apAVObject) {
        BSGeometry_1403415f0* geom = apAVObject->IsGeometry();
        if (geom) {
            geom->v52(false);
            result = VisitContinue_1403415f0;
        } else {
            NiNode_1403415f0* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count; ++i) {
                    if (result == VisitStop_1403415f0) {
                        break;
                    }
                    NiAVObject_1403415f0** children = node->children;
                    NiAVObject_1403415f0* child = children[i];
                    result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403415f0

// @f4 0x1403416a0
// BSVisit::TraverseScenegraphGeometries<<lambda_fe9cd5630a37a607788d02a4ddd438db> >   bsnodevisitation.h:165
namespace f4m_1403416b0 {
struct NiNode_1403416b0;
struct BSGeom_1403416b0 {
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
    virtual void VisitAction(uint32_t arg);
};
struct NiAVObject_1403416b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1403416b0* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1403416b0* IsGeometry();
};
struct NiNode_1403416b0 : public NiAVObject_1403416b0 {
    uint8_t pad08[0x120];
    NiAVObject_1403416b0** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1403416b0 {

    uint32_t operator()(BSGeom_1403416b0* g) const {
        g->VisitAction(0);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1403416b0
uint32_t Traverse_1403416b0(NiAVObject_1403416b0* obj, Functor_1403416b0& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1403416b0* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1403416b0* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1403416b0* child = node->children[i];
                    res = Traverse_1403416b0(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1403416b0

// @f4 0x140341760
// BSVisit::TraverseScenegraphNPCollision<<lambda_1c064025b3ccb0919fc1187ab5ab0b96> >   bsnodevisitation.h:241
namespace f4m_140341770 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_1c064025_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_1c064025_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140341770

// @f4 0x140341840
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140341850 {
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
}   // namespace f4m_140341850

// @f4 0x140341860
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140341870 {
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
}   // namespace f4m_140341870

// @f4 0x140341880
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140341890 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140341890

// @f4 0x140341940
// BSTEventSource<AutoLoadDoorRolloverEvent>::BSTEventSource<AutoLoadDoorRolloverEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140341950 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140341950
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403419b0
// BSTEventSource<ClearQuickContainerEvent>::BSTEventSource<ClearQuickContainerEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1403419c0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor_2(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1403419c0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341a20
// BSTEventSource<DoorLockpick::Event>::BSTEventSource<DoorLockpick::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140341a30 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor_3(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140341a30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341a90
// BSTOptional<AutoLoadDoorRolloverData>::BSTOptional<AutoLoadDoorRolloverData>   bstoptional.h:155
namespace f4m_140341aa0 {
extern "C" {
    void BSFixedStringCS_ctor(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* BSTOptional_ctor(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;
    
    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;
    
    BSFixedStringCS_ctor((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);
    
    ((uint8_t*)self)[0x10] = 1;
    
    return self;
}
}   // namespace f4m_140341aa0

// @f4 0x140341bb0
// BSTValueEvent<AutoLoadDoorRolloverData>::BSTValueEvent<AutoLoadDoorRolloverData>   bstvalueevent.h:133
namespace f4m_140341bc0 {
extern "C" {
    void BSFixedStringCS_ctor(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* BSTValueEvent_ctor(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;
    
    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;
    
    BSFixedStringCS_ctor((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);
    
    ((uint8_t*)self)[0x10] = 1;
    
    return self;
}
}   // namespace f4m_140341bc0

// @f4 0x140341bf0
// ConcreteFormFactory<TESObjectDOOR,32>::ConcreteFormFactory<TESObjectDOOR,32>   tesform.h:206
namespace f4m_140341c00 {
class TESForm;
class TESObjectDOOR;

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
ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(32, this);
}
}   // namespace f4m_140341c00

// @f4 0x140341de0
// AutoLoadDoorRolloverData::AutoLoadDoorRolloverData
namespace f4m_140341df0 {
void BSFixedStringCS_ctor(void* apThis, void* apOther);

char* AutoLoadDoorRolloverData_ctor(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	BSFixedStringCS_ctor(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace f4m_140341df0

// @f4 0x140341e10
// AutoLoadDoorRolloverData::AutoLoadDoorRolloverData   hudevents.h:334
namespace f4m_140341e20 {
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
RecordHead* AutoLoadDoorRolloverData_ctor_2(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedStringCS_ctor((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_140341e20

// @f4 0x140341e40
// AutoLoadDoorRolloverEvent::AutoLoadDoorRolloverEvent   hudevents.h:344
namespace f4m_140341e50 {
extern "C" {
    void BSFixedStringCS_ctor(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* AutoLoadDoorRolloverEvent_ctor(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;
    
    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;
    
    BSFixedStringCS_ctor((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);
    
    ((uint8_t*)self)[0x10] = 1;
    
    return self;
}
}   // namespace f4m_140341e50

// @f4 0x140341f60
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140341f70 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140341f70

// @f4 0x140341fa0
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140341fb0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140341fb0

// @f4 0x140341fe0
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140341ff0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140341ff0

// @f4 0x1403420a0
// BSTEventSource<AutoLoadDoorRolloverEvent>::~BSTEventSource<AutoLoadDoorRolloverEvent>
namespace f4m_1403420b0 {
struct AutoLoadDoorRolloverEventSink;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct AutoLoadDoorRolloverEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<AutoLoadDoorRolloverEvent>
struct AutoLoadDoorRolloverEventSource {
    BSSpinLock lock;
    AutoLoadDoorRolloverEventSinkPtrArray sinks;
    AutoLoadDoorRolloverEventSinkPtrArray pendingRegisters;
    AutoLoadDoorRolloverEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AutoLoadDoorRolloverEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1403420b0

// @f4 0x140342140
// BSTEventSource<ClearQuickContainerEvent>::~BSTEventSource<ClearQuickContainerEvent>
namespace f4m_140342150 {
struct ClearQuickContainerEventSink;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct ClearQuickContainerEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<ClearQuickContainerEvent>
struct ClearQuickContainerEventSource {
    BSSpinLock lock;
    ClearQuickContainerEventSinkPtrArray sinks;
    ClearQuickContainerEventSinkPtrArray pendingRegisters;
    ClearQuickContainerEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ClearQuickContainerEventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140342150

// @f4 0x1403421e0
// BSTEventSource<DoorLockpick::Event>::~BSTEventSource<DoorLockpick::Event>
namespace f4m_1403421f0 {
struct DoorLockpick_EventSink;  // BSTEventSink<DoorLockpick::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct DoorLockpick_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<DoorLockpick::Event>
struct DoorLockpick_EventSource {
    BSSpinLock lock;
    DoorLockpick_EventSinkPtrArray sinks;
    DoorLockpick_EventSinkPtrArray pendingRegisters;
    DoorLockpick_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_3();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DoorLockpick_EventSource::BSTEventSource_dtor_3()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1403421f0

// @f4 0x140342280
// BSTOptional<AutoLoadDoorRolloverData>::~BSTOptional<AutoLoadDoorRolloverData>   bstoptional.h:178
namespace f4m_140342290 {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTOptional_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342290

// @f4 0x140342310
// BSTValueEvent<AutoLoadDoorRolloverData>::~BSTValueEvent<AutoLoadDoorRolloverData>
namespace f4m_140342320 {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTValueEvent_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342320

// @f4 0x140342340
// ConcreteFormFactory<TESObjectDOOR,32>::~ConcreteFormFactory<TESObjectDOOR,32>   tesform.h:207
namespace f4m_140342350 {
class TESForm;
class TESObjectDOOR;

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
ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(32);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140342350

// @f4 0x1403423a0
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::~EventSource<AutoLoadDoorRolloverEvent>
namespace f4m_1403423b0 {
struct RegisteredObject1403423b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_1458e3c58;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject1403423b0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_1458e3c58 = nullptr;
}
}   // namespace f4m_1403423b0

// @f4 0x1403423d0
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::~EventSource<ClearQuickContainerEvent>
namespace f4m_1403423e0 {
struct RegisteredObject1403423e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_1458e3c50;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject1403423e0* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_1458e3c50 = nullptr;
}
}   // namespace f4m_1403423e0

// @f4 0x140342420
// AutoLoadDoorRolloverEvent::~AutoLoadDoorRolloverEvent
namespace f4m_140342430 {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void AutoLoadDoorRolloverEvent_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342430

// @f4 0x140342600
// ConcreteFormFactory<TESObjectDOOR,32>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140342610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectDOOR;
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

ConcreteFormFactory<TESObjectDOOR, 32>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140342610
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140342670
// ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140342680 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectDOOR;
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

ConcreteFormFactory<TESObjectDOOR, 32>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140342680
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403426e0
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::`scalar deleting destructor'
namespace f4m_1403426f0 {
extern void* DAT_1458e3c58;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfAutoLoadDoorRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfAutoLoadDoorRolloverEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_1458e3c58 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403426f0

// @f4 0x140342750
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::`scalar deleting destructor'
namespace f4m_140342760 {
extern void* DAT_1458e3c50;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearQuickContainerEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearQuickContainerEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_1458e3c50 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140342760

// @f4 0x1403427c0
// `anonymous namespace'::AutoDoorFadeCallback::`scalar deleting destructor'
namespace f4m_1403427d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c7dad8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoDoorFadeCallback_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c7dad8;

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
}   // namespace f4m_1403427d0

// @f4 0x140342810
// AutoLoadDoorRolloverData::`scalar deleting destructor'
namespace f4m_140342820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* AutoLoadDoorRolloverData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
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
}   // namespace f4m_140342820

// @f4 0x140342870
// IFadeDoneCallback::`scalar deleting destructor'
namespace f4m_140342880 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c7dad8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IFadeDoneCallback_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c7dad8;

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
}   // namespace f4m_140342880

// @f4 0x1403428c0
// `anonymous namespace'::NormalDoorFadeCallback::`scalar deleting destructor'
namespace f4m_1403428d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c7dad8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* NormalDoorFadeCallback_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c7dad8;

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
}   // namespace f4m_1403428d0

// @f4 0x140342910
// TESObjectDOOR::`scalar deleting destructor'
namespace f4m_140342920 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectDOOR_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectDOOR_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectDOOR_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140342920

// @f4 0x140342970
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140342980 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BSTEventSinkAutoLoadDoorRolloverEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_Add_3(BSTEventSinkAutoLoadDoorRolloverEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(data)[index]) BSTEventSinkAutoLoadDoorRolloverEvent*(item);
    }
    return index;
}
}   // namespace f4m_140342980

// @f4 0x1403429d0
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403429e0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTEventSinkClearQuickContainerEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_Add_4(BSTEventSinkClearQuickContainerEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkClearQuickContainerEvent**>(data)[index]) BSTEventSinkClearQuickContainerEvent*(item);
    }
    return index;
}
}   // namespace f4m_1403429e0

// @f4 0x140342a30
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140342a40 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_5(BSTEventSinkDoorLockpick_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_Add_5(BSTEventSinkDoorLockpick_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDoorLockpick_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDoorLockpick_Event**>(data)[index]) BSTEventSinkDoorLockpick_Event*(item);
    }
    return index;
}
}   // namespace f4m_140342a40

// @f4 0x140342a90
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140342aa0 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace f4m_140342aa0

// @f4 0x140342ad0
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140342ae0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace f4m_140342ae0

// @f4 0x140342b10
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140342b20 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace f4m_140342b20

// @f4 0x140342b50
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140342b60 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140342b60

// @f4 0x140342b80
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140342b90 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearQuickContainerEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140342b90

// @f4 0x140342bb0
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140342bc0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDoorLockpick_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140342bc0

// @f4 0x140342be0
// BSTOptional<AutoLoadDoorRolloverData>::ClearValue   bstoptional.h:187
namespace f4m_140342bf0 {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTOptional_ClearValue(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140342bf0

// @f4 0x140342c50
// ConcreteFormFactory<TESObjectDOOR,32>::Create   tesform.h:210
namespace f4m_140342c60 {
class MemoryManager;
class TESObjectDOOR;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectDOOR* TESObjectDOOR_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectDOOR* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectDOOR* ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x150;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectDOOR_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140342c60

// @f4 0x140342ce0
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140342cf0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140342cf0

// @f4 0x140342cf0
// BSTOptional<AutoLoadDoorRolloverData>::DestructValue   bstoptional.h:368
namespace f4m_140342d00 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void BSFixedStringCS_dtor(void* apThis);

void BSTOptional_DestructValue(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k8);
	apThis->u10 = 0;
}
}   // namespace f4m_140342d00

// @f4 0x140342d20
// ConcreteFormFactory<TESObjectDOOR,32>::GetFormID   tesform.h:219
namespace f4m_140342d30 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectDOORFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x20);
}
}   // namespace f4m_140342d30

// @f4 0x140342d30
// ConcreteFormFactory<TESObjectDOOR,32>::GetFormName   tesform.h:215
namespace f4m_140342d40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140342d40

// @f4 0x140342d40
// BSTArray<TESForm *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140342d50 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140342d50

// @f4 0x140342d50
// DoorTeleportData::GetInstant   teleportdata.h:69
namespace f4m_140342d60 {
struct Flags
{
	char pad00[0x24];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool DoorTeleportData_GetInstant(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140342d60

// @f4 0x140342d60
// TESForm::GetNonOccluder   tesform.h:523
namespace f4m_140342d70 {
// src: reasoned - flag bit 4 of the word at +0x10.
struct FlaggedObject
{
	bool TESForm_GetNonOccluder() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t flags;  // 10
};

bool FlaggedObject::TESForm_GetNonOccluder() const
{
	return (flags >> 4) & 1 ? true : false;
}
}   // namespace f4m_140342d70

// @f4 0x140342d70
// ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>::GetObjectCategory   tesform.h:235
namespace f4m_140342d80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectDOORFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140342d80

// @f4 0x140342d80
// ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>::GetObjectName   tesform.h:233
namespace f4m_140342d90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140342d90

// @f4 0x140342d90
// ConcreteObjectFormFactory<TESObjectDOOR,32,4,3>::GetObjectType   tesform.h:234
namespace f4m_140342da0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectDOORFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4);
}
}   // namespace f4m_140342da0

// @f4 0x140342da0
// DoorTeleportData::GetRelativePosition   teleportdata.h:75
namespace f4m_140342db0 {
struct Flags
{
	char pad00[0x24];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool DoorTeleportData_GetRelativePosition(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140342db0

// @f4 0x140342db0
// ProcessLists::GetUpdateInPlayerCell   processlists.h:150
namespace f4m_140342dc0 {
// movzx eax, byte ptr [rcx + 0x217]. // src: reasoned name

unsigned char ProcessLists_GetUpdateInPlayerCell(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x217);
}
}   // namespace f4m_140342dc0

// @f4 0x140342dc0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140342dd0 {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* g_1458e3c58;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton::KillSDM()
{
    if (g_1458e3c58) {
        g_1458e3c58->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        g_1458e3c58 = nullptr;
    }
}
}   // namespace f4m_140342dd0

// @f4 0x140342df0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140342e00 {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* g_1458e3c50;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton::KillSDM()
{
    if (g_1458e3c50) {
        g_1458e3c50->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        g_1458e3c50 = nullptr;
    }
}
}   // namespace f4m_140342e00

// @f4 0x140342e20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140342e30 {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* g_1458e3c58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase::KillSDM()
{
    if (g_1458e3c58) {
        g_1458e3c58->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        g_1458e3c58 = nullptr;
    }
}
}   // namespace f4m_140342e30

// @f4 0x140342e50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140342e60 {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* g_1458e3c50;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase::KillSDM()
{
    if (g_1458e3c50) {
        g_1458e3c50->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        g_1458e3c50 = nullptr;
    }
}
}   // namespace f4m_140342e60

// @f4 0x140342e80
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140342e90 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace f4m_140342e90

// @f4 0x140342eb0
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140342ec0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearQuickContainerEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace f4m_140342ec0

// @f4 0x140342ee0
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140342ef0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDoorLockpick_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace f4m_140342ef0

// @f4 0x140342f10
// BSTEventSource<AutoLoadDoorRolloverEvent>::Notify   bstevent.h:207
namespace f4m_140342f20 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140342f20Functor {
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
        Unknown140342f20Functor functor;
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

class UnknownEvent140342f20;
class Unknown140342f20;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140342f20 {
public:
    virtual ~UnknownSink140342f20();
    virtual int ProcessEvent(const UnknownEvent140342f20* event, Unknown140342f20* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140342f20 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140342f20*> sinks;
    BSTArray<UnknownSink140342f20*> pendingRegisters;
    BSTArray<UnknownSink140342f20*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140342f20* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140342f20::BSTEventSource_Notify_2(const UnknownEvent140342f20* event)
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
}   // namespace f4m_140342f20

// @f4 0x140343210
// BSTEventSource<ClearQuickContainerEvent>::Notify   bstevent.h:207
namespace f4m_140343220 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140343220Functor {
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
        Unknown140343220Functor functor;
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

class UnknownEvent140343220;
class Unknown140343220;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140343220 {
public:
    virtual ~UnknownSink140343220();
    virtual int ProcessEvent(const UnknownEvent140343220* event, Unknown140343220* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140343220 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140343220*> sinks;
    BSTArray<UnknownSink140343220*> pendingRegisters;
    BSTArray<UnknownSink140343220*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140343220* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140343220::BSTEventSource_Notify(const UnknownEvent140343220* event)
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
}   // namespace f4m_140343220

// @f4 0x140343510
// BSTEventSource<DoorLockpick::Event>::Notify   bstevent.h:207
namespace f4m_140343520 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140343520Functor {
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
        Unknown140343520Functor functor;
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

class UnknownEvent140343520;
class Unknown140343520;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140343520 {
public:
    virtual ~UnknownSink140343520();
    virtual int ProcessEvent(const UnknownEvent140343520* event, Unknown140343520* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140343520 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140343520*> sinks;
    BSTArray<UnknownSink140343520*> pendingRegisters;
    BSTArray<UnknownSink140343520*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140343520* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140343520::BSTEventSource_Notify_3(const UnknownEvent140343520* event)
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
}   // namespace f4m_140343520

// @f4 0x140343940
// `anonymous namespace'::NormalDoorFadeCallback::OnFadeComplete   tesobjectdoor.cpp:1303
namespace f4m_140343950 {
extern void TESObjectDOOR_HandlePlayerTeleport(void *object, const uint32_t *handle);
// src: RTTI for NormalDoorFadeCallback, reasoned forwarding of the stored
// handle.
void InvokeDoorFadeCallback(const void *callback) {
  const uint8_t *data = static_cast<const uint8_t *>(callback);
  void *object = *reinterpret_cast<void *const *>(data + 0x10);
  if (object) {
    uint32_t handle = *reinterpret_cast<const uint32_t *>(data + 0x18);
    TESObjectDOOR_HandlePlayerTeleport(object, &handle);
  }
}
}   // namespace f4m_140343950

// @f4 0x140343970
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140343980 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct AutoLoadDoorRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent >* g_1458e3c58;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_1458e3c58) {
        g_1458e3c58->~EventSource();
        g_1458e3c58 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140343980

// @f4 0x1403439b0
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_1403439c0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ClearQuickContainerEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ClearQuickContainerEvent >* g_1458e3c50;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ClearQuickContainerEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_1458e3c50) {
        g_1458e3c50->~EventSource();
        g_1458e3c50 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1403439c0

// @f4 0x140343b00
// ActorValue::QLOCKPICKING   actorvalue.h:230
namespace f4m_140343b10 {
// ActorValue_QLOCKPICKING: the pointer at +0x138 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140343b10 {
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
    void*    value;  // 138
};

Inner_140343b10* BSTSingletonImplicit_QInstance();

void* ActorValue_QLOCKPICKING()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140343b10

// @f4 0x140343b50
// BSTEventSource<DoorLockpick::Event>::RegisterSink   bstevent.h:131
namespace f4m_140343b60 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140343b60

// @f4 0x140343d00
// BSTArray<TESForm *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140343d10 {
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
}   // namespace f4m_140343d10

// @f4 0x140343da0
// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140343db0 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    size -= count;
}
}   // namespace f4m_140343db0

// @f4 0x140343e00
// BSTArray<BSTEventSink<ClearQuickContainerEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140343e10 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkClearQuickContainerEvent*));
    size -= count;
}
}   // namespace f4m_140343e10

// @f4 0x140343e60
// BSTArray<BSTEventSink<DoorLockpick::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140343e70 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_3(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_RemoveFast_3(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkDoorLockpick_Event*));
    size -= count;
}
}   // namespace f4m_140343e70

// @f4 0x140343ec0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140343ed0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast_4(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast_4(Iterator pos)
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
}   // namespace f4m_140343ed0

// @f4 0x140343f50
// PlayerCharacter::SetForceActivateRef   playercharacter.h:870
namespace f4m_140343f60 {
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Target_140343f60 {
    uint8_t unk00[0xa58];
    uint32_t unk0a58;
};

struct Source_140343f60 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" void PlayerCharacter_SetForceActivateRef(Target_140343f60* self, Source_140343f60* src)
{
    uint32_t value;
    if (src != nullptr && (src->unk28 & 0x3ff) == 0) {
        value = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&value);
    }
    self->unk0a58 = value;
}
}   // namespace f4m_140343f60

// @f4 0x140343ff0
// BSTEventSource<DoorLockpick::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140344000 {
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
void BSTArray_RemoveFast_3(ListedObjectArray* array, uint32_t index, uint32_t count);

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
            BSTArray_RemoveFast_3(&active, index, 1);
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
}   // namespace f4m_140344000

// @f4 0x1429c5d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c5d40 {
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
}   // namespace f4m_1429c5d40

// @f4 0x1429c5d60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c5d70 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c5d70

// @f4 0x1429c5d70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429c5d80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c5d80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429c5d80

// @f4 0x1429c5dc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c5dd0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c5dd0

// @f4 0x1429c5dd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429c5de0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c5de0

// @f4 0x1429c5de0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c5df0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c5df0

// @f4 0x1429c5df0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_1429c5e00 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c5e00

// @f4 0x1429c5e00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c5e10 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429c5e10

// @f4 0x1429c5e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429c5e20 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429c5e20

// @f4 0x1429c5e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429c5e30 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429c5e30

// @f4 0x1429c5e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c5e40 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429c5e40

// @f4 0x1429c5e40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c5e50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c5e50

// @f4 0x1429c5e60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c5e70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c5e70

// @f4 0x1429c5e80
// `anonymous namespace'::`dynamic initializer for 'DOORregister''   tesobjectdoor.cpp:146
namespace f4m_1429c5e90 {
extern unsigned char DAT_1458e3ac1[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsDOOR_f();

void init_DOORregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3ac1, 0x20, GetComponentsDOOR_f);
}
}   // namespace f4m_1429c5e90

// @f4 0x1429c5ea0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c5eb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c5eb0

// @f4 0x1429c5eb0
// `dynamic initializer for 'KeywordNoPackageLockUnlockDO_SC''   tesobjectdoor.cpp:106
namespace f4m_1429c5ec0 {
struct Setting;
extern Setting KeywordNoPackageLockUnlockDO_SC_f;
extern const char DAT_142c7dd30[];

void BGSDefaultObject_ctor(Setting* setting, const char* name, uint8_t kind, const char* description);
void destroy_KeywordNoPackageLockUnlockDO_SC();
void atexit_f(void (*cleanup)());

void init_KeywordNoPackageLockUnlockDO_SC()
{
    BGSDefaultObject_ctor(&KeywordNoPackageLockUnlockDO_SC_f, "KeywordNoPackageLockUnlock_DO", 4, DAT_142c7dd30);
    atexit_f(destroy_KeywordNoPackageLockUnlockDO_SC);
}
}   // namespace f4m_1429c5ec0

// @f4 0x1429c5ef0
// `dynamic initializer for 'TransitionCellBoundObject''   tesobjectdoor.cpp:103
namespace f4m_1429c5f00 {
struct Setting_1429c5f00;
struct Default_1429c5f00;

extern Setting_1429c5f00 TransitionCellBoundObject_f;
extern Default_1429c5f00 DAT_142c7dba0;

void BGSDefaultObject_ctor(Setting_1429c5f00* object, const char* name, uint8_t formType, Default_1429c5f00* defaults);
void destroy_TransitionCellBoundObject();                   // exit-time clean-up for this initialiser
int  atexit_f(void (*function)()); // atexit

// Start-up initialiser for the "TransitionCellBoundObject_DO" default object.
void init_TransitionCellBoundObject()
{
    BGSDefaultObject_ctor(&TransitionCellBoundObject_f, "TransitionCellBoundObject_DO", 0x1B, &DAT_142c7dba0);
    atexit_f(destroy_TransitionCellBoundObject);
}
}   // namespace f4m_1429c5f00

// @f4 0x1429c5f30
// `dynamic initializer for 'TransitionCellEnterEffect''   tesobjectdoor.cpp:104
namespace f4m_1429c5f40 {
extern unsigned char TransitionCellEnterEffect_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_TransitionCellEnterEffect();

void init_TransitionCellEnterEffect()
{
    BGSDefaultObject_ctor(TransitionCellEnterEffect_f, "TransitionCellEnterEffect_DO", 0x5d, "This image space effect is played on entering an transition cell.");
    atexit_f(destroy_TransitionCellEnterEffect);
}
}   // namespace f4m_1429c5f40

// @f4 0x1429c5f70
// `dynamic initializer for 'TransitionCellExitEffect''   tesobjectdoor.cpp:105
namespace f4m_1429c5f80 {
extern unsigned char TransitionCellExitEffect_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_TransitionCellExitEffect();

void init_TransitionCellExitEffect()
{
    BGSDefaultObject_ctor(TransitionCellExitEffect_f, "TransitionCellExitEffect_DO", 0x5d, "This image space effect is played on exiting an transition cell.");
    atexit_f(destroy_TransitionCellExitEffect);
}
}   // namespace f4m_1429c5f80

// @f4 0x1429c6100
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c6110 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c6110

// @f4 0x1429c6120
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c6130 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c6130

// @f4 0x1429c6140
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c6150 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c6150

// @f4 0x1429c61d0
// `dynamic initializer for 'fNormalDoorFadeWait''   tesobjectdoor.cpp:100
namespace f4m_1429c61e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fNormalDoorFadeWait_f;
void DestroyINISetting_fNormalDoorFadeWait_General();
int atexit_f(void (*apFunc)());

// src: STRING "fNormalDoorFadeWait:General"
void InitINISetting_fNormalDoorFadeWait_General()
{
    INISettingCollection::Register(&fNormalDoorFadeWait_f, 0.01f);
    atexit_f(DestroyINISetting_fNormalDoorFadeWait_General);
}
}   // namespace f4m_1429c61e0

// @f4 0x1429c62b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c62c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c62c0

// @f4 0x1429c62d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c62e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c62e0

// @f4 0x1429c62f0
// `anonymous namespace'::`dynamic initializer for 'sDoorFactory''   tesobjectdoor.cpp:129
namespace f4m_1429c6300 {
extern void* sDoorFactory_f;
extern void* DAT_142c7de78[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sDoorFactory();
int atexit_f(void (*apFunc)());

void init_sDoorFactory()
{
	IFormFactory_RegisterFormFactory(0x20, &sDoorFactory_f);
	sDoorFactory_f = DAT_142c7de78;
	atexit_f(destroy_sDoorFactory);
}
}   // namespace f4m_1429c6300

// @f4 0x1429c6380
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c6390 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3be4;
extern "C" float DAT_1458e3be8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3be4 = v;
    DAT_1458e3be8 = v;
}
}   // namespace f4m_1429c6390

// @f4 0x1429c63b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c63c0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3bd4;
extern "C" float DAT_1458e3bd8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3bd4 = v;
    DAT_1458e3bd8 = v;
}
}   // namespace f4m_1429c63c0

// @f4 0x142b65140
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b65150 {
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
void DestroyNiPtrArray_142b65150() {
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
}   // namespace f4m_142b65150

// @f4 0x142b651a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b651b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b651b0

// @f4 0x142b651b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b651c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b651c0

// @f4 0x142b651c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b651d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b651d0

// @f4 0x142b651d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b651e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b651e0

// @f4 0x142b651e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b651f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b651f0

// @f4 0x142b651f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b65200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b65200

// @f4 0x142b65200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b65210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b65210

// @f4 0x142b65210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b65220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b65220

// @f4 0x142b65220
// `dynamic atexit destructor for 'KeywordNoPackageLockUnlockDO_SC''
namespace f4m_142b65230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNoPackageLockUnlockDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordNoPackageLockUnlockDO_SC() { BGSDefaultObject_dtor(&KeywordNoPackageLockUnlockDO_SC_f); }
}   // namespace f4m_142b65230

// @f4 0x142b65230
// `dynamic atexit destructor for 'TransitionCellBoundObject''
namespace f4m_142b65240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellBoundObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_TransitionCellBoundObject_2() { BGSDefaultObject_dtor(&TransitionCellBoundObject_f); }
}   // namespace f4m_142b65240

// @f4 0x142b65240
// `dynamic atexit destructor for 'TransitionCellEnterEffect''
namespace f4m_142b65250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellEnterEffect_f;
void BGSDefaultObject_dtor(void *object);

void destroy_TransitionCellEnterEffect() { BGSDefaultObject_dtor(&TransitionCellEnterEffect_f); }
}   // namespace f4m_142b65250

// @f4 0x142b65250
// `dynamic atexit destructor for 'TransitionCellExitEffect''
namespace f4m_142b65260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellExitEffect_f;
void BGSDefaultObject_dtor(void *object);

void destroy_TransitionCellExitEffect() { BGSDefaultObject_dtor(&TransitionCellExitEffect_f); }
}   // namespace f4m_142b65260

// @f4 0x142b65260
// `DoorLockpick::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b65270 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458e3c28;
extern ElementArray DAT_1458e3c10;
extern ElementArray DAT_1458e3bf8;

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
    DestroyArray(&DAT_1458e3c28);
    DestroyArray(&DAT_1458e3c10);
    DestroyArray(&DAT_1458e3bf8);
}
}   // namespace f4m_142b65270

// @f4 0x142b65450
// `dynamic atexit destructor for 'fNormalDoorFadeWait''
namespace f4m_142b65460 {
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

// The INI setting "fNormalDoorFadeWait:General".
extern SettingT<INISettingCollection> fNormalDoorFadeWait_f;

// Exit-time destructor of the INI setting "fNormalDoorFadeWait:General".  src: STRING "fNormalDoorFadeWait:General" (the setting's key)
void DestroyINISetting_fNormalDoorFadeWait_General()
{
    fNormalDoorFadeWait_f.~SettingT();
}
}   // namespace f4m_142b65460
