#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <cstring>
#include <DirectXMath.h>
#include <dxgiformat.h>
#include <immintrin.h>

// @f4 0x140180520
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140180530 {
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
}   // namespace f4m_140180530

// @f4 0x140180570
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140180580 {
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
}   // namespace f4m_140180580

// @f4 0x1401805e0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401805f0 {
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
}   // namespace f4m_1401805f0

// @f4 0x140180640
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140180650 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140180650

// @f4 0x140180680
// BGSDecalManager::BGSDecalManager   bgsdecalmanager.cpp:396
namespace f4m_140180690 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern __declspec(thread) uint32_t etMemContextS;
extern const void* DAT_142c5b000[];

// The lock-free ring behind the static message queue.
struct PendingDecalRing;
PendingDecalRing* BSTLocklessQueue_ObjQueueBase_ctor(void* ring);

struct DecalArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>  src: RTTI
struct PendingSkinnedDecalQueue {
    const void* const* vtable;
    __declspec(align(128)) uint8_t storage[0x2000];
    PendingDecalRing* ring;

    void Construct() {
        vtable = DAT_142c5b000;
        ring = storage ? (BSTLocklessQueue_ObjQueueBase_ctor(storage), reinterpret_cast<PendingDecalRing*>(storage)) : 0;
    }
};

struct DecalSlots {
    uint32_t slots[63];
};

// The decal manager singleton; its constructor registers the instance first.  src: RTTI
struct BGSDecalManager {
    uint8_t singleton;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    PendingSkinnedDecalQueue pendingSkinnedDecals;
    DecalArray unk2180;
    DecalArray unk2198;
    uint32_t unk21B0;
    DecalArray unk21B8;
    uint32_t unk21D0;
    DecalArray unk21D8;
    DecalSlots unk21F0;

    BGSDecalManager* BGSDecalManager_ctor();
};

extern BGSDecalManager* DAT_1458d4660;

BGSDecalManager* BGSDecalManager::BGSDecalManager_ctor() {
    DAT_1458d4660 = this;
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    pendingSkinnedDecals.Construct();
    unk2180.Construct();
    unk2198.Construct();
    unk21B0 = 0;
    unk21B8.Construct();
    unk21D0 = 0;
    unk21D8.Construct();
    uint32_t savedContext = etMemContextS;
    memset(&unk21F0, 0, sizeof(unk21F0));
    etMemContextS = savedContext;
    return this;
}
}   // namespace f4m_140180690

// @f4 0x140180790
// BGSDecalManager::~BGSDecalManager   bgsdecalmanager.cpp:584
namespace f4m_1401807a0 {
extern const void* const DAT_142c5afd0[];
extern void* DAT_1458d4660;

void BGSDecalManager_RemoveAllDecals(void* object, int mode);
void BSTArray_ForEach(void* array, void* local);
void BSTArray_dtor(void* component);
void BSTArray_dtor_2(void* component);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct MessageQueue_1401807a0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct DecalManager_1401807a0
{
    uint8_t unk000[0x80];
    const void* const* vtable;      
    uint8_t unk088[0x2078];
    void* unk2100;                  
    uint8_t unk2108[0x78];
    MessageQueue_1401807a0 queue;  
    uint8_t unk21a8[0x10];
    uint8_t unk21b8[0x10];
    uint8_t unk21c8[0x10];
};

void BGSDecalManager_dtor(DecalManager_1401807a0* manager)
{
    BGSDecalManager_RemoveAllDecals(manager, 0);

    MessageQueue_1401807a0* queue = (MessageQueue_1401807a0*)((uint8_t*)manager + 0x2180);
    uint32_t local;
    BSTArray_ForEach(queue, &local);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    BSTArray_dtor((uint8_t*)manager + 0x21d8);
    BSTArray_dtor((uint8_t*)manager + 0x21b8);
    BSTArray_dtor_2((uint8_t*)manager + 0x2198);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    BSTArrayBase_dtor(&queue->base);
    BSTArrayHeapAllocator_dtor(queue);

    manager->unk2100 = 0;
    manager->vtable = DAT_142c5afd0;
    DAT_1458d4660 = 0;
}
}   // namespace f4m_1401807a0

// @f4 0x140180a00
// BGSDecalManager::AddDecalEmitter   bgsdecalmanager.cpp:918
namespace f4m_140180a10 {
struct BGSDecalEmitter;

struct BGSDecalManager {
    uint8_t pad00[0x2180];
    BSTArrayHeapAllocator DecalEmitterA_allocator;
    BSTArrayBase DecalEmitterA_base;
    uint8_t pad21a8[0x18];

    void AddDecalEmitter(BGSDecalEmitter* apEmitter);
};

extern const void* const DAT_142c4a948[];

extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, void* functor, uint32_t capacity, uint32_t elemSize);

// src: PC_PDB_2019 0x140180a10
void BGSDecalManager::AddDecalEmitter(BGSDecalEmitter* apEmitter)
{
    if (!apEmitter)
        return;

    BGSDecalManager* manager = this;
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(DAT_142c4a948));
    functor[1] = &manager->DecalEmitterA_allocator;

    BSTArrayHeapAllocator* allocator = &manager->DecalEmitterA_allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(allocator) + 0x10), functor, allocator->capacity, 8);
    if (index != 0xFFFFFFFF) {
        BGSDecalEmitter** slot = reinterpret_cast<BGSDecalEmitter**>(allocator->data) + index;
        if (slot)
            *slot = apEmitter;
    }
}
}   // namespace f4m_140180a10

// @f4 0x1401817a0
// BGSDecalManager::InitializeSkinnedDecal   bgsdecalmanager.cpp:1174
namespace f4m_1401817b0 {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class BSRenderPass;
class BSTempEffect;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

template <class T, class C>
class NiTFlags
{
public:
    T Flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTNewInterface;

template <class T, class A>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList;
    };

    BSFadeNode* GetFadeNode() const { return pFadeNode; }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
};

class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* GetShaderProperty() const
    {
        return static_cast<BSShaderProperty*>(static_cast<NiProperty*>(spProperties[1]));
    }

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry
{
};

class BGSDecalNode : public NiNode
{
public:
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& ruiCreationTime);
    void FadeSkinnedDecalAtIndex(unsigned int uiIndex);

    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

class DECAL_CREATION_DATA
{
public:
    NiMatrix3 kProjection;
    NiPoint3A pOrigin;
    NiPoint3A pDirection;
    NiPoint3A pSurfaceNormal;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjRefr;
    NiPointer<NiAVObject> spAVObj;
};

// BGSDecalNode::ms_RTTI (no map entry).
extern "C" const NiRTTI BGSDecalNode_ms_RTTI;
// BGSDecalManager::iMaxSkinDecalPerActor (map entry is not a valid C++ spelling).
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecalPerActor;

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData);
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData, BGSDecalNode* apDecalNode, BSTriShape* apShape);
};

// src: PC_PDB_2019 0x1401817b0
void BGSDecalManager::InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData)
{
    BSTriShape* pShape = arDecalData.spAVObj->IsTriShape();
    BSShaderProperty* pShaderProp = pShape ? pShape->GetShaderProperty() : 0;
    // Q14: inline GetFadeNode() in the ternary preserves the unthreaded null check before the FindBGSDecalNode guard.
    NiNode* pRoot = pShaderProp ? pShaderProp->GetFadeNode() : 0;
    BGSDecalNode* pDecalNode = 0;
    if (pRoot)
        pDecalNode = FindBGSDecalNode(pRoot, true);
    if (!pDecalNode)
        pDecalNode = CreateDecalNode(pRoot, true);

    if (pDecalNode->m_kChildren.GetEffectiveSize() >= BGSDecalManager_iMaxSkinDecalPerActor.uValue.u)
    {
        unsigned int creationTime;
        pDecalNode->FadeSkinnedDecalAtIndex(pDecalNode->GetOldestSkinnedDecalCreationFrameIndex(creationTime));
    }

    const uint32_t uiPreviousContext = etMemContextS;
    etMemContextS = 0x21;
    InitializeSkinnedDecal(arDecalData, pDecalNode, pShape);
    etMemContextS = uiPreviousContext;
}

// @f4-second-body 0x140181a30
BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* pDecalNode = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.GetSize(); ++i)
        {
            if (pDecalNode)
                break;
            NiAVObject* pChild = apRoot->m_kChildren.GetAt(i);
            if (pChild && pChild->GetRTTI() == &BGSDecalNode_ms_RTTI)
            {
                pDecalNode = static_cast<BGSDecalNode*>(pChild);
                if ((abSkinnedNode && !pDecalNode->bSkinnedNode) || (!abSkinnedNode && pDecalNode->bSkinnedNode))
                    pDecalNode = 0;
            }
        }
    }
    return pDecalNode;
}
}   // namespace f4m_1401817b0

// @f4 0x1401819e0
// BGSDecalManager::UpdateDecals   bgsdecalmanager.cpp:600
namespace f4m_1401819f0 {
struct Table_1401819f0
{
    char data[0x20];
};

struct Object_1401819f0
{
    char pad00[4];
    uint32_t first;                 // 0x04
    uint32_t second;                // 0x08
    char pad0c[0x2180 - 0x0c];
    Table_1401819f0 table;          // 0x2180
};

void BSTArray_ConditionalRemove(Table_1401819f0* table, Object_1401819f0** out, bool flag) throw();
void BGSDecalManager_UpdateDecalNodeA(Object_1401819f0* self) throw();

inline void Reset(Object_1401819f0* self)
{
    self->first = 0;
    self->second = 0;
    Object_1401819f0* result;
    BSTArray_ConditionalRemove(&self->table, &result, true);
}

void BGSDecalManager_UpdateDecals(Object_1401819f0* self)
{
    Reset(self);
    BGSDecalManager_UpdateDecalNodeA(self);
}
}   // namespace f4m_1401819f0

// @f4 0x140181a20
// BGSDecalManager::FindBGSDecalNode   bgsdecalmanager.cpp:782
namespace f4m_140181a30 {
// src: PC_PDB_2019 0x140181a30
extern "C" const char BGSDecalNode_ms_RTTI[];

class NiAVObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual const void* GetRTTI() const;
};

class BGSDecalNode : public NiAVObject {
public:
    char pad[0x168];
    bool bSkinnedNode;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    void* _vptr;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short _pad16;
};

class NiNode : public NiAVObject {
public:
    char pad[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BGSDecalManager {
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* result = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.m_usESize && !result; ++i)
        {
            BGSDecalNode* node = (BGSDecalNode*)apRoot->m_kChildren.m_pBase[i].m_pObject;
            if (node && node->GetRTTI() == &BGSDecalNode_ms_RTTI)
            {
                result = node;
                if ((abSkinnedNode && !node->bSkinnedNode) || (!abSkinnedNode && node->bSkinnedNode))
                    result = 0;
            }
        }
    }
    return result;
}
}   // namespace f4m_140181a30

// @f4 0x140181b00
// BGSDecalManager::CreateDecalNode   bgsdecalmanager.cpp:935
namespace f4m_140181b10 {
class NiNode;
class BSTempEffect;
class BGSDecalEmitter;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* DAT_142c4a948[];

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);
extern "C" void* MemoryManager_Allocate(char* buffer, size_t size, unsigned int alignment, bool zeroInit);
class BGSDecalNode;
extern "C" BGSDecalNode* BGSDecalNode_ctor(void* memory, NiNode* apRoot, bool abSkinnedNode);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* array, void* allocatorFunctor, unsigned int capacity, unsigned int elementSize);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class BGSDecalNode : public NiRefObject
{
public:
    BGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

class BGSDecalManager
{
public:
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    bool singletonInitialized;
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    __declspec(align(128)) uint8_t PendingSkinnedDecalAttachQueue[8448];
    uint8_t DecalEmitterA[24];
    uint8_t DecalNodeA[24];
};

// src: PC_PDB_2019 0x140181b10
BGSDecalNode* BGSDecalManager::CreateDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(DAT_1438cc980, 384, 16, true);
    BGSDecalNode* node;
    if (memory)
    {
        node = BGSDecalNode_ctor(memory, apRoot, abSkinnedNode);
        if (node)
            node->IncRefCount();
    }
    else
    {
        node = nullptr;
    }

    uint8_t* array = (uint8_t*)&DecalNodeA;
    void* allocatorFunctor[2];
    allocatorFunctor[0] = DAT_142c4a948;
    allocatorFunctor[1] = array;
    unsigned int index = BSTArrayBase_AddUninitialized(array + 0x10, allocatorFunctor, *(uint32_t*)(array + 8), 8);
    BGSDecalNode** slot = (BGSDecalNode**)(*(uint8_t**)array + (size_t)index * 8);
    if (slot)
    {
        *slot = node;
        if (node)
            node->IncRefCount();
        *slot = node;
    }
    if (node)
        node->DecRefCount();

    return node;
}
}   // namespace f4m_140181b10

// @f4 0x140181bf0
// BGSDecalManager::RemoveDecal   bgsdecalmanager.cpp:1484
namespace f4m_140181c00 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRemoveDecal(void*);

void BGSDecalManager_RemoveDecal()
{
    TaskQueueInterface_QueueRemoveDecal(TaskQueueInterface_pInstance);
}
}   // namespace f4m_140181c00

// @f4 0x140181c10
// BGSDecalManager::RemoveStaticDecalsIntersecting   bgsdecalmanager.cpp:1288
namespace f4m_140181c20 {
struct Reference_140181c20;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Reference_140181c20* reference);
void* TESObjectREFR_GetMultiBound(uint32_t* handle);

struct Reference_140181c20
{
    virtual void unk00(), unk08(), unk10(), unk18(), unk20(), unk28(), unk30(), unk38();
    virtual void unk40(), unk48(), unk50(), unk58(), unk60(), unk68(), unk70(), unk78();
    virtual void unk80(), unk88(), unk90(), unk98(), unka0(), unka8(), unkb0(), unkb8();
    virtual void unkc0(), unkc8(), unkd0(), unkd8(), unke0(), unke8(), unkf0(), unkf8();
    virtual void unk100(), unk108(), unk110(), unk118(), unk120(), unk128(), unk130(), unk138();
    virtual void unk140(), unk148(), unk150(), unk158(), unk160(), unk168(), unk170(), unk178();
    virtual void unk180(), unk188(), unk190(), unk198(), unk1a0(), unk1a8(), unk1b0(), unk1b8();
    virtual void unk1c0(), unk1c8(), unk1d0(), unk1d8(), unk1e0(), unk1e8(), unk1f0(), unk1f8();
    virtual void unk200(), unk208(), unk210(), unk218(), unk220(), unk228(), unk230(), unk238();
    virtual void unk240(), unk248(), unk250(), unk258(), unk260(), unk268(), unk270(), unk278();
    virtual void unk280(), unk288(), unk290(), unk298(), unk2a0(), unk2a8(), unk2b0(), unk2b8();
    virtual void unk2c0(), unk2c8(), unk2d0(), unk2d8(), unk2e0(), unk2e8(), unk2f0(), unk2f8();
    virtual void unk300(), unk308(), unk310(), unk318(), unk320(), unk328(), unk330(), unk338();
    virtual void unk340(), unk348(), unk350(), unk358(), unk360(), unk368(), unk370(), unk378();
    virtual void unk380(), unk388(), unk390(), unk398(), unk3a0(), unk3a8(), unk3b0(), unk3b8();
    virtual void unk3c0(), unk3c8(), unk3d0(), unk3d8(), unk3e0(), unk3e8(), unk3f0(), unk3f8();
    virtual void unk400(), unk408(), unk410(), unk418(), unk420(), unk428(), unk430(), unk438();
    virtual void unk440(), unk448(), unk450(), unk458();
    virtual void* unk460();
    uint8_t padding[0x20];
    uint32_t handleBits;
};

struct Holder_140181c20
{
    Reference_140181c20* reference;
};

struct Owner_140181c20
{
    uint8_t unk00[0x21b8];
    void* unk21b8;
};

struct HandlePair_140181c20
{
    void* first;
    void* second;
};

void BSTArray_ConditionalRemove_2(void* component, HandlePair_140181c20* pair, bool flag);

void BGSDecalManager_RemoveStaticDecalsIntersecting(Owner_140181c20* owner, Holder_140181c20* holder)
{
    Reference_140181c20* ref = holder->reference;
    uint32_t handle;
    if (ref != 0 && (ref->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
        BSPointerHandleManagerInterface_CreateHandle(&handle, ref);

    HandlePair_140181c20 pair;
    pair.first = TESObjectREFR_GetMultiBound(&handle);
    pair.second = holder->reference->unk460();

    BSTArray_ConditionalRemove_2(&owner->unk21b8, &pair, true);
}
}   // namespace f4m_140181c20

// @f4 0x140181c90
// BGSDecalManager::RemoveAllDecals   bgsdecalmanager.cpp:1547
namespace f4m_140181ca0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

extern "C" void BSTArray_ConditionalRemove_3(__int64, __int64, unsigned char);
extern "C" void BSTArray_ForEach(__int64, __int64);
extern "C" void BGSDecalManager_RemoveAllDecals_2();
extern "C" void BGSDecalManager_RemoveAllPermanentDecals(__int64);
extern "C" void BSTArrayHeapAllocator_Deallocate(__int64);
extern "C" __int64 BSFadeNode_FindParentFadeNode(__int64);
extern "C" bool BSFadeNode_UpdateGeomArray(void*, unsigned int);
extern "C" void* memset(void*, int, size_t);

void BGSDecalManager_RemoveAllDecals(__int64 a0, unsigned char a1)
{
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1062;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1119;
    unsigned int v1120;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1153;
    __int64 v1154;
    __int64 v1168;
    __int64 v1182;
    unsigned int v1183;
    {
      unsigned int v1184;
      char v_lh1;
      char v_lh0;
      __int64 t11;
      int t13;
      __int64 t20;
      int t22;
      __int64 t29;
      int t31;
      v1007 = (unsigned int)((unsigned int)0);
      v1008 = (unsigned int)((unsigned char)(a1));
      v1009 = (__int64)((__int64)(a0));
      *(__int64*)((char*)((__int64)(a0)) + 4) = (__int64)(v1007);
      *(__int64*)((char*)((__int64)(a0)) + 12) = (__int64)(v1007);
      BGSDecalManager_RemoveAllDecals_2();
      if ((unsigned char)(v1008) != (unsigned char)0) {
          v1023 = (__int64)(v1009 + (__int64)8600);
          v1024 = (__int64)((__int64)&v_lh1);
          v1025 = (unsigned char)((unsigned char)1);
          BSTArray_ConditionalRemove_3((__int64)(v1023), (__int64)(v1024), (unsigned char)(v1025));
      } else {
          v1039 = (__int64)(v1009);
          BGSDecalManager_RemoveAllPermanentDecals((__int64)(v1039));
          v1053 = (unsigned int)((unsigned int)(v1007));
          if ((unsigned int)*(int*)((char*)(v1009) + 8616) > (unsigned int)(v1007)) {
              do {
                  v1054 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
                  v1055 = (unsigned int)(v1053);
                  v1056 = (__int64)(*(__int64*)((char*)(v1054) + (v1055)*8));
                  if (v1056 != (__int64)0) {
                      v1057 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                      if (v1057 != (__int64)0) {
                          v1062 = (__int64)BSFadeNode_FindParentFadeNode((__int64)(v1057));
                          v1071 = (__int64)(v1062);
                          if (v1062 != (__int64)0) {
                              t11 = (__int64)((__int64)&*(int*)((char*)(v1062) + 8));
                              t13 = (int)_InterlockedIncrement((long*)(t11));
                          }
                          v1072 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                          v1073 = (__int64)(v1056);
                          v1074 = (__int64)(*(__int64*)((char*)(v1072)));
                          ((vc0*)(v1072))->s61((__int64)(v1073));
                          if (v1071 != (__int64)0) {
                              *(__int64*)((char*)(v1071) + 264) &= (__int64)(-1073741825);
                              v1088 = (unsigned int)((int)(-1));
                              v1089 = (__int64)(v1071);
                              BSFadeNode_UpdateGeomArray((void*)(v1089), 0xffffffffu);
                              t20 = (__int64)((__int64)&*(int*)((char*)(v1071) + 8));
                              t22 = (int)_InterlockedDecrement((long*)(t20));
                              if (t22 == (int)0) {
                                  v1103 = (__int64)(*(__int64*)((char*)(v1071)));
                                  v1104 = (__int64)(v1071);
                                  ((void (*)(__int64))(*(__int64*)((char*)(v1103) + 8)))((__int64)(v1104));
                              }
                          }
                      }
                  }
                  v1053 = (unsigned int)(v1053 + (unsigned int)1);
              } while (v1053 < (unsigned int)*(int*)((char*)(v1009) + 8616));
          }
          v1119 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
          if (v1119 != (__int64)0) {
              v1120 = (unsigned int)(*(int*)((char*)(v1009) + 8616));
              if (v1120 != (unsigned int)0) {
                  v1121 = (unsigned int)(v1120);
                  do {
                      v1122 = (__int64)(*(__int64*)((char*)(v1119)));
                      if (v1122 != (__int64)0) {
                          t29 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                          t31 = (int)_InterlockedDecrement((long*)(t29));
                          if (t31 == (int)0) {
                              v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                              ((vc1*)(v1122))->s1();
                          }
                      }
                      v1119 = (__int64)(v1119 + (__int64)8);
                      v1121 = (__int64)(v1121 - (__int64)1);
                  } while (v1121 != (__int64)0);
              }
              v1137 = (__int64)(v1009 + (__int64)8600);
              BSTArrayHeapAllocator_Deallocate((__int64)(v1137));
              *(int*)((char*)(v1009) + 8616) = (int)((unsigned int)(v1007));
          }
      }
      v1153 = (__int64)((__int64)&v_lh0);
      v1154 = (__int64)(v1009 + (__int64)8576);
      BSTArray_ForEach((__int64)(v1154), (__int64)(v1153));
      if ((__int64)*(__int64*)((char*)(v1009) + 8576) != v1007) {
          v1168 = (__int64)(v1009 + (__int64)8576);
          BSTArrayHeapAllocator_Deallocate((__int64)(v1168));
          *(int*)((char*)(v1009) + 8592) = (int)((unsigned int)(v1007));
      }
      v1182 = (__int64)(v1009 + (__int64)8688);
      v1183 = (unsigned int)((unsigned int)0);
      v1184 = (unsigned int)((int)252);
    }
    memset((void*)(v1009 + 8688), 0, 0xfc);
}
}   // namespace f4m_140181ca0

// @f4 0x140181e10
// BGSDecalManager::RemoveAllDecalsFrom3D   bgsdecalmanager.cpp:1592
namespace f4m_140181e20 {
class BGSDecalNode;

class NiNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* GetObjectOwner();         // slot 6

    char pad08[0x20];
    NiNode* pParent;                        // 0x28
};

struct Property_140181e20
{
    char pad00[0x48];
    void* pOwner;                           // 0x48
};

class BSGeometry : public NiNode
{
public:
    char pad30[0x138 - 0x30];
    Property_140181e20* pSkinProperty;      // 0x138
    void* spSkinInstance;                   // 0x140
};

void BGSDecalNode_RemoveTempDecals(BGSDecalNode* node, const BSGeometry* apGeom);

class BGSDecalManager
{
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apNode, bool abSkinned);
    void RemoveAllDecalsFrom3D(const BSGeometry* apGeom);
};

// src: PC_PDB_2019 0x140181e20
void BGSDecalManager::RemoveAllDecalsFrom3D(const BSGeometry* apGeom)
{
    if (apGeom)
    {
        bool bSkinned = apGeom->spSkinInstance != 0;
        NiNode* pNode;
        if (bSkinned)
        {
            void* pOwner = apGeom->pSkinProperty;
            if (pOwner)
                pOwner = apGeom->pSkinProperty->pOwner;
            pNode = apGeom->pParent;
            while (pNode && pNode->GetObjectOwner() != pOwner)
                pNode = pNode->pParent;
        }
        else
        {
            pNode = apGeom->pParent;
        }
        if (pNode)
        {
            BGSDecalNode* pDecalNode = FindBGSDecalNode(pNode, bSkinned);
            if (pDecalNode)
                BGSDecalNode_RemoveTempDecals(pDecalNode, apGeom);
        }
    }
}
}   // namespace f4m_140181e20

// @f4 0x140181ed0
// BGSDecalManager::RemoveAllDecalsFromCell   bgsdecalmanager.cpp:1636
namespace f4m_140181ee0 {
struct Local8;
struct Object;

struct Local8
{
	void* p0;
};

struct Member2180_Object
{
	char data[0x38];
};

struct Member21b8_Object
{
	char data[0x20];
};

struct Member21d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x2180];
	Member2180_Object k2180;
	Member21b8_Object k21b8;
	Member21d8_Object k21d8;
};

void BSTArray_ConditionalRemove_4(void*, void*, unsigned char);
void BSTArray_ConditionalRemove_5(void*, void*, unsigned char);
void BSTArray_ConditionalRemove_6(void*, void*, unsigned char);

void BGSDecalManager_RemoveAllDecalsFromCell(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.p0 = &auiArg1;
	BSTArray_ConditionalRemove_4(&apThis->k21b8, &kLocal8, 1);
	kLocal8.p0 = &auiArg1;
	BSTArray_ConditionalRemove_5(&apThis->k21d8, &kLocal8, 1);
	kLocal8.p0 = &auiArg1;
	BSTArray_ConditionalRemove_6(&apThis->k2180, &kLocal8, 1);
}
}   // namespace f4m_140181ee0

// @f4 0x140181f50
// BGSDecalManager::FadeOldestSkinnedDecal   bgsdecalmanager.cpp:1680
namespace f4m_140181f60 {
struct Item_140181f60;

int BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex(Item_140181f60* item, uint32_t* key);
void BGSDecalNode_FadeSkinnedDecalAtIndex(Item_140181f60* item, int value);

struct Owner_140181f60 {
    char pad[0x2198];
    Item_140181f60** data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;

    Item_140181f60** begin() { return size == 0 ? 0 : data; }
    Item_140181f60** end() { return size == 0 ? 0 : data + size; }
};

void BGSDecalManager_FadeOldestSkinnedDecal(Owner_140181f60* self) {
    Item_140181f60* best = 0;
    int bestValue = 0;
    uint32_t bestKey = 0xffffffff;
    Item_140181f60** it = self->begin();
    Item_140181f60** last = self->end();
    for (; it != last; ++it) {
        uint32_t key = 0xffffffff;
        int value = BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex(*it, &key);
        if (key < bestKey) {
            best = *it;
            bestKey = key;
            bestValue = value;
        }
    }
    if (best)
        BGSDecalNode_FadeSkinnedDecalAtIndex(best, bestValue);
}
}   // namespace f4m_140181f60

// @f4 0x140182500
// BGSDecalManager::IsValidDecalImpact   bgsdecalmanager.cpp:663
namespace f4m_140182510 {
struct FUN_140182510_Struct {
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

extern "C" bool BGSDecalManager_IsValidDecalImpact(FUN_140182510_Struct* self)
{
    uint8_t result = reinterpret_cast<uint8_t (*)(FUN_140182510_Struct*)>(
        *reinterpret_cast<uint64_t*>(self->unk00 + 0x188))(self);
    bool flag = (result == 0);
    if (flag) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unkE0);
        uint32_t value = ptr[0x1A];
        if (value == 0x2D || value == 0x33) {
            flag = false;
        }
    }
    return flag;
}
}   // namespace f4m_140182510

// @f4 0x140182550
// BGSDecalManager::GetDecal   bgsdecalmanager.cpp:2160
namespace f4m_140182560 {
void* BGSDecalManager_GetDecal(void* owner, void** list)
{
    return list[7];
}
}   // namespace f4m_140182560

// @f4 0x140182560
// BGSDecalManager::DoRemoveDecal   bgsdecalmanager.cpp:1496
namespace f4m_140182570 {
struct Object;

struct Object
{
    virtual void vf0();
    int m8;
    virtual void* vf1();
};

__declspec(noalias) void* BGSDecalManager_RemoveDecal_2(void*, void*, int);
extern "C" __declspec(noalias) void* BGSDecalManager_RemovePermanentDecal(void*, void*, int);

static __forceinline void Help_1(Object*& tmp)
{
    if (tmp != 0)
    {
        if ((_InterlockedDecrement((long*)&tmp->m8)) == 0)
        {
            tmp->vf1();
        }
    }
}

static __forceinline void Help_2(Object*& tmp)
{
    tmp = 0;
}

void BGSDecalManager_DoRemoveDecal(void* __restrict apArg1, int apArg2, unsigned char apArg3)
{
    union { Object* tmp; unsigned char pad_1[8]; };
    Help_2(tmp);
    if ((uint8_t)apArg3 != 0)
    {
        BGSDecalManager_RemovePermanentDecal(apArg1, &tmp, apArg2);
    }
    else
    {
        BGSDecalManager_RemoveDecal_2(apArg1, &tmp, apArg2);
    }
    Help_1(tmp);
}
}   // namespace f4m_140182570

// @f4 0x1401825e0
// BGSDecalManager::InitializeSkinnedDecal   bgsdecalmanager.cpp:1205
namespace f4m_1401825f0 {
class BGSDecalManager;
class BSTempEffect;
class BSTriShape;
class MemoryManager;
void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class BGSDecalManager {
    friend void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
private:
    void QueueSkinnedDecal(BSTempEffect *, BSTriShape *);
};
class MemoryManager {
    friend void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern float DAT_1436d8640;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t FixedStrings_strSkinnedDecalNode;

uint64_t BSTempEffectGeometryDecal_ctor(uint8_t *, uint8_t *, float, uint8_t *);

uint8_t NiObjectNET_SetName(uint64_t, uint64_t *);
uint64_t NiNode_ctor(uint8_t *, uint32_t);

inline uint32_t decref_43(int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    uint8_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint8_t *this_01;
    uint64_t v5;

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0xd0, 0, false)));
    v5 = 0;
    if (this_00 != (uint8_t *)0x0) {
        v4 = (uint8_t *)BSTempEffectGeometryDecal_ctor(this_00,a1,DAT_1436d8640,a3);
        if (v4 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 8));
        }
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    if (*(int64_t *)(a1 + 0xa8) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_01 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x140, 0x10, true)));
        if (this_01 != (uint8_t *)0x0) {
            v5 = NiNode_ctor(this_01,0);
        }
        *(uint64_t *)(a1 + 0xa8) = v5;
        NiObjectNET_SetName(v5,(uint64_t *)(&FixedStrings_strSkinnedDecalNode));
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)a2 + 0x1d0))(a2,*(uint64_t *)(a1 + 0xa8),true);
    }
    v2 = *(int64_t **)(a1 + 0xa8);
    v3 = *(int64_t **)(v4 + 0x60);
    if (v3 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(v4 + 0x60) = v2;
        if (v3 != (int64_t *)0x0) {
            v2 = v3 + 1;
            decref_43(v2, v3);
        }
    }
    ((BGSDecalManager *)(self))->QueueSkinnedDecal((BSTempEffect *)(v4), (BSTriShape *)(a3));
    v1 = v4 + 8;
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
    }
    return;
}
}   // namespace f4m_1401825f0

// @f4 0x140182750
// BGSDecalManager::QueueSkinnedDecal   bgsdecalmanager.cpp:1231
namespace f4m_140182760 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject4 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
};
struct VObject5 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64);
};
struct VObject6 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject7 {
    virtual void Unk_00();
    virtual void Unk_01();
};

void BGSDecalManager_QueueSkinnedDecal(__int64 obj, __int64 obj2, __int64 obj3)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused;
    } locals;
    __int64 ptr2;
    __int64 value;
    __int64 ptr4;
    unsigned int value2;
    __int64 ptr5;
    __int64 ptr6;
    __int64 value3;
    __int64 ptr8;
    __int64 ptr9;
    __int64 ptr10;
    int value4;
    __int64 ptr11;
    int value5;
    __int64 ptr12;
    int value6;
    __int64 ptr = 0;
    locals.first = ptr;
    locals.second = ptr;
    if (obj2 != 0) {
        ptr8 = (__int64)(int*)((char*)obj2 + 8);
        _InterlockedIncrement((long*)ptr8);
        ptr = locals.second;
        locals.first = obj2;
    }
    if (ptr != obj3) {
        ptr2 = ptr;
        if (obj3 != 0) {
            ptr9 = (__int64)(int*)((char*)obj3 + 8);
            _InterlockedIncrement((long*)ptr9);
        }
        ptr = obj3;
        locals.second = obj3;
        if (ptr2 != 0) {
            ptr10 = (__int64)(int*)((char*)ptr2 + 8);
            value4 = _InterlockedDecrement((long*)ptr10);
            if (value4 == 0) {
                *(__int64*)ptr2;
                ((VObject*)ptr2)->Unk_01();
            }
            ptr = locals.second;
        }
    }
    if (obj2 != 0) {
        if (*(__int64*)((char*)obj2 + 0x60) != 0) {
            if (obj3 != 0) {
                if (*(__int64*)((char*)obj3 + 0x140) != 0) {
                    *(__int64*)obj3;
                    value = ((VObject2*)obj3)->Unk_3B();
                    if (value != 0) {
                        *(__int64*)obj3;
                        ptr4 = ((VObject3*)obj3)->Unk_3B();
                        value2 = *(int*)((char*)obj3 + 0x160);
                        if ((unsigned int)*(int*)((char*)ptr4 + 0x34) <= value2) {
                            ptr5 = locals.first;
                            *(__int64*)ptr5;
                            ((VObject4*)ptr5)->Unk_28();
                            ptr6 = obj + 128;
                            value3 = (__int64)&locals;
                            *(__int64*)ptr6;
                            locals.third = 2;
                            ((VObject5*)ptr6)->Unk_02(value3);
                        }
                    }
                    ptr = locals.second;
                }
            }
        }
    }
    if (ptr != 0) {
        ptr11 = (__int64)(int*)((char*)ptr + 8);
        value5 = _InterlockedDecrement((long*)ptr11);
        if (value5 == 0) {
            *(__int64*)ptr;
            ((VObject6*)ptr)->Unk_01();
        }
    }
    __int64 ptr7 = locals.first;
    if (ptr7 != 0) {
        ptr12 = (__int64)(int*)((char*)ptr7 + 8);
        value6 = _InterlockedDecrement((long*)ptr12);
        if (value6 == 0) {
            *(__int64*)ptr7;
            ((VObject7*)ptr7)->Unk_01();
        }
    }
}
}   // namespace f4m_140182760

// @f4 0x140182870
// BGSDecalManager::UpdateDecalNodeA   bgsdecalmanager.cpp:631
namespace f4m_140182880 {
class BGSDecalNode : public NiRefObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* pParent;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    void EraseFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = this->size - auiIndex - auiCount;
        uint32_t uiMoveCount = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            (*this)[auiIndex + i].~T();
        this->MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }
};

class BGSDecalManager
{
private:
    void UpdateDecalNodeA();

    uint8_t unk00[0x2198];
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    uint32_t uiDecalNodeARemoveIter;
};

// src: PC_PDB_2019 0x140182880
void BGSDecalManager::UpdateDecalNodeA()
{
    uint32_t uiCount = DecalNodeA.size;
    if (uiCount)
    {
        uint32_t uiIndex = uiDecalNodeARemoveIter;
        uint32_t uiLimit = (uiCount > 16) ? 16 : uiCount;
        uint32_t uiLastIndex = uiCount - 1;
        uint32_t uiIter = 0;
        do
        {
            if (uiIndex > uiLastIndex)
                uiIndex = 0;

            if (!DecalNodeA[uiIndex]->pParent)
            {
                DecalNodeA.EraseFast(uiIndex, 1);
                --uiCount;
                --uiLastIndex;
                if (uiCount < uiLimit)
                    uiLimit = uiCount;
            }
            else
            {
                ++uiIndex;
            }
            ++uiIter;
        } while (uiIter < uiLimit);
        uiDecalNodeARemoveIter = uiIndex;
    }
}
}   // namespace f4m_140182880

// @f4 0x140182990
// BGSDecalManager::FindDecal   bgsdecalmanager.cpp:2092
namespace f4m_1401829a0 {
// src: PC_PDB_2019 0x1401829a0

struct BSTempEffectD {
    virtual void Unk0();
    virtual void Destroy();
    volatile long refCount;
    uint8_t pad0[0x1c];
    uint32_t effectID;

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&refCount);
        if (newRefCount == 0) Destroy();
    }
};

struct NiPointerD {
    BSTempEffectD* m_pObject;
    NiPointerD& operator=(BSTempEffectD* object) {
        BSTempEffectD* previous = m_pObject;
        if (previous != object) {
            if (object) object->IncRefCount();
            m_pObject = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};

struct ArrayD {
    BSTempEffectD** data;
    uint8_t pad0[8];
    uint32_t count;
    uint8_t pad1[4];
};

struct BGSDecalManagerD {
    uint8_t pad0[0x21b8];
    ArrayD kDecalA;
    uint32_t uiNextDecalWriteIdx;
    uint8_t pad1[4];
    ArrayD kPermanentDecalA;
};

bool FindDecal(BGSDecalManagerD* self, NiPointerD& arTempEffect, unsigned int uiEffectID, bool abPermanent)
{
    ArrayD* arr = abPermanent ? &self->kPermanentDecalA : &self->kDecalA;
    uint32_t i = 0;
    bool found = false;
    for (; i < arr->count && !found; ++i) {
        BSTempEffectD* p = self->kPermanentDecalA.data[i];
        if (p->effectID == uiEffectID) {
            arTempEffect = p;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_1401829a0

// @f4 0x140182a30
// BGSDecalManager::RemoveDecal   bgsdecalmanager.cpp:2112
namespace f4m_140182a40 {
class NiRTTI;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long IncRefCount() { return _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL;

// Field names are inferred from construction and update.
class BSTempEffect : public NiObject
{
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

namespace BSDeferredDecal
{
    // Only the field read here has a known place; the rest are not used here.
    class BSDFDecal : public NiRefObject
    {
    public:
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint64_t uiUnknown60;   // meaning unknown
        uint64_t uiUnknown68;   // meaning unknown
        uint64_t uiUnknown70;   // meaning unknown
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
        uint64_t uiUnknown88;   // meaning unknown
        uint64_t uiUnknown90;   // meaning unknown
        uint64_t uiUnknown98;   // meaning unknown
        uint64_t uiUnknownA0;   // meaning unknown
        uint64_t uiUnknownA8;   // meaning unknown
        uint64_t uiUnknownB0;   // meaning unknown
        uint64_t uiUnknownB8;   // meaning unknown
        float fUnknownC0;          // meaning unknown (set to 1.0 by the constructor)
        unsigned short usUnknownC4; // meaning unknown (a constructor argument)
    };
}

extern NiRTTI DAT_1458d45f0;    // BSTempEffectScreenSpaceDecal::ms_RTTI (class in an anonymous namespace)

namespace
{
    class BSTempEffectScreenSpaceDecal : public BSTempEffect
    {
    public:
        bool bUnknown30;                               // meaning unknown
        NiPointer<BSDeferredDecal::BSDFDecal> spDecal;   // name is a guess
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class BGSDecalEmitter;
class BGSDecalNode;

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int uiUnknown00;   // meaning unknown
};

class BSTSingletonSDMOpStaticBuffer;

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
};

template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    // Storage the lockless queue object is constructed into (placement new in the manager's constructor).
    __declspec(align(128)) char cQueueBuffer[0x2000];
    void* pQueue;
};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct PendingSkinnedDecal;

private:
    bool RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);

public:
    BSDeferredDecal::BSDFDecal* GetDecal(BSTempEffect* apEffect) const
    {
        return static_cast<BSTempEffectScreenSpaceDecal*>(apEffect)->spDecal;
    }

public:
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
    BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator> DecalEmitterA;
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    unsigned int uiDecalNodeARemoveIter;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;
    unsigned int uiNextDecalWriteIdx;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;
    unsigned int uiDynamicObjects[63];   // a real array in the class (252 bytes)
};

// src: PC_PDB_2019 0x140182a40
bool BGSDecalManager::RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (uint32_t i = 0; i < kDecalA.size && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            if (pEffect->GetRTTI() == &DAT_1458d45f0)
            {
                unsigned short usIndex = GetDecal(pEffect)->usUnknownC4;
                bool bCounted = GetDecal(pEffect) && usIndex != 0;
                if (bCounted && usIndex > 1)
                {
                    unsigned int uiIndex = (usIndex >> 1) - 1;
                    --uiDynamicObjects[uiIndex];
                }
            }
            arTempEffect = pEffect;
            kDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace f4m_140182a40

// @f4 0x140182b40
// BGSDecalManager::RemovePermanentDecal   bgsdecalmanager.cpp:2144
namespace f4m_140182b50 {
class TESObjectCELL;

class BSTempEffect : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    float fLifetime;           // 0x10
    TESObjectCELL* pCell;      // 0x18
    float fAge;                // 0x20
    bool bInitialized;         // 0x24
    unsigned int uiEffectID;   // 0x28
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
    uint32_t QSize() const { return size; }
    void Remove(uint32_t uiIndex, uint32_t uiCount);
};

struct PendingSkinnedDecalQueue
{
    char storage[0x2100];
};

class BGSDecalManager
{
public:
    unsigned int uiSingletonFlag;              // 0x0
    unsigned int uiDecalsThisFrame;            // 0x4
    unsigned int uiSkinnedDecalsThisFrame;     // 0x8
    unsigned int uiDecalCount;                 // 0xc
    unsigned int uiSkinnedDecalCount;          // 0x10
    char unk14[0x6c];                          // 0x14
    PendingSkinnedDecalQueue PendingSkinnedDecalAttachQueue;   // 0x80
    BSTArray<void*, BSTArrayHeapAllocator> DecalEmitterA;      // 0x2180
    BSTArray<void*, BSTArrayHeapAllocator> DecalNodeA;         // 0x2198
    unsigned int uiDecalNodeARemoveIter;                       // 0x21b0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;            // 0x21b8
    unsigned int uiNextDecalWriteIdx;                                            // 0x21d0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;   // 0x21d8
    unsigned int uiDynamicObjects[63];                                           // 0x21f0

private:
    bool RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);
};

// src: PC_PDB_2019 0x140182b50
bool BGSDecalManager::RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (unsigned int i = 0; i < kPermanentDecalA.QSize() && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kPermanentDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            arTempEffect = pEffect;
            kPermanentDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace f4m_140182b50

// @f4 0x140182c00
// BGSDecalManager::UpdateDecalLighting   bgsdecalmanager.cpp:1105
namespace f4m_140182c10 {
// Picks a stencil reference for a dynamic object's decals (reusing the one already on its geometry, or the first
// free slot) and pushes it to every lighting shader in the object's scene graph.

class NiRTTI;
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual void Unk18();
    virtual NiNode* IsNode();                // 0x20
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual BSGeometry* IsGeometry();        // 0x40
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12

    T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x118];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void UpdateStencilRef(unsigned short ausStencilRef);

    char pad008[0xda];
    unsigned short usStencilRef;   // 0xe2
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;   // BSLightingShaderProperty's RTTI

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130];
    BSShaderProperty* spShaderProperty;   // 0x138
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

// The two scene-graph visitors (lambdas in the original).
struct FindStencilRef_
{
    unsigned short* pStencilRef;
    unsigned int* puiIndex;
};

struct SetStencilRef_
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BSShaderProperty* pProperty = apGeometry->spShaderProperty;
        bool bLighting = pProperty ? pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI : false;
        if (bLighting)
        {
            BSLightingShaderProperty* pLighting = static_cast<BSLightingShaderProperty*>(pProperty);
            if (pLighting->usStencilRef != *pStencilRef)
            {
                pLighting->usStencilRef = *pStencilRef;
                pLighting->UpdateStencilRef(*pStencilRef);
            }
        }
        return BSVisit::BSVISIT_CONTINUE;
    }

    unsigned short* pStencilRef;
};

// BSVisit::TraverseScenegraphGeometries for each visitor.
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries(NiAVObject* apObject, FindStencilRef_& arFunctor);
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_2(NiAVObject* apObject, SetStencilRef_& arFunctor);

inline BSVisit::BSVisitControl TraverseSetStencilRef_(NiAVObject* apObject, SetStencilRef_& arFunctor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
    if (apObject)
    {
        BSGeometry* pGeometry = apObject->IsGeometry();
        if (pGeometry)
            return arFunctor(pGeometry);
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount && eResult != BSVisit::BSVISIT_STOP; ++i)
                eResult = BSVisit_TraverseScenegraphGeometries_2(pNode->m_kChildren.GetAt(i), arFunctor);
        }
    }
    return eResult;
}

class BGSDecalManager
{
public:
    void UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef);

    char pad0000[0x21f0];
    unsigned int uiDynamicObjects[63];   // 0x21f0
};

// src: PC_PDB_2019 0x140182c10
void BGSDecalManager::UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef)
{
    arStencilRef = 1;
    unsigned int uiindex = 0xffffffff;
    FindStencilRef_ find = { &arStencilRef, &uiindex };
    BSVisit_TraverseScenegraphGeometries(&arAVObject, find);
    if (uiindex == 0xffffffff)
    {
        for (unsigned int i = 0; i < 63; ++i)
        {
            if (!uiDynamicObjects[i])
            {
                uiindex = i;
                arStencilRef = static_cast<unsigned short>(i * 2 + 3);
                break;
            }
        }
    }
    if (uiindex != 0xffffffff)
        ++uiDynamicObjects[uiindex];

    SetStencilRef_ set = { &arStencilRef };
    TraverseSetStencilRef_(&arAVObject, set);
}
}   // namespace f4m_140182c10

// @f4 0x140182d80
// BGSDecalEmitter::BGSDecalEmitter   bgsdecalmanager.cpp:1316
namespace f4m_140182d90 {
struct FUN_140182d90_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
    void* unk10;
};

extern "C" FUN_140182d90_Struct* BGSDecalEmitter_ctor(FUN_140182d90_Struct* self, void* src_ptr, void* r8_ptr, uint32_t r9_val)
{
    self->unk10 = nullptr;

    if (src_ptr != nullptr)
    {
        _InterlockedIncrement((long*)((uint8_t*)src_ptr + 8));
        self->unk10 = src_ptr;
    }

    self->unk08 = r8_ptr;
    self->unk00 = r9_val;
    self->unk04 = 0;

    return self;
}
}   // namespace f4m_140182d90

// @f4 0x140182db0
// BGSDecalEmitter::~BGSDecalEmitter   bgsdecalmanager.cpp:1324
namespace f4m_140182dc0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140182dc0_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140182dc0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BGSDecalEmitter_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
        const uint32_t atomicValue301 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue301 != 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface140182dc0_27*>(value131)->Invoke();
        }
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value421 == 0)) {
        const uint32_t atomicValue511 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value));
        if (!(atomicValue511 != 0)) {
            const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value421);
            reinterpret_cast<DispatchInterface140182dc0_3c*>(value421)->Invoke();
        }
    }
}
}   // namespace f4m_140182dc0

// @f4 0x140183850
// BGSDecalGroup::RemoveAllDecals   bgsdecalmanager.cpp:2024
namespace f4m_140183860 {
// src: PC_PDB_2019 0x140183860

class TaskQueueInterface
{
public:
    void QueueRemoveDecal(unsigned int uiDecal, bool abPermanent);
};

// The engine's dynamic array: the allocator's block, then the element count.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    // Frees the element block and forgets the contents.
    void Release()
    {
        if (this->data)
        {
            BSTArrayHeapAllocator::Deallocate();
            this->size = 0;
        }
    }
};

struct DECAL_CREATION_DATA;

class BGSDecalGroup
{
public:
    void RemoveAllDecals();

private:
    bool bPermanentGroup;   // +0x00
    bool bManualSaveLoad;   // +0x01
    char m_pad02[0x06];     // +0x02

    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;                 // +0x08
    BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator> PendingDecalsA;       // +0x20
};

extern "C" void* DAT_1458d4660;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

// Queues every decal of this group for removal and frees the group's list.
void BGSDecalGroup::RemoveAllDecals()
{
    if (DAT_1458d4660 != 0)
    {
        for (unsigned int i = 0; i < kDecalGroupA.size; ++i)
            TaskQueueInterface_pInstance->QueueRemoveDecal(((unsigned int*)kDecalGroupA.data)[i],
                bPermanentGroup);
    }

    kDecalGroupA.Release();
}
}   // namespace f4m_140183860

// @f4 0x1401838c0
// BGSDecalGroup::SaveDecalGroup   bgsdecalmanager.cpp:2039
namespace f4m_1401838d0 {
// Does nothing (an empty override or callback).
void BGSDecalGroup_SaveDecalGroup()
{
}
}   // namespace f4m_1401838d0

// @f4 0x1401838d0
// BGSDecalGroup::LoadDecalGroup   bgsdecalmanager.cpp:2069
namespace f4m_1401838e0 {
// Does nothing (an empty override or callback).
void BGSDecalGroup_LoadDecalGroup()
{
}
}   // namespace f4m_1401838e0

// @f4 0x1401838e0
// <lambda_71b4343a3c6e1fc0801a7f26dcc8666e>::operator()   bgsdecalmanager.cpp:611
namespace f4m_1401838f0 {
struct UpdateVisitor;
struct UpdateOwner;
struct UpdateEvent;

struct UpdateState
{
    uint8_t updateScratch[0xe8];
    UpdateEvent* pendingEvent;
};
struct UpdateEvent
{
    int32_t remainingUpdates;
    bool completed;
    UpdateOwner* owner;
    UpdateState* state;
};

void BGSDecalEmitter_Update(UpdateEvent* event);
void BGSDecalEmitter_scalar_deleting_destructor(UpdateEvent* event, uint32_t flags);

int lambda_71b4343a_op_call(UpdateVisitor* visitor, UpdateEvent** event, bool* removed)
{
    if (*event)
    {
        BGSDecalEmitter_Update(*event);
        if ((*event)->completed)
        {
            (*event)->state->pendingEvent = 0;
            if (*event)
                BGSDecalEmitter_scalar_deleting_destructor(*event, 1);
            *removed = true;
        }
    }
    return 1;
}
}   // namespace f4m_1401838f0

// @f4 0x140183940
// <lambda_71b4343a3c6e1fc0801a7f26dcc8666e>::<helper_func_cdecl>   bgsdecalmanager.cpp:625
namespace f4m_140183950 {
extern "C" void BGSDecalEmitter_Update(void* self);
extern "C" void BGSDecalEmitter_scalar_deleting_destructor(void* self, int flag);

struct Cls_140183950 {
    void* ptr;
};

extern "C" int lambda_71b4343a(Cls_140183950* self, uint8_t* out)
{
    void* p = self->ptr;
    if (p != nullptr) {
        BGSDecalEmitter_Update(p);
        void* q = self->ptr;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(q) + 4) != 0) {
            void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r) + 0xe8) = 0;
            void* s = self->ptr;
            if (s != nullptr) {
                BGSDecalEmitter_scalar_deleting_destructor(s, 1);
            }
            *out = 1;
        }
    }
    return 1;
}
}   // namespace f4m_140183950

// @f4 0x1401839d0
// <lambda_021bdc3a7e75e400acbb7b0d2e0ae0ac>::operator()   bgsdecalmanager.cpp:959
namespace f4m_1401839e0 {
struct C_1401839e0
{
    char pad0[0xa0];
    __m128 pos;         // 0xa0
    float radiusA;      // 0xb0
    float radiusB;      // 0xb4
    char pad1[0xc4 - 0xb8];
    uint16_t count;     // 0xc4
};

struct B_1401839e0
{
    char pad[0x38];
    C_1401839e0* target;
};

struct A_1401839e0
{
    char pad0[0x30];
    __m128 pos;         // 0x30
    char pad1[0x8c - 0x40];
    float rA;           // 0x8c
    float rB;           // 0x90
    char pad2[0xb8 - 0x94];
    float divisor;      // 0xb8
    char pad3[0xe0 - 0xbc];
    uint8_t flag;       // 0xe0
};

struct Closure_1401839e0
{
    A_1401839e0* a;
    bool* result;

    int lambda_021bdc3a_op_call(B_1401839e0* b);
};

static float Max_(float a, float b) { return a > b ? a : b; }
int Closure_1401839e0::lambda_021bdc3a_op_call(B_1401839e0* b)
{
    C_1401839e0* c = b->target;
    if (c)
    {
        A_1401839e0* self = a;
        if ((c->count > 0) == self->flag)
        {
            float r1 = Max_(c->radiusA, c->radiusB);
            __m128 d = _mm_sub_ps(self->pos, c->pos);
            d = _mm_mul_ps(d, d);
            float r2 = Max_(self->rA, self->rB);
            float lim = (r2 + r1) * (r2 + r1) / self->divisor;
            float dist = d.m128_f32[0] + d.m128_f32[1] + d.m128_f32[2];
            if (!(dist > lim)) { *result = 0; return 0; }
        }
    }
    return 1;
}
}   // namespace f4m_1401839e0

// @f4 0x140183ab0
// <lambda_25264f67d0f4e6969b0f8c41c5b31baf>::operator()   bgsdecalmanager.cpp:1113
namespace f4m_140183ac0 {
extern uint8_t BSLightingShaderProperty_ms_RTTI;

class ShaderProperty_140183ac0
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual const void* GetRTTI() const;

    uint8_t pad08[0xE2 - 0x08];
    uint16_t count;
};

struct Leaf_1401850e0
{
    uint8_t pad000[0x138];
    ShaderProperty_140183ac0* shaderProperty;
};

struct Captures_140183ac0
{
    uint16_t* count;
    uint32_t* last;
};

// src: PC_PDB_2019 0x140183ac0
int lambda_25264f67_op_call(void* self, Leaf_1401850e0* apGeometry)
{
    Captures_140183ac0* captures = (Captures_140183ac0*)self;
    ShaderProperty_140183ac0* property = apGeometry->shaderProperty;
    bool sameType = false;
    if (property)
    {
        sameType = property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI;
    }
    if (sameType && property->count > 1)
    {
        *captures->count = property->count;
        *captures->last = (*captures->count >> 1) - 1;
        return 1;
    }
    return 0;
}
}   // namespace f4m_140183ac0

// @f4 0x140183b40
// <lambda_09e6c714989122a3449244a39c7f5121>::operator()   bgsdecalmanager.cpp:1153
namespace f4m_140183b50 {
struct NiRTTI;

extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class RenderPassTarget : public NiObject
{
public:
    uint8_t unk08[0xda];
    uint16_t passIndex;
};

struct VisitedObject
{
    uint8_t unk000[0x138];
    RenderPassTarget* target;
};

void BSLightingShaderProperty_UpdateStencilRef(RenderPassTarget* target, uint16_t passIndex);

inline bool IsExactKindOf(const NiRTTI& rtti, const NiObject* object)
{
    bool result = false;
    if (object)
        result = object->GetRTTI() == &rtti;
    return result;
}

struct SetPassIndexVisitor
{
    const uint16_t* passIndex;

    int lambda_09e6c714_op_call(VisitedObject* object);
};

int SetPassIndexVisitor::lambda_09e6c714_op_call(VisitedObject* object)
{
    RenderPassTarget* target = object->target;
    if (IsExactKindOf(BSLightingShaderProperty_ms_RTTI, target) && target->passIndex != *passIndex)
    {
        target->passIndex = *passIndex;
        BSLightingShaderProperty_UpdateStencilRef(target, *passIndex);
    }
    return 0;
}
}   // namespace f4m_140183b50

// @f4 0x140183d70
// <lambda_c8617226e8860518f994fb814b4b556e>::operator()   bgsdecalmanager.cpp:1640
namespace f4m_140183d80 {
extern "C" void* DAT_1458d45f0;

struct FUN_140183d80_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct FUN_140183d80_Src {
    void** vtable;
};

extern "C" int32_t lambda_c8617226_op_call(FUN_140183d80_Src* self, FUN_140183d80_Obj* obj, uint8_t* out)
{
    if (obj != nullptr) {
        void** vtable = obj->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(obj);
        if (type == &DAT_1458d45f0) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (obj->unk18 == expected) {
                *out = 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140183d80

// @f4 0x140183df0
// <lambda_1a4c5243953402da975abf251f5e1129>::operator()   bgsdecalmanager.cpp:1652
namespace f4m_140183e00 {
extern "C" void* DAT_1458d45f0;

struct FUN_140183d80_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct FUN_140183d80_Src {
    void** vtable;
};

extern "C" int32_t lambda_1a4c5243_op_call(FUN_140183d80_Src* self, FUN_140183d80_Obj* obj, uint8_t* out)
{
    if (obj != nullptr) {
        void** vtable = obj->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(obj);
        if (type == &DAT_1458d45f0) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (obj->unk18 == expected) {
                *out = 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140183e00

// @f4 0x140183e70
// <lambda_5b5d2d1a833e0f1a627b183bc3025bd9>::operator()   bgsdecalmanager.cpp:1664
namespace f4m_140183e80 {
extern "C" void BGSDecalEmitter_scalar_deleting_destructor(void* self, int flag);

struct Cls_140183e80 {
    void* unk00;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0xd0];
    uint64_t unkE8;
};

extern "C" int lambda_5b5d2d1a_op_call(void** self, Cls_140183e80* a2, uint8_t* a3)
{
    Cls_140183e80* r10 = a2;
    if (a2 != nullptr) {
        void* r9 = a2->unk10;
        if (r9 != nullptr) {
            void* v = *self;
            void* v2 = *static_cast<void**>(v);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r9) + 0x18) == v2) {
                *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r9) + 0xe8) = 0;
                BGSDecalEmitter_scalar_deleting_destructor(r10, 1);
                *a3 = 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140183e80

// @f4 0x140183ee0
// <lambda_144a85a2cab9ebd0731a67de9c0fb662>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140183ef0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_144a85a2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140183ef0

// @f4 0x140183f60
// <lambda_e90f5a9acc648ec902ef3f20fcb111e5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140183f70 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e90f5a9a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140183f70

// @f4 0x140184030
// <lambda_87099b0d9adc9ac1fac90bf3ea7af206>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140184040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87099b0d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140184040

// @f4 0x140184080
// <lambda_87099b0d9adc9ac1fac90bf3ea7af206>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140184090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87099b0d(ManagedObject* const& object)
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
}   // namespace f4m_140184090

// @f4 0x140184100
// <lambda_e22655ed91d351cc6c75dfd230410997>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140184110 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e22655ed_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140184110

// @f4 0x140184120
// <lambda_e22655ed91d351cc6c75dfd230410997>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140184130 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e22655ed(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140184130

// @f4 0x140184150
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::Add<`anonymous namespace'::BSTempEffectScreenSpaceDecal *>   bstarray.inl:629
namespace f4m_140184160 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140184160

// @f4 0x1401841c0
// BSLoadGameAVObject<NiAVObject>   bgssaveloadglobalfunc.h:55
namespace f4m_1401841d0 {
class NiRefObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer& operator=(T* rhs) {
        T* old = object;
        if (old != rhs) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* object;
};

struct Source;
struct RawHolder {
    NiRefObject* object;
    uint64_t extra;
};
bool BSLoadGameAVObject_f(Source* source, RawHolder* result);

// Fetches the object into result.
bool BSLoadGameAVObject_2(Source* source, NiPointer<NiRefObject>& result) {
    RawHolder holder;
    holder.object = 0;
    bool found = BSLoadGameAVObject_f(source, &holder);
    result = holder.object;
    return found;
}
}   // namespace f4m_1401841d0

// @f4 0x140184230
// ClearArray<BGSDecalEmitter,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140184240 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_140184240 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach(RecordArray* array, DestroyFunctor_140184240* functor);

void ClearArray_f(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_140184240 functor;
    BSTArray_ForEach(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140184240

// @f4 0x140184e90
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<<lambda_021bdc3a7e75e400acbb7b0d2e0ae0ac> >   bstarray.h:712
namespace f4m_140184ea0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult lambda_021bdc3a_op_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return lambda_021bdc3a_op_call(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<lambda> for the decal overlap lambda: the
// array is the first parameter, then the lambda.
// src: PC_PDB_2019 0x140184ea0
BSContainer::ForEachResult BSTArray_ForEach_2(const BSTArray<NiPointer<BSTempEffect> >& arArray, const DecalOverlapLambda& arFunctor)
{
    return arArray.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult lambda_021bdc3a_op_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140184ea0

// @f4 0x140184ef0
// BGSDecalManager::ForEachDecal<<lambda_021bdc3a7e75e400acbb7b0d2e0ae0ac> >   bgsdecalmanager.h:346
namespace f4m_140184f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult lambda_021bdc3a_op_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return lambda_021bdc3a_op_call(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

class BGSDecalManager
{
public:
    unsigned char aucUnknown000[0x21b8];          // +0x00
    BSTArray<NiPointer<BSTempEffect> > kDecals;   // +0x21b8

    template <class FUNCTOR>
    void ForEachDecal(const FUNCTOR& arFunctor) const;
};

// src: PC_PDB_2019 0x140184f00
template <>
void BGSDecalManager::ForEachDecal<DecalOverlapLambda>(const DecalOverlapLambda& arFunctor) const
{
    kDecals.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult lambda_021bdc3a_op_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140184f00

// @f4 0x140184f40
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::DoAddDecal>   bsnodevisitation.h:394
namespace f4m_140184f50 {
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

int DoAddDecal_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoAddDecal_op_call(visitor, node);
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
}   // namespace f4m_140184f50

// @f4 0x140185010
// BSVisit::TraverseScenegraphGeometries<<lambda_09e6c714989122a3449244a39c7f5121> >   bsnodevisitation.h:165
namespace f4m_140185020 {
class Unknown140185020Node;
class Unknown140185020Leaf;

// A scene-graph object: slot 4 returns it as a node with children, slot 8 as a leaf.
class Unknown140185020Object {
public:
    virtual ~Unknown140185020Object();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Unknown140185020Node* AsNode();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual Unknown140185020Leaf* AsLeaf();
};

typedef unsigned short ChildCount;
typedef Unknown140185020Object* ChildPointer;

// A node with an array of children and a 16-bit child count.
class Unknown140185020Node {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ChildPointer* unk128;
    short unk130;
    ChildCount unk132;
};

// Called for every leaf; a result of 1 stops the walk.
int lambda_09e6c714_op_call(void* context, Unknown140185020Leaf* leaf);

// Visits every leaf under object; stops as soon as a visit returns 1.
int BSVisit_TraverseScenegraphGeometries_2(Unknown140185020Object* object, void* context)
{
    int result = 0;
    if (object) {
        Unknown140185020Leaf* leaf = object->AsLeaf();
        if (leaf) {
            result = lambda_09e6c714_op_call(context, leaf);
        } else {
            Unknown140185020Node* node = object->AsNode();
            if (node) {
                unsigned int count = node->unk132;
                for (unsigned int i = 0; i < count && result != 1; ++i) {
                    Unknown140185020Object* child = node->unk128[i];
                    result = BSVisit_TraverseScenegraphGeometries_2(child, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140185020

// @f4 0x1401850d0
// BSVisit::TraverseScenegraphGeometries<<lambda_25264f67d0f4e6969b0f8c41c5b31baf> >   bsnodevisitation.h:165
namespace f4m_1401850e0 {
struct Node_1401850e0;
struct Leaf_1401850e0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401850e0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401850e0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401850e0* AsLeaf();
};

struct Node_1401850e0 {
    uint8_t unk00[0x128];
    Object_1401850e0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_25264f67_op_call(void* visitor, Leaf_1401850e0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1401850e0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401850e0* leaf = object->AsLeaf()) {
            result = lambda_25264f67_op_call(visitor, leaf);
        } else if (Node_1401850e0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401850e0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401850e0

// @f4 0x1401851e0
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401851f0 {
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
}   // namespace f4m_1401851f0

// @f4 0x140185200
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140185210 {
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
}   // namespace f4m_140185210

// @f4 0x140185220
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140185230 {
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
}   // namespace f4m_140185230

// @f4 0x140185300
// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>::BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>   bstmessagequeue.h:237
namespace f4m_140185310 {
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor(void* self);
extern "C" void* DAT_142c5b000;

struct BSTCommonStaticMessageQueue_140185310 {
    void* vtable;
    uint8_t unk08[0x2078];
    void* unk2080;
};

extern "C" BSTCommonStaticMessageQueue_140185310* BSTCommonStaticMessageQueue_ctor(BSTCommonStaticMessageQueue_140185310* self)
{
    void* inner = reinterpret_cast<uint8_t*>(self) + 0x80;
    self->vtable = &DAT_142c5b000;
    if (inner != nullptr) {
        BSTLocklessQueue_ObjQueueBase_ctor(inner);
        self->unk2080 = inner;
    } else {
        self->unk2080 = nullptr;
    }
    return self;
}
}   // namespace f4m_140185310

// @f4 0x1401853a0
// ConcreteTempEffectFactory<`anonymous namespace'::BSTempEffectScreenSpaceDecal,2>::ConcreteTempEffectFactory<`anonymous namespace'::BSTempEffectScreenSpaceDecal,2>   bstempeffect.h:89
namespace f4m_1401853b0 {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c5b700[];

uint64_t ConcreteTempEffectFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5b700);
    ITempEffectFactory_RegisterFactory(2, arg1);
    return arg1;
}
}   // namespace f4m_1401853b0

// @f4 0x1401854f0
// BSTLocklessQueue::ObjMultiProdCons<BGSDecalManager::PendingSkinnedDecal,128,0>::ObjMultiProdCons<BGSDecalManager::PendingSkinnedDecal,128,0>
namespace f4m_140185500 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140185500

// @f4 0x140185510
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>,BGSDecalManager::PendingSkinnedDecal,128,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCo   bstlocklessqueue.h:386
namespace f4m_140185520 {
class BGSDecalManager {
public:
    struct PendingSkinnedDecal {
        void* geometry;
        void* decal;
        unsigned char parameters[8];
        PendingSkinnedDecal() : geometry(0), decal(0) {}
    };
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0> PointerQueue;

template <>
// src: PC_PDB_2019 0x140185520
ObjQueueBase<PointerQueue, BGSDecalManager::PendingSkinnedDecal, 128, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 128; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&Free, &ObjectA[i]);
}
}
}   // namespace f4m_140185520

// @f4 0x140185700
// BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>   bstlocklessqueue.h:193
namespace f4m_140185710 {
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
}   // namespace f4m_140185710

// @f4 0x140185750
// SettingT<INIPrefSettingCollection>::SettingT<INIPrefSettingCollection>   setting.h:998
namespace f4m_140185760 {
extern "C" {
    extern void* DAT_142c556f0[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _140185760_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140185760_Coll* SettingT_pCollection;

struct _140185760_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _140185760_Setting(void* a2, uint32_t a3);
};

_140185760_Setting::_140185760_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c556f0)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_140185760

// @f4 0x1401857d0
// SettingT<INIPrefSettingCollection>::SettingT<INIPrefSettingCollection>   setting.h:1004
namespace f4m_1401857e0 {
extern "C" {
    extern void* DAT_142c556f0[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _1401857e0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _1401857e0_Coll* SettingT_pCollection;

struct _1401857e0_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _1401857e0_Setting(void* a2, uint32_t a3);
};

_1401857e0_Setting::_1401857e0_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c556f0)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_1401857e0

// @f4 0x140185850
// BSMultiBoundAABB::BSMultiBoundAABB   bsmultiboundaabb.h:53
namespace f4m_140185860 {
struct BoundsVTable;

struct Point3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) AlignedPoint3
{
    Point3 position;
};

struct __declspec(align(16)) MultiBoundShape
{
    const BoundsVTable* vtable;
    uint32_t referenceCount;
    uint64_t boundFlags;
    uint32_t updateCount;
};

struct MultiBoundBox : MultiBoundShape
{
    AlignedPoint3 center;
    AlignedPoint3 extent;
};

extern const BoundsVTable DAT_142c5b038;
void BSMultiBoundShape_ctor(MultiBoundShape* bounds);

MultiBoundBox* BSMultiBoundAABB_ctor(MultiBoundBox* box, const Point3& center, const Point3& extent)
{
    BSMultiBoundShape_ctor(box);
    box->vtable = &DAT_142c5b038;
    box->center.position = center;
    box->extent.position = extent;
    return box;
}
}   // namespace f4m_140185860

// @f4 0x1401858b0
// BSMultiBoundOBB::BSMultiBoundOBB   bsmultiboundobb.h:53
namespace f4m_1401858c0 {
// A 3x3 rotation stored as three 16-byte rows.  src: modding community
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

extern const void* DAT_142c5b038[];  // BSMultiBoundAABB vtable  src: RTTI
extern const void* DAT_142c5b1d8[];  // BSMultiBoundOBB vtable  src: RTTI

void BSMultiBoundShape_ctor(void* shape);

// An oriented bounding box for a multibound.  src: RTTI
struct BSMultiBoundOBB
{
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    NiPoint3 center;
    float unk2c;
    NiPoint3 size;
    float unk3c;
    NiMatrix3 rotation;

    BSMultiBoundOBB* BSMultiBoundOBB_ctor(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation);
};

// Builds the box: the shape base, then the axis-aligned part (center and size), then the rotation.
BSMultiBoundOBB* BSMultiBoundOBB::BSMultiBoundOBB_ctor(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation)
{
    BSMultiBoundShape_ctor(this);
    vtable = DAT_142c5b038;
    center.x = boxCenter.x;
    center.y = boxCenter.y;
    center.z = boxCenter.z;
    size.x = boxSize.x;
    size.y = boxSize.y;
    size.z = boxSize.z;
    vtable = DAT_142c5b1d8;
    _mm_store_ps(rotation.entry[0], _mm_load_ps(boxRotation.entry[0]));
    _mm_store_ps(rotation.entry[1], _mm_load_ps(boxRotation.entry[1]));
    _mm_store_ps(rotation.entry[2], _mm_load_ps(boxRotation.entry[2]));
    return this;
}
}   // namespace f4m_1401858c0

// @f4 0x140185940
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal   bgsdecalmanager.cpp:134
namespace f4m_140185950 {
struct Object;
struct BSTempEffectScreenSpaceDecal;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
    uint8_t pada0[0x2d];
    unsigned char mcd; // +0xcd
    uint8_t padce[0xe];
    float mdc; // +0xdc
};

struct BSTempEffectScreenSpaceDecal
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    Object4* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c5b508[];
extern void* BSShaderManager_St;
void BSTempEffect_ctor(void*, void*, float);
void ShadowSceneNode_AddDecal(void*, void*);

void* BSTempEffectScreenSpaceDecal_ctor(BSTempEffectScreenSpaceDecal* apThis, Object3* apDecal, Object* arDecalData)
{
    BSTempEffect_ctor(apThis, arDecalData->m98, arDecalData->mdc);
    apThis->m0 = DAT_142c5b508;
    apThis->m30 = arDecalData->mcd;
    (&apThis->m38)[0] = 0;
    ShadowSceneNode_AddDecal(BSShaderManager_St, apDecal);
    if ((void*)apThis->m38 != (void*)apDecal)
    {
        Object4* value5 = apThis->m38;
        if (apDecal != 0)
        {
            void* value4 = apThis->m38;
            _InterlockedIncrement((long*)&apDecal->m8);
            value5 = (Object4*)value4;
        }
        apThis->m38 = (Object4*)apDecal;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m8);
            if (count0 == 0)
            {
                value5->vf1();
            }
        }
    }
    return apThis;
}
}   // namespace f4m_140185950

// @f4 0x1401859e0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal   bgsdecalmanager.cpp:130
namespace f4m_1401859f0 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned char u30;
	char pad31[0x7];
	unsigned __int64 u38;
};
extern void* DAT_142c5b508[];
void BSTempEffect_ctor_2(Object* apThis);

Object* BSTempEffectScreenSpaceDecal_ctor_2(Object* apThis)
{
	BSTempEffect_ctor_2(apThis);
	apThis->pVtable = DAT_142c5b508;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1401859f0

// @f4 0x140185a10
// DECAL_CREATION_DATA::DECAL_CREATION_DATA   bgsdecalmanager.h:94
namespace f4m_140185a20 {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// One row of a rotation.  src: reasoned (four floats, as CommonLibF4's NiMatrix3 rows)
struct NiMatrixRow {
    NiMatrixRow& operator=(const NiMatrixRow& row)
    {
        Set(row.x, row.y, row.z, row.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};
// A rotation: three rows of four floats.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        for (int i = 0; i < 3; ++i)
            rows[i] = mat.rows[i];
        return *this;
    }
    NiMatrixRow rows[3];
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo)
class NiColor {
public:
    NiColor() : r(0), g(0), b(0) {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    float r;
    float g;
    float b;
};
// NiPoint3::ZERO and NiMatrix3::IDENTITY.  src: modding community (Gamebryo)
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;

// A handle to a reference.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct RefHandle {
    RefHandle() : iHandle(0) {}
    RefHandle& operator=(const RefHandle& other) { iHandle = other.iHandle; return *this; }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const RefHandle BSUntypedPointerHandle_hNull;
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
class NiAVObject;

class NiNode;
class BGSTextureSet;
class TESObjectCELL;
// What a new decal is placed on and how it looks.  src: PC_PDB_2019 (class name, field names and types; NiPoint3A
// written as NiPoint3 and its padding)
class DECAL_CREATION_DATA {
public:
    // src: PC_PDB_2019 (bound name)
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                 // +00
    NiPoint3 pOrigin;                      // +30
    float fOriginPad;
    NiPoint3 pDirection;                   // +40
    float fDirectionPad;
    NiPoint3 pSurfaceNormal;               // +50
    float fSurfaceNormalPad;
    RefHandle hObjRefr;                    // +60
    NiPointer<NiAVObject> spAVObj;         // +68
    NiNode* pClone;                        // +70
    BGSTextureSet* pTexSet;                // +78
    BGSTextureSet* pTexSet2;               // +80
    int iIndex;                            // +88
    float fDecalWidth;                     // +8C
    float fDecalHeight;                    // +90
    float fDecalDepth;                     // +94
    TESObjectCELL* pParentCell;            // +98
    float fParallaxOcclusionScale;         // +A0
    NiNode* pSkinnedDecalNode;             // +A8
    float fSpecular;                       // +B0
    float fDecalEpsilon;                   // +B4
    float fPlacementRadius;                // +B8
    NiColor fVertexColor;                  // +BC
    unsigned int iBodyParts;               // +C8
    unsigned char cSubTex;                 // +CC
    bool bPermanent;                       // +CD
    bool bParallaxOcclusionShadows;        // +CE
    bool bAlphaTesting;                    // +CF
    bool bAlphaBlending;                   // +D0
    bool bMultiplicativeBlending;          // +D1
    unsigned char ucParallaxOcclusionMaxPasses;   // +D2
    bool bModelSpace;                      // +D3
    bool bForceFade;                       // +D4
    bool bTwoSided;                        // +D5
    bool bPreprocessed;                    // +D6
    bool bManualSaveLoad;                  // +D7
    unsigned int uiSceneGraphIndex;        // +D8
    float fDecalLifetime;                  // +DC
    bool bDynamic;                         // +E0
    bool bUseGbufferNormal;                // +E1
};

// Builds empty decal data: no reference or object, the identity projection, white, and the default sizes.
// src: PC_PDB_2019 0x140185a20
DECAL_CREATION_DATA::DECAL_CREATION_DATA()
{
    pOrigin = NiPoint3_ZERO;
    pDirection = NiPoint3_ZERO;
    pSurfaceNormal = NiPoint3_ZERO;
    hObjRefr = BSUntypedPointerHandle_hNull;
    pClone = 0;
    pTexSet = 0;
    pTexSet2 = 0;
    iIndex = -1;
    fDecalWidth = 0;
    fDecalHeight = 0;
    fDecalDepth = 0;
    kProjection = NiMatrix3_IDENTITY;
    fVertexColor = NiColor(1.0f, 1.0f, 1.0f);
    cSubTex = 0;
    bPermanent = false;
    bParallaxOcclusionShadows = true;
    bAlphaTesting = true;
    pParentCell = 0;
    fParallaxOcclusionScale = 0;
    bMultiplicativeBlending = false;
    ucParallaxOcclusionMaxPasses = 0;
    bModelSpace = false;
    bForceFade = false;
    pSkinnedDecalNode = 0;
    bAlphaBlending = false;
    fSpecular = 4.0f;
    fDecalEpsilon = 15.0f;
    fPlacementRadius = 16.0f;
    bTwoSided = false;
    bPreprocessed = false;
    iBodyParts = 0;
    bManualSaveLoad = false;
    uiSceneGraphIndex = 0;
    fDecalLifetime = 30.0f;
    bDynamic = false;
    bUseGbufferNormal = true;
}
}   // namespace f4m_140185a20

// @f4 0x140185c00
// `anonymous namespace'::DoAddDecal::DoAddDecal   bgsdecalmanager.cpp:695
namespace f4m_140185c10 {
extern uint8_t DAT_1436d86a0;

uint64_t DoAddDecal_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0;
    const uint8_t value4 = DAT_1436d86a0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = (static_cast<uint8_t>(static_cast<uint32_t>(value4)) | static_cast<uint8_t>(arg3));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0xd8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(value6 > 0);
    return arg1;
}
}   // namespace f4m_140185c10

// @f4 0x140185c30
// ITempEffectFactory::ITempEffectFactory   bstempeffect.h:70
namespace f4m_140185c40 {
struct DispatchObject140185c40 { const void* dispatch; };
extern const char DAT_142c5afb8[];

DispatchObject140185c40* ITempEffectFactory_ctor(DispatchObject140185c40* self)
{
    self->dispatch = DAT_142c5afb8;
    return self;
}
}   // namespace f4m_140185c40

// @f4 0x140185c40
// NiColor::NiColor   nicolor.inl:18
namespace f4m_140185c50 {
// Three floats.
struct Point3_140185c50
{
	float m_x;  // 00
	float m_y;  // 04
	float m_z;  // 08
};

// Makes a point of the three coordinates (returned by value).
Point3_140185c50 NiColor_ctor(float a_x, float a_y, float a_z)
{
	Point3_140185c50 result;
	result.m_x = a_x;
	result.m_y = a_y;
	result.m_z = a_z;
	return result;
}
}   // namespace f4m_140185c50

// @f4 0x140185c60
// BGSDecalManager::PendingSkinnedDecal::PendingSkinnedDecal
namespace f4m_140185c70 {
// Copies a pair of counted references and a 32-bit value from a_source, adding a reference to each object.

class RefCounted
{
public:
	virtual void Unk00();

	long refCount;  // 08
};

struct CountedRef
{
	void Assign(const CountedRef& a_rhs)
	{
		ptr = a_rhs.ptr;
		RefCounted* object = a_rhs.ptr;
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
	}

	RefCounted* ptr;  // 00
};

struct RefPair
{
	RefPair* BGSDecalManager_PendingSkinnedDecal_ctor(const RefPair& a_source);

	CountedRef first;   // 00
	CountedRef second;  // 08
	uint32_t value;     // 10
};

RefPair* RefPair::BGSDecalManager_PendingSkinnedDecal_ctor(const RefPair& a_source)
{
	first.Assign(a_source.first);
	second.Assign(a_source.second);
	value = a_source.value;
	return this;
}
}   // namespace f4m_140185c70

// @f4 0x140185ca0
// BGSDecalManager::PendingSkinnedDecal::PendingSkinnedDecal
namespace f4m_140185cb0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BGSDecalManager_PendingSkinnedDecal_ctor_2(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_140185cb0

// @f4 0x140185cb0
// `anonymous namespace'::RemoveTempDecalNodeFunctor::RemoveTempDecalNodeFunctor   bgsdecalmanager.cpp:1509
namespace f4m_140185cc0 {
// Returns the object itself.
void* RemoveTempDecalNodeFunctor_ctor(void* self) { return self; }
}   // namespace f4m_140185cc0

// @f4 0x140185cc0
// DirectX::XMMATRIX::XMMATRIX   directxmath.h:365
namespace f4m_140185cd0 {
struct Matrix4x4
{
    __m128 rows[4];
};

Matrix4x4* DirectX_XMMATRIX_ctor(Matrix4x4* result, const __m128& source1, const __m128& source2, const __m128& source3, const __m128& source4)
{
    result->rows[0] = source1;
    result->rows[1] = source2;
    result->rows[2] = source3;
    result->rows[3] = source4;
    return result;
}
}   // namespace f4m_140185cd0

// @f4 0x140185cf0
// DirectX::XMMATRIX::XMMATRIX   directxmath.h:364
namespace f4m_140185d00 {
// Returns the object itself.
void* DirectX_XMMATRIX_ctor_2(void* self) { return self; }
}   // namespace f4m_140185d00

// @f4 0x140185d00
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::~BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140185d10 {
struct BGSDecalEmitter;  // BGSDecalEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDecalEmitterPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140185d10

// @f4 0x140185d40
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140185d50 {
struct RefBase_140185d50 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140185d50 { RefBase_140185d50* obj; };

struct ScrapArr_140185d50 {
    Elem_140185d50* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140185d50::BSTArray_dtor_2() {
    Elem_140185d50* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140185d50

// @f4 0x140185db0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140185dc0 {
struct RefBase_140185dc0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140185dc0 { RefBase_140185dc0* obj; };

struct ScrapArr_140185dc0 {
    Elem_140185dc0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140185dc0::BSTArray_dtor() {
    Elem_140185dc0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140185dc0

// @f4 0x140185ee0
// ConcreteTempEffectFactory<`anonymous namespace'::BSTempEffectScreenSpaceDecal,2>::~ConcreteTempEffectFactory<`anonymous namespace'::BSTempEffectScreenSpaceDecal,2>   bstempeffect.h:96
namespace f4m_140185ef0 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142c5b700[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5b700);
    ITempEffectFactory_UnregisterFactory(2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140185ef0

// @f4 0x140185fd0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>,BGSDecalManager::PendingSkinnedDecal,128,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdC
namespace f4m_140185fe0 {
struct RefObj_140185fe0 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

inline uint32_t DecRefCount_140185fe0(RefObj_140185fe0* object) {
    uint32_t count = _InterlockedDecrement(&object->refCount);
    if (count == 0) object->DeleteThis();
    return count;
}

struct Elem_140185fe0 {
    RefObj_140185fe0* a;
    RefObj_140185fe0* b;
    uint64_t pad;
};

struct Table_140185fe0 {
    Elem_140185fe0 elems[128];
    void BSTLocklessQueue_ObjQueueBase_dtor();
};

void Table_140185fe0::BSTLocklessQueue_ObjQueueBase_dtor() {
    Elem_140185fe0* p = elems + 128;
    for (int i = 127; i >= 0; --i) {
        --p;
        RefObj_140185fe0* o = p->b;
        if (o) DecRefCount_140185fe0(o);
        o = p->a;
        if (o) DecRefCount_140185fe0(o);
    }
}
}   // namespace f4m_140185fe0

// @f4 0x140186090
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::~BSTempEffectScreenSpaceDecal   bgsdecalmanager.cpp:140
namespace f4m_1401860a0 {
// A reference-counted object; the count sits after the vtable pointer.  src: reasoned name
class RefObject {
public:
    virtual void Destroy();     // vtable +0
    virtual void Release();     // vtable +8
    volatile long refCount;     // +0x08
};

// A screen-space decal effect.  src: reasoned name
struct ScreenSpaceDecal {
    void* vtable;           // +0x00
    char pad08[0x30];
    RefObject* payload;     // +0x38
};

// The decal vtable.  src: RTTI
extern "C" char DAT_142c5b508[];

// The decal manager.  src: reasoned name
extern "C" void* BSShaderManager_St;

extern "C" void ShadowSceneNode_RemoveDecal(void* manager, RefObject* payload);
extern "C" void BSTempEffect_dtor(void* self);

// Releases the decal's payload and then destroys the base object.
void BSTempEffectScreenSpaceDecal_dtor(ScreenSpaceDecal* self)
{
    RefObject* payload = self->payload;
    self->vtable = DAT_142c5b508;
    if (payload != NULL)
        ShadowSceneNode_RemoveDecal(BSShaderManager_St, payload);

    RefObject* current = self->payload;
    if (current != NULL) {
        long count = _InterlockedDecrement(&current->refCount);
        if (count == 0)
            current->Release();
    }

    BSTempEffect_dtor(self);
}
}   // namespace f4m_1401860a0

// @f4 0x140186110
// NiObject::~NiObject   niobject.h:164
namespace f4m_140186120 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiObject_dtor(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace f4m_140186120

// @f4 0x140186130
// BGSDecalManager::PendingSkinnedDecal::~PendingSkinnedDecal
namespace f4m_140186140 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// Two reference-counted pointers; BGSDecalManager_PendingSkinnedDecal_dtor releases both, the second first.
struct PointerPair_140186140
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void BGSDecalManager_PendingSkinnedDecal_dtor();
};

void PointerPair_140186140::BGSDecalManager_PendingSkinnedDecal_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140186140

// @f4 0x140186180
// BSDeferredDecal::BSDFDecal::operator new   shadowscenenode.h:83
namespace f4m_140186190 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSDeferredDecal_BSDFDecal_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140186190

// @f4 0x1401861d0
// BSMultiBoundAABB::operator delete   bsmultiboundaabb.h:49
namespace f4m_1401861e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSMultiBoundAABB_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1401861e0

// @f4 0x140186240
// NiPointer<BSDeferredDecal::BSDFDecal>::operator=   nismartpointer.h:155
namespace f4m_140186250 {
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
}   // namespace f4m_140186250

// @f4 0x140186280
// NiPointer<BSTempEffect>::operator=   nismartpointer.h:143
namespace f4m_140186290 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_2(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140186290

// @f4 0x1401862c0
// NiPointer<BSTempEffect>::operator=   nismartpointer.h:155
namespace f4m_1401862d0 {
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
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1401862d0

// @f4 0x140186300
// NiPointer<BSTempEffectParticle>::operator=   nismartpointer.h:155
namespace f4m_140186310 {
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
RefCell42a* NiPointer_op_assign_4(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140186310

// @f4 0x140186340
// NiPointer<BSTriShape>::operator=   nismartpointer.h:143
namespace f4m_140186350 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_5(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140186350

// @f4 0x140186380
// NiPointer<BSTriShape>::operator=   nismartpointer.h:155
namespace f4m_140186390 {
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
RefCell42a* NiPointer_op_assign_6(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140186390

// @f4 0x1401863d0
// NiPoint3A::operator=   nipoint3.h:232
namespace f4m_1401863e0 {
// Four floats held as one 16-byte vector.
struct Quad_1401863e0
{
	__m128 m_value;  // 00

	Quad_1401863e0* NiPoint3A_op_assign(const Quad_1401863e0& a_other);
};

// Copies the other vector and returns this.
Quad_1401863e0* Quad_1401863e0::NiPoint3A_op_assign(const Quad_1401863e0& a_other)
{
	m_value = a_other.m_value;
	return this;
}
}   // namespace f4m_1401863e0

// @f4 0x1401863e0
// BGSDecalManager::PendingSkinnedDecal::operator=
namespace f4m_1401863f0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject_1401863f0
{
public:
    virtual ~NiRefObject_1401863f0();
    virtual void DeleteThis();

    volatile long refCount;      // 0x08
};

struct Pointer_1401863f0
{
    NiRefObject_1401863f0* object;

    void Assign(NiRefObject_1401863f0* other)
    {
        NiRefObject_1401863f0* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }

    void AssignFrom(const Pointer_1401863f0& src)
    {
        NiRefObject_1401863f0* old = object;
        NiRefObject_1401863f0* other = src.object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
};

struct Pair_1401863f0
{
    Pointer_1401863f0 first;        // 0x00
    Pointer_1401863f0 second;       // 0x08
    uint32_t value;                 // 0x10

    Pair_1401863f0* BGSDecalManager_PendingSkinnedDecal_op_assign(const Pair_1401863f0* other);
};

//@@BODY
Pair_1401863f0* Pair_1401863f0::BGSDecalManager_PendingSkinnedDecal_op_assign(const Pair_1401863f0* other)
{
    first.Assign(other->first.object);
    second.AssignFrom(other->second);
    value = other->value;
    return this;
}
}   // namespace f4m_1401863f0

// @f4 0x140186620
// DirectX::XMMATRIX::operator*   directxmathmatrix.inl:3102
namespace f4m_140186630 {
void DirectX_XMMatrixMultiply(void*, void*);

void* DirectX_XMMATRIX_op_times(void* apArg1, void* apArg2)
{
    DirectX_XMMatrixMultiply(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_140186630

// @f4 0x140186680
// NiPoint3A::operator-   nipoint3.h:261
namespace f4m_140186690 {
// src: Havok hkVector4 (returned through memory)
struct hkVector4_140186690
{
    hkVector4_140186690 NiPoint3A_op_minus() const; // negated copy
    __m128 quad;
};

hkVector4_140186690 hkVector4_140186690::NiPoint3A_op_minus() const
{
    hkVector4_140186690 result;
    result.quad = _mm_sub_ps(_mm_setzero_ps(), quad);
    return result;
}
}   // namespace f4m_140186690

// @f4 0x140186690
// BSContainer::ArrayElementDeleter<BGSDecalEmitter>::operator()   bstarrayalg.h:114
namespace f4m_1401866a0 {
class RefCounted_1401866a0
{
public:
    virtual void v0();
    virtual void Destroy() throw();
    volatile long count;        // 0x08
};

struct RefPtr_1401866a0
{
    RefCounted_1401866a0* value;

    void Reset() throw()
    {
        RefCounted_1401866a0* old = value;
        if (old)
        {
            value = 0;
            if (_InterlockedDecrement(&old->count) == 0)
                old->Destroy();
        }
    }
    ~RefPtr_1401866a0() throw()
    {
        RefCounted_1401866a0* old = value;
        if (old && _InterlockedDecrement(&old->count) == 0)
            old->Destroy();
    }
};

struct Entry_1401866a0
{
    char pad00[0x10];
    RefPtr_1401866a0 ref;       // 0x10
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Owner_1401866a0
{
    int BSContainer_ArrayElementDeleter_op_call(Entry_1401866a0* entry);
};

int Owner_1401866a0::BSContainer_ArrayElementDeleter_op_call(Entry_1401866a0* entry)
{
    if (entry)
    {
        entry->ref.Reset();
        entry->~Entry_1401866a0();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(entry, false);
    }
    return 1;
}
}   // namespace f4m_1401866a0

// @f4 0x140186720
// `anonymous namespace'::DoAddDecal::operator()   bgsdecalmanager.cpp:698
namespace f4m_140186730 {
// 0x140186730

class BSFixedString {
public:
    const char* data;
    const char* QString() const;
};

class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject();
};

class IntrusiveObjectPtr {
public:
    IntrusiveSharedObject* ptr;
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* rhs);
};

class DECAL_CREATION_DATA {
public:
    char pad00[0x68];
    IntrusiveObjectPtr target;
    char pad70[0x68];
    unsigned int targetIndex;
};

class BGSDecalManager {
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& data);
};

struct NiRTTI {};
extern NiRTTI BGSDecalNode_ms_RTTI;
extern NiRTTI BSFaceGenNiNode_ms_RTTI;
extern bool DAT_1436d86b8;
extern unsigned int DAT_1436d85e0;
extern BGSDecalManager* DAT_1458d4660;

struct ShaderProp {
    char pad00[0x30];
    uint64_t flags;
};

struct AlphaProp {
    char pad00[0x28];
    uint16_t flags;
    bool GetAlphaTesting() const { return ((flags >> 9) & 1) != 0; }
    bool GetAlphaBlending() const { return (flags & 1) != 0; }
};

class NiAVObject : public IntrusiveSharedObject {
public:
    virtual void v08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    char pad08[8];
    BSFixedString name;
    char pad18[0xF0];
    uint64_t flags;
    char pad110[0x20];
    AlphaProp* alphaProp;
    ShaderProp* shaderProp;
    void* skinInstance;

    bool GetAppCulled() const { return (flags & 1) != 0; }
    bool GetFlag10() const { return ((flags >> 10) & 1) != 0; }
};

struct DecalVisitor {
    DECAL_CREATION_DATA* data;
    unsigned int decalCount;
    unsigned int geomCount;
    bool ignoreLimit;
    bool matchIndex;
};

extern "C" unsigned int DoAddDecal_op_call(DecalVisitor* self, NiAVObject* obj) {
    unsigned int result = 0;
    if (obj->GetAppCulled() || obj->GetFlag10() ||
        obj->GetRTTI() == &BGSDecalNode_ms_RTTI || obj->GetRTTI() == &BSFaceGenNiNode_ms_RTTI) {
        result = 2;
    } else if (obj->IsTriShape() && !obj->IsDynamicTriShape() &&
               std::strncmp(obj->name.QString(), "MeatCuff_", 9) != 0 &&
               std::strncmp(obj->name.QString(), "Stump_", 6) != 0) {
        ++self->geomCount;
        if (self->matchIndex && self->geomCount != self->data->targetIndex) {
            return 0;
        }
        ShaderProp* shader = obj->shaderProp;
        AlphaProp* alpha = obj->alphaProp;
        if (!shader || !(((shader->flags & 0xFFFFFFFFULL) & 0x4000000ULL) > 0)) {
            if (alpha && (alpha->GetAlphaTesting() || alpha->GetAlphaBlending()) && !DAT_1436d86b8) {
                return 0;
            }
            self->data->target = obj;
            if (obj->skinInstance) {
                if (self->decalCount < DAT_1436d85e0 || self->ignoreLimit) {
                    DAT_1458d4660->InitializeSkinnedDecal(*self->data);
                    ++self->decalCount;
                } else {
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140186730

// @f4 0x1401868c0
// `anonymous namespace'::RemoveTempDecalNodeFunctor::operator()   bgsdecalmanager.cpp:1512
namespace f4m_1401868d0 {
struct NiNodeVTable_1401868d0 {
    char pad[0x1e8];
    void (*DetachChild_2)(void* aParent, void* aChild);
};

struct NiNode_1401868d0 {
    NiNodeVTable_1401868d0* vtable;
};

struct FadeNodeVTable_1401868d0 {
    char pad[8];
    void (*DeleteThis)(void* aNode);
};

struct BSFadeNode_1401868d0 {
    FadeNodeVTable_1401868d0* vtable;        // 0x00
    long m_uiRefCount;                      // 0x08
    char pad0[0x108 - 0x0C];                // 0x0C
    unsigned __int64 m_uFlags;              // 0x108
};

struct BGSDecalNode_1401868d0 {
    void* vtable;                           // 0x00
    char pad0[0x28 - 0x08];                 // 0x08
    NiNode_1401868d0* m_pkParent;           // 0x28
    char pad1[0x150 - 0x30];                // 0x30
    int m_iDecalSize;                       // 0x150
};

struct NiPointerDecalNode_1401868d0 {
    BGSDecalNode_1401868d0* m_pObject;      // 0x00
};

extern "C" {
    void BGSDecalNode_RemoveTempDecals(void* aObject, void* aSecond);
    void* BSFadeNode_FindParentFadeNode(void* aObject);
    void BSFadeNode_UpdateGeomArray(void* aFadeNode, unsigned int aFlags);
}

// RemoveTempDecalNodeFunctor_op_call  // src: PC_PDB_2019 0x1401868d0
// Removes temporary decals from a node and detaches it from its parent.
int RemoveTempDecalNodeFunctor_op_call(void* aThis, const NiPointerDecalNode_1401868d0& arNodePtr, bool& arbShouldDelete)
{
    BGSDecalNode_1401868d0* m_pObject = arNodePtr.m_pObject;
    if (m_pObject == nullptr)
        return 1;
    if (m_pObject->m_pkParent != nullptr) {
        BGSDecalNode_RemoveTempDecals(m_pObject, nullptr);
        if (arNodePtr.m_pObject->m_iDecalSize != 0)
            return 1;
        BSFadeNode_1401868d0* parentFadeNode = (BSFadeNode_1401868d0*)BSFadeNode_FindParentFadeNode(arNodePtr.m_pObject);
        if (parentFadeNode != nullptr)
            _InterlockedIncrement(&parentFadeNode->m_uiRefCount);
        NiNode_1401868d0* parent = arNodePtr.m_pObject->m_pkParent;
        parent->vtable->DetachChild_2(parent, arNodePtr.m_pObject);
        if (parentFadeNode != nullptr) {
            parentFadeNode->m_uFlags &= ~0x40000000ULL;
            BSFadeNode_UpdateGeomArray(parentFadeNode, 0xFFFFFFFFu);
        }
        arbShouldDelete = true;
        unsigned int newRefCount = 0;
        if (parentFadeNode != nullptr && (newRefCount = _InterlockedDecrement(&parentFadeNode->m_uiRefCount)) == 0) {
            parentFadeNode->vtable->DeleteThis(parentFadeNode);
            return 1;
        }
        return 1;
    }
    arbShouldDelete = true;
    return 1;
}
}   // namespace f4m_1401868d0

// @f4 0x140186980
// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>::`scalar deleting destructor'
namespace f4m_140186990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c5afd0[];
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
    self[0x2080 / 8] = nullptr;
    self[0] = DAT_142c5afd0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140186990

// @f4 0x1401869e0
// BSTMessageQueue<BGSDecalManager::PendingSkinnedDecal>::`scalar deleting destructor'
namespace f4m_1401869f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5afd0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5afd0;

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
}   // namespace f4m_1401869f0

// @f4 0x140186a30
// ConcreteTempEffectFactory<`anonymous namespace'::BSTempEffectScreenSpaceDecal,2>::`scalar deleting destructor'
namespace f4m_140186a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142c5b700[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c5b700;
    ITempEffectFactory_UnregisterFactory(2, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_140186a40

// @f4 0x140186aa0
// NiPointer<BGSDecalNode>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140186ab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140186ab0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b10
// NiPointer<BSTempEffect>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140186b20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor_2(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140186b20
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b80
// BGSDecalEmitter::`scalar deleting destructor'
namespace f4m_140186b90 {
extern char DAT_1438cc980[];
extern int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

class BSTempEffectParticle
{
public:
    virtual void DeleteThis0() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

class NiPointer
{
public:
    BSTempEffectParticle* ptr;
};

class BGSDecalEmitter
{
public:
    int iDecalsToEmit;
    bool bFinished;
    void* pDecalImpactData;
    NiPointer spParticleData;
};

// src: PC_PDB_2019 0x140186b90
void* BGSDecalEmitter_scalar_deleting_destructor(BGSDecalEmitter* obj, unsigned int flags)
{
    BSTempEffectParticle* particle = obj->spParticleData.ptr;
    if (particle) {
        obj->spParticleData.ptr = nullptr;
        long count0 = _InterlockedDecrement(&particle->refCount);
        if (count0 == 0)
            particle->DeleteThis();
    }

    particle = obj->spParticleData.ptr;
    if (particle) {
        if (_InterlockedDecrement(&particle->refCount) == 0)
            particle->DeleteThis();
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_140186b90

// @f4 0x140186c10
// BSMultiBoundAABB::`scalar deleting destructor'
namespace f4m_140186c20 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSMultiBoundAABB_scalar_deleting_destructor(void* self, uint8_t flags)
{
    *(void**)self = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_140186c20

// @f4 0x140186c70
// BSMultiBoundOBB::`scalar deleting destructor'
namespace f4m_140186c80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

NiRefObject* BSMultiBoundOBB_scalar_deleting_destructor(NiRefObject* object, unsigned int flags)
{
    object->NiRefObject::~NiRefObject();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_140186c80

// @f4 0x140186cd0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::`scalar deleting destructor'
namespace f4m_140186ce0 {
extern "C" {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* BSShaderManager_St;
extern const void* const DAT_142c5b508[];
}

struct RefCountedHandle_140186ce0
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                            
};

struct Object_140186ce0
{
    const void* const* vtable;                
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint64_t unk18;                           
    uint64_t unk20;                           
    uint64_t unk28;                           
    uint64_t unk30;                           
    RefCountedHandle_140186ce0* effect;       
};

void ShadowSceneNode_RemoveDecal(void* manager, RefCountedHandle_140186ce0* effect);
void BSTempEffect_dtor(Object_140186ce0* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

void* BSTempEffectScreenSpaceDecal_scalar_deleting_destructor(Object_140186ce0* object, uint32_t flags)
{
    RefCountedHandle_140186ce0* effect = object->effect;

    object->vtable = DAT_142c5b508;

    if (effect)
        ShadowSceneNode_RemoveDecal(BSShaderManager_St, effect);

    RefCountedHandle_140186ce0* handle = object->effect;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk08();

    BSTempEffect_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140186ce0

// @f4 0x140186d60
// ITempEffectFactory::`scalar deleting destructor'
namespace f4m_140186d70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5afb8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ITempEffectFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5afb8;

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
}   // namespace f4m_140186d70

// @f4 0x140186db0
// BGSDecalManager::PendingSkinnedDecal::`scalar deleting destructor'
namespace f4m_140186dc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_PendingSkinnedDecal_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140186dc0

// @f4 0x140186ea0
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140186eb0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140186eb0

// @f4 0x140186f00
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140186f10 {
// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DecalArrayAllocatorFunctor {
    const void* vftable;
    void* owner;
};

struct BGSDecalNode { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// NiPointer<BGSDecalNode> keeps its object pointer in the first field. // src: PDB 1.10.155
struct NiPointerDecalNode {
    BGSDecalNode* object;
};

// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DecalNodeArray {
    NiPointerDecalNode* buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

extern const unsigned char DAT_142c4a948[]; // allocator functor vftable

unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize); // src: PDB 1.10.155

unsigned int BSTArray_Add_3(DecalNodeArray* array, NiPointerDecalNode* value) // src: PDB 1.10.155
{
    DecalArrayAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 8u);
    goto checkSlot;
checkSlot:
    if (NiPointerDecalNode* elem = &array->buffer[index]) {
        elem->object = value->object;
        BGSDecalNode* object = value->object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        elem->object = object;
    }
    return index;
}
}   // namespace f4m_140186f10

// @f4 0x140186f70
// BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>::Add   bstlocklessqueue.h:218
namespace f4m_140186f80 {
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
void PushPointer_140186f80(LockFreePointerRing* ring, void* item)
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
}   // namespace f4m_140186f80

// @f4 0x140187020
// BGSDecalGroup::AddDecalID   bgsdecalmanager.h:500
namespace f4m_140187030 {
extern "C" void* DAT_142c4a948;
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

struct BSTArray_140187030 {
    uint8_t unk00[8];
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern "C" void BGSDecalGroup_AddDecalID(BSTArray_140187030* self, uint32_t value)
{
    uint32_t capacity = self->capacity;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t index;
    {
        struct {
            void* vtable;
            void* allocator;
        } functor;
        functor.vtable = &DAT_142c4a948;
        functor.allocator = base;
        index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(base + 0x10), reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 4);
    }
    if (index != 0xFFFFFFFFU) {
        uint32_t* items = *reinterpret_cast<uint32_t**>(base);
        uint32_t* slot = items + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
}
}   // namespace f4m_140187030

// @f4 0x140187080
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140187090 {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDecalEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDecalEmitter*));
}
}   // namespace f4m_140187090

// @f4 0x1401870c0
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401870d0 {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBGSDecalNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace f4m_1401870d0

// @f4 0x140187100
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140187110 {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTempEffectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace f4m_140187110

// @f4 0x140187150
// BSTempEffect::Attach   bstempeffect.h:130
namespace f4m_140187160 {
// Does nothing (an empty override or callback).
void BSTempEffect_Attach()
{
}
}   // namespace f4m_140187160

// @f4 0x140187160
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140187170 {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDecalEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140187170

// @f4 0x140187190
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401871a0 {
struct RefBase_1401871a0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1401871a0 {
    RefBase_1401871a0* obj;
};
struct Elem16_1401871a0 {
    RefBase_1401871a0* obj;
    uint64_t unk08;
};

struct ScrapArr_1401871a0 {
    Elem8_1401871a0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1401871a0::BSTArray_Clear(bool freeMem) {
    Elem8_1401871a0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401871a0

// @f4 0x140187210
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140187220 {
struct RefBase_140187220 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140187220 {
    RefBase_140187220* obj;
};
struct Elem16_140187220 {
    RefBase_140187220* obj;
    uint64_t unk08;
};

struct ScrapArr_140187220 {
    Elem8_140187220* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140187220::BSTArray_Clear_2(bool freeMem) {
    Elem8_140187220* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140187220

// @f4 0x140187290
// BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>::Clear   bstlocklessqueue.h:202
namespace f4m_1401872a0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_1401872a0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1401872a0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t         table[0x100];  // 000
    Bucket_1401872a0 buckets[4];    // 800
};

void Object_1401872a0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1401872a0

// @f4 0x140187300
// ConcreteTempEffectFactory<`anonymous namespace'::BSTempEffectScreenSpaceDecal,2>::Create   bstempeffect.h:104
namespace f4m_140187310 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, bool aligned, uint32_t extra);
extern "C" void BSTempEffect_ctor_2(void* object);

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// The screen space decal vtable.
// src: RTTI (?7BSTempEffectScreenSpaceDecal)
extern "C" void* DAT_142c5b508[];

// The object this factory builds.
// src: reasoned name
struct ScreenSpaceDecal {
    void* vtable;       // +0x00
    char pad8[0x28];
    uint8_t flag30;     // +0x30
    char pad31[7];
    void* value38;      // +0x38
};

// Allocates and initialises a screen space decal.
// src: reasoned name
ScreenSpaceDecal* CreateScreenSpaceDecal()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    ScreenSpaceDecal* decal =
        static_cast<ScreenSpaceDecal*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(ScreenSpaceDecal), false, 0));
    if (decal != NULL) {
        BSTempEffect_ctor_2(decal);
        decal->flag30 = 0;
        decal->vtable = DAT_142c5b508;
        decal->value38 = NULL;
        return decal;
    }
    return NULL;
}
}   // namespace f4m_140187310

// @f4 0x140187380
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140187390 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140187390

// @f4 0x1401873d0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401873e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1401873e0

// @f4 0x140187420
// BSTempEffect::Detach   bstempeffect.h:131
namespace f4m_140187430 {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::Detach, slot 0x2A.
extern "C" void BSTempEffect_Detach(BSTempEffect*)
{
}
}   // namespace f4m_140187430

// @f4 0x140187430
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>,BGSDecalManager::PendingSkinnedDecal,128,0>::FreeObject   bstlocklessqueue.h:352
namespace f4m_140187440 {
struct Object;

struct Object
{
    uint8_t pad0[0x1600];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m8);
}
}   // namespace f4m_140187440

// @f4 0x140187440
// BSTempEffect::GetAge   bstempeffect.h:150
namespace f4m_140187450 {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x20.
struct FloatValueAt20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    float value20;
};

// Returns the float at offset 0x20.
float BSTempEffect_GetAge(FloatValueAt20* self)
{
    return self->value20;
}
}   // namespace f4m_140187450

// @f4 0x140187450
// BGSImpactData::GetAlphaBlending   bgsimpactdata.h:176
namespace f4m_140187460 {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool BGSImpactData_GetAlphaBlending(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140187460

// @f4 0x140187460
// DecalData::GetAlphaBlending   decaldata.h:112
namespace f4m_140187470 {
struct Flags
{
	char pad00[0x1d];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool DecalData_GetAlphaBlending(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140187470

// @f4 0x140187470
// NiAlphaProperty::GetAlphaBlending   nialphaproperty.inl:35
namespace f4m_140187480 {
struct Object_140187480
{
    bool NiAlphaProperty_GetAlphaBlending() const;

    uint8_t unk00[0x28];
    uint16_t flags; // 0x28
};

// Whether flag bit 0 is set.
bool Object_140187480::NiAlphaProperty_GetAlphaBlending() const
{
    return (flags & 1) != 0;
}
}   // namespace f4m_140187480

// @f4 0x140187480
// BGSImpactData::GetAlphaTesting   bgsimpactdata.h:184
namespace f4m_140187490 {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool BGSImpactData_GetAlphaTesting(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140187490

// @f4 0x140187490
// DecalData::GetAlphaTesting   decaldata.h:116
namespace f4m_1401874a0 {
struct Flags
{
	char pad00[0x1d];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool DecalData_GetAlphaTesting(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1401874a0

// @f4 0x1401874a0
// NiAlphaProperty::GetAlphaTesting   nialphaproperty.inl:72
namespace f4m_1401874b0 {
// An object with packed flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    uint32_t NiAlphaProperty_GetAlphaTesting() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::NiAlphaProperty_GetAlphaTesting() const
{
    return (bits >> 9) & 1;
}
}   // namespace f4m_1401874b0

// @f4 0x1401874b0
// NiAVObject::GetAppCulled   niavobject.inl:28
namespace f4m_1401874c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt108By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[66]) & 0x1;
}
}   // namespace f4m_1401874c0

// @f4 0x1401874c0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1401874d0 {
struct Object_1401874d0
{
    uint32_t* BSTArray_GetAt(uint32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_1401874d0::BSTArray_GetAt(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1401874d0

// @f4 0x1401874d0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1401874e0 {
// BSTArray_GetAt_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1401874e0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt_2(uint32_t a_index);
};

uint64_t* Object_1401874e0::BSTArray_GetAt_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1401874e0

// @f4 0x1401874e0
// NiTFlags<unsigned short,NiProperty>::GetBit   niflags.h:48
namespace f4m_1401874f0 {
bool NiTFlags_GetBit(const unsigned short* flags, unsigned short mask)
{
    return (*flags & mask) != 0;
}
}   // namespace f4m_1401874f0

// @f4 0x1401874f0
// NiAlphaProperty::GetBit   nialphaproperty.h:41
namespace f4m_140187500 {
// src: REASONED tests whether any selected bits of the field are set.
bool WordAt28HasMaskBits(const uint16_t* fields, uint16_t mask) {
    return (fields[20] & mask) != 0;
}
}   // namespace f4m_140187500

// @f4 0x140187500
// BSTempEffect::GetCell   bstempeffect.h:154
namespace f4m_140187510 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSTempEffect_GetCell(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140187510

// @f4 0x140187510
// BSTempEffect::GetClearWhenCellIsUnloaded   bstempeffect.h:143
namespace f4m_140187520 {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::GetClearWhenCellIsUnloaded, slot 0x2E.
extern "C" bool BSTempEffect_GetClearWhenCellIsUnloaded(const BSTempEffect*)
{
    return true;
}
}   // namespace f4m_140187520

// @f4 0x140187520
// NiMatrix3::GetCol   nimatrix3.h:246
namespace f4m_140187530 {
// src: Havok hkVector4
struct hkVector4_140187530
{
    __m128 quad;
};

// Reasoned: an array of vectors; copies vector i out.
struct FUN_140187530_Vectors
{
    void NiMatrix3_GetCol(uint32_t index, hkVector4_140187530& out) const;

    hkVector4_140187530 items[1];
};

void FUN_140187530_Vectors::NiMatrix3_GetCol(uint32_t index, hkVector4_140187530& out) const
{
    out.quad = items[index].quad;
}
}   // namespace f4m_140187530

// @f4 0x140187530
// BGSImpactData::GetDecalAngleThreshold   bgsimpactdata.h:164
namespace f4m_140187540 {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x58.
struct FloatValueAt58 {
    uint64_t unk00;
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
    float value58;
};

// Returns the float at offset 0x58.
float BGSImpactData_GetDecalAngleThreshold(FloatValueAt58* self)
{
    return self->value58;
}
}   // namespace f4m_140187540

// @f4 0x140187540
// BGSImpactData::GetDecalColor   bgsimpactdata.h:207
namespace f4m_140187550 {
struct Obj {
    char m_pad[0xb8];
    int m_value;
};

int BGSImpactData_GetDecalColor(Obj* self) { return self->m_value; }
}   // namespace f4m_140187550

// @f4 0x140187550
// DecalData::GetDecalColor   decaldata.h:136
namespace f4m_140187560 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140187560 {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int DecalData_GetDecalColor(Owner_140187560* p) { return p->value; }
}   // namespace f4m_140187560

// @f4 0x140187560
// BGSImpactData::GetDecalMaxWidth   bgsimpactdata.h:144
namespace f4m_140187570 {
float BGSImpactData_GetDecalMaxWidth(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_140187570

// @f4 0x140187570
// DecalData::GetDecalMaxWidth   decaldata.h:88
namespace f4m_140187580 {
// The object this getter reads: a float at +0x04.
struct FloatValueAt04
{
    uint32_t unk00; // 00
    float value;    // 04
};

float DecalData_GetDecalMaxWidth(FloatValueAt04* object)
{
    return object->value;
}
}   // namespace f4m_140187580

// @f4 0x140187580
// BGSImpactData::GetDecalMinWidth   bgsimpactdata.h:140
namespace f4m_140187590 {
struct Obj {
    char m_pad_0x0[0x98];
    float m_value;
};

float BGSImpactData_GetDecalMinWidth(Obj* self) { return self->m_value; }
}   // namespace f4m_140187590

// @f4 0x140187590
// DecalData::GetDecalMinWidth   decaldata.h:84
namespace f4m_1401875a0 {
struct UnkObject {
    float unk00;
};

float DecalData_GetDecalMinWidth(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1401875a0

// @f4 0x1401875a0
// BGSImpactData::GetDecalParallaxPasses   bgsimpactdata.h:192
namespace f4m_1401875b0 {
// movzx eax, byte ptr [rcx + 0xb4]. // src: reasoned name

unsigned char BGSImpactData_GetDecalParallaxPasses(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb4);
}
}   // namespace f4m_1401875b0

// @f4 0x1401875b0
// DecalData::GetDecalParallaxPasses   decaldata.h:132
namespace f4m_1401875c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

unsigned int DecalData_GetDecalParallaxPasses(UnkObject* self) {
    return self->unk1C;
}
}   // namespace f4m_1401875c0

// @f4 0x1401875c0
// BGSImpactData::GetDecalParallaxScale   bgsimpactdata.h:188
namespace f4m_1401875d0 {
struct GetterSelf1401875d0 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    long long unkA0, unkA8;
    float value; // 0xB0
};

// src: reasoned â€” reads the float member at +0xB0.
float BGSImpactData_GetDecalParallaxScale(GetterSelf1401875d0* self)
{
    return self->value;
}
}   // namespace f4m_1401875d0

// @f4 0x1401875d0
// DecalData::GetDecalParallaxScale   decaldata.h:128
namespace f4m_1401875e0 {
// Returns the float stored at offset 0x18 of the object.
float DecalData_GetDecalParallaxScale(float* self)
{
    return self[6];
}
}   // namespace f4m_1401875e0

// @f4 0x1401875e0
// BGSImpactData::GetDecalShininess   bgsimpactdata.h:160
namespace f4m_1401875f0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float BGSImpactData_GetDecalShininess(Obj* self) { return self->m_value; }
}   // namespace f4m_1401875f0

// @f4 0x1401875f0
// DecalData::GetDecalShininess   decaldata.h:104
namespace f4m_140187600 {
// Returns the float stored at offset 0x14 of the object.
float DecalData_GetDecalShininess(float* self)
{
    return self[5];
}
}   // namespace f4m_140187600

// @f4 0x140187600
// BGSImpactData::GetDecalTextureSet   bgsimpactdata.h:217
namespace f4m_140187610 {
struct UnkObject {
    uint64_t unk00;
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
    uint64_t unk60;
    void* unk68;
};

void* BGSImpactData_GetDecalTextureSet(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_140187610

// @f4 0x140187610
// DecalData::GetDoNotSubdivide   decaldata.h:120
namespace f4m_140187620 {
struct Flags
{
	char pad00[0x1d];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool DecalData_GetDoNotSubdivide(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140187620

// @f4 0x140187620
// BGSDecalEmitter::GetFinished   bgsdecalmanager.h:472
namespace f4m_140187630 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int BGSDecalEmitter_GetFinished(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_140187630

// @f4 0x140187630
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >::GetHandle   bspointerhandlesmartpointer.h:88
namespace f4m_140187640 {
uint64_t BSPointerHandleManagerInterface_CreateHandle(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

uint64_t BSPointerHandleSmartPointer_GetHandle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x28);
        if (!((value2 & 0x3ff) != 0)) {
            const uint32_t value3 = BSUntypedPointerHandle_hNull;
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            return arg2;
        }
        const uint64_t callResult1 = BSPointerHandleManagerInterface_CreateHandle(arg2, value1);
        return arg2;
    }
    const uint64_t callResult1 = BSPointerHandleManagerInterface_CreateHandle(arg2, value1);
    return arg2;
}
}   // namespace f4m_140187640

// @f4 0x1401876c0
// BSTempEffect::GetManagerHandlesSaveLoad   bstempeffect.h:139
namespace f4m_1401876d0 {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::GetManagerHandlesSaveLoad, slot 0x2D.
extern "C" bool BSTempEffect_GetManagerHandlesSaveLoad(const BSTempEffect*)
{
    return true;
}
}   // namespace f4m_1401876d0

// @f4 0x1401876d0
// BGSImpactData::GetMultiplicativeBlending   bgsimpactdata.h:180
namespace f4m_1401876e0 {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool BGSImpactData_GetMultiplicativeBlending(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1401876e0

// @f4 0x1401876e0
// NiAVObject::GetNoDecals   niavobject.inl:97
namespace f4m_1401876f0 {
// Stand-in for the object whose flags word is examined (src: offset 0x108 field, bit 10).
struct FlagHolder {
    char pad[0x108];
    uint64_t flags;
};

bool NiAVObject_GetNoDecals(FlagHolder* holder) {
    return ((holder->flags >> 10) & 1) != 0;
}
}   // namespace f4m_1401876f0

// @f4 0x1401876f0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::GetOrigin   bgsdecalmanager.cpp:177
namespace f4m_140187700 {
// BSTempEffectScreenSpaceDecal_GetOrigin: returns the address of the part at +0xA0 of the object held at +0x38.
// src: reasoned (name unknown)
struct Part_140187700 {
    uint64_t unk00;  // 00
};

struct Inner_140187700 {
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
    Part_140187700 part;  // A0
};

struct Object_140187700 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_140187700* inner;  // 38

    Part_140187700* BSTempEffectScreenSpaceDecal_GetOrigin();
};

Part_140187700* Object_140187700::BSTempEffectScreenSpaceDecal_GetOrigin()
{
    return &inner->part;
}
}   // namespace f4m_140187700

// @f4 0x140187700
// BSTempEffectParticle::GetParticleObject   bstempeffectparticle.h:78
namespace f4m_140187710 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSTempEffectParticle_GetParticleObject(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140187710

// @f4 0x140187710
// BGSImpactData::GetPlacementRadius   bgsimpactdata.h:168
namespace f4m_140187720 {
// Returns the float stored at offset 0x5c of the object.
float BGSImpactData_GetPlacementRadius(float* self)
{
    return self[23];
}
}   // namespace f4m_140187720

// @f4 0x140187720
// BSMultiBoundAABB::GetRTTI   bsmultiboundaabb.h:42
namespace f4m_140187730 {
struct NiRTTI;
extern const NiRTTI BSMultiBoundAABB_ms_RTTI;

class BSMultiBoundAABB {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundAABB::GetRTTI() const
{
    return &BSMultiBoundAABB_ms_RTTI;
}
}   // namespace f4m_140187730

// @f4 0x140187730
// BSMultiBoundOBB::GetRTTI   bsmultiboundobb.h:44
namespace f4m_140187740 {
struct NiRTTI;
extern const NiRTTI BSMultiBoundOBB_ms_RTTI;

class BSMultiBoundOBB {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundOBB::GetRTTI() const
{
    return &BSMultiBoundOBB_ms_RTTI;
}
}   // namespace f4m_140187740

// @f4 0x140187740
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::GetRTTI   bgsdecalmanager.cpp:127
namespace f4m_140187750 {
extern void* DAT_1458d45f0;

// Returns the address of the global slot DAT_1458d45f0.
void** BSTempEffectScreenSpaceDecal_GetRTTI()
{
    return &DAT_1458d45f0;
}
}   // namespace f4m_140187750

// @f4 0x140187750
// BGSImpactData::GetSecondaryDecalTextureSet   bgsimpactdata.h:221
namespace f4m_140187760 {
struct UnkObject {
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* BGSImpactData_GetSecondaryDecalTextureSet(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_140187760

// @f4 0x140187760
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::GetType   bgsdecalmanager.cpp:169
namespace f4m_140187770 {
class BSTempEffect;
enum class TEMP_EFFECT_TYPE : int;

// src: RTTI and CommonLibF4, BSTempEffectScreenSpaceDecal::GetType, slot 0x2F.
extern "C" TEMP_EFFECT_TYPE BSTempEffectScreenSpaceDecal_GetType(const BSTempEffect*)
{
    return static_cast<TEMP_EFFECT_TYPE>(2);  // kDecal
}
}   // namespace f4m_140187770

// @f4 0x140187770
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::GetWidth   bgsdecalmanager.cpp:178
namespace f4m_140187780 {
struct Inner_140187780
{
    uint8_t unk00[0xB0];
    float value; // 0xB0
};

struct Object_140187780
{
    float BSTempEffectScreenSpaceDecal_GetWidth() const;

    uint8_t unk00[0x38];
    Inner_140187780* inner; // 0x38
};

// Returns the inner object's value.
float Object_140187780::BSTempEffectScreenSpaceDecal_GetWidth() const
{
    return inner->value;
}
}   // namespace f4m_140187780

// @f4 0x140187780
// NiAVObject::GetWorldBound   niavobject.inl:370
namespace f4m_140187790 {
struct Obj { char m_pad[1]; };
Obj* NiAVObject_GetWorldBound(Obj* self) { return (Obj*)((char*)self + 0xb0); }
}   // namespace f4m_140187790

// @f4 0x140187790
// HK2NI   bhkconvert.h:94
namespace f4m_1401877a0 {
// A vector scale applied to a four-float value.  src: reasoned name
extern "C" __m128 vHk2BSScaleSC_f;

extern "C" __m128 HK2NI_f(const __m128* value)
{
    return _mm_mul_ps(*value, vHk2BSScaleSC_f);
}
}   // namespace f4m_1401877a0

// @f4 0x1401877a0
// HK2NI   bhkconvert.h:134
namespace f4m_1401877b0 {
// src: Havok hkVector4 (returned through memory)
struct hkVector4_1401877b0
{
    __m128 quad;
};

extern const __m128 vHk2BSScaleSC_f; // a global scale vector

// Reasoned: a vector scaled by the global scale.
hkVector4_1401877b0 HK2NI_2(const hkVector4_1401877b0& v)
{
    hkVector4_1401877b0 result;
    result.quad = _mm_mul_ps(v.quad, vHk2BSScaleSC_f);
    return result;
}
}   // namespace f4m_1401877b0

// @f4 0x1401877c0
// HK2NINS   bhkconvert.h:147
namespace f4m_1401877d0 {
// Four floats held as one 16-byte vector.
struct Quad_1401877d0
{
	__m128 m_value;  // 00

	Quad_1401877d0* HK2NINS_f(const Quad_1401877d0& a_other);
};

// Copies the other vector and returns this.
Quad_1401877d0* Quad_1401877d0::HK2NINS_f(const Quad_1401877d0& a_other)
{
	m_value = a_other.m_value;
	return this;
}
}   // namespace f4m_1401877d0

// @f4 0x1401877d0
// BSTempEffect::HandleDeferredDeleteImpl   bstempeffect.h:193
namespace f4m_1401877e0 {
// Does nothing (an empty override or callback).
void BSTempEffect_HandleDeferredDeleteImpl()
{
}
}   // namespace f4m_1401877e0

// @f4 0x1401877e0
// BGSImpactData::HasParallaxShadows   bgsimpactdata.h:172
namespace f4m_1401877f0 {
// BGSImpactData_HasParallaxShadows: returns bit 0 of the flag byte at +0xB5.

struct FlaggedRecord
{
    bool BGSImpactData_HasParallaxShadows() const;

    unsigned char pad00[0xb5];
    bool flag0 : 1;
};

bool FlaggedRecord::BGSImpactData_HasParallaxShadows() const
{
    return flag0;
}
}   // namespace f4m_1401877f0

// @f4 0x1401877f0
// DecalData::HasParallaxShadows   decaldata.h:108
namespace f4m_140187800 {
struct Self140187800 {
    void* f000; void* f008; void* f010; int f018; char f01c;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x1d
bool DecalData_HasParallaxShadows(Self140187800* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_140187800

// @f4 0x140187800
// BSTempEffect::Initialize   bstempeffect.h:129
namespace f4m_140187810 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void BSTempEffect_Initialize(UnkObject* self) {
    self->unk24 = 1;
}
}   // namespace f4m_140187810

// @f4 0x140187810
// BSTempEffect::IsBhkBlendCollisionObject   bstempeffect.h:121
namespace f4m_140187820 {
int BSTempEffect_IsBhkBlendCollisionObject()
{
    return 0;
}
}   // namespace f4m_140187820

// @f4 0x140187820
// BSTempEffect::IsBhkLimitedHingeConstraint   bstempeffect.h:121
namespace f4m_140187830 {
// src: RTTI - virtual function slot 24 of BSTempEffectScreenSpaceDecal; returns zero.
int BSTempEffect_IsBhkLimitedHingeConstraint()
{
    return 0;
}
}   // namespace f4m_140187830

// @f4 0x140187830
// BSTempEffect::IsBhkNiCollisionObject   bstempeffect.h:121
namespace f4m_140187840 {
// Screen-space decal temporary effect (src: RTTI). Only the virtual this
// function needs is declared here.
class BSTempEffectScreenSpaceDecal
{
public:
	virtual int BSTempEffect_IsBhkNiCollisionObject();
};

// Stub override: returns zero.
int BSTempEffectScreenSpaceDecal::BSTempEffect_IsBhkNiCollisionObject()
{
	return 0;
}
}   // namespace f4m_140187840

// @f4 0x140187840
// BSTempEffect::IsBhkRigidBody   bstempeffect.h:121
namespace f4m_140187850 {
// A temporary screen-space decal effect.  src: RTTI (class key)
class BSTempEffectScreenSpaceDecal {
public:
    // Virtual slot 23, not yet modelled with the rest of the vtable.  src: RTTI (vtable)
    virtual int BSTempEffect_IsBhkRigidBody();
};

int BSTempEffectScreenSpaceDecal::BSTempEffect_IsBhkRigidBody() {
    return 0;
}
}   // namespace f4m_140187850

// @f4 0x140187850
// BSTempEffect::IsDynamicTriShape   bstempeffect.h:121
namespace f4m_140187860 {
// Reports that the feature is unavailable.
int BSTempEffect_IsDynamicTriShape()
{
    return 0;
}
}   // namespace f4m_140187860

// @f4 0x140187860
// BSTempEffect::IsExactKindOf   bstempeffect.h:121
namespace f4m_140187870 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool BSTempEffect_IsExactKindOf(const TypeInfo* type); };
bool Object::BSTempEffect_IsExactKindOf(const TypeInfo* type) { return GetType()==type; }
}   // namespace f4m_140187870

// @f4 0x140187880
// BSTempEffect::IsExactKindOf   bstempeffect.h:121
namespace f4m_140187890 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType() const; };
bool BSTempEffect_IsExactKindOf_2(const TypeInfo* type,const Object* object) { if(!object) return false; return object->GetType()==type; }
}   // namespace f4m_140187890

// @f4 0x1401878b0
// BSTempEffect::IsFadeNode   bstempeffect.h:121
namespace f4m_1401878c0 {
class BSTempEffect;

int BSTempEffect_IsFadeNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401878c0

// @f4 0x1401878c0
// BSTempEffect::IsGeometry   bstempeffect.h:121
namespace f4m_1401878d0 {
class BSTempEffect;

int BSTempEffect_IsGeometry(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401878d0

// @f4 0x1401878d0
// BSTempEffect::IsLight   bstempeffect.h:121
namespace f4m_1401878e0 {
class BSTempEffect;

int BSTempEffect_IsLight(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401878e0

// @f4 0x1401878e0
// BSTempEffect::IsLinesGeom   bstempeffect.h:121
namespace f4m_1401878f0 {
class BSTempEffect;

int BSTempEffect_IsLinesGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401878f0

// @f4 0x1401878f0
// BSTempEffect::IsMultiBoundNode   bstempeffect.h:121
namespace f4m_140187900 {
class BSTempEffect;

int BSTempEffect_IsMultiBoundNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187900

// @f4 0x140187900
// BSTempEffect::IsNiGeometry   bstempeffect.h:121
namespace f4m_140187910 {
class BSTempEffect;

int BSTempEffect_IsNiGeometry(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187910

// @f4 0x140187910
// BSTempEffect::IsNiTriBasedGeom   bstempeffect.h:121
namespace f4m_140187920 {
class BSTempEffect;

int BSTempEffect_IsNiTriBasedGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187920

// @f4 0x140187920
// BSTempEffect::IsNiTriShape   bstempeffect.h:121
namespace f4m_140187930 {
class BSTempEffect;

int BSTempEffect_IsNiTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187930

// @f4 0x140187930
// BSTempEffect::IsNode   bstempeffect.h:121
namespace f4m_140187940 {
class BSTempEffect;

int BSTempEffect_IsNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187940

// @f4 0x140187940
// BSTempEffect::IsNode   bstempeffect.h:121
namespace f4m_140187950 {
class BSTempEffect;

int BSTempEffect_IsNode_2(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187950

// @f4 0x140187950
// BSTempEffect::IsParticleSystem   bstempeffect.h:121
namespace f4m_140187960 {
class BSTempEffect;

int BSTempEffect_IsParticleSystem(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187960

// @f4 0x140187960
// BSTempEffect::IsParticlesGeom   bstempeffect.h:121
namespace f4m_140187970 {
class BSTempEffect;

int BSTempEffect_IsParticlesGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187970

// @f4 0x140187970
// BSTempEffect::IsSegmentedTriShape   bstempeffect.h:121
namespace f4m_140187980 {
class BSTempEffect;

int BSTempEffect_IsSegmentedTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_140187980

// @f4 0x140187980
// BGSDecalNode::IsSkinnedDecalNode   bgsdecalnode.h:59
namespace f4m_140187990 {
// movzx eax, byte ptr [rcx + 0x170]. // src: reasoned name

unsigned char BGSDecalNode_IsSkinnedDecalNode(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x170);
}
}   // namespace f4m_140187990

// @f4 0x140187990
// BSTempEffect::IsSubIndexTriShape   bstempeffect.h:121
namespace f4m_1401879a0 {
class BSTempEffect;

int BSTempEffect_IsSubIndexTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401879a0

// @f4 0x1401879a0
// BSTempEffect::IsSwitchNode   bstempeffect.h:121
namespace f4m_1401879b0 {
class BSTempEffect;

int BSTempEffect_IsSwitchNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401879b0

// @f4 0x1401879b0
// BSTempEffect::IsTriShape   bstempeffect.h:121
namespace f4m_1401879c0 {
class BSTempEffect;

int BSTempEffect_IsTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401879c0

// @f4 0x1401879c0
// BSTempEffect::IsTriStrips   bstempeffect.h:121
namespace f4m_1401879d0 {
class BSTempEffect;

int BSTempEffect_IsTriStrips(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401879d0

// @f4 0x1401879d0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::IsValidDecal   bgsdecalmanager.cpp:174
namespace f4m_1401879e0 {
// BSTempEffectScreenSpaceDecal_IsValidDecal: whether the pointer at +0x38 is set.
// src: reasoned (name unknown)
struct Object_1401879e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    bool BSTempEffectScreenSpaceDecal_IsValidDecal();
};

bool Object_1401879e0::BSTempEffectScreenSpaceDecal_IsValidDecal()
{
    return value != 0;
}
}   // namespace f4m_1401879e0

// @f4 0x1401879e0
// BSTempEffect::IsbhkNPCollisionObject   bstempeffect.h:121
namespace f4m_1401879f0 {
class BSTempEffect;

int BSTempEffect_IsbhkNPCollisionObject(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_1401879f0

// @f4 0x140187f60
// NiMatrix3::MakeZRotation   nimatrix3.inl:529
namespace f4m_140187f70 {
struct NiPoint4 {
    DirectX::XMVECTOR value;
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void MakeZRotation(float fAngle);
};
static_assert(sizeof(NiMatrix3) == 48, "NiMatrix3 layout");

extern const __m128 DirectX_g_XMIdentityR2; // Unit Z
extern const __m128 DirectX_g_XMNegateX; // Negate X

// src: PC_PDB_2019 0x140187f70
void NiMatrix3::MakeZRotation(float fAngle)
{
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, -fAngle);
    const __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(x, x, _MM_SHUFFLE(3, 2, 0, 1)), DirectX_g_XMNegateX);
    const NiMatrix3 result = { x, y, DirectX_g_XMIdentityR2 };
    *this = result;
}
}   // namespace f4m_140187f70

// @f4 0x140187fd0
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140187fe0 {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSDecalEmitterPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSDecalEmitter*));
}
}   // namespace f4m_140187fe0

// @f4 0x140188000
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140188010 {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBGSDecalNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace f4m_140188010

// @f4 0x140188030
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140188040 {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTempEffectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace f4m_140188040

// @f4 0x140188060
// BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>::Next   bstlocklessqueue.h:289
namespace f4m_140188070 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing140188070 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_140188070(LockFreePointerRing140188070* ring)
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
}   // namespace f4m_140188070

// @f4 0x140188110
// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>::Pop   bstmessagequeue.h:298
namespace f4m_140188120 {
extern "C" bool BSTCommonStaticMessageQueue_TryPop(void* self, void* message);
// src: PC_PDB_2019 0x140188120
bool BSTCommonStaticMessageQueue_Pop(void* self, void* message) { return BSTCommonStaticMessageQueue_TryPop(self, message); }
}   // namespace f4m_140188120

// @f4 0x140188120
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>,BGSDecalManager::PendingSkinnedDecal,128,0>::Produce   bstlocklessqueue.h:354
namespace f4m_140188130 {
struct Object;

struct Object
{
    uint8_t pad0[0xc00];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m8);
}
}   // namespace f4m_140188130

// @f4 0x140188130
// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>::Push   bstmessagequeue.h:270
namespace f4m_140188140 {
class PendingSkinnedDecalQueue;
extern void BSTCommonStaticMessageQueue_TryPush(PendingSkinnedDecalQueue* queue);

void BSTCommonStaticMessageQueue_Push(PendingSkinnedDecalQueue* queue)
{
    BSTCommonStaticMessageQueue_TryPush(queue);
}
}   // namespace f4m_140188140

// @f4 0x140188140
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140188150 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188150 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize(Owner_140188150* p) { return p->value; }
}   // namespace f4m_140188150

// @f4 0x140188150
// BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::QData   bsresourceentry.h:151
namespace f4m_140188160 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSResource_Entry_QData(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_140188160

// @f4 0x140188160
// BGSDecalNode::QDecalA   bgsdecalnode.h:80
namespace f4m_140188170 {
struct Obj { char m_pad[1]; };
Obj* BGSDecalNode_QDecalA(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_140188170

// @f4 0x140188170
// BSDeferredDecal::BSDFDecal::QDecalDepth   shadowscenenode.h:90
namespace f4m_140188180 {
struct Obj {
    char m_pad_0x0[0xb8];
    float m_value;
};

float BSDeferredDecal_BSDFDecal_QDecalDepth(Obj* self) { return self->m_value; }
}   // namespace f4m_140188180

// @f4 0x140188180
// BGSImpactData::QDecalDoNotSubdivide   bgsimpactdata.h:212
namespace f4m_140188190 {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool BGSImpactData_QDecalDoNotSubdivide(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140188190

// @f4 0x140188190
// BSDeferredDecal::BSDFDecal::QDecalHeight   shadowscenenode.h:89
namespace f4m_1401881a0 {
struct Obj {
    char m_pad_0x0[0xb4];
    float m_value;
};

float BSDeferredDecal_BSDFDecal_QDecalHeight(Obj* self) { return self->m_value; }
}   // namespace f4m_1401881a0

// @f4 0x1401881a0
// BSTempEffectGeometryDecal::QDecalParent   bstempeffectgeometrydecal.h:139
namespace f4m_1401881b0 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk60;
};

void* BSTempEffectGeometryDecal_QDecalParent(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1401881b0

// @f4 0x1401881b0
// BSDeferredDecal::BSDFDecal::QDecalWidth   shadowscenenode.h:88
namespace f4m_1401881c0 {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float BSDeferredDecal_BSDFDecal_QDecalWidth(Obj* self) { return self->m_value; }
}   // namespace f4m_1401881c0

// @f4 0x1401881c0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::QDynamic   bgsdecalmanager.cpp:175
namespace f4m_1401881d0 {
struct TargetStruct
{
    uint8_t unk00[0x38];
    void* unk38;
};

struct SubStruct
{
    uint8_t unk00[0xc4];
    uint16_t unk1c4;
};

extern "C" uint8_t BSTempEffectScreenSpaceDecal_QDynamic(TargetStruct* self)
{
    if (self->unk38 != nullptr)
    {
        if (static_cast<SubStruct*>(self->unk38)->unk1c4 > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace f4m_1401881d0

// @f4 0x1401881e0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::QDynamicObject   bgsdecalmanager.cpp:182
namespace f4m_1401881f0 {
void *BSTempEffectScreenSpaceDecal_QDynamicObject(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x38);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 0x60);
}
}   // namespace f4m_1401881f0

// @f4 0x1401881f0
// BSTempEffect::QEffectID   bstempeffect.h:157
namespace f4m_140188200 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188200 {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int BSTempEffect_QEffectID(Owner_140188200* p) { return p->value; }
}   // namespace f4m_140188200

// @f4 0x140188200
// BSResource::FileID::QExt   bsresourceid.h:69
namespace f4m_140188210 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188210 {
    uint8_t unknown0[4];
    int value;
};

// Reads the value through argument 1.
int BSResource_FileID_QExt(Owner_140188210* p) { return p->value; }
}   // namespace f4m_140188210

// @f4 0x140188210
// BSShaderProperty::QFadeNode   bsshaderproperty.h:403
namespace f4m_140188220 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* BSShaderProperty_QFadeNode(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_140188220

// @f4 0x140188220
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::QInitialized   bstsingleton.h:98
namespace f4m_140188230 {
extern void* DAT_1458d4660;

bool BSTSingletonSDMBase_QInitialized()
{
    return DAT_1458d4660 != 0;
}
}   // namespace f4m_140188230

// @f4 0x140188230
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140188240 {
extern void* DAT_1458d4660;

void* BSTSingletonSDM_QInstance()
{
    return DAT_1458d4660;
}
}   // namespace f4m_140188240

// @f4 0x140188240
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::QInstance   bstsingleton.h:138
namespace f4m_140188250 {
extern void* DAT_1458d4660;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1458d4660;
}
}   // namespace f4m_140188250

// @f4 0x140188250
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140188260 {
// src: reasoned name

extern unsigned char DAT_1458d4660[];

void* BSTSingletonSDMBase_QInstancePtr()
{
    return DAT_1458d4660;
}
}   // namespace f4m_140188260

// @f4 0x140188260
// NiTexture::QIsSRGB   nitexture.h:144
namespace f4m_140188270 {
struct Flags
{
	char pad00[0x42];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool NiTexture_QIsSRGB(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140188270

// @f4 0x140188270
// BSMultiBoundAABB::QMultiBoundRadius   bsmultiboundaabb.h:89
namespace f4m_140188280 {
struct Object {
    uint8_t unknown000[0x30];
    __m128 unknown030;
};

extern __m128 DirectX_g_XMInfinity;

__m128 BSMultiBoundAABB_QMultiBoundRadius(const Object* object)
{
    __m128 source = object->unknown030;
    __m128 squared = _mm_mul_ps(source, source);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    __m128 limit = DirectX_g_XMInfinity;
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0x00));
    __m128 difference = _mm_cmpneq_ps(limit, length);
    return _mm_and_ps(difference, length);
}
}   // namespace f4m_140188280

// @f4 0x1401882a0
// DecalData::QMultiplicativeBlending   decaldata.h:124
namespace f4m_1401882b0 {
// Stand-in for the object this reads; the flags byte is split into named bit fields.
struct FlagByteObject {
    uint8_t field_0[0x1d];
    uint8_t lowNibble : 4;
    uint8_t flagBit4 : 1;
    uint8_t highBits : 3;
};

// Returns bit 4 of the flags byte.
uint8_t DecalData_QMultiplicativeBlending(FlagByteObject* object) {
    return object->flagBit4;
}
}   // namespace f4m_1401882b0

// @f4 0x1401882b0
// BSDeferredDecal::BSDFDecal::QOrigin   shadowscenenode.h:87
namespace f4m_1401882c0 {
struct Obj { char m_pad[1]; };
Obj* BSDeferredDecal_BSDFDecal_QOrigin(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_1401882c0

// @f4 0x1401882c0
// BGSDecalEmitter::QParticleData   bgsdecalmanager.h:474
namespace f4m_1401882d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGSDecalEmitter_QParticleData(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1401882d0

// @f4 0x1401882d0
// BSDeferredDecal::BSDFDecal::QProjection   shadowscenenode.h:91
namespace f4m_1401882e0 {
struct UnkObject {
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* BSDeferredDecal_BSDFDecal_QProjection(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1401882e0

// @f4 0x1401882e0
// BSGeometry::QSkinInstance   bsgeometry.h:114
namespace f4m_1401882f0 {
struct Obj {
    char m_pad_0x0[0x140];
    void* m_value;
};

void* BSGeometry_QSkinInstance(Obj* self) { return self->m_value; }
}   // namespace f4m_1401882f0

// @f4 0x1401882f0
// FixedStrings::QSkinnedDecalNode   globalfunc.h:528
namespace f4m_140188300 {
// src: reasoned name

extern unsigned char FixedStrings_strSkinnedDecalNode[];

void* FixedStrings_QSkinnedDecalNode()
{
    return FixedStrings_strSkinnedDecalNode;
}
}   // namespace f4m_140188300

// @f4 0x140188300
// BSLightingShaderProperty::QStencilRef   bslightingshaderproperty.h:632
namespace f4m_140188310 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAtE2(const uint16_t* fields) {
    return fields[113];
}
}   // namespace f4m_140188310

// @f4 0x140188310
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::QStencilRef   bgsdecalmanager.cpp:180
namespace f4m_140188320 {
struct Object;
struct Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

struct Type1_38
{
	char pad00[0xc4];
	unsigned short uc4;
};



unsigned int BSTempEffectScreenSpaceDecal_QStencilRef(Object* apThis)
{

	return apThis->p38->uc4;
}
}   // namespace f4m_140188320

// @f4 0x140188320
// BSGeometrySegmentData::QTotalNumPrimitives   bsgeometrysegmentdata.h:253
namespace f4m_140188330 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188330 {
    uint8_t unknown0[52];
    int value;
};

// Reads the value through argument 1.
int BSGeometrySegmentData_QTotalNumPrimitives(Owner_140188330* p) { return p->value; }
}   // namespace f4m_140188330

// @f4 0x140188330
// BSTriShape::QTriangleCount   bstrishape.h:41
namespace f4m_140188340 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    unsigned int unk160;
};

unsigned int BSTriShape_QTriangleCount(C* self)
{
    return self->unk160;
}
}   // namespace f4m_140188340

// @f4 0x140188340
// NiPointer<BGSDecalNode>::Release   nismartpointer.h:82
namespace f4m_140188350 {
extern "C" long _InterlockedDecrement(long* addend);

class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

void NiPointer_Release(void* context, RefCounted* object)
{
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
}
}   // namespace f4m_140188350

// @f4 0x140188360
// NiPointer<BSDeferredDecal::BSDFDecal>::Release   nismartpointer.h:82
namespace f4m_140188370 {
// NiPointer_Release_2: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140188370 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140188370 {
    uint64_t unk00;  // 00

    void NiPointer_Release_2(Inner_140188370* a_object);
};

void Object_140188370::NiPointer_Release_2(Inner_140188370* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140188370

// @f4 0x140188380
// NiPointer<BSTempEffect>::Release   nismartpointer.h:82
namespace f4m_140188390 {
// NiPointer_Release_3: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140188390 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140188390 {
    uint64_t unk00;  // 00

    void NiPointer_Release_3(Inner_140188390* a_object);
};

void Object_140188390::NiPointer_Release_3(Inner_140188390* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140188390

// @f4 0x1401883a0
// NiPointer<BSTempEffectGeometryDecal>::Release   nismartpointer.h:82
namespace f4m_1401883b0 {
// NiPointer_Release_4: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883b0 {
    uint64_t unk00;  // 00

    void NiPointer_Release_4(Inner_1401883b0* a_object);
};

void Object_1401883b0::NiPointer_Release_4(Inner_1401883b0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883b0

// @f4 0x1401883c0
// NiPointer<BSTempEffectParticle>::Release   nismartpointer.h:82
namespace f4m_1401883d0 {
// NiPointer_Release_5: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883d0 {
    uint64_t unk00;  // 00

    void NiPointer_Release_5(Inner_1401883d0* a_object);
};

void Object_1401883d0::NiPointer_Release_5(Inner_1401883d0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883d0

// @f4 0x1401883e0
// NiPointer<BSTriShape>::Release   nismartpointer.h:82
namespace f4m_1401883f0 {
// NiPointer_Release_6: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883f0 {
    uint64_t unk00;  // 00

    void NiPointer_Release_6(Inner_1401883f0* a_object);
};

void Object_1401883f0::NiPointer_Release_6(Inner_1401883f0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883f0

// @f4 0x140188400
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140188410 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140188410 {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void BSTArray_Remove(uint32_t p2, uint32_t p3);
};

void Cls140188410::BSTArray_Remove(uint32_t p2, uint32_t p3)
{
    if (p3 == f10.size) {
        if (data != 0) {
            f10.size = 0;
        }
    } else {
        f10.MoveItems(data, p2, p2 + p3, f10.size - p2 - p3, 8);
        f10.size -= p3;
    }
}
}   // namespace f4m_140188410

// @f4 0x140188460
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140188470 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BGSDecalNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188470
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBGSDecalNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BGSDecalNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BGSDecalNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BGSDecalNode>));
        size -= count;
    }
}
}   // namespace f4m_140188470

// @f4 0x140188540
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140188550 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTempEffect : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188550
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTempEffectArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTempEffect>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTempEffect>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTempEffect>));
        size -= count;
    }
}
}   // namespace f4m_140188550

// @f4 0x140188620
// BGSDecalManager::RemoveAllDecals   bgsdecalmanager.h:364
namespace f4m_140188630 {
// A reference-counted entry in the teardown list.  src: reasoned name
struct RefObject {
    void** m_vptr;          // 0x00
    volatile long m_iRefs;  // 0x08
};

// The host whose entry list is torn down: the pointer block at +0x21b8 and the
// entry count at +0x21c8.  src: reasoned name
struct Host {
    uint8_t m_pad00[0x21b8];  // 0x0000
    RefObject** m_ppEntries;  // 0x21b8
    uint8_t m_pad20[0x08];    // 0x21c0
    uint32_t m_uiCount;       // 0x21c8
};

// Releases every entry and clears the list.  src: reasoned name
void Host_ClearEntries(Host* self)
{
    RefObject** entries = self->m_ppEntries;
    if (!entries)
        return;

    uint32_t count = self->m_uiCount;
    if (count) {
        size_t remaining = count;
        do {
            RefObject* entry = *entries;
            if (entry) {
                long refs = _InterlockedDecrement(&entry->m_iRefs);
                if (refs == 0)
                    ((void (*)(RefObject*))entry->m_vptr[1])(entry);
            }
            ++entries;
        } while (--remaining);
    }
    self->m_uiCount = 0;
}
}   // namespace f4m_140188630

// @f4 0x140188690
// BGSDecalManager::RemoveAllPermanentDecals   bgsdecalmanager.h:365
namespace f4m_1401886a0 {
struct BGSDecalManager;
struct Object2;
struct Object3;
struct Object4;

struct BGSDecalManager
{
    uint8_t pad0[0x21d8];
    unsigned char m21d8; // +0x21d8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void BGSDecalManager_RemoveAllPermanentDecals(BGSDecalManager* apThis)
{
    Object2* sub = (Object2*)&apThis->m21d8;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace f4m_1401886a0

// @f4 0x140188700
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140188710 {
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
}   // namespace f4m_140188710

// @f4 0x1401887a0
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1401887b0 {
class BGSDecalNode;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1401887b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BGSDecalNode> > BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BGSDecalNode> >);
}   // namespace f4m_1401887b0

// @f4 0x140188810
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140188820 {
class BSTempEffect;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140188820
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BSTempEffect> > BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSTempEffect> >);
}   // namespace f4m_140188820

// @f4 0x140188880
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140188890 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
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
}   // namespace f4m_140188890

// @f4 0x140188910
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140188920 {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSDecalEmitterPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSDecalEmitter*));
    size -= count;
}
}   // namespace f4m_140188920

// @f4 0x140188970
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140188980 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator EraseUnordered(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::EraseUnordered(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140188980

// @f4 0x140188a30
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140188a40 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSDecalNode : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188a40
void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BGSDecalNode> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140188a40

// @f4 0x140188ad0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140188ae0 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_140188ae0 {
    ~SmartPtr_140188ae0()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_140188ae0* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_140188ae0* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_RemoveFast_3(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_140188ae0* Data() { return static_cast<SmartPtr_140188ae0*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_RemoveFast_3(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_140188ae0();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_140188ae0));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140188ae0

// @f4 0x140188b90
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140188ba0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSTempEffect : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188ba0
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BSTempEffect> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140188ba0

// @f4 0x140188c30
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::SaveGame   bgsdecalmanager.cpp:191
namespace f4m_140188c40 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *self, class TESForm const *apForm, unsigned int aiUnusuedMetaDataArg);
extern unsigned int NiTexture_QLoadLevel();
extern bool BSGraphics_Renderer_IsTextureCubeMap(void *self, class NiTexture *apTexture);
extern void BGSSaveGameBuffer_SaveData(BGSSaveGameBuffer *self, class NiMatrix3 const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveData_2(BGSSaveGameBuffer *self, class NiPoint3A const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void BSSaveGameAVObject(class BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);
extern char BSGraphics_gRenderer[];

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char pad08[0x10];
  class TESForm *form;
};
extern void BSTempEffect_SaveGame(BSTempEffect *self, BGSSaveGameBuffer *apSaveGameBuffer);

class NiTexture {
public:
  char pad[0x42];
  unsigned char flags;
};

struct DecalTexture {
  unsigned width, height, depth;
  char pad0c[0x14];
  NiTexture *texture;
};

struct DecalInfo {
  char pad00[0x10];
  DecalTexture *textures[10];
  class NiAVObject *object;
  char pad68[8];
  char matrix[0x30];
  char point[0x10];
  float f0, f1, f2;
  float fbc, fc0;
  unsigned short wc4;
  unsigned char bc6, bc7, bc8, bc9, bca, bcb, bcc;
};

class TESForm {
public:
  char pad[0x44];
  unsigned char formType;
};

namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad20[0x10];
  bool flag;
  char pad31[7];
  DecalInfo *info;
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};
}

// src: PC_PDB_2019 0x140188c40
void BSTempEffectScreenSpaceDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTempEffect_SaveGame(this, apSaveGameBuffer);
  BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, form, 0);
  apSaveGameBuffer->SaveData(&flag, 1);
  for (unsigned i = 0; i < 10; ++i) {
    bool isValidDecal = info->textures[i] && info->textures[i]->texture;
    apSaveGameBuffer->SaveData(&isValidDecal, 1);
    if (isValidDecal) {
      DecalTexture *decal = info->textures[i];
      unsigned w0 = decal->width, h0 = decal->height, d0 = decal->depth;
      unsigned depth = d0, width = w0, height = h0;
      apSaveGameBuffer->SaveData(&depth, 4);
      apSaveGameBuffer->SaveData(&width, 4);
      apSaveGameBuffer->SaveData(&height, 4);
      NiTexture *validTexture = info->textures[i]->texture;
      unsigned loadLevel = NiTexture_QLoadLevel();
      apSaveGameBuffer->SaveData(&loadLevel, 4);
      bool isSRGB = (validTexture->flags >> 1) & 1;
      apSaveGameBuffer->SaveData(&isSRGB, 1);
      bool isCubeMap = BSGraphics_Renderer_IsTextureCubeMap(BSGraphics_gRenderer, validTexture);
      apSaveGameBuffer->SaveData(&isCubeMap, 1);
    }
  }
  bool isValidInfo = info && form && form->formType == 8;
  apSaveGameBuffer->SaveData(&isValidInfo, 1);
  if (isValidInfo) {
    BGSSaveGameBuffer_SaveData(apSaveGameBuffer, (NiMatrix3 *)info->matrix, 0x30, 0);
    BGSSaveGameBuffer_SaveData_2(apSaveGameBuffer, (NiPoint3A *)info->point, 0x10, 0);
    BSSaveGameAVObject(apSaveGameBuffer, info->object, true, true, 0);
    float f0 = info->f0;
    float f1 = info->f1;
    float f2 = info->f2;
    apSaveGameBuffer->SaveData(&f0, 4);
    apSaveGameBuffer->SaveData(&f1, 4);
    apSaveGameBuffer->SaveData(&f2, 4);
    apSaveGameBuffer->SaveData(&info->bc6, 1);
    apSaveGameBuffer->SaveData(&info->wc4, 2);
    apSaveGameBuffer->SaveData(&info->fc0, 4);
    apSaveGameBuffer->SaveData(&info->bc8, 1);
    apSaveGameBuffer->SaveData(&info->bc9, 1);
    apSaveGameBuffer->SaveData(&info->bca, 1);
    apSaveGameBuffer->SaveData(&info->bcb, 1);
    apSaveGameBuffer->SaveData(&info->bcc, 1);
    apSaveGameBuffer->SaveData(&info->fbc, 4);
    apSaveGameBuffer->SaveData(&info->bc7, 1);
  }
}
}   // namespace f4m_140188c40

// @f4 0x140189160
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140189170 {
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
}   // namespace f4m_140189170

// @f4 0x140189230
// BSTempEffect::SetInterfaceEffect   bstempeffect.h:176
namespace f4m_140189240 {
// Does nothing (an empty override or callback).
void BSTempEffect_SetInterfaceEffect()
{
}
}   // namespace f4m_140189240

// @f4 0x140189240
// BSLightingShaderProperty::SetStencilRef   bslightingshaderproperty.h:638
namespace f4m_140189250 {
void BSLightingShaderProperty_SetStencilRef(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0xe2) = value;
}
}   // namespace f4m_140189250

// @f4 0x140189250
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::SetStencilRef   bgsdecalmanager.cpp:181
namespace f4m_140189260 {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedWordAt38OffsetC4(uint16_t* const* fields, uint16_t value) {
    fields[7][98] = value;
}
}   // namespace f4m_140189260

// @f4 0x140189260
// BSTLocklessQueue::PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal,256,0>::Sync   bstlocklessqueue.h:215
namespace f4m_140189270 {
// Does nothing (an empty override or callback).
void BSTLocklessQueue_PtrMultiProdCons_Sync()
{
}
}   // namespace f4m_140189270

// @f4 0x140189270
// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>::TryPop   bstmessagequeue.h:279
namespace f4m_140189280 {
// The part of a reference-counted object's vtable this function uses.
// src: reasoned name
struct RefVtable
{
    void* m_pUnused;                    // +0x00
    void (*m_pRelease)(void* aSelf);    // +0x08
};

// One reference-counted object.  src: reasoned name
struct RefObject
{
    RefVtable* m_pVtable;     // +0x00
    volatile long m_refCount; // +0x08
};

// The record that is released again after the call.  src: reasoned name
struct FoundRecord
{
    RefObject* m_pFirst;   // +0x00
    RefObject* m_pSecond;  // +0x08
};

// The owner that holds the game object.  src: reasoned name
struct RealmOwner
{
    char pad0[0x2080];
    char* m_pField2080;  // +0x2080
};

void* BSTLocklessQueue_PtrMultiProdCons_Next(void* aContainer);
void BGSDecalManager_PendingSkinnedDecal_op_assign(void* aArg, void* aFound);
void BSTLocklessQueue_PtrMultiProdCons_Add(void* aContainer, void* aFound);

// Registers the value with the found record and releases the record again.
// src: reasoned name
bool BSTCommonStaticMessageQueue_TryPop(RealmOwner* self, void* aArg)
{
    FoundRecord* found;
    if (self->m_pField2080 != NULL)
        found = (FoundRecord*)BSTLocklessQueue_PtrMultiProdCons_Next(self->m_pField2080 + 0xc00);
    else
        found = NULL;

    bool ok = found != NULL;
    if (ok)
    {
        BGSDecalManager_PendingSkinnedDecal_op_assign(aArg, found);

        long delta = -1;
        RefObject* second = found->m_pSecond;
        if (second)
        {
            long old = _InterlockedExchangeAdd(&second->m_refCount, delta);
            if (--old == 0)
                second->m_pVtable->m_pRelease(second);
        }
        RefObject* first = found->m_pFirst;
        if (first)
        {
            long count = _InterlockedDecrement(&first->m_refCount);
            if (count == 0)
                first->m_pVtable->m_pRelease(first);
        }

        BSTLocklessQueue_PtrMultiProdCons_Add(self->m_pField2080 + 0x1600, found);
    }
    return ok;
}
}   // namespace f4m_140189280

// @f4 0x140189320
// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal,128>::TryPush   bstmessagequeue.h:253
namespace f4m_140189330 {
// src: PC_PDB_2019
class NiRefObject {
public:
    virtual ~NiRefObject();
    long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
        m_pObject = object;
    }

    T* m_pObject;
};

class BSTempEffect : public NiRefObject {
};
class BSTriShape : public NiRefObject {
};

namespace BGSDecalManager {
    enum PendingSkinnedDecalState : int;

    // src: PC_PDB_2019
    struct PendingSkinnedDecal {
        NiPointer<BSTempEffect> spTempEffect;
        NiPointer<BSTriShape> spTargetGeom;
        PendingSkinnedDecalState ePendingState;
    };
}

typedef BGSDecalManager::PendingSkinnedDecal PendingSkinnedDecal;

// BSTLocklessQueue::PtrMultiProdCons<PendingSkinnedDecal, 256, 0>::Next / ::Add (bound in the shared symbol map)
PendingSkinnedDecal* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add(void* queue, PendingSkinnedDecal* element);

// BSTLocklessQueue::ObjMultiProdCons<PendingSkinnedDecal, 128, 0>: object pool, a queue of filled objects and a
// queue of free ones.  Reasoned layout.
struct PendingSkinnedDecalPool {
    uint8_t Objects[0xc00];
    uint8_t QueuedA[0x1600 - 0xc00];
    uint8_t FreeA[0x100];
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
};

// src: PC_PDB_2019
template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

    uint8_t pad08[0x80 - 0x08];
    char QueueBuffer[8192];
    PendingSkinnedDecalPool* pLLQueue;
};

// src: PC_PDB_2019 0x140189330
template <>
bool BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128>::TryPush(const PendingSkinnedDecal& aMessage)
{
    PendingSkinnedDecal* slot = BSTLocklessQueue_PtrMultiProdCons_Next(pLLQueue->FreeA);
    bool pushed = slot != nullptr;
    if (pushed) {
        BSTLocklessQueue_PtrMultiProdCons_Add(pLLQueue->QueuedA, new (slot) PendingSkinnedDecal(aMessage));
    }
    return pushed;
}
}   // namespace f4m_140189330

// @f4 0x140189910
// DirectX::XMMatrixDeterminant   directxmathmatrix.inl:864
#pragma push_macro("NDEBUG")
#pragma push_macro("XMMatrixDeterminant")
namespace f4m_140189920 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#define XMMatrixDeterminant XMMatrixDeterminant_header
#undef XMMatrixDeterminant

// src: PC_PDB_2019 0x140189920
// src: DirectXMath mar2013 DirectXMathMatrix.inl, XMMatrixDeterminant (SSE path; MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DAT_142c5af60;

namespace DirectX
{

XMVECTOR XMMatrixDeterminant(CXMMATRIX M)
{
    XMVECTOR V0 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[2]);
    XMVECTOR V1 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[3]);
    XMVECTOR V2 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[2]);
    XMVECTOR V3 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[3]);
    XMVECTOR V4 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[2]);
    XMVECTOR V5 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[3]);

    XMVECTOR P0 = XMVectorMultiply(V0, V1);
    XMVECTOR P1 = XMVectorMultiply(V2, V3);
    XMVECTOR P2 = XMVectorMultiply(V4, V5);

    V0 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[2]);
    V1 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[3]);
    V2 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[2]);
    V3 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[3]);
    V4 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[2]);
    V5 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[3]);

    P0 = XMVectorNegativeMultiplySubtract(V0, V1, P0);
    P1 = XMVectorNegativeMultiplySubtract(V2, V3, P1);
    P2 = XMVectorNegativeMultiplySubtract(V4, V5, P2);

    V0 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[1]);
    V1 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[1]);
    V2 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[1]);

    XMVECTOR S = XMVectorMultiply(M.r[0], DAT_142c5af60.v);
    XMVECTOR R = XMVectorMultiply(V0, P0);
    R = XMVectorNegativeMultiplySubtract(V1, P1, R);
    R = XMVectorMultiplyAdd(V2, P2, R);

    return XMVector4Dot(S, R);
}

}
}   // namespace f4m_140189920
#pragma pop_macro("NDEBUG")
#pragma pop_macro("XMMatrixDeterminant")

// @f4 0x140189a10
// DirectX::XMMatrixInverse   directxmathmatrix.inl:645
#pragma push_macro("NDEBUG")
#pragma push_macro("XMMatrixInverse")
namespace f4m_140189a20 {
#define NDEBUG 1
#define XMMatrixInverse XMMatrixInverse_header
#undef XMMatrixInverse

// src: PC_PDB_2019 0x140189a20
// src: DirectXMath mar2013 DirectXMathMatrix.inl, XMMatrixInverse (SSE path; MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DirectX_g_XMOne;

namespace DirectX
{

XMMATRIX XMMatrixInverse(XMVECTOR* pDeterminant, CXMMATRIX M)
{
    XMMATRIX MT = XMMatrixTranspose(M);
    XMVECTOR V00 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(1,1,0,0));
    XMVECTOR V10 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(3,2,3,2));
    XMVECTOR V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(1,1,0,0));
    XMVECTOR V11 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(3,2,3,2));
    XMVECTOR V02 = _mm_shuffle_ps(MT.r[2], MT.r[0],_MM_SHUFFLE(2,0,2,0));
    XMVECTOR V12 = _mm_shuffle_ps(MT.r[3], MT.r[1],_MM_SHUFFLE(3,1,3,1));

    XMVECTOR D0 = _mm_mul_ps(V00,V10);
    XMVECTOR D1 = _mm_mul_ps(V01,V11);
    XMVECTOR D2 = _mm_mul_ps(V02,V12);

    V00 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(3,2,3,2));
    V10 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(1,1,0,0));
    V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(3,2,3,2));
    V11 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(1,1,0,0));
    V02 = _mm_shuffle_ps(MT.r[2],MT.r[0],_MM_SHUFFLE(3,1,3,1));
    V12 = _mm_shuffle_ps(MT.r[3],MT.r[1],_MM_SHUFFLE(2,0,2,0));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    D0 = _mm_sub_ps(D0,V00);
    D1 = _mm_sub_ps(D1,V01);
    D2 = _mm_sub_ps(D2,V02);
    // V11 = D0Y,D0W,D2Y,D2Y
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,1,3,1));
    V00 = XM_PERMUTE_PS(MT.r[1], _MM_SHUFFLE(1,0,2,1));
    V10 = _mm_shuffle_ps(V11,D0,_MM_SHUFFLE(0,3,0,2));
    V01 = XM_PERMUTE_PS(MT.r[0], _MM_SHUFFLE(0,1,0,2));
    V11 = _mm_shuffle_ps(V11,D0,_MM_SHUFFLE(2,1,2,1));
    // V13 = D1Y,D1W,D2W,D2W
    XMVECTOR V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,3,3,1));
    V02 = XM_PERMUTE_PS(MT.r[3], _MM_SHUFFLE(1,0,2,1));
    V12 = _mm_shuffle_ps(V13,D1,_MM_SHUFFLE(0,3,0,2));
    XMVECTOR V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(0,1,0,2));
    V13 = _mm_shuffle_ps(V13,D1,_MM_SHUFFLE(2,1,2,1));

    XMVECTOR C0 = _mm_mul_ps(V00,V10);
    XMVECTOR C2 = _mm_mul_ps(V01,V11);
    XMVECTOR C4 = _mm_mul_ps(V02,V12);
    XMVECTOR C6 = _mm_mul_ps(V03,V13);

    // V11 = D0X,D0Y,D2X,D2X
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(0,0,1,0));
    V00 = XM_PERMUTE_PS(MT.r[1], _MM_SHUFFLE(2,1,3,2));
    V10 = _mm_shuffle_ps(D0,V11,_MM_SHUFFLE(2,1,0,3));
    V01 = XM_PERMUTE_PS(MT.r[0], _MM_SHUFFLE(1,3,2,3));
    V11 = _mm_shuffle_ps(D0,V11,_MM_SHUFFLE(0,2,1,2));
    // V13 = D1X,D1Y,D2Z,D2Z
    V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(2,2,1,0));
    V02 = XM_PERMUTE_PS(MT.r[3], _MM_SHUFFLE(2,1,3,2));
    V12 = _mm_shuffle_ps(D1,V13,_MM_SHUFFLE(2,1,0,3));
    V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(1,3,2,3));
    V13 = _mm_shuffle_ps(D1,V13,_MM_SHUFFLE(0,2,1,2));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    V03 = _mm_mul_ps(V03,V13);
    C0 = _mm_sub_ps(C0,V00);
    C2 = _mm_sub_ps(C2,V01);
    C4 = _mm_sub_ps(C4,V02);
    C6 = _mm_sub_ps(C6,V03);

    V00 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(0,3,0,3));
    // V10 = D0Z,D0Z,D2X,D2Y
    V10 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,0,2,2));
    V10 = XM_PERMUTE_PS(V10,_MM_SHUFFLE(0,2,3,0));
    V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(2,0,3,1));
    // V11 = D0X,D0W,D2X,D2Y
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,0,3,0));
    V11 = XM_PERMUTE_PS(V11,_MM_SHUFFLE(2,1,0,3));
    V02 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(0,3,0,3));
    // V12 = D1Z,D1Z,D2Z,D2W
    V12 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,2,2,2));
    V12 = XM_PERMUTE_PS(V12,_MM_SHUFFLE(0,2,3,0));
    V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(2,0,3,1));
    // V13 = D1X,D1W,D2Z,D2W
    V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,2,3,0));
    V13 = XM_PERMUTE_PS(V13,_MM_SHUFFLE(2,1,0,3));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    V03 = _mm_mul_ps(V03,V13);
    XMVECTOR C1 = _mm_sub_ps(C0,V00);
    C0 = _mm_add_ps(C0,V00);
    XMVECTOR C3 = _mm_add_ps(C2,V01);
    C2 = _mm_sub_ps(C2,V01);
    XMVECTOR C5 = _mm_sub_ps(C4,V02);
    C4 = _mm_add_ps(C4,V02);
    XMVECTOR C7 = _mm_add_ps(C6,V03);
    C6 = _mm_sub_ps(C6,V03);

    C0 = _mm_shuffle_ps(C0,C1,_MM_SHUFFLE(3,1,2,0));
    C2 = _mm_shuffle_ps(C2,C3,_MM_SHUFFLE(3,1,2,0));
    C4 = _mm_shuffle_ps(C4,C5,_MM_SHUFFLE(3,1,2,0));
    C6 = _mm_shuffle_ps(C6,C7,_MM_SHUFFLE(3,1,2,0));
    C0 = XM_PERMUTE_PS(C0,_MM_SHUFFLE(3,1,2,0));
    C2 = XM_PERMUTE_PS(C2,_MM_SHUFFLE(3,1,2,0));
    C4 = XM_PERMUTE_PS(C4,_MM_SHUFFLE(3,1,2,0));
    C6 = XM_PERMUTE_PS(C6,_MM_SHUFFLE(3,1,2,0));
    // Get the determinate
    XMVECTOR vTemp = XMVector4Dot(C0,MT.r[0]);
    if (pDeterminant != nullptr)
        *pDeterminant = vTemp;
    vTemp = _mm_div_ps(DirectX_g_XMOne,vTemp);
    XMMATRIX mResult;
    mResult.r[0] = _mm_mul_ps(C0,vTemp);
    mResult.r[1] = _mm_mul_ps(C2,vTemp);
    mResult.r[2] = _mm_mul_ps(C4,vTemp);
    mResult.r[3] = _mm_mul_ps(C6,vTemp);
    return mResult;
}

}
}   // namespace f4m_140189a20
#pragma pop_macro("NDEBUG")
#pragma pop_macro("XMMatrixInverse")

// @f4 0x140189d20
// DirectX::XMMatrixMultiply   directxmathmatrix.inl:228
namespace f4m_140189d30 {
// src: PC_PDB_2019 0x140189d30

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

__forceinline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)); }
__forceinline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); }
__forceinline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
__forceinline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }

__forceinline __m128 MulRow(__m128 vW, const XMMATRIX& M2)
{
    const __m128 vX = SplatX(vW);
    const __m128 vY = SplatY(vW);
    const __m128 vZ = SplatZ(vW);
    vW = SplatW(vW);
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(vX, M2.r[0]), _mm_mul_ps(vZ, M2.r[2])),
        _mm_add_ps(_mm_mul_ps(vW, M2.r[3]), _mm_mul_ps(vY, M2.r[1])));
}

XMMATRIX XMMatrixMultiply(XMMATRIX const& M1, XMMATRIX const& M2)
{
    XMMATRIX mResult;
    mResult.r[0] = MulRow(M1.r[0], M2);
    mResult.r[1] = MulRow(M1.r[1], M2);
    mResult.r[2] = MulRow(M1.r[2], M2);
    mResult.r[3] = MulRow(M1.r[3], M2);
    return mResult;
}
}
}   // namespace f4m_140189d30

// @f4 0x140189ef0
// DirectX::XMMatrixRotationZ   directxmathmatrix.inl:1453
namespace f4m_140189f00 {
struct RotationMatrix
{
    __m128 xAxis;
    __m128 yAxis;
    __m128 zAxis;
    __m128 translation;
};

void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);

RotationMatrix* DirectX_XMMatrixRotationZ(RotationMatrix* matrix, float angle)
{
    float sine;
    float cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);

    const __m128 xAxis = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    const __m128 yAxis = _mm_mul_ps(_mm_shuffle_ps(xAxis, xAxis, _MM_SHUFFLE(3, 2, 0, 1)),
                                  _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    matrix->xAxis = xAxis;
    matrix->yAxis = yAxis;
    matrix->zAxis = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    matrix->translation = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    return matrix;
}
}   // namespace f4m_140189f00

// @f4 0x14018a030
// DirectX::XMQuaternionRotationMatrix   directxmathmisc.inl:750
namespace f4m_14018a040 {
// DirectXMath: quaternion from the rotation part of a matrix (SSE path).

namespace DirectX
{
    struct XMMATRIX
    {
        __m128 r[4];
    };

    __m128 XMQuaternionRotationMatrix(const XMMATRIX& M);
}

extern const __m128 DirectX_g_XMZero;  // g_XMZero
extern const __m128 DirectX_g_XMOne;  // g_XMOne
extern const __m128 DAT_142c5af80;  // XMPMMP { +1, -1, -1, +1 }
extern const __m128 DAT_142c5af90;  // XMMPMP { -1, +1, -1, +1 }
extern const __m128 DAT_142c5afa0;  // XMMMPP { -1, -1, +1, +1 }

// src: PC_PDB_2019 0x14018a040
__m128 DirectX::XMQuaternionRotationMatrix(const XMMATRIX& M)
{
    __m128 r0 = M.r[0];  // (r00, r01, r02, 0)
    __m128 r1 = M.r[1];  // (r10, r11, r12, 0)
    __m128 r2 = M.r[2];  // (r20, r21, r22, 0)

    __m128 r00 = _mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 r11 = _mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 r22 = _mm_shuffle_ps(r2, r2, _MM_SHUFFLE(2, 2, 2, 2));

    // x^2 >= y^2 equivalent to r11 - r00 <= 0
    __m128 r11mr00 = _mm_sub_ps(r11, r00);
    __m128 x2gey2 = _mm_cmple_ps(r11mr00, DirectX_g_XMZero);

    // z^2 >= w^2 equivalent to r11 + r00 <= 0
    __m128 r11pr00 = _mm_add_ps(r11, r00);
    __m128 z2gew2 = _mm_cmple_ps(r11pr00, DirectX_g_XMZero);

    // x^2 + y^2 >= z^2 + w^2 equivalent to r22 <= 0
    __m128 x2py2gez2pw2 = _mm_cmple_ps(r22, DirectX_g_XMZero);

    // (+r00, -r00, -r00, +r00)
    __m128 t0 = _mm_mul_ps(DAT_142c5af80, r00);
    // (-r11, +r11, -r11, +r11)
    __m128 t1 = _mm_mul_ps(DAT_142c5af90, r11);
    // (-r22, -r22, +r22, +r22)
    __m128 t2 = _mm_mul_ps(DAT_142c5afa0, r22);

    // (4*x^2, 4*y^2, 4*z^2, 4*w^2)
    __m128 x2y2z2w2 = _mm_add_ps(t0, t1);
    x2y2z2w2 = _mm_add_ps(t2, x2y2z2w2);
    x2y2z2w2 = _mm_add_ps(x2y2z2w2, DirectX_g_XMOne);

    // (r01, r02, r12, r11)
    t0 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(1, 2, 2, 1));
    // (r10, r10, r20, r21)
    t1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 0, 0));
    // (r10, r20, r21, r10)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*y, 4*x*z, 4*y*z, unused)
    __m128 xyxzyz = _mm_add_ps(t0, t1);

    // (r21, r20, r10, r10)
    t0 = _mm_shuffle_ps(r2, r1, _MM_SHUFFLE(0, 0, 0, 1));
    // (r12, r12, r02, r01)
    t1 = _mm_shuffle_ps(r1, r0, _MM_SHUFFLE(1, 2, 2, 2));
    // (r12, r02, r01, r12)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*w, 4*y*w, 4*z*w, unused)
    __m128 xwywzw = _mm_sub_ps(t0, t1);
    xwywzw = _mm_mul_ps(DAT_142c5af90, xwywzw);

    // (4*x^2, 4*y^2, 4*x*y, unused)
    t0 = _mm_shuffle_ps(x2y2z2w2, xyxzyz, _MM_SHUFFLE(0, 0, 1, 0));
    // (4*z^2, 4*w^2, 4*z*w, unused)
    t1 = _mm_shuffle_ps(x2y2z2w2, xwywzw, _MM_SHUFFLE(0, 2, 3, 2));
    // (4*x*z, 4*y*z, 4*x*w, 4*y*w)
    t2 = _mm_shuffle_ps(xyxzyz, xwywzw, _MM_SHUFFLE(1, 0, 2, 1));

    // (4*x*x, 4*x*y, 4*x*z, 4*x*w)
    __m128 tensor0 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(2, 0, 2, 0));
    // (4*y*x, 4*y*y, 4*y*z, 4*y*w)
    __m128 tensor1 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(3, 1, 1, 2));
    // (4*z*x, 4*z*y, 4*z*z, 4*z*w)
    __m128 tensor2 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(2, 0, 1, 0));
    // (4*w*x, 4*w*y, 4*w*z, 4*w*w)
    __m128 tensor3 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(1, 2, 3, 2));

    // Select the row of the tensor-product matrix that has the largest magnitude.
    t0 = _mm_and_ps(x2gey2, tensor0);
    t1 = _mm_andnot_ps(x2gey2, tensor1);
    t0 = _mm_or_ps(t0, t1);
    t1 = _mm_and_ps(z2gew2, tensor2);
    t2 = _mm_andnot_ps(z2gew2, tensor3);
    t1 = _mm_or_ps(t1, t2);
    t0 = _mm_and_ps(x2py2gez2pw2, t0);
    t1 = _mm_andnot_ps(x2py2gez2pw2, t1);
    t2 = _mm_or_ps(t0, t1);

    // Normalize the row (XMVector4Length). The row is a nonzero multiple of a unit quaternion.
    __m128 lengthSq = _mm_mul_ps(t2, t2);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(3, 2, 3, 2));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 0, 0, 0));
    temp = _mm_shuffle_ps(temp, lengthSq, _MM_SHUFFLE(3, 3, 0, 0));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 length = _mm_sqrt_ps(lengthSq);
    return _mm_div_ps(t2, length);
}
}   // namespace f4m_14018a040

// @f4 0x14018a2d0
// NiMatrix3::XMStore   nimatrix3.h:240
namespace f4m_14018a2e0 {
struct __declspec(align(16)) Value
{
    uint32_t elements[12];
};

void NiMatrix3_XMStore(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_14018a2e0

// @f4 0x14018a340
// DirectX::XMVector4Dot   directxmathvector.inl:9477
namespace f4m_14018a350 {
// Returns the dot product of two four-component float vectors.  src: reasoned name
float Dot(const __m128& a, const __m128& b)
{
    __m128 products = _mm_mul_ps(a, b);
    __m128 partial = _mm_shuffle_ps(b, products, _MM_SHUFFLE(1, 0, 0, 0));
    partial = _mm_add_ps(partial, products);
    __m128 total = _mm_shuffle_ps(products, partial, _MM_SHUFFLE(0, 3, 0, 0));
    total = _mm_add_ps(total, partial);
    return _mm_cvtss_f32(_mm_shuffle_ps(total, total, 0xAA));
}
}   // namespace f4m_14018a350

// @f4 0x14018a360
// DirectX::XMVector4Length   directxmathvector.inl:9832
namespace f4m_14018a370 {
__m128 DirectX_XMVector4Length(__m128* object)
{
    __m128 value = _mm_load_ps((float*)object);
    value = _mm_mul_ps(value, value);
    __m128 swapped = _mm_shuffle_ps(value, value, 0xee);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0x40);
    swapped = _mm_shuffle_ps(swapped, value, 0xf0);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0xaa);
    return _mm_sqrt_ps(value);
}
}   // namespace f4m_14018a370

// @f4 0x14018a390
// DirectX::XMVectorGetXPtr   directxmathvector.inl:482
namespace f4m_14018a3a0 {
void DirectX_XMVectorGetXPtr(float* a1, const __m128* a2)
{
    __m128 v = *a2;
    *a1 = v.m128_f32[0];
}
}   // namespace f4m_14018a3a0

// @f4 0x14018a3a0
// DirectX::XMVectorGetY   directxmathvector.inl:418
namespace f4m_14018a3b0 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float unk04;
};

float DirectX_XMVectorGetY(C* self)
{
    return self->unk04;
}
}   // namespace f4m_14018a3b0

// @f4 0x14018a3b0
// DirectX::XMVectorGetZ   directxmathvector.inl:432
namespace f4m_14018a3c0 {
// Returns the float stored at offset 0x08 of the object.
float DirectX_XMVectorGetZ(float* self)
{
    return self[2];
}
}   // namespace f4m_14018a3c0

// @f4 0x14018a3c0
// DirectX::XMVectorMultiplyAdd   directxmathvector.inl:2932
namespace f4m_14018a3d0 {
// Reasoned: a * b + c on four floats.
__m128 DirectX_XMVectorMultiplyAdd(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_add_ps(_mm_mul_ps(a, b), c);
}
}   // namespace f4m_14018a3d0

// @f4 0x14018a3d0
// DirectX::XMVectorNegate   directxmathvector.inl:2708
namespace f4m_14018a3e0 {
__m128 DirectX_XMVectorNegate(const __m128* value) {
    return _mm_sub_ps(_mm_setzero_ps(), *value);
}
}   // namespace f4m_14018a3e0

// @f4 0x14018a3e0
// DirectX::XMVectorNegativeMultiplySubtract   directxmathvector.inl:2988
namespace f4m_14018a3f0 {
// Reasoned: c - a * b on four floats.
__m128 DirectX_XMVectorNegativeMultiplySubtract(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_sub_ps(c, _mm_mul_ps(a, b));
}
}   // namespace f4m_14018a3f0

// @f4 0x14018a3f0
// DirectX::XMVectorOrInt   directxmathvector.inl:2624
namespace f4m_14018a400 {
// Bitwise-ors two 128-bit values and returns the result.
// src: reasoned name

__m128i VectorOr_14018a400(const __m128i* left, const __m128i* right)
{
    return _mm_or_si128(_mm_load_si128(left), _mm_load_si128(right));
}
}   // namespace f4m_14018a400

// @f4 0x14018a400
// DirectX::XMVectorSelect   directxmathvector.inl:1431
namespace f4m_14018a410 {
// Lane select: the second value's bits where the mask is set, the first value's elsewhere.
__m128 DirectX_XMVectorSelect(const __m128& a_first, const __m128& a_second, const __m128& a_mask)
{
	return _mm_or_ps(_mm_andnot_ps(a_mask, a_first), _mm_and_ps(a_second, a_mask));
}
}   // namespace f4m_14018a410

// @f4 0x14018a420
// DirectX::XMVectorSplatW   directxmathvector.inl:273
namespace f4m_14018a430 {
__m128 DirectX_XMVectorSplatW(const __m128* value)
{
    __m128 components = *value;
    return _mm_shuffle_ps(components, components, _MM_SHUFFLE(3, 3, 3, 3));
}
}   // namespace f4m_14018a430

// @f4 0x14018a430
// hknpCollisionResult::asRayCast   hknpcollisionresult.inl:60
namespace f4m_14018a440 {
// Returns the object itself.
void* hknpCollisionResult_asRayCast(void* self) { return self; }
}   // namespace f4m_14018a440

// @f4 0x14018a440
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_14018a450 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a450 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_14018a450* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a450

// @f4 0x14018a460
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_14018a470 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a470 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_14018a470* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a470

// @f4 0x14018a480
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_14018a490 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_3(Owner_14018a490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a490

// @f4 0x14018a4a0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_14018a4b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a4b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_4(Owner_14018a4b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a4b0

// @f4 0x14018a4c0
// BSTArray<BGSDecalEmitter *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14018a4d0 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_end(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_14018a4d0

// @f4 0x14018a4f0
// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14018a500 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14018a500

// @f4 0x14018a520
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14018a530 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_3(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14018a530

// @f4 0x14018a550
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_14018a560 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_4(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14018a560

// @f4 0x14018a580
// hknpRayCastQueryResult::getBodyId   hknpcollisionresult.inl:105
namespace f4m_14018a590 {
// hknpRayCastQueryResult_getBodyId: returns the 32-bit handle at +0x40 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14018a590 {
    Handle_14018a590(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14018a590 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t handle;  // 40

    Handle_14018a590 hknpRayCastQueryResult_getBodyId();
};

Handle_14018a590 Object_14018a590::hknpRayCastQueryResult_getBodyId()
{
    return Handle_14018a590(handle);
}
}   // namespace f4m_14018a590

// @f4 0x14018a590
// hknpRayCastQueryResult::getPosition   hknpcollisionresult.inl:77
namespace f4m_14018a5a0 {
// Returns the object itself.
void* hknpRayCastQueryResult_getPosition(void* self) { return self; }
}   // namespace f4m_14018a5a0

// @f4 0x14018a5a0
// NiPointer<BSTempEffect>::getPtr   nismartpointer.h:191
namespace f4m_14018a5b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14018a5b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_getPtr(Owner_14018a5b0* p) { return p->value; }
}   // namespace f4m_14018a5b0

// @f4 0x14018a5b0
// hknpRayCastQueryResult::getSurfaceNormal   hknpcollisionresult.inl:82
namespace f4m_14018a5c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* hknpRayCastQueryResult_getSurfaceNormal(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14018a5c0

// @f4 0x1429ad840
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ad850 {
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
}   // namespace f4m_1429ad850

// @f4 0x1429ad870
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ad880 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ad880

// @f4 0x1429ad880
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429ad890 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429ad890()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429ad890

// @f4 0x1429ad8d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ad8e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ad8e0

// @f4 0x1429ad8e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429ad8f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ad8f0

// @f4 0x1429ad8f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ad900 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ad900

// @f4 0x1429ad900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429ad910 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ad910

// @f4 0x1429ad910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ad920 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429ad920

// @f4 0x1429ad920
// `dynamic initializer for 'BGSDecalManager::bAllowDecalsOnAlpha''   bgsdecalmanager.cpp:106
namespace f4m_1429ad930 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bAllowDecalsOnAlpha;   // INISetting "bAllowDecalsOnAlpha:Decals"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bAllowDecalsOnAlpha();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowDecalsOnAlpha:Decals": registers it with the INISettingCollection.
// src: STRING "bAllowDecalsOnAlpha:Decals" (the key of the setting at BGSDecalManager_bAllowDecalsOnAlpha)
void InitINISetting_bAllowDecalsOnAlpha_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&BGSDecalManager_bAllowDecalsOnAlpha);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAllowDecalsOnAlpha);
}
}   // namespace f4m_1429ad930

// @f4 0x1429ad980
// `dynamic initializer for 'BGSDecalManager::bDecalMultithreaded''   bgsdecalmanager.cpp:102
namespace f4m_1429ad990 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bDecalMultithreaded;   // INISetting "bDecalMultithreaded:Decals"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bDecalMultithreaded();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecalMultithreaded:Decals": registers it with the INISettingCollection.
// src: STRING "bDecalMultithreaded:Decals" (the key of the setting at BGSDecalManager_bDecalMultithreaded)
void InitINISetting_bDecalMultithreaded_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&BGSDecalManager_bDecalMultithreaded);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDecalMultithreaded);
}
}   // namespace f4m_1429ad990

// @f4 0x1429ad9e0
// `dynamic initializer for 'BGSDecalManager::bDecals''   bgsdecalmanager.cpp:103
namespace f4m_1429ad9f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bDecals;   // INISetting "bDecals:Decals"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bDecals();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bDecals:Decals" (the key of the setting at BGSDecalManager_bDecals)
void InitINISetting_bDecals_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&BGSDecalManager_bDecals);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDecals);
}
}   // namespace f4m_1429ad9f0

// @f4 0x1429ada40
// `dynamic initializer for 'BGSDecalManager::bForceAllDecals''   bgsdecalmanager.cpp:105
namespace f4m_1429ada50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bForceAllDecals;   // INISetting "bForceAllDecals:Decals"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bForceAllDecals();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceAllDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bForceAllDecals:Decals" (the key of the setting at BGSDecalManager_bForceAllDecals)
void InitINISetting_bForceAllDecals_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&BGSDecalManager_bForceAllDecals);
    etMemContextS = uiSaved;
    atexit_f(destroy_bForceAllDecals);
}
}   // namespace f4m_1429ada50

// @f4 0x1429adaa0
// `dynamic initializer for 'BGSDecalManager::bSkinnedDecals''   bgsdecalmanager.cpp:104
namespace f4m_1429adab0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bSkinnedDecals;   // INISetting "bSkinnedDecals:Decals"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bSkinnedDecals();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSkinnedDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bSkinnedDecals:Decals" (the key of the setting at BGSDecalManager_bSkinnedDecals)
void InitINISetting_bSkinnedDecals_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&BGSDecalManager_bSkinnedDecals);
    etMemContextS = uiSaved;
    atexit_f(destroy_bSkinnedDecals);
}
}   // namespace f4m_1429adab0

// @f4 0x1429adb00
// `dynamic initializer for 'BGSDecalManager::fDecalLifetime''   bgsdecalmanager.cpp:87
namespace f4m_1429adb10 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting BGSDecalManager_fDecalLifetime;
void DestroyINISetting_fDecalLifetime_Display();
int atexit_f(void (*apFunc)());

// src: STRING "fDecalLifetime:Display"
void InitINISetting_fDecalLifetime_Display()
{
    INISettingCollection::Register(&BGSDecalManager_fDecalLifetime, 30.0f);
    atexit_f(DestroyINISetting_fDecalLifetime_Display);
}
}   // namespace f4m_1429adb10

// @f4 0x1429adb70
// `dynamic initializer for 'BGSDecalManager::iMaxDecals''   bgsdecalmanager.cpp:90
namespace f4m_1429adb80 {
struct Setting;

struct INIPrefSettingCollection
{
    virtual ~INIPrefSettingCollection();
    virtual void Register(Setting& setting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern Setting BGSDecalManager_iMaxDecals;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void destroy_iMaxDecals();
int32_t atexit_f(void (*cleanup)());

struct AllocationContext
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

int32_t init_iMaxDecals()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->Register(BGSDecalManager_iMaxDecals);
    context.Leave();
    return atexit_f(destroy_iMaxDecals);
}
}   // namespace f4m_1429adb80

// @f4 0x1429adbd0
// `dynamic initializer for 'BGSDecalManager::iMaxDecalsPerFrame''   bgsdecalmanager.cpp:88
namespace f4m_1429adbe0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting BGSDecalManager_iMaxDecalsPerFrame;   // INIPrefSetting "iMaxDecalsPerFrame:Display"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void destroy_iMaxDecalsPerFrame();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxDecalsPerFrame:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxDecalsPerFrame:Display" (the key of the setting at BGSDecalManager_iMaxDecalsPerFrame)
void InitINIPrefSetting_iMaxDecalsPerFrame_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BGSDecalManager_iMaxDecalsPerFrame);
    etMemContextS = uiSaved;
    atexit_f(destroy_iMaxDecalsPerFrame);
}
}   // namespace f4m_1429adbe0

// @f4 0x1429adc30
// `dynamic initializer for 'BGSDecalManager::iMaxSkinDecalPerActor''   bgsdecalmanager.cpp:91
namespace f4m_1429adc40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting BGSDecalManager_iMaxSkinDecalPerActor;   // INISetting "uMaxSkinDecalPerActor:Decals"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_iMaxSkinDecalPerActor();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxSkinDecalPerActor:Decals": registers it with the INISettingCollection.
// src: STRING "uMaxSkinDecalPerActor:Decals" (the key of the setting at BGSDecalManager_iMaxSkinDecalPerActor)
void InitINISetting_uMaxSkinDecalPerActor_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&BGSDecalManager_iMaxSkinDecalPerActor);
    etMemContextS = uiSaved;
    atexit_f(destroy_iMaxSkinDecalPerActor);
}
}   // namespace f4m_1429adc40

// @f4 0x1429adc90
// `dynamic initializer for 'BGSDecalManager::iMaxSkinDecals''   bgsdecalmanager.cpp:100
namespace f4m_1429adca0 {
extern __declspec(thread) int32_t etMemContextS;
struct RegistryEntry;
extern RegistryEntry BGSDecalManager_iMaxSkinDecals;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* SettingT_pCollection_2;

void SettingT_InitCollection_2();
void destroy_iMaxSkinDecals();
int atexit_f(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

int init_iMaxSkinDecals()
{
    AllocationContextScope context;
    context.Enter(0x63);
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&BGSDecalManager_iMaxSkinDecals);
    context.Leave();
    return atexit_f(destroy_iMaxSkinDecals);
}
}   // namespace f4m_1429adca0

// @f4 0x1429adcf0
// `dynamic initializer for 'BGSDecalManager::iMaxSkinDecalsPerFrame''   bgsdecalmanager.cpp:89
namespace f4m_1429add00 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Open();
    virtual void Insert(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern IniSetting BGSDecalManager_iMaxSkinDecalsPerFrame;
extern IniSettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void destroy_iMaxSkinDecalsPerFrame();
int atexit_f(void (*cleanup)());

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

int init_iMaxSkinDecalsPerFrame()
{
    AllocationContextScope allocation;
    allocation.Enter(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->Insert(&BGSDecalManager_iMaxSkinDecalsPerFrame);
    allocation.Leave();
    return atexit_f(destroy_iMaxSkinDecalsPerFrame);
}
}   // namespace f4m_1429add00

// @f4 0x1429add50
// `dynamic initializer for '`anonymous namespace'::BSTempEffectScreenSpaceDecal::ms_RTTI''   bgsdecalmanager.cpp:379
namespace f4m_1429add60 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t DAT_1458d45f0;
extern uint8_t BSTempEffect_ms_RTTI;
}

// src: string BSTempEffectScreenSpaceDecal; registers this Gamebryo type.
void RegisterType_BSTempEffectScreenSpaceDecal()
{
    NiRTTI_ctor(&DAT_1458d45f0, "BSTempEffectScreenSpaceDecal", &BSTempEffect_ms_RTTI);
}
}   // namespace f4m_1429add60

// @f4 0x1429add70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429add80 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429add80

// @f4 0x1429add90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429adda0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429adda0

// @f4 0x1429addb0
// `anonymous namespace'::`dynamic initializer for 'DecalDataLock''   bgsdecalmanager.cpp:943
namespace f4m_1429addc0 {
extern unsigned char DAT_1458d4600[];
extern unsigned char destroy_DecalDataLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_DecalDataLock()
{
    InitializeCriticalSection(&DAT_1458d4600);
    atexit_f((void (*)())&destroy_DecalDataLock);
}
}   // namespace f4m_1429addc0

// @f4 0x1429adde0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429addf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429addf0

// @f4 0x1429addf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ade00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ade00

// @f4 0x1429ade10
// `dynamic initializer for 'fDecalLODStart''   bgsdecalmanager.cpp:107
namespace f4m_1429ade20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fDecalLODStart_f;
void DestroyINISetting_fDecalLOD0_Display();
int atexit_f(void (*apFunc)());

// src: STRING "fDecalLOD0:Display"
void InitINISetting_fDecalLOD0_Display()
{
    INISettingCollection::Register(&fDecalLODStart_f, 800.0f);
    atexit_f(DestroyINISetting_fDecalLOD0_Display);
}
}   // namespace f4m_1429ade20

// @f4 0x1429ade80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ade90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ade90

// @f4 0x1429adea0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429adeb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429adeb0

// @f4 0x1429adec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aded0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aded0

// @f4 0x1429ae020
// `dynamic initializer for 'sDecalTempEffectFactory''   bgsdecalmanager.cpp:382
namespace f4m_1429ae030 {
extern unsigned char sDecalTempEffectFactory_f[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDecalTempEffectFactory();

void init_sDecalTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(2, sDecalTempEffectFactory_f);
    atexit_f(destroy_sDecalTempEffectFactory);
}
}   // namespace f4m_1429ae030

// @f4 0x1429ae050
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ae060 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4644;
extern "C" float DAT_1458d4648;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4644 = v;
    DAT_1458d4648 = v;
}
}   // namespace f4m_1429ae060

// @f4 0x1429ae080
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ae090 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4634;
extern "C" float DAT_1458d4638;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4634 = v;
    DAT_1458d4638 = v;
}
}   // namespace f4m_1429ae090

// @f4 0x142b58930
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b58940 {
class BSHandleRefObject142b58940 {
public:
    virtual ~BSHandleRefObject142b58940();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58940 {
    BSHandleRefObject142b58940* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58940 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58940()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58940* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58940* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58940

// @f4 0x142b58990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b589a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b589a0

// @f4 0x142b589a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b589b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b589b0

// @f4 0x142b589b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b589c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b589c0

// @f4 0x142b589c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b589d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b589d0

// @f4 0x142b589d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b589e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b589e0

// @f4 0x142b589e0
// `dynamic atexit destructor for 'BGSDecalManager::bAllowDecalsOnAlpha''
namespace f4m_142b589f0 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAllowDecalsOnAlpha:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bAllowDecalsOnAlpha;

// Exit-time destructor of the INI setting "bAllowDecalsOnAlpha:Decals".  src: STRING "bAllowDecalsOnAlpha:Decals" (the setting's key)
void DestroyINISetting_bAllowDecalsOnAlpha_Decals()
{
    BGSDecalManager_bAllowDecalsOnAlpha.~SettingT();
}
}   // namespace f4m_142b589f0

// @f4 0x142b58a20
// `dynamic atexit destructor for 'BGSDecalManager::bDecalMultithreaded''
namespace f4m_142b58a30 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDecalMultithreaded:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bDecalMultithreaded;

// Exit-time destructor of the INI setting "bDecalMultithreaded:Decals".  src: STRING "bDecalMultithreaded:Decals" (the setting's key)
void DestroyINISetting_bDecalMultithreaded_Decals()
{
    BGSDecalManager_bDecalMultithreaded.~SettingT();
}
}   // namespace f4m_142b58a30

// @f4 0x142b58a60
// `dynamic atexit destructor for 'BGSDecalManager::bDecals''
namespace f4m_142b58a70 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bDecals;

// Exit-time destructor of the INI setting "bDecals:Decals".  src: STRING "bDecals:Decals" (the setting's key)
void DestroyINISetting_bDecals_Decals()
{
    BGSDecalManager_bDecals.~SettingT();
}
}   // namespace f4m_142b58a70

// @f4 0x142b58aa0
// `dynamic atexit destructor for 'BGSDecalManager::bForceAllDecals''
namespace f4m_142b58ab0 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceAllDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bForceAllDecals;

// Exit-time destructor of the INI setting "bForceAllDecals:Decals".  src: STRING "bForceAllDecals:Decals" (the setting's key)
void DestroyINISetting_bForceAllDecals_Decals()
{
    BGSDecalManager_bForceAllDecals.~SettingT();
}
}   // namespace f4m_142b58ab0

// @f4 0x142b58ae0
// `dynamic atexit destructor for 'BGSDecalManager::bSkinnedDecals''
namespace f4m_142b58af0 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bSkinnedDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bSkinnedDecals;

// Exit-time destructor of the INI setting "bSkinnedDecals:Decals".  src: STRING "bSkinnedDecals:Decals" (the setting's key)
void DestroyINISetting_bSkinnedDecals_Decals()
{
    BGSDecalManager_bSkinnedDecals.~SettingT();
}
}   // namespace f4m_142b58af0

// @f4 0x142b58b20
// `dynamic atexit destructor for 'BGSDecalManager::fDecalLifetime''
namespace f4m_142b58b30 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDecalLifetime:Display".
extern SettingT<INISettingCollection> BGSDecalManager_fDecalLifetime;

// Exit-time destructor of the INI setting "fDecalLifetime:Display".  src: STRING "fDecalLifetime:Display" (the setting's key)
void DestroyINISetting_fDecalLifetime_Display()
{
    BGSDecalManager_fDecalLifetime.~SettingT();
}
}   // namespace f4m_142b58b30

// @f4 0x142b58b60
// `dynamic atexit destructor for 'BGSDecalManager::iMaxDecals''
namespace f4m_142b58b70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "uMaxDecals:Decals" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxDecals;

void SettingDestructor_uMaxDecals_Decals()
{
    BGSDecalManager_iMaxDecals = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSDecalManager_iMaxDecals);

    Setting_dtor(&BGSDecalManager_iMaxDecals);
}
}   // namespace f4m_142b58b70

// @f4 0x142b58ba0
// `dynamic atexit destructor for 'BGSDecalManager::iMaxDecalsPerFrame''
namespace f4m_142b58bb0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxDecalsPerFrame;

void SettingDestructor_iMaxDecalsPerFrame_Display()
{
    BGSDecalManager_iMaxDecalsPerFrame = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSDecalManager_iMaxDecalsPerFrame);

    Setting_dtor(&BGSDecalManager_iMaxDecalsPerFrame);
}
}   // namespace f4m_142b58bb0

// @f4 0x142b58be0
// `dynamic atexit destructor for 'BGSDecalManager::iMaxSkinDecalPerActor''
namespace f4m_142b58bf0 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxSkinDecalPerActor:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecalPerActor;

// Exit-time destructor of the INI setting "uMaxSkinDecalPerActor:Decals".  src: STRING "uMaxSkinDecalPerActor:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecalPerActor_Decals()
{
    BGSDecalManager_iMaxSkinDecalPerActor.~SettingT();
}
}   // namespace f4m_142b58bf0

// @f4 0x142b58c20
// `dynamic atexit destructor for 'BGSDecalManager::iMaxSkinDecals''
namespace f4m_142b58c30 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxSkinDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecals;

// Exit-time destructor of the INI setting "uMaxSkinDecals:Decals".  src: STRING "uMaxSkinDecals:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecals_Decals()
{
    BGSDecalManager_iMaxSkinDecals.~SettingT();
}
}   // namespace f4m_142b58c30

// @f4 0x142b58c60
// `dynamic atexit destructor for 'BGSDecalManager::iMaxSkinDecalsPerFrame''
namespace f4m_142b58c70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxSkinDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxSkinDecalsPerFrame;

void SettingDestructor_iMaxSkinDecalsPerFrame_Display()
{
    BGSDecalManager_iMaxSkinDecalsPerFrame = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSDecalManager_iMaxSkinDecalsPerFrame);

    Setting_dtor(&BGSDecalManager_iMaxSkinDecalsPerFrame);
}
}   // namespace f4m_142b58c70

// @f4 0x142b58ca0
// `anonymous namespace'::`dynamic atexit destructor for 'DecalDataLock''
namespace f4m_142b58cb0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1458d4600;

void destroy_DecalDataLock_2()
{
    DeleteCriticalSection(&DAT_1458d4600);
}
}   // namespace f4m_142b58cb0

// @f4 0x142b58cb0
// `dynamic atexit destructor for 'fDecalLODStart''
namespace f4m_142b58cc0 {
class Setting;

void SettingT_InitCollection_2();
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

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDecalLOD0:Display".
extern SettingT<INISettingCollection> fDecalLODStart_f;

// Exit-time destructor of the INI setting "fDecalLOD0:Display".  src: STRING "fDecalLOD0:Display" (the setting's key)
void DestroyINISetting_fDecalLOD0_Display()
{
    fDecalLODStart_f.~SettingT();
}
}   // namespace f4m_142b58cc0

// @f4 0x142b58db0
// `dynamic atexit destructor for 'sDecalTempEffectFactory''
namespace f4m_142b58dc0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142c5b700[];
extern void* sDecalTempEffectFactory_f;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* destroy_sDecalTempEffectFactory()
{
    sDecalTempEffectFactory_f = DAT_142c5b700;
    ITempEffectFactory_UnregisterFactory(2);
    sDecalTempEffectFactory_f = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142b58dc0
