#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x1406784d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406784e0 {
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
}   // namespace f4m_1406784e0

// @f4 0x140678520
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140678530 {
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
}   // namespace f4m_140678530

// @f4 0x140678770
// BSFaceGenManager::~BSFaceGenManager   bsfacegenmanager.cpp:288
namespace f4m_140678780 {
struct BSFaceGenManager;
struct Object2;

struct BSFaceGenManager
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    uint8_t pad88[0x3078];
    void* m3100; // +0x3100
    uint8_t pad3108[0x78];
    unsigned char m3180; // +0x3180
    uint8_t pad3181[0x37];
    unsigned char m31b8; // +0x31b8
    uint8_t pad31b9[0x37];
    unsigned char m31f0; // +0x31f0
    uint8_t pad31f1[0x3f];
    void* pCustomizationBuffer; // +0x3230
    int m3238; // +0x3238
    uint8_t pad323c[0x23c];
    Object2* m3478; // +0x3478
    void* m3480; // +0x3480
    uint8_t pad3488[0x8];
    int m3490; // +0x3490
    uint8_t pad3494[0x1c];
    unsigned char m34b0; // +0x34b0
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_142cea7f8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0880;
void* BSFaceGenManager_PendingCustomizationData_dtor(void*);
void* BSTObjectArena_dtor(void*);
void* BSFaceGenUtils_FaceGenData_dtor(void*);
void* BSFaceGenModelMap_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BSFaceGenManager_dtor(BSFaceGenManager* apThis)
{
    void* value5 = apThis->pCustomizationBuffer;
    if (apThis->pCustomizationBuffer != 0)
    {
        void* value3 = apThis->pCustomizationBuffer;
        if (DAT_1438cce00 != 2)
        {
            void* value = apThis->pCustomizationBuffer;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value3 = value;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 1);
        value5 = value3;
    }
    _InterlockedDecrement((long*)&apThis->m3238);
    BSFaceGenModelMap_dtor(&apThis->m34b0);
    if (apThis->m3480 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m3480);
        apThis->m3490 = 0;
    }
    BSTArrayBase_dtor(&apThis->m3490);
    BSTArrayHeapAllocator_dtor(&apThis->m3480);
    void* value14 = apThis->m3478;
    if (apThis->m3478 != 0)
    {
        void* value10 = apThis->m3478;
        if (_InterlockedDecrement((long*)&apThis->m3478->m0) == 0)
        {
            BSFaceGenUtils_FaceGenData_dtor(value10);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value10, 0);
        }
        value14 = value10;
    }
    BSFaceGenUtils_FaceGenData_dtor(&apThis->m3238);
    BSFaceGenManager_PendingCustomizationData_dtor(&apThis->m31f0);
    BSFaceGenManager_PendingCustomizationData_dtor(&apThis->m31b8);
    BSTObjectArena_dtor(&apThis->m3180);
    apThis->m3100 = 0;
    apThis->m80 = DAT_142cea7f8;
    DAT_1458d0880 = 0;
    return DAT_142cea7f8;
}
}   // namespace f4m_140678780

// @f4 0x140678a60
// BSFaceGenManager::ClearModelCache   bsfacegenmanager.cpp:339
namespace f4m_140678a70 {
struct CellPool;
struct CellSlots;
void BSResource_EntryBucketQueue_Process(CellSlots* slots, CellPool** pool);

struct CellPoolBlock {
    uint8_t unk00[0x11600];
    CellSlots* slots;
};

struct CellManager {
    uint8_t unk00[0x100];
    CellPoolBlock block;
};

extern CellManager* DAT_1458d08a0;

struct CellQueue {
    void BSFaceGenModelMap_RemoveAllUnusedModels();
};

struct CellLoader {
    void BSFaceGenManager_ClearModelCache();

    uint8_t unk00[0x34b0];
    CellQueue queue;
};

// Resets the queue and fills 32 slots from the global pool.
void CellLoader::BSFaceGenManager_ClearModelCache() {
    queue.BSFaceGenModelMap_RemoveAllUnusedModels();
    CellPoolBlock* block = &DAT_1458d08a0->block;
    CellPool* pool = reinterpret_cast<CellPool*>(block);
    CellSlots* slots = reinterpret_cast<CellSlots*>(&block->slots);
    for (int32_t i = 0; i < 0x20; ++i) {
        BSResource_EntryBucketQueue_Process(slots, &pool);
    }
}
}   // namespace f4m_140678a70

// @f4 0x140678ad0
// BSFaceGenManager::UnloadAllCachedFaceGenData   bsfacegenmanager.cpp:347
namespace f4m_140678ae0 {
extern void BSFaceGenDB_FlushReleases(bool flag);
void BSFaceGenManager_UnloadAllCachedFaceGenData()
{
    BSFaceGenDB_FlushReleases(true);
}
}   // namespace f4m_140678ae0

// @f4 0x140678ae0
// BSFaceGenManager::UnloadAllCachedModelMeshData   bsfacegenmanager.cpp:353
namespace f4m_140678af0 {
extern "C" void BSFaceGenModelMap_UnloadAllMeshData(void* arg1);
extern "C" void BSFaceGenDB_FlushReleases(uint8_t arg1);

extern "C" void BSFaceGenManager_UnloadAllCachedModelMeshData(void* self)
{
    BSFaceGenModelMap_UnloadAllMeshData((uint8_t*)self + 0x34b0);
    BSFaceGenDB_FlushReleases(1);
}
}   // namespace f4m_140678af0

// @f4 0x140678da0
// BSFaceGenManager::UnloadPresetsTextures   bsfacegenmanager.cpp:996
namespace f4m_140678db0 {
// addr: 0x140678db0
// src: reasoned; PC_PDB_2019 0x140678db0 (BSFaceGenManager::UnloadPresetsTextures)

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, int* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* p, bool a);

struct FaceGenData_140678db0 {
    long refCount;
};

extern "C" void BSFaceGenUtils_FaceGenData_dtor(FaceGenData_140678db0* self);

struct FaceGenDataPtr_140678db0 {
    FaceGenData_140678db0* ptr;
};

struct BSFaceGenManager_140678db0 {
    char pad[0x3470];
    void* presetTextures;
    FaceGenDataPtr_140678db0 presetData;
    void* presetArrayData;
    unsigned int presetArrayCapacity;
    unsigned int pad348c;
    unsigned int presetArraySize;
    unsigned int pad3494;
    unsigned int presetIndex;
};

void BSFaceGenManager_UnloadPresetsTextures(BSFaceGenManager_140678db0* self) {
    if (self->presetArrayData) {
        self->presetArraySize = 0;
    }
    self->presetIndex = 0xFFFFFFFF;
    self->presetTextures = 0;

    FaceGenDataPtr_140678db0* holder = &self->presetData;
    FaceGenData_140678db0* p = holder->ptr;
    if (p) {
        holder->ptr = 0;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_140678db0

// @f4 0x140678f90
// BSFaceGenManager::ApplyHairMorph   bsfacegenmanager.cpp:471
namespace f4m_140678fa0 {
struct Obj_140678fa0;
struct Handler_140678fa0;

Handler_140678fa0* BSFaceGenUtils_GetFaceGenMorphDataHair(Obj_140678fa0* obj);
void BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(void* self, Obj_140678fa0* obj);
void BSFaceGenMorphDataHair_ApplyMorph(Handler_140678fa0* h, Obj_140678fa0* obj, float t);

struct Owner_140678fa0
{
    void BSFaceGenManager_ApplyHairMorph(Obj_140678fa0* obj, float t);
};

void Owner_140678fa0::BSFaceGenManager_ApplyHairMorph(Obj_140678fa0* obj, float t)
{
    if (obj && t >= 0.0f)
    {
        Handler_140678fa0* h = BSFaceGenUtils_GetFaceGenMorphDataHair(obj);
        if (h)
        {
            BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(this, obj);
            BSFaceGenMorphDataHair_ApplyMorph(h, obj, t);
        }
    }
}
}   // namespace f4m_140678fa0

// @f4 0x140679000
// BSFaceGenManager::ApplyCharGenMorphToHead   bsfacegenmanager.cpp:419
namespace f4m_140679010 {
extern "C" bool TESNPC_QUsingAlternateHeadPartList(void* self);
extern "C" void* TESNPC_GetAlternateHeadPartList(void* self);
extern "C" uint32_t TESNPC_GetAlternateHeadPartListSize(void* self);
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* a, void* b, void* c, void* d, float e);
extern "C" void* DAT_1458d0880;

struct Cls_140679010 {
    uint8_t unk00[0x2d0];
    void** unk2d0;
    uint8_t unk2d8[0x10];
    uint8_t unk2e8;
};

extern "C" void BSFaceGenManager_ApplyCharGenMorphToHead(void* a, void* b, Cls_140679010* self, void* d, float e)
{
    void** rbx = self->unk2d0;
    uint64_t rdi = self->unk2e8;
    void* rbp = d;
    void* r14 = b;
    if (TESNPC_QUsingAlternateHeadPartList(self)) {
        rbx = static_cast<void**>(TESNPC_GetAlternateHeadPartList(self));
        rdi = TESNPC_GetAlternateHeadPartListSize(self);
    }
    if ((uint32_t)rdi != 0) {
        do {
            void* r8 = *rbx;
            if (r8 != nullptr) {
                BSFaceGenManager_ApplyCharGenMorphToHeadPart(DAT_1458d0880, r14, r8, rbp, e);
            }
            ++rbx;
            --rdi;
        } while (rdi != 0);
    }
}
}   // namespace f4m_140679010

// @f4 0x1406790c0
// BSFaceGenManager::ApplyCharGenMorphToHead   bsfacegenmanager.cpp:426
namespace f4m_1406790d0 {
struct TESForm;

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESForm** begin()
    {
        TESForm** first = 0;
        if (size)
            first = static_cast<TESForm**>(data);
        return first;
    }

    TESForm** end()
    {
        TESForm** last = 0;
        if (size)
            last = static_cast<TESForm**>(data) + size;
        return last;
    }
};

struct ItemList
{
    const void* const* vtable;
    ItemArray items;
};

struct ItemManager
{
    void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* target, TESForm* item, void* context, float value);
};

extern ItemManager* DAT_1458d0880;

struct ItemVisitor
{
    void BSFaceGenManager_ApplyCharGenMorphToHead_2(ItemList* list, void* target, void* unused, void* context, float value);
};

void ItemVisitor::BSFaceGenManager_ApplyCharGenMorphToHead_2(ItemList* list, void* target, void* unused, void* context, float value)
{
    for (TESForm* item : list->items)
    {
        if (item)
            DAT_1458d0880->BSFaceGenManager_ApplyCharGenMorphToHeadPart(target, item, context, value);
    }
}
}   // namespace f4m_1406790d0

// @f4 0x140679150
// BSFaceGenManager::ApplyCharGenMorphToHeadPart   bsfacegenmanager.cpp:433
namespace f4m_140679160 {
struct RefObject_140679160 {
    void** vtbl;             
    long refCount;           
};

static inline void AddRef_140679160(RefObject_140679160* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void ReleaseRef_140679160(RefObject_140679160* object)
{
    if (object) {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            ((void (*)(RefObject_140679160*))object->vtbl[1])(object);
    }
}

struct Provider_140679160 {
    void** vtbl;             
};

typedef RefObject_140679160* (*GetRefFn_140679160)(void* self);

struct RefSource_140679160 {
    void** vtbl;             
};

struct Nested_140679160 {
    uint8_t unk00[8];        
    uint64_t lock130;        
};

struct Target_140679160 {
    uint8_t unk00[0x30];           
    RefSource_140679160 refSource; 
    uint64_t lock38;               
    uint8_t unk40[0xe8];           
    Nested_140679160 nested128;    
    uint8_t unk138[0x38];          
    uint64_t unk170;               
};

struct Source_140679160 {
    void** vtbl;             
};

typedef Provider_140679160* (*GetProviderFn_140679160)(Source_140679160* self, void* arg);

struct Locals_140679160 {
    RefObject_140679160* local;  
    RefObject_140679160* ref2;   
};

int BSFixedString_QLength(void* state);
void BSFaceGenManager_GetFaceGenModel(void* controller, RefObject_140679160* ref, int mode,
                   RefObject_140679160** out, bool flag1, bool flag2, bool flag3, void* extra);
void BSFaceGenModel_ApplyMorphToExistingMesh(RefObject_140679160* effect, void* argument, Nested_140679160* nested,
                   RefObject_140679160** ref, float value, bool flag);

void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* controller, Source_140679160* source, Target_140679160* target,
                   void* argument, float value)
{
    if (target == 0)
        return;

    if (!BSFixedString_QLength(&target->lock38))
        return;

    if (source == 0)
        return;

    Provider_140679160* provider = ((GetProviderFn_140679160)source->vtbl[0x2e])(source, &target->unk170);
    if (provider == 0)
        return;

    Locals_140679160 state;
    state.ref2 = ((GetRefFn_140679160)provider->vtbl[0x0a])(provider);
    AddRef_140679160(state.ref2);

    state.local = 0;
    RefObject_140679160* ref1 = ((GetRefFn_140679160)target->refSource.vtbl[0x07])(&target->refSource);
    BSFaceGenManager_GetFaceGenModel(controller, ref1, 0, &state.local, true, false, false, 0);

    if (state.local != 0) {
        Nested_140679160* nested = &target->nested128;
        if (nested == 0)
            goto cleanup;
        if (BSFixedString_QLength(&nested->lock130))
            BSFaceGenModel_ApplyMorphToExistingMesh(state.local, argument, nested, &state.ref2, value, true);
    }

cleanup:
    ReleaseRef_140679160(state.local);
    ReleaseRef_140679160(state.ref2);
}
}   // namespace f4m_140679160

// @f4 0x140679290
// BSFaceGenManager::GetCameraPosition   bsfacegenmanager.cpp:488
namespace f4m_1406792a0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO;

// The part's member at +0xa0.  src: reasoned name
struct Part {
    char unknown000[0xa0];
    Member member;
};

// An object with an optional part at +0x34a8.  src: reasoned name
struct Owner {
    char unknown000[0x34a8];
    Part* part;

    Member* BSFaceGenManager_GetCameraPosition() const;
};

// The part's member, or the default when there is no part.
Member* Owner::BSFaceGenManager_GetCameraPosition() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace f4m_1406792a0

// @f4 0x140679b10
// BSFaceGenManager::CheckNPCUsesPreCalcFace   bsfacegenmanager.cpp:579
namespace f4m_140679b20 {
class TESFile {
public:
    bool GetMaster() const;
    unsigned char GetCompileIndex();
    char padToFilename[0x70];
    char cFilename[260];
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    char padToFormID[0x14 - sizeof(void*)];
    unsigned int formID;
    char padToKeywords[0x160 - 0x18];
};

class BGSKeyword;
class TBO_InstanceData;
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class TESNPC : public TESForm, public BGSKeywordForm {
public:
    char padToFaceNPC[0x270 - 0x168];
    TESNPC* pFaceNPC;
};

struct BGSChangeFlags { unsigned int flags; };
class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
};
class BSGameDataSystemUtility {
public:
    static bool IsDLCMasterOrCCFile(const char*);
};

extern TESNPC* DAT_1459dad98;
extern TESNPC* DAT_1459dad60;
extern BGSKeyword* DAT_1459dadd0;
extern BGSSaveLoadGame* pSaveLoadGame;

class BSFaceGenManager {
public:
    static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// src: PC_PDB_2019 0x140679b20
bool BSFaceGenManager::CheckNPCUsesPreCalcFace(TESNPC* apNPC)
{
    const BGSChangeFlags appearanceChange = { 0x800 };
    while (apNPC && apNPC->pFaceNPC)
        apNPC = apNPC->pFaceNPC;

    bool usePreCalc = apNPC && apNPC->formID != 7 && apNPC != DAT_1459dad98 &&
        apNPC != DAT_1459dad60 && !apNPC->HasKeyword(DAT_1459dadd0, 0) &&
        !pSaveLoadGame->GetChange(apNPC, appearanceChange);

    TESFile* file = apNPC ? apNPC->GetFile(-1) : 0;
    if (usePreCalc && file)
        usePreCalc = file->GetMaster() && (!file->GetCompileIndex() ||
            BSGameDataSystemUtility::IsDLCMasterOrCCFile(file->cFilename));
    return usePreCalc;
}
}   // namespace f4m_140679b20

// @f4 0x140679c00
// BSFaceGenManager::UpdatePendingCustomizationTextures   bsfacegenmanager.cpp:1045
namespace f4m_140679c10 {
// BSFaceGenManager_UpdatePendingCustomizationTextures: per-frame update of a queued actor appearance request. Under the manager's lock and a global
// spin lock it steps a small state machine: starts the next request (copies the actor's tints and hands them to
// the builder), waits for the build, finishes it, or works through an indexed list of actors.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern __declspec(thread) uint32_t etMemContextS;
extern long UpdateLock_f;

struct TintEntry {
    virtual ~TintEntry();
};

struct TintArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayBase_dtor(BSTArrayBase* p);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* p);

struct Actor {
    uint8_t unk000[0x300];
    TintArray* tints;                // +0x300
};

struct PlayerData {
    uint8_t unk000[0xd00];
    TintArray* tints;                // +0xd00
};
extern PlayerData* pPlayer;
Actor* Actor_GetNPC(PlayerData* p);
void BGSCharacterTint_Entries_CopyFrom(TintArray* dst, TintArray* src);
void* TESNPC_GetTintingTemplate(Actor* actor);
void BGSCharacterTint_Entries_MakeContiguous(TintArray* dst, void* src);

struct RequestOwner {
    uint8_t unk00[0x83];
    bool active;                     // +0x83
};

struct Request {
    Actor* actor;                    // +0x00
    void* unk08;                     // +0x08
    RequestOwner* owner;             // +0x10
    void (*callback)(void* arg);     // +0x18
    void* callbackArg;               // +0x20
    uint16_t unk28;                  // +0x28
    bool merged;                     // +0x2a
    void* builder;                   // +0x30
    Request() : actor(0), unk08(0), owner(0), callback(0), callbackArg(0), unk28(0), merged(false), builder(0) {}
};
void BSFaceGenManager_PendingCustomizationData_op_assign(Request* dst, Request* src);
void BSFaceGenManager_PendingCustomizationData_dtor(Request* p);

bool BSFaceGenUtils_PollFaceCustomizationLoads(void* builder);
void BSFaceGenUtils_RenderFaceCustomizationTextures(void* builder, void* target);
void BSFaceGenUtils_GenerateFaceCustomizationForNPC(Actor* actor, TintArray* tints, void* a, void* b);
bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(Actor* actor, TintArray* tints, void* builder, void* target, uint32_t flags, bool queued);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unk);
void BSFaceGenUtils_FaceGenData_Reset(void* p);

struct AppearanceManager;
struct ManagerRef {
    AppearanceManager* manager;
};
bool lambda_dbaf74d6_op_call(ManagerRef* ref, Request* request);

struct AppearanceManager {
    uint8_t unk0000[0x80];
    uint8_t unk0080[0x3130];         // +0x80
    uint32_t extraCount;             // +0x31b0
    uint32_t unk31b4;
    Request current;                 // +0x31b8
    Request next;                    // +0x31f0
    BSSpinLock lock;                 // +0x3228
    void* target;                    // +0x3230
    uint8_t unk3238[0x240];          // +0x3238
    void* listBuilder;               // +0x3478
    Actor** actors;                  // +0x3480
    uint8_t unk3488[0x10];
    int32_t index;                   // +0x3498
    uint32_t unk349c;
    uint32_t state;                  // +0x34a0
    uint8_t unk34a4[0x55];
    bool isPlayer;                   // +0x34f9

    void BSFaceGenManager_UpdatePendingCustomizationTextures();
};
bool BSFaceGenManager_HasNextPendingCustomization(AppearanceManager* p);
void BSFaceGenManager_OnFinishUpdateCustomization(AppearanceManager* p, Request* request);
int32_t BSFaceGenManager_GetNextPreloadingIndex(AppearanceManager* p, int32_t index);
uint32_t BSTCommonStaticMessageQueue_QCount(void* p);

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(etMemContextS) { etMemContextS = value; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct TintIterator {
    TintEntry** p;
    TintIterator(TintEntry** at) : p(at) {}
    bool operator!=(const TintIterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    TintEntry* operator*() const { return *p; }
};

static inline void ClearTints(TintArray* a)
{
    if (a->data) {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void InitTints(TintArray* a)
{
    BSTArrayHeapAllocator_ctor(a);
    BSTArrayBase_ctor(a);
    a->size = 0;
}

static inline void GatherTints(TintArray* tints, Actor* actor)
{
    TintArray* src = actor == Actor_GetNPC(pPlayer) ? pPlayer->tints : actor->tints;
    if (src)
        BGSCharacterTint_Entries_CopyFrom(tints, src);
    BGSCharacterTint_Entries_MakeContiguous(tints, TESNPC_GetTintingTemplate(actor));
}

static inline void CancelRequest(Request* r)
{
    if (r->owner)
        r->owner->active = false;
    if (r->callback)
        r->callback(r->callbackArg);
}

void AppearanceManager::BSFaceGenManager_UpdatePendingCustomizationTextures()
{
    ContextSave context(0x4e);

    BSSpinLock* held = &lock;
    BSSpinLock_Lock(held, 0);
    uint32_t spins = 0;
    if (_InterlockedCompareExchange(&UpdateLock_f, 1, 0) != 0) {
        do {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&UpdateLock_f, 1, 0) != 0);
    }
    _mm_mfence();
    switch (state) {
    case 0: {
        ManagerRef ref = { this };
        if (next.actor && next.unk08) {
            BSFaceGenManager_PendingCustomizationData_op_assign(&current, &next);
            Request empty;
            BSFaceGenManager_PendingCustomizationData_op_assign(&next, &empty);
            BSFaceGenManager_PendingCustomizationData_dtor(&empty);
        } else if (!lambda_dbaf74d6_op_call(&ref, &current)) {
            goto list;
        }
        if (current.actor && current.unk08) {
            if (current.merged) {
                uint32_t extra = extraCount;
                for (uint32_t n = BSTCommonStaticMessageQueue_QCount(unk0080) + extra; n; --n) {
                    if (!lambda_dbaf74d6_op_call(&ref, &next))
                        break;
                    if (next.actor != current.actor)
                        break;
                    BSFaceGenManager_PendingCustomizationData_op_assign(&current, &next);
                    Request empty;
                    BSFaceGenManager_PendingCustomizationData_op_assign(&next, &empty);
                    BSFaceGenManager_PendingCustomizationData_dtor(&empty);
                    current.merged = true;
                }
            }
            TintArray tints;
            InitTints(&tints);
            Actor* actor = current.actor;
            GatherTints(&tints, actor);
            if (current.merged) {
                BSFaceGenUtils_GenerateFaceCustomizationForNPC(current.actor, &tints, 0, 0);
                BSFaceGenManager_OnFinishUpdateCustomization(this, &current);
                Request empty;
                BSFaceGenManager_PendingCustomizationData_op_assign(&current, &empty);
                BSFaceGenManager_PendingCustomizationData_dtor(&empty);
            } else if (BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(current.actor, &tints, current.builder, target, 0, false)) {
                state = 1;
                isPlayer = current.actor == Actor_GetNPC(pPlayer);
            } else {
                CancelRequest(&current);
                Request empty;
                BSFaceGenManager_PendingCustomizationData_op_assign(&current, &empty);
                BSFaceGenManager_PendingCustomizationData_dtor(&empty);
            }
            {
                TintIterator it(tints.size == 0 ? 0 : (TintEntry**)tints.data);
                TintIterator end(tints.size == 0 ? 0 : (TintEntry**)tints.data + tints.size);
                auto destroy = [&]() {
                    if (*it)
                        delete *it;
                };
                for (; it != end; ++it)
                    destroy();
                ClearTints(&tints);
                ClearTints(&tints);
                BSTArrayBase_dtor(&tints);
                BSTArrayHeapAllocator_dtor(&tints);
            }
            break;
        }
    list:
        if (index != -1) {
            index = BSFaceGenManager_GetNextPreloadingIndex(this, index);
            if (index != -1) {
                Actor* actor = actors[(uint32_t)index];
                TintArray tints;
                InitTints(&tints);
                GatherTints(&tints, actor);
                BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(actor, &tints, listBuilder, target, 0, true);
                state = 3;
                {
                TintIterator it(tints.size == 0 ? 0 : (TintEntry**)tints.data);
                TintIterator end(tints.size == 0 ? 0 : (TintEntry**)tints.data + tints.size);
                auto destroy = [&]() {
                    if (*it)
                        delete *it;
                };
                for (; it != end; ++it)
                    destroy();
                ClearTints(&tints);
                ClearTints(&tints);
                BSTArrayBase_dtor(&tints);
                BSTArrayHeapAllocator_dtor(&tints);
            }
            }
        } else {
            BSFaceGenUtils_FaceGenData_Reset(unk3238);
        }
        break;
    }
    case 1:
        if (!current.builder) {
            state = 0;
        } else if (BSFaceGenUtils_PollFaceCustomizationLoads(current.builder)) {
            BSFaceGenUtils_RenderFaceCustomizationTextures(current.builder, target);
            state = 2;
        }
        break;
    case 2: {
        if (!BSFaceGenManager_HasNextPendingCustomization(this)) {
            BSFaceGenManager_OnFinishUpdateCustomization(this, &current);
            BSFaceGenUtils_FaceGenData_Reset(unk3238);
        } else {
            CancelRequest(&current);
        }
        Request empty;
        BSFaceGenManager_PendingCustomizationData_op_assign(&current, &empty);
        BSFaceGenManager_PendingCustomizationData_dtor(&empty);
        state = 0;
        isPlayer = false;
        break;
    }
    case 3:
        if (!listBuilder || BSFaceGenUtils_PollFaceCustomizationLoads(listBuilder))
            state = 0;
        break;
    }
    held->Unlock();
    _mm_mfence();
    _InterlockedExchange(&UpdateLock_f, 0);
    context.Restore();
}
}   // namespace f4m_140679c10

// @f4 0x14067a340
// BSFaceGenManager::PendingCustomizationData::PendingCustomizationData   bsfacegenmanager.cpp:799
namespace f4m_14067a350 {
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSFaceGenManager_PendingCustomizationData_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value61;
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value141 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value141)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value141;
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value311;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At30*>(value391)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value391;
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value561;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value641;
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value721));
    const uint8_t value791 = *reinterpret_cast<const uint8_t*>(arg2 + 0x29);
    *reinterpret_cast<uint8_t*>(arg1 + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value791));
    const uint8_t value861 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2a);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value861));
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value931;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value1011 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1011)->value);
    }
    return arg1;
}
}   // namespace f4m_14067a350

// @f4 0x14067a3c0
// BSFaceGenManager::PendingCustomizationData::~PendingCustomizationData   bsfacegenmanager.cpp:802
namespace f4m_14067a3d0 {
// src: PC_PDB_2019 0x14067a3d0
extern "C" void BSFaceGenUtils_FaceGenData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool free);
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;
struct FaceGenData { volatile long refcount; };
struct ObjA {
    uint8_t pad[0x28];
    volatile long refcount;   // +0x30
    virtual void Destroy(uint32_t forced) {}
};
struct ObjB { void* vtable; volatile long refcount; };
struct Race { uint8_t pad[8]; ObjB* b; ObjA* a; uint8_t pad2[0x18]; FaceGenData* face; };
void BSFaceGenManager_PendingCustomizationData_dtor(Race* self)
{
    FaceGenData* f = self->face;
    if (f) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&f->refcount);
        if (left == 0) {
            BSFaceGenUtils_FaceGenData_dtor(f);
            if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, f, false);
        }
    }
    ObjA* a = self->a;
    if (a) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&a->refcount);
        if (left == 0) a->Destroy(1);
    }
    ObjB* b = self->b;
    if (b) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&b->refcount);
        if (left == 0) {
            void** vt = *(void***)b;
            ((void(__cdecl*)(ObjB*))vt[1])(b);
        }
    }
}
}   // namespace f4m_14067a3d0

// @f4 0x14067a460
// BSFaceGenManager::PendingCustomizationData::operator=   bsfacegenmanager.cpp:806
namespace f4m_14067a470 {
struct CopyRefA {
    virtual ~CopyRefA() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct CopyRefB {
    virtual ~CopyRefB() {}
    uint8_t pad[0x28];
    uint32_t refCount; // +0x30
};

struct CopyPart {
    uint8_t data[8];
};

struct CopyRecord {
    uint64_t key;     // +0
    CopyRefA* refA;   // +8
    CopyRefB* refB;   // +0x10
    uint64_t value18; // +0x18
    uint64_t value20; // +0x20
    uint8_t flag28;
    uint8_t flag29;
    uint8_t flag2a;
    uint8_t pad2b[5];
    CopyPart part;    // +0x30
};

extern void BSTSmartPointer_op_assign(CopyPart* dst, const CopyPart* src);

CopyRecord* BSFaceGenManager_PendingCustomizationData_op_assign(CopyRecord* self, const CopyRecord* src)
{
    self->key = src->key;
    CopyRefA* oldA = self->refA;
    CopyRefA* newA = src->refA;
    if (oldA != newA) {
        if (newA) _InterlockedIncrement((long*)&newA->refCount);
        self->refA = newA;
        if (oldA) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldA->refCount);
            if (remaining == 0) oldA->DeleteThis();
        }
    }
    CopyRefB* oldB = self->refB;
    CopyRefB* newB = src->refB;
    if (oldB != newB) {
        if (newB) _InterlockedIncrement((long*)&newB->refCount);
        self->refB = newB;
        if (oldB) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldB->refCount);
            if (remaining == 0) delete oldB;
        }
    }
    self->value18 = src->value18;
    self->value20 = src->value20;
    self->flag28 = src->flag28;
    self->flag29 = src->flag29;
    self->flag2a = src->flag2a;
    BSTSmartPointer_op_assign(&self->part, &src->part);
    return self;
}
}   // namespace f4m_14067a470

// @f4 0x14067a520
// BSFaceGenManager::QueueCustomizationTexturesForNPC   bsfacegenmanager.cpp:852
namespace f4m_14067a530 {
// Forwards a pending-entry record to BSFaceGenManager_QueueCustomizationTexturesForNPC: three register-held
// references pass through, while six trailing values are laid down as stack
// arguments (flag, value, three zeroed fields and an entry reference).
void BSFaceGenManager_QueueCustomizationTexturesForNPC(void* manager, void* key, void* ref, bool flag,
                   unsigned char inFlag, void* inValue, void* unusedA,
                   void* unusedB, void* unusedC, void* inTracker);

void BSFaceGenManager_QueueCustomizationTexturesForNPC_2(void* manager, void* key, void* ref, bool flag,
                   unsigned char inFlag, void* inValue, void* inTracker)
{
    BSFaceGenManager_QueueCustomizationTexturesForNPC(manager, key, ref, flag, inFlag, inValue, 0, 0, 0, inTracker);
}
}   // namespace f4m_14067a530

// @f4 0x14067a570
// BSFaceGenManager::QueueCustomizationTexturesForNPC   bsfacegenmanager.cpp:862
namespace f4m_14067a580 {
void BSFaceGenManager_QueueCustomizationTexturesForNPC(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSFaceGenManager_QueueCustomizationTexturesForNPC_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned __int64 auiArg5)
{
	BSFaceGenManager_QueueCustomizationTexturesForNPC(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), 0, 0, 0, 0, auiArg5);
}
}   // namespace f4m_14067a580

// @f4 0x14067a5c0
// BSFaceGenManager::QueueCustomizationTexturesForNPC   bsfacegenmanager.cpp:857
namespace f4m_14067a5d0 {
void* BSFaceGenManager_QueueCustomizationTexturesForNPC(void* target, void* arg1, void* arg2, void* arg3, bool flag, void* extra, void* arg5, void* arg6,
                    void* arg7, void* arg8);

// Forwards every argument, with a null sixth argument inserted.
void* BSFaceGenManager_QueueCustomizationTexturesForNPC_4(void* target, void* arg1, void* arg2, void* arg3, bool flag, void* arg5, void* arg6, void* arg7,
                    void* arg8)
{
    return BSFaceGenManager_QueueCustomizationTexturesForNPC(target, arg1, arg2, arg3, flag, 0, arg5, arg6, arg7, arg8);
}
}   // namespace f4m_14067a5d0

// @f4 0x14067a620
// BSFaceGenManager::UpdateCustomizationTexturesForNPC   bsfacegenmanager.cpp:924
namespace f4m_14067a630 {
class NiAVObject;
namespace BGSCharacterTint {
struct Entry {
    virtual ~Entry() throw();
    void Delete() throw() { delete this; }
};
}
namespace BSFaceGenUtils {
class FaceGenData;
}

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();

struct EntryIterator {
    BGSCharacterTint::Entry **ptr;
    explicit EntryIterator(BGSCharacterTint::Entry **p) : ptr(p) {}
    BGSCharacterTint::Entry *operator*() const { return *ptr; }
    EntryIterator &operator++() { ++ptr; return *this; }
    bool operator!=(BGSCharacterTint::Entry **end) const { return ptr != end; }
};

struct TintArray : BSTArrayHeapAllocator, BSTArrayBase {
    TintArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        size = 0;
    }
    ~TintArray() throw() {
        if (data) {
            Free();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Free() throw() { Deallocate(); }
    void Clear() throw() {
        BGSCharacterTint::Entry **entries = (BGSCharacterTint::Entry **)data;
        uint32_t count = size;
        BGSCharacterTint::Entry **first = count == 0 ? 0 : entries;
        BGSCharacterTint::Entry **last = count == 0 ? 0 : entries + count;
        for (EntryIterator it(first); it != last; ++it)
            if (*it)
                (*it)->Delete();
        if (data) {
            Free();
            size = 0;
        }
    }
};

class TESNPC {
    char formState[0x300];
public:
    TintArray *pTintingEntries;
};
class Actor {
    char actorState[0xd00];
public:
    TintArray *pTintingEntries;
};

extern TESNPC *Actor_GetNPC(const Actor *self) throw();
extern void BGSCharacterTint_Entries_CopyFrom(TintArray *self, TintArray *arEntries) throw();
extern void *TESNPC_GetTintingTemplate(const TESNPC *self) throw();
extern void BGSCharacterTint_Entries_MakeContiguous(TintArray *self, void *apGroups) throw();
extern bool BSFaceGenUtils_GenerateFaceCustomizationForNPC(TESNPC &arNPC, const TintArray &arData, BSFaceGenUtils::FaceGenData *apFaceGenData, bool abForceMaxLayers) throw();

extern Actor *pPlayer;
extern __declspec(thread) bool BSFaceGenManager_bForceCustomizationIsBlocking;

struct NiRefObject {
    void *vtable;
    long refCount;
};
struct GeomPointer {
    NiAVObject *object;
    GeomPointer(NiAVObject *geom) : object(geom) {
        if (object)
            _InterlockedIncrement(&((NiRefObject *)object)->refCount);
    }
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        GeomPointer spGeom;
        void *spPendingHeadData, *pOnFinish, *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSFaceGenUtils::FaceGenData *spFaceGenData;
        PendingCustomizationData(TESNPC *npc, NiAVObject *geom, bool updateBodyTint, bool initialize, bool blocking)
            : pNPC(npc), spGeom(geom), spPendingHeadData(0), pOnFinish(0), pOnFinishData(0),
              bUpdateBodyTint(updateBodyTint), bInitialize(initialize), bBlocking(blocking), spFaceGenData(0) {}
        ~PendingCustomizationData() throw();
    };
    void UpdateCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize);
private:
    void OnFinishUpdateCustomization(const PendingCustomizationData &arData) throw();
    char managerState[0x3238];
    BSFaceGenUtils::FaceGenData *ownCustomizationData;
};


// src: PC_PDB_2019 0x14067a630
void BSFaceGenManager::UpdateCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize) {
    if (!apNPC || !ap3D)
        return;
    TintArray tintingArray;
    TintArray *source = apNPC == Actor_GetNPC(pPlayer) ? pPlayer->pTintingEntries : apNPC->pTintingEntries;
    if (source)
        BGSCharacterTint_Entries_CopyFrom(&tintingArray, source);
    BGSCharacterTint_Entries_MakeContiguous(&tintingArray, TESNPC_GetTintingTemplate(apNPC));
    BSFaceGenUtils_GenerateFaceCustomizationForNPC(*apNPC, tintingArray, (BSFaceGenUtils::FaceGenData *)&ownCustomizationData, false);
    OnFinishUpdateCustomization(PendingCustomizationData(apNPC, ap3D, abUpdateBodyTint, abInitialize, BSFaceGenManager_bForceCustomizationIsBlocking));
    tintingArray.Clear();
}
}   // namespace f4m_14067a630

// @f4 0x14067a7d0
// BSFaceGenManager::HasNextPendingCustomization   bsfacegenmanager.cpp:1033
namespace f4m_14067a7e0 {
class TESNPC;
class NiAVObject;
class BSFaceGenPendingHeadData;
namespace BSFaceGenUtils { class FaceGenData; }
template <class T> class NiPointer {
public:
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

namespace BSTLocklessQueue {
struct Cursor { __declspec(align(128)) volatile uint32_t position; };

template <class T, unsigned Capacity, unsigned Policy> class PtrMultiProdCons {
    T* slots[Capacity];
    Cursor readClaim, readCommit, writeCommit, writeClaim;
public:
    unsigned Count() const {
        const uint32_t committed = writeCommit.position;
        const uint32_t claimed = readClaim.position;
        const int read = claimed % Capacity;
        const int write = committed % Capacity;
        return write >= read ? write - read : Capacity + write - read;
    }
};
template <class Queue, class T, unsigned Capacity, unsigned Policy> class ObjQueueBase {
    T objects[Capacity];
public:
    Queue pending, available;
};
}

template <class T, unsigned Capacity> class BSTCommonStaticMessageQueue {
    typedef BSTLocklessQueue::PtrMultiProdCons<T, 2 * Capacity, 0> Ring;
    typedef BSTLocklessQueue::ObjQueueBase<Ring, T, Capacity, 0> Pool;
    Pool storage;
public:
    virtual ~BSTCommonStaticMessageQueue();
    Pool* pool;
};

struct BSTObjectArenaHeapAlloc;
template <class T, class Allocator, unsigned Capacity> class BSTObjectArena {
    struct Page { T records[Capacity]; Page* next; };
    Page* head;
    Page** tailLink;
    Page* current;
    Page* freePages;
    T* write;
    T* read;
public:
    unsigned count;
};

class BSFaceGenManager {
    struct PendingCustomizationData {
        TESNPC* npc;
        NiPointer<NiAVObject> object;
        NiPointer<BSFaceGenPendingHeadData> head;
        void (*completion)(void*);
        void* context;
        bool updateDiffuse, updateNormal, fromMainThread;
        BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> data;
    };
    bool disableCustomFaceGeneration;
    unsigned numActorsAllowedToMorph;
    long pendingLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> queue;
    BSTObjectArena<PendingCustomizationData, BSTObjectArenaHeapAlloc, 128> overflow;
    PendingCustomizationData current, next;
    bool HasNextPendingCustomization();
};

// src: PC_PDB_2019 0x14067a7e0
bool BSFaceGenManager::HasNextPendingCustomization() {
    return (next.npc && next.object.ptr) || queue.pool->pending.Count() || overflow.count;
}
}   // namespace f4m_14067a7e0

// @f4 0x14067aae0
// BSFaceGenManager::OnFinishUpdateCustomization   bsfacegenmanager.cpp:909
namespace f4m_14067aaf0 {
// src: PC_PDB_2019 0x14067aaf0

class NiAVObject;

class NiColorA {
public:
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};

class BGSCharacterTint {
public:
    class Entry;
};

class TESNPC {
public:
    void CalculateBodyTintColor(NiColorA& arColor, BGSCharacterTint::Entry* apEntry, bool abA, bool abB);
};

namespace BSFaceGenUtils {
void UpdateFaceCustomizationTexturesOnScene(NiAVObject* apRoot, TESNPC* apNPC, bool abA, bool abB);
void UpdateBodyTintColorsOnScene(NiAVObject* apRoot, const NiColorA& arColor);
}

// Marks the geometry of a scene for a later update.
struct UpdateVisitor14067aaf0 {
    bool bChanged;
};

void BSVisit_TraverseScenegraphGeometries(NiAVObject* apRoot, UpdateVisitor14067aaf0& arVisitor);

struct FaceGenOwner14067aaf0 {
    uint8_t unk00[0x83];
    bool bPending;
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC* pNPC;
        NiAVObject* p3D;
        FaceGenOwner14067aaf0* pOwner;
        void (*pfnCallback)(void*);
        void* pCallbackData;
        bool bUpdateBodyTint;
        bool bUpdateFaceA;
    };

private:
    void OnFinishUpdateCustomization(const PendingCustomizationData& arData);
};

// Finishes a face customization: applies the textures, runs the callback and refreshes the body tint when asked.
void BSFaceGenManager::OnFinishUpdateCustomization(const PendingCustomizationData& arData)
{
    BSFaceGenUtils::UpdateFaceCustomizationTexturesOnScene(arData.p3D, arData.pNPC, arData.bUpdateFaceA, false);
    if (arData.pOwner)
        arData.pOwner->bPending = false;
    if (arData.pfnCallback)
        arData.pfnCallback(arData.pCallbackData);
    if (arData.bUpdateBodyTint) {
        NiAVObject* p3D = arData.p3D;
        NiColorA kColor(0.0f, 0.0f, 0.0f, 0.0f);
        arData.pNPC->CalculateBodyTintColor(kColor, 0, true, false);
        BSFaceGenUtils::UpdateBodyTintColorsOnScene(p3D, kColor);
        UpdateVisitor14067aaf0 kVisitor = UpdateVisitor14067aaf0();
        BSVisit_TraverseScenegraphGeometries(p3D, kVisitor);
    }
}
}   // namespace f4m_14067aaf0

// @f4 0x14067ab90
// BSFaceGenManager::GetNextPreloadingIndex   bsfacegenmanager.cpp:1007
namespace f4m_14067aba0 {
struct Obj_14067aba0 {
    char pad[0x3490];
    uint32_t count;
    int pad2;
    int mode;
    uint32_t cursor;

    uint32_t BSFaceGenManager_GetNextPreloadingIndex(uint32_t index);
};

uint32_t Obj_14067aba0::BSFaceGenManager_GetNextPreloadingIndex(uint32_t index)
{
    if (mode == -2)
        return cursor;
    if (cursor != 0 && index > cursor && index != 0)
        return index - 1;
    cursor = 0;
    if (index < count - 1)
        return index + 1;
    return 0xffffffff;
}
}   // namespace f4m_14067aba0

// @f4 0x14067abe0
// BSFaceGenPendingHeadData::BSFaceGenPendingHeadData   bsfacegenmanager.cpp:1236
namespace f4m_14067abf0 {
// addr: 0x14067abf0
// src: public symbol name, PC_PDB_2019 0x14067abf0
// BSFaceGenPendingHeadData::BSFaceGenPendingHeadData(apNPC, ahActor, abChargen, abPrepareForShaders, abUpdateBodyTint, aePriority, apParent)

enum IO_TASK_PRIORITY_14067abf0 {
    IO_TASK_PRIORITY_DEFAULT_14067abf0 = 0
};

class TESNPC_14067abf0;
class BSFaceGenNiNode_14067abf0;

extern void* DAT_142cea858[];             // BSFaceGenPendingHeadData vftable

// QueuedFile::QueuedFile(IO_TASK_PRIORITY, QueuedFile*, bool)
void QueuedFile_ctor(void* apThis, IO_TASK_PRIORITY_14067abf0 aePriority, void* apParent, bool abFlag);

class QueuedFile_14067abf0 {
public:
    QueuedFile_14067abf0(IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent, bool abFlag)
    {
        QueuedFile_ctor(this, aePriority, apParent, abFlag);
    }

    void* vftable;
    uint8_t pad08[0x58];
};

// Base construction followed by the vftable install for the derived class.
class QueuedFileVtbl_14067abf0 : public QueuedFile_14067abf0 {
public:
    QueuedFileVtbl_14067abf0(IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent)
        : QueuedFile_14067abf0(aePriority, apParent, true)
    {
        vftable = DAT_142cea858;
    }
};

class BSPointerHandle_14067abf0 {
public:
    uint32_t iBits;
    BSPointerHandle_14067abf0(const BSPointerHandle_14067abf0& other) : iBits(other.iBits) {}
};

class RHandleType_14067abf0 {
public:
    void* pEntry;
    RHandleType_14067abf0() : pEntry(0) {}
};

template <class T>
class NiPointer_14067abf0 {
public:
    T* m_pObject;
    NiPointer_14067abf0() : m_pObject(0) {}
};

class BSFaceGenPendingHeadData_14067abf0 : public QueuedFileVtbl_14067abf0 {
public:
    BSFaceGenPendingHeadData_14067abf0(TESNPC_14067abf0* apNPC, BSPointerHandle_14067abf0 ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent);

    TESNPC_14067abf0* pNPC;
    BSPointerHandle_14067abf0 hActor;
    RHandleType_14067abf0 rhHeadData;
    NiPointer_14067abf0<BSFaceGenNiNode_14067abf0> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bFlag84;
    bool bUpdateBodyTint;
};

BSFaceGenPendingHeadData_14067abf0::BSFaceGenPendingHeadData_14067abf0(TESNPC_14067abf0* apNPC, BSPointerHandle_14067abf0 ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent)
    : QueuedFileVtbl_14067abf0(aePriority, apParent),
      pNPC(apNPC),
      hActor(ahActor)
{
    bChargen = abChargen;
    bPrepareForShaders = abPrepareForShaders;
    bCreated = false;
    bCustomizationPending = false;
    bFlag84 = false;
    bUpdateBodyTint = abUpdateBodyTint;
}
}   // namespace f4m_14067abf0

// @f4 0x14067ac90
// BSFaceGenPendingHeadData::GetDescription   bsfacegenmanager.cpp:1473
namespace f4m_14067aca0 {
// The reference header every form carries at +0x20: the deleting virtual and
// the reference count.  src: reasoned name (shared release code)
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    FormHandleHeader header;  // +0x20
};

// The form component that holds a form's display name.  src: reasoned name
struct TESFullName {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual const char* GetName();  // slot 8
};

// An NPC form: its full-name component sits at +0x120.  src: reasoned name
struct TESNPC {
    char pad00[0x120];
    TESFullName fullName;  // +0x120
};

// The queued head data base: the NPC it belongs to and the form handle it was
// created from.  src: RTTI (BSFaceGenPendingHeadData)
struct BSFaceGenPendingHeadData {
    char pad00[0x60];
    TESNPC* npc;      // +0x60
    uint32_t formID;  // +0x68
};

// Holds the form resolved from a handle and releases it when done.  src: reasoned name
struct FormRefHolder {
    FormRef* form;

    void Release()
    {
        if (form)
            form->header.Release();
    }
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, FormRef** out);
extern "C" void BSsprintf(char* buffer, size_t size, const char* format, ...);

// Writes a description of the queued head into the caller's buffer.
// src: reasoned name
bool BSFaceGenPendingHeadData_Describe(BSFaceGenPendingHeadData* self, char* buffer, uint32_t size)
{
    FormRefHolder holder;
    holder.form = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->formID, &holder.form);

    if (self->npc)
        BSsprintf(buffer, size, "Queued head for NPC %s", self->npc->fullName.GetName());
    else
        BSsprintf(buffer, size, "Invalid QueuedHead");

    holder.Release();

    return true;
}
}   // namespace f4m_14067aca0

// @f4 0x14067ad40
// BSFaceGenPendingHeadData::Attach   bsfacegenmanager.cpp:1464
namespace f4m_14067ad50 {
struct ReferenceState
{
    virtual void Reserved();
    virtual void ReleaseObject();

    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
        {
            ReleaseObject();
        }
    }
};

struct Target
{
    uint64_t objectState[4];
    ReferenceState reference;
};

struct TargetReference
{
    Target* object;

    void Release()
    {
        if (object)
        {
            object->reference.Release();
        }
    }
};

struct TargetHandle
{
    uint32_t value;
};

struct TargetAction
{
    uint64_t actionState[13];
    TargetHandle target;

    void BSFaceGenPendingHeadData_Attach();
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(TargetHandle* handle, Target** result);
void BSFaceGenPendingHeadData_Attach_2(TargetAction* action, Target* target);

void TargetAction::BSFaceGenPendingHeadData_Attach()
{
    TargetReference resolved = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, &resolved.object);
    TargetReference object = resolved;
    BSFaceGenPendingHeadData_Attach_2(this, object.object);
    object.Release();
}
}   // namespace f4m_14067ad50

// @f4 0x14067b380
// BSFaceGenPendingHeadData::TryCompleteTask   bsfacegenmanager.cpp:1348
namespace f4m_14067b390 {
void BSFaceGenPendingHeadData_UpdateLoadState();

void BSFaceGenPendingHeadData_TryCompleteTask(void)
{
    BSFaceGenPendingHeadData_UpdateLoadState();
    return;
}
}   // namespace f4m_14067b390

// @f4 0x14067b490
// BSFaceGenPendingHeadData::DoOnChildrenFinished   bsfacegenmanager.cpp:1269
namespace f4m_14067b4a0 {
extern "C" {
    extern void* pIOManager;
    extern void IOManager_AddTask(void* rcx, void* rdx);
}

struct FUN_14067b4a0_Object
{
    uint8_t unk00[0x34];
    uint32_t unk34;
};

extern "C" void BSFaceGenPendingHeadData_DoOnChildrenFinished(FUN_14067b4a0_Object* self)
{
    if (self->unk34 == 0)
    {
        void* arg_rcx = pIOManager;
        void* arg_rdx = self;
        IOManager_AddTask(arg_rcx, arg_rdx);
    }
}
}   // namespace f4m_14067b4a0

// @f4 0x14067b4b0
// BSFaceGenPendingHeadData::DoOnTaskFinished   bsfacegenmanager.cpp:1275
namespace f4m_14067b4c0 {
class BSFaceGenPendingHeadData;

// The face generation manager; it queues pending head data.
class BSFaceGenManager {
public:
    void IOManager_AddPostProcessTask(BSFaceGenPendingHeadData* data);  // queues the head data
};

extern BSFaceGenManager* pIOManager;  // the face generation manager

// src: RTTI .?AVBSFaceGenPendingHeadData@@; slot 12 of its vtable (inherited unchanged by derived tasks such as
// ReplaceHeadTask) hands the head data to the face generation manager. Its real name is not known yet.
class BSFaceGenPendingHeadData {
public:
    virtual void BSFaceGenPendingHeadData_DoOnTaskFinished();  // vtable slot 12
};

// Queues this head data with the face generation manager.
void BSFaceGenPendingHeadData::BSFaceGenPendingHeadData_DoOnTaskFinished()
{
    pIOManager->IOManager_AddPostProcessTask(this);
}
}   // namespace f4m_14067b4c0

// @f4 0x14067b4d0
// <lambda_8a583364d01b2f6090a6c434dd5f2686>::<lambda_8a583364d01b2f6090a6c434dd5f2686>   aiprocess.h:1380
namespace f4m_14067b4e0 {
void* lambda_8a583364_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14067b4e0

// @f4 0x14067b4e0
// <lambda_8a583364d01b2f6090a6c434dd5f2686>::operator()   aiprocess.h:1380
namespace f4m_14067b4f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8a583364_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14067b4f0

// @f4 0x14067b510
// <lambda_5c82d53b1691ab09cf40919a678e60b0>::operator()   aiprocess.h:1395
namespace f4m_14067b520 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5c82d53b_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14067b520

// @f4 0x14067b530
// `anonymous namespace'::UpdateBodyTintHelper   bsfacegenmanager.cpp:139
namespace f4m_14067b540 {
// src: PDB 1.10.155
struct TESNPC;
// src: PDB 1.10.155
struct NiAVObject;

// Color with red, green, blue and alpha components.
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// Geometry visitor that does nothing; it carries no state.
struct TintVisitor
{
    unsigned char ucUnused;
};

void TESNPC_CalculateBodyTintColor(TESNPC* apNPC, NiColorA* apColor, NiColorA* apInColor, bool abCanUseCache, bool abUnk);
void BSFaceGenUtils_UpdateBodyTintColorsOnScene(NiAVObject* apRoot, NiColorA* apColor);
void BSVisit_TraverseScenegraphGeometries(NiAVObject* apRoot, TintVisitor* apVisitor);

// src: PC_PDB_2019 0x14067b540
void UpdateBodyTintHelper_f(TESNPC* apNPC, NiAVObject* apRoot)
{
    NiColorA kbodyTint;
    kbodyTint.r = 0.0f;
    kbodyTint.g = 0.0f;
    kbodyTint.b = 0.0f;
    kbodyTint.a = 0.0f;
    TESNPC_CalculateBodyTintColor(apNPC, &kbodyTint, 0, true, false);
    BSFaceGenUtils_UpdateBodyTintColorsOnScene(apRoot, &kbodyTint);
    TintVisitor visitor = {};
    BSVisit_TraverseScenegraphGeometries(apRoot, &visitor);
}
}   // namespace f4m_14067b540

// @f4 0x14067b590
// <lambda_32f222b55999a4b1b0aef653f7f10db5>::operator()   bsfacegenmanager.cpp:145
namespace f4m_14067b5a0 {
struct RuntimeType;
extern const RuntimeType BSLightingShaderProperty_ms_RTTI;

struct Material
{
    virtual void Destroy();
    virtual void Release();
    virtual void Load();
    virtual void Save();
    virtual void Update();
    virtual uint32_t GetKind();
};

struct RenderProperty
{
    virtual void Destroy();
    virtual void Release();
    virtual const RuntimeType* GetRuntimeType() const;

    uint8_t propertyData[0x50];
    Material* material;
};

struct RenderObject
{
    uint8_t objectData[0x138];
    RenderProperty* property;
};

void BSShaderUtil_ClearRenderPasses(RenderObject* object);

struct RenderVisitor
{
    int32_t lambda_32f222b5_op_call(RenderObject* object);
};

int32_t RenderVisitor::lambda_32f222b5_op_call(RenderObject* object)
{
    if (object)
    {
        RenderProperty* property = object->property;
        if (property && property->GetRuntimeType() == &BSLightingShaderProperty_ms_RTTI)
        {
            Material* material = property->material;
            if (material && (material->GetKind() == 5 || material->GetKind() == 4))
                BSShaderUtil_ClearRenderPasses(object);
        }
    }
    return 0;
}
}   // namespace f4m_14067b5a0

// @f4 0x14067b7a0
// `anonymous namespace'::PrepareTintingArrayForNPC   bsfacegenmanager.cpp:871
namespace f4m_14067b7b0 {
template <class T> class BSTArray;

// A character's tint layers.  src: RTTI
class BGSCharacterTint {
public:
    struct Entry;
};

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

void CopyCharacterTints(TintArray* destination, TintArray* source);

class Actor;
class TESNPC;

struct PlayerTints {
    uint8_t unk00[0xd00];
    TintArray* tints;
};

extern PlayerTints* pPlayer;

struct ActorTints {
    uint8_t unk00[0x300];
    TintArray* tints;
};

ActorTints* Actor_GetNPC(PlayerTints* player);
TESNPC* TESNPC_GetTintingTemplate(ActorTints* actor);
void BGSCharacterTint_Entries_MakeContiguous(TintArray* tints, TESNPC* npc);

// Copies the actor's tint layers (the player's own list for the player) and then its base form's.
void PrepareTintingArrayForNPC_f(TintArray* tints, ActorTints* actor) {
    TintArray* source = actor == Actor_GetNPC(pPlayer) ? pPlayer->tints : actor->tints;
    if (source) {
        CopyCharacterTints(tints, source);
    }
    BGSCharacterTint_Entries_MakeContiguous(tints, TESNPC_GetTintingTemplate(actor));
}
}   // namespace f4m_14067b7b0

// @f4 0x14067b820
// <lambda_dbaf74d64a3fc663a2bde18fb1202475>::operator()   bsfacegenmanager.cpp:1059
namespace f4m_14067b830 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SimpleLock_14067b830 {
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }

    volatile long value;
};

struct Guard_14067b830 {
    SimpleLock_14067b830* pLock;
    Guard_14067b830(SimpleLock_14067b830& lock) { lock.Lock(); pLock = &lock; }
    ~Guard_14067b830() { if (pLock) pLock->Unlock(); }
};

struct Source_14067b830 {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual bool Method3();
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        const PendingCustomizationData& operator=(const PendingCustomizationData& other) throw();
        ~PendingCustomizationData() throw();

        char data[0x38];
    };
};

template <class T, int N>
struct Queue_14067b830 {
    struct Page {
        char items[N * sizeof(T)];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* tailItem;
    T* headItem;
    uint32_t size;
};

struct Manager_14067b830 {
    char pad0000[8];
    SimpleLock_14067b830 lock;
    char pad000C[0x80 - 0xC];
    Source_14067b830 source;
    char pad0088[0x3180 - 0x88];
    Queue_14067b830<BSFaceGenManager::PendingCustomizationData, 128> queue;
};

struct Lambda_14067b830 {
    Manager_14067b830* manager;
};

// src: PC_PDB_2019 0x14067b830
bool lambda_dbaf74d6_op_call(Lambda_14067b830* self, BSFaceGenManager::PendingCustomizationData& data)
{
    bool result = self->manager->source.Method3();
    if (!result) {
        Guard_14067b830 guard(self->manager->lock);
        if (self->manager->queue.size != 0) {
            data = *self->manager->queue.headItem;
            typedef BSFaceGenManager::PendingCustomizationData Item;
            typedef Queue_14067b830<Item, 128> Queue;
            Queue& queue = self->manager->queue;
            queue.headItem->~Item();
            ++queue.headItem;
            Item* pageEnd = reinterpret_cast<Item*>(queue.head->items) + 128;
            if (queue.headItem >= pageEnd) {
                Queue::Page* next = queue.head->next;
                if (queue.head == queue.tail) {
                    queue.tailItem = 0;
                    queue.headItem = 0;
                    queue.tailLink = &queue.head;
                    queue.tail = 0;
                } else {
                    queue.headItem = reinterpret_cast<Item*>(next);
                }
                queue.head->next = queue.freePages;
                Queue::Page* old = queue.head;
                queue.head = next;
                queue.freePages = old;
            }
            --queue.size;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_14067b830

// @f4 0x14067b960
// `anonymous namespace'::CreateHeadHelper   bsfacegenmanager.cpp:1288
namespace f4m_14067b970 {
struct Settings_14067b970 {
    uint8_t unk000[0x1A0];                       
    uint32_t flags;                              
};

struct NativeObject_14067b970 {
    uint8_t unk000[0x1B8];                       
    Settings_14067b970* settings;                
};

struct RefObject_14067b970 {
    virtual void unk00();
    virtual void unk08();
    long refCount;                               
};

struct RefPtr_14067b970 {
    RefObject_14067b970* object;                 
};

static inline void ReleaseRef_14067b970(RefObject_14067b970* object)
{
    long count0 = _InterlockedDecrement(&object->refCount);
    if (count0 == 0)
        object->unk08();
}

extern bool DAT_143733ce0;

NativeObject_14067b970* TESNPC_GetRootFaceNPC(NativeObject_14067b970* object);
uint64_t TESNPC_GetAlternateHeadPartListSize(uint64_t);
bool BSFaceGenManager_CheckNPCUsesPreCalcFace(NativeObject_14067b970* object);
bool BSFaceGenUtils_BuildHeadNodeForNPC(NativeObject_14067b970* object, RefPtr_14067b970* slot, void* arg);
void NiObjectGarbage_Add(RefObject_14067b970** object);
void BSFaceGenUtils_CreateHeadForNPC(NativeObject_14067b970* object, RefPtr_14067b970* slot, uint8_t flag1, uint8_t flag2, void* arg);

void CreateHeadHelper_f(NativeObject_14067b970* self, RefPtr_14067b970* slot, void* arg3, uint8_t arg4, uint8_t arg5, void* arg6)
{
    Settings_14067b970* settings = self->settings;
    uint32_t flags = settings->flags;
    if (((uint8_t)(flags >> 1) & 1) == 0)
        return;

    bool enabled = DAT_143733ce0;
    NativeObject_14067b970* object = TESNPC_GetRootFaceNPC(self);
    int32_t state = reinterpret_cast<int32_t (*)(NativeObject_14067b970*)>(&TESNPC_GetAlternateHeadPartListSize)(object);

    if (enabled)
    {
        if (BSFaceGenManager_CheckNPCUsesPreCalcFace(object) && state == 0)
        {
            if (BSFaceGenUtils_BuildHeadNodeForNPC(object, slot, arg3))
                return;
        }
        if (BSFaceGenManager_CheckNPCUsesPreCalcFace(object) && state == 0)
        {
            RefObject_14067b970* temp = slot->object;
            if (temp != 0)
                _InterlockedIncrement(&temp->refCount);
            NiObjectGarbage_Add(&temp);
            if (temp != 0)
                ReleaseRef_14067b970(temp);
            RefObject_14067b970* next = slot->object;
            if (next != 0)
            {
                slot->object = 0;
                ReleaseRef_14067b970(next);
            }
            return;
        }
    }
    BSFaceGenUtils_CreateHeadForNPC(object, slot, arg4, arg5, arg6);
}
}   // namespace f4m_14067b970

// @f4 0x14067ba90
// <lambda_b137e7bb3f6131011ec110a9b488ec6b>::operator()   bsfacegenmanager.cpp:1414
namespace f4m_14067baa0 {
extern unsigned char nodeName_f[];
extern uint32_t DAT_145a00e88;
extern unsigned char BSClothExtraData_ExtraDataStr[];

void BSFixedString_ctor(void*, const char*);
void* NiObjectNET_GetExtraData(void*, void*);
void BSClothExtraData_TeleportToMatchBoneTransform(void*, void*);
void atexit_f(void (*)());
void operator_27_destroy_nodeName();

int lambda_b137e7bb_op_call(void*, void* object)
{
    void* result = NiObjectNET_GetExtraData(object, BSClothExtraData_ExtraDataStr);
    if (result != 0) {
        if ((DAT_145a00e88 & 1) == 0) {
            DAT_145a00e88 |= 1;
            BSFixedString_ctor(nodeName_f, "head_skin");
            atexit_f(operator_27_destroy_nodeName);
        }
        BSClothExtraData_TeleportToMatchBoneTransform(result, nodeName_f);
    }
    return 0;
}
}   // namespace f4m_14067baa0

// @f4 0x14067bb00
// <lambda_b137e7bb3f6131011ec110a9b488ec6b>::<helper_func_cdecl>   bsfacegenmanager.cpp:1422
namespace f4m_14067bb10 {
// The lazily built head-skin bone name and its initialisation guard.  src: reasoned name
extern "C" char nodeName_f[];
extern "C" uint32_t DAT_145a00e88;

// The exit handler registered for that name.  src: reasoned name
extern "C" void operator_27_destroy_nodeName_2();

// The name of the source table holding the data.  src: reasoned name
extern "C" char BSClothExtraData_ExtraDataStr[];

// Ownership-checked string; its character constructor stores a reference.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* value) throw();
};

extern "C" int atexit_f(void (*handler)());
extern "C" void* NiObjectNET_GetExtraData(void* self, const char* table);
extern "C" void BSClothExtraData_TeleportToMatchBoneTransform(void* self, BSFixedString* name);

// Binds the head-skin transform name to the loaded skin file.  src: reasoned name
int lambda_b137e7bb(void* self)
{
    void* found = NiObjectNET_GetExtraData(self, BSClothExtraData_ExtraDataStr);
    if (found != NULL) {
        if ((DAT_145a00e88 & 1) == 0) {
            DAT_145a00e88 |= 1;
            new ((void*)nodeName_f) BSFixedString("head_skin");
            atexit_f(operator_27_destroy_nodeName_2);
        }
        BSClothExtraData_TeleportToMatchBoneTransform(found, (BSFixedString*)nodeName_f);
    }
    return 0;
}
}   // namespace f4m_14067bb10

// @f4 0x14067bb90
// <lambda_55eaf776a3ea4e50a9fc763b89d57dab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14067bba0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_55eaf776_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067bba0

// @f4 0x14067bc10
// <lambda_ed73199a1eb66e134c5255984016ef31>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14067bc20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ed73199a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067bc20

// @f4 0x14067bc90
// <lambda_43311f41f15caa9535a2070dafe793b8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14067bca0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_43311f41_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067bca0

// @f4 0x14067bd40
// <lambda_57a542abc0f55e64ea96f2ec23739f61>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14067bd50 {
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

bool lambda_57a542ab_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067bd50

// @f4 0x14067bd90
// <lambda_57a542abc0f55e64ea96f2ec23739f61>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14067bda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_57a542ab(ManagedObject* const& object)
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
}   // namespace f4m_14067bda0

// @f4 0x14067be10
// <lambda_5003b07f60bc3c23ec13c1b0fd539553>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14067be20 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5003b07f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14067be20

// @f4 0x14067be30
// <lambda_5003b07f60bc3c23ec13c1b0fd539553>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14067be40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5003b07f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14067be40

// @f4 0x14067bec0
// <lambda_77ea9c85673020885cf16a5cdc25c08a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14067bed0 {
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

extern Dispatcher* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_77ea9c85_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067bed0

// @f4 0x14067bf10
// <lambda_77ea9c85673020885cf16a5cdc25c08a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14067bf20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77ea9c85(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14067bf20

// @f4 0x14067bfb0
// <lambda_a9e2ff449106e393266695d6d73741f9>::operator()   aiprocess.h:1441
namespace f4m_14067bfc0 {
class TESForm;
class FormEntryArray;

struct FormEntry14067bfc0 {
    TESForm* form;
};

struct FormTypeCollector14067bfc0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14067bfc0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14067bfc0(FormTypeCollector14067bfc0* collector, const FormEntry14067bfc0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14067bfc0

// @f4 0x14067bff0
// <lambda_b6b082830131e1a84a00d88f19b4959d>::operator()   aiprocess.h:1453
namespace f4m_14067c000 {
void BSTArray_Add_2(void* apArg1);

int lambda_b6b08283_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14067c000

// @f4 0x14067c030
// <lambda_69a7574c7a3d9068a7d727ff5c4f8c50>::operator()   aiprocess.h:1441
namespace f4m_14067c040 {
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
int lambda_69a7574c_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14067c040

// @f4 0x14067c180
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::ForEach<`anonymous namespace'::ApplyCharGenMorphFunctor>   bstarray.h:688
namespace f4m_14067c190 {
struct Target;
struct Request {
    void* source;
    uint64_t unk08;
    void* extra;
    float strength;
};
struct TargetArray {
    Target** data;
    uint64_t pad08;
    uint32_t size;
    Target** begin() { Target** p = 0; if (size) p = data; return p; }
    Target** end() { Target** p = 0; if (size) p = data + size; return p; }
};
struct Holder {
    uint64_t pad00;
    TargetArray targets;
};
extern void* DAT_1458d0880;
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* mgr, void* source, Target* t, void* extra, float strength);

int BSTArray_ForEach(Holder* self, Request* req)
{
    Target** it = self->targets.begin();
    Target** last = self->targets.end();
    for (; it != last; ++it) {
        if (*it) {
            BSFaceGenManager_ApplyCharGenMorphToHeadPart(DAT_1458d0880, req->source, *it, req->extra, req->strength);
        }
    }
    return 1;
}
}   // namespace f4m_14067c190

// @f4 0x14067c200
// TESNPC::ForEachHeadPart<`anonymous namespace'::ApplyCharGenMorphFunctor>   tesnpc.h:507
namespace f4m_14067c210 {
extern uint64_t DAT_1458d0880;
uint64_t TESNPC_QUsingAlternateHeadPartList(uint64_t);
uint64_t TESNPC_GetAlternateHeadPartList(uint64_t);
uint64_t TESNPC_GetAlternateHeadPartListSize(uint64_t);
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(uint64_t, uint64_t, uint64_t, uint64_t, float);

void TESNPC_ForEachHeadPart(int64_t arg1,uint64_t *arg2)
{
  uint32_t value1;
  uint64_t value2;
  int64_t *value3;
  uint64_t value4;
  
  value3 = *(int64_t **)(arg1 + 0x2d0);
  value4 = (uint64_t)*(uint8_t *)(arg1 + 0x2e8);
  value2 = TESNPC_QUsingAlternateHeadPartList((uint64_t)(arg1));
  if ((char)value2 != 0) {
    value3 = (int64_t *)TESNPC_GetAlternateHeadPartList((uint64_t)(arg1));
    value1 = (uint32_t)(TESNPC_GetAlternateHeadPartListSize((uint64_t)(arg1)));
    value4 = (uint64_t)value1;
  }
  if ((int)value4 != 0) {
    do {
      if (*value3 != 0) {
        BSFaceGenManager_ApplyCharGenMorphToHeadPart((uint64_t)(DAT_1458d0880), (uint64_t)(*arg2), (uint64_t)(*value3), (uint64_t)(arg2[2]), *(float *)(arg2 + 3));
      }
      value3 = value3 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return;
}
}   // namespace f4m_14067c210

// @f4 0x14067c300
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFa   bsresourceentryqueue.h:275
namespace f4m_14067c310 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_14067c310

// @f4 0x14067c490
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::ProcessBusyHandles<<lambda_43311f41f15caa9535a2070dafe793b8> >   bsqueuedresourcecollection.h:192
namespace f4m_14067c4a0 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_4(void*, void*, uint32_t);
}
extern void* DAT_1458d08a0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_4((char*)DAT_1458d08a0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_14067c4a0

// @f4 0x14067c5b0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::ProcessBusyHandles<<lambda_77ea9c85673020885cf16a5cdc25c08a> >   bsqueuedresourcecollection.h:192
namespace f4m_14067c5c0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1458d08a0;
void BSResource_EntryDBBase_ForceLoadEntry_3(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_2(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1458d08a0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_3(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_14067c5c0

// @f4 0x14067c6d0
// BSVisit::TraverseScenegraphAVObjects<<lambda_b137e7bb3f6131011ec110a9b488ec6b> >   bsnodevisitation.h:431
namespace f4m_14067c6e0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_b137e7bb_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_b137e7bb_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14067c6e0

// @f4 0x14067c7a0
// BSVisit::TraverseScenegraphGeometries<<lambda_32f222b55999a4b1b0aef653f7f10db5> >   bsnodevisitation.h:165
namespace f4m_14067c7b0 {
struct Node_14067c7b0;
struct Leaf_14067c7b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14067c7b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14067c7b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14067c7b0* AsLeaf();
};

struct Node_14067c7b0 {
    uint8_t unk00[0x128];
    Object_14067c7b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_32f222b5_op_call(void* visitor, Leaf_14067c7b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_14067c7b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14067c7b0* leaf = object->AsLeaf()) {
            result = lambda_32f222b5_op_call(visitor, leaf);
        } else if (Node_14067c7b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14067c7b0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14067c7b0

// @f4 0x14067c880
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>   bsqueuedresourcecollection.h:134
namespace f4m_14067c890 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSFaceGenDB_TRI {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142cea8c8[];
extern const void* const DAT_142cea980[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>
BSQueuedResourceCollection_BSFaceGenDB_TRI* ConstructBSQueuedResourceCollection_BSFaceGenDB_TRI(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection)
{
    BSQueuedResourceCollectionBase_ctor(collection);
    collection->vtable = DAT_142cea8c8;
    collection->postFlushNotifyVtable = DAT_142cea980;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_14067c890

// @f4 0x14067c8d0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenD   bstarray.inl:43
namespace f4m_14067c8e0 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_14067c8e0

// @f4 0x14067c910
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>   bstmessagequeue.h:237
namespace f4m_14067c920 {
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142cea828[];

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::ObjQueueBase  // src: PDB 1.10.155
void BSTLocklessQueue_ObjQueueBase_ctor(void* queueBuffer);

// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>  // src: PDB 1.10.155
struct BSTCommonStaticMessageQueue_ctor
{
    const void* vftable;                 // +0x00
    char gap0[0x78];                     // +0x08
    unsigned char QueueBuffer[0x3000];   // +0x80
    void* pLLQueue;                      // +0x3080

    BSTCommonStaticMessageQueue_ctor();
};

BSTCommonStaticMessageQueue_ctor::BSTCommonStaticMessageQueue_ctor()
{
    unsigned char* queueBuffer = QueueBuffer;
    vftable = DAT_142cea828;
    if (queueBuffer != nullptr)
    {
        BSTLocklessQueue_ObjQueueBase_ctor(queueBuffer);
        pLLQueue = queueBuffer;
    }
    else
    {
        pLLQueue = nullptr;
    }
}
}   // namespace f4m_14067c920

// @f4 0x14067c9d0
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>   bstsmallarray.inl:129
namespace f4m_14067c9e0 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_14067c9e0

// @f4 0x14067cac0
// BSTLocklessQueue::ObjMultiProdCons<BSFaceGenManager::PendingCustomizationData,128,0>::ObjMultiProdCons<BSFaceGenManager::PendingCustomizationData,128,0>
namespace f4m_14067cad0 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14067cad0

// @f4 0x14067cae0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::ObjQueueBase<BSTLocklessQueue::Pt   bstlocklessqueue.h:386
namespace f4m_14067caf0 {
struct PendingCustomizationData {
  void *actor, *head, *face, *geometry, *material;
  unsigned short index;
  bool pending;
  void *task;
  PendingCustomizationData()
      : actor(0), head(0), face(0), geometry(0), material(0), index(0),
        pending(false), task(0) {}
};

struct CustomizationQueue {
  PendingCustomizationData *entries[256];
  __declspec(align(128)) volatile unsigned start;
  __declspec(align(128)) volatile unsigned fetched;
  __declspec(align(128)) volatile unsigned end;
  __declspec(align(128)) volatile unsigned allocated;

  CustomizationQueue &initialize() {
    memset(entries, 0, sizeof(entries));
    start = 0;
    end = 0;
    fetched = 0;
    allocated = 0;
    return *this;
  }
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add(CustomizationQueue *, PendingCustomizationData *);

struct PendingCustomizationPool {
  PendingCustomizationData records[128];
  CustomizationQueue queued, free;
  PendingCustomizationPool();
};

// src: reasoned from the FaceGen static message queue and its free-entry ring.
PendingCustomizationPool::PendingCustomizationPool() {
  queued.initialize();
  free.initialize();
  for (unsigned i = 0; i < 128; ++i)
    BSTLocklessQueue_PtrMultiProdCons_Add(&free, &records[i]);
}
}   // namespace f4m_14067caf0

// @f4 0x14067ccf0
// BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>   bstlocklessqueue.h:193
namespace f4m_14067cd00 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_14067cd00

// @f4 0x14067cd90
// BSFaceGenDB::TRI::QueuedHandles::QueuedHandles   bsfacegendb.h:125
namespace f4m_14067cda0 {
// BSFaceGenDB::TRI::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSFaceGenDB_TRI_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSFaceGenDB::TRI::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142cea8c8[];
extern const void* const DAT_142cea980[];
extern const void* const DAT_142cea9a8[];
extern const void* const DAT_142ceaa60[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSFaceGenDB_TRI_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSFaceGenDB::TRI::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSFaceGenDB_TRI_QueuedHandles* ConstructBSFaceGenDB_TRI_QueuedHandles(BSFaceGenDB_TRI_QueuedHandles* handles, void* arg1, void* arg2)
{
    BSQueuedResourceCollectionBase_ctor(handles, arg1, arg2, true);
    handles->vtable = DAT_142cea8c8;
    handles->postFlushNotifyVtable = DAT_142cea980;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142cea9a8;
    handles->postFlushNotifyVtable = DAT_142ceaa60;
    return handles;
}
}   // namespace f4m_14067cda0

// @f4 0x14067ce00
// BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::~BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>   bsqueuedresourcecollection.h:310
namespace f4m_14067ce10 {
namespace BSFaceGenDB
{
namespace TRI
{
class QueuedHandles
{
public:
    virtual ~QueuedHandles() throw();

    uint64_t queueState08;
    uint64_t queueState10;
    uint64_t queueState18;
    uint64_t queueState20;
    uint64_t queueState28;
    long references;
};
}
}

void QueuedFile_QueueMe(BSFaceGenDB::TRI::QueuedHandles* handles) throw();

template <class Handles>
struct QueuedResourcePtr
{
    Handles* handles;

    ~QueuedResourcePtr() throw()
    {
        Handles* current = handles;
        if (current && _InterlockedDecrement(&current->references) == 0)
            delete current;
    }
};

template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    __forceinline virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (queue.handles)
            QueuedFile_QueueMe(queue.handles);
    }

    QueuedResourcePtr<Handles> queue;
    void BSAutoQueuedResourceCollection_dtor();
};

template <>
void BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::BSAutoQueuedResourceCollection_dtor()
{
    this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection();
}
}   // namespace f4m_14067ce10

// @f4 0x14067ce50
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::~BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>
namespace f4m_14067ce60 {
// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown QueuedFile_dtor): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;
};

void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear(&m_member88, true);
		BSTArrayBase_dtor(&m_memberC0);
		IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class QueuedFile_14067ce60 : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_dtor();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void QueuedFile_14067ce60::BSQueuedResourceCollection_dtor()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace f4m_14067ce60

// @f4 0x14067cea0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::~BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGen   bstarray.inl:155
namespace f4m_14067ceb0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_14067ceb0

// @f4 0x14067cf00
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::~BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>   bstobjectarena.h:149
namespace f4m_14067cf10 {
struct QueueElem_14067cf10;
extern void BSFaceGenManager_PendingCustomizationData_dtor(QueueElem_14067cf10* elem);
struct QueueElem_14067cf10 {
    uint64_t payload[7];
    ~QueueElem_14067cf10() {
        BSFaceGenManager_PendingCustomizationData_dtor(this);
    }
};

struct QueuePage_14067cf10 {
    QueueElem_14067cf10 items[128];
    QueuePage_14067cf10* next;
};

struct PagedQueue_14067cf10 {
    QueuePage_14067cf10* headPage;
    QueuePage_14067cf10** tailNextPtr;
    QueuePage_14067cf10* tailPage;
    QueuePage_14067cf10* freePages;
    QueueElem_14067cf10* writePtr;
    QueueElem_14067cf10* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_14067cf10* queue, QueuePage_14067cf10* page);

inline void PagedQueue_14067cf10::ReleaseHeadPage(bool freeMem) {
    QueuePage_14067cf10* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue_14067cf10(PagedQueue_14067cf10* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_14067cf10();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_14067cf10* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_14067cf10

// @f4 0x14067d030
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,2>::~BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2
namespace f4m_14067d040 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_14067d040

// @f4 0x14067d050
// BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14067d060 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SharedState
{
    long references;
};

void BSFaceGenUtils_FaceGenData_dtor(SharedState* state);

struct StatePointer
{
    SharedState* state;

    void BSTSmartPointer_dtor();
};

void StatePointer::BSTSmartPointer_dtor()
{
    SharedState* shared = state;
    if (shared && !_InterlockedDecrement(&shared->references))
    {
        BSFaceGenUtils_FaceGenData_dtor(shared);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14067d060

// @f4 0x14067d110
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::~ObjQueueBase<BSTLocklessQueue::P
namespace f4m_14067d120 {
typedef uint8_t SlotStorage38[0x38];
extern void BSFaceGenManager_PendingCustomizationData_dtor(SlotStorage38*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy128SlotsInReverse(SlotStorage38* slots) {
    SlotStorage38* end = slots + 128;
    for (int remaining = 127; remaining >= 0; --remaining) {
        BSFaceGenManager_PendingCustomizationData_dtor(--end);
    }
}
}   // namespace f4m_14067d120

// @f4 0x14067d1e0
// BSFaceGenDB::TRI::QueuedHandles::~QueuedHandles   bsfacegendb.h:127
namespace f4m_14067d1f0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* DAT_142cea9a8[];
extern void* DAT_142ceaa60[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142cea9a8;
        LockBase::vtable = DAT_142ceaa60;
    }
    HandleArray handles;
};

void TRI_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_14067d1f0

// @f4 0x14067d250
// BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14067d260 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSFaceGenUtils_FaceGenData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14067d260

// @f4 0x14067d2d0
// BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14067d2e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFaceGenUtils_FaceGenData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_14067d2e0

// @f4 0x14067d340
// BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles,BSTSmartPointerGamebryoRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14067d350 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_3(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_3(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14067d350

// @f4 0x14067d380
// NiPointer<BSFaceGenModel>::operator=   nismartpointer.h:155
namespace f4m_14067d390 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14067d390

// @f4 0x14067d3c0
// NiPointer<BSFaceGenNiNode>::operator=   nismartpointer.h:155
namespace f4m_14067d3d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14067d3d0

// @f4 0x14067d400
// NiPointer<BSFaceGenPendingHeadData>::operator=   nismartpointer.h:143
namespace f4m_14067d410 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_3(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_14067d410

// @f4 0x14067d4c0
// BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_14067d4d0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* TRI_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner67d4d0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_op_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner67d4d0::BSAutoQueuedResourceCollection_op_arrow()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? TRI_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_14067d4d0

// @f4 0x14067d5d0
// `anonymous namespace'::ApplyCharGenMorphFunctor::operator()   bsfacegenmanager.cpp:401
namespace f4m_14067d5e0 {
extern "C" void* DAT_1458d0880;
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* a, void* b, void* c, void* d, float e);

struct FUN_14067d5e0_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    float unk18;
};

extern "C" int ApplyCharGenMorphFunctor_op_call(FUN_14067d5e0_Struct* self, void* param)
{
    if (param != nullptr) {
        float f = self->unk18;
        void* r9 = self->unk10;
        void* r8 = param;
        void* rdx = self->unk00;
        void* rcx = DAT_1458d0880;
        BSFaceGenManager_ApplyCharGenMorphToHeadPart(rcx, rdx, r8, r9, f);
    }
    return 1;
}
}   // namespace f4m_14067d5e0

// @f4 0x14067d604
// ??_E?$BSQueuedResourceCollection@V?$EntryDB@UDBTraits@TRI@BSFaceGenDB@@@BSResource@@$01@@WGA@EAAPEAXI@Z
namespace f4m_14067d614 {
// src: RTTI for the collection, database and notification interface.
namespace BSFaceGenDB {
    namespace TRI {
        struct DBTraits;
    }
}

namespace BSResource {
    template <class Traits> class EntryDB;

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

// src: PC_PDB_2019 0x141ca7bd0
enum IO_TASK_PRIORITY : int;

// src: RTTI, layout inferred from the child list and queue operations.
// The child list keeps up to five file pointers in its inline storage.
class QueuedFile : public NiRefObject {
public:
    QueuedFile(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing);
    virtual ~QueuedFile();

private:
    unsigned int taskState;
    IO_TASK_PRIORITY priority;
    QueuedFile* parent;
    BSSpinLock childLock;
    unsigned int childCapacity;
    union {
        QueuedFile* inlineChildren[5];
        QueuedFile** heapChildren;
    };
    unsigned int childCount;
    bool queueing;
};

static_assert(sizeof(QueuedFile) == 0x60, "QueuedFile base size");

// src: PC_PDB_2019 0x141ca8880
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing);
    virtual ~BSQueuedResourceCollectionBase();
};

// src: RTTI, both base interfaces dispatch to the collection destructor.
template <class Database, int InlineCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing)
        : BSQueuedResourceCollectionBase(priority, parent, queueing) {}
    virtual ~BSQueuedResourceCollection();
};

// src: PC_PDB_2019 0x14067d6c0
template BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::BSQueuedResourceCollection(
    IO_TASK_PRIORITY, QueuedFile*, bool);
}   // namespace f4m_14067d614

// @f4 0x14067d610
// ??_EQueuedHandles@TRI@BSFaceGenDB@@WGA@EAAPEAXI@Z
namespace f4m_14067d620 {
namespace BSFaceGenDB {
namespace TRI {

struct QueuedHandlesPrimaryBase_14067d620 {
    virtual ~QueuedHandlesPrimaryBase_14067d620();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase_14067d620 {
    virtual ~QueuedHandlesSecondaryBase_14067d620();
};

class QueuedHandles : public QueuedHandlesPrimaryBase_14067d620, public QueuedHandlesSecondaryBase_14067d620 {
public:
    // src: RTTI 0x14067d620
    virtual ~QueuedHandles();
};

} // namespace TRI
} // namespace BSFaceGenDB

template <class T>
void InstantiateVtable_14067d620() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14067d620<BSFaceGenDB::TRI::QueuedHandles>();
}   // namespace f4m_14067d620

// @f4 0x14067d620
// BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::`scalar deleting destructor'
namespace f4m_14067d630 {
extern "C" void* DAT_142ceac30[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_14067d630 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of TRI of BSFaceGenDB): vtable at 0, handle block at 8.
struct QueuedCollection_14067d630 {
    void* vtbl;
    HandleBlock_14067d630* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_14067d630() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_14067d630::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142ceac30;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock_14067d630* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr_14067d630(), this, false);
    }
    return this;
}
}   // namespace f4m_14067d630

// @f4 0x14067d6b0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::`scalar deleting destructor'
namespace f4m_14067d6c0 {
// src: PC_PDB_2019 0x14067d6c0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::scalar deleting destructor

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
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
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a two-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>
struct FaceQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~FaceQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// Destroys the queued face collection and, when asked, returns its memory to the heap.
FaceQueuedCollection* BSQueuedResourceCollection_scalar_deleting_destructor(FaceQueuedCollection* self, unsigned int flags) {
    self->~FaceQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_14067d6c0

// @f4 0x14067d740
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::`scalar deleting destructor'
namespace f4m_14067d750 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cea7f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1552] = nullptr;
    self[0] = DAT_142cea7f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14067d750

// @f4 0x14067d7a0
// BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>::`scalar deleting destructor'
namespace f4m_14067d7b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cea7f8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cea7f8;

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
}   // namespace f4m_14067d7b0

// @f4 0x14067d7f0
// BSFaceGenPendingHeadData::`scalar deleting destructor'
namespace f4m_14067d800 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFaceGenPendingHeadData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenPendingHeadData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFaceGenPendingHeadData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067d800

// @f4 0x14067d850
// BSFaceGenUtils::FaceGenData::`scalar deleting destructor'
namespace f4m_14067d860 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFaceGenUtils_FaceGenData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenUtils_FaceGenData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFaceGenUtils_FaceGenData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067d860

// @f4 0x14067d8b0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry::`scalar deleting destructor'
namespace f4m_14067d8c0 {
namespace BSFaceGenDB
{
    namespace TRI
    {
        struct DBTraits;
        class TriData;
    }
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy> class BSTSmartPointer
{
};

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TriEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x22e0];

        EntryBucketQueue<TriEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace
{
    class HandleEntry
    {
    public:
        void* pUnk00;
        uint64_t name;

        void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(unsigned int uiFlags);
    };
}

// src: PC_PDB_2019 0x14067d8c0
void* HandleEntry::BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(unsigned int uiFlags)
{
    extern void BSFixedString_dtor(void*);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    BSResource::TriEntry* pResource = reinterpret_cast<BSResource::TriEntry*>(pUnk00);
    if (pResource)
    {
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* pDatabase = DAT_1458d08a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace f4m_14067d8c0

// @f4 0x14067d960
// BSFaceGenManager::PendingCustomizationData::`scalar deleting destructor'
namespace f4m_14067d970 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFaceGenManager_PendingCustomizationData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenManager_PendingCustomizationData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFaceGenManager_PendingCustomizationData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067d970

// @f4 0x14067d9c0
// BSFaceGenDB::TRI::QueuedHandles::`scalar deleting destructor'
namespace f4m_14067d9d0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* DAT_142cea9a8[];
extern void* DAT_142ceaa60[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142cea9a8;
        LockBase::vtable = DAT_142ceaa60;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* TRI_QueuedHandles_scalar_deleting_destructor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14067d9d0

// @f4 0x14067daa0
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_14067dab0 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFaceGenManager_PendingCustomizationData_ctor(void* self, void* arg);

struct Cls_14067dab0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_14067dab0* self, void* arg)
{
    void* p = BSTObjectArena_Reserve(self);
    if (p != nullptr) {
        BSFaceGenManager_PendingCustomizationData_ctor(p, arg);
    }
    return self->count - 1;
}
}   // namespace f4m_14067dab0

// @f4 0x14067dae0
// BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>::Add   bstlocklessqueue.h:218
namespace f4m_14067daf0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_14067daf0(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_14067daf0

// @f4 0x14067dc80
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_14067dc90 {
struct QueueElem_14067dc90;
extern void BSFaceGenManager_PendingCustomizationData_dtor(QueueElem_14067dc90* elem);
struct QueueElem_14067dc90 {
    uint64_t payload[7];
    ~QueueElem_14067dc90() {
        BSFaceGenManager_PendingCustomizationData_dtor(this);
    }
};

struct QueuePage_14067dc90 {
    QueueElem_14067dc90 items[128];
    QueuePage_14067dc90* next;
};

struct PagedQueue_14067dc90 {
    QueuePage_14067dc90* headPage;
    QueuePage_14067dc90** tailNextPtr;
    QueuePage_14067dc90* tailPage;
    QueuePage_14067dc90* freePages;
    QueueElem_14067dc90* writePtr;
    QueueElem_14067dc90* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_14067dc90* queue, QueuePage_14067dc90* page);

inline void PagedQueue_14067dc90::ReleaseHeadPage(bool freeMem) {
    QueuePage_14067dc90* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue_14067dc90(PagedQueue_14067dc90* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_14067dc90();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_14067dc90* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_14067dc90

// @f4 0x14067ddc0
// BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>::Clear   bstlocklessqueue.h:202
namespace f4m_14067ddd0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_14067ddd0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_14067ddd0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t         table[0x100];  // 000
    Bucket_14067ddd0 buckets[4];    // 800
};

void Object_14067ddd0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_14067ddd0

// @f4 0x14067de00
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_14067de10 {
extern "C" void BSFaceGenManager_PendingCustomizationData_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct FUN_14067de10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront(FUN_14067de10_Struct* self, uint8_t flag)
{
    BSFaceGenManager_PendingCustomizationData_dtor(reinterpret_cast<void*>(self->unk28));
    uint64_t limit = self->unk00 + 0x1C00;
    self->unk28 += 0x38;
    if (self->unk28 >= limit) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_14067de10

// @f4 0x14067df00
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::DoClearHandles   bsqueuedresourcecollection.h:237
namespace f4m_14067df10 {
void BSTArray_Clear(void*, bool);

void BSQueuedResourceCollection_DoClearHandles(void* apArg1)
{
    BSTArray_Clear((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_14067df10

// @f4 0x14067df10
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::DoForceLoad   bsqueuedresourcecollection.h:260
namespace f4m_14067df20 {
void BSQueuedResourceCollection_ProcessBusyHandles_2(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_2(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14067df20

// @f4 0x14067df30
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_14067df40 {
struct UnkTarget_14067df40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_14067df40
{
    UnkTarget_14067df40* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_14067df40
{
    unsigned int capacity;  // 0x00
    UnkSlot_14067df40* heapSlots;     // 0x08

    UnkSlot_14067df40* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_14067df40*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_14067df40
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_14067df40 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount(UnkSlotList_14067df40* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_14067df40* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_14067df40

// @f4 0x14067dfd0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::DoOnRequeue   bsqueuedresourcecollection.h:213
namespace f4m_14067dfe0 {
void BSQueuedResourceCollection_ProcessBusyHandles(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles(apThis, &iValue);
}
}   // namespace f4m_14067dfe0

// @f4 0x14067dff0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::DoRegisterPostFlush   bsqueuedresourcecollection.h:230
namespace f4m_14067e000 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458d08a0;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(DAT_1458d08a0, field, object->unknown00f);
}
}   // namespace f4m_14067e000

// @f4 0x14067e010
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::ForceLoad   bsqueuedresourcecollection.h:249
namespace f4m_14067e020 {
void BSQueuedResourceCollection_ProcessBusyHandles_2(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_2(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14067e020

// @f4 0x14067e040
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::GenerateKey   bsqueuedresourcecollection.h:182
namespace f4m_14067e050 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x14067e050
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_14067e050

// @f4 0x14067e090
// NiGeometryDataIteratorNiPoint3::Get   nigeometrydataiterators.h:424
namespace f4m_14067e0a0 {
// src: reasoned name
struct Holder {
    const NiPoint3* point;

    void NiGeometryDataIteratorNiPoint3_Get(NiPoint3* out) const;
};

// Copies the held point out.
void Holder::NiGeometryDataIteratorNiPoint3_Get(NiPoint3* out) const
{
    *out = *point;
}
}   // namespace f4m_14067e0a0

// @f4 0x14067e0b0
// NiGeometryDataIteratorNiPoint3::Get   nigeometrydataiterators.h:359
namespace f4m_14067e0c0 {
struct TargetData
{
    uint32_t val00;
    uint32_t val04;
    uint32_t val08;
};

struct Context
{
    uint64_t base;
    uint64_t array_ptr;
};

extern "C" void NiGeometryDataIteratorNiPoint3_Get_2(Context* self, uint64_t index, TargetData* out)
{
    uint64_t* array = (uint64_t*)self->array_ptr;
    uint64_t target_addr = self->base + (index * self->array_ptr);
    
    uint32_t* src = (uint32_t*)target_addr;

    out->val00 = src[0];
    out->val04 = src[1];
    out->val08 = src[2];
}
}   // namespace f4m_14067e0c0

// @f4 0x14067e0e0
// BSFaceGenModel::GetModelMeshData   bsfacegenmodel.h:144
namespace f4m_14067e0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSFaceGenModel_GetModelMeshData(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14067e0f0

// @f4 0x14067e0f0
// BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_14067e100 {
// Reasoned: a 256-entry ring; the number of entries between the read (0x800) and write (0x900) positions.
struct FUN_14067e100_Ring
{
    int32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements() const;

    uint8_t  unk00[0x800];
    volatile uint32_t readPos;  // 0x800
    uint8_t  unkPad[0xfc];
    volatile uint32_t writePos; // 0x900
};

int32_t FUN_14067e100_Ring::BSTLocklessQueue_PtrMultiProdCons_GetNumElements() const
{
    uint32_t write = writePos;
    uint32_t read = readPos;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}
}   // namespace f4m_14067e100

// @f4 0x14067e120
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_14067e130 {
// Reasoned: a 256-entry ring; the number of entries between the read (0x2400) and write (0x2500) positions.
struct FUN_14067e130_Ring
{
    int32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements() const;

    uint8_t  unk00[0x2400];
    volatile uint32_t readPos;  // 0x2400
    uint8_t  unkPad[0xfc];
    volatile uint32_t writePos; // 0x2500
};

int32_t FUN_14067e130_Ring::BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements() const
{
    uint32_t write = writePos;
    uint32_t read = readPos;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}
}   // namespace f4m_14067e130

// @f4 0x14067e150
// TESRace::GetWrinkleMapPath   tesrace.h:788
namespace f4m_14067e160 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Part {
    char unknown000[0x60];
    Member member;
};

void* BSFixedString_QString(Member* member);

// src: reasoned name
struct Object {
    char unknown000[0x698];
    Part* parts[1];

    void* TESRace_GetWrinkleMapPath(int index);
};

// The value of the indexed part's member, or null when the part is missing.
void* Object::TESRace_GetWrinkleMapPath(int index)
{
    Part* part = parts[index];
    if (part)
        return BSFixedString_QString(&part->member);
    return 0;
}
}   // namespace f4m_14067e160

// @f4 0x14067e170
// BSGeometry::HasVertexAttribute   bsgeometry.h:231
namespace f4m_14067e180 {
bool BSGeometry_HasVertexAttribute(uint64_t param_rcx, uint32_t param_edx)
{
    uint64_t mask = 0x40100000000000ULL;
    uint64_t shifted_mask = mask << param_edx;

    return (param_rcx & shifted_mask) != 0;
}
}   // namespace f4m_14067e180

// @f4 0x14067e190
// BSTLocklessQueue::LocklessQueueSize   bstlocklessqueue.h:57
namespace f4m_14067e1a0 {
// Reasoned: the distance from a to b around a ring of the given (power-of-two) size.
int32_t BSTLocklessQueue_LocklessQueueSize(int32_t a, int32_t b, int32_t size)
{
    int32_t mask = size - 1;
    int32_t from = a & mask;
    int32_t to = b & mask;
    if (to >= from)
        return to - from;
    return to - from + size;
}
}   // namespace f4m_14067e1a0

// @f4 0x14067e1b0
// NiTConvertingStrideIterator<NiPoint3>::Next   nitconvertingstrideiterator.h:170
namespace f4m_14067e1c0 {
struct ObjectWithValues {
  uint64_t value0;
  uint64_t value8;
};

uint64_t NiTConvertingStrideIterator_Next(ObjectWithValues *object) {
  uint64_t value = object->value8;
  object->value0 += value;
  return value;
}
}   // namespace f4m_14067e1c0

// @f4 0x14067e1c0
// BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>::Next   bstlocklessqueue.h:289
namespace f4m_14067e1d0 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing14067e1d0 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_14067e1d0(LockFreePointerRing14067e1d0* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_14067e1d0

// @f4 0x14067e270
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::OnErrorImpl   bsqueuedresourcecollection.h:244
namespace f4m_14067e280 {
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl()
{
}
}   // namespace f4m_14067e280

// @f4 0x14067e280
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_14067e290 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x1c00); }
}   // namespace f4m_14067e290

// @f4 0x14067e290
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::Pop   bstmessagequeue.h:298
namespace f4m_14067e2a0 {
void BSTCommonStaticMessageQueue_TryPop();

void BSTCommonStaticMessageQueue_Pop(void)
{
    BSTCommonStaticMessageQueue_TryPop();
    return;
}
}   // namespace f4m_14067e2a0

// @f4 0x14067e2a0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::Produce   bstlocklessqueue.h:354
namespace f4m_14067e2b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1c00];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m8);
}
}   // namespace f4m_14067e2b0

// @f4 0x14067e2b0
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::Push   bstmessagequeue.h:270
namespace f4m_14067e2c0 {
// BSFaceGenManager::PendingCustomizationData  // src: PDB 1.10.155
struct PendingCustomizationData;

// BSTLocklessQueue::PtrMultiProdCons<...>::Next  // src: PDB 1.10.155
extern "C" PendingCustomizationData* BSTLocklessQueue_PtrMultiProdCons_Next(unsigned char* arQueue);

// BSFaceGenManager::PendingCustomizationData::PendingCustomizationData  // src: PDB 1.10.155
extern "C" PendingCustomizationData* BSFaceGenManager_PendingCustomizationData_ctor(PendingCustomizationData* apDest, const PendingCustomizationData* apSrc);

// BSTLocklessQueue::PtrMultiProdCons<...>::Add  // src: PDB 1.10.155
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(unsigned char* arQueue, PendingCustomizationData* apNode);

// BSTCommonStaticMessageQueue<PendingCustomizationData,128>  // src: PDB 1.10.155
struct StaticMessageQueue
{
    unsigned char pad[0x3080];
    unsigned char* pLLQueue;
};

// BSTCommonStaticMessageQueue<...>::Push  // src: PDB 1.10.155
extern "C" bool BSTCommonStaticMessageQueue_Push(StaticMessageQueue* this_, const PendingCustomizationData* aMessage)
{
    unsigned char* queues = this_->pLLQueue;
    PendingCustomizationData* node = BSTLocklessQueue_PtrMultiProdCons_Next(queues + 0x2600);
    bool pushed = node != nullptr;
    if (pushed)
    {
        PendingCustomizationData* placed = node ? BSFaceGenManager_PendingCustomizationData_ctor(node, aMessage) : node;
        BSTLocklessQueue_PtrMultiProdCons_Add(this_->pLLQueue + 0x1c00, placed);
    }
    return pushed;
}
}   // namespace f4m_14067e2c0

// @f4 0x14067e330
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::QCount   bstmessagequeue.h:212
namespace f4m_14067e340 {
struct Inner
{
    unsigned char pad00[0x2400];
    volatile unsigned int f2400;
    unsigned char pad01[0x2500 - 0x2404];
    volatile unsigned int f2500;
};

struct Outer
{
    unsigned char pad00[0x3080];
    Inner* inner;
};

// Wrap-around byte distance from f2400 to f2500 (result in 0..255).
int BSTCommonStaticMessageQueue_QCount(Outer* self)
{
    Inner* p = self->inner;
    int a = p->f2500;
    int b = p->f2400;
    b &= 0xFF;
    a &= 0xFF;
    if (a >= b)
        return a - b;
    return a - b + 256;
}
}   // namespace f4m_14067e340

// @f4 0x14067e360
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::QEmpty   bstobjectarena.h:157
namespace f4m_14067e370 {
// BSTObjectArena_QEmpty: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object_14067e370 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BSTObjectArena_QEmpty();
};

bool Object_14067e370::BSTObjectArena_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_14067e370

// @f4 0x14067e370
// TESNPC::QFaceDetails   tesnpc.h:458
namespace f4m_14067e380 {
struct Obj {
    char m_pad_0x0[0x248];
    char* m_value;
};

void* TESNPC_QFaceDetails(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x10) : 0; }
}   // namespace f4m_14067e380

// @f4 0x14067e390
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::QFront   bstobjectarena.h:562
namespace f4m_14067e3a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BSTObjectArena_QFront(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14067e3a0

// @f4 0x14067e3a0
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::QSize   bstobjectarena.h:154
namespace f4m_14067e3b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14067e3b0 {
    uint8_t unknown0[48];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize(Owner_14067e3b0* p) { return p->value; }
}   // namespace f4m_14067e3b0

// @f4 0x14067e3b0
// BGSHeadPart::QUseBodyTexture   bgsheadpart.h:131
namespace f4m_14067e3c0 {
// Reasoned: bit 5 of the signed flag byte at 0x70.
struct FUN_14067e3c0_Object
{
    uint32_t BGSHeadPart_QUseBodyTexture() const;

    uint8_t unk00[0x70];
    char    flags; // 0x70
};

uint32_t FUN_14067e3c0_Object::BGSHeadPart_QUseBodyTexture() const
{
    return ((uint32_t)flags & 0x20) >> 5;
}
}   // namespace f4m_14067e3c0

// @f4 0x14067e3c0
// BSTSmartPointerGamebryoRefCount<BSFaceGenDB::TRI::QueuedHandles>::Release   bstsmartpointer.h:468
namespace f4m_14067e3d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// Drops one reference to the object.
void BSTSmartPointerGamebryoRefCount_Release(RefObject* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_14067e3d0

// @f4 0x14067e3e0
// BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Release   bstsmartpointer.h:428
namespace f4m_14067e3f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void BSFaceGenUtils_FaceGenData_dtor();
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

// BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Release  // src: PDB 1.10.155
void BSTSmartPointerIntrusiveRefCount_Release(long* apPtr)
{
    if (apPtr != nullptr && _InterlockedDecrement(apPtr) == 0)
    {
        BSFaceGenUtils_FaceGenData_dtor();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((__int64)&DAT_1438cc980, (__int64)&DAT_1438cce00);
        MemoryManager_Deallocate((__int64)&DAT_1438cc980, (__int64)apPtr, 0);
    }
}
}   // namespace f4m_14067e3f0

// @f4 0x14067e470
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14067e480 {
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::RemoveHeadPage  // src: PDB 1.10.155

void BSTObjectArenaHeapAlloc_Deallocate(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate

struct BSTObjectArenaHeapAlloc
{
    void BSTObjectArenaHeapAlloc_Deallocate(void* page);
};

// Arena of 128 PendingCustomizationData objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x1c00];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void BSTObjectArena_RemoveHeadPage(bool abFreeMemory);
};

void BSTObjectArena::BSTObjectArena_RemoveHeadPage(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pNext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        this->BSTObjectArenaHeapAlloc_Deallocate(pHead);
        this->pHead = pNext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pNext;
        this->pAvail = oldHead;
    }
}
}   // namespace f4m_14067e480

// @f4 0x14067e4f0
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_14067e500 {
// Arena block: next link stored at +0x1c00 (total 0x1c08 bytes).
struct Blk132 {
    char pad1[0x1C00];      // Q4 debt
    Blk132* next;           // +0x1c00
};

extern void* BSTObjectArenaHeapAlloc_Allocate(void*, size_t);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14067e500 {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    Blk132** f08;           // +0x08 tail-link pointer
    Blk132* f10;            // +0x10 current block
    Blk132* f18;            // +0x18 freelist head
    void* f20;              // +0x20 cursor
    void* f28;              // +0x28 first block
    uint32_t f30;           // +0x30 count

    void* BSTObjectArena_Reserve();
};

void* Cls14067e500::BSTObjectArena_Reserve()
{
    if (f10 == 0 || f20 == (void*)((char*)f10 + 0x1c00)) {
        Blk132* b = f18;
        if (b) {
            f18 = b->next;
        } else {
            b = (Blk132*)BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Blk132));
        }
        if (b) {
            b->next = 0;
            *f08 = b;
            f08 = &b->next;
        }
        f10 = b;
        f20 = b;
        if (f28 == 0) {
            f28 = b;
        }
    }
    void* cur = f20;
    f30++;
    f20 = (char*)cur + 0x38;
    return cur;
}
}   // namespace f4m_14067e500

// @f4 0x14067e580
// BSTArray<TESNPC *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14067e590 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14067e590

// @f4 0x14067e630
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::TryPop   bstmessagequeue.h:279
namespace f4m_14067e640 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* ring);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* ring, void* ptr);
extern "C" void BSFaceGenManager_PendingCustomizationData_op_assign(void* a, void* b);
extern "C" void BSFaceGenManager_PendingCustomizationData_dtor(void* a);

struct Cls_14067e640 {
    uint8_t unk00[0x3080];
    uint8_t* unk3080;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop(Cls_14067e640* self, void* arg)
{
    void* rbx;
    if (self->unk3080 != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next(self->unk3080 + 0x1c00);
    } else {
        rbx = nullptr;
    }
    bool dil = rbx != nullptr;
    if (dil) {
        BSFaceGenManager_PendingCustomizationData_op_assign(arg, rbx);
        BSFaceGenManager_PendingCustomizationData_dtor(rbx);
        BSTLocklessQueue_PtrMultiProdCons_Add(self->unk3080 + 0x2600, rbx);
    }
    return dil;
}
}   // namespace f4m_14067e640

// @f4 0x14067e6c0
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::TryPush   bstmessagequeue.h:253
namespace f4m_14067e6d0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void* BSFaceGenManager_PendingCustomizationData_ctor(void* self, void* arg);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* arg);

struct Cls_14067e6d0 {
    uint8_t unk00[0x3080];
    uint8_t* unk3080;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush(Cls_14067e6d0* self, void* arg)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next(self->unk3080 + 0x2600);
    bool bl = rax != nullptr;
    if (bl) {
        if (rax != nullptr) {
            rax = BSFaceGenManager_PendingCustomizationData_ctor(rax, arg);
        }
        BSTLocklessQueue_PtrMultiProdCons_Add(self->unk3080 + 0x1c00, rax);
    }
    return bl;
}
}   // namespace f4m_14067e6d0

// @f4 0x142a532b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a532c0 {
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
}   // namespace f4m_142a532c0

// @f4 0x142a532e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a532f0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a532f0

// @f4 0x142a532f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a53300 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a53300

// @f4 0x142a53300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a53310 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a53310

// @f4 0x142a53310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a53320 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a53320

// @f4 0x142a53320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a53330 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a53330

// @f4 0x142a53330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a53340 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a53340

// @f4 0x142a53340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_142a53350 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a53350

// @f4 0x142a53350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_142a53360 {
extern uint8_t destroy_MaxKeyValue_7;
void* atexit_f(void*);

void* init_MaxKeyValue_7(void) {
    return atexit_f(&destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a53360

// @f4 0x142a53360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a53370 {
extern uint8_t destroy_MaxKeyValue_8;
void* atexit_f(void*);

void* init_MaxKeyValue_8(void) {
    return atexit_f(&destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a53370

// @f4 0x142a53370
// `dynamic initializer for 'BSFaceGenManager::bApplyWrinkles''   bsfacegenmanager.cpp:80
namespace f4m_142a53380 {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_pCollection;
extern char BSFaceGenManager_bApplyWrinkles[];

void SettingT_InitCollection();
void destroy_bApplyWrinkles();
int atexit_f(void (*function)());

// Static initializer: registers a global object under memory context 0x63, then schedules its exit-time cleanup.
void init_bApplyWrinkles()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(BSFaceGenManager_bApplyWrinkles);
    etMemContextS = savedContext;
    atexit_f(destroy_bApplyWrinkles);
}
}   // namespace f4m_142a53380

// @f4 0x142a533d0
// `dynamic initializer for 'BSFaceGenManager::bDisableCustomFaceGeneration''   bsfacegenmanager.cpp:73
namespace f4m_142a533e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bDisableCustomFaceGeneration;   // INISetting "bDisableCustomFaceGeneration:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDisableCustomFaceGeneration();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableCustomFaceGeneration:General": registers it with the INISettingCollection.
// src: STRING "bDisableCustomFaceGeneration:General" (the key of the setting at BSFaceGenManager_bDisableCustomFaceGeneration)
void InitINISetting_bDisableCustomFaceGeneration_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bDisableCustomFaceGeneration);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDisableCustomFaceGeneration);
}
}   // namespace f4m_142a533e0

// @f4 0x142a53430
// `dynamic initializer for 'BSFaceGenManager::bLoadBackgroundFaceGen''   bsfacegenmanager.cpp:92
namespace f4m_142a53440 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bLoadBackgroundFaceGen;   // INISetting "bLoadBackgroundFaceGen:BackgroundLoad"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bLoadBackgroundFaceGen();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadBackgroundFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the key of the setting at BSFaceGenManager_bLoadBackgroundFaceGen)
void InitINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bLoadBackgroundFaceGen);
    etMemContextS = uiSaved;
    atexit_f(destroy_bLoadBackgroundFaceGen);
}
}   // namespace f4m_142a53440

// @f4 0x142a53490
// `dynamic initializer for 'BSFaceGenManager::bUseCustomizationMorphs''   bsfacegenmanager.cpp:79
namespace f4m_142a534a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseCustomizationMorphs;   // INISetting "bUseCustomizationMorphs:FaceGen"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseCustomizationMorphs();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCustomizationMorphs:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseCustomizationMorphs:FaceGen" (the key of the setting at BSFaceGenManager_bUseCustomizationMorphs)
void InitINISetting_bUseCustomizationMorphs_FaceGen()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bUseCustomizationMorphs);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseCustomizationMorphs);
}
}   // namespace f4m_142a534a0

// @f4 0x142a534f0
// `dynamic initializer for 'BSFaceGenManager::bUseEyeEnvMapping''   bsfacegenmanager.cpp:77
namespace f4m_142a53500 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseEyeEnvMapping;   // INISetting "bUseEyeEnvMapping:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseEyeEnvMapping();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseEyeEnvMapping:General": registers it with the INISettingCollection.
// src: STRING "bUseEyeEnvMapping:General" (the key of the setting at BSFaceGenManager_bUseEyeEnvMapping)
void InitINISetting_bUseEyeEnvMapping_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bUseEyeEnvMapping);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseEyeEnvMapping);
}
}   // namespace f4m_142a53500

// @f4 0x142a53550
// `dynamic initializer for 'BSFaceGenManager::bUseFaceGenPreprocessedHeads''   bsfacegenmanager.cpp:72
namespace f4m_142a53560 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseFaceGenPreprocessedHeads;   // INISetting "bUseFaceGenPreprocessedHeads:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseFaceGenPreprocessedHeads();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseFaceGenPreprocessedHeads:General": registers it with the INISettingCollection.
// src: STRING "bUseFaceGenPreprocessedHeads:General" (the key of the setting at BSFaceGenManager_bUseFaceGenPreprocessedHeads)
void InitINISetting_bUseFaceGenPreprocessedHeads_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bUseFaceGenPreprocessedHeads);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseFaceGenPreprocessedHeads);
}
}   // namespace f4m_142a53560

// @f4 0x142a535b0
// `dynamic initializer for 'BSFaceGenManager::bUseMultiThreadedFaceGen''   bsfacegenmanager.cpp:76
namespace f4m_142a535c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseMultiThreadedFaceGen;   // INISetting "bUseMultiThreadedFaceGen:BackgroundLoad"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseMultiThreadedFaceGen();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseMultiThreadedFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the key of the setting at BSFaceGenManager_bUseMultiThreadedFaceGen)
void InitINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bUseMultiThreadedFaceGen);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseMultiThreadedFaceGen);
}
}   // namespace f4m_142a535c0

// @f4 0x142a53610
// `dynamic initializer for 'BSFaceGenManager::bUseRaceMorph''   bsfacegenmanager.cpp:78
namespace f4m_142a53620 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseRaceMorph;   // INISetting "bUseRaceMorph:FaceGen"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseRaceMorph();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRaceMorph:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseRaceMorph:FaceGen" (the key of the setting at BSFaceGenManager_bUseRaceMorph)
void InitINISetting_bUseRaceMorph_FaceGen()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSFaceGenManager_bUseRaceMorph);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseRaceMorph);
}
}   // namespace f4m_142a53620

// @f4 0x142a53750
// `dynamic initializer for 'BSFaceGenManager::uiNumActorsAllowedToMorph''   bsfacegenmanager.cpp:85
namespace f4m_142a53760 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_pCollection;
extern Registration BSFaceGenManager_uiNumActorsAllowedToMorph;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void destroy_uiNumActorsAllowedToMorph();
void atexit_f(void (*cleanup)());

void init_uiNumActorsAllowedToMorph()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&BSFaceGenManager_uiNumActorsAllowedToMorph);
    etMemContextS = previousContext;
    atexit_f(destroy_uiNumActorsAllowedToMorph);
}
}   // namespace f4m_142a53760

// @f4 0x142a537b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a537c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a537c0

// @f4 0x142a537d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a537e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a537e0

// @f4 0x142a537f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a53800 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a53800

// @f4 0x142a53800
// `anonymous namespace'::`dynamic initializer for 'HeadModelArgs''   bsfacegenmanager.cpp:566
namespace f4m_142a53810 {
extern unsigned char DAT_143733e68;
void atexit_f(void (*)());
void destroy_HeadModelArgs();

void init_HeadModelArgs()
{
    DAT_143733e68 = (DAT_143733e68 & 0xea) | 0x2a;
    atexit_f(destroy_HeadModelArgs);
}
}   // namespace f4m_142a53810

// @f4 0x142a53820
// `anonymous namespace'::`dynamic initializer for 'UpdateLock''   bsfacegenmanager.cpp:1039
namespace f4m_142a53830 {
extern uint8_t destroy_UpdateLock;
void* atexit_f(void*);

void* init_UpdateLock(void) {
    return atexit_f(&destroy_UpdateLock);
}
}   // namespace f4m_142a53830

// @f4 0x142a53950
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a53960 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a53960

// @f4 0x142a53970
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a53980 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a53980

// @f4 0x142a53990
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a539a0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a539a0

// @f4 0x142a539b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a539c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a539c0

// @f4 0x142a539d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a539e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a539e0

// @f4 0x142a539f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a53a00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a00e74;
extern float DAT_145a00e78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a00e74 = fBS2HkScaleSC_f;
	DAT_145a00e78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a53a00

// @f4 0x142a53a20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a53a30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a00e64;
extern float DAT_145a00e68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a00e64 = fHk2BSScaleSC;
	DAT_145a00e68 = fHk2BSScaleSC;
}
}   // namespace f4m_142a53a30

// @f4 0x142bb6f60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb6f70 {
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
}   // namespace f4m_142bb6f70

// @f4 0x142bb6fc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb6fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bb6fd0

// @f4 0x142bb6fd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bb6fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bb6fe0

// @f4 0x142bb6fe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb6ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bb6ff0

// @f4 0x142bb6ff0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb7000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bb7000

// @f4 0x142bb7000
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bb7010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142bb7010

// @f4 0x142bb7010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142bb7020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142bb7020

// @f4 0x142bb7020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142bb7030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142bb7030

// @f4 0x142bb7030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb7040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_16()
{
}
}   // namespace f4m_142bb7040

// @f4 0x142bb7040
// `dynamic atexit destructor for 'BSFaceGenManager::bApplyWrinkles''
namespace f4m_142bb7050 {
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

// The INI setting "bApplyWrinkles:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bApplyWrinkles;

// Exit-time destructor of the INI setting "bApplyWrinkles:FaceGen".  src: STRING "bApplyWrinkles:FaceGen" (the setting's key)
void DestroyINISetting_bApplyWrinkles_FaceGen()
{
    BSFaceGenManager_bApplyWrinkles.~SettingT();
}
}   // namespace f4m_142bb7050

// @f4 0x142bb7080
// `dynamic atexit destructor for 'BSFaceGenManager::bDisableCustomFaceGeneration''
namespace f4m_142bb7090 {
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

// The INI setting "bDisableCustomFaceGeneration:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bDisableCustomFaceGeneration;

// Exit-time destructor of the INI setting "bDisableCustomFaceGeneration:General".  src: STRING "bDisableCustomFaceGeneration:General" (the setting's key)
void DestroyINISetting_bDisableCustomFaceGeneration_General()
{
    BSFaceGenManager_bDisableCustomFaceGeneration.~SettingT();
}
}   // namespace f4m_142bb7090

// @f4 0x142bb70c0
// `dynamic atexit destructor for 'BSFaceGenManager::bLoadBackgroundFaceGen''
namespace f4m_142bb70d0 {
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

// The INI setting "bLoadBackgroundFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> BSFaceGenManager_bLoadBackgroundFaceGen;

// Exit-time destructor of the INI setting "bLoadBackgroundFaceGen:BackgroundLoad".  src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    BSFaceGenManager_bLoadBackgroundFaceGen.~SettingT();
}
}   // namespace f4m_142bb70d0

// @f4 0x142bb7100
// `dynamic atexit destructor for 'BSFaceGenManager::bUseCustomizationMorphs''
namespace f4m_142bb7110 {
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

// The INI setting "bUseCustomizationMorphs:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseCustomizationMorphs;

// Exit-time destructor of the INI setting "bUseCustomizationMorphs:FaceGen".  src: STRING "bUseCustomizationMorphs:FaceGen" (the setting's key)
void DestroyINISetting_bUseCustomizationMorphs_FaceGen()
{
    BSFaceGenManager_bUseCustomizationMorphs.~SettingT();
}
}   // namespace f4m_142bb7110

// @f4 0x142bb7140
// `dynamic atexit destructor for 'BSFaceGenManager::bUseEyeEnvMapping''
namespace f4m_142bb7150 {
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

// The INI setting "bUseEyeEnvMapping:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseEyeEnvMapping;

// Exit-time destructor of the INI setting "bUseEyeEnvMapping:General".  src: STRING "bUseEyeEnvMapping:General" (the setting's key)
void DestroyINISetting_bUseEyeEnvMapping_General()
{
    BSFaceGenManager_bUseEyeEnvMapping.~SettingT();
}
}   // namespace f4m_142bb7150

// @f4 0x142bb7180
// `dynamic atexit destructor for 'BSFaceGenManager::bUseFaceGenPreprocessedHeads''
namespace f4m_142bb7190 {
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

// The INI setting "bUseFaceGenPreprocessedHeads:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseFaceGenPreprocessedHeads;

// Exit-time destructor of the INI setting "bUseFaceGenPreprocessedHeads:General".  src: STRING "bUseFaceGenPreprocessedHeads:General" (the setting's key)
void DestroyINISetting_bUseFaceGenPreprocessedHeads_General()
{
    BSFaceGenManager_bUseFaceGenPreprocessedHeads.~SettingT();
}
}   // namespace f4m_142bb7190

// @f4 0x142bb71c0
// `dynamic atexit destructor for 'BSFaceGenManager::bUseMultiThreadedFaceGen''
namespace f4m_142bb71d0 {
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

// The INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseMultiThreadedFaceGen;

// Exit-time destructor of the INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".  src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    BSFaceGenManager_bUseMultiThreadedFaceGen.~SettingT();
}
}   // namespace f4m_142bb71d0

// @f4 0x142bb7200
// `dynamic atexit destructor for 'BSFaceGenManager::bUseRaceMorph''
namespace f4m_142bb7210 {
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

// The INI setting "bUseRaceMorph:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseRaceMorph;

// Exit-time destructor of the INI setting "bUseRaceMorph:FaceGen".  src: STRING "bUseRaceMorph:FaceGen" (the setting's key)
void DestroyINISetting_bUseRaceMorph_FaceGen()
{
    BSFaceGenManager_bUseRaceMorph.~SettingT();
}
}   // namespace f4m_142bb7210

// @f4 0x142bb7240
// `dynamic atexit destructor for 'BSFaceGenManager::fLodDistance''
namespace f4m_142bb7250 {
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

// The INI setting "fLodDistance:LOD".
extern SettingT<INISettingCollection> BSFaceGenManager_fLodDistance;

// Exit-time destructor of the INI setting "fLodDistance:LOD".  src: STRING "fLodDistance:LOD" (the setting's key)
void DestroyINISetting_fLodDistance_LOD()
{
    BSFaceGenManager_fLodDistance.~SettingT();
}
}   // namespace f4m_142bb7250

// @f4 0x142bb7280
// `dynamic atexit destructor for 'BSFaceGenManager::fTalkingDistance''
namespace f4m_142bb7290 {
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

// The INI setting "fTalkingDistance:LOD".
extern SettingT<INISettingCollection> BSFaceGenManager_fTalkingDistance;

// Exit-time destructor of the INI setting "fTalkingDistance:LOD".  src: STRING "fTalkingDistance:LOD" (the setting's key)
void DestroyINISetting_fTalkingDistance_LOD()
{
    BSFaceGenManager_fTalkingDistance.~SettingT();
}
}   // namespace f4m_142bb7290

// @f4 0x142bb72c0
// `dynamic atexit destructor for 'BSFaceGenManager::uiNumActorsAllowedToMorph''
namespace f4m_142bb72d0 {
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

// The INI setting "uiNumActorsAllowedToMorph:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_uiNumActorsAllowedToMorph;

// Exit-time destructor of the INI setting "uiNumActorsAllowedToMorph:FaceGen".  src: STRING "uiNumActorsAllowedToMorph:FaceGen" (the setting's key)
void DestroyINISetting_uiNumActorsAllowedToMorph_FaceGen()
{
    BSFaceGenManager_uiNumActorsAllowedToMorph.~SettingT();
}
}   // namespace f4m_142bb72d0

// @f4 0x142bb7300
// `anonymous namespace'::`dynamic atexit destructor for 'HeadModelArgs''
namespace f4m_142bb7310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_HeadModelArgs()
{
}
}   // namespace f4m_142bb7310

// @f4 0x142bb7310
// `anonymous namespace'::`dynamic atexit destructor for 'UpdateLock''
namespace f4m_142bb7320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_UpdateLock_2()
{
}
}   // namespace f4m_142bb7320

// @f4 0x142bb73e0
// `<lambda_b137e7bb3f6131011ec110a9b488ec6b>::operator()'::`27'::`dynamic atexit destructor for 'nodeName''
namespace f4m_142bb73f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nodeName_f;
void BSFixedString_dtor(void *object);

void operator_27_destroy_nodeName() { BSFixedString_dtor(&nodeName_f); }
}   // namespace f4m_142bb73f0
