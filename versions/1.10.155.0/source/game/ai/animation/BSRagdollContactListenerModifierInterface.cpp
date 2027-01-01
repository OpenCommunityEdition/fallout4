#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "NiObject.h"
#include <atomic>
#include "MemoryManager.h"
#include "havok_base.h"
#include <cstdlib>
#include <cstring>

// @f4 0x140f9bc70
// BSRagdollContactListenerModifierInterface::BSRagdollContactListenerModifierInterface   bsragdollcontactlistenermodifierinterface.cpp:205
namespace f4m_140f9bc80 {
class BSRagdollContactListenerModifierInterface;

extern BSRagdollContactListenerModifierInterface* DAT_1459d6e08;
extern const void* DAT_142d51c18[];

class BSIRagdollContactListenerModifierSingleton {
public:
    const void* const* vtable;

    BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_ctor();
};

struct SingletonRegistration {
    void Register();
};

// Class names: src: RTTI (vtables stored by this constructor and its base constructor).
class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton,
                                                  public SingletonRegistration {
public:
    BSRagdollContactListenerModifierInterface* BSRagdollContactListenerModifierInterface_ctor();
};

// Publishes the object that owns this registration as the singleton instance.
inline void SingletonRegistration::Register()
{
    DAT_1459d6e08 = static_cast<BSRagdollContactListenerModifierInterface*>(this);
}

// Constructs the interface: base part, singleton registration, then the vtable.
BSRagdollContactListenerModifierInterface* BSRagdollContactListenerModifierInterface::BSRagdollContactListenerModifierInterface_ctor()
{
    BSIRagdollContactListenerModifierSingleton_ctor();
    Register();
    vtable = DAT_142d51c18;
    return this;
}
}   // namespace f4m_140f9bc80

// @f4 0x140f9bcf0
// BSRagdollContactListenerModifierInterface::KillSDM   bsragdollcontactlistenermodifierinterface.cpp:291
namespace f4m_140f9bd00 {
// src: PC_PDB_2019 0x140f9bd00
// static void BSRagdollContactListenerModifierInterface::KillSDM()
// (Game/AI/Animation/BSRagdollContactListenerModifierInterface.cpp): forgets the modifier singleton, destroys the
// instance in its static buffer, and clears the contact listener data.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            T* items = (T*)this->GetBuffer();
            unsigned int count = this->size;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// Per-contact listener data (anonymous namespace in the original; destructor ContactListenerData_dtor).
struct ContactListenerData140f9bd00
{
    ~ContactListenerData140f9bd00() { ContactListenerData_dtor(); }
    void ContactListenerData_dtor();

    char data[0x58];
};

extern BSTSmallArray<ContactListenerData140f9bd00, 20> DAT_1437b1e70;   // ContactListenerDataA

// src: PC_PDB_2019 (BSIRagdollContactListenerModifierSingleton)
class BSIRagdollContactListenerModifierSingleton
{
public:
    virtual ~BSIRagdollContactListenerModifierSingleton();
};

extern BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_pInstanceS;   // the registered modifier

class BSRagdollContactListenerModifierInterface;
extern BSRagdollContactListenerModifierInterface* DAT_1459d6e08;      // pinstanceS

// src: PC_PDB_2019 (BSRagdollContactListenerModifierInterface)
class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton
{
public:
    static void KillSDM();

    void* pSingletonSDM;   // 08 (BSTSingletonSDM part)
};

void BSRagdollContactListenerModifierInterface::KillSDM()
{
    BSIRagdollContactListenerModifierSingleton_pInstanceS = 0;
    if (DAT_1459d6e08) {
        DAT_1459d6e08->~BSRagdollContactListenerModifierInterface();
        DAT_1459d6e08 = 0;
    }
    DAT_1437b1e70.Clear(true);
}
}   // namespace f4m_140f9bd00

// @f4 0x140f9bda0
// BSRagdollContactListenerModifierInterface::ProcessQueue   bsragdollcontactlistenermodifierinterface.cpp:279
namespace f4m_140f9bdb0 {
// Does nothing (an empty override or callback).
void BSRagdollContactListenerModifierInterface_ProcessQueue()
{
}
}   // namespace f4m_140f9bdb0

// @f4 0x140f9bdb0
// BSRagdollContactListenerModifierInterface::ReleaseRagdoll   bsragdollcontactlistenermodifierinterface.cpp:303
namespace f4m_140f9bdc0 {
// Types the shared headers do not carry yet.  src: PC_PDB_2019 (class names and layouts).

class NiAVObject;
class bhkPhysicsSystem;

// The arena the ragdoll set's nodes come from.  src: PC_PDB_2019
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* m_pScrap;
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apBlock) const;
};

// One node of the set's tree: six subtree links, the six entries they bound (the seventh holds the upper key)
// and the entry count.  src: PC_PDB_2019 (BSTScrapSet<bhkPhysicsSystem*>::Entry, node stride 0x80)
struct RagdollSetNode {
    RagdollSetNode* m_apSubtree[6];
    bhkPhysicsSystem* m_apEntry[7];
    unsigned int m_uiEntryCount;
    unsigned int m_uiDepth;
    RagdollSetNode* m_pNextNode;
    void* m_pSpare;
};

// The physics systems whose ragdoll is still referenced by something else than the object being released.
// src: PC_PDB_2019 (BSTScrapSet<bhkPhysicsSystem*>)
class BSTScrapSet {
public:
    BSTScrapSet() : m_uiSize(0), m_uiUnits(6), m_pRoot(0), m_pNodes(0) {
        RagdollSetNode* pNewNode = static_cast<RagdollSetNode*>(m_alloc.Allocate(sizeof(RagdollSetNode)));
        pNewNode->m_uiEntryCount = 0;
        pNewNode->m_apEntry[0] = 0;
        m_pRoot = pNewNode;
    }

    bool Contains(bhkPhysicsSystem* apSystem) const;
    void Add(bhkPhysicsSystem* apSystem);

    BSTObjectArenaScrapAlloc m_alloc;
    unsigned int m_uiSize;
    unsigned int m_uiUnits;
    RagdollSetNode* m_pRoot;
    RagdollSetNode* m_pNodes;
};

// One registered contact listener.  src: PC_PDB_2019 (element stride 0x58)
struct ContactListenerData {
    bhkPhysicsSystem* pPhysicsSystem;
    NiAVObject* pObject;
};

// Helpers of this translation unit that the shared map does not bind yet.
bool BSVisit_TraverseScenegraphNPCollision(NiAVObject* apObject, void* apFunctor);
bool BSTArray_ConditionalRemove(void* apArray, void* apPredicate, bool abMoveUp);
void BSTBTreePolicy_dtor(void* apSet);

// Visitor that files one ragdoll physics system into the set being released.
struct CollectPhysicsSystem {
    void operator()(bhkPhysicsSystem* apSystem) const { pSet->Add(apSystem); }

    BSTScrapSet* pSet;
};

// Predicate that drops the listener entries of the released object whose physics system has not been collected.
struct RemoveReleasedListener {
    bool operator()(ContactListenerData& arData) const {
        if (arData.pObject != pObject)
            return false;
        if (pSet->Contains(arData.pPhysicsSystem))
            return false;
        *pReleased = true;
        return true;
    }

    bool* pReleased;
    BSTScrapSet* pSet;
    NiAVObject* pObject;
};

class BSRagdollContactListenerModifierInterface {
public:
    static bool ReleaseRagdoll(NiAVObject* ap3d);
};

extern char DAT_1437b1e70;
extern BSSpinLock DAT_145ad6af0;

// src: PC_PDB_2019 0x140f9bdc0
bool BSRagdollContactListenerModifierInterface::ReleaseRagdoll(NiAVObject* ap3d)
{
    bool releasedRagdoll = false;

    // Collect every ragdoll physics system the object still has.
    BSTScrapSet physicsSystemSet;
    CollectPhysicsSystem collectSystem;
    collectSystem.pSet = &physicsSystemSet;
    BSVisit_TraverseScenegraphNPCollision(ap3d, &collectSystem);

    // The object itself leaves the listener list; its ragdoll is released once no collected system survives.
    bool bReleasedRagdoll;
    {
        DAT_145ad6af0.Lock();
        RemoveReleasedListener removeListener;
        removeListener.pReleased = &releasedRagdoll;
        removeListener.pSet = &physicsSystemSet;
        removeListener.pObject = ap3d;
        BSTArray_ConditionalRemove(&DAT_1437b1e70, &removeListener, false);
        bReleasedRagdoll = releasedRagdoll;
        DAT_145ad6af0.Unlock();
    }

    BSTBTreePolicy_dtor(&physicsSystemSet);
    return bReleasedRagdoll;
}
}   // namespace f4m_140f9bdc0

// @f4 0x140f9c360
// BSRagdollContactListenerModifierInterface::ShouldBodiesCollideImpl   bsragdollcontactlistenermodifierinterface.cpp:285
namespace f4m_140f9c370 {
// Reasoned: whether two ids differ in their high 16 bits (the owner is not used).
struct FUN_140f9c370_Owner
{
    bool BSRagdollContactListenerModifierInterface_ShouldBodiesCollideImpl(uint32_t a, uint32_t b) const;
};

bool FUN_140f9c370_Owner::BSRagdollContactListenerModifierInterface_ShouldBodiesCollideImpl(uint32_t a, uint32_t b) const
{
    return ((a ^ b) & 0xFFFF0000) != 0;
}
}   // namespace f4m_140f9c370

// @f4 0x140f9c380
// `anonymous namespace'::ShouldBodiesCollide   bsragdollcontactlistenermodifierinterface.cpp:64
namespace f4m_140f9c390 {
struct hknpBody;
struct bhkNPCollisionObject { char pad[0x10]; void* node; };
struct BSFadeNode;
struct TESObjectREFR;
struct ExtraDataList;
struct BSPointerHandle_TESObjectREFR { uint32_t m0; };

extern "C" {
bhkNPCollisionObject* bhkNPCollisionObject_Getbhk(const hknpBody& body);
bool bhkNPCollisionObject_IsTrigger(const bhkNPCollisionObject* object);
BSFadeNode* BSFadeNode_FindParentFadeNode(void* node);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(void* node);
bool ExtraDataList_HasExtra(const ExtraDataList* list, uint8_t index);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* out);
void* ExtraDataList_GetItemDropper(const ExtraDataList* list, uint32_t* out);
}

// src: PC_PDB_2019 0x140f9c390
bool ShouldBodiesCollide(const hknpBody& arRagdollBody, const hknpBody& arOtherBody)
{
    bhkNPCollisionObject* bhk1 = bhkNPCollisionObject_Getbhk(arRagdollBody);
    bhkNPCollisionObject* bhk2 = bhkNPCollisionObject_Getbhk(arOtherBody);
    BSFadeNode* fade1 = bhk1 ? BSFadeNode_FindParentFadeNode(bhk1->node) : 0;
    BSFadeNode* fade2 = bhk2 ? BSFadeNode_FindParentFadeNode(bhk2->node) : 0;
    bool result = true;
    if (fade1 && fade2 && fade1 == fade2) {
        result = false;
    } else if (bhk2 && bhkNPCollisionObject_IsTrigger(bhk2)) {
        result = false;
    } else {
        TESObjectREFR* ref1 = TESObjectREFR_FindReferenceFor3D(fade1);
        TESObjectREFR* ref2 = TESObjectREFR_FindReferenceFor3D(fade2);
        if (!ref1 || !ref2 || ref2 == ref1) {
        } else if (!ExtraDataList_HasExtra(*(ExtraDataList**)((uint8_t*)ref2 + 0x100), 0x38)) {
        } else {
            ExtraDataList* extra2 = *(ExtraDataList**)((uint8_t*)ref2 + 0x100);
            uint32_t h1[2]; uint32_t h2[2];
            uint32_t* p1 = (uint32_t*)TESObjectREFR_GetHandle(ref1, h1);
            uint32_t* p2 = (uint32_t*)ExtraDataList_GetItemDropper(extra2, h2);
            result = *p2 != *p1;
        }
    }
    return result;
}
}   // namespace f4m_140f9c390

// @f4 0x140f9c490
// `anonymous namespace'::onManifoldEvent   bsragdollcontactlistenermodifierinterface.cpp:89
namespace f4m_140f9c4a0 {
// src: PC_PDB_2019 0x140f9c4a0 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class bhkPhysicsSystem;
class hknpBody;
class hknpWorld;
class hknpRagdoll;
struct hknpBinaryBodyEvent;
struct hknpManifoldProcessedEvent;
struct hknpMotionManager;
struct hknpPhysicsSystemData;
struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;

// src: PDB 1.10.155
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

namespace BSContainer
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() {}
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
};

// src: PDB 1.10.155
class hknpBody
{
public:
    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x90 - 0x48];
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
public:
    template <int TMode>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (TMode)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (TMode)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155
class hknpWorld
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155
class hkCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

// src: PDB 1.10.155
struct hknpEvent : public hkCommand
{
    const hknpBinaryBodyEvent& asBinaryBodyEvent() const { return *reinterpret_cast<const hknpBinaryBodyEvent*>(this); }
    const hknpManifoldProcessedEvent& asManifoldProcessedEvent() const { return *reinterpret_cast<const hknpManifoldProcessedEvent*>(this); }
};

// src: PDB 1.10.155
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];
};

// src: PDB 1.10.155
struct hknpEventHandlerInput
{
    hknpBodyId getThisBody(const hknpBinaryBodyEvent& event) const { return event.m_bodyIds[m_bodiesAreReversed]; }
    hknpBodyId getOtherBody(const hknpBinaryBodyEvent& event) const { return event.m_bodyIds[1 - m_bodiesAreReversed]; }

    hknpWorld* m_world;
    uint8_t unknown008[0x18];
    unsigned int m_bodiesAreReversed;
    uint8_t unknown024[0x28 - 0x24];
};

// src: PDB 1.10.155
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    uint8_t unknown008[0x10 - 0x8];
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155
struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    void getManifold(const hknpWorld& arWorld, hkcdManifold4& arManifold) const;

    uint8_t unknown010[0x30 - 0x10];
    hkcdManifold4 m_manifold;
};

// src: PDB 1.10.155
class hknpPhysicsSystem
{
public:
    uint8_t unknown000[0x10];
    hkRefPtr<hknpPhysicsSystemData const> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    uint8_t unknown030[0x40 - 0x30];
};

// src: PDB 1.10.155
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    uint8_t unknown040[0x58 - 0x40];
};

// src: PDB 1.10.155
class BSRagdollContactListenerModifier
{
public:
    uint8_t unknown000[0x70];
    hkBool m_throwEvent;
    uint8_t unknown071[0x78 - 0x71];
};

// src: PDB 1.10.155
class hkBitField
{
public:
    uint8_t unknown000[0x18];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// [&systemContainsBody, ragdollBodyId](const NiPointer<bhkPhysicsSystem>& arspPhysicsSystem) -> BSContainer::ForEachResult
// The function is `anonymous namespace'::onManifoldEvent.
// src: PDB 1.10.155 (the closure class, its captures and its call operator)
class lambda_0290a2ceee75dec5baaa9e9fad7fd72e
{
public:
    lambda_0290a2ceee75dec5baaa9e9fad7fd72e(bool& _SystemContainsBody, const hknpBodyId& _RagdollBodyId)
        : systemContainsBody(_SystemContainsBody), ragdollBodyId(_RagdollBodyId)
    {
    }

    bool& systemContainsBody;
    const hknpBodyId ragdollBodyId;

    BSContainer::ForEachResult operator()(const NiPointer<bhkPhysicsSystem>& arspPhysicsSystem) const;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the member)
template <class TSetLookup, class TSetStored>
struct BSTSetKeyValuePolicy
{
    TSetLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value policy base, pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TTableAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TTableAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TTableAllocator, unsigned int CHUNK>
class BSTScatterTable;

// src: PDB 1.10.155 (BSTSetBase's nested class template SetForEachConstShimFunctor: the member, the constructor with
// its parameter, the call operator); declared at namespace scope because the scatter table's placeholder member that
// takes it is declared before the set template can be complete
template <class TFunctor>
class SetForEachConstShimFunctor
{
public:
    SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const NiPointer<bhkPhysicsSystem>&, const NiPointer<bhkPhysicsSystem>&) const;

    const TFunctor& rFunctor;
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TSetLookup, template <class> class TSetHashPolicy, template <class> class TSetAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TSetLookup, TSetLookup, BSTSetKeyValuePolicy, TSetHashPolicy, TSetAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and ForEach)
template <class TSetTraits>
class BSTSetBase : public TSetTraits, protected TSetTraits::TableType
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        this->BSTScatterTableBase_ForEachImpl(SetForEachConstShimFunctor<TFunctor>(arFunctor));
    }
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table; the ForEachImpl instance the set visit
// calls, under its placeholder name)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda_0290a2ceee75dec5baaa9e9fad7fd72e>>
    // (src: PDB 1.10.155): the shared map has no name at this address.
    void BSTScatterTableBase_ForEachImpl(const SetForEachConstShimFunctor<lambda_0290a2ceee75dec5baaa9e9fad7fd72e>& arFunctor) const;

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TTableAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TTableAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TSetLookup, template <class> class TSetHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TSetLookup, TSetHashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end with their bodies as the
// template defines them); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

namespace
{
// src: PDB 1.10.155 (struct, members; the size, 0x58)
struct ContactListenerData
{
    BSTSet<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy> SystemSet;
    hkRefPtr<hknpRagdoll> spRagdoll;
    hkRefPtr<BSRagdollContactListenerModifier> spModifier;
    hkBitField ManifoldProcessedFlagSet;
};

// src: PDB 1.10.155 (ShouldBodiesCollide with its parameters, in the anonymous namespace)
bool ShouldBodiesCollide(const hknpBody& arRagdollBody, const hknpBody& arOtherBody);
}

// ContactListenerDataA (src: PDB 1.10.155), the contact listeners' data, in the anonymous namespace; the shared map
// does not name it, so it is read through its address
extern BSTSmallArray<ContactListenerData, 20> DAT_1437b1e70;

namespace
{
// src: PC_PDB_2019 0x140f9c4a0
void onManifoldEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpManifoldProcessedEvent& manifoldEvent = arEvent.asManifoldProcessedEvent(); // Q14: the event viewed as a manifold-processed event at the function's start, kept for the bytes (the PDB lists no such local); without it (the cast at each use, after the world test) the function is the same 524 B but the saved register and the set visitor's shim exchange their two parameter home slots (4 B differ)
    if (!arInput.m_world)
        return;

    hkcdManifold4 manifold;
    manifoldEvent.getManifold(*arInput.m_world, manifold);
    if (manifold.getMinimumDistance().isGreaterZero())
        return;

    const hknpBodyId ragdollBodyId = arInput.getThisBody(manifoldEvent);
    const hknpBody& ragdollBody = arInput.m_world->getBodyUnchecked(ragdollBodyId);
    const hknpBody& otherBody = arInput.m_world->getBodyUnchecked(arInput.getOtherBody(manifoldEvent));
    if (static_cast<unsigned short>(ragdollBody.m_collisionFilterInfo >> 16) ==
        static_cast<unsigned short>(otherBody.m_collisionFilterInfo >> 16))
        return;

    for (BSTArrayIterator<ContactListenerData> it = DAT_1437b1e70.begin(), itEnd = DAT_1437b1e70.end(); it != itEnd; ++it)
    {
        ContactListenerData& data = *it;
        if (data.spRagdoll)
        {
            if (data.spRagdoll->m_bodyIds.indexOf(ragdollBodyId) != -1)
                data.spModifier->m_throwEvent = ShouldBodiesCollide(ragdollBody, otherBody);
        }
        else
        {
            bool systemContainsBody = false;
            data.SystemSet.ForEach(lambda_0290a2ceee75dec5baaa9e9fad7fd72e(systemContainsBody, ragdollBodyId));
            if (systemContainsBody &&
                ((ragdollBody.m_collisionFilterInfo >> 8) & 0x1f) != 10 &&
                ((ragdollBody.m_collisionFilterInfo >> 8) & 0x1f) != 16)
                data.spModifier->m_throwEvent = ShouldBodiesCollide(ragdollBody, otherBody);
        }
    }
}
}
}   // namespace f4m_140f9c4a0

// @f4 0x140f9c6d0
// <lambda_0290a2ceee75dec5baaa9e9fad7fd72e>::operator()   bsragdollcontactlistenermodifierinterface.cpp:108
namespace f4m_140f9c6e0 {
uint64_t bhkPhysicsSystem_ContainsBodyId(uint64_t, uint32_t);

bool lambda_0290a2ce_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = bhkPhysicsSystem_ContainsBodyId(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value4) = static_cast<uint8_t>(callResult1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
    return value7 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140f9c6e0

// @f4 0x140f9c710
// `anonymous namespace'::SubscribeToBodyContact   bsragdollcontactlistenermodifierinterface.cpp:132
namespace f4m_140f9c720 {
// src: PC_PDB_2019 0x140f9c720 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class hknpBody;
struct hknpEvent;
struct hknpEventHandlerInput;
struct hknpMotionManager;
class hknpWorld;

struct hknpBodyIdBaseDiscriminant;

// src: PDB 1.10.155 (struct, base hkHandle and its template arguments); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (struct and its enumeration with the enumerators); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpEventType
{
    enum Enum
    {
        TRIGGER = 0,
        MANIFOLD_STATUS = 1,
        MANIFOLD_PROCESSED = 2,
        CONTACT_IMPULSE = 3,
        CONTACT_IMPULSE_CLIPPED = 4,
        BINARY_BODY_DEBUG_EVENT = 5,
        USER_BINARY_0 = 6,
        USER_BINARY_1 = 7,
        USER_BINARY_2 = 8,
        USER_BINARY_3 = 9,
        END_OF_BINARY_BODY_EVENT = 10,
        BODY_ACTIVATION = 11,
        BODY_EXITED_BROAD_PHASE = 12,
        LINEAR_INTEGRATION_CLIPPED = 13,
        BODY_BREACHED_EXPANDED_AABB = 14,
        UNARY_BODY_DEBUG_EVENT = 15,
        USER_UNARY_0 = 0x10,
        USER_UNARY_1 = 0x11,
        USER_UNARY_2 = 0x12,
        USER_UNARY_3 = 0x13,
        END_OF_UNARY_BODY_EVENTS = 0x14,
        CONSTRAINT_FORCE = 0x15,
        CONSTRAINT_FORCE_EXCEEDED = 0x16,
        RESERVED_0 = 0x17,
        RESERVED_1 = 0x18,
        RESERVED_2 = 0x19,
        RESERVED_3 = 0x1a
    };
};

// src: PDB 1.10.155 (struct, base hkFlags, the constructors); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() {}
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
};

// src: PDB 1.10.155 (class, members m_flags and m_collisionFilterInfo, isValid; the layout, 0x90); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBody
{
public:
    unsigned int isValid() const { return m_flags.anyIsSet(3); }

    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x90 - 0x48];
};

// src: PDB 1.10.155 (class, nested template Accessor, the four access methods; the layout, 0x38); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpThreadSafetyCheck
{
public:
    template <int T0>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (T0)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (T0)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (class template, nested Slot, subscribe; the template parameter names are ours); the hknp source is not shipped with the Havok 2014.1.0 SDK
template <class TA, class TB>
class hkSignal2
{
public:
    struct Slot;

    template <class TC>
    Slot* subscribe(TC aFunc, const char* apName);
};

// src: PDB 1.10.155 (struct on hkSignal2); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

// src: PDB 1.10.155 (class, members m_world, m_motionManager and m_bodies; the layout, 0xc8); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (class, enumeration RebuildCachesMode, methods, members m_bodyManager and m_threadSafetyCheck; the layout, 0x6d0); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 0,
        KEEP_COLLISION_CACHES = 1
    };

    unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return (bodyId.isValid() &&
                bodyId.valueUnchecked() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity()) &&
                m_bodyManager.m_bodies[static_cast<int>(bodyId.value())].isValid()) ? 1 : 0;
    }

    // __forceinline: the game inlines this accessor here and keeps its own copy (82 B, equal to this body); with plain inline the function
    // compiles to 231 bytes against 285, and the PDB records the function with no inline site
    __forceinline const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum aeType, hknpBodyId aBodyId);
    void enableBodyFlags(hknpBodyId aBodyId, hknpCollisionFlags aFlags, RebuildCachesMode aeMode);

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155 (class, base hknpWorld; the layout, 0x730); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBSWorld : public hknpWorld
{
public:
    uint8_t unknown6d0[0x730 - 0x6d0];
};

namespace
{
// src: PC_PDB_2019 0x140f9c4a0 (function name and the parameter names)
void onManifoldEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

// src: PC_PDB_2019 0x140f9c720
bool SubscribeToBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld)
{
    if (!apWorld || !aBodyId.isValid())
        return false;
    if (apWorld->isBodyValid(aBodyId))
    {
        apWorld->getEventSignal(hknpEventType::MANIFOLD_PROCESSED, aBodyId)
            .subscribe(&onManifoldEvent, "BSRagdollContactListenerModifierInterface");
        if (!apWorld->getBodyUnchecked(aBodyId).m_flags.anyIsSet(0x40))
        {
            apWorld->enableBodyFlags(aBodyId, hknpCollisionFlags(0x4000040), hknpWorld::REBUILD_COLLISION_CACHES);
            return true;
        }
    }
    return false;
}
}
}   // namespace f4m_140f9c720

// @f4 0x140f9c840
// `anonymous namespace'::UnsubscribeFromBodyContact   bsragdollcontactlistenermodifierinterface.cpp:152
namespace f4m_140f9c850 {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_serialAndIndex); }
};

struct hknpCollisionFlags
{
    uint32_t m_value;
};

struct hknpEventType
{
    enum Enum
    {
        kContact = 2
    };
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* func, int funcSize);
};

struct hknpEventSignal : hkSignal
{
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

class hknpBSWorld : public hknpWorld
{
};

extern "C" void onManifoldEvent_f();

namespace
{
// src: PC_PDB_2019 0x140f9c850
void UnsubscribeFromBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld, bool aDisableBodyFlag)
{
    if (!apWorld)
    {
        return;
    }
    if (!aBodyId.isValid())
    {
        return;
    }
    if (!apWorld->isBodyValid(aBodyId))
    {
        return;
    }
    hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContact, aBodyId);
    void (*fn)() = &onManifoldEvent_f;
    signal.unsubscribeInternal(0, &fn, sizeof(fn));
    if (aDisableBodyFlag)
    {
        hknpCollisionFlags flags;
        flags.m_value = 0x4000040;
        apWorld->disableBodyFlags(aBodyId, flags, hknpWorld::kRebuildNone);
    }
}
}
}   // namespace f4m_140f9c850

// @f4 0x140f9c930
// `anonymous namespace'::RevertRagdollState   bsragdollcontactlistenermodifierinterface.cpp:168
namespace f4m_140f9c940 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<short, short>: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
class BoneIndexMap
{
public:
    struct Entry
    {
        short sKey;
        short sValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const short& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, static_cast<unsigned short>(arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->sKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to arValue; whether the key is in the map.
    __forceinline bool GetAt(const short& arKey, short& arValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->sValue;
        return bFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};


// src: PC_PDB_2019 (NiAVObject)
class NiAVObject;

// src: PC_PDB_2019 (hkClass)
class hkClass;

// src: PC_PDB_2019 (hknpBodyId: the body's serial and index)
struct hknpBodyId
{
    enum
    {
        INVALID = 0x7fffffff,
    };

    hknpBodyId(unsigned int auiSerialAndIndex) : uiSerialAndIndex(auiSerialAndIndex) {}

    unsigned int uiSerialAndIndex;
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld;

// An object attached to the ragdoll; one kind of them remaps bones (names assumed).
class RagdollExtension
{
public:
    virtual ~RagdollExtension();
    virtual void unresolved_vfunc_001();
    virtual const hkClass* GetClassType() const;   // slot 2

    char cData08[0x10 - 0x08];
    BoneIndexMap kBoneRemap;   // 0x10
};

extern const hkClass hkbnpRagdollSkeletonRemapDataClass_sInstance;   // the class of the bone-remapping extension

// The ragdoll's extensions: entries at 0x60, count at 0x68 (names assumed).
struct RagdollExtensionList
{
    char cData00[0x60];
    RagdollExtension** ppExtensions;   // 0x60
    int iExtensionCount;               // 0x68
};

// The ragdoll: its extensions, its world and the body of each bone (names assumed).
struct RagdollInstance
{
    // The body of a bone, or the invalid body.
    hknpBodyId GetBodyId(short asBone) const
    {
        const int iBody = pBoneToBody[asBone];
        return iBody != -1 ? pBodies[iBody] : hknpBodyId(hknpBodyId::INVALID);
    }

    char cData00[0x10];
    RagdollExtensionList* pExtensionList;   // 0x10
    hknpBSWorld* pWorld;                    // 0x18
    hknpBodyId* pBodies;                    // 0x20
    char cData28[0x48 - 0x28];
    int* pBoneToBody;                       // 0x48
};

// The bones in contact: an array of shorts at 0x30, its count at 0x38 (names assumed).
struct ContactBoneList
{
    char cData00[0x30];
    short* pBones;       // 0x30
    int iBoneCount;      // 0x38
};

struct ContactSource
{
    char cData00[0x68];
    ContactBoneList* pBoneList;   // 0x68
};

namespace
{
    // src: PC_PDB_2019 (struct ContactListenerData)
    struct ContactListenerData
    {
        bool IsSubscribed(int aiBone) const { return ((puiSubscribedBits[aiBone >> 5] >> (aiBone & 0x1f)) & 1) != 0; }

        char cData00[0x30];
        RagdollInstance* pRagdoll;          // 0x30
        ContactSource* pSource;             // 0x38
        unsigned int* puiSubscribedBits;    // 0x40: a bit per bone
    };

    void UnsubscribeFromBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld, bool abSubscribed);
    void RevertRagdollState(ContactListenerData& arContactListenerData, NiAVObject* ap3D);
}

// The state handed to the ragdoll's scene graph walk (name assumed).
struct RagdollVisitState
{
    bool bValue;
};

void BSVisit_TraverseScenegraphNPCollision_2(NiAVObject* apObject, RagdollVisitState& arState);

// Stops listening for contacts on the ragdoll's bodies of the contact's bones.
// src: PC_PDB_2019 0x140f9c940
void RevertRagdollState(ContactListenerData& arContactListenerData, NiAVObject* ap3D)
{
    ContactBoneList* pBoneList = arContactListenerData.pSource->pBoneList;
    RagdollInstance* pRagdoll = arContactListenerData.pRagdoll;
    if (pRagdoll)
    {
        hknpBSWorld* pWorld = pRagdoll->pWorld;
        RagdollExtensionList* pExtensionList = pRagdoll->pExtensionList;
        RagdollExtension* pRemap = 0;
        for (int i = 0; i < pExtensionList->iExtensionCount && !pRemap; ++i)
        {
            RagdollExtension* pExtension = pExtensionList->ppExtensions[i];
            if (pExtension && pExtension->GetClassType() == &hkbnpRagdollSkeletonRemapDataClass_sInstance)
                pRemap = pExtensionList->ppExtensions[i];
        }

        for (short* pBone = pBoneList->pBones, *pEnd = pBoneList->pBones + pBoneList->iBoneCount; pBone != pEnd; ++pBone)
        {
            short sBone = *pBone;
            short sRemapped;
            if (pRemap && pRemap->kBoneRemap.GetAt(sBone, sRemapped))
                sBone = sRemapped;
            const hknpBodyId kBodyId = arContactListenerData.pRagdoll->GetBodyId(sBone);
            UnsubscribeFromBodyContact(kBodyId, pWorld, arContactListenerData.IsSubscribed(sBone));
        }
    }
    else if (ap3D)
    {
        RagdollVisitState kState = RagdollVisitState();
        BSVisit_TraverseScenegraphNPCollision_2(ap3D, kState);
    }
}
}   // namespace f4m_140f9c940

// @f4 0x140f9caf0
// <lambda_b2dc713561d865e89a14c4ff71b6ec8a>::operator()   bsragdollcontactlistenermodifierinterface.cpp:195
namespace f4m_140f9cb00 {
struct Local18;
struct Result0;

struct Local18
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

Result0* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
unsigned __int64 bhkNPCollisionObject_AccessWorld(unsigned __int64);
void UnsubscribeFromBodyContact_f(unsigned int, unsigned __int64, unsigned char);

unsigned int lambda_b2dc7135_op_call(void*, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	Result0* r0 = bhkNPCollisionObject_GetBodyId(auiArg1, &kLocal18);
	unsigned __int64 r1 = bhkNPCollisionObject_AccessWorld(auiArg1);
	UnsubscribeFromBodyContact_f(r0->u0, r1, 1);
	return 0;
}
}   // namespace f4m_140f9cb00

// @f4 0x140f9cb40
// <lambda_b2dc713561d865e89a14c4ff71b6ec8a>::<helper_func_cdecl>   bsragdollcontactlistenermodifierinterface.cpp:198
namespace f4m_140f9cb50 {
struct Obj_140f9cb50
{
    int lambda_b2dc7135();
};

uint32_t* bhkNPCollisionObject_GetBodyId(Obj_140f9cb50* self, uint64_t* param);
void* bhkNPCollisionObject_AccessWorld(Obj_140f9cb50* self);
void UnsubscribeFromBodyContact_f(uint32_t id, void* target, bool flag);

int Obj_140f9cb50::lambda_b2dc7135()
{
    uint64_t param;
    uint32_t* id = bhkNPCollisionObject_GetBodyId(this, &param);
    UnsubscribeFromBodyContact_f(*id, bhkNPCollisionObject_AccessWorld(this), true);
    return 0;
}
}   // namespace f4m_140f9cb50

// @f4 0x140f9cbc0
// <lambda_500810f20672d25f77020b33a916f83c>::operator()   bsragdollcontactlistenermodifierinterface.cpp:251
namespace f4m_140f9cbd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object6
{
    int m0; // +0x0
};


void* SubscribeToBodyContact_f(int, void*);
int BSTScatterTableKernel_SetAtIfNotPresent(void*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash(void*);
void* BSCRC32_GenerateCRC(void*, void*, int);
Object6* bhkNPCollisionObject_GetBodyId(Object*, void*);
void* bhkNPCollisionObject_AccessWorld(Object*);

int lambda_500810f2_op_call(Object3* apArg1, Object* apArg2)
{
    void* tmp;
    int tmp2;
    char tmp3;
    int tmp4;
    tmp = apArg2->m20;
    Object2* value2 = apArg2->m20;
    if (apArg2->m20 != 0)
    {
        void* value = apArg2->m20;
        _InterlockedIncrement((long*)&apArg2->m20->m8);
        value2 = (Object2*)value;
    }
    Object5* value3 = (Object5*)&apArg1->m8->m8;
    BSCRC32_GenerateCRC(&tmp2, value2, 0);
    int value5 = tmp2;
    int result2 = BSTScatterTableKernel_SetAtIfNotPresent(value3, value3->m20, tmp2, &tmp, &tmp, &tmp3);
    if (result2 == 0)
    {
        int result4;
        do
        {
            BSTScatterTableBase_Rehash(value3);
            result4 = BSTScatterTableKernel_SetAtIfNotPresent(value3, value3->m20, value5, &tmp, &tmp, &tmp3);
        } while (result4 == 0);
    }
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    Object6* result6 = (Object6*)(bhkNPCollisionObject_GetBodyId(apArg2, &tmp4));
    void* result7 = bhkNPCollisionObject_AccessWorld(apArg2);
    SubscribeToBodyContact_f(result6->m0, result7);
    return 0;
}
}   // namespace f4m_140f9cbd0

// @f4 0x140f9ccd0
// <lambda_ef047d217904173c4d6b9bc3181264e2>::operator()   bsragdollcontactlistenermodifierinterface.cpp:261
namespace f4m_140f9cce0 {
struct Object
{
    void* m0;
    void* m8;
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
};

struct Object3
{
    uint8_t m0;
};

extern "C" void RevertRagdollState_f(void*, void*);
extern "C" void* BShkbAnimationGraph_GetTargetImpl(void*);
extern "C" void* BShkbAnimationGraphHelpers_GetGraphFromContext(void*);

unsigned int lambda_ef047d21_op_call(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    bool equal = apArg2->m38 == apArg1->m0;
    apArg3->m0 = equal;
    if (equal)
    {
        if (apArg2->m30 != 0)
        {
            RevertRagdollState_f(apArg2, nullptr);
        }
        else
        {
            void* graph = BShkbAnimationGraphHelpers_GetGraphFromContext(apArg1->m8);
            RevertRagdollState_f(apArg2, graph ? BShkbAnimationGraph_GetTargetImpl(graph) : nullptr);
        }
    }
    return apArg3->m0 == 0;
}
}   // namespace f4m_140f9cce0

// @f4 0x140f9cd60
// <lambda_79390127b24c634fe23b93caa876fbb3>::operator()   bsragdollcontactlistenermodifierinterface.cpp:308
namespace f4m_140f9cd70 {
uint64_t BSTBTreePolicy_SetAtIfNotPresentImpl(uint64_t, uint64_t, uint64_t);

uint32_t lambda_79390127_op_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = value1;
    BSTBTreePolicy_SetAtIfNotPresentImpl(value2, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue1));
    return 0;
}
}   // namespace f4m_140f9cd70

// @f4 0x140f9cdb0
// <lambda_fc862017817b60e70c7ccb610d65d68a>::operator()   bsragdollcontactlistenermodifierinterface.cpp:316
namespace f4m_140f9cdc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    Object3* __restrict m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x37];
    int m68; // +0x68
};

struct Object5
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* __restrict m18; // +0x18
};

int lambda_b0481963_op_call(void*, void*);
int BSTBTreePolicy_IterateNode(void*, void*);

bool lambda_fc862017_op_call(Object2* apArg1, void* apArg2, Object* apArg3)
{
    void* value2;
    StackObj20 tmp;
    void* tmp2;
    void* value;
    void* value3;
    int32_t value10;
    __int64 value4;
    int value5;
    Object5* cur;
    void* value6;
    (&apArg3->m0)[0] = 0;
    int cur2;
    (&tmp.m8)[0] = apArg3;
    value = apArg1->m0;
    value2 = (&apArg1->m10)[0];
    (&tmp.m0)[0] = value;
    (&tmp.m10)[0] = apArg2;
    tmp.m18 = value2;
    tmp2 = &tmp;
    if (nullptr != (&apArg1->m8->m10)[0])
    {
        value10 = (&apArg1->m8->m10->m68)[0];
        if (0 != (&apArg1->m8->m10->m68)[0])
        {
            value3 = apArg1->m8;
            unsigned char* hoist0;
            hoist0 = &apArg1->m8->m10->m30;
            value5 = apArg1->m8->m10->m68;
            value6 = hoist0;
            cur = (Object5*)value6;
            value4 = ((uint8_t*)apArg1->m8->m10) - ((uint8_t*)hoist0);
            cur2 = value5;
            do
            {
                if (!((!cur->m0 || BSTBTreePolicy_IterateNode((&cur->m0)[0], &tmp2) == 1) && (lambda_b0481963_op_call(tmp2, (*(void**)((uint8_t*)cur + value4)))) == 1))
                {
                    goto L_9a;
                }
                cur = (Object5*)(0x8 + ((uint8_t*)cur));
                cur2 = cur2 - 1;
            } while (0 != (cur2));
            if ((&cur->m0)[0] != 0)
            {
                BSTBTreePolicy_IterateNode((&cur->m0)[0], &tmp2);
                L_9a: ;
            }
            value10 = cur2;
        }
    }
    auto t1 = (&apArg3->m0)[0];
    return (0 == ((t1)));
}
}   // namespace f4m_140f9cdc0

// @f4 0x140f9cea0
// <lambda_b04819639862ed1fcf8075bdc288df21>::operator()   bsragdollcontactlistenermodifierinterface.cpp:319
namespace f4m_140f9ceb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

template <class T>
struct NiPointer {
    NiPointer(T* object) throw() : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() throw()
    {
        if (ptr && AtomicDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    T* ptr;
};

struct Entry_140f9ceb0 {
    NiRefObject* key;
    Entry_140f9ceb0* next;
};

struct Table_140f9ceb0 {
    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t freeCount;                 // 0x08
    uint32_t pad0c;
    Entry_140f9ceb0* sentinel;          // 0x10
    uint64_t pad18;
    Entry_140f9ceb0* entries;           // 0x20

    Entry_140f9ceb0* Find(uint32_t hash, NiRefObject* key)
    {
        Entry_140f9ceb0* found = 0;
        if (entries) {
            Entry_140f9ceb0* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
};

class hknpPhysicsSystem;

struct Owner_140f9ceb0 {
    uint64_t pad00;
    Table_140f9ceb0 table;              // 0x08
    hknpPhysicsSystem* pFilter;         // 0x30
};

void BSCRC32_GenerateCRC(uint32_t* hash, NiRefObject* key, uint32_t seed) throw();
class bhkPhysicsSystem : public NiRefObject {
public:
    bool IsSameInstance(hknpPhysicsSystem* apSystem) const throw();
};
void RevertRagdollState_f(Owner_140f9ceb0* owner, void* argument) throw();

struct Visitor_140f9ceb0 {
    uint32_t lambda_b0481963_op_call(bhkPhysicsSystem* object);

    bool* done;                         // 0x00
    bool* found;                        // 0x08
    Owner_140f9ceb0* owner;             // 0x10
    void* argument;                     // 0x18
};

// src: PC_PDB_2019 0x140f9ceb0 (lambda operator()(apPhysicsSystem) in BSRagdollContactListenerModifierInterface.cpp;
// the lambda's captures are modelled as a plain functor struct)
uint32_t Visitor_140f9ceb0::lambda_b0481963_op_call(bhkPhysicsSystem* object)
{
    hknpPhysicsSystem* filter = owner->pFilter;
    if (filter) {
        *found = object->IsSameInstance(filter);
    } else {
        NiPointer<NiRefObject> key(object);
        Owner_140f9ceb0* target = owner;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, object, 0);
        Entry_140f9ceb0* entry = target->table.Find(hash, object);
        bool contains = entry != 0;
        if (contains)
            NiPointer<NiRefObject> value(entry->key);
        *found = contains;
    }
    if (*found) {
        *done = true;
        RevertRagdollState_f(owner, argument);
    }
    return *found == 0;
}
}   // namespace f4m_140f9ceb0

// @f4 0x140f9cfe0
// <lambda_3a0ba48cd790245c9a9dcaee773b791a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f9cff0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a0ba48c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9cff0

// @f4 0x140f9d060
// <lambda_f23b2d733a5183705fc89c3194fa9223>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f9d070 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f23b2d73_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9d070

// @f4 0x140f9d0f0
// <lambda_ac5c38d731e17235ef9196cf96185baa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f9d100 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f9d100 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f9d100 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f9d100* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f9d100* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ac5c38d7_op_call(void* context, Entry140f9d100** item)
{
    EntryManager140f9d100* manager = DAT_1438ccfd0;
    Entry140f9d100* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f9d100

// @f4 0x140f9d140
// <lambda_ac5c38d731e17235ef9196cf96185baa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f9d150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ac5c38d7(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f9d150

// @f4 0x140f9d1c0
// <lambda_2e8c79bff5bb3e47747dbef3110c641a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f9d1d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2e8c79bf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f9d1d0

// @f4 0x140f9d1e0
// <lambda_2e8c79bff5bb3e47747dbef3110c641a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f9d1f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_2e8c79bf(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f9d1f0

// @f4 0x140f9d210
// BSCRC32::CRC<NiPointer<bhkPhysicsSystem> >   bscrc32.h:107
namespace f4m_140f9d220 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140f9d220

// @f4 0x140f9d230
// BSCRC32::CRC<NiPointer<bhkPhysicsSystem> >   bscrc32.h:96
namespace f4m_140f9d240 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140f9d240

// @f4 0x140f9d250
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrap   bstbtree.h:359
namespace f4m_140f9d260 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140f9d260

// @f4 0x140f9d2b0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<   bstbtree.h:1145
namespace f4m_140f9d2c0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140f9d2c0

// @f4 0x140f9d930
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:342
namespace f4m_140f9d940 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class bhkPhysicsSystem : public NiObject {};

template <class T> class NiPointer {
public:
    bool operator==(const NiPointer& other) const { return object == other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* replacement = other.object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

template <class K, class V> struct BSTSetKeyValuePolicy {
    K key;
    const V& GetValue() const { return key; }
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class K, class V, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits> class BSTScatterTableKernel : public Traits, public Traits::Hash {
    typedef typename Traits::Key Key;
    typedef typename Traits::Entry Entry;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = &table[hash & (uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

public:
    template <class Out>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, Out& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->GetValue();
        return found;
    }
};

typedef NiPointer<bhkPhysicsSystem> PhysicsSystemPtr;
typedef BSTScatterTableEntry<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy> PhysicsSystemEntry;
typedef BSTScatterTableTraits<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<PhysicsSystemPtr>,
                              BSTScatterTableHeapAllocator<PhysicsSystemEntry>, 8> PhysicsSystemTraits;

// src: PC_PDB_2019 0x140f9d940
template bool BSTScatterTableKernel<PhysicsSystemTraits>::GetAt<PhysicsSystemPtr>(
    const PhysicsSystemEntry*, unsigned int, const PhysicsSystemPtr&, PhysicsSystemPtr&) const;
}   // namespace f4m_140f9d940

// @f4 0x140f9d9c0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSe   bstbtree.h:531
namespace f4m_140f9d9d0 {
class bhkPhysicsSystem;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                       BSTScrapSet<bhkPhysicsSystem *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    bhkPhysicsSystemScrapTree;

template <>
class BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                     BSTScrapSet<bhkPhysicsSystem *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef bhkPhysicsSystem *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the bhkPhysicsSystem * scrap set.
template <>
bool bhkPhysicsSystemScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_140f9d9d0

// @f4 0x140f9dca0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSe   bstbtree.h:461
namespace f4m_140f9dcb0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140f9dcb0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140f9dcb0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140f9dcb0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140f9dcb0* f18;   // +0x18
};

struct A140f9dcb0 {
    void* f0;
    void* f8;
};

struct S140f9dcb0 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls140f9dcb0*, Node140f9dcb0*, int*, A140f9dcb0*, void*, void*, S140f9dcb0*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls140f9dcb0*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls140f9dcb0* self, Node140f9dcb0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140f9dcb0* cur = *pp;
    A140f9dcb0 a;
    a.f8 = 0;
    int status = 0;
    S140f9dcb0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140f9dcb0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140f9dcb0*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_140f9dcb0

// @f4 0x140f9dd80
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTS   bstbtree.h:507
namespace f4m_140f9dd90 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140f9dd90

// @f4 0x140f9de20
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<bhkPhysicsSystem *>::SetForEachConstShimFunctor<<la   bstbtree.h:1018
namespace f4m_140f9de30 {
int lambda_b0481963_op_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_b0481963_op_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_140f9de30

// @f4 0x140f9deb0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:962
namespace f4m_140f9dec0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct RefObj_140f9dec0 {
    virtual void v0();
    virtual void Destroy();
    int refs;
};

struct Entry_140f9dec0 {
    RefObj_140f9dec0* ref;
    void* key;
};

struct Table_140f9dec0 {
    char pad0[4];
    uint32_t size;
    uint32_t capacity;
    uint32_t free;
    char pad1[0x10];
    Entry_140f9dec0* entries;

    void BSTScatterTableBase_KillTable(void (*callback)(Entry_140f9dec0*, Entry_140f9dec0*), bool freeMemory);
};

void Table_140f9dec0::BSTScatterTableBase_KillTable(void (*callback)(Entry_140f9dec0*, Entry_140f9dec0*), bool freeMemory)
{
    Entry_140f9dec0* e = entries;
    if (e) {
        uint32_t n = size;
        if (n) {
            do {
                --n;
                if (e->key) {
                    callback(e, e);
                    RefObj_140f9dec0* r = e->ref;
                    e->key = 0;
                    if (r && AtomicDecrement((long*)&r->refs) == 0)
                        r->Destroy();
                }
                ++e;
            } while (n != 0);
        }
        if (freeMemory) {
            Entry_140f9dec0* block = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            size = 0;
            entries = 0;
        }
    } else {
        size = 0;
    }
    capacity = size;
    free = size;
}
}   // namespace f4m_140f9dec0

// @f4 0x140f9df80
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:527
namespace f4m_140f9df90 {
struct NiObj_140f9df90 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_140f9df90 {
    NiObj_140f9df90* ptr;
    NiPtr_140f9df90(const NiPtr_140f9df90& other) : ptr(other.ptr) {
        NiObj_140f9df90* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_140f9df90 {
    NiPtr_140f9df90 key;
    ScatterEntry_140f9df90* next;
    ScatterEntry_140f9df90(const NiPtr_140f9df90& newKey, ScatterEntry_140f9df90* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140f9df90;
extern ScatterEntry_140f9df90* BSTScatterTableKernel_GetNewEntry(ScatterTable_140f9df90* table, ScatterEntry_140f9df90* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, NiObj_140f9df90* key, uint32_t seed);

struct ScatterTable_140f9df90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140f9df90* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140f9df90* entries, uint32_t hash, const NiPtr_140f9df90* key);
};

// src: PC_PDB_2019 0x140f9df90
int ScatterTable_140f9df90::SetAtIfNotPresent(ScatterEntry_140f9df90* entries, uint32_t hash, const NiPtr_140f9df90* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_140f9df90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140f9df90(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140f9df90* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140f9df90* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_140f9df90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140f9df90(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140f9df90), entry, sizeof(ScatterEntry_140f9df90));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140f9df90(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f9df90

// @f4 0x140f9e100
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,   bstbtree.h:280
namespace f4m_140f9e110 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_140f9e110

// @f4 0x140f9e120
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:1098
namespace f4m_140f9e130 {
struct KeyObject;

void BSCRC32_GenerateCRC(uint32_t& crc, const KeyObject* value, uint32_t seed);

// Reference-counted key held by pointer.
struct KeyPointer
{
    KeyObject* object;
};

struct ScatterEntry
{
    KeyObject* key;
    ScatterEntry* next;
};

// Hash table keyed by an object pointer (entries at +0x20).
struct KeyedTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry* table, uint32_t hash, const KeyPointer& key, const void* value, const void* extra);
    void BSTScatterTableBase_Rehash();
    bool BSTScatterTableBase_SetAtIfNotPresentImpl(const KeyPointer& key, const void* value, const void* extra);
};

// Inserts the key, growing the table until the insert finds room.
bool KeyedTable::BSTScatterTableBase_SetAtIfNotPresentImpl(const KeyPointer& key, const void* value, const void* extra)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key.object, 0);
    uint32_t hash = crc;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, value, extra)) == 0)
        BSTScatterTableBase_Rehash();
    return result == 1;
}
}   // namespace f4m_140f9e130

// @f4 0x140f9e1c0
// BSVisit::TraverseScenegraphNPCollision<<lambda_500810f20672d25f77020b33a916f83c> >   bsnodevisitation.h:241
namespace f4m_140f9e2b0 {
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

int lambda_500810f2_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_3(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_500810f2_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_3(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f9e2b0

// @f4 0x140f9e2a0
// BSVisit::TraverseScenegraphNPCollision<<lambda_79390127b24c634fe23b93caa876fbb3> >   bsnodevisitation.h:241
namespace f4m_140f9e390 {
extern "C" void BSTBTreePolicy_SetAtIfNotPresentImpl(void* set, void* a, void* b);

struct NiNode_140f9e390;
struct ColObj_140f9e390 {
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
    virtual void* Check();
    uint8_t pad08[0x18];
    void* p20;
};
struct NiAVObject_140f9e390 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140f9e390* IsNode();
    uint8_t pad08[0xf8];
    ColObj_140f9e390* colObj;
};
struct NiNode_140f9e390 : public NiAVObject_140f9e390 {
    uint8_t pad108[0x20];
    NiAVObject_140f9e390** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_140f9e390 {
    void* pSet;
    uint32_t operator()(ColObj_140f9e390* c) const {
        void* k = c->p20;
        BSTBTreePolicy_SetAtIfNotPresentImpl(pSet, &k, &k);
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140f9e390
uint32_t Traverse_140f9e390(NiAVObject_140f9e390* obj, Functor_140f9e390& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj_140f9e390* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode_140f9e390* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject_140f9e390* child = node->children[i];
                res = Traverse_140f9e390(child, fn);
            }
        }
    }
    return res;
}
}   // namespace f4m_140f9e390

// @f4 0x140f9e370
// BSVisit::TraverseScenegraphNPCollision<<lambda_b2dc713561d865e89a14c4ff71b6ec8a> >   bsnodevisitation.h:241
namespace f4m_140f9e1d0 {
class SceneNode;

class CollisionObject
{
public:
	virtual void Unk00();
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
	virtual void* GetBody();  // C8

	const uint32_t* bhkNPCollisionObject_GetBodyId(uint32_t& a_out);
	void* bhkNPCollisionObject_AccessWorld();
};

void UnsubscribeFromBodyContact_f(uint32_t a_value, void* a_body, bool a_flag);

class SceneObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual SceneNode* AsNode();  // 20

	uint8_t          unk008[0xF8];
	CollisionObject* collision;  // 100
};

class SceneNode : public SceneObject
{
public:
	SceneObject* GetAt(uint32_t a_index) const { return children[a_index]; }

	uint8_t       unk108[0x20];
	SceneObject** children;    // 128
	uint16_t      capacity;    // 130
	uint16_t      childCount;  // 132
};

uint32_t BSVisit_TraverseScenegraphNPCollision_2(SceneObject* a_object, void* a_context)
{
	uint32_t result = 0;
	if (a_object) {
		CollisionObject* collision = a_object->collision;
		if (collision && collision->GetBody()) {
			uint32_t value;
			const uint32_t* id = collision->bhkNPCollisionObject_GetBodyId(value);
			UnsubscribeFromBodyContact_f(*id, collision->bhkNPCollisionObject_AccessWorld(), true);
			result = 0;
		}
		SceneNode* node = a_object->AsNode();
		if (node) {
			uint32_t count = node->childCount;
			for (uint32_t i = 0; i < count && result != 1; ++i)
				result = BSVisit_TraverseScenegraphNPCollision_2(node->GetAt(i), a_context);
		}
	}
	return result;
}
}   // namespace f4m_140f9e1d0

// @f4 0x140f9e450
// hkMemoryAllocator::_bufAlloc<unsigned int>   hkmemoryallocator.h:187
namespace f4m_140f9e460 {
typedef float Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::hkMemoryAllocator_bufAlloc(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace f4m_140f9e460

// @f4 0x140f9e4a0
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >   bstarray.inl:43
namespace f4m_140f9e4b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* BSTArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_140f9e4b0

// @f4 0x140f9e530
// BSTBTree<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::E   bstbtree.h:1214
namespace f4m_140f9e540 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140f9e540

// @f4 0x140f9e580
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysics   bstbtree.h:227
namespace f4m_140f9e590 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140f9e590

// @f4 0x140f9e5d0
// BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::B   bsthashmap.h:153
namespace f4m_140f9e5e0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140f9e5e0

// @f4 0x140f9e6c0
// BSTScrapSet<bhkPhysicsSystem *>::BSTScrapSet<bhkPhysicsSystem *>   bstscrapset.h:49
namespace f4m_140f9e6d0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140f9e6d0

// @f4 0x140f9e7e0
// BSTSmallArray<`anonymous namespace'::ContactListenerData,20>::BSTSmallArray<`anonymous namespace'::ContactListenerData,20>   bstsmallarray.inl:129
namespace f4m_140f9e7f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* BSTSmallArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_140f9e7f0

// @f4 0x140f9e8a0
// hkArray<unsigned int,hkContainerHeapAllocator>::hkArray<unsigned int,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_140f9e8b0 {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_140f9e8b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_140f9e8b0 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_140f9e8b0& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_140f9e8b0* hkArray_ctor(ItemArray_140f9e8b0* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_140f9e8b0::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_140f9e8b0::Allocate(*reinterpret_cast<BufferHeap_140f9e8b0*>(&hkContainerHeapAllocator_s_alloc), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_140f9e8b0::kNotOwned);
    return array;
}
}   // namespace f4m_140f9e8b0

// @f4 0x140f9ea40
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::~BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >   bstarray.inl:155
namespace f4m_140f9ea50 {
extern "C" {
void ContactListenerData_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140f9ea50_Elem {
    uint8_t bytes[88];
};

struct _SmallArr_140f9ea50 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[1760];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140f9ea50();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140f9ea50::Clear_140f9ea50() {
    if (Data()) {
        uint32_t n = size;
        _140f9ea50_Elem* p = (_140f9ea50_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            ContactListenerData_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_140f9ea50

// @f4 0x140f9eb00
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysic   bstbtree.h:237
namespace f4m_140f9eb10 {
struct Node_140f9eb10 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140f9eb10* next;
    };
    uint32_t count;
};

struct Tree_140f9eb10;
extern "C" void BSTBTreePolicy_ClearNode(Tree_140f9eb10* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_140f9eb10* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_140f9eb10* self);

struct Tree_140f9eb10 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140f9eb10* root;
    Node_140f9eb10* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_140f9eb10::BSTBTreePolicy_dtor() {
    Node_140f9eb10* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140f9eb10* cur = freeList; cur != nullptr; ) {
        Node_140f9eb10* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140f9eb10

// @f4 0x140f9ebe0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:1024
namespace f4m_140f9ebf0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted_140f9ebf0
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry_140f9ebf0
{
    RefCounted_140f9ebf0* ref;      // 0x00
    void* object;                   // 0x08
};

void BSTScatterTableKernel_NoOpFunctor(Entry_140f9ebf0* self, Entry_140f9ebf0* entry);

struct Table_140f9ebf0
{
    uint32_t pad00;
    uint32_t count;                 // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry_140f9ebf0* entries;       // 0x20

    void BSTScatterTableBase_dtor();
};

void Table_140f9ebf0::BSTScatterTableBase_dtor()
{
    Entry_140f9ebf0* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->object)
                {
                    BSTScatterTableKernel_NoOpFunctor(e, e);
                    RefCounted_140f9ebf0* ref = e->ref;
                    e->object = 0;
                    if (ref && AtomicDecrement(&ref->refCount) == 0)
                        ref->DeleteThis();
                }
                ++e;
            } while (n);
        }
        Entry_140f9ebf0* memory = entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
        count = 0;
        pad08 = 0;
        entries = 0;
        pad0c = 0;
    }
    else
    {
        count = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace f4m_140f9ebf0

// @f4 0x140f9edb0
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::~hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkbitfield.inl:69
namespace f4m_140f9edc0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkBitFieldBase_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_140f9edc0

// @f4 0x140f9ee10
// hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >::~hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
namespace f4m_140f9ee20 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkBitFieldStorage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140f9ee20

// @f4 0x140f9ee70
// hkRefPtr<BSRagdollContactListenerModifier>::~hkRefPtr<BSRagdollContactListenerModifier>   hkrefptr.inl:61
namespace f4m_140f9ee80 {
class hkClass;

class hkReferencedObject140f9ee80 {
public:
    virtual ~hkReferencedObject140f9ee80();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140f9ee80 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140f9ee80 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140f9ee80(hkReferencedObject140f9ee80*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140f9ee80* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140f9ee80

// @f4 0x140f9eed0
// hkRefPtr<hknpRagdoll>::~hkRefPtr<hknpRagdoll>   hkrefptr.inl:61
namespace f4m_140f9eee0 {
class hkClass;

class hkReferencedObject140f9eee0 {
public:
    virtual ~hkReferencedObject140f9eee0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140f9eee0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140f9eee0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140f9eee0(hkReferencedObject140f9eee0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140f9eee0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140f9eee0

// @f4 0x140f9ef40
// `anonymous namespace'::ContactListenerData::~ContactListenerData
namespace f4m_140f9ef50 {
struct Ref_FUN_1416a3fc0 {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};
inline void Reset(Ref_FUN_1416a3fc0*& ptr) { if(ptr)ptr->Drop();ptr=0; }

struct Heap;struct HeapVtable{void* s0;void* s1;void* s2;void* s3;void(*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int bytes){vtable->Free(this,p,bytes);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct Array {void* data;int count,capacity;void Clear(){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*4);data=0;capacity=0x80000000u;}};
struct Part_FUN_140f9ebf0 {char bytes[0x28];void BSTScatterTableBase_dtor();};
struct Object_FUN_140f9ef50 {void* first;Part_FUN_140f9ebf0 part;Ref_FUN_1416a3fc0* p30;Ref_FUN_1416a3fc0* p38;Array array;void ContactListenerData_dtor();};
void Object_FUN_140f9ef50::ContactListenerData_dtor(){array.Clear();Reset(p38);Reset(p30);part.BSTScatterTableBase_dtor();}
}   // namespace f4m_140f9ef50

// @f4 0x140f9f040
// hkBitField::~hkBitField
namespace f4m_140f9f050 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkBitField_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140f9f050

// @f4 0x140f9f0b0
// NiPointer<bhkPhysicsSystem>::operator=   nismartpointer.h:143
namespace f4m_140f9f0c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140f9f0c0

// @f4 0x140f9f100
// hkRefPtr<BSRagdollContactListenerModifier>::operator=   hkrefptr.inl:109
namespace f4m_140f9f110 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_140f9f110

// @f4 0x140f9f190
// hkRefPtr<hknpRagdoll>::operator=   hkrefptr.inl:109
namespace f4m_140f9f1a0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_140f9f1a0

// @f4 0x140f9f3f0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760> >::`scalar deleting destructor'
namespace f4m_140f9f400 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f9f400

// @f4 0x140f9f440
// BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140f9f450 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f9f450

// @f4 0x140f9f4b0
// BSRagdollContactListenerModifierInterface::`scalar deleting destructor'
namespace f4m_140f9f4c0 {
extern void* DAT_1459d6e08;
extern const void* const DAT_142d51c18[];
void BSIRagdollContactListenerModifierSingleton_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSRagdollContactListenerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d51c18;
    DAT_1459d6e08 = nullptr;
    BSIRagdollContactListenerModifierSingleton_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140f9f4c0

// @f4 0x140f9f520
// `anonymous namespace'::ContactListenerData::`scalar deleting destructor'
namespace f4m_140f9f530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ContactListenerData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ContactListenerData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ContactListenerData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140f9f530

// @f4 0x140f9f580
// BSTScrapSet<bhkPhysicsSystem *>::Entry::`scalar deleting destructor'
namespace f4m_140f9f590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140f9f590

// @f4 0x140f9f5e0
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::Add   bstarray.inl:616
namespace f4m_140f9f5f0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

extern const char DAT_1437b2560[];

// Havok hkArray (hkArrayBase layout: m_data, m_size, m_capacityAndFlags)
template <class T>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ContactListenerData_140f9f5f0
{
    ContactListenerData_140f9f5f0() throw()
        : pName(DAT_1437b2560), f0c(0), f10(0), f14(0),
          d28(0), d30(0), d38(0), d50(0) {}

    char pad00[0xc];
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    const char* pName;               // 0x18
    char pad20[0x8];
    uint64_t d28;
    uint64_t d30;
    uint64_t d38;
    hkArray<void*> contacts;         // 0x40
    uint32_t d50;
};

struct ContactListenerArray_140f9f5f0 : public BSTSmallArrayHeapAllocator<0x6e0>
{
    BSTArrayBase base;

    uint32_t BSTArray_Add();
};

// src: PC_PDB_2019 0x140f9f5f0 (BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Add)
uint32_t ContactListenerArray_140f9f5f0::BSTArray_Add()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ContactListenerData_140f9f5f0));
    if (index != 0xffffffff)
    {
        ContactListenerData_140f9f5f0* element = &((ContactListenerData_140f9f5f0*)GetData())[index];
        if (element)
            new (element) ContactListenerData_140f9f5f0();
    }
    return index;
}
}   // namespace f4m_140f9f5f0

// @f4 0x140f9f6a0
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f9f6b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x6e0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 88);
}
}   // namespace f4m_140f9f6b0

// @f4 0x140f9f6e0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140f9f6f0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140f9f6f0

// @f4 0x140f9f730
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760> >::Allocate   bstarray.h:838
namespace f4m_140f9f740 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 1760); }
}   // namespace f4m_140f9f740

// @f4 0x140f9f740
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140f9f750 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140f9f750

// @f4 0x140f9f7e0
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::Clear   bstarray.inl:1188
namespace f4m_140f9f7f0 {
extern "C" {
void ContactListenerData_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140f9f7f0 {
    uint8_t raw[0x58];
    ~_Elem_140f9f7f0() { ContactListenerData_dtor(this); }
};

struct _SmallArr_140f9f7f0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x6e0];
    };
    uint32_t size;

    _Elem_140f9f7f0* Data() {
        return local ? (_Elem_140f9f7f0*)inlineBuf : (_Elem_140f9f7f0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140f9f7f0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140f9f7f0();
            ++p;
        }
    }

    void ClearElements_140f9f7f0(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140f9f7f0::ClearElements_140f9f7f0(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140f9f7f0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140f9f7f0

// @f4 0x140f9f870
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140f9f880 {
struct TreePage
{
    uint64_t keys[6];
    TreePage* nextFree;
};

struct PageReleasePolicy {};
struct PageTree;

void BSTBTreePolicy_ClearNode(PageTree* tree, TreePage** root, const PageReleasePolicy* policy,
                   bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(PageTree* tree, TreePage* page);

struct PageTree
{
    void* allocator;
    uint32_t size;
    uint32_t activeSlots;
    TreePage* root;
    TreePage* freePages;

    void BSTBTreePolicy_ClearImpl(bool releaseStorage);
};

void PageTree::BSTBTreePolicy_ClearImpl(bool releaseStorage)
{
    PageReleasePolicy policy;
    BSTBTreePolicy_ClearNode(this, &root, &policy, releaseStorage);
    if (releaseStorage)
    {
        TreePage* page = freePages;
        if (page)
        {
            do
            {
                TreePage* released = page;
                page = page->nextFree;
                BSTObjectArenaScrapAlloc_Deallocate(this, released);
            } while (page);
        }
    }
    size = 0;
}
}   // namespace f4m_140f9f880

// @f4 0x140f9f960
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760> >::Deallocate   bstarray.h:847
namespace f4m_140f9f970 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140f9f970

// @f4 0x140f9f970
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140f9f980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140f9f980

// @f4 0x140f9f9c0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140f9f9d0 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140f9f9d0

// @f4 0x140f9fa30
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::DestructItems   bstarray.inl:1452
namespace f4m_140f9fa40 {
namespace {
    struct ContactListenerData;
}
extern void ContactListenerData_dtor(ContactListenerData* element);

namespace {
    struct ContactListenerData {
        unsigned char storage[88];
        ~ContactListenerData() { ContactListenerData_dtor(this); }
    };
}

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140f9fa40
void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    ContactListenerData* elements = static_cast<ContactListenerData*>(GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        elements[i].~ContactListenerData();
}
}   // namespace f4m_140f9fa40

// @f4 0x140f9fb00
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:1133
namespace f4m_140f9fb10 {
struct Resource;

struct ResourcePointer {
    Resource* object;
};

struct ResourceEntry {
    ResourcePointer value;
    ResourceEntry* next;
};

struct ResourceSet {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* chainEnd;
    void* allocator;
    ResourceEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const Resource* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(const ResourceSet*, ResourceEntry*, uint32_t hash,
    const ResourcePointer& key, ResourcePointer& result);

bool BSTScatterTableBase_GetAtImpl(const ResourceSet* set, const ResourcePointer& key, ResourcePointer& result)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.object, 0);
    return BSTScatterTableKernel_GetAt(set, set->entries, hash, key, result);
}
}   // namespace f4m_140f9fb10

// @f4 0x140f9fc40
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:236
namespace f4m_140f9fc50 {
struct HashEntry_140f9fc50
{
    uint64_t value;     // 00
    HashEntry_140f9fc50* next;    // 08
};

struct HashTable_140f9fc50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140f9fc50* BSTScatterTableKernel_GetNewEntry(HashTable_140f9fc50* table, HashEntry_140f9fc50* entries)
{
    HashEntry_140f9fc50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140f9fc50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140f9fc50

// @f4 0x140f9fc90
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:171
namespace f4m_140f9fca0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140f9fca0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140f9fca0(const Entry_140f9fca0* a_it, const Entry_140f9fca0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140f9fca0* BSTScatterTableKernel_GetOccupied(Entry_140f9fca0* a_begin, Entry_140f9fca0* a_end)
{
    while (IsEmpty_140f9fca0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140f9fca0

// @f4 0x140f9fcb0
// BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >::Hash   bstscattertable.h:1634
namespace f4m_140f9fcc0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140f9fcc0

// @f4 0x140f9fd40
// BSTSingletonSDM<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f9fd50 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_1459d6e08;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_1459d6e08) {
        DAT_1459d6e08->Destroy(false);
        DAT_1459d6e08 = nullptr;
    }
}
}   // namespace f4m_140f9fd50

// @f4 0x140f9fd70
// BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f9fd80 {
// BSRagdollContactListenerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSRagdollContactListenerModifierInterface {
public:
    virtual ~BSRagdollContactListenerModifierInterface();
};

extern BSRagdollContactListenerModifierInterface* g_1459d6e08;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>
struct BSRagdollContactListenerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSRagdollContactListenerModifierInterfaceSDMBase::KillSDM()
{
    if (g_1459d6e08) {
        g_1459d6e08->~BSRagdollContactListenerModifierInterface();
        g_1459d6e08 = nullptr;
    }
}
}   // namespace f4m_140f9fd80

// @f4 0x140f9fda0
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::MoveItems   bstarray.inl:1478
namespace f4m_140f9fdb0 {
struct Anonymous_namespace_ContactListenerData;  // `anonymous_namespace'::ContactListenerData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<`anonymous_namespace'::ContactListenerData, BSTSmallArrayHeapAllocator<1760>>
struct Anonymous_namespace_ContactListenerDataArraySmall1760 : BSTSmallArrayHeapAllocator<1760>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ContactListenerDataArraySmall1760::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 88  /* sizeof(`anonymous_namespace'::ContactListenerData) */);
}
}   // namespace f4m_140f9fdb0

// @f4 0x140f9fde0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_140f9fdf0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_140f9fdf0

// @f4 0x140f9fe60
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_140f9fe70 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140f9fe70

// @f4 0x140f9feb0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:148
namespace f4m_140f9fec0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140f9fec0

// @f4 0x140f9fec0
// BSTSmallArrayHeapAllocator<1760>::QAllocSize   bstsmallarray.inl:28
namespace f4m_140f9fed0 {
unsigned int BSTSmallArrayHeapAllocator_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_140f9fed0

// @f4 0x140f9fed0
// BSTSmallArrayHeapAllocator<1760>::QBuffer   bstsmallarray.inl:68
namespace f4m_140f9fee0 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
};

void* BSTSmallArrayHeapAllocator_QBuffer(TaggedPointer* object)
{
    if ((object->flags & 0x80000000u) != 0)
        return &object->value;
    return object->value;
}
}   // namespace f4m_140f9fee0

// @f4 0x140f9fef0
// BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_140f9ff00 {
// Hands the object back unchanged; used where a predicate wants the pointer.
void* BSTScatterTableEntry_QKey(void* apObject)
{
    return apObject;
}
}   // namespace f4m_140f9ff00

// @f4 0x140f9ff00
// BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem> >::QKey   bstset.h:32
namespace f4m_140f9ff10 {
void* BSTSetKeyValuePolicy_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff10

// @f4 0x140f9ff10
// BSTScrapSet<bhkPhysicsSystem *>::Entry::QKey   bstscrapset.h:41
namespace f4m_140f9ff20 {
void* BSTScrapSet_Entry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff20

// @f4 0x140f9ff20
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QLeftEntryNode   bstbtree.h:180
namespace f4m_140f9ff30 {
// BSTBTreePolicy_Node_QLeftEntryNode: indexed qword field getter, table at 0x30.
// src: reasoned â€” unsigned index keeps the zero-extend + scaled load (L37).
long long BSTBTreePolicy_Node_QLeftEntryNode(void* self, unsigned int index) {
    return *(long long*)((char*)self + 0x30 + (size_t)index * 8);
}
}   // namespace f4m_140f9ff30

// @f4 0x140f9ff30
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QRightEntryNode   bstbtree.h:184
namespace f4m_140f9ff40 {
struct Self140f9ff40 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28;
    void* value;
};

// src: reasoned — returns the element after the one indexed
void* BSTBTreePolicy_Node_QRightEntryNode(Self140f9ff40* self, unsigned int index)
{
    return (&self->value)[index + 1];
}
}   // namespace f4m_140f9ff40

// @f4 0x140f9ff40
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:163
namespace f4m_140f9ff50 {
extern char DAT_1437b2560;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1437b2560;
}
}   // namespace f4m_140f9ff50

// @f4 0x140f9ff50
// BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140f9ff60 {
void* BSTScatterTableEntry_QValue(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff60

// @f4 0x140f9ff60
// BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem> >::QValue   bstset.h:33
namespace f4m_140f9ff70 {
void* BSTSetKeyValuePolicy_QValue(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff70

// @f4 0x140f9ff70
// BSTScrapSet<bhkPhysicsSystem *>::Entry::QValue   bstscrapset.h:43
namespace f4m_140f9ff80 {
void* BSTScrapSet_Entry_QValue(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff80

// @f4 0x140f9ff80
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760> >::Reallocate   bstarray.h:844
namespace f4m_140f9ff90 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6E0>>::Reallocate (vtable slot 1).  src: RTTI
// The shared template cannot take a member named BSTArrayAllocatorFunctor_Reallocate, so this stand-in repeats its layout.
// BSTSmallArrayHeapAllocatorCore_Reallocate: the small-array allocator's Reallocate, given the size of its inline buffer last.
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);

struct BSTSmallArrayAllocatorFunctor6E0
{
    bool BSTArrayAllocatorFunctor_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    void* vtable;     // +00
    void* allocator;  // +08
};

bool BSTSmallArrayAllocatorFunctor6E0::BSTArrayAllocatorFunctor_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(allocator, minCount, frontCount, shiftCount, backCount, itemSize, 0x6E0);
}
}   // namespace f4m_140f9ff90

// @f4 0x140f9ffb0
// BSTSmallArrayHeapAllocator<1760>::Reallocate   bstsmallarray.inl:50
namespace f4m_140f9ffc0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<1760>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 1760);
}
}   // namespace f4m_140f9ffc0

// @f4 0x140f9ffe0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:916
namespace f4m_140f9fff0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140f9fff0
{
    unsigned __int64 key;
    Entry_FUN_140f9fff0* next;
};

struct Table_FUN_140f9fff0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140f9fff0* entries;
};

void BSTScatterTableKernel_SetAt(Table_FUN_140f9fff0* table, Entry_FUN_140f9fff0* entries, unsigned int hash, Entry_FUN_140f9fff0* source);

void BSTScatterTableBase_Rehash(Table_FUN_140f9fff0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140f9fff0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140f9fff0* entries = (Entry_FUN_140f9fff0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140f9fff0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140f9fff0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140f9fff0

// @f4 0x140fa0110
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::Remove   bstarray.inl:1040
namespace f4m_140fa0120 {
struct Elem_140fa0120 {
    uint8_t unk00[0x58];
};

struct SmallArr_140fa0120 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        Elem_140fa0120* heap;
        Elem_140fa0120 local[20];
    };
    BSTArrayBase base;
};

extern void ContactListenerData_dtor(Elem_140fa0120* elem);

void BSTArray_Remove(SmallArr_140fa0120* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        uint32_t isLocal = arr->capacity >> 31;
        Elem_140fa0120* d = isLocal ? arr->local : arr->heap;
        if (d) {
            Elem_140fa0120* p = isLocal ? arr->local : arr->heap;
            if (size) {
                size_t i = size;
                do {
                    ContactListenerData_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem_140fa0120* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        Elem_140fa0120* p = d + index;
        if (count) {
            size_t i = count;
            do {
                ContactListenerData_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        uint32_t moveCount = arr->base.size - index - count;
        Elem_140fa0120* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        arr->base.MoveItems(d2, index, index + count, moveCount, sizeof(Elem_140fa0120));
        arr->base.size -= count;
    }
}
}   // namespace f4m_140fa0120

// @f4 0x140fa0360
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::RemoveFast   bstarray.inl:1146
namespace f4m_140fa0370 {
// One 0x58-byte element.
struct Entry_140fa0370
{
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
};

// Storage for up to 20 entries in place, or a heap block.
struct EntryAllocator_140fa0370
{
    uint32_t capacity;          // bit 31 set while the inline storage is used
    uint32_t unk04;
    union
    {
        Entry_140fa0370 inlineItems[20];
        Entry_140fa0370* heapItems;
    };

    // The entries' storage: the inline block or the heap block.
    Entry_140fa0370* GetItems()
    {
        if (capacity & 0x80000000)
            return inlineItems;
        return heapItems;
    }
};

// The array: its storage, then the shared array header with the size at 0x6e8.
struct EntryArray_140fa0370 : EntryAllocator_140fa0370, BSTArrayBase
{
};

void ContactListenerData_dtor(Entry_140fa0370* entry);

// Removes count entries starting at index: releases each one, then moves the tail down over them.
void BSTArray_RemoveFast(EntryArray_140fa0370* array, uint32_t index, uint32_t count)
{
    uint32_t tail = array->size - index - count;
    uint32_t moved = tail < count ? tail : count;
    Entry_140fa0370* item = array->GetItems() + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        ContactListenerData_dtor(item);
        ++item;
    }
    uint32_t source = array->size - moved;
    array->MoveItems(array->GetItems(), index, source, moved, sizeof(Entry_140fa0370));
    array->size -= count;
}
}   // namespace f4m_140fa0370

// @f4 0x140fa0440
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableH   bstscattertable.h:370
namespace f4m_140fa0450 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140fa0450

// @f4 0x140fa05f0
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_140fa0600 {
struct TreeNode_140fa0600 {
    uint64_t keys[6];
    TreeNode_140fa0600* children[7];
    uint32_t keyCount;
};

struct TreeSplit_140fa0600 {
    uint64_t key;
    TreeNode_140fa0600* right;
    TreeSplit_140fa0600() : right(0) {}
};

struct TreePosition_140fa0600 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_140fa0600(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_140fa0600;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_140fa0600* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_140fa0600* tree, TreeNode_140fa0600* node, uint32_t& splitNeeded,
                   TreeSplit_140fa0600& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_140fa0600& position, bool replace);

struct Tree_140fa0600 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_140fa0600* root;
    TreeNode_140fa0600* freeList;

    TreeNode_140fa0600* AllocNode() {
        TreeNode_140fa0600* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_140fa0600*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl(Tree_140fa0600* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_140fa0600* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_140fa0600* oldRoot = tree->root;
    TreeSplit_140fa0600 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_140fa0600 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_140fa0600* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_140fa0600

// @f4 0x140fa0710
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:1120
namespace f4m_140fa0720 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_140fa0720
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_140fa0720* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_140fa0720
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_140fa0720* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_140fa0720* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_140fa0720* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_140fa0720::BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash();
	return result == 1;
}
}   // namespace f4m_140fa0720

// @f4 0x140fa0810
// BSTBTreePolicy<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScrapSet<bhkPhysicsSystem *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_140fa0820 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_140fa0820

// @f4 0x140fa0880
// hkArrayBase<unsigned int>::_reserve   hkarray.inl:76
namespace f4m_140fa0890 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<uint32_t>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(uint32_t));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_140fa0890

// @f4 0x140fa08e0
// hkArrayBase<unsigned int>::_setSize   hkarray.inl:310
namespace f4m_140fa08f0 {
// src: Havok (hkArrayBase<T>::_setSize for a 4-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element140fa08f0
{
    char data[0x4];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase140fa08f0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase140fa08f0<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase140fa08f0<Element140fa08f0>;
}   // namespace f4m_140fa08f0

// @f4 0x140fa0960
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::assignRange   hkbitfield.inl:96
namespace f4m_140fa0970 {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

template<typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_words;
    int m_numBits;
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x140fa0970
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace f4m_140fa0970

// @f4 0x140fa0be0
// hkString::memSet4   hkstring.inl:210
namespace f4m_140fa0bf0 {
// Reasoned: fills count 32-bit values.
void hkString_memSet4(uint32_t* values, uint32_t value, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        *values++ = value;
}
}   // namespace f4m_140fa0bf0

// @f4 0x140fa0c00
// hkArray<unsigned int,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_140fa0c10 {
struct Container_140fa0c10 {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, Container_140fa0c10* self, int newCapacity, int mode);

uint32_t* hkArray_reserve(Container_140fa0c10* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, wanted, 4);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_140fa0c10

// @f4 0x140fa0c60
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::resize   hkbitfield.inl:596
namespace f4m_140fa0c70 {
typedef int32_t hkResult;

// Reserves room in a Havok array and reports success through result.
// src: reasoned name
extern "C" hkResult* hkArrayUtil_reserve(hkResult* result, void* allocator, void* array, int numElem, int elemSize);

// The engine's default array allocator.  src: reasoned name
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// A bit set: a word array plus the bit count it currently represents.
// src: reasoned name
struct BitArray
{
    uint32_t* m_pWords;             // 0x00
    int32_t m_iSize;                // 0x08
    uint32_t m_uiCapacityAndFlags;  // 0x0c
    int32_t m_iBitCount;            // 0x10
};

// src: reasoned name — sets the bit count and grows the word array to fit.
void hkBitFieldBase_resize(BitArray* self, void* unused, int32_t bitCount)
{
    int32_t& count = self->m_iBitCount;
    count = bitCount;

    int32_t words = (bitCount + 31) >> 5;
    int32_t capacity = (int32_t)(self->m_uiCapacityAndFlags & 0x3fffffff);

    if (capacity < words)
    {
        int32_t grow = words;
        int32_t doubled = capacity + capacity;
        if (grow < doubled)
            grow = doubled;

        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, self, grow, 4);
    }

    self->m_iSize = words;
}
}   // namespace f4m_140fa0c70

// @f4 0x140fa0cd0
// hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >::resize   hkbitfield.h:88
namespace f4m_140fa0ce0 {
// src: Havok (hkBitField: hkArray<hkUint32> words plus the bit count): resizes to numBits bits, keeping one 32-bit
// word per 32 bits (hkArray::setSize through hkArrayUtil::_reserve with the container allocator when it must grow).
// The first argument is not used.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct WordArray140fa0ce0
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(uint32_t));
        }
        m_size = n;
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField140fa0ce0
{
public:
    void resize(int unused, int numBits);

    WordArray140fa0ce0 m_words;   // 00
    int m_numBits;                // 10
};

void hkBitField140fa0ce0::resize(int unused, int numBits)
{
    m_numBits = numBits;
    m_words.setSize((numBits + 31) >> 5);
}
}   // namespace f4m_140fa0ce0

// @f4 0x140fa0d40
// hkArray<unsigned int,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_140fa0d50 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint32_t, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint32_t));
    }
    m_size = n;
}
}   // namespace f4m_140fa0d50

// @f4 0x140fa0da0
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::setSizeAndFill   hkbitfield.inl:605
namespace f4m_140fa0db0 {
template <class Words>
struct hkBitFieldStorage {
  Words m_words;
  int m_numBits;
  int getSize() const { return m_numBits; }
  void resize(int startBit, int numBits) {
    m_numBits = numBits;
    const int numWords = ((numBits + 31) >> 5);
    m_words.setSize(numWords);
  }
};

template <class Storage>
class hkBitFieldBase {
public:
  Storage m_storage;
  int getSize() const { return m_storage.getSize(); }
  void resize(int startBit, int numBits) { m_storage.resize(startBit, numBits); }
  void fillUnusedBits(int fillValue);
  void assignRange(int startBit, int numBits, int bitVal);
  void setSizeAndFill(int startBit, int numNewBits, int fillValue);
};

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::fillUnusedBits(int fillValue) {
  int arrayIndex = (getSize() - 1) >> 5;
  hkUint32 &word = m_storage.m_words[arrayIndex];
  int usedBitsInLastWord = getSize() - (arrayIndex << 5);
  if (usedBitsInLastWord < 32) {
    int a = 0xffffffff;
    a <<= usedBitsInLastWord;
    if (fillValue == 0) {
      a = ~a;
      word &= a;
    } else {
      word |= a;
    }
  }
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::assignRange(int startBit, int numBits, int bitVal) {
  const int endBit = startBit + numBits;
  const int sWord = (startBit >> 5);
  const int eWord = (endBit >> 5);
  const int sMask = (-1 << (startBit & 31));
  const int eMask = ~(-1 << (endBit & 31));
  const hkUint32 c = (hkUint32)-bitVal;
  hkUint32 *__restrict words = m_storage.m_words.begin();
  if (sWord != eWord) {
    words[sWord] = (words[sWord] & (~sMask)) | (c & sMask);
    if (eMask) {
      words[eWord] = (words[eWord] & (~eMask)) | (c & eMask);
    }
    hkString::memSet4(&words[sWord + 1], -bitVal, eWord - sWord - 1);
  } else {
    const int mask = sMask & eMask;
    if (mask) {
      words[sWord] = (words[sWord] & (~mask)) | (c & mask);
    }
  }
}

// src: PC_PDB_2019 0x140fa0db0
template <class Storage>
void hkBitFieldBase<Storage>::setSizeAndFill(int startBit, int numNewBits, int fillValue) {
  const int numOrigBits = getSize();
  if ((numOrigBits > 0) && (numOrigBits < numNewBits)) {
    fillUnusedBits(fillValue);
  }
  resize(startBit, numNewBits);
  if (numNewBits > numOrigBits) {
    assignRange(numOrigBits, numNewBits - numOrigBits, fillValue);
  }
}

template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::setSizeAndFill(int, int, int);
}   // namespace f4m_140fa0db0

// @f4 0x140fa0f00
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::trySetSize   hkbitfield.inl:655
namespace f4m_140fa0f10 {
// src: Havok (hkBitField::setSizeAndFill shape: hkArray<hkUint32> words plus the bit count). Reserves one 32-bit
// word per 32 bits (hkArrayUtil::_reserve with the container allocator); on failure returns HK_FAILURE, otherwise
// resizes and fills the bits (hkBitFieldBase_setSizeAndFill) and returns HK_SUCCESS.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    bool operator!=(int value) const { return m_enum != value; }

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct WordArray140fa0f10
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            return hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(uint32_t));
        }
        return hkResult(0);
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField140fa0f10
{
public:
    hkResult setSizeAndFill(int startBit, int numBits, int fillValue);
    void hkBitFieldBase_setSizeAndFill(int startBit, int numBits, int fillValue);

    WordArray140fa0f10 m_words;   // 00
    int m_numBits;                // 10
};

hkResult hkBitField140fa0f10::setSizeAndFill(int startBit, int numBits, int fillValue)
{
    hkResult result = m_words.reserve((numBits + 31) >> 5);
    if (result != 0)
        return hkResult(1);
    hkBitFieldBase_setSizeAndFill(startBit, numBits, fillValue);
    return hkResult(0);
}
}   // namespace f4m_140fa0f10

// @f4 0x142ab41d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab41e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab41e0

// @f4 0x142ab41e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab41f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab41f0

// @f4 0x142ab41f0
// `anonymous namespace'::`dynamic initializer for 'ContactListenerDataA''   bsragdollcontactlistenermodifierinterface.cpp:54
namespace f4m_142ab4200 {
struct GlobalObject;
extern GlobalObject DAT_1437b2558;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_ContactListenerDataA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ContactListenerDataA()
{
    BSTArrayBase_ctor(&DAT_1437b2558);
    return atexit_f(destroy_ContactListenerDataA);
}
}   // namespace f4m_142ab4200

// @f4 0x142ab4210
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4220 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4220

// @f4 0x142ab4220
// `anonymous namespace'::`dynamic initializer for 'QueueLock''   bsragdollcontactlistenermodifierinterface.cpp:36
namespace f4m_142ab4230 {
extern uint32_t DAT_145ad6af4;

void init_QueueLock()
{
    DAT_145ad6af4 = 0;
}
}   // namespace f4m_142ab4230

// @f4 0x142ab4230
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab4240 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab4240

// @f4 0x142ab4250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6b14;
extern float DAT_145ad6b18;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6b14 = fBS2HkScaleSC_f;
    DAT_145ad6b18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4260

// @f4 0x142ab4280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6b04;
extern float DAT_145ad6b08;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6b04 = fHk2BSScaleSC;
    DAT_145ad6b08 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4290

// @f4 0x142be8090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be80a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be80a0

// @f4 0x142be80a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be80b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be80b0

// @f4 0x142be80b0
// `anonymous namespace'::`dynamic atexit destructor for 'ContactListenerDataA''
namespace f4m_142be80c0 {
struct ContactListenerData {
    uint8_t unk00[0x58];
};

struct ContactListenerDataA {
    uint32_t flag;
    uint8_t unk04[4];
    ContactListenerData* data;
};

struct ContactListenerCount {
    uint32_t count;
};

extern ContactListenerDataA DAT_1437b1e70;
extern ContactListenerCount DAT_1437b2558;

void ContactListenerData_dtor(ContactListenerData* entry);
extern "C" void* BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(ContactListenerCount* array);

// src: PC_PDB_2019 0x142be80c0
__forceinline void Help_1(uint32_t flagBits, ContactListenerData*& current, ContactListenerData* data, uint32_t count)
{
    if (flagBits == 0)
        current = data;

    if (count != 0)
    {
        int64_t remaining = count;
        do
        {
            ContactListenerData_dtor(current);
            ++current;
        } while (--remaining != 0);
    }

    BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_1437b1e70);
    DAT_1437b2558.count = 0;
}

void destroy_ContactListenerDataA()
{
    uint32_t flagBits = (&DAT_1437b1e70.flag)[0] >> 31;
    ContactListenerData* data = DAT_1437b1e70.data;

    if (flagBits != 0 || data != 0)
    {
        ContactListenerData* current = (ContactListenerData *)(&DAT_1437b1e70.data);
        Help_1(flagBits, current, data, ((&DAT_1437b2558.count)[0]));
    }
    BSTArrayBase_dtor(&DAT_1437b2558);
}
}   // namespace f4m_142be80c0
