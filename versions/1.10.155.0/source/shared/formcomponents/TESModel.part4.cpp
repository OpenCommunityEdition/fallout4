#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"

// @f4 0x14015fd90
// TESModel::InitializeDataComponent   tesmodel.cpp:72
namespace f4m_14015fda0 {
namespace BSResource
{
    struct ID;
}

void BSFixedString_ctor_2(BSFixedString* a_string, const char* a_text);
BSFixedString* BSFixedString_op_assign(BSFixedString* a_this, const BSFixedString* a_other);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*a_function)());

struct Saved { unsigned int value; };

class BaseFormComponent
{
public:
    virtual void InitializeDataComponent();
};

class TESModel : public BaseFormComponent
{
public:
    virtual void InitializeDataComponent();

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

extern __declspec(thread) unsigned int etMemContextS;
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x14015fda0
void TESModel::InitializeDataComponent()
{
    Saved previous = { etMemContextS };
    etMemContextS = 0x62;

    unsigned int flags = DAT_1458d4178;
    if (!(flags & 1))
    {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign(&cModel, &DAT_1458d4170);
    pTexturesA = 0;
    pAddonsA = 0;
    pMaterialsA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    uiNumAddons = 0;
    NumMaterials = 0;
    cFlags = 0;
    etMemContextS = previous.value;
}
}   // namespace f4m_14015fda0

// @f4 0x14015fe40
// TESModel::ClearDataComponent   tesmodel.cpp:103
namespace f4m_14015fe50 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};


class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESModel : public BaseFormComponent {
public:
    virtual void ClearDataComponent();

    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
};

// src: PC_PDB_2019 0x14015fe50
void TESModel::ClearDataComponent()
{
    MemoryContextScope scope(0x62);
    void* a = pTexturesA;
    GetMemoryManager().Deallocate(a, false);
    void* b = pAddonsA;
    pTexturesA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    GetMemoryManager().Deallocate(b, false);
    void* c = pMaterialsA;
    pAddonsA = 0;
    uiNumAddons = 0;
    GetMemoryManager().Deallocate(c, false);
    pMaterialsA = 0;
    NumMaterials = 0;
    scope.Restore();
}
}   // namespace f4m_14015fe50

// @f4 0x14015ff60
// TESModel::CopyComponent   tesmodel.cpp:542
namespace f4m_14015ff70 {
// Base of every form component.  src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyComponent(BaseFormComponent* other);  // slot 6
};

// Form component naming a model file.  src: RTTI
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();            // slot 7
    virtual void SetModel(const char* model);  // slot 8
};

// Model component of a weapon/armor addon.  src: RTTI
class TESModelRDT : public TESModel
{
public:
    void TESModel_CopyComponent(BaseFormComponent* other);
};

// CopyComponent: takes the model path from another model component.
void TESModelRDT::TESModel_CopyComponent(BaseFormComponent* other)
{
    TESModel* model = dynamic_cast<TESModel*>(other);
    if (model)
        SetModel(model->GetModel());
}
}   // namespace f4m_14015ff70

// @f4 0x14015ffc0
// TESModel::LoadFlags   tesmodel.cpp:345
namespace f4m_14015ffd0 {
uint64_t TESFile_GetChunkData(uint64_t, uint64_t, uint32_t);

uint32_t TESModel_LoadFlags(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    TESFile_GetChunkData(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    const uint8_t value2 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x2c) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_14015ffd0

// @f4 0x140160000
// TESModel::SetModel   tesmodel.cpp:122
namespace f4m_140160010 {
struct FixedString
{
    const char* text;
};

struct ModelMaterialSwap
{
    void* vtable;
    FixedString modelPath;
};

extern __declspec(thread) int32_t etMemContextS;

FixedString* BSFixedString_op_shift_left(FixedString* string, const char* text);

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

void TESModel_SetModel(ModelMaterialSwap* model, const char* path)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    BSFixedString_op_shift_left(&model->modelPath, path);
    scope.Leave();
}
}   // namespace f4m_140160010

// @f4 0x140160050
// TESModel::GetDistantModelName   tesmodel.cpp:133
namespace f4m_140160060 {
struct ModelComponent;
typedef const char* (*GetModelPath)(const ModelComponent* model);

struct ModelComponent
{
    const GetModelPath* virtualMethods;

    const char* ModelPath() const
    {
        const size_t modelPathIndex = 7;
        return virtualMethods[modelPathIndex](this);
    }
};

void TESModel_GetDistantModelName(const ModelComponent* model, char* path)
{
    const size_t pathCapacity = 260;
    strcpy_s(path, pathCapacity, model->ModelPath());
    if (char* extension = strrchr(path, '.'))
        strcpy_s(extension, pathCapacity - (extension - path), "_far.NIF");
}
}   // namespace f4m_140160060

// @f4 0x140160220
// TESModel::LoadModelChildDataChunkIntoArrays   tesmodel.cpp:498
namespace f4m_140160230 {
// src: PC_PDB_2019 0x140160230
namespace BSResource {
    struct ID;
}
class TESFile;

namespace {
    template <class Allocator>
    void LoadModelChildDataChunkIntoArrays_Helper(
        BSTArray<BSResource::ID, Allocator>& arTextureA,
        unsigned char& aruiNumTexturesSRGB,
        BSTArray<unsigned int, Allocator>& arAddOnsA,
        BSTArray<BSResource::ID, Allocator>& arMaterialsA,
        TESFile* apFile);
}

class TESModel
{
public:
    static void LoadModelChildDataChunkIntoArrays(
        BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arTextureA,
        unsigned char& aruiNumTexturesSRGB,
        BSTArray<unsigned int, BSTArrayHeapAllocator>& arAddOnsA,
        BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arMaterialsA,
        TESFile* apFile);
};

// src: PC_PDB_2019 0x140160230
void TESModel::LoadModelChildDataChunkIntoArrays(
    BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arTextureA,
    unsigned char& aruiNumTexturesSRGB,
    BSTArray<unsigned int, BSTArrayHeapAllocator>& arAddOnsA,
    BSTArray<BSResource::ID, BSTArrayHeapAllocator>& arMaterialsA,
    TESFile* apFile)
{
    LoadModelChildDataChunkIntoArrays_Helper(
        arTextureA, aruiNumTexturesSRGB, arAddOnsA, arMaterialsA, apFile);
}
}   // namespace f4m_140160230

// @f4 0x140160550
// TESModel::GetModelLength   tesmodel.cpp:586
namespace f4m_140160560 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BSFixedString_QLength(uint64_t);
uint64_t TESBipedModelForm_GetWorldTESModel(uint64_t, uint64_t);

extern unsigned char DAT_1436ce358[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cb328[];

uint64_t TESModel_GetModelLength(uint64_t arg1)
{
    const uint64_t callResult1 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce358), 0);
    if (!(callResult1 != 0)) {
        const uint64_t callResult2 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cb328), static_cast<uint32_t>(callResult1));
        const uint64_t callResult3 = TESBipedModelForm_GetWorldTESModel(arg1, callResult2);
        if (!(callResult3 != 0)) {
            return callResult3;
        }
        return BSFixedString_QLength(callResult3 + 0x8);
    }
    return BSFixedString_QLength(callResult1 + 0x8);
}
}   // namespace f4m_140160560

// @f4 0x1401605d0
// TESModel::GetModel   tesmodel.cpp:602
namespace f4m_1401605e0 {
struct TESForm {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual const char* GetName();
    uint8_t pad8[0x12];
    uint8_t formType;
};

struct TESObjectREFR;

extern uint8_t DAT_142c4bb83;
extern uint8_t DAT_1436ce358[];
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436cb328[];
void* RTDynamicCast(void* obj, int offset, void* from, void* to, int isRef);
TESForm* TESBipedModelForm_GetWorldTESModel(TESForm*, TESObjectREFR*);
const char* TESNPC_GetModel(TESForm*, int);

const char* TESModel_GetModel(TESForm* form)
{
    if (form != nullptr)
    {
        TESForm* target = (TESForm*)RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436ce358, 0);
        if (target == nullptr)
        {
            TESObjectREFR* refr = (TESObjectREFR*)RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436cb328, 0);
            target = TESBipedModelForm_GetWorldTESModel(form, refr);
            if (target == nullptr)
            {
                if (form->formType == 0x2d)
                {
                    return TESNPC_GetModel(form, 0);
                }
                return reinterpret_cast<const char*>(&DAT_142c4bb83);
            }
        }
        return target->GetName();
    }
    return reinterpret_cast<const char*>(&DAT_142c4bb83);
}
}   // namespace f4m_1401605e0

// @f4 0x140160670
// TESModel::GetDistantModelName   tesmodel.cpp:146
namespace f4m_140160680 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t TESModel_GetDistantModelName(uint64_t, uint64_t);

extern unsigned char DAT_1436ce358[];
extern unsigned char DAT_1436cb140[];

void TESModel_GetDistantModelName_2(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult431 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce358), 0);
        if (!(callResult431 == 0)) {
            TESModel_GetDistantModelName(callResult431, arg1);
        }
    }
}
}   // namespace f4m_140160680

// @f4 0x1401606c0
// TESModel::GetFacebonesModelAvailability   tesmodel.cpp:157
namespace f4m_1401606d0 {
// src: PC_PDB_2019 0x1401606d0
// Shared/FormComponents/TESModel.cpp

namespace BSResource
{
    class ID;
    class Location;

    bool Exists(const char* apPath, Location* apLocation);
}

namespace BSFaceGenUtils
{
    bool VerifyFileOkay(const char* apPath, bool abCheckPath);
}

class FixedLengthMemoryManagementPol
{
public:
    char Buffer[260];  // 0x000
};

template <class T, unsigned int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const char* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const char* apString);

    const char* c_str() const { return pString ? pString : ""; }

    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void Unk08();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void Unk20();
    virtual void Unk28();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual const char* GetModelName() const;
};

class TESModel : public BaseFormComponent
{
public:
    bool GetFacebonesModelAvailability();

    BSFixedString cModel;            // 0x08
    BSResource::ID* pTexturesA;      // 0x10
    BSResource::ID* pMaterialsA;     // 0x18
    unsigned int* pAddonsA;          // 0x20
    unsigned char uiNumTextures;     // 0x28
    unsigned char uiNumTexturesSRGB; // 0x29
    unsigned char uiNumAddons;       // 0x2A
    unsigned char NumMaterials;      // 0x2B
    unsigned char cFlags;            // 0x2C
};

class NiFilename
{
public:
    bool GetFullPath(char* apPath, unsigned int auiSize) const;

    char m_directory[256];       // 0x000
    char m_drive[3];             // 0x100
    char m_extension[256];       // 0x103
    char m_filename[256];        // 0x203
    char m_subDirectory[256];    // 0x303
};

class PathParts : public NiFilename
{
public:
    PathParts(const char* apPath);
};

bool TESModel::GetFacebonesModelAvailability()
{
    const char* pModelName = GetModelName();
    if (!pModelName || !*pModelName)
        return false;

    bool bFileOkay = false;

    BSStringT<char, 260, FixedLengthMemoryManagementPol> fileName;
    fileName.Set("Meshes\\");
    fileName += GetModelName();

    bFileOkay = BSFaceGenUtils::VerifyFileOkay(fileName.c_str(), true);
    if (bFileOkay)
    {
        char filePath[260];
        PathParts faceBoneFile(fileName.c_str());

        fileName.Set(faceBoneFile.m_filename);
        fileName += "_faceBones";
        strcpy_s(faceBoneFile.m_filename, sizeof(faceBoneFile.m_filename), fileName.c_str());

        faceBoneFile.GetFullPath(filePath, sizeof(filePath));
        bFileOkay = BSResource::Exists(filePath, 0);
    }
    return bFileOkay;
}
}   // namespace f4m_1401606d0

// @f4 0x140160800
// TESModel::QueueAddons   tesmodel.cpp:1436
namespace f4m_140160810 {
class ResourceBatch {
public:
    virtual ~ResourceBatch() throw();
    unsigned char state[0x28];
    volatile long references;
    unsigned char loadState[0x4c];
    bool defer;
};

void QueuedFile_QueueMe(ResourceBatch*) throw();

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles;
}
namespace BSTextureDB {
class QueuedHandles;
}

template <class Handles>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(void* spec, uint32_t kind) throw()
        : batch(0), specification(spec), kind(kind) {}

    virtual ~BSAutoQueuedResourceCollection() throw() {
        if (batch)
            QueuedFile_QueueMe(batch);
        ResourceBatch* last = batch;
        if (last)
        {
            long count = _InterlockedDecrement(&last->references);
            if (count == 0)
                delete last;
        }
    }

    ResourceBatch* batch;
    void* specification;
    uint32_t kind;
};

typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelQueue;
typedef BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> TextureQueue;

struct QueueSpec {
    unsigned char state[0xf];
    uint8_t kind;
};

struct RecordData {
    unsigned char data[0x198];
    void* path;
};

struct ModelSource {
    unsigned char base[0x68];
    unsigned char model[0x50];
    RecordData* detail;
    unsigned char state[2];
    uint8_t flags;
};

struct ModelQueueOptions {
    uint32_t attributes;
    uint32_t index;
    uint8_t stream : 1;
    uint8_t preload : 1;
    uint8_t queue : 1;
    uint8_t track : 1;
    uint8_t blocking : 1;
    uint8_t fallback : 1;
};

struct ModelList {
    unsigned char attributes[0x20];
    uint32_t* ids;
    unsigned char flags[2];
    uint8_t count;
};

extern void* DAT_1458cf080;
ResourceBatch** BSAutoQueuedResourceCollection_op_arrow(TextureQueue*) throw();
ModelSource* TESDataHandler_GetAddonNode(void*, uint32_t) throw();
void TESModel_QueueTextures(void*, TextureQueue*, uint32_t) throw();
ResourceBatch** BSAutoQueuedResourceCollection_op_arrow_2(ModelQueue*) throw();
void TESModelDB_TESQueuedHandles_AddRequest(ResourceBatch*, void*, ModelQueueOptions*) throw();
uint32_t BSFixedString_QLength(void**) throw();
void* BSFixedString_QString(void**) throw();
void BSTextureDB_QueuedHandles_AddRequest(ResourceBatch*, void*, bool, bool, uint32_t, bool, bool, bool) throw();

void TESModel_QueueAddons(const ModelList& list, QueueSpec* specification, uint32_t flags) {
    if (list.count <= 0)
        return;

    const uint32_t kind = specification->kind;
    ModelQueueOptions options;
    options.attributes = 1;
    options.index = flags;
    options.stream = 1;
    options.preload = 0;
    options.queue = 1;
    options.track = 1;
    options.blocking = 0;
    options.fallback = 1;
    ModelQueue models(specification, kind);
    TextureQueue textures(specification, kind);

    (*BSAutoQueuedResourceCollection_op_arrow(&textures))->defer = false;
    for (uint32_t i = 0; i < list.count; ++i) {
        ModelSource* model = TESDataHandler_GetAddonNode(DAT_1458cf080, list.ids[i]);
        if (model && !(model->flags & 2)) {
            TESModel_QueueTextures(model->model, &textures, flags);
            ResourceBatch* modelBatch = *BSAutoQueuedResourceCollection_op_arrow_2(&models);
            TESModelDB_TESQueuedHandles_AddRequest(modelBatch, model->model, &options);
            RecordData* detail = model->detail;
            if (detail && BSFixedString_QLength(&detail->path)) {
                void* path = BSFixedString_QString(&detail->path);
                BSTextureDB_QueuedHandles_AddRequest(*BSAutoQueuedResourceCollection_op_arrow(&textures), path, true, false, 0, false, false, true);
            }
        }
    }
}
}   // namespace f4m_140160810

// @f4 0x140160b50
// TESModel::QueueMaterials   tesmodel.cpp:1492
namespace f4m_140160b60 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

// The object the context caches, reference-counted at +0x30.
// src: reasoned name
struct CachedObject
{
    virtual void Destroy(int aFlag);  // vtable slot 0
    char pad08[0x28];
    volatile long m_refCount;  // +0x30
};

// The context the elements are built from.  src: reasoned name
struct BuildContext
{
    char pad0[8];
    CachedObject* m_pCached;  // +0x08
    void* m_pField10;         // +0x10
    int m_iField18;           // +0x18
};

// The owner of the element data.  src: reasoned name
struct BuildOwner
{
    char pad0[0x18];
    void* m_pData;             // +0x18
    char pad20[0x0B];
    unsigned char m_ucCount;   // +0x2B
};

void* BSMaterialDB_QueuedHandles_ctor(void* aObject, int aValue, void* aSource);

// One stored element, twelve bytes.  src: reasoned name
struct Element12
{
    char pad0[12];
};
void BSMaterialDB_QueuedHandles_AddRequest(void* aObject, void* aElement, bool aFlag);

// Builds one cached object for each entry and feeds it the element.
// src: reasoned name
void TESModel_QueueMaterials(BuildOwner* self, BuildContext* ctx)
{
    for (unsigned int i = 0; i < self->m_ucCount; ++i)
    {
        if (!ctx->m_pCached)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            CachedObject* created = (CachedObject*)DAT_1438cc980.Allocate(0xd0, 0, false);
            if (created)
                created = (CachedObject*)BSMaterialDB_QueuedHandles_ctor(created, ctx->m_iField18, ctx->m_pField10);

            CachedObject* old = ctx->m_pCached;
            if (created != old)
            {
                if (created)
                    _InterlockedIncrement(&created->m_refCount);
                ctx->m_pCached = created;
                if (old)
                {
                    long count = _InterlockedDecrement(&old->m_refCount);
                    if (count == 0)
                        old->Destroy(1);
                }
            }
        }
        BSMaterialDB_QueuedHandles_AddRequest(ctx->m_pCached, &((Element12*)self->m_pData)[i], 1);
    }
}
}   // namespace f4m_140160b60

// @f4 0x140160e50
// <lambda_0bac997dfb855f81a71c336f44690f35>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140160e60 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0bac997d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140160e60

// @f4 0x140160ed0
// <lambda_96c63bcdbccf1cea72e2be644366b546>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140160ee0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_96c63bcd_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140160ee0

// @f4 0x140160f60
// <lambda_dc785359bd2c4693ed536ba2c838b4ab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140160f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dc785359_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140160f70

// @f4 0x140160fb0
// <lambda_dc785359bd2c4693ed536ba2c838b4ab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140160fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dc785359(ManagedObject* const& object)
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
}   // namespace f4m_140160fc0

// @f4 0x140161030
// <lambda_cb1b9868d4d070552bb0036395c349b6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140161040 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_cb1b9868_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140161040

// @f4 0x140161050
// <lambda_cb1b9868d4d070552bb0036395c349b6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140161060 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cb1b9868(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140161060

// @f4 0x1401618b0
// BSScrapArray<BSResource::ID>::~BSScrapArray<BSResource::ID>
namespace f4m_1401618c0 {
struct BSResource_ID;  // BSResource::ID
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSResource::ID, BSScrapArrayAllocator>
struct BSResource_IDArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSResource_IDArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401618c0

// @f4 0x1429ac870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ac880 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ac880

// @f4 0x1429ac880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ac890 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ac890

// @f4 0x1429ac890
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ac8a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ac8a0

// @f4 0x142b58140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b58150

// @f4 0x142b58150
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b58160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b58160
