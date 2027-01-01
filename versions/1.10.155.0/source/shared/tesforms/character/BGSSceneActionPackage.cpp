#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059b990
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059b9a0 {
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
}   // namespace f4m_14059b9a0

// @f4 0x14059b9e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059b9f0 {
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
}   // namespace f4m_14059b9f0

// @f4 0x14059bb20
// BGSSceneActionPackage::InitItem   bgssceneactionpackage.cpp:65
namespace f4m_14059bb30 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;         // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class TESPackage : public TESForm
{
public:
    int32_t TESPackage_QInterruptOverrideType();                                      // package type
};

class BGSScene : public TESForm
{
};

// stand-in: BSTArray<TESPackage*> (the template is not in include/ yet)
class PackageArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESPackage** data_() const { return static_cast<TESPackage**>(data); }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(TESPackage*));
            --size;
        }
    }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void BGSSceneAction_InitItem(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionPackage)
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint64_t unk20;                 // 20
    PackageArray m_packages;        // 28
};

// src: RTTI (vtable slot 2 of BGSSceneActionPackage)
void BGSSceneActionPackage::InitItem(BGSScene* scene)
{
    BGSSceneAction_InitItem(scene);
    for (uint32_t i = 0; i < m_packages.size; ++i) {
        uint32_t formID = (uint32_t)(uintptr_t)m_packages.data_()[i];
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        if (formID) {
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->m_formType == 0x52 && ((TESPackage*)form)->TESPackage_QInterruptOverrideType() != 4)
                m_packages.data_()[i] = (TESPackage*)form;
            else
                formID = 0;
        }
        if (!formID) {
            m_packages.RemoveAt(i);
            --i;
        }
    }
}
}   // namespace f4m_14059bb30

// @f4 0x14059bc30
// BGSSceneActionPackage::GetActionType   bgssceneactionpackage.cpp:381
namespace f4m_14059bc40 {
// src: RTTI .?AVBGSSceneActionPackage@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneActionPackage {
public:
    virtual uint32_t BGSSceneActionPackage_GetActionType();  // vtable slot 8
};

// Returns the constant 1 for this class.
uint32_t BGSSceneActionPackage::BGSSceneActionPackage_GetActionType()
{
    return 1;
}
}   // namespace f4m_14059bc40

// @f4 0x14059bf40
// BGSSceneActionPackage::EndAction   bgssceneactionpackage.cpp:170
namespace f4m_14059bf50 {
class DispatchInterface14059bf50_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSSceneActionPackage_EndAction(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14059bf50_c*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return callResult1;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x14) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x14) | 2);
    return callResult1;
}
}   // namespace f4m_14059bf50

// @f4 0x14059c0d0
// BGSSceneActionPackage::CleanUpActionActor   bgssceneactionpackage.cpp:178
namespace f4m_14059c0e0 {
struct BGSSceneActionPackage;
struct BGSScene;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct BGSSceneActionPackage
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0xb];
    unsigned int iCurrentPackIndex; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

struct BGSScene
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
};

struct Object3
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object4
{
    uint8_t pad0[0x300];
    Object5* m300; // +0x300
    uint8_t pad308[0x134];
    int m43c; // +0x43c
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
unsigned char BGSScene_IsScenePackageActionActive(void*, void*, Object4*);
void* TESQuest_GetAliasedRef(void*, void*, int);
void* AIProcess_CheckforNewPackage(void*, Object4*, unsigned char);

void BGSSceneActionPackage_CleanUpActionActor(BGSSceneActionPackage* apThis, BGSScene* apParentScene)
{
    char tmp;
    Object3* tmp2;
    apThis->m14 &= -2;
    void* result = TESQuest_GetAliasedRef(apParentScene->ma8, &tmp, apThis->m8);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(result, &tmp2);
    void* value3 = 0;
    if (apThis->m38 != 0)
    {
        value3 = ((void**)apThis->m28)[(unsigned int)apThis->iCurrentPackIndex];
    }
    Object4* value18 = 0;
    void* value19 = tmp2;
    if (tmp2 != 0)
    {
        Object4* value13 = 0;
        Object6* value14 = (Object6*)tmp2;
        if (value3 != 0)
        {
            Object4* value11 = (Object4*)(tmp2->m1a == 0x41 ? tmp2 : 0);
            void* value12 = tmp2;
            if ((tmp2->m1a == 0x41 ? tmp2 : 0) != 0)
            {
                Object4* sub = (Object4*)(tmp2->m1a == 0x41 ? tmp2 : 0);
                void* value9 = tmp2;
                void* value10 = sub->m300;
                if (sub->m300 != 0 && (void*)sub->m300->m20 == (void*)value3)
                {
                    void* value5 = tmp2;
                    void* value6 = sub->m300;
                    unsigned char result3 = BGSScene_IsScenePackageActionActive(apParentScene, value3, sub);
                    if (result3 == 0)
                    {
                        sub->m43c &= -2;
                        if ((((uint8_t)(apThis->m10 >> 7) & 1)) == 0)
                        {
                            AIProcess_CheckforNewPackage(value6, sub, 1);
                        }
                    }
                    value9 = value5;
                    value10 = value6;
                }
                value11 = sub;
                value12 = value9;
            }
            value13 = value11;
            value14 = (Object6*)value12;
        }
        Object7* sub2 = (Object7*)&value14->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value18 = value13;
        value19 = value14;
    }
}
}   // namespace f4m_14059c0e0

// @f4 0x14059c1c0
// BGSSceneActionPackage::LoadGame   bgssceneactionpackage.cpp:305
namespace f4m_14059c1d0 {
struct LoadContext;
struct SaveStream;

void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* destination, uint32_t size, uint32_t count) throw();

// src: RTTI
struct BGSSceneActionPackage {
    void BGSSceneActionPackage_LoadGame(LoadContext* context, SaveStream* stream) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t index;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

void BGSSceneAction_LoadGame(BGSSceneActionPackage* package, LoadContext* context, SaveStream* stream) throw();

// Reads the selected index, keeps it inside the list, then lets the base loader continue.
void BGSSceneActionPackage::BGSSceneActionPackage_LoadGame(LoadContext* context, SaveStream* stream) throw()
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &index, 4, 4);
    if (index >= count) {
        index = count - 1;
    }
    BGSSceneAction_LoadGame(this, context, stream);
}
}   // namespace f4m_14059c1d0

// @f4 0x14059c230
// BGSSceneActionPackage::SaveGame   bgssceneactionpackage.cpp:321
namespace f4m_14059c240 {
struct SceneWriteBuffer;
void BGSSaveGameBuffer_ExpandBuffer(SceneWriteBuffer* buffer, uint32_t capacity);

struct SceneWriteBuffer
{
    void* allocator;
    uint8_t* data;
    uint32_t capacity;
    uint32_t length;

    void WritePackageId(uint32_t id)
    {
        const uint32_t newLength = length + sizeof(id);
        if (newLength > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, newLength);
        memcpy(data + length, &id, sizeof(id));
        length = newLength;
    }
};

struct SceneActionPackage
{
    std::aligned_storage<0x20, 8>::type actionState;
    uint32_t packageId;
};

void BGSSceneAction_SaveGame(const SceneActionPackage* action, SceneWriteBuffer* buffer);

void BGSSceneActionPackage_SaveGame(const SceneActionPackage* action, SceneWriteBuffer* buffer)
{
    buffer->WritePackageId(action->packageId);
    BGSSceneAction_SaveGame(action, buffer);
}
}   // namespace f4m_14059c240

// @f4 0x14059c2a0
// BGSSceneActionPackage::Revert   bgssceneactionpackage.cpp:331
namespace f4m_14059c2b0 {
// Resets the package action: the value at +0x20 to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void BGSSceneAction_Revert();   // the scene action's own reset at slot 0B
    void BGSSceneAction_ResetActionData();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionPackage); the fields are named by their offset
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    void BGSSceneActionPackage_Revert();

    unsigned char unknown008[0x18];
    uint32_t unknown020;   // 020
};

void BGSSceneActionPackage::BGSSceneActionPackage_Revert()
{
    unknown020 = 0;
    BGSSceneAction::BGSSceneAction_Revert();
}
}   // namespace f4m_14059c2b0

// @f4 0x14059c360
// BGSSceneActionPackage::CalculateCurrentScenePackage   bgssceneactionpackage.cpp:226
namespace f4m_14059c370 {
class Actor;
class BGSScene;
class TESPackage;
class TESFile;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSSceneAction_59c370
{
public:
    virtual void dtr_BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction_59c370* apAction);
    virtual bool QIsLooping();
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);
    virtual int GetActionType();
    virtual bool QActionCanEnd();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame(BGSScene* apScene, void* apBuffer);
    virtual void SaveGame(void* apBuffer);
    virtual void Revert(void* apBuffer);
    virtual void InitLoadGame(BGSScene* apScene, void* apBuffer);
    virtual void ResetActionData(BGSScene* apScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* apScene);
    virtual void StartAction(BGSScene* apScene);
    virtual void EndAction(BGSScene* apScene);
    virtual void CleanUpActionActor(BGSScene* apScene);
    virtual void UpdateAction(BGSScene* apScene);

    uint8_t pad08[0x18];
};

class BGSSceneActionPackage : public BGSSceneAction_59c370
{
public:
    struct CalculateCurrentScenePackageFunctor
    {
        BSContainer::ForEachResult operator()(TESPackage* apPackage);

        uint32_t iIndex;
        Actor* pActor;
    };

    struct PackagesArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        TESPackage** begin()
        {
            TESPackage** p;
            if (size == 0)
                p = nullptr;
            else
                p = static_cast<TESPackage**>(data);
            return p;
        }

        TESPackage** end()
        {
            TESPackage** p;
            if (size == 0)
                p = nullptr;
            else
                p = static_cast<TESPackage**>(data) + size;
            return p;
        }
    };

    void CalculateCurrentScenePackage(BGSScene* apParentScene, Actor* apActor);

    uint32_t iCurrentPackIndex;
    uint8_t pad24[4];
    PackagesArray PackagesA;
};

extern "C" BSContainer::ForEachResult BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_op_call(BGSSceneActionPackage::CalculateCurrentScenePackageFunctor* func, TESPackage* package);

// src: PC_PDB_2019 0x14059c370
void BGSSceneActionPackage::CalculateCurrentScenePackage(BGSScene* apParentScene, Actor* apActor)
{
    CalculateCurrentScenePackageFunctor func;
    func.iIndex = 0;
    func.pActor = apActor;

    TESPackage** packageBegin;
    if (PackagesA.size == 0)
        packageBegin = nullptr;
    else
        packageBegin = static_cast<TESPackage**>(PackagesA.data);

    TESPackage** packageEnd;
    if (PackagesA.size == 0)
        packageEnd = nullptr;
    else
        packageEnd = static_cast<TESPackage**>(PackagesA.data) + PackagesA.size;

    for (TESPackage** package = packageBegin; package != packageEnd; ++package)
    {
        if (BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_op_call(&func, *package) != BSContainer::kContinue)
            break;
    }

    uint32_t index = func.iIndex;
    if (index < PackagesA.size)
    {
        iCurrentPackIndex = index;
    }
    else
    {
        EndAction(apParentScene);
        if (PackagesA.size != 0)
            iCurrentPackIndex = PackagesA.size - 1;
        else
            iCurrentPackIndex = 0;
    }
}
}   // namespace f4m_14059c370

// @f4 0x14059c420
// BGSSceneActionPackage::CalculateCurrentScenePackageFunctor::operator()   bgssceneactionpackage.cpp:251
namespace f4m_14059c430 {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
class TESPackage;
uint32_t BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_op_call(uint8_t *self,uint8_t *a1);
class AIProcess {
public:
    void SetCurrentPackage(TESPackage *, Actor *);
    int GetProcedureIndexRunning() const;
    void SetupNewPackage();
    void SetCommandType(COMMAND_TYPE);
    void StartNewPackage(Actor *, TESPackage *);
    void ClearCurrentDataforProcess(Actor *);
};
class Actor {
public:
    void EndInterruptPackage(bool);
    void RememberPackageStartLocation();
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};
class TESPackage {
public:
    bool QualifyAsCurrentPackage(Actor *);
    void InitializeChosenPackage(Actor *);
};

extern uint8_t* Procedure_Action;

inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }

uint32_t BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_op_call(uint8_t *self,uint8_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_00;
    bool v3;
    bool v4;
    int v5;

    v3 = false;
    if (((a1 != (uint8_t *)0x0) && (v2 = *(uint8_t **)(self + 8), v2 != (uint8_t *)0x0)) && (*(int64_t *)(v2 + 0x300) != 0)) {
        v4 = ((TESPackage *)(a1))->QualifyAsCurrentPackage((Actor *)(v2));
        if (v4) {
            *(uint32_t *)(*(int64_t *)(self + 8) + 0x43c) = *(uint32_t *)(*(int64_t *)(self + 8) + 0x43c) | 1;
            v2 = *(uint8_t **)(self + 8);
            this_00 = *(uint8_t **)(v2 + 0x300);
            if (*(uint8_t **)(this_00 + 0x20) != a1) {
                if (!bit_3(*(uint32_t *)(v2 + 0x440))) {
                    ((Actor *)(v2))->EndInterruptPackage(false);
                }
                ((TESPackage *)(a1))->InitializeChosenPackage((Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->SetCurrentPackage((TESPackage *)(a1), (Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->ClearCurrentDataforProcess((Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->SetupNewPackage();
                ((AIProcess *)(this_00))->StartNewPackage((Actor *)(*(uint8_t **)(self + 8)), (TESPackage *)(a1));
                ((AIProcess *)(this_00))->SetCommandType((COMMAND_TYPE)(0));
            }
            v1 = *(int *)(a1 + 0xc0);
            v5 = ((AIProcess *)(this_00))->GetProcedureIndexRunning();
            if (*(int *)((&Procedure_Action)[v1] + (int64_t)v5 * 4) == 0x37) {
                ((TESObjectREFR *)(*(uint8_t **)(self + 8)))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
                v3 = true;
            }
            else {
                ((Actor *)((uint8_t *)*(uint8_t **)(self + 8)))->RememberPackageStartLocation();
                v3 = true;
            }
            goto LAB_14059c536;
        }
    }
    *(int *)self = *(int *)self + 1;
LAB_14059c536:
    return (uint32_t)!v3;
}
}   // namespace f4m_14059c430

// @f4 0x14059c560
// <lambda_1f804ed91d19e070a54da51e08a8b737>::operator()   aiprocess.h:1380
namespace f4m_14059c570 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1f804ed9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14059c570

// @f4 0x14059c590
// <lambda_d2792d0b5b437f0d2be9c43ede2fb689>::operator()   aiprocess.h:1395
namespace f4m_14059c5a0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d2792d0b_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14059c5a0

// @f4 0x14059c5b0
// <lambda_8ed7416ce6427367c452c383f154f865>::operator()   bgsbasealias.h:166
namespace f4m_14059c5c0 {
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
int lambda_8ed7416c_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059c5c0

// @f4 0x14059c5e0
// <lambda_8ed7416ce6427367c452c383f154f865>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14059c5f0 {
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
int lambda_8ed7416c(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059c5f0

// @f4 0x14059c620
// <lambda_92f6ab0c45989907c3ba352bc164bd28>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059c630 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_92f6ab0c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059c630

// @f4 0x14059c6a0
// <lambda_40c67d7b732a8544edd4f4cf9856855d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059c6b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_40c67d7b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059c6b0

// @f4 0x14059c730
// <lambda_c070f5e4b3972b704a0d340f0c7bf1ca>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059c740 {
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

bool lambda_c070f5e4_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059c740

// @f4 0x14059c780
// <lambda_c070f5e4b3972b704a0d340f0c7bf1ca>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14059c790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c070f5e4(ManagedObject* const& object)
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
}   // namespace f4m_14059c790

// @f4 0x14059c800
// <lambda_c19683e31f270155291a17b76dbe2600>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059c810 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c19683e3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059c810

// @f4 0x14059c820
// <lambda_c19683e31f270155291a17b76dbe2600>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14059c830 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c19683e3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059c830

// @f4 0x14059c890
// <lambda_af92aadb2a48e85a65dc9c3110b8e88a>::operator()   aiprocess.h:1441
namespace f4m_14059c8a0 {
class TESForm;
class FormEntryArray;

struct FormEntry14059c8a0 {
    TESForm* form;
};

struct FormTypeCollector14059c8a0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14059c8a0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14059c8a0(FormTypeCollector14059c8a0* collector, const FormEntry14059c8a0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14059c8a0

// @f4 0x14059c8d0
// <lambda_b0645568c06fc972a26f1127224098be>::operator()   aiprocess.h:1453
namespace f4m_14059c8e0 {
void BSTArray_Add_2(void* apArg1);

int lambda_b0645568_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14059c8e0

// @f4 0x14059c910
// <lambda_dea8bf5171d78eb86ede8bbc61e8e28c>::operator()   aiprocess.h:1441
namespace f4m_14059c920 {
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
int lambda_dea8bf51_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14059c920

// @f4 0x14059c940
// AllocateSufficient<TESPackage *,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_14059c950 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_f(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_14059c950

// @f4 0x14059c9b0
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::ForEach<BGSSceneActionPackage::CalculateCurrentScenePackageFunctor>   bstarray.h:676
namespace f4m_14059c9c0 {
struct Item;
struct Context;

uint32_t BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSSceneActionPackage_CalculateCurrentScenePackageFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14059c9c0

// @f4 0x14059ca90
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14059caa0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_14059caa0

// @f4 0x14059cb20
// ActorValue::QWAITING_FOR_PLAYER   actorvalue.h:271
namespace f4m_14059cb30 {
// ActorValue_QWAITING_FOR_PLAYER: the pointer at +0x278 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14059cb30 {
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
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    void*    value;  // 278
};

Inner_14059cb30* BSTSingletonImplicit_QInstance();

void* ActorValue_QWAITING_FOR_PLAYER()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14059cb30

// @f4 0x14059cb40
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14059cb50 {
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
}   // namespace f4m_14059cb50

// @f4 0x1429d5100
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d5110 {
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
}   // namespace f4m_1429d5110

// @f4 0x1429d5130
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d5140 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d5140

// @f4 0x1429d5140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d5150 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d5150

// @f4 0x1429d5150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d5160 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d5160

// @f4 0x1429d5160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d5170 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d5170

// @f4 0x1429d5170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d5180 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d5180

// @f4 0x1429d5180
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d5190 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d5190

// @f4 0x1429d51a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d51b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d51b0

// @f4 0x1429d51c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d51d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d51d0

// @f4 0x1429d51d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d51e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d51e0

// @f4 0x1429d51f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d5200 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d5200

// @f4 0x1429d5210
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d5220 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d5220

// @f4 0x1429d5230
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d5240 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d5240

// @f4 0x1429d5250
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d5260 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d5260

// @f4 0x1429d5270
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d5280 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459daa14;
extern float DAT_1459daa18;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459daa14 = fBS2HkScaleSC_f;
	DAT_1459daa18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d5280

// @f4 0x1429d52a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d52b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459daa04;
extern float DAT_1459daa08;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459daa04 = fHk2BSScaleSC;
	DAT_1459daa08 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d52b0

// @f4 0x142b6df00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6df10 {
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
}   // namespace f4m_142b6df10

// @f4 0x142b6df60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6df70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6df70

// @f4 0x142b6df70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6df80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6df80

// @f4 0x142b6df80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6df90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6df90

// @f4 0x142b6df90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6dfa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6dfa0
