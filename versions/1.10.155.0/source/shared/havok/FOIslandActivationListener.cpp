#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x140631ed0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140631ee0 {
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
}   // namespace f4m_140631ee0

// @f4 0x140631f20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140631f30 {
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
}   // namespace f4m_140631f30

// @f4 0x140632070
// FOIslandActivationListener::AddToWorld   foislandactivationlistener.cpp:243
namespace f4m_140632080 {
// addr: 0x140632080
// src: STRING, PC_PDB_2019 0x140632080

extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics lock state
extern const char DAT_142cbe5c0[];                          // "FOIslandActivationListener"

extern "C" void hknpBSWorld_markForWrite(void* apWorld);  // markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(void* apWorld);  // unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(void* apWorld);  // unmarkForRead
extern "C" void* hknpWorld_getEventSignal(void* apWorld, unsigned int aeEventType);
extern "C" void* hkSignal2_subscribe(void* apSignal, const void* apMethod, const char* apName);
extern "C" void* hkSignal2_subscribe_2(void* apSignal, const void* apMethod, const char* apName);
extern "C" void FOIslandActivationListener_onBodyActivationEvent();  // onBodyActivationEvent
extern "C" void FOIslandActivationListener_onBodyAddedSignal();  // onBodyAddedSignal
extern "C" void FOIslandActivationListener_onBodyRemovedSignal();  // onBodyRemovedSignal

struct bhkWorld_140632080  // src: PC_PDB_2019 0x140632080
{
    unsigned char pad00[0x60];
    void* spWorldNP;  // +0x60, physics world
};

struct hknpBSWorld_140632080
{
    unsigned char pad00[0x4d8];
    void* m_bodyAdded;    // +0x4d8
    void* m_bodyRemoved;  // +0x4e0
};

// FOIslandActivationListener::AddToWorld
void FOIslandActivationListener_AddToWorld(bhkWorld_140632080* apWorld)
{
    if (apWorld == nullptr)
        return;

    hknpBSWorld_140632080* pWorld = (hknpBSWorld_140632080*)apWorld->spWorldNP;
    if (pWorld == nullptr)
        return;

    hknpBSWorld_140632080* pUnlockWorld = pWorld;
    int unlockMode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        hknpBSWorld_markForWrite(pWorld);
    }
    else
    {
        pUnlockWorld = nullptr;
        unlockMode = 2;
    }

    void* pSignal = hknpWorld_getEventSignal(pWorld, 0xbu);
    hkSignal2_subscribe(pSignal, (const void*)&FOIslandActivationListener_onBodyActivationEvent, DAT_142cbe5c0);
    hkSignal2_subscribe_2(&pWorld->m_bodyAdded, (const void*)&FOIslandActivationListener_onBodyAddedSignal, DAT_142cbe5c0);
    hkSignal2_subscribe_2(&pWorld->m_bodyRemoved, (const void*)&FOIslandActivationListener_onBodyRemovedSignal, DAT_142cbe5c0);

    if (pUnlockWorld != nullptr)
    {
        if (unlockMode == 0)
        {
            hknpBSWorld_unmarkForRead(pUnlockWorld);
            return;
        }
        hknpBSWorld_unmarkForWrite(pUnlockWorld);
    }
}
}   // namespace f4m_140632080

// @f4 0x1406322c0
// <lambda_c8eeca76d6649cbbb4a4a25718e88b7e>::operator()   aiprocess.h:1380
namespace f4m_1406322d0 {
void BSTArray_Add(void* apObject);

int lambda_c8eeca76_op_call(void** appObject)
{
	BSTArray_Add(*appObject);
	return 1;
}
}   // namespace f4m_1406322d0

// @f4 0x1406322f0
// <lambda_b2d8878c089620ac7a17b04c4d05147b>::operator()   aiprocess.h:1395
namespace f4m_140632300 {
void BSTArray_Add_2(void* apObject);

int lambda_b2d8878c_op_call(void** appObject)
{
	BSTArray_Add_2(*appObject);
	return 1;
}
}   // namespace f4m_140632300

// @f4 0x140632520
// FOIslandActivationListener::ReferenceActivated   foislandactivationlistener.cpp:63
namespace f4m_140632530 {
class NiNode;
class TESObjectCELL;
class AIProcess;
class BSPortalGraph;

class NiAVObject {
public:
    struct Methods {
        void *inherited[6];
        NiNode *(*IsFadeNode)(NiAVObject *);
    } *methods;
    char pad08[0x20];
    NiNode *parent;
    char pad30[0x108 - 0x30];
    unsigned long long flags;
    NiNode *IsFadeNode() { return methods->IsFadeNode(this); }
    bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class TESObjectREFR;
class NiNode : public NiAVObject {
};

class TESObjectCELL {
public:
    NiNode *ActorNode() const;
    NiNode *DynamicNode() const;
    static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
};

class BSPortalGraph {
public:
    void DetachAlwaysRenderChild(NiAVObject *pkChild);
};

enum ENUM_FORM_ID { STAT_ID = 0x24, SCOL_ID = 0x25, ACHR_ID = 0x41 };
struct TESBoundObject {
    char pad[0x1a];
    unsigned char formType;
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }
};

struct LOADED_REF_DATA {
    char pad[0x20];
    unsigned short flags;
    bool GetFlag(unsigned bit) const { return (flags >> bit) & 1; }
    void SetFlag(unsigned short mask) { flags |= mask; }
};

class Actor;
class TESObjectREFR {
public:
    struct Methods {
        void *inherited[13];
        bool (*AddChange)(TESObjectREFR *, unsigned);
        void *inherited2[140 - 14];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    } *methods;
    char pad08[0x12];
    unsigned char formType;
    char pad1b[0xb8 - 0x1b];
    TESObjectCELL *parentCell;
    char padc0[0xe0 - 0xc0];
    TESBoundObject *objectReference;
    char pade8[0xf0 - 0xe8];
    LOADED_REF_DATA *loadedData;

    bool AddChange(unsigned changeFlags) { return methods->AddChange(this, changeFlags); }
    NiAVObject *Get3D() { return methods->Get3D(this); }
    Actor *AsActor();
    bool GetEditorDead() const;
    bool GetMotionBlur() const;
    void SetMultiBoundRef(TESObjectREFR *apRef);
    bool IsLoadedFlag(unsigned bit) const { return loadedData ? loadedData->GetFlag(bit) : false; }
};

class Actor : public TESObjectREFR {
public:
    char pad[0x300 - sizeof(TESObjectREFR)];
    AIProcess *currentProcess;
    bool ShouldBeRagdolled() const;
};

inline Actor *TESObjectREFR::AsActor() {
    return formType == ACHR_ID ? static_cast<Actor *>(this) : 0;
}

struct DAT_146721b70_t {
    char pad[0x238];
    BSPortalGraph *portalGraph;
};
extern DAT_146721b70_t *BSShaderManager_St;
extern int BSShaderManager_iObjectMotionBlurCount;

extern void AIProcess_SetEditorDeadActorActive(AIProcess *self, bool abVal);

namespace FOIslandActivationListener {
void ReferenceActivated(TESObjectREFR &arRefr, bool abAddChangeToRefr);
}

// src: PC_PDB_2019 0x140632530
void FOIslandActivationListener::ReferenceActivated(TESObjectREFR &arRefr, bool abAddChangeToRefr) {
    ENUM_FORM_ID eType = arRefr.objectReference->GetFormType();
    if (eType == STAT_ID || eType == SCOL_ID)
        return;
    Actor *pActor = arRefr.AsActor();
    if (abAddChangeToRefr && (!pActor || pActor->ShouldBeRagdolled()))
    {
        if (arRefr.IsLoadedFlag(15))
            arRefr.AddChange(6);
        else
            arRefr.AddChange(4);
    }
    if (arRefr.IsLoadedFlag(5) || arRefr.IsLoadedFlag(13)) {
        arRefr.loadedData->SetFlag(0x80);
        return;
    }
    if (pActor && pActor->GetEditorDead() && pActor->currentProcess)
        AIProcess_SetEditorDeadActorActive(pActor->currentProcess, true);
    bool bIsActor = arRefr.AsActor() != 0;
    NiNode *pParent = 0;
    if (arRefr.parentCell)
        pParent = bIsActor ? arRefr.parentCell->ActorNode() : arRefr.parentCell->DynamicNode();
    NiAVObject *p3D = arRefr.Get3D();
    if (pParent && p3D) {
        if (pParent != p3D->parent) {
            if (!bIsActor && BSShaderManager_St->portalGraph)
                BSShaderManager_St->portalGraph->DetachAlwaysRenderChild(p3D);
            TESObjectCELL::QueueAttachChild(&arRefr, pParent, true);
        }
        if (p3D->GetFlag(14)) {
            NiNode *pFade = p3D->IsFadeNode();
            if (pFade)
                pFade->flags |= 0x10000000;
        }
        arRefr.SetMultiBoundRef(0);
    }
    if (arRefr.GetMotionBlur())
        ++BSShaderManager_iObjectMotionBlurCount;
}
}   // namespace f4m_140632530

// @f4 0x1406326e0
// FOIslandActivationListener::ReferenceDeactivated   foislandactivationlistener.cpp:140
namespace f4m_1406326f0 {
class NiNode;
class NiObjectNET;
class NiAVObject;
class Actor;
class AIProcess;
class TESObjectCELL;
class TESObjectREFR;
class TaskQueueInterface;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBody;

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPreset_Invalid = 0,
        kPreset_Keyframed = 2
    };
};

class hknpBody
{
public:
    uint8_t aBodyData[0x44];
    uint32_t m_collisionFilterInfo; // +0x44
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
};

namespace TESHavokUtilities
{
    void ClearTelekinesisObject(bhkNPCollisionObject* apObject);
    void ClearNonSelfDamagingThrownObject(bhkNPCollisionObject* apObject);
    void PopTemporaryMass(bhkNPCollisionObject* apObject);
    void ClearPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void ObjSlot1();
    virtual void ObjSlot2();
    virtual void ObjSlot3();
    virtual NiNode* IsNode();         // +0x20 (slot 4)
    virtual void ObjSlot5();
    virtual NiAVObject* IsFadeNode(); // +0x30 (slot 6)

    bool HasControllerWithFlag100() const;
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t aObjectData[0x20]; // +0x08..+0x27
    NiNode* m_pkParent;        // +0x28
    uint8_t aAvData[0xd8];     // +0x30..+0x107
    uint64_t m_uFlags;         // +0x108
};

class NiNode : public NiAVObject
{
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    static int GetFlag(NiObjectNET* apObject, int aiMask)
    {
        BSXFlags* pFlags = Find(apObject);
        return pFlags ? (pFlags->m_iValue & aiMask) : 0;
    }

    uint8_t aHeader[0x18];
    int32_t m_iValue; // +0x18
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    struct FindInactiveCollision
    {
        bool* pbAllDeactivated;
    };

    template <class T>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apObject, const T& arVisitor);
}

class bhkWorld
{
public:
    static bool SetMotion(
        NiAVObject* apObject,
        hknpMotionPropertiesId::Preset aePreset,
        bool abRecurse,
        bool abForce,
        bool abAllowActivate);
};

class TaskQueueInterface
{
public:
    void QueueCellTransformChildTask(NiNode* apNode);
};

struct LOADED_REF_DATA
{
    uint8_t aHeader[0x20];
    uint16_t uiFlags; // +0x20
};

class TESObjectCELL : public TESForm
{
public:
    NiNode* DynamicNode() const;
    void AttachReference3D(TESObjectREFR* apRef, bool abOnTop, bool abQueueAttach);
};

class TESDataHandler
{
public:
    uint8_t aHeader[0x100d];
    bool bClearingData; // +0x100d
};

extern "C" void AIProcess_SetEditorDeadActorActive(AIProcess* apProcess, bool abActive);

class TESObjectREFR : public TESForm
{
public:
    // TESForm occupies slots 0..73 (+0x000..+0x248)
    // Get3D: slot 140 (+0x460), IsExplosion: slot 180 (+0x5a0),
    // IsProjectile: slot 182 (+0x5b0), EventSuccessfullyProcessed: slot 214 (+0x6b0)
    virtual void RefVFunc74();
    virtual void RefVFunc75();
    virtual void RefVFunc76();
    virtual void RefVFunc77();
    virtual void RefVFunc78();
    virtual void RefVFunc79();
    virtual void RefVFunc80();
    virtual void RefVFunc81();
    virtual void RefVFunc82();
    virtual void RefVFunc83();
    virtual void RefVFunc84();
    virtual void RefVFunc85();
    virtual void RefVFunc86();
    virtual void RefVFunc87();
    virtual void RefVFunc88();
    virtual void RefVFunc89();
    virtual void RefVFunc90();
    virtual void RefVFunc91();
    virtual void RefVFunc92();
    virtual void RefVFunc93();
    virtual void RefVFunc94();
    virtual void RefVFunc95();
    virtual void RefVFunc96();
    virtual void RefVFunc97();
    virtual void RefVFunc98();
    virtual void RefVFunc99();
    virtual void RefVFunc100();
    virtual void RefVFunc101();
    virtual void RefVFunc102();
    virtual void RefVFunc103();
    virtual void RefVFunc104();
    virtual void RefVFunc105();
    virtual void RefVFunc106();
    virtual void RefVFunc107();
    virtual void RefVFunc108();
    virtual void RefVFunc109();
    virtual void RefVFunc110();
    virtual void RefVFunc111();
    virtual void RefVFunc112();
    virtual void RefVFunc113();
    virtual void RefVFunc114();
    virtual void RefVFunc115();
    virtual void RefVFunc116();
    virtual void RefVFunc117();
    virtual void RefVFunc118();
    virtual void RefVFunc119();
    virtual void RefVFunc120();
    virtual void RefVFunc121();
    virtual void RefVFunc122();
    virtual void RefVFunc123();
    virtual void RefVFunc124();
    virtual void RefVFunc125();
    virtual void RefVFunc126();
    virtual void RefVFunc127();
    virtual void RefVFunc128();
    virtual void RefVFunc129();
    virtual void RefVFunc130();
    virtual void RefVFunc131();
    virtual void RefVFunc132();
    virtual void RefVFunc133();
    virtual void RefVFunc134();
    virtual void RefVFunc135();
    virtual void RefVFunc136();
    virtual void RefVFunc137();
    virtual void RefVFunc138();
    virtual void RefVFunc139();
    virtual NiAVObject* Get3D(); // slot 140 (+0x460)
    virtual void RefVFunc141();
    virtual void RefVFunc142();
    virtual void RefVFunc143();
    virtual void RefVFunc144();
    virtual void RefVFunc145();
    virtual void RefVFunc146();
    virtual void RefVFunc147();
    virtual void RefVFunc148();
    virtual void RefVFunc149();
    virtual void RefVFunc150();
    virtual void RefVFunc151();
    virtual void RefVFunc152();
    virtual void RefVFunc153();
    virtual void RefVFunc154();
    virtual void RefVFunc155();
    virtual void RefVFunc156();
    virtual void RefVFunc157();
    virtual void RefVFunc158();
    virtual void RefVFunc159();
    virtual void RefVFunc160();
    virtual void RefVFunc161();
    virtual void RefVFunc162();
    virtual void RefVFunc163();
    virtual void RefVFunc164();
    virtual void RefVFunc165();
    virtual void RefVFunc166();
    virtual void RefVFunc167();
    virtual void RefVFunc168();
    virtual void RefVFunc169();
    virtual void RefVFunc170();
    virtual void RefVFunc171();
    virtual void RefVFunc172();
    virtual void RefVFunc173();
    virtual void RefVFunc174();
    virtual void RefVFunc175();
    virtual void RefVFunc176();
    virtual void RefVFunc177();
    virtual void RefVFunc178();
    virtual void RefVFunc179();
    virtual TESObjectREFR* IsExplosion(); // slot 180 (+0x5a0)
    virtual void RefVFunc181();
    virtual TESObjectREFR* IsProjectile(); // slot 182 (+0x5b0)
    virtual void RefVFunc183();
    virtual void RefVFunc184();
    virtual void RefVFunc185();
    virtual void RefVFunc186();
    virtual void RefVFunc187();
    virtual void RefVFunc188();
    virtual void RefVFunc189();
    virtual void RefVFunc190();
    virtual void RefVFunc191();
    virtual void RefVFunc192();
    virtual void RefVFunc193();
    virtual void RefVFunc194();
    virtual void RefVFunc195();
    virtual void RefVFunc196();
    virtual void RefVFunc197();
    virtual void RefVFunc198();
    virtual void RefVFunc199();
    virtual void RefVFunc200();
    virtual void RefVFunc201();
    virtual void RefVFunc202();
    virtual void RefVFunc203();
    virtual void RefVFunc204();
    virtual void RefVFunc205();
    virtual void RefVFunc206();
    virtual void RefVFunc207();
    virtual void RefVFunc208();
    virtual void RefVFunc209();
    virtual void RefVFunc210();
    virtual void RefVFunc211();
    virtual void RefVFunc212();
    virtual void RefVFunc213();
    virtual void EventSuccessfullyProcessed(); // slot 214 (+0x6b0)

    bool GetMotionBlur() const;
    bool GetEditorDead() const;
    bool GetHasMandatoryAnimUpdate() const;
    static bool IsAshPile(const TESForm& arForm);

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }

    uint8_t aRefHeader[0x98];      // +0x20..+0xb7
    TESObjectCELL* pParentCell;    // +0xb8
    uint8_t aRefMiddle[0x30];      // +0xc0..+0xef
    LOADED_REF_DATA* pLoadedData;  // +0xf0
};

class Actor : public TESObjectREFR
{
public:
    uint8_t aActorData[0x208];  // +0xf8..+0x2ff
    AIProcess* pCurrentProcess; // +0x300
};

extern TESDataHandler* DAT_1458cf080;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern int32_t BSShaderManager_iObjectMotionBlurCount;

namespace FOIslandActivationListener
{
    // src: PC_PDB_2019 0x1406326f0
    void ReferenceDeactivated(TESObjectREFR* apRefr, const hknpBody& arBody)
    {
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(arBody);
        TESHavokUtilities::ClearTelekinesisObject(pCollisionObject);
        TESHavokUtilities::ClearNonSelfDamagingThrownObject(pCollisionObject);
        TESHavokUtilities::PopTemporaryMass(pCollisionObject);
        TESHavokUtilities::ClearPlayerGrabThrownObject(pCollisionObject);

        if (apRefr)
        {
            if (apRefr->pLoadedData)
                apRefr->pLoadedData->uiFlags &= ~0x80u;

            NiAVObject* pRoot = apRefr->Get3D();
            bool bAllDeactivated = true;

            if (apRefr->AsActor() || BSXFlags::GetFlag(pRoot, 8))
            {
                BSVisit::FindInactiveCollision kVisitor;
                kVisitor.pbAllDeactivated = &bAllDeactivated;
                BSVisit::TraverseScenegraphNPCollision(pRoot, kVisitor);
            }

            if (bAllDeactivated)
            {
                if (apRefr->IsProjectile())
                    apRefr->EventSuccessfullyProcessed();

                TESObjectCELL* pParentCell = apRefr->pParentCell;
                if (pParentCell && pRoot)
                {
                    NiNode* pParent = pRoot->m_pkParent;
                    if (pParent == pParentCell->DynamicNode())
                        pParentCell->AttachReference3D(apRefr, false, !DAT_1458cf080->bClearingData);
                }

                if (apRefr->GetMotionBlur())
                    BSShaderManager_iObjectMotionBlurCount = 0;

                Actor* pActor = apRefr->AsActor();
                if (pActor && pActor->GetEditorDead() && pActor->pCurrentProcess)
                    AIProcess_SetEditorDeadActorActive(pActor->pCurrentProcess, false);

                if (TaskQueueInterface_pInstance && pRoot && !apRefr->AsActor() && !apRefr->IsExplosion())
                {
                    LOADED_REF_DATA* pLoaded = apRefr->pLoadedData;
                    uint8_t uiFlagBit = pLoaded ? (static_cast<uint8_t>(pLoaded->uiFlags >> 5) & 1) : 0;
                    if (uiFlagBit == 0)
                    {
                        TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance;
                        pTaskQueue->QueueCellTransformChildTask(pRoot->IsNode());
                    }
                }

                if (TESObjectREFR::IsAshPile(*apRefr))
                    bhkWorld::SetMotion(pRoot, hknpMotionPropertiesId::kPreset_Invalid, true, false, true);

                if (pRoot && (static_cast<uint8_t>(pRoot->m_uFlags >> 14) & 1))
                {
                    NiAVObject* pFadeNode = pRoot->IsFadeNode();
                    if (pFadeNode &&
                        (static_cast<uint8_t>(pFadeNode->m_uFlags >> 28) & 1) &&
                        !pFadeNode->HasControllerWithFlag100() &&
                        !apRefr->GetHasMandatoryAnimUpdate())
                    {
                        pFadeNode->m_uFlags &= ~0x10000000ULL;
                    }
                }
            }
        }

        if ((arBody.m_collisionFilterInfo & 0x7F) == 0x14)
        {
            if (!apRefr || !apRefr->AsActor())
            {
                bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(arBody);
                if (pCol)
                    pCol->SetMotionType(hknpMotionPropertiesId::kPreset_Keyframed);
            }
        }
    }
}
}   // namespace f4m_1406326f0

// @f4 0x140632990
// <lambda_6675c7e1e288f218b85012ef8dac747a>::operator()   foislandactivationlistener.cpp:174
namespace f4m_1406329a0 {
uint64_t bhkNPCollisionObject_IsActive(uint64_t);

bool lambda_6675c7e1_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = bhkNPCollisionObject_IsActive(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(static_cast<uint8_t>(callResult1) == 0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1406329a0

// @f4 0x1406329e0
// <lambda_719bdeb7a825ff32328530fbf5f31523>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406329f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_719bdeb7_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406329f0

// @f4 0x140632a60
// <lambda_b3e6d007ebee5ed7e322d2f0375465f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140632a70 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b3e6d007_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140632a70

// @f4 0x140632b30
// <lambda_83319cae7063b41091e137a2287bdaa3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140632b40 {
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

bool lambda_83319cae_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140632b40

// @f4 0x140632b80
// <lambda_83319cae7063b41091e137a2287bdaa3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140632b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_83319cae(ManagedObject* const& object)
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
}   // namespace f4m_140632b90

// @f4 0x140632c00
// <lambda_bd5e99aa4ebf7624fb6efbf0e095f3da>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140632c10 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_bd5e99aa_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140632c10

// @f4 0x140632c20
// <lambda_bd5e99aa4ebf7624fb6efbf0e095f3da>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140632c30 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_bd5e99aa(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140632c30

// @f4 0x140632c90
// <lambda_5de84b9165a05fa9c7601d7c5e67920b>::operator()   aiprocess.h:1441
namespace f4m_140632ca0 {
class TESForm;
class FormEntryArray;

struct FormEntry140632ca0 {
    TESForm* form;
};

struct FormTypeCollector140632ca0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140632ca0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140632ca0(FormTypeCollector140632ca0* collector, const FormEntry140632ca0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140632ca0

// @f4 0x140632cd0
// <lambda_e1f805ad554d4c86b0be56dd18a6eb28>::operator()   aiprocess.h:1453
namespace f4m_140632ce0 {
void BSTArray_Add_2(void* apArg1);

int lambda_e1f805ad_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140632ce0

// @f4 0x140632d10
// <lambda_328840f6451caf02b689490a722e06aa>::operator()   aiprocess.h:1441
namespace f4m_140632d20 {
struct Form_140632d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140632d20
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140632d20** form);

struct Functor_140632d20
{
    const uint8_t* formType;
    Collector_140632d20** collector;

    uint32_t operator()(Form_140632d20** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_328840f6_op_call(Functor_140632d20* self, Form_140632d20** form)
{
    return (*self)(form);
}
}   // namespace f4m_140632d20

// @f4 0x140632d80
// BSVisit::TraverseScenegraphNPCollision<<lambda_6675c7e1e288f218b85012ef8dac747a> >   bsnodevisitation.h:241
namespace f4m_140632d90 {
class NiAVObject;
class NiNode;
class bhkNPCollisionObject;

// src: Reasoned declarations for the scene graph virtual interface.
class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiAVObject* IsNiAVObject();
    virtual NiNode* IsNiNode();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual bhkNPCollisionObject* IsNPCollisionObject();
};

class NiTimeController;
class NiExtraData;

// src: Reasoned layout of the named scene graph object.
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

// src: Reasoned names for the scene graph transform and bound.
class NiTransform {
public:
    float m_Rotate[3][4];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019 (scene graph pointer types).
class NiCollisionObject : public NiObject {};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: Reasoned layout of the child pointer array.
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    const T& GetAt(unsigned int index) const { return m_pBase[index]; }
    unsigned int GetSize() const { return m_usSize; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141d80eb0
class bhkNPCollisionObject : public NiCollisionObject {
public:
    bool IsActive() const;
};

namespace BSVisit {
// src: Reasoned names for traversal control and the visitor's captured flag.
enum BSVisitControl {
    kContinue,
    kStop,
    kSkipChildren
};

struct FindInactiveCollision {
    bool& hasInactiveCollision;

    BSVisitControl operator()(const bhkNPCollisionObject* collision) const
    {
        const bool inactive = !collision->IsActive();
        hasInactiveCollision = inactive;
        return hasInactiveCollision ? kContinue : kStop;
    }
};

template <class Visitor>
BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const Visitor& visitor);

// src: PC_PDB_2019 0x140632d90
template <>
BSVisitControl TraverseScenegraphNPCollision(
    NiAVObject* apAVObject, const FindInactiveCollision& visitor)
{
    const BSVisitControl continueTraversal = kContinue;
    BSVisitControl result = continueTraversal;
    if (apAVObject) {
        NiCollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision && collision->IsNPCollisionObject()) {
            result = visitor(static_cast<bhkNPCollisionObject*>(collision));
        }
        if (result == kSkipChildren) {
            result = continueTraversal;
        } else {
            NiNode* node = apAVObject->IsNiNode();
            if (node) {
                unsigned int childCount = node->m_kChildren.GetSize();
                for (unsigned int childIndex = 0; childIndex < childCount && result != kStop; ++childIndex) {
                    result = TraverseScenegraphNPCollision(node->m_kChildren.GetAt(childIndex), visitor);
                }
            }
        }
    }
    return result;
}
}
}   // namespace f4m_140632d90

// @f4 0x140632e70
// hkSignal2<hknpWorld *,hknpBodyId>::subscribe<void (__cdecl*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:77
namespace f4m_140632e80 {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall *imp_TlsGetValue)(unsigned long);
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142cbe608;

struct hknpWorld;
struct hknpBodyId;

struct hkSlot
{
    const void* vtable;
    uint64_t next;
    void* owner;
    void (*method)(hknpWorld*, hknpBodyId) throw();
};

struct hkSignalAllocatorVTable
{
    void* entry0;
    void* (__cdecl* allocate)(void*, uint32_t);
};

struct hkSignalAllocator
{
    hkSignalAllocatorVTable* vtable;
};

struct hkThreadAllocator
{
    int8_t pad0[0x58];
    hkSignalAllocator* allocator;
};

template <class T1, class T2>
class hkSignal2
{
public:
    struct Slot;

    Slot* subscribe(void (*method)(T1, T2), const char* name);
};

// src: PC_PDB_2019 0x140632e80
hkSignal2<hknpWorld*, hknpBodyId>::Slot* hkSignal2<hknpWorld*, hknpBodyId>::subscribe(void (*method)(hknpWorld*, hknpBodyId), char const* name)
{
    hkThreadAllocator* threadAllocator = (hkThreadAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkSignalAllocator* allocator = threadAllocator->allocator;
    hkSlot* slot;
    slot = (hkSlot*)allocator->vtable->allocate(allocator, 0x20);
    if (0 != slot)
    {
        slot->vtable = &DAT_142c86ac8;
        (&slot->next)[0] = *(uint64_t*)this & 0xfffffffffffffffcull;
        slot->owner = 0;
        *(uint64_t*)this = (*(unsigned int*)this & 3) | (uint64_t)slot;
        slot->vtable = &DAT_142cbe608;
        slot->method = method;
        return (Slot*)slot;
    }
    return 0;
}
}   // namespace f4m_140632e80

// @f4 0x140632ef0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::unsubscribe<void (__cdecl*)(hknpEventHandlerInput const &,hknpEvent const &)>   hksignalslots.hxx:114
namespace f4m_140632f00 {
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal2_unsubscribe(void* object, void* result, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, 0, &value, 8);
    return result;
}
}   // namespace f4m_140632f00

// @f4 0x140632f20
// hkSignal2<hknpWorld *,hknpBodyId>::unsubscribe<void (__cdecl*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:114
namespace f4m_140632f30 {
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal2_unsubscribe_2(void* object, void* result, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, 0, &value, 8);
    return result;
}
}   // namespace f4m_140632f30

// @f4 0x140632fb0
// hkSignal2<hknpWorld *,hknpBodyId>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyId)>::operator new   hksignalslots.hxx:37
namespace f4m_140632fc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_140632fc0

// @f4 0x140632fe0
// hkSignal2<hknpWorld *,hknpBodyId>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyId)>::operator delete   hksignalslots.hxx:37
namespace f4m_140632ff0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_140632ff0

// @f4 0x140633020
// hkSignal2<hknpWorld *,hknpBodyId>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_140633030 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_140633030

// @f4 0x140633060
// hkSignal2<hknpWorld *,hknpBodyId>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyId)>::`scalar deleting destructor'
namespace f4m_140633070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void blockFree(void* block, int32_t size); // slot 2
};

// src: Havok (hkMemoryRouter)
struct hkMemoryRouter
{
    uint8_t            unk00[0x58];
    hkMemoryAllocator* heap; // 0x58
};

extern uint32_t hkMemoryRouter_s_memoryRouter; // TLS slot of the thread's memory router

// src: RTTI
struct hkSlot
{
    // Only installs the vtable.
    hkSlot() {}
    virtual void unk00();

    void* hkSignal2_GlobalSlot_scalar_deleting_destructor(uint32_t flags);

    uint8_t unk08[0x18];
};

// The deleting destructor of a global signal slot, written out by hand.
void* hkSlot::hkSignal2_GlobalSlot_scalar_deleting_destructor(uint32_t flags)
{
    this->hkSlot::hkSlot();
    if (flags & 1)
    {
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(this, 0x20);
    }
    return this;
}
}   // namespace f4m_140633070

// @f4 0x1406330a0
// hkSignal2<hknpWorld *,hknpBodyId>::Slot::`scalar deleting destructor'
namespace f4m_1406330b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_Slot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x18);
    }
    return self;
}
}   // namespace f4m_1406330b0

// @f4 0x140633110
// hkSignal2<hknpWorld *,hknpBodyId>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyId)>::call   hksignalslots.hxx:40
namespace f4m_140633120 {
// The function-pointer slot of the signal.  src: RTTI (GlobalSlot)
typedef void (*SlotFn)(void* world, uint32_t bodyId);

// The signal's global slot.  src: RTTI (GlobalSlot / hkSignal2)
struct Signal2
{
    uint8_t pad000[0x18];
    SlotFn  m_pSlot;   // +0x18
};

// Invokes the slot with the world and body id.  src: reasoned name
void hkSignal2_GlobalSlot_call(Signal2* self, void* world, uint32_t bodyId)
{
    self->m_pSlot(world, bodyId);
    goto done;
done:
    ;
}
}   // namespace f4m_140633120

// @f4 0x140633130
// hkSignal2<hknpWorld *,hknpBodyId>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyId)>::matchMethod   hksignalslots.hxx:41
namespace f4m_140633140 {
struct Object
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
};

int hkSignal2_GlobalSlot_matchMethod(Object* object, uint64_t* value, uint32_t kind)
{
    if (kind == 8 && *value == object->unknown018)
        return 1;
    return 0;
}
}   // namespace f4m_140633140

// @f4 0x1429d91f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d9200 {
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
}   // namespace f4m_1429d9200

// @f4 0x1429d9220
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d9230 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d9230

// @f4 0x1429d9230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d9240 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d9240

// @f4 0x1429d9240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d9250 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d9250

// @f4 0x1429d9250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d9260 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d9260

// @f4 0x1429d9260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d9270 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d9270

// @f4 0x1429d9270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d9280 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d9280

// @f4 0x1429d9280
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d9290 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d9290

// @f4 0x1429d9290
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d92a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
    DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d92a0

// @f4 0x1429d92b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d92c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d92c0

// @f4 0x1429d92d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d92e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d92e0

// @f4 0x1429d92e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d92f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d92f0

// @f4 0x1429d9300
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d9310 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d9310

// @f4 0x1429d9320
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d9330 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d9330

// @f4 0x1429d9340
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d9350 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d9350

// @f4 0x1429d9360
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d9370 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d9370

// @f4 0x1429d9380
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d9390 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db654;
extern float DAT_1459db658;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db654 = fBS2HkScaleSC_f;
	DAT_1459db658 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d9390

// @f4 0x1429d93b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d93c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db644;
extern float DAT_1459db648;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db644 = fHk2BSScaleSC;
	DAT_1459db648 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d93c0

// @f4 0x142b70180
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70190 {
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
void DestroyNiPtrArray_142b70190() {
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
}   // namespace f4m_142b70190

// @f4 0x142b701e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b701f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b701f0

// @f4 0x142b701f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b70200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b70200

// @f4 0x142b70200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b70210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b70210

// @f4 0x142b70210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b70220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b70220

// @f4 0x142b70220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b70230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b70230

// @f4 0x142b70230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b70240
