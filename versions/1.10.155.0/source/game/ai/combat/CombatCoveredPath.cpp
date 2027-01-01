#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <float.h>
#include <cstdint>

// @f4 0x1408ab1f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408ab200 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408ab200

// @f4 0x1408ab240
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408ab250 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408ab250 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408ab250 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408ab250* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1408ab250* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1408ab250** item)
{
    EntryManager1408ab250* manager = DAT_1458cd0a0;
    Entry1408ab250* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408ab250

// @f4 0x1408ab2d0
// <lambda_de0a6945a4253e55337ae6882e1abf9a>::operator()   combatpathingrequest.h:70
namespace f4m_1408ab2e0 {
struct Node_1408ab2e0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408ab2e0* a_node, Node_1408ab2e0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1408ab2e0
{
    Node_1408ab2e0* node;
};

uint32_t lambda_de0a6945_op_call(NodeRef_1408ab2e0* a_this, Node_1408ab2e0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408ab2e0

// @f4 0x1408ab340
// <lambda_2ebd2f63b1c7271fe17ca25e97e682e0>::operator()   combatpathingrequest.h:71
namespace f4m_1408ab350 {
struct Node_1408ab350
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408ab350* a_node, Node_1408ab350* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1408ab350
{
    Node_1408ab350* node;
};

uint32_t lambda_2ebd2f63_op_call(NodeRef_1408ab350* a_this, Node_1408ab350* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408ab350

// @f4 0x1408ab3b0
// <lambda_ceabc43e3b0a583d6c94361bd08ff505>::operator()   combatpathingrequest.h:72
namespace f4m_1408ab3c0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_ceabc43e_op_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408ab3c0

// @f4 0x1408ab410
// CombatCoveredPath::CombatCoveredPath   combatcoveredpath.cpp:100
namespace f4m_1408ab420 {
extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

class CombatPath : public CombatObject
{
public:
    CombatPath() : unk10(0), unk30(0)
    {
        unk20[0] = -3.402823466e+38F;
        unk20[1] = -3.402823466e+38F;
        unk20[2] = -3.402823466e+38F;
        unk20[3] = -3.402823466e+38F;
        unk38 = 0;
    }

    uint32_t unk10;
    void* unk18;
    float unk20[4];
    void* unk30;
    uint32_t unk38;
};

struct PathLinks
{
    PathLinks() : unk00(0), unk08(0), unk10(0), unk18(0) {}
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};
struct PathPointer
{
    PathPointer() : object(0) {}
    void* object;
};
struct FloatPair
{
    FloatPair() : unk00(-3.402823466e+38F), unk04(-3.402823466e+38F) {}
    float unk00;
    float unk04;
};
// src: RTTI
class CombatCoveredPath : public CombatPath
{
public:
    CombatCoveredPath();
    void* unk40;
    PathLinks unk48;
    PathPointer unk68;
    FloatPair unk70;
};
CombatCoveredPath::CombatCoveredPath()
{
}
}   // namespace f4m_1408ab420

// @f4 0x1408ab490
// CombatCoveredPath::CombatCoveredPath   combatcoveredpath.cpp:107
namespace f4m_1408ab4a0 {
struct Actor;

struct AITimer
{
    uint32_t mTime;
    uint32_t mLastUpdateTime;
};

struct CombatCoveredPath
{
    void* vftable;
    __declspec(align(64)) uint32_t eInternalState;
    void* spCoveredPath;
    void* spCoverLocation;
    void* spCoverSearchResult;
    void* spAimController;
    void* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

extern unsigned char DAT_142d0e938[];
void CombatPath_ctor(void*, Actor*, uint64_t);

void* CombatCoveredPath_ctor(CombatCoveredPath* apThis, Actor* apActor, uint64_t aParameters)
{
    CombatPath_ctor(apThis, apActor, aParameters);
    apThis->vftable = DAT_142d0e938;
    apThis->eInternalState = 0;
    apThis->spCoveredPath = 0;
    apThis->spCoverLocation = 0;
    apThis->spCoverSearchResult = 0;
    (&apThis->spAimController)[0] = 0;
    apThis->spSuppressiveFireBehavior = 0;
    void* result = apThis;
    apThis->CoverTimer.mTime = 0xff7fffff;
    apThis->CoverTimer.mLastUpdateTime = 0xff7fffff;
    return result;
}
}   // namespace f4m_1408ab4a0

// @f4 0x1408ab4e0
// CombatCoveredPath::~CombatCoveredPath   combatcoveredpath.cpp:112
namespace f4m_1408ab4f0 {
struct RefCountedObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;

    void Release()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
    }
};

void CombatCoveredPath_LeaveCoverLocation(void* self);
void CombatPath_dtor(void* self);

struct CombatCoveredPath {
    virtual ~CombatCoveredPath();
    unsigned char baseData[0x40];
    RefCountedObject* member48;
    RefCountedObject* member50;
    RefCountedObject* member58;
    RefCountedObject* member60;
    RefCountedObject* member68;
};

// src: RTTI (vtable ??_7CombatCoveredPath@@6B@; dtor symbol ??1CombatCoveredPath@@UEAA@XZ)
CombatCoveredPath::~CombatCoveredPath()
{
    CombatCoveredPath_LeaveCoverLocation(this);
    if (member68) member68->Release();
    if (member60) member60->Release();
    if (member58) member58->Release();
    if (member50) member50->Release();
    if (member48) member48->Release();
    CombatPath_dtor(this);
}
}   // namespace f4m_1408ab4f0

// @f4 0x1408ab580
// CombatCoveredPath::Update   combatcoveredpath.cpp:119
namespace f4m_1408ab590 {
void CombatCoveredPath_UpdateCover(__int64);
void CombatCoveredPath_UpdateCoveredPath(__int64);
void CombatCoveredPath_UpdateQueuedPath(__int64);
void CombatPath_Update(__int64);
void CombatPath_SetLastState(__int64, int);

void CombatCoveredPath_Update(__int64 obj)
{
    unsigned int value;
    value = *(int*)((char*)obj + 0x14);
    if (value + -4 > 2) {
        CombatPath_SetLastState(obj, value);
        if ((((unsigned int)*(int*)((char*)obj + 0x40) - 7) & -3) != 0) {
            if (*(__int64*)((char*)obj + 0x48) != 0) {
                CombatCoveredPath_UpdateCoveredPath(obj);
                return;
            }
            if (*(__int64*)((char*)obj + 0x50) == 0) goto done;
            if (((unsigned char)((unsigned int)*(int*)((char*)obj + 0x38) >> 13) & 1) == 0) goto done;
            CombatCoveredPath_UpdateCover(obj);
            return;
        }
        CombatCoveredPath_UpdateQueuedPath(obj);
        return;
    }
    if (value != 4) goto done2;
    done:
    CombatPath_Update(obj);
    return;
    done2:
    return;
}
}   // namespace f4m_1408ab590

// @f4 0x1408ab610
// CombatCoveredPath::Queue   combatcoveredpath.cpp:597
namespace f4m_1408ab620 {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x40; virtual slot 26 cancels it.
class StatedRequest_40 {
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
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0x28];
    uint32_t outerState;    // 40
};

void CombatPath_SetState(StatedRequest_40* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatCoveredPath_Queue(StatedRequest_40* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->outerState = 7;
}
}   // namespace f4m_1408ab620

// @f4 0x1408ab650
// CombatCoveredPath::Start   combatcoveredpath.cpp:580
namespace f4m_1408ab660 {
struct CombatCoveredPath;
struct Object2;

struct CombatCoveredPath
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual Object2* vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x28];
    int m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x144];
    unsigned int m144; // +0x144
};

void CombatCoveredPath_BeginPath(CombatCoveredPath*);
void* CombatPath_SetState(CombatCoveredPath*, int);

void CombatCoveredPath_Start(CombatCoveredPath* apThis)
{
    int value3;
    void* result;
    Object2* result2;
    void* result3;
    if (apThis->m40 != 8)
    {
        if (((unsigned int)(apThis->m14 - 5)) > 1)
        {
            result = apThis->vf26();
        }
        if (apThis->m14 == 2)
        {
            result2 = (Object2*)apThis->vf17();
            if (!((((uint8_t)(result2->m144 >> 1) & 1)) == 0 || ((*(unsigned char*)&result2->m144) & 1) == 0))
            {
                value3 = 2;
                goto L_55;
            }
        }
        value3 = 1;
        L_55: ;
        result3 = CombatPath_SetState(apThis, value3);
        apThis->m40 = 7;
        return;
    }
    CombatCoveredPath_BeginPath(apThis);
}
}   // namespace f4m_1408ab660

// @f4 0x1408ab6d0
// CombatCoveredPath::SetSpeed   combatcoveredpath.cpp:609
namespace f4m_1408ab6e0 {
// src: reasoned name. The listener told about changes (virtual slots 13 and 14).
class ChangeListener {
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
    virtual void SetValue(float value);    // 0D (reasoned name)
    virtual void SetState(uint32_t state);  // 0E (reasoned name)
};

// src: reasoned name. An object with a listener at +0x48.
struct ListenedObject {
    char unk00[0x48];
    ChangeListener* listener;  // 48
};

void CombatPath_SetSpeed(ListenedObject* object, uint32_t state);  // sets the state

// src: reasoned name. Sets the state and tells the listener, when there is one.
void CombatCoveredPath_SetSpeed(ListenedObject* object, uint32_t state)
{
    CombatPath_SetSpeed(object, state);
    if (object->listener) {
        object->listener->SetState(state);
    }
}
}   // namespace f4m_1408ab6e0

// @f4 0x1408ab710
// CombatCoveredPath::SetSpeed   combatcoveredpath.cpp:618
namespace f4m_1408ab720 {
// src: reasoned name. The listener told about changes (virtual slots 13 and 14).
class ChangeListener {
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
    virtual void SetValue(float value);    // 0D (reasoned name)
    virtual void SetState(uint32_t state);  // 0E (reasoned name)
};

// src: reasoned name. An object with a listener at +0x48.
struct ListenedObject {
    char unk00[0x48];
    ChangeListener* listener;  // 48
};

void CombatPath_SetSpeed_2(ListenedObject* object, float value);  // sets the value

// src: reasoned name. Sets the value and tells the listener, when there is one.
void CombatCoveredPath_SetSpeed_2(ListenedObject* object, float value)
{
    CombatPath_SetSpeed_2(object, value);
    if (object->listener) {
        object->listener->SetValue(value);
    }
}
}   // namespace f4m_1408ab720

// @f4 0x1408ab750
// CombatCoveredPath::SetAccelerationDecelerationMult   combatcoveredpath.cpp:628
namespace f4m_1408ab760 {
struct CombatPath;

struct PathFollower
{
    struct Dispatch
    {
        void (*operations[15])();
        void (*update)(PathFollower* follower, float elapsed, float movement);
    };

    const Dispatch* dispatch;
};

struct CombatPath
{
    uint8_t pathState[0x48];
    PathFollower* follower;
};

void CombatPath_SetAccelerationDecelerationMult(CombatPath* path, float elapsed, float movement);

void CombatCoveredPath_SetAccelerationDecelerationMult(CombatPath* path, float elapsed, float movement)
{
    CombatPath_SetAccelerationDecelerationMult(path, elapsed, movement);
    PathFollower* follower = path->follower;
    if (follower)
        follower->dispatch->update(follower, elapsed, movement);
}
}   // namespace f4m_1408ab760

// @f4 0x1408ab7a0
// CombatCoveredPath::GetPathDestination   combatcoveredpath.cpp:638
namespace f4m_1408ab7b0 {
class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (pointer types and intrusive policy)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 (template name); storage and count use the shared array bases.
template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 (class layout)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 (class name); location and stride inferred from indexing.
class BSPathingNode
{
public:
    BSPathingLocation Location;

private:
    uint64_t unresolved030, unresolved038, unresolved040;
};

// src: PC_PDB_2019 (class and method names); array layout inferred from its allocator and count.
class BSPathingSolution
{
public:
    BSPathingNode* GetLastNode()
    {
        if (nodes.GetSize() == 0)
            return nullptr;
        return &nodes[nodes.GetSize() - 1];
    }

private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

// src: PC_PDB_2019 (class name); solution field inferred from its node array.
class CombatPathingRequest
{
private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088, unresolved090, unresolved098;
    uint64_t unresolved0A0, unresolved0A8, unresolved0B0, unresolved0B8;
    uint64_t unresolved0C0, unresolved0C8, unresolved0D0, unresolved0D8;
    uint64_t unresolved0E0, unresolved0E8, unresolved0F0, unresolved0F8;
    uint64_t unresolved100, unresolved108, unresolved110, unresolved118;
    uint64_t unresolved120, unresolved128, unresolved130, unresolved138;
    uint64_t unresolved140, unresolved148, unresolved150, unresolved158;
    uint64_t unresolved160, unresolved168;

public:
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 (class and destination member); request accessor inferred from use.
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual const CombatPathingRequest* GetPathingRequest() const;

private:
    uint64_t unresolved008, unresolved010, unresolved018, unresolved020;
    uint64_t unresolved028, unresolved030, unresolved038;
};

// src: PC_PDB_2019 (class layout)
class CombatCoveredPath : public CombatPath
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

private:
    uint32_t eInternalState;
    NiPointer<CombatPath> spCoveredPath;
};

// src: PC_PDB_2019 0x1408ab7b0
bool CombatCoveredPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    const CombatPath& basePath = *this;
    const CombatPath* coveredPath = spCoveredPath;
    bool foundDestination = true;
    if (coveredPath)
    {
        const CombatPathingRequest& request = *coveredPath->GetPathingRequest();
        arDestination = request.spSolution->GetLastNode()->Location;
    }
    else
    {
        foundDestination = basePath.CombatPath::GetPathDestination(arDestination);
    }

    return foundDestination;
}
}   // namespace f4m_1408ab7b0

// @f4 0x1408ab960
// CombatCoveredPath::CheckFinalPathSegment   combatcoveredpath.cpp:687
namespace f4m_1408ab970 {
// src: reasoned name. An object tested before the general check: flags at +0x38, a kind at +0x40 and two links.
struct GatedObject {
    char unk00[0x38];
    uint32_t flags;  // 38
    char unk3C[4];
    int32_t kind;    // 40
    char unk44[4];
    void* first;     // 48
    void* second;    // 50

    bool IsHeld() const { return (flags >> 13) & 1; }
};

bool CombatPath_CheckFinalPathSegment(GatedObject* object);  // the general check

// src: reasoned name. False while the object is linked (or held through its second link) or of kind 7; else the
// general check.
bool CombatCoveredPath_CheckFinalPathSegment(GatedObject* object)
{
    if (object->first || (object->second && object->IsHeld())) {
        return false;
    }
    if (object->kind != 7) {
        return CombatPath_CheckFinalPathSegment(object);
    }
    return false;
}
}   // namespace f4m_1408ab970

// @f4 0x1408abc60
// CombatCoveredPath::SaveGame   combatcoveredpath.cpp:695
namespace f4m_1408abc70 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	Member70_Object k70;
};

void CombatPath_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatObjectT_Save_2(unsigned __int64, unsigned __int64);
unsigned __int64 AITimer_SaveGame(void*, unsigned __int64);
void BGSSaveGameBuffer_SaveDataEndian(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);

void CombatCoveredPath_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPath_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u48);
	CombatObjectT_Save(auiArg1, apThis->u50);
	CombatObjectT_Save(auiArg1, apThis->u58);
	CombatObjectT_Save(auiArg1, apThis->u60);
	CombatObjectT_Save_2(auiArg1, apThis->u68);
	unsigned __int64 r6 = AITimer_SaveGame(&apThis->k70, auiArg1);
	unsigned __int64 v0 = r6;
	BGSSaveGameBuffer_SaveDataEndian(auiArg1, &apThis->k40, 4, 4, 0);
}
}   // namespace f4m_1408abc70

// @f4 0x1408abcf0
// CombatCoveredPath::LoadGame   combatcoveredpath.cpp:711
namespace f4m_1408abd00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};
struct vc4 {
    virtual void s0();
    virtual void s1();
};
struct vc5 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction[];
extern unsigned char CombatEventT_uiEventID[];
__int64 BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 CombatEventSource_Register(__int64, int, __int64);
void CombatPtr_ctor(__int64, __int64);
void BGSLoadGameBuffer_LoadDataEndian(__int64, __int64, int, int);
void AITimer_LoadGame(__int64, __int64);
__int64 CombatObjectT_Load(__int64);
__int64 CombatObjectT_Load_2(__int64);
void CombatPath_LoadGame();

void CombatCoveredPath_LoadGame(__int64 a0, __int64 a1)
{
    struct { __int64 q[5]; } lframe;
    
    
    
    __int64 v1024;
    __int64 v1033;
    unsigned int v1034;
    __int64 v1035;
    
    __int64 v1054;
    __int64 v1063;
    __int64 v1064;
    
    __int64 v1083;
    __int64 v1092;
    __int64 v1093;
    
    __int64 v1112;
    __int64 v1121;
    __int64 v1122;
    
    __int64 v1141;
    __int64 v1150;
    __int64 v1151;
    __int64 v1165;
    
    unsigned int v1180;
    __int64 v1181;
    
    
    unsigned int v1197;
    __int64 v1198;
    __int64 v1199;
    int v_lh0;
    __int64 v1204;
    __int64 v1213;
    unsigned int v1214;
    __int64 v1215;
    
    unsigned int v1230;
    __int64 v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1246;
    unsigned int v1248;
    __int64 v1249;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t16;
    int t18;
    __int64 t20;
    int t22;
    __int64 t28;
    int t30;
    __int64 t32;
    int t34;
    __int64 t40;
    int t42;
    __int64 t44;
    int t46;
    __int64 t52;
    int t54;
    __int64 t56;
    int t58;
    unsigned char t72;
    __int64 t79;
    unsigned int t81;
    
    
    CombatPath_LoadGame();
    
    v1024 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1033 = (__int64)(*(__int64*)((char*)(a0) + 72));
    v1034 = (unsigned int)((int)(-1));
    if (v1033 != v1024) {
        if (v1024 != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(v1024) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(a0) + 72) = (__int64)(v1024);
        if (v1033 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1033) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1035 = (__int64)(*(__int64*)((char*)(v1033)));
                ((vc0*)(v1033))->s1();
            }
        }
    }
    
    v1054 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1063 = (__int64)(*(__int64*)((char*)(a0) + 80));
    if (v1063 != v1054) {
        if (v1054 != (__int64)0) {
            t16 = (__int64)((__int64)&*(int*)((char*)(v1054) + 8));
            t18 = (int)_InterlockedIncrement((long*)(t16));
        }
        *(__int64*)((char*)(a0) + 80) = (__int64)(v1054);
        if (v1063 != (__int64)0) {
            t20 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t22 = (int)_InterlockedDecrement((long*)(t20));
            if (t22 == (int)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1063)));
                ((vc1*)(v1063))->s1();
            }
        }
    }
    
    v1083 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1092 = (__int64)(*(__int64*)((char*)(a0) + 88));
    if (v1092 != v1083) {
        if (v1083 != (__int64)0) {
            t28 = (__int64)((__int64)&*(int*)((char*)(v1083) + 8));
            t30 = (int)_InterlockedIncrement((long*)(t28));
        }
        *(__int64*)((char*)(a0) + 88) = (__int64)(v1083);
        if (v1092 != (__int64)0) {
            t32 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            t34 = (int)_InterlockedDecrement((long*)(t32));
            if (t34 == (int)0) {
                v1093 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc2*)(v1092))->s1();
            }
        }
    }
    
    v1112 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1121 = (__int64)(*(__int64*)((char*)(a0) + 96));
    if (v1121 != v1112) {
        if (v1112 != (__int64)0) {
            t40 = (__int64)((__int64)&*(int*)((char*)(v1112) + 8));
            t42 = (int)_InterlockedIncrement((long*)(t40));
        }
        *(__int64*)((char*)(a0) + 96) = (__int64)(v1112);
        if (v1121 != (__int64)0) {
            t44 = (__int64)((__int64)&*(int*)((char*)(v1121) + 8));
            t46 = (int)_InterlockedDecrement((long*)(t44));
            if (t46 == (int)0) {
                v1122 = (__int64)(*(__int64*)((char*)(v1121)));
                ((vc3*)(v1121))->s1();
            }
        }
    }
    
    v1141 = (__int64)CombatObjectT_Load_2((__int64)(a1));
    v1150 = (__int64)(*(__int64*)((char*)(a0) + 104));
    if (v1150 != v1141) {
        if (v1141 != (__int64)0) {
            t52 = (__int64)((__int64)&*(int*)((char*)(v1141) + 8));
            t54 = (int)_InterlockedIncrement((long*)(t52));
        }
        *(__int64*)((char*)(a0) + 104) = (__int64)(v1141);
        if (v1150 != (__int64)0) {
            t56 = (__int64)((__int64)&*(int*)((char*)(v1150) + 8));
            t58 = (int)_InterlockedDecrement((long*)(t56));
            if (t58 == (int)0) {
                v1151 = (__int64)(*(__int64*)((char*)(v1150)));
                ((vc4*)(v1150))->s1();
            }
        }
    }
    v1165 = (__int64)(a0 + (__int64)112);
    
    AITimer_LoadGame((__int64)(v1165), (__int64)(a1));
    v1180 = (unsigned int)((int)4);
    v1181 = (__int64)(a0 + (__int64)64);
    
    
    BGSLoadGameBuffer_LoadDataEndian((__int64)(a1), (__int64)(v1181), (int)((int)(v1180)), (int)((int)(v1180)));
    v1197 = (unsigned int)(*(unsigned int*)((char*)(a0) + 16));
    v1198 = (__int64)((__int64)&lframe);
    v1199 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1197);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    v1204 = (__int64)BSPointerHandleManagerInterface_GetSmartPointer((__int64)(v1199), (__int64)(v1198));
    v1213 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1213 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1213) + 808) != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(a0) + 80) != (__int64)0) {
                v1214 = (unsigned int)(*(unsigned int*)((char*)(a0) + 56));
                unsigned int v1214b = v1214 >> 13;
                t72 = (unsigned char)((unsigned char)(v1214b) & (unsigned char)1);
                if (t72 != (unsigned char)0) {
                    v1215 = (__int64)((__int64)&lframe + (__int64)16);
                    
                    CombatPtr_ctor((__int64)(v1215), (__int64)(a0));
                    v1230 = (unsigned int)((int)(*(int*)CombatEventT_uiEventID));
                    v1231 = (__int64)((__int64)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction);
                    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1231);
                    v1232 = (__int64)(*(__int64*)((char*)(v1213) + 808));
                    v1233 = (__int64)((__int64)&lframe + (__int64)16);
                    v1204 = (__int64)CombatEventSource_Register((__int64)(v1232), (int)((int)(v1230)), (__int64)(v1233));
                }
            }
        }
        v1246 = (__int64)(v1213 + (__int64)32);
        t79 = (__int64)((__int64)&*(int*)((char*)(v1246) + 8));
        v1248 = (int)_InterlockedDecrement((long*)(t79));
        t81 = (unsigned int)(v1248 & (unsigned int)1023);
        if (t81 == (unsigned int)0) {
            v1249 = (__int64)(*(__int64*)((char*)(v1246)));
            v1204 = (__int64)((vc5*)(v1246))->s1();
        }
    }
}
}   // namespace f4m_1408abd00

// @f4 0x1408abec0
// CombatCoveredPath::UpdateCover   combatcoveredpath.cpp:279
namespace f4m_1408abed0 {
class HandleManager;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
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
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <>
class NiPointer<Actor>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
    NiPointer& operator=(Actor* apObject)
    {
        if (m_pObject != apObject)
        {
            Actor* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator Actor*() const { return m_pObject; }
    Actor* operator->() const { return m_pObject; }
    Actor& operator*() const { return *m_pObject; }

    Actor* m_pObject;
    Actor* unk08;
};

struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern float AITimer_fTimer;
extern float DAT_143721878;
extern float DAT_143721860;

extern "C" bool CombatCoverActorUtilities_StartAttackFromCover(Actor* actor);

struct CoverTimerType
{
    float fStartTime;
    float fTargetTime;

    void Reset(float fT, float fI) { fStartTime = fT; fTargetTime = fI; }
    void ExtendTo(float fT) { fTargetTime = fT + AITimer_fTimer - fStartTime; }
};

class CombatAimController : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    unsigned int uiFlags;

    bool IsBitSet(unsigned int uiBit) const { return (uiFlags & (1u << uiBit)) != 0; }
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int unk18;
    unsigned int uiShotsLeft;
    unsigned int uiShotsTotal;
};

class CombatPath
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle() const { return hActor; }

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

class CombatCoveredPath : public CombatPath
{
protected:
    void Repath();
    void UpdateCover();

    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    CoverTimerType CoverTimer;
};

// src: PC_PDB_2019 0x1408abed0
void CombatCoveredPath::UpdateCover()
{
    float fCurrentTime = CoverTimer.fStartTime;
    float fMaxTime = AITimer_fTimer;
    float fRemaining = fMaxTime - fCurrentTime;
    if (!(fRemaining >= CoverTimer.fTargetTime))
        return;
    CoverTimer.ExtendTo(DAT_143721878);

    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetActorHandle(), spactor);

    Actor* pActor = spactor;

    if (pActor != 0)
    {
        CombatAimController* pAim = spAimController;
        if (pAim != 0)
        {
            if (!pAim->IsBitSet(0))
            {
                goto doAttack;
            }
            if (pAim->IsBitSet(14))
            {
            doAttack:
                if (CombatCoverActorUtilities_StartAttackFromCover(pActor))
                {
                    spAimController->uiFlags &= 0xffffbfffu;
                    CoverTimer.Reset(AITimer_fTimer, DAT_143721860);
                    goto releaseActor;
                }
            }
        }
    }

    {
        CombatSuppressiveFireBehavior* pBehavior = spSuppressiveFireBehavior;
        if (pBehavior != 0)
        {
            if (!pBehavior->uiShotsLeft ||
                pBehavior->m_uiRefCount < (pBehavior->uiShotsLeft != pBehavior->uiShotsTotal ? 2u : 1u))
            {
                spSuppressiveFireBehavior = 0;
            }
            else
            {
                goto releaseActor;
            }
        }
    }
    Repath();

releaseActor:
    if (spactor.m_pObject)
        spactor.m_pObject->DecRefCount();
}
}   // namespace f4m_1408abed0

// @f4 0x1408acd50
// CombatCoveredPath::StartQueuedPath   combatcoveredpath.cpp:484
namespace f4m_1408acd60 {
class Actor;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatPathController;
class CombatSuppressiveFireBehavior;
class BSPathingRequest;

// Stand-in for the engine's ref-counted pointer (one member, no code of its own is used here).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Stand-in for the combat flag word: the accessors the combat code uses on it.
template <class T>
struct CombatFlagsT
{
    T Flags;

    bool IsSet(unsigned int bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }

    void ClearFlag(T mask)
    {
        Flags &= ~mask;
    }
};

// Stand-in for the path request: only the flag word's offset is known; the rest is left as gaps.
class CombatPathingRequest
{
public:
    enum FLAG_BIT
    {
        FINISHED = 0,
        BUILT = 1,
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;
    CombatFlagsT<unsigned int> Flags;
};

// Stand-in for the combat object base: the virtual slots up to the path's own.
class CombatObject
{
public:
    virtual ~CombatObject() = 0;
    virtual void DeleteThis() = 0;
    virtual unsigned int GetObjectType() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadGameBuffer* buffer) = 0;

    unsigned int uiRefCount;
};

// Stand-in for the base path: virtual slots in vtable order, members at their offsets.
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };

    enum SPEED
    {
        SPEED_NONE = 0,
    };

    enum FLAG
    {
        HAS_CHILD_PATH = 2,
    };

    virtual void Update() = 0;
    virtual void Queue() = 0;
    virtual void Start() = 0;
    virtual void* GetPathDestination(unsigned int index) = 0;
    virtual bool GetPathDestination(BSPathingLocation& location) const = 0;
    virtual bool GetPathDistance(float& distance) const = 0;
    virtual bool CheckFinalPathSegment() const = 0;
    virtual bool CalculatePathLocation(float distance, NiPoint3& location) const = 0;
    virtual void SetSpeed(float speed) = 0;
    virtual void SetSpeed(SPEED speed) = 0;
    virtual void SetAccelerationDecelerationMult(float acceleration, float deceleration) = 0;
    virtual void* GetPathRequest(unsigned int index) = 0;
    virtual CombatPathingRequest* GetRequest() = 0;
    virtual BSPathingRequest* GetPathingRequest() = 0;
    virtual unsigned int GetPathType() = 0;
    virtual unsigned int GetRequestType() = 0;
    virtual void BuildRequest(CombatFlagsT<int64_t> flags) = 0;
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;

protected:
    bool StartQueuedPath();
    void SetState(STATE state);
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QFinished() const { return eState == COMPLETED || eState == FAILED; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// The covered path (the class whose function this is): members at their offsets.
class CombatCoveredPath : public CombatPath
{
protected:
    bool StartQueuedPath();

    STATE eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

// src: PC_PDB_2019 0x1408acd60
bool CombatCoveredPath::StartQueuedPath()
{
    STATE eNextState;

    if (eInternalState == NONE)
    {
        if (!QFinished())
            QueueRequest();

        if (QFollowing())
        {
            CombatPathingRequest* pRequest;
            // Q14: the request is fetched on both arms of this test (the state is NONE here); the two
            // assignments give the request pointer its own register for the flag tests below.
            if (eInternalState == NONE)
                pRequest = GetRequest();
            else
                pRequest = GetRequest();

            if (pRequest->Flags.IsSet(CombatPathingRequest::BUILT) && pRequest->Flags.IsSet(CombatPathingRequest::FINISHED))
                eNextState = FOLLOWING;
            else
                eNextState = BUILDING;
        }
        else
            eNextState = BUILDING;

        SetState(eNextState);
        eInternalState = QUEUED;
        return true;
    }

    if (CombatPath::StartQueuedPath())
    {
        eNextState = FOLLOWING;
        SetState(eNextState);
        eInternalState = eNextState;
        Flags.ClearFlag(HAS_CHILD_PATH);
        return true;
    }

    return false;
}
}   // namespace f4m_1408acd60

// @f4 0x1408ace10
// CombatCoveredPath::BeginPath   combatcoveredpath.cpp:502
namespace f4m_1408ace20 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1408ace20
{
    virtual ~NiRefObject_1408ace20();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
struct Controller_1408ace20
{
    void CombatCoveredPath_BeginPath();
    void CombatPath_SetState(int32_t state); // sets the state
    void CombatCoveredPath_LeaveCoverLocation();
    bool CombatCoveredPath_StartCoveredPath();
    bool CombatCoveredPath_StartQueuedPath();
    void CombatCoveredPath_Repath();

    uint8_t                unk00[0x14];
    int32_t                state;     // 0x14
    uint8_t                unk18[0x28];
    int32_t                nextState; // 0x40
    uint32_t               unk44;
    void*                  target;    // 0x48
    uint8_t                unk50[8];
    NiRefObject_1408ace20* pending;   // 0x58
};

// Advances the controller's state and drops the pending object.
void Controller_1408ace20::CombatCoveredPath_BeginPath()
{
    if (state == 7)
    {
        CombatPath_SetState(8);
        nextState = 8;
        return;
    }
    CombatCoveredPath_LeaveCoverLocation();
    if (target && CombatCoveredPath_StartCoveredPath())
    {
        CombatPath_SetState(2);
        nextState = 2;
    }
    else
    {
        int32_t s = state;
        if (s == 2)
            s = nextState;
        CombatPath_SetState(s);
        if (!CombatCoveredPath_StartQueuedPath())
            CombatCoveredPath_Repath();
    }
    NiRefObject_1408ace20* old = pending;
    if (old)
    {
        pending = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1408ace20

// @f4 0x1408acec0
// CombatCoveredPath::Repath   combatcoveredpath.cpp:528
namespace f4m_1408aced0 {
extern "C" void CombatPath_SetState(void* self, uint32_t mode);
extern "C" void CombatPath_Repath(void* self);

struct Cls_1408aced0 {
    void* vtable;
    uint8_t unk08[0xc];
    uint32_t unk14;
    uint8_t unk18[0x28];
    uint32_t unk40;
};

extern "C" void CombatCoveredPath_Repath(Cls_1408aced0* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1408aced0*)>(vtbl[0x16])(self);
    uint32_t edx = self->unk14;
    if (edx == 6) {
        return;
    }
    uint32_t edi = self->unk40;
    if (edi == 7) {
        return;
    }
    if (edi == 8) {
        edi = 0;
    }
    if (edx == 1) {
        edx = 3;
    }
    CombatPath_SetState(self, edx);
    self->unk40 = edi;
    CombatPath_Repath(self);
}
}   // namespace f4m_1408aced0

// @f4 0x1408acf20
// CombatCoveredPath::RetryPath   combatcoveredpath.cpp:540
namespace f4m_1408acf30 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x10];
	float f28;
	float f2c;
	char pad30[0x10];
	unsigned int u40;
};

extern float AITimer_fTimer;
unsigned char CombatPath_CanRetryPath();
void CombatPath_SetState(Object*, unsigned int);
unsigned char CombatPath_StartRetryWaitTimer(Object*);
void CombatCoveredPath_Repath(Object*);

void CombatCoveredPath_RetryPath(Object* apThis)
{
	if (apThis->u40 != 9)
	{
	unsigned char r0 = CombatPath_CanRetryPath();
	if (!(unsigned char)r0)
	{
	CombatPath_SetState(apThis, 6);
	apThis->u40 = 6;
	return;
	}
	}
	if (apThis->u40 == 7)
	{
	unsigned char r2 = CombatPath_StartRetryWaitTimer(apThis);
	unsigned int v0 = (unsigned char)r2 ? 9 : 6;
	unsigned int v1;
	v1 = 6;
	if ((v0) != 6)
	{
	v1 = apThis->u14;
	}
	CombatPath_SetState(apThis, v1);
	apThis->u40 = v0;
	return;
	}
	float v2 = AITimer_fTimer - apThis->f28;
	if ((v2) >= apThis->f2c)
	{
	CombatCoveredPath_Repath(apThis);
	}
}
}   // namespace f4m_1408acf30

// @f4 0x1408acfd0
// CombatCoveredPath::LeaveCoverLocation   combatcoveredpath.cpp:554
namespace f4m_1408acfe0 {
struct Reference_1408afa90;

struct RefCounted_1408acfe0
{
    void** vtable;                 
    long refCount;                 
};

struct LookedUpObject_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    RefCounted_1408acfe0 ref20;    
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
    uint64_t unkE8;                
    uint64_t unkF0;                
    uint64_t unkF8;                
    uint64_t unk100;               
    uint64_t unk108;               
    uint64_t unk110;               
    uint64_t unk118;               
    uint64_t unk120;               
    uint64_t unk128;               
    uint64_t unk130;               
    uint64_t unk138;               
    uint64_t unk140;               
    uint64_t unk148;               
    uint64_t unk150;               
    uint64_t unk158;               
    uint64_t unk160;               
    uint64_t unk168;               
    uint64_t unk170;               
    uint64_t unk178;               
    uint64_t unk180;               
    uint64_t unk188;               
    uint64_t unk190;               
    uint64_t unk198;               
    uint64_t unk1A0;               
    uint64_t unk1A8;               
    uint64_t unk1B0;               
    uint64_t unk1B8;               
    uint64_t unk1C0;               
    uint64_t unk1C8;               
    uint64_t unk1D0;               
    uint64_t unk1D8;               
    uint64_t unk1E0;               
    uint64_t unk1E8;               
    uint64_t unk1F0;               
    uint64_t unk1F8;               
    uint64_t unk200;               
    uint64_t unk208;               
    uint64_t unk210;               
    uint64_t unk218;               
    uint64_t unk220;               
    uint64_t unk228;               
    uint64_t unk230;               
    uint64_t unk238;               
    uint64_t unk240;               
    uint64_t unk248;               
    uint64_t unk250;               
    uint64_t unk258;               
    uint64_t unk260;               
    uint64_t unk268;               
    uint64_t unk270;               
    uint64_t unk278;               
    uint64_t unk280;               
    uint64_t unk288;               
    uint64_t unk290;               
    uint64_t unk298;               
    uint64_t unk2A0;               
    uint64_t unk2A8;               
    uint64_t unk2B0;               
    uint64_t unk2B8;               
    uint64_t unk2C0;               
    uint64_t unk2C8;               
    uint64_t unk2D0;               
    uint64_t unk2D8;               
    uint64_t unk2E0;               
    uint64_t unk2E8;               
    uint64_t unk2F0;               
    uint64_t unk2F8;               
    uint64_t unk300;               
    uint64_t unk308;               
    uint64_t unk310;               
    uint64_t unk318;               
    uint64_t unk320;               
    RefCounted_1408acfe0* ref328;  
};

struct LookupResult_1408acfe0
{
    LookedUpObject_1408acfe0* object; 
    uint64_t unk08;                    
};

struct TempData_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
};

struct Object_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint32_t formID10;             
    uint32_t unk14;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    uint32_t flags38;              
    uint32_t unk3c;                
    uint64_t unk40;                
    uint64_t unk48;                
    RefCounted_1408acfe0* ref50;   
    uint64_t unk58;                
    RefCounted_1408acfe0* ref60;   
    uint64_t unk68;                
    uint32_t unk70;                
    uint32_t unk74;                
};

extern int CombatEventT_uiEventID;
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1408afa90**);
void CombatController_ClearStance(RefCounted_1408acfe0* object);
void CombatPtr_ctor(TempData_1408acfe0* data, Object_1408acfe0* self);
void CombatEventSource_Unregister(RefCounted_1408acfe0* object, uint32_t value, TempData_1408acfe0* data);

void CombatCoveredPath_LeaveCoverLocation(Object_1408acfe0* self)
{
    uint32_t key = self->formID10;
    LookupResult_1408acfe0 lookup;
    lookup.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer((const uint32_t*)&key, (Reference_1408afa90**)&lookup);
    LookedUpObject_1408acfe0* found = lookup.object;

    if (found != 0)
    {
        if (found->ref328 != 0)
        {
            if (self->ref50 != 0)
            {
                uint8_t flag = (uint8_t)(self->flags38 >> 13);
                if (flag & 1)
                {
                    CombatController_ClearStance(found->ref328);
                    TempData_1408acfe0 temp;
                    CombatPtr_ctor(&temp, self);
                    CombatEventSource_Unregister(found->ref328, CombatEventT_uiEventID, &temp);
                    self->flags38 &= 0xffffdfff;
                }
            }
        }
    }

    self->unk70 = 0xff7fffff;
    (&self->unk74)[0] = 0xff7fffff;

    RefCounted_1408acfe0* first = self->ref60;
    if (first != 0)
    {
        self->ref60 = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            ((void (*)(RefCounted_1408acfe0*))first->vtable[1])(first);
    }

    RefCounted_1408acfe0* second = self->ref50;
    if (second != 0)
    {
        self->ref50 = 0;
        if (_InterlockedDecrement(&second->refCount) == 0)
            ((void (*)(RefCounted_1408acfe0*))second->vtable[1])(second);
    }

    if (lookup.object != 0)
    {
        RefCounted_1408acfe0* third = &lookup.object->ref20;
        if ((_InterlockedDecrement(&third->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted_1408acfe0*))third->vtable[1])(third);
    }
}
}   // namespace f4m_1408acfe0

// @f4 0x1408ad0e0
// CombatCoveredPath::ShouldPeek   combatcoveredpath.cpp:355
namespace f4m_1408ad0f0 {
struct CombatState {
    uint8_t unk00[0x21];
    bool active;
    uint8_t unk22;
    bool fleeing;
};
struct ActorProcess {
    uint8_t unk00[0x48];
    CombatState* combat;
};
struct Actor {
    uint32_t GetLifeState() const { return (flags134 >> 11) & 7; }

    uint8_t unk00[0x134];
    uint32_t flags134;
    uint8_t unk138[0x1f0];
    ActorProcess* process;
};
struct CombatSettings {
    bool AllowsAny() const { return (flags >> 10) & 1; }
    bool AllowsTarget() const { return (flags >> 11) & 1; }

    uint8_t unk00[0xac];
    uint32_t flags;
};

struct CombatFilter {
    bool CombatCoveredPath_ShouldPeek(Actor* actor);

    uint8_t unk00[0x50];
    CombatSettings* settings;
};

// True when the actor qualifies as a combat target.
bool CombatFilter::CombatCoveredPath_ShouldPeek(Actor* actor) {
    if (actor && actor->process) {
        CombatState* combat = actor->process->combat;
        if (combat->active && !combat->fleeing) {
            uint32_t state = actor->GetLifeState();
            if (state - 2 <= 3 || settings->AllowsAny()) {
                if (settings->AllowsTarget()) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1408ad0f0

// @f4 0x1408ad570
// CombatCoveredPath::SetStates   combatcoveredpath.cpp:573
namespace f4m_1408ad580 {
struct ValueRecord
{
    uint8_t unk00[0x40];
    uint32_t value;  // 0x40
};

void CombatPath_SetState(ValueRecord* record, void* source);

// Fills the record from source, then stores value at 0x40.
void CombatCoveredPath_SetStates(ValueRecord* record, void* source, uint32_t value)
{
    CombatPath_SetState(record, source);
    record->value = value;
}
}   // namespace f4m_1408ad580

// @f4 0x1408ad5c0
// CombatCoveredPathParameters::SaveGame   combatcoveredpath.cpp:775
namespace f4m_1408ad5d0 {
// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
  char* pBuffer;             // 0x00
};

struct BGSSaveGameBuffer_vtbl;

// Save buffer holding the write cursor used by this serializer.
// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
  BGSSaveGameBuffer_vtbl* __vftable;  // 0x00
  BGSSaveLoadBuffer Buffer;           // 0x08
  unsigned int iBufferSize;           // 0x10
  unsigned int iBufferPosition;       // 0x14

  // Appends one value at the current position, growing the buffer if needed.
  template <typename T>
  void Put(T value)
  {
    unsigned int uiNewPosition = iBufferPosition + sizeof(T);
    if (uiNewPosition > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, uiNewPosition);
    *(T*)&Buffer.pBuffer[iBufferPosition] = value;
    iBufferPosition = uiNewPosition;
  }
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int auiNewPosition);  // BGSSaveGameBuffer::ExpandBuffer

// src: PDB 1.10.155
struct CombatCoveredPathParameters
{
  float fAdvanceDistance;
  float fStopDistance;
  float fActorHeading;
  unsigned int uiCoverKey;

  // Serializes the covered-path parameters into the save buffer.
  void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);  // src: PDB 1.10.155
};

void CombatCoveredPathParameters::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
  apSaveGameBuffer->Put(fAdvanceDistance);
  apSaveGameBuffer->Put(fStopDistance);
  apSaveGameBuffer->Put(fActorHeading);
  apSaveGameBuffer->Put(uiCoverKey);
}
}   // namespace f4m_1408ad5d0

// @f4 0x1408ad690
// CombatCoveredPathParameters::LoadGame   combatcoveredpath.cpp:785
namespace f4m_1408ad6a0 {
// CombatCoveredPathParameters_LoadGame: writes the four 32-bit components of a value to a byte stream,
// advancing the stream's write position after each component.
void BGSLoadGameBuffer_LoadDataEndian(void* dest, const void* src, uint32_t size, uint32_t count);

void CombatCoveredPathParameters_LoadGame(const uint32_t* src, void* dest)
{
    BGSLoadGameBuffer_LoadDataEndian(dest, &src[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(dest, &src[1], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(dest, &src[2], 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(dest, &src[3], 4, 4);
}
}   // namespace f4m_1408ad6a0

// @f4 0x1408ad7a0
// CombatPathRequestCovered::SaveGame   combatcoveredpath.cpp:820
namespace f4m_1408ad7b0 {
struct BGSSaveGameBuffer;
class CombatCoveredPathParameters;
class CombatPathRequestCovered;
class CombatCoveredPathParameters {
public:
    void SaveGame(BGSSaveGameBuffer *);
};
class CombatPathRequestCovered {
public:
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
};

uint8_t PathingStreamSaveGame_ctor(uint8_t *, uint8_t *);
void PathingStreamSaveGame_dtor(uint8_t *);
void CombatObjectT_Save(uint8_t *, uint8_t *);

inline void decref_13(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

// src: PC_PDB_2019 0x1408ad7b0
void CombatPathRequestCovered::SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    int *v1;
    uint64_t *home_8;
    int64_t s28 [2];
    int64_t s18 [2];

    PathingStreamSaveGame_ctor((uint8_t *)s28,a1);
    home_8 = *(uint64_t **)self;
    if (home_8 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(home_8 + 1));
    }
    (*(void (**)(int64_t *, uint64_t * *))(s28[0] + 0x60))(s28,&home_8);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_13(v1, home_8);
    }
    PathingStreamSaveGame_dtor((uint8_t *)s28);
    CombatObjectT_Save(a1,*(uint8_t **)(self + 8));
    ((CombatCoveredPathParameters *)((uint8_t *)(self + 0x18)))->SaveGame((BGSSaveGameBuffer *)(a1));
    PathingStreamSaveGame_ctor((uint8_t *)s18,a1);
    (*(void (**)(int64_t *, uint8_t *))(s18[0] + 0x68))(s18,self + 0x10);
    PathingStreamSaveGame_dtor((uint8_t *)s18);
    return;
}
}   // namespace f4m_1408ad7b0

// @f4 0x1408ad860
// CombatPathRequestCovered::LoadGame   combatcoveredpath.cpp:833
namespace f4m_1408ad870 {
uint64_t CombatPathRequest_LoadGame(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t CombatObjectT_Load(uint64_t);
uint64_t CombatCoveredPathParameters_LoadGame(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_ctor(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback1408ad870_6b)(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1408ad870_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatPathRequestCovered_LoadGame(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    CombatPathRequest_LoadGame(arg1, arg2, arg3, arg4);
    const uint64_t callResult241 = CombatObjectT_Load(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface1408ad870_41*>(value291)->Invoke();
            }
        }
    }
    CombatCoveredPathParameters_LoadGame(arg1 + 0x18, arg2);
    PathingStreamLoadGame_ctor(reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    const uint64_t value931 = outputValue1;
    (*reinterpret_cast<const MemberCallback1408ad870_6b*>(value931 + 0x70))(reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10);
    const uint64_t callResult1151 = PathingStreamLoadGame_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1151;
}
}   // namespace f4m_1408ad870

// @f4 0x1408ad8f0
// CombatPathingRequestCovered::CombatPathingRequestCovered   combatcoveredpath.cpp:903
namespace f4m_1408ad900 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	volatile unsigned __int64 u170;
	volatile unsigned __int64 u178;
	volatile unsigned __int64 u180;
	volatile unsigned int u188;
};
extern void* DAT_142d0ea48[];
void CombatPathingRequest_ctor(Object* apThis);

Object* CombatPathingRequestCovered_ctor(Object* apThis)
{
	CombatPathingRequest_ctor(apThis);
	apThis->pVtable = DAT_142d0ea48;
	apThis->u168 = 0;
	apThis->u170 = 0;
	apThis->u178 = 0;
	apThis->u180 = 0;
	apThis->u188 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1408ad900

// @f4 0x1408ada50
// CombatPathingRequestCovered::SetupSearch   combatcoveredpath.cpp:913
namespace f4m_1408ada60 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct TargetHolder {
    uint64_t unk00;
    NiRefObject* target;
};

struct PackageData;
TargetHolder* CombatNavmeshSearch_GetGoalPolicy(PackageData* data);

struct PackageOwner {
    bool IsLocked() const { return ((flags >> 1) & 1) != 0; }

    bool CombatPathingRequestCovered_SetupSearch(PackageData* data);
    bool CombatPathingRequest_SetupSearch(PackageData* data);

    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t flagByte;
    };
    uint8_t unk148[0x20];
    NiRefObject* target;
};

// Starts the package and hands it this owner's target unless locked and pinned.
bool PackageOwner::CombatPathingRequestCovered_SetupSearch(PackageData* data) {
    bool started = CombatPathingRequest_SetupSearch(data);
    if (started) {
        if (!IsLocked() || !(flagByte & 1)) {
            TargetHolder* holder = CombatNavmeshSearch_GetGoalPolicy(data);
            NiRefObject* old = holder->target;
            NiRefObject* other = target;
            if (old != other) {
                if (other) {
                    _InterlockedIncrement(&other->refCount);
                }
                holder->target = other;
                if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                    old->DeleteThis();
                }
            }
        }
    }
    return started;
}
}   // namespace f4m_1408ada60

// @f4 0x1408adae0
// CombatPathingRequestCovered::FinishedSearch   combatcoveredpath.cpp:943
namespace f4m_1408adaf0 {
void CombatPathingRequest_FinishedSearch();

void CombatPathingRequestCovered_FinishedSearch(void)
{
    CombatPathingRequest_FinishedSearch();
    return;
}
}   // namespace f4m_1408adaf0

// @f4 0x1408adaf0
// CombatPathingRequestCovered::FinishedBuilding   combatcoveredpath.cpp:969
namespace f4m_1408adb00 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestCovered_FinishedBuilding(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace f4m_1408adb00

// @f4 0x1408adb00
// CombatPathingRequestCovered::SetData   combatcoveredpath.cpp:930
namespace f4m_1408adb10 {
uint64_t BSTSmartPointer_op_assign(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1408adb10_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t CombatPathingRequestCovered_SetData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x168);
    if (!(value181 == arg2)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x168) = arg2;
        if (!(value181 == 0)) {
            const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
            if (!(atomicValue571 != 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value181);
                reinterpret_cast<DispatchInterface1408adb10_42*>(value181)->Invoke();
            }
        }
    }
    BSTSmartPointer_op_assign(arg1 + 0x170, arg3);
    const uint32_t value841 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x178) = value841;
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x17c) = value971;
    const uint32_t value1061 = *reinterpret_cast<const uint32_t*>(arg4 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x180) = value1061;
    const uint32_t value1151 = *reinterpret_cast<const uint32_t*>(arg4 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = value1151;
    return value1151;
}
}   // namespace f4m_1408adb10

// @f4 0x1408adb90
// CombatPathingRequestCovered::CopyTo   combatcoveredpath.cpp:985
namespace f4m_1408adba0 {
class RefCounted {
public:
    virtual void Slot0();
    virtual void Release();
    long m_count;
};
struct RefPtr { RefCounted* m_p; };
struct CombatPathingRequest {
    uint8_t m_pad000[0x168];
    RefPtr m_ref;
    uint64_t m_sub;
    uint32_t m_f178; uint32_t m_f17c; uint32_t m_f180; uint32_t m_f184; uint32_t m_f188;
};
extern "C" void CombatPathingRequest_CopyTo(void* source, void* dest);
extern "C" void BSTSmartPointer_op_assign(void* dest, void* source);

void CopyCombatPathingRequest(CombatPathingRequest* self, CombatPathingRequest* dest)
{
    CombatPathingRequest_CopyTo(self, dest);

    RefCounted* previous = dest->m_ref.m_p;
    RefCounted* source = self->m_ref.m_p;
    if (previous != source) {
        if (source != NULL)
            _InterlockedIncrement(&source->m_count);
        dest->m_ref.m_p = source;
        if (previous != NULL) {
            long left = _InterlockedDecrement(&previous->m_count);
            if (left == 0)
                previous->Release();
        }
    }

    BSTSmartPointer_op_assign(&dest->m_sub, &self->m_sub);

    dest->m_f178 = self->m_f178;
    dest->m_f17c = self->m_f17c;
    dest->m_f180 = self->m_f180;
    dest->m_f184 = self->m_f184;
    dest->m_f188 = self->m_f188;
}
}   // namespace f4m_1408adba0

// @f4 0x1408adc40
// CombatPathingRequestCovered::SaveGame   combatcoveredpath.cpp:1000
namespace f4m_1408adc50 {
// Stand-in types: only the fields touched by this virtual function are modelled.
struct CoveredPathArray {
    uint8_t* data;      // +0x00
    uint32_t capacity;  // +0x08  (byte capacity)
    uint32_t size;      // +0x0C  (byte length)
};

struct CoveredRequest {
    void* vtable;            // +0x00
    CoveredPathArray path;   // +0x08
};

struct DispatchGuard {
    void** vtable;           // +0x00
    uint64_t extra;          // +0x08
};

struct CoveredPathingRequest {
    char pad00[0x168];
    void* lockOwner;         // +0x168
    char field170[8];        // +0x170
    char field178[8];        // +0x178
    char field180[8];        // +0x180
    uint32_t field188;       // +0x188
};

extern "C" {
    void CombatPathingRequest_SaveGame(CoveredPathingRequest* self, CoveredRequest* req);
    void CombatObjectT_Save(CoveredRequest* req, void* lock);
    void BGSSaveGameBuffer_ExpandBuffer(CoveredRequest* req, uint32_t newSize);
    void CombatCoveredPathParameters_SaveGame(char* field, CoveredRequest* req);
    void PathingStreamSaveGame_ctor(DispatchGuard* guard, CoveredRequest* req);
    void PathingStreamSaveGame_dtor(DispatchGuard* guard);
}

typedef void (*DispatchFn)(DispatchGuard*, void*);

void CombatPathingRequestCovered_SaveGame(CoveredPathingRequest* self, CoveredRequest* req)
{
    CombatPathingRequest_SaveGame(self, req);
    CombatObjectT_Save(req, self->lockOwner);

    uint32_t newSize = req->path.size + 4;
    uint32_t value = self->field188;
    if (newSize > req->path.capacity)
        BGSSaveGameBuffer_ExpandBuffer(req, newSize);

    *(uint32_t*)(req->path.data + req->path.size) = value;
    req->path.size = newSize;
    CombatCoveredPathParameters_SaveGame(self->field178, req);

    DispatchGuard guard;
    PathingStreamSaveGame_ctor(&guard, req);
    ((DispatchFn)guard.vtable[13])(&guard, self->field170);
    CombatObjectT_Save(req, 0);
    PathingStreamSaveGame_dtor(&guard);
}
}   // namespace f4m_1408adc50

// @f4 0x1408addc0
// CombatPathingRequestCovered::GetType   combatcoveredpath.cpp:90
namespace f4m_1408addd0 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce44;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce40;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time (the parameter is the unused owner).
uint32_t CombatPathingRequestCovered_GetType(void* owner)
{
    uint32_t id;
    if (!(DAT_145a5ce44 & 1)) {
        DAT_145a5ce44 |= 1;
        id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = id;
    }
    return DAT_145a5ce40;
}
}   // namespace f4m_1408addd0

// @f4 0x1408ade20
// CombatPathBuilderCovered::CombatPathBuilderCovered   combatcoveredpath.cpp:1045
namespace f4m_1408ade30 {
extern char DAT_142d0eb08;

struct VtableObject {
    void* vtable;
};

void CombatPathBuilder_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderCovered_ctor(VtableObject* object)
{
    CombatPathBuilder_ctor(object);
    object->vtable = &DAT_142d0eb08;
    return object;
}
}   // namespace f4m_1408ade30

// @f4 0x1408aef70
// CombatPathBuilderCovered::CreateNavmeshSearch   combatcoveredpath.cpp:1231
namespace f4m_1408aef80 {
class CombatPathBuilderCovered;

int CombatPathBuilderCovered_CreateNavmeshSearch(const CombatPathBuilderCovered*)
{
    return 0;
}
}   // namespace f4m_1408aef80

// @f4 0x1408af1d0
// CombatCoveredPathDebugData::GetObjectType   combatcoveredpath.cpp:92
namespace f4m_1408af1e0 {
extern uint32_t DAT_145a5ce4c;
extern const char DAT_142d0eb70[];
extern uint32_t DAT_145a5ce48;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoveredPathDebugData_GetObjectType()
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = CombatObjectBase_GenerateClassType(DAT_142d0eb70);
    }
    return DAT_145a5ce48;
}
}   // namespace f4m_1408af1e0

// @f4 0x1408af330
// <lambda_5f96744871952936dcf3a6d91e8dedbb>::operator()   combatcoveredpath.cpp:1060
namespace f4m_1408af340 {
class IndexSource;

// src: reasoned name. One 0x30-byte entry of the table.
struct TableEntry30 {
    char unk[0x30];
};

// src: reasoned name. The table: its entries at +8.
struct EntryTable30 {
    void* unk00;            // 00
    TableEntry30* entries;  // 08
};

// src: reasoned name. A visitor holding the table (whose first word is also the index source).
struct TableVisitor30 {
    EntryTable30* table;  // 00
};

uint32_t BSTArray_Add(EntryTable30* table);  // the current index
void BSPathingLocation_ClearTriangleData(TableEntry30* entry);      // handles the entry

// src: reasoned name (one instance of a visitor template). Handles the table's current entry; asks for the next.
uint32_t lambda_5f967448_op_call(TableVisitor30* visitor)
{
    uint32_t index = BSTArray_Add(visitor->table);
    BSPathingLocation_ClearTriangleData(&visitor->table->entries[index]);
    return 1;
}
}   // namespace f4m_1408af340

// @f4 0x1408af4e0
// <lambda_cff169a14018fa6c8216c47b9ecc93d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408af4f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_cff169a1_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408af4f0

// @f4 0x1408af560
// <lambda_824baab81063ac0f3f382f727e5e260a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408af570 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_824baab8_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408af570

// @f4 0x1408af5f0
// <lambda_2b9a5c18ac365370a68d02328f003eed>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408af600 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2b9a5c18_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408af600

// @f4 0x1408af610
// <lambda_2b9a5c18ac365370a68d02328f003eed>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408af620 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2b9a5c18(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408af620

// @f4 0x1408af660
// <lambda_c06c2dbc101a266093592c554296d7d4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408af670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c06c2dbc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408af670

// @f4 0x1408af6b0
// <lambda_c06c2dbc101a266093592c554296d7d4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408af6c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c06c2dbc(ManagedObject* const& object)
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
}   // namespace f4m_1408af6c0

// @f4 0x1408af740
// <lambda_154e0a9a067353b62655818e4a3225b7>::operator()   combatpathbuilder.inl:114
namespace f4m_1408af750 {
struct BSNavmesh;
struct BSNavmeshVertex;
struct BSNavmeshTriangle;

// Element block of a BSTArray: only the data pointer is read here.
template <class T>
struct NavmeshArray
{
    T* pBuffer;       // 0x00
    char allocator[0x10];
};

// src: PDB 1.10.155 (layout of the 1.10.163 build)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];     // 0x00
    unsigned short Triangles[3];    // 0x06
    float fHeight;                  // 0x0C
    unsigned int TriangleFlags;     // 0x10
    unsigned char ucTraversalFlags; // 0x14
};

// src: PDB 1.10.155 (Vertices at 0x10, Triangles at 0x28)
struct BSNavmesh
{
    void* pVtbl;                               // 0x00
    unsigned int uiRefCount;                   // 0x08
    unsigned int uiUnused0C;                   // 0x0C
    NavmeshArray<BSNavmeshVertex> Vertices;    // 0x10
    NavmeshArray<BSNavmeshTriangle> Triangles; // 0x28
};

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location; // 0x10
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

// The handles and output slots the ray cast functor works with.  src: reasoned
struct BSNavmeshEdgeSearchContext
{
    const BSFastNavmeshTriLocation* pStartLocation; // 0x00
    bool* pbMatches;                                // 0x08
    const BSFastNavmeshTriLocation* pQueryLocation; // 0x10
    void* pEdgeHandler;                             // 0x18
    int* piEdgeIndex;                               // 0x20
};

extern const float DAT_142c4b19c;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void BSNavmesh_GetEdgeVertices(BSNavmesh* pNavMesh, unsigned short usTriangle, int iEdgeIndex,
                   NiPoint3* pVertex0, NiPoint3* pVertex1);
bool BSNavmeshMath_Find2DIntersection(const NiPoint3* pEdge0, const NiPoint3* pEdge1, const NiPoint3* pQuery,
                   const NiPoint3* pVertices, NiPoint3* pIntersection);
void lambda_b88b80e0_op_call(void* pEdgeHandler, const BSFastNavmeshTriLocation* pEdge,
                   const BSFastNavmeshEdgeHandle* pEdgeHandle);

// Matches an edge found by the navmesh ray cast against the searched triangle and hands the
// resulting edge location to the path builder.  src: PC_PDB_2019 0x1408af750
bool lambda_154e0a9a_op_call(const BSNavmeshEdgeSearchContext* pSearch, const BSFastNavmeshEdgeHandle* pEdge,
                   const BSFastNavmeshEdgeHandle* pTarget)
{
    NiPoint3 edgeVertexArray[2];
    BSNavmesh_GetEdgeVertices(pEdge->pNavMesh, pEdge->usTriangle, pEdge->iEdgeIndex, edgeVertexArray,
                  &edgeVertexArray[1]);

    NiPoint3 intersection;
    intersection.x = NiPoint3_ZERO;
    intersection.y = DAT_145c08da4;
    intersection.z = DAT_145c08da8;

    NiPoint3 center;
    BSNavmesh* pTargetNavMesh = pTarget->pNavMesh;
    const BSFastNavmeshTriLocation* pStart = pSearch->pStartLocation;
    if (pTargetNavMesh == pStart->pNavMesh && pTarget->usTriangle == pStart->usTriangle)
    {
        center.x = pStart->Location.x;
        center.y = pStart->Location.y;
        center.z = pStart->Location.z;
        *pSearch->pbMatches = true;
    }
    else
    {
        const BSNavmeshTriangle* pTriangles = pTargetNavMesh->Triangles.pBuffer;
        const BSNavmeshTriangle& triangle = pTriangles[pTarget->usTriangle];
        const BSNavmeshVertex* pVertices = pTargetNavMesh->Vertices.pBuffer;
        const BSNavmeshVertex* pVertex = &pVertices[triangle.Vertices[0]];
        center.x = pVertex->Location.x;
        center.y = pVertex->Location.y;
        center.z = pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[1]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[2]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        center.x *= DAT_142c4b19c;
        center.y *= DAT_142c4b19c;
        center.z *= DAT_142c4b19c;

        if (BSNavmeshMath_Find2DIntersection(edgeVertexArray, &edgeVertexArray[1], &pSearch->pQueryLocation->Location,
                          &pSearch->pStartLocation->Location, &intersection))
        {
            center.x -= intersection.x;
            center.y -= intersection.y;
            center.z -= intersection.z;
            center.x *= 0.02f;
            center.y *= 0.02f;
            center.z *= 0.02f;
            center.x += intersection.x;
            center.y += intersection.y;
            center.z += intersection.z;
        }
    }

    BSFastNavmeshTriLocation result;
    result.pNavMesh = pTarget->pNavMesh;
    result.usTriangle = pTarget->usTriangle;
    result.Location.x = center.x;
    result.Location.y = center.y;
    result.Location.z = center.z;
    lambda_b88b80e0_op_call(pSearch->pEdgeHandler, &result, pEdge);
    *pSearch->piEdgeIndex = pTarget->iEdgeIndex;
    return *pSearch->pbMatches == false;
}
}   // namespace f4m_1408af750

// @f4 0x1408af9b0
// <lambda_f74b16a995374df68015091fe79ac045>::operator()   combatsharedpath.inl:260
namespace f4m_1408af9c0 {
struct Reference_1408afa90;
struct Reference_140853bf0;

struct Object_1408af9c0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1408af9c0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1408af9c0 handleRef;
};

struct PathSource_1408af9c0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1408af9c0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1408af9c0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1408af9c0 {
    Params_1408af9c0* params;
};

struct __declspec(align(16)) ReferenceHolder_1408af9c0 {
    Reference_1408af9c0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1408afa90**);
float CombatUtilities_CalculateDistanceSquared(Reference_1408afa90*,const void*);

static inline const void* PointsOrNull_1408af9c0(const PathSource_1408af9c0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1408af9c0(const Filter_1408af9c0* self, Reference_1408af9c0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1408afa90*)((Reference_140853bf0*)reference), PointsOrNull_1408af9c0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408af9c0
int lambda_f74b16a9_op_call(Filter_1408af9c0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1408af9c0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_1408afa90**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1408af9c0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1408af9c0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1408af9c0

// @f4 0x1408afa80
// <lambda_52d3705c5e64a305cee65a9df9485e87>::operator()   combatsharedpath.inl:260
namespace f4m_1408afa90 {
struct Object_1408afa90 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1408afa90 handleRef;
};

struct PathSource_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1408afa90* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1408afa90 {
    Params_1408afa90* params;
};

struct __declspec(align(16)) ReferenceHolder_1408afa90 {
    Reference_1408afa90* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1408afa90** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1408afa90* reference, const void* points);

static inline const void* PointsOrNull_1408afa90(const PathSource_1408afa90* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1408afa90(const Filter_1408afa90* self, Reference_1408afa90* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1408afa90(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408afa90
int lambda_52d3705c_op_call(Filter_1408afa90* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1408afa90 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_1408afa90* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1408afa90(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1408afa90

// @f4 0x1408afb80
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::Cone>   combatmathutilities.h:321
namespace f4m_1408afb90 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_28 {
    char bytes[0xa0];

    BlockA0_28* CombatMathUtilities_GenericShape_ctor(const void* source);
};

// Copies 0x28 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_28* BlockA0_28::CombatMathUtilities_GenericShape_ctor(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x28);
    return this;
}
}   // namespace f4m_1408afb90

// @f4 0x1408afbc0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::Add<CombatMathUtilities::Cone>   bstarray.inl:629
namespace f4m_1408afbd0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d0ef30[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown1408afbd0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities {

// The base of every combat shape: its type.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint32_t uiType;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<CombatMathUtilities::Cone>
template <class T>
class ShapeT : public Shape {
};

// A line from a start point along a vector.  src: PC_PDB_2019 CombatMathUtilities::LineSegment
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// A cone around a line segment.  src: PC_PDB_2019 CombatMathUtilities::Cone
class Cone : public ShapeT<Cone> {
public:
    LineSegment Segment;
    float fRadius1;
    float fRadius2;
};

// Room for any one shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class GenericShape {
public:
    static const uint32_t uiMaxShapeSize = 160;

    template <class T>
    GenericShape(const T& aShape)
    {
        memcpy_s(pBuffer, uiMaxShapeSize, &aShape, sizeof(T));
    }

    unsigned char pBuffer[uiMaxShapeSize];
};

}  // namespace CombatMathUtilities

// A BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >.  src: PC_PDB_2019 0x1408afbd0
class Unknown1408afbd0Array {
public:
    // Adds a shape built from the cone and returns its index, or -1 when the array could not grow.
    uint32_t BSTArray_Add_2(CombatMathUtilities::Cone aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        CombatMathUtilities::GenericShape* heap;
        unsigned char local[320];
    };
    BSTArrayBase base;
};

uint32_t Unknown1408afbd0Array::BSTArray_Add_2(CombatMathUtilities::Cone aP0)
{
    Unknown1408afbd0Functor functor;
    functor.vtable = DAT_142d0ef30;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(CombatMathUtilities::GenericShape));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        CombatMathUtilities::Cone shape(aP0);
        CombatMathUtilities::GenericShape* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<CombatMathUtilities::GenericShape*>(&local);
        } else {
            pData = heap;
        }
        new (&pData[index]) CombatMathUtilities::GenericShape(shape);
    }
    return index;
}
}   // namespace f4m_1408afbd0

// @f4 0x1408afcd0
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::Add<NiPoint3,float>   bstarray.inl:641
namespace f4m_1408afce0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}
};

class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    void Construct(uint32_t aIndex, P0 aP0, P1 aP1) {
        new (&static_cast<T*>(Allocator::pData)[aIndex]) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);
};

// src: PC_PDB_2019 0x1408afce0
template <>
template <>
unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Add<NiPoint3, float>(NiPoint3 aP0, float aP1) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(BSTTuple<NiPoint3, float>));
    if (uiIndex != 0xFFFFFFFFu) {
        Construct(uiIndex, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_1408afce0

// @f4 0x1408afd60
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::Add<CombatMathUtilities::Sphere>   bstarray.inl:629
namespace f4m_1408afd70 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d0ef30[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown1408afd70Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities {

// The base of every combat shape: its type.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint32_t uiType;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere>
template <class T>
class ShapeT : public Shape {
};

// A sphere.  src: PC_PDB_2019 CombatMathUtilities::Sphere
class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

// Room for any one shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class GenericShape {
public:
    static const uint32_t uiMaxShapeSize = 160;

    template <class T>
    GenericShape(const T& aShape)
    {
        memcpy_s(pBuffer, uiMaxShapeSize, &aShape, sizeof(T));
    }

    unsigned char pBuffer[uiMaxShapeSize];
};

}  // namespace CombatMathUtilities

// A BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >.  src: PC_PDB_2019 0x1408afd70
class Unknown1408afd70Array {
public:
    // Adds a shape built from the sphere and returns its index, or -1 when the array could not grow.
    uint32_t BSTArray_Add_3(CombatMathUtilities::Sphere aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        CombatMathUtilities::GenericShape* heap;
        unsigned char local[320];
    };
    BSTArrayBase base;
};

uint32_t Unknown1408afd70Array::BSTArray_Add_3(CombatMathUtilities::Sphere aP0)
{
    Unknown1408afd70Functor functor;
    functor.vtable = DAT_142d0ef30;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(CombatMathUtilities::GenericShape));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        CombatMathUtilities::Sphere shape(aP0);
        CombatMathUtilities::GenericShape* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<CombatMathUtilities::GenericShape*>(&local);
        } else {
            pData = heap;
        }
        new (&pData[index]) CombatMathUtilities::GenericShape(shape);
    }
    return index;
}
}   // namespace f4m_1408afd70

// @f4 0x1408afe40
// CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::Cone>   combatmathutilities.h:341
namespace f4m_1408afe50 {
struct TransformRecord_1408afe50 {
    uint32_t tag;      
    float unk04;       
    float unk08;       
    float unk0c;       
    float unk10;       
    float unk14;       
    float unk18;       
    float unk1c;       
    float unk20;       
    float unk24;       
};

void BSTArray_Add_2(void* target, TransformRecord_1408afe50* record);

void CombatMathUtilities_ShapeCollection_AddShape(void* target, const TransformRecord_1408afe50* source)
{
    TransformRecord_1408afe50 copy;
    copy.tag = source->tag;
    copy.unk04 = source->unk04;
    copy.unk08 = source->unk08;
    copy.unk0c = source->unk0c;
    copy.unk10 = source->unk10;
    copy.unk14 = source->unk14;
    copy.unk18 = source->unk18;
    copy.unk1c = source->unk1c;
    copy.unk20 = source->unk20;
    copy.unk24 = source->unk24;
    BSTArray_Add_2(target, &copy);
}
}   // namespace f4m_1408afe50

// @f4 0x1408afec0
// CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::Sphere>   combatmathutilities.h:343
namespace f4m_1408afed0 {
struct Params_1408afed0
{
    uint32_t a;
    float b, c, d, e;

    Params_1408afed0(const Params_1408afed0& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}
};

struct Flags_1408afed0
{
    uint8_t value;
};

struct Slot_1408afed0
{
    uint16_t id;            // 0x00
    uint8_t pad02;
    uint8_t flags;          // 0x03
    char rest[0x9c];
};

struct Owner_1408afed0
{
    uint32_t state;         // 0x00
    uint32_t pad04;
    Slot_1408afed0* heapData;   // 0x08  (inline storage starts here when the flag is set)

    uint32_t BSTArray_Add_3(Params_1408afed0 params);
    void CombatMathUtilities_ShapeCollection_AddShape_2(const Params_1408afed0* params, uint16_t id, Flags_1408afed0 flags);

    Slot_1408afed0* GetData()
    {
        return (state & 0x80000000) ? (Slot_1408afed0*)&heapData : heapData;
    }
};

void Owner_1408afed0::CombatMathUtilities_ShapeCollection_AddShape_2(const Params_1408afed0* params, uint16_t id, Flags_1408afed0 flags)
{
    uint32_t index = BSTArray_Add_3(*params);
    GetData()[index].id = id;
    GetData()[index].flags |= flags.value;
}
}   // namespace f4m_1408afed0

// @f4 0x1408aff60
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarray.inl:219
namespace f4m_1408aff70 {
// src: PC_PDB_2019 0x1408aff70

extern const unsigned char DAT_142c49db8[];
extern const unsigned char DAT_142c496c8[];

class BSNavmesh;

// src: PDB 1.10.155 (the navmesh triangle an edge belongs to)
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155 (the triangle handle plus the edge's index in that triangle)
struct __declspec(align(8)) BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int iEdgeIndex;
};

// The allocator functor BSTArray hands to BSTArrayBase.  src: RTTI (vtable)
struct ScrapArrayFunctor
{
    ScrapArrayFunctor(BSScrapArrayAllocator* apAllocator) : vftable(DAT_142c49db8), allocator(apAllocator) {}

    const unsigned char* vftable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSTArrayConstIterator
{
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount) {
            ScrapArrayFunctor kFunctor(this);
            return SetAllocSize(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, auiCount, sizeof(T));
        }
        return true;
    }

    __forceinline unsigned int Grow()
    {
        ScrapArrayFunctor kFunctor(this);
        unsigned int uiIndex = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, sizeof(T));
        // the functor's destructor puts the base class vtable back
        kFunctor.vftable = DAT_142c496c8;
        return uiIndex;
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }

    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&) const;
}   // namespace f4m_1408aff70

// @f4 0x1408b0200
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,<lambda_154e0a9a067353b62655818e4a3225b7> >   bsnavmeshraycast.h:78
namespace f4m_1408b0210 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// A lambda that decides edge by edge whether the ray may cross (its type has no name in C++).
struct EdgeFilterLambda_1408b0210 {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return lambda_154e0a9a_op_call(from, to, edgeType);
    }

    // the lambda's operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_154e0a9a_op_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    bool BSNavmeshRaycast_Cast(FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterLambda_1408b0210& canTraverse,
                       BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
bool BSNavmeshRaycast::BSNavmeshRaycast_Cast(FindMatchingEdgeFunctorUseHandles& matchEdge,
                                     EdgeFilterLambda_1408b0210& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}
}   // namespace f4m_1408b0210

// @f4 0x1408b0680
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_52d3705c5e64a305cee65a9df9485e87> >   bstarray.h:614
namespace f4m_1408b0690 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1408b0690

// @f4 0x1408b0890
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_f74b16a995374df68015091fe79ac045> >   bstarray.h:614
namespace f4m_1408b08a0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1408b08a0

// @f4 0x1408b0aa0
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::ConstructItems<CombatNavmeshSearchNode const &>   bstarray.inl:1352
namespace f4m_1408b0ab0 {
// NiPoint3  // src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    void* pNavMesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
    }
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : BSFastNavmeshTriHandle(other), Location(other.Location)
    {
    }
};

// CombatFlagsT  // src: PDB 1.10.155
struct CombatFlagsT
{
    char Flags;
};

// CombatNavmeshSearchNode  // src: PDB 1.10.155
struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT Flags;

    CombatNavmeshSearchNode() {}

    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& other)
        : BSFastNavmeshTriLocation(other), fDistance(other.fDistance), usUserData(other.usUserData),
          ucGoalIndex(other.ucGoalIndex), Flags(other.Flags)
    {
    }
};

// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct CombatNavmeshSearchNodeArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_ConstructItems(CombatNavmeshSearchNodeArray* array, unsigned int aiStartIndex, int aiCount, const CombatNavmeshSearchNode* aP0)
{
    CombatNavmeshSearchNode* dest = (CombatNavmeshSearchNode*)array->allocator.data + aiStartIndex;
    for (unsigned int i = 0; i < (unsigned int)aiCount; ++i)
    {
        if (dest != nullptr)
            new (dest) CombatNavmeshSearchNode(*aP0);
        ++dest;
    }
}
}   // namespace f4m_1408b0ab0

// @f4 0x1408b0c90
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ConstructItems<CombatMathUtilities::GenericShape const &>   bstarray.inl:1352
namespace f4m_1408b0ca0 {
namespace CombatMathUtilities
{
	// A shape kept as a raw 160-byte buffer.  src: PC_PDB_2019 0x1408b0ca0
	class GenericShape {
	public:
		unsigned char pBuffer[160];
	};
}

// Small-buffer allocator: a capacity word (bit 31 set while the elements live in the inline
// buffer), then either the heap pointer or N bytes of inline storage.  src: PC_PDB_2019 0x1408b0ca0
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
	void* GetBuffer() { return (capacity & 0x80000000u) ? static_cast<void*>(data.local) : data.heap; }

	uint32_t capacity;
	union {
		void* heap;
		char local[N];
	} data;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b0ca0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x1408b0ca0
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->GetBuffer()) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::
	ConstructItems<const CombatMathUtilities::GenericShape&>(uint32_t, uint32_t, const CombatMathUtilities::GenericShape&);
}   // namespace f4m_1408b0ca0

// @f4 0x1408b0d90
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ConstructItems<CombatMathUtilities::Cone>   bstarray.inl:1352
namespace f4m_1408b0da0 {
namespace CombatMathUtilities {
struct Cone { unsigned char data[40]; };
struct GenericShape {
    unsigned char data[160];
    GenericShape(const Cone& cone) { memcpy_s(data, sizeof(data), &cone, sizeof(cone)); }
};
}
template <unsigned N>
struct BSTSmallArrayHeapAllocator {
    unsigned capacity;
    union { void* heap; unsigned char local[N]; };
};
template <class T, class Allocator>
struct BSTArray : Allocator {
    unsigned size;
    template <class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
typedef BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > ShapeArray;
template <> template <>
// src: PC_PDB_2019 0x1408b0da0
void ShapeArray::ConstructItems<CombatMathUtilities::Cone>(unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::Cone aP0)
{
    using CombatMathUtilities::GenericShape;
    GenericShape* next = static_cast<GenericShape*>(capacity & 0x80000000 ? static_cast<void*>(local) : heap) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) GenericShape(aP0);
}
}   // namespace f4m_1408b0da0

// @f4 0x1408b0e10
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::ConstructItems<NiPoint3,float>   bstarray.inl:1366
namespace f4m_1408b0e20 {
// A 3D point.  src: PC_PDB_2019 0x1408b0e20; copy form: Library L0320 / L0369
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

	float x;
	float y;
	float z;
};

// Two values kept together.  src: PC_PDB_2019 0x1408b0e20
template <class T1, class T2>
struct BSTTuple {
	BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}

	T1 first;
	T2 second;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b0e20
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
	template <class P0, class P1>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0, P1 aP1);
};

// Constructs aiCount elements from (aP0, aP1), starting at aiStartIndex.
// src: PC_PDB_2019 0x1408b0e20
template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0, P1 aP1)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0, aP1);
	}
}

template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::
	ConstructItems<NiPoint3, float>(uint32_t, uint32_t, NiPoint3, float);
}   // namespace f4m_1408b0e20

// @f4 0x1408b0f20
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ConstructItems<CombatMathUtilities::Sphere>   bstarray.inl:1352
namespace f4m_1408b0f30 {
struct Elem_1408b0f30
{
    explicit Elem_1408b0f30(const void* src) { memcpy_s(data, 0xa0, src, 0x14); }
    char data[0xa0];
};

struct Storage_1408b0f30
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union {
        Elem_1408b0f30* heap;   // 0x08
        char inlineData[8];
    };
};

void BSTArray_ConstructItems_2(Storage_1408b0f30* self, uint32_t index, uint32_t count, const void* src)
{
    Elem_1408b0f30* base = (self->flags & 0x80000000) ? (Elem_1408b0f30*)&self->heap : self->heap;
    Elem_1408b0f30* p = base + index;
    for (uint32_t i = 0; i < count; ++i, ++p)
        new (p) Elem_1408b0f30(src);
}
}   // namespace f4m_1408b0f30

// @f4 0x1408b0fa0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::CopyTo<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >   bstarray.inl:166
namespace f4m_1408b0fb0 {
namespace CombatMathUtilities {
class __declspec(align(16)) GenericShape {
public:
    float fData[40];
};
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? (void*)LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;
    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);
    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

typedef CombatMathUtilities::GenericShape Shape_1408b0fb0;
typedef BSTSmallArrayHeapAllocator<320> ShapeAllocator_1408b0fb0;

// src: PC_PDB_2019 0x1408b0fb0
template <>
template <>
bool BSTArray<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>::CopyTo<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>(BSTArray<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<ShapeAllocator_1408b0fb0>(&arDestArray), uiCapacity, size, sizeof(Shape_1408b0fb0)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1408b0fb0

// @f4 0x1408b1470
// CombatPathUtilities::CreateCombatPath<CombatPathRequestCovered,CombatPathDestinationNone>   combatpathutilities.inl:69
namespace f4m_1408b1480 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1408b1480;

struct Flags_FUN_1408b1480
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1408b1480
{
	void* slots[21];
	void (*Setup)(Made_FUN_1408b1480* self, Flags_FUN_1408b1480 flags); // 0xA8
};

struct Made_FUN_1408b1480
{
	MadeVtbl_FUN_1408b1480* vtbl;
};

struct Counted_FUN_1408b1480
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1408b1480
{
	uint8_t pad00[0x40];
	Counted_FUN_1408b1480* counted; // 0x40
};

struct Source_FUN_1408b1480
{
	uint8_t pad00[0x328];
	Holder_FUN_1408b1480* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1408b1480* source, Flags_FUN_1408b1480 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_FUN_1408b1480* source, Flags_FUN_1408b1480 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1408b1480* source);
Made_FUN_1408b1480* CombatPathT_ctor(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);
Made_FUN_1408b1480* CombatPathT_ctor_2(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);
Made_FUN_1408b1480* CombatPathT_ctor_3(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);
Made_FUN_1408b1480* CombatPathT_ctor_4(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1408b1480* CombatPathUtilities_CreateCombatPath(Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags)
{
	Made_FUN_1408b1480* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? CombatPathT_ctor_2(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_3(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? CombatPathT_ctor_4(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1408b1480

// @f4 0x1408b1650
// CombatPathUtilities::CreateCustomPath<CombatPathRequestCovered,CombatPathDestinationNone>   combatpathutilities.inl:31
namespace f4m_1408b1660 {
// CombatPathUtilities_CreateCustomPath: a sort entry point: passes the range and the (empty) comparison object on to CombatPathUtilities_CreateCombatPath. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1408b1660 {
};

void CombatPathUtilities_CreateCombatPath(void* a_first, void* a_last, Less_1408b1660 a_pred);

void CombatPathUtilities_CreateCustomPath(void* a_first, void* a_last, Less_1408b1660 a_pred)
{
    CombatPathUtilities_CreateCombatPath(a_first, a_last, a_pred);
}
}   // namespace f4m_1408b1660

// @f4 0x1408b1660
// CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath,void,CombatSuppressiveFireRequest &>::CreateDelegate<&CombatCoveredPath::ProcessEvent>   combatdelegate.h:88
namespace f4m_1408b1670 {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2;
    return apArg1;
}
}   // namespace f4m_1408b1670

// @f4 0x1408b1690
// CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath,void,CombatSuppressiveFireRequest &>::EvaluateFunction<&CombatCoveredPath::ProcessEvent>   combatdelegate.h:88
namespace f4m_1408b16a0 {
void CombatCoveredPath_ProcessEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(void* apArg1, void* apArg2)
{
    void* result = CombatPtr_GetObjectA(apArg1, apArg2);
    CombatCoveredPath_ProcessEvent(result, apArg2);
}
}   // namespace f4m_1408b16a0

// @f4 0x1408b16b0
// Find<BSFastNavmeshEdgeHandle,<lambda_267c26770b86c00fcd5692eaf527e6d8>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1408b16c0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1408b16c0

// @f4 0x1408b1700
// Find<BSFastNavmeshEdgeHandle,<lambda_b53d00f916a71820ed63e2aeaed08d7d>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1408b1710 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1408b1710(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1408b1710

// @f4 0x1408b1750
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_2ebd2f63b1c7271fe17ca25e97e682e0> >   bstarray.h:712
namespace f4m_1408b1760 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_2ebd2f63b1c7271fe17ca25e97e682e0_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_2ebd2f63b1c7271fe17ca25e97e682e0_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach<ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0>(ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1408b1760

// @f4 0x1408b1910
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_ceabc43e3b0a583d6c94361bd08ff505> >   bstarray.h:712
namespace f4m_1408b1920 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_ceabc43e3b0a583d6c94361bd08ff505_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestceabc43e3b0a583d6c94361bd08ff505 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_ceabc43e3b0a583d6c94361bd08ff505_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_2(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_2<ShapeTestceabc43e3b0a583d6c94361bd08ff505>(ShapeTestceabc43e3b0a583d6c94361bd08ff505& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1408b1920

// @f4 0x1408b19e0
// CombatPathBuilderUtilities::ForEachNavmeshEdgeLocation<<lambda_b88b80e0adc4c0d35a57bdfba70d6777> >   combatpathbuilder.inl:104
namespace f4m_1408b19f0 {
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Entry {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    Vec3 pos;
};

struct Arg1 {
    void* a;
    Vec3* b;
};

struct Arg3 {
    Entry* a2;
    bool* result;
    Entry* a1;
    void* a4;
    uint32_t* a3;
};

struct Arg4 {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t val;
    uint32_t pad14;
    Vec3 pos;
};

void BSNavmeshRaycast_Cast(Arg1*, void*, Arg3*, Arg4*);

bool CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(Entry* a1, Entry* a2, uint32_t* a3, void* a4)
{
    bool result = false;
    if (a1->id == a2->id && a1->ptr == a2->ptr)
    {
        return true;
    }

    Arg3 arg3;
    arg3.a2 = a2;
    arg3.result = &result;
    arg3.a1 = a1;
    arg3.a4 = a4;
    arg3.a3 = a3;

    Arg4 arg4;
    arg4.ptr = a1->ptr;
    arg4.id = a1->id;
    arg4.val = *a3;
    arg4.pos.x = a1->pos.x;
    arg4.pos.y = a1->pos.y;
    arg4.pos.z = a1->pos.z;

    Arg1 arg1;
    arg1.a = &arg4;
    arg1.b = &a2->pos;

    void* out;
    BSNavmeshRaycast_Cast(&arg1, &out, &arg3, &arg4);
    return result;
}
}   // namespace f4m_1408b19f0

// @f4 0x1408b1ab0
// CombatPathBuilderUtilities::ForEachNavmeshEdgeLocation<<lambda_b88b80e0adc4c0d35a57bdfba70d6777> >   combatpathbuilder.h:187
namespace f4m_1408b1ac0 {
class QuerySubject;
class QueryKey;
class QueryResult;

// Looks the key up for the subject; writes the found index (or -1) through index.
QueryResult* CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(QuerySubject* subject, QueryKey* key, int32_t* index, void* extra);

// src: reasoned name. The same lookup when the caller does not need the index.
QueryResult* CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_2(QuerySubject* subject, QueryKey* key, void* extra)
{
    int32_t index = -1;
    return CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(subject, key, &index, extra);
}
}   // namespace f4m_1408b1ac0

// @f4 0x1408b1b10
// CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyCovered>   combatpathbuilder.h:325
namespace f4m_1408b1b20 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce64;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce60;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatPathingGoalPolicyBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyCovered" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void CombatNavmeshSearch_GetGoalPolicy(CombatPathingGoalPolicyBase* policy)
{
    uint32_t id;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingGoalPolicyCovered", 0, 0);
        DAT_145a5ce60 = id;
    }
    policy->SetTypeId(DAT_145a5ce60);
}
}   // namespace f4m_1408b1b20

// @f4 0x1408b1b80
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatCoverLocation>   combatobject.h:47
namespace f4m_1408b1b90 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_3(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1b90

// @f4 0x1408b1bc0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatCoverSearch>   combatobject.h:47
namespace f4m_1408b1bd0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_4(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1bd0

// @f4 0x1408b1c00
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatCoverSearchDebugData>   combatobject.h:47
namespace f4m_1408b1c10 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_5(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1c10

// @f4 0x1408b1c40
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatCoverSearchResult>   combatobject.h:47
namespace f4m_1408b1c50 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_6(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1c50

// @f4 0x1408b1c80
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatSuppressiveFireBehavior>   combatobject.h:47
namespace f4m_1408b1c90 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load_2(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_7(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load_2(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1c90

// @f4 0x1408b1cc0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:252
namespace f4m_1408b1cd0 {
class BSNavmesh;

// src: reasoned layout (BSFastNavmeshTriHandle, named in the map: the navmesh and a triangle index; copied member by
// member, as the kept CombatNavmeshCoverEdge constructor 0x1410082f0 and this function show)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
};

// src: reasoned layout (BSFastNavmeshEdgeHandle, 0x18 bytes: a triangle handle and the edge index; the edge is the
// int BSNavmesh::GetEdgeVertices takes)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    int iEdge;                          // 0x10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    bool BSTArray_SetSize(uint32_t auiCount);   // reasoned: SetSize of <BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> (no name in the map)

    // Puts the items in front of arDestArray's items. The result is never set (the game returns false on both paths).
    template <class T2, class Allocator2>
    bool PrependTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        const uint32_t uiDestSize = arDestArray.size;
        if (arDestArray.BSTArray_SetSize(uiDestSize + size))
        {
            arDestArray.MoveItems(arDestArray.GetData(), size, 0, uiDestSize, sizeof(T2));
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x1408b1cd0
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>&) const;
}   // namespace f4m_1408b1cd0

// @f4 0x1408b1d80
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::PrependTo<CombatNavmeshSearchNode,BSTArrayHeapAllocator>   bstarray.inl:252
namespace f4m_1408b1d90 {
// Gamebryo point; its assignment copies the three coordinates.
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// A 40-byte array element. Assignment copies the named members and leaves the words at +0x0C and +0x1C alone.
struct Entry {
    void* unk00;
    uint16_t unk08;
    uint32_t unk0C;
    NiPoint3 unk10;
    uint32_t unk1C;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
    uint8_t unk27;

    Entry& operator=(const Entry& other) {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk26 = other.unk26;
        unk27 = other.unk27;
        return *this;
    }
};

// BSTArray of entries; BSTArray_SetSize_2 resizes it to newSize elements.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize_2(uint32_t newSize);

    Entry* begin() {
        return size == 0 ? 0 : static_cast<Entry*>(data);
    }
    Entry* end() {
        return size == 0 ? 0 : static_cast<Entry*>(data) + size;
    }
};

struct EntryOwner {
    void* unk00;
    EntryArray entries;

    bool BSTArray_PrependTo(EntryArray& out);
};

// Grows out by this object's entries, shifts out's old entries up and copies this object's entries in front.
bool EntryOwner::BSTArray_PrependTo(EntryArray& out) {
    uint32_t count = out.size;
    if (out.BSTArray_SetSize_2(entries.size + count)) {
        out.MoveItems(out.data, entries.size, 0, count, sizeof(Entry));
        uint32_t index = 0;
        for (Entry& entry : entries) {
            static_cast<Entry*>(out.data)[index++] = entry;
        }
    }
    return false;
}
}   // namespace f4m_1408b1d90

// @f4 0x1408b1e90
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone> >::AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNon   combatobject.h:106
namespace f4m_1408b1ea0 {
extern char DAT_142d0ec98;
extern char DAT_142d0ecd8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType();
FactoryRegistry* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType();
    owner = object;
    key = id;
    object->vtable = &DAT_142d0ec98;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d0ecd8;
    return object;
}
}   // namespace f4m_1408b1ea0

// @f4 0x1408b1f50
// AutoRegisterCombatObject<CombatCoveredPathDebugData>::AutoRegisterCombatObject<CombatCoveredPathDebugData>   combatobject.h:106
namespace f4m_1408b1f60 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0ed18;
extern char DAT_142d0ed58;
extern unsigned int DAT_145a5ce48;
extern unsigned int DAT_145a5ce4c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = CombatObjectBase_GenerateClassType("CombatCoveredPathDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5ce48;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0ed18;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d0ed58;
    return object;
}
}   // namespace f4m_1408b1f60

// @f4 0x1408b2040
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatPathT<CombatPath,   bstcreatefactory.h:124
namespace f4m_1408b2050 {
struct CoveredPathFactoryRegistration {
    const void* const* dispatch;
};

class CombatFactoryManager;
class CombatFactoryTable;

extern const void* const DAT_142d0ec98[];
extern const void* const DAT_142d0ecb8[];

CombatFactoryManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(CombatFactoryTable* table, const uint32_t* typeId, CoveredPathFactoryRegistration** creator);

// src: RTTI (the two factory dispatch tables) and the covered-path creator registration.
CoveredPathFactoryRegistration* RegisterCoveredPathCreator(CoveredPathFactoryRegistration* creator,
                                                            const uint32_t& typeId)
{
    creator->dispatch = DAT_142d0ec98;
    CoveredPathFactoryRegistration* registeredCreator = creator;
    CombatFactoryManager* manager = BSTSingletonImplicit_QInstance();
    CombatFactoryTable* table = reinterpret_cast<CombatFactoryTable*>(
        reinterpret_cast<unsigned char*>(manager) + 8);
    BSTScatterTableBase_SetAtImpl(table, &typeId, &registeredCreator);
    creator->dispatch = DAT_142d0ecb8;
    return creator;
}
}   // namespace f4m_1408b2050

// @f4 0x1408b2090
// AutoRegisterCreator<CombatCoveredPathDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatCoveredPathDebugData,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1408b20a0 {
// Constructor of the auto-registering creator for CombatCoveredPathDebugData: registers the creator with the combat
// object factory manager under its key.  src: RTTI (class and vtable names)

class CombatObjectBase;              // src: RTTI
class CombatCoveredPathDebugData;    // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void BSTScatterTableBase_SetAtImpl(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();  // the singleton

	uint64_t unk00;  // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterFactory(const uint32_t& a_key)
	{
		IBSTCreator<CombatObjectBase>* creator = this;
		Manager::BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(a_key, creator);
	}

	virtual CombatObjectBase* Create();
};

template <class T, class Manager>
class AutoRegisterCreator :
	public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const uint32_t& a_key);

	virtual CombatObjectBase* Create();
};

template <>
AutoRegisterCreator<CombatCoveredPathDebugData, CombatObjectFactoryManager>::AutoRegisterCreator(const uint32_t& a_key) :
	AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>, CombatObjectFactoryManager>(a_key)
{
}
}   // namespace f4m_1408b20a0

// @f4 0x1408b20e0
// AutoRegisterCreator<CombatPathingRequestCovered,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<CombatPathingRequestCovered,BSTSmartPointerPathingFactoryManager<BSPath   bstcreatefactory.h:124
namespace f4m_1408b20f0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestCovered;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1408b20f0

// @f4 0x1408b2130
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoReg   bstfactory.h:205
namespace f4m_1408b2140 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestCovered;
template <class T0, class T1, class T2>
class CombatPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1408b2140

// @f4 0x1408b2180
// AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPath   bstfactory.h:205
namespace f4m_1408b2190 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPathDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1408b2190

// @f4 0x1408b21d0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequ   bstfactory.h:205
namespace f4m_1408b21e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestCovered;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1408b21e0

// @f4 0x1408b2220
// AutoRegisterPathBuilderFactory<CombatPathingRequestCovered,CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory<CombatPathingRequestCovered,CombatPathingRequestBuilder>   bspathfind.h:553
namespace f4m_1408b2230 {
class CombatPathingRequestCovered;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_3() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_2(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1408b2230

// @f4 0x1408b22e0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestCovered,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestCovered,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_1408b22f0 {
extern const uint8_t DAT_142d0ec00;
extern const uint8_t DAT_142d0ec40;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_3(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_3(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d0ec00;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_3(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_3(manager);
    }
    factory->vtable = &DAT_142d0ec40;
    return factory;
}
}   // namespace f4m_1408b22f0

// @f4 0x1408b23a0
// BSScrapArray<BSTTuple<NiPoint3,float> >::BSScrapArray<BSTTuple<NiPoint3,float> >   bsscraparray.inl:35
namespace f4m_1408b23b0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSScrapArray_ctor(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1408b23b0

// @f4 0x1408b2410
// BSScrapArray<CombatNavmeshSearchNode>::BSScrapArray<CombatNavmeshSearchNode>   bsscraparray.inl:35
namespace f4m_1408b2420 {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x28-byte items.
ScrapArray28* BSScrapArray_ctor_2(ScrapArray28* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x28);
    return array;
}
}   // namespace f4m_1408b2420

// @f4 0x1408b2480
// BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1408b2490 {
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
}   // namespace f4m_1408b2490

// @f4 0x1408b24a0
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1408b24b0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSTArray_ctor_2(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1408b24b0

// @f4 0x1408b2510
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1408b2520 {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x28-byte items.
ScrapArray28* BSTArray_ctor_3(ScrapArray28* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x28);
    return array;
}
}   // namespace f4m_1408b2520

// @f4 0x1408b2580
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >   bstarray.inl:43
namespace f4m_1408b2590 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* BSTArray_ctor_4(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_1408b2590

// @f4 0x1408b2620
// BSTSmallArray<CombatMathUtilities::GenericShape,2>::BSTSmallArray<CombatMathUtilities::GenericShape,2>   bstsmallarray.inl:129
namespace f4m_1408b2630 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* BSTSmallArray_ctor(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_1408b2630

// @f4 0x1408b26b0
// CombatDelegate<void __cdecl(CombatSuppressiveFireRequest &)>::CombatDelegate<void __cdecl(CombatSuppressiveFireRequest &)>   combatdelegate.h:87
namespace f4m_1408b26c0 {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1408b26c0

// @f4 0x1408b26e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyT   combatpathbuilder.inl:203
namespace f4m_1408b26f0 {
class CombatPathBuilder;
class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual bool VFunc08(CombatNavmeshSearch* apSearch);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class CombatCoverSearch {
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void VFunc00();

    uint8_t pad08[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint8_t pad178[0x50];
    uint32_t eState;
    uint32_t pad1CC;
};

class CombatPathingGoalPolicyCovered {
public:
    CombatPathingGoalPolicyCovered() : pSearch(nullptr), pCoverSearch(nullptr) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        CombatCoverSearch* pCover = pCoverSearch;
        pSearch = apSearch;
        pCover->SetRequest(apSearch->spRequest.pPtr);
    }

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(nullptr), pUnk08(nullptr), bUnk14(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    void* pUnk08;
    uint32_t uiFlags;
    bool bUnk14;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), bInTunnel(false) {
        this->uiFlags = 0x10000;
    }

    void Setup(CombatNavmeshSearch* apSearch) {
        BasePolicy::Setup(apSearch);
        const CombatPathingRequest* pReq = this->pSearch->spRequest.pPtr;
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*pReq);
        bInTunnel = false;
    }

    float fTunnelCost;
    bool bInTunnel;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x1408b26f0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest.pPtr->VFunc08(this)) {
        eState = 2;
    }
    CombatPathingGoalPolicyCovered::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace f4m_1408b26f0

// @f4 0x1408b27a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>   combatpathbuilder.inl:203
namespace f4m_1408b27b0 {
struct CombatPathBuilder;
struct Object2;
struct Object3;

struct CombatPathBuilder
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    Object3* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned char m1e0; // +0x1e0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    int m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_142d0edd8[];
void CombatCoverSearch_SetRequest(void*, void*);
void CombatNavmeshSearch_ctor(void*);
void CombatPathingSearchPolicyStandard_Setup(Object2*, void*);

void* CombatNavmeshSearchT_ctor(CombatPathBuilder* apBuilder)
{
    CombatNavmeshSearch_ctor(apBuilder);
    apBuilder->m1d0 = 0;
    apBuilder->m1d8 = 0;
    Object2* sub = (Object2*)&apBuilder->m1e0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m10 = 0x10000;
    sub->m18 = NiPoint3_ZERO;
    sub->m1c = DAT_145c08da4;
    sub->m20 = DAT_145c08da8;
    (&sub->m24)[0] = 0;
    Object3* value2 = apBuilder->m170;
    apBuilder->m0 = DAT_142d0edd8;
    if (value2->vf8(apBuilder) == 0)
    {
        apBuilder->m1c8 = 2;
    }
    void* value3 = apBuilder->m1d8;
    apBuilder->m1d0 = apBuilder;
    CombatCoverSearch_SetRequest(value3, (&apBuilder->m170)[0]);
    CombatPathingSearchPolicyStandard_Setup(sub, apBuilder);
    return apBuilder;
}
}   // namespace f4m_1408b27b0

// @f4 0x1408b2900
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolic   combatpathbuilder.inl:203
namespace f4m_1408b2910 {
class CombatPathBuilder;
class CombatNavmeshSearch;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
};

class CombatPathingRequest {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
    virtual void vf00();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint32_t eState;
    uint32_t unk1cc;
};

class CombatPathingGoalPolicyStandard {
public:
    CombatPathingGoalPolicyStandard() : pSearch(0) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;
    uint64_t unk08, unk10, unk18, unk20;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), unk08(0), uiFlags(0x10000), bBackward(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;
    uint64_t unk08;
    uint32_t uiFlags;
    bool bBackward;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(CombatPathingRequest const& arRequest);
};

template <class P> class CombatPathingSearchPolicyTunnel : public P {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0), bTunneled(false) {}
    void Setup(CombatNavmeshSearch* apSearch) {
        P::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*this->pSearch->spRequest);
        bTunneled = false;
    }
    float fTunnelCost;
    bool bTunneled;
};

template <class G, class S> class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
    virtual void vf00();
};

struct SearchPolicyRef_1408b2910 { CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>* p; };
// src: PC_PDB_2019 0x1408b2910
template <> CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    SearchPolicyRef_1408b2910 policy = { this };
    if (!spRequest->SetupSearch(this))
        eState = 2;
    CombatPathingGoalPolicyStandard::Setup(this);
    policy.p->Setup(this);
}
}   // namespace f4m_1408b2910

// @f4 0x1408b2a40
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>   combattunnelpath.inl:96
namespace f4m_1408b2a50 {
extern char DAT_142d0f4b8;

struct VtableObject {
    void* vtable;
};

void CombatNavmeshSearchT_ctor_2(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatNavmeshSearchTunnel_ctor(VtableObject* object)
{
    CombatNavmeshSearchT_ctor_2(object);
    object->vtable = &DAT_142d0f4b8;
    return object;
}
}   // namespace f4m_1408b2a50

// @f4 0x1408b2a70
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>   combattunnelpath.inl:96
namespace f4m_1408b2a80 {
extern char DAT_142d0f398;

struct VtableObject {
    void* vtable;
};

void CombatNavmeshSearchT_ctor_3(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatNavmeshSearchTunnel_ctor_2(VtableObject* object)
{
    CombatNavmeshSearchT_ctor_3(object);
    object->vtable = &DAT_142d0f398;
    return object;
}
}   // namespace f4m_1408b2a80

// @f4 0x1408b2aa0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyCovered,CombatPathingSearchP   combatpathbuilder.h:175
namespace f4m_1408b2ab0 {
extern char DAT_142d0ef98;

struct VtableObject {
    void* vtable;
};

void CombatPathBuilderOpen_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderT_ctor(VtableObject* object)
{
    CombatPathBuilderOpen_ctor(object);
    object->vtable = &DAT_142d0ef98;
    return object;
}
}   // namespace f4m_1408b2ab0

// @f4 0x1408b2ad0
// CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyStandard,CombatPath   combatpathbuilder.h:175
namespace f4m_1408b2ae0 {
extern char DAT_142d0ef58;

struct VtableObject {
    void* vtable;
};

void CombatPathBuilderStandard_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderT_ctor_2(VtableObject* object)
{
    CombatPathBuilderStandard_ctor(object);
    object->vtable = &DAT_142d0ef58;
    return object;
}
}   // namespace f4m_1408b2ae0

// @f4 0x1408b2b30
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNon   combatpath.h:256
namespace f4m_1408b2b40 {
struct CombatController;
struct CombatPathDestinationNone;
struct CombatPathContext;

struct CoverReference
{
    const void* dispatch;
    long referenceCount;
};

struct SharedPathData
{
    long referenceCount;
};

struct CoverReferencePtr
{
    CoverReference* value;

    CoverReferencePtr(const CoverReferencePtr& source) : value(source.value)
    {
        CoverReference* cover = source.value;
        if (cover)
            _InterlockedIncrement(&cover->referenceCount);
    }
};

struct OwnedCoverReferencePtr
{
    CoverReference* value;

    OwnedCoverReferencePtr(const OwnedCoverReferencePtr& source) : value(source.value)
    {
        CoverReference* cover = source.value;
        if (cover)
            _InterlockedIncrement(&cover->referenceCount);
        value = cover;
    }
};

struct SharedPathDataPtr
{
    SharedPathData* value;

    SharedPathDataPtr(const SharedPathDataPtr& source) : value(source.value)
    {
        SharedPathData* data = source.value;
        if (data)
            _InterlockedIncrement(&data->referenceCount);
    }
};

struct CombatPathRequestCovered
{
    CoverReferencePtr startCover;
    OwnedCoverReferencePtr endCover;
    SharedPathDataPtr sharedPath;
    float startDistance;
    float endDistance;
    float clearance;
    uint32_t flags;

    CombatPathRequestCovered(const CombatPathRequestCovered& source)
        : startCover(source.startCover), endCover(source.endCover),
          sharedPath(source.sharedPath), startDistance(source.startDistance),
          endDistance(source.endDistance), clearance(source.clearance),
          flags(source.flags)
    {}
};

struct CombatCoveredPath
{
    const void* dispatch;

    CombatPathRequestCovered& Request()
    {
        return *reinterpret_cast<CombatPathRequestCovered*>(
            reinterpret_cast<uint8_t*>(this) + 0xd0);
    }
};

extern const char DAT_142d0efd8;
void CombatSharedPathT_ctor(CombatCoveredPath* path, CombatController* controller,
                   CombatPathContext* context);

CombatCoveredPath* CombatPathT_ctor(CombatCoveredPath* path, CombatController* controller,
                                const CombatPathRequestCovered* request,
                                const CombatPathDestinationNone* destination,
                                CombatPathContext* context)
{
    CombatSharedPathT_ctor(path, controller, context);
    path->Request().CombatPathRequestCovered::CombatPathRequestCovered(*request);
    path->dispatch = &DAT_142d0efd8;
    return path;
}
}   // namespace f4m_1408b2b40

// @f4 0x1408b2be0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:256
namespace f4m_1408b2bf0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_2(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_5(void* data, const void* other) throw();
void BSTArray_ctor_6(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_2(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_5(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_6(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestCovered*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1408b2bf0

// @f4 0x1408b2c90
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:256
namespace f4m_1408b2ca0 {
uint64_t CombatPath_ctor(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142d0e938[];
extern unsigned char DAT_142d0f0d8[];

uint64_t CombatPathT_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    CombatPath_ctor(arg1, arg2, arg5);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0e938);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value611;
    const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value821 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value821)->value);
    }
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value941;
    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    if (!(value1051 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1051)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value1051;
    const uint64_t value1251 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = value1251;
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    if (!(value1361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1361)->value);
    }
    const uint32_t value1481 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x90) = value1481;
    const uint32_t value1571 = *reinterpret_cast<const uint32_t*>(arg3 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = value1571;
    const uint32_t value1661 = *reinterpret_cast<const uint32_t*>(arg3 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value1661;
    const uint32_t value1751 = *reinterpret_cast<const uint32_t*>(arg3 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x9c) = value1751;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0f0d8);
    return arg1;
}
}   // namespace f4m_1408b2ca0

// @f4 0x1408b2d60
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:256
namespace f4m_1408b2d70 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_2(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_5(void* data, const void* other) throw();
void BSTArray_ctor_6(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_2(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_5(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_6(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestCovered*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1408b2d70

// @f4 0x1408b3010
// CombatPathingSearchArea::CombatPathingSearchArea   combatpathingrequest.h:65
namespace f4m_1408b3020 {
// src: PC_PDB_2019 0x1408b3020

extern char DAT_142c4cc38[];  // NiRefObject vtable
extern char DAT_142d08e20[];  // CombatObject vtable
extern char DAT_142d0e900[];  // CombatPathingSearchArea vtable
extern long NiRefObject_ms_uiObjects;

void BSTArrayBase_ctor(BSTArrayBase* obj);  // BSTArrayBase::BSTArrayBase

struct CombatPathingSearchArea {
    void* vtable;         // 0x00
    uint32_t refCount;    // 0x08
    uint32_t reserved;    // 0x0c
    uint32_t flags;       // 0x10
    uint8_t pad[0x144];   // 0x14
    BSTArrayBase array;   // 0x158

    CombatPathingSearchArea();
};

CombatPathingSearchArea::CombatPathingSearchArea() {
    // NiRefObject base
    vtable = reinterpret_cast<void*>(&DAT_142c4cc38);
    refCount = 0;

    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    // CombatObject base
    vtable = reinterpret_cast<void*>(&DAT_142d08e20);
    // The flag lives 0x148 bytes before the array; address it from the array pointer.
    enum { kFlagWordsBeforeArray = 0x52 };
    uint32_t* flagsPtr = reinterpret_cast<uint32_t*>(&array) - kFlagWordsBeforeArray;
    *flagsPtr = 0x80000000u;

    // BSTArrayBase member
    BSTArrayBase_ctor(&array);

    // Final derived vtable
    vtable = reinterpret_cast<void*>(&DAT_142d0e900);
}
}   // namespace f4m_1408b3020

// @f4 0x1408b3270
// CombatMathUtilities::ShapeCollection::ShapeCollection
namespace f4m_1408b3280 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* CombatMathUtilities_ShapeCollection_ctor(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_1408b3280

// @f4 0x1408b3360
// BSScrapArray<BSTTuple<NiPoint3,float> >::~BSScrapArray<BSTTuple<NiPoint3,float> >
namespace f4m_1408b3370 {
struct BSTTupleNiPoint3Float;  // BSTTuple<NiPoint3,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<NiPoint3,float>, BSScrapArrayAllocator>
struct BSTTupleNiPoint3FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleNiPoint3FloatArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1408b3370

// @f4 0x1408b3390
// BSScrapArray<CombatNavmeshSearchNode>::~BSScrapArray<CombatNavmeshSearchNode>
namespace f4m_1408b33a0 {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>
struct CombatNavmeshSearchNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatNavmeshSearchNodeArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1408b33a0

// @f4 0x1408b33c0
// BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408b33d0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatCoverSearchDebugData : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1408b33d0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1408b33d0

// @f4 0x1408b3440
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408b3450 {
struct BSTTupleFloatCombatController;  // BSTTuple<float,CombatController*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,CombatController*>, BSTArrayHeapAllocator>
struct BSTTupleFloatCombatControllerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatCombatControllerArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1408b3450

// @f4 0x1408b3480
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1408b3490 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1408b3490

// @f4 0x1408b34b0
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::~BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1408b34c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1408b34c0

// @f4 0x1408b34e0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::~BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >   bstarray.inl:155
namespace f4m_1408b34f0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_dtor_4(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_1408b34f0

// @f4 0x1408b3580
// BSTSmallArray<CombatMathUtilities::GenericShape,2>::~BSTSmallArray<CombatMathUtilities::GenericShape,2>
namespace f4m_1408b3590 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_dtor(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_1408b3590

// @f4 0x1408b3600
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::~CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicy
namespace f4m_1408b3610 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x1d8];
    RefCounted* refCounted;
};

void CombatNavmeshSearch_dtor(Object* object);

void CombatNavmeshSearchT_dtor(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    CombatNavmeshSearch_dtor(object);
}
}   // namespace f4m_1408b3610

// @f4 0x1408b3630
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::~CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>
namespace f4m_1408b3640 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    RefCountedHeldObject* object;  // 1d8
};

void CombatNavmeshSearch_dtor(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void CombatNavmeshSearchT_dtor_2(RefHolder1d8* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    CombatNavmeshSearch_dtor(holder);
}
}   // namespace f4m_1408b3640

// @f4 0x1408b3660
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>
namespace f4m_1408b3670 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    RefCountedHeldObject* object;  // 1d8
};

void CombatNavmeshSearch_dtor(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void CombatNavmeshSearchT_dtor_3(RefHolder1d8* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    CombatNavmeshSearch_dtor(holder);
}
}   // namespace f4m_1408b3670

// @f4 0x1408b36b0
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>
namespace f4m_1408b36c0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    RefCountedHeldObject* object;  // 1d8
};

void CombatNavmeshSearch_dtor(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void CombatNavmeshSearchTunnel_dtor(RefHolder1d8* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    CombatNavmeshSearch_dtor(holder);
}
}   // namespace f4m_1408b36c0

// @f4 0x1408b36f0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::~CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyCovered,CombatPathingSearch
namespace f4m_1408b3700 {
// src: reasoned name. A part embedded at +0x80 that is cleared first.
class EmbeddedPart {
public:
    void CombatRayCastPath_dtor();
};

// src: reasoned name. An object that clears its embedded part and then its base state.
class PartedObject {
public:
    void CombatPathBuilder_dtor();  // clears the base state
    void CombatPathBuilderT_dtor();

    char unk00[0x80];
    EmbeddedPart part;  // 80
};

// Clears the part at +0x80, then the base state.
void PartedObject::CombatPathBuilderT_dtor()
{
    part.CombatRayCastPath_dtor();
    CombatPathBuilder_dtor();
}
}   // namespace f4m_1408b3700

// @f4 0x1408b3710
// CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::~CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyStandard,CombatPat
namespace f4m_1408b3720 {
struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void CombatRayCastPath_dtor(uint8_t* element);
void BSPathingLocation_dtor(uint8_t* field);
void CombatPathBuilder_dtor(Object* object);

void CombatPathBuilderT_dtor_2(Object* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        CombatRayCastPath_dtor(element);
    }
    BSPathingLocation_dtor(&object->unknown080);
    CombatPathBuilder_dtor(object);
}
}   // namespace f4m_1408b3720

// @f4 0x1408b3790
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::~CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNo   combatpath.h:257
namespace f4m_1408b37a0 {
extern void* DAT_142d0efd8[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0xd0.
struct CombatPathView_1408b37a0 {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0xb8];
    char member[8];     // D0
};

void CombatPath_Fail(CombatPathView_1408b37a0* path);  // cancels the pending request
void CombatPathRequestCovered_dtor(void* member);                   // the member's destructor
void CombatSharedPathT_dtor(CombatPathView_1408b37a0* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void CombatPathT_dtor(CombatPathView_1408b37a0* path)
{
    path->vtable = DAT_142d0efd8;
    if (path->state - 1 <= 3) {
        CombatPath_Fail(path);
    }
    CombatPathRequestCovered_dtor(path->member);
    CombatSharedPathT_dtor(path);
}
}   // namespace f4m_1408b37a0

// @f4 0x1408b37d0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::~CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:257
namespace f4m_1408b37e0 {
extern void* DAT_142d0f1d8[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0x98.
struct CombatPathView_1408b37e0 {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0x80];
    char member[8];     // 98
};

void CombatPath_Fail(CombatPathView_1408b37e0* path);  // cancels the pending request
void CombatPathRequestCovered_dtor(void* member);                   // the member's destructor
void CombatSharedPathT_dtor_2(CombatPathView_1408b37e0* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void CombatPathT_dtor_2(CombatPathView_1408b37e0* path)
{
    path->vtable = DAT_142d0f1d8;
    if (path->state - 1 <= 3) {
        CombatPath_Fail(path);
    }
    CombatPathRequestCovered_dtor(path->member);
    CombatSharedPathT_dtor_2(path);
}
}   // namespace f4m_1408b37e0

// @f4 0x1408b3810
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::~CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:257
namespace f4m_1408b3820 {
extern "C" void* DAT_142d0f0d8;
extern "C" void CombatPath_Fail();
extern "C" void CombatPathRequestCovered_dtor(void* self);
extern "C" void CombatCoveredPath_dtor(void* self);

struct CombatPathT_1408b3820 {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void CombatPathT_dtor_3(CombatPathT_1408b3820* self)
{
    self->vtable = &DAT_142d0f0d8;
    uint32_t state = self->unk14 - 1;
    if (state <= 3) {
        CombatPath_Fail();
    }
    CombatPathRequestCovered_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
    CombatCoveredPath_dtor(self);
}
}   // namespace f4m_1408b3820

// @f4 0x1408b3850
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::~CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:257
namespace f4m_1408b3860 {
extern void* DAT_142d0ee38[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0x40.
struct CombatPathView_1408b3860 {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0x28];
    char member[8];     // 40
};

void CombatPath_Fail(CombatPathView_1408b3860* path);  // cancels the pending request
void CombatPathRequestCovered_dtor(void* member);                   // the member's destructor
void CombatPath_dtor(CombatPathView_1408b3860* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void CombatPathT_dtor_4(CombatPathView_1408b3860* path)
{
    path->vtable = DAT_142d0ee38;
    if (path->state - 1 <= 3) {
        CombatPath_Fail(path);
    }
    CombatPathRequestCovered_dtor(path->member);
    CombatPath_dtor(path);
}
}   // namespace f4m_1408b3860

// @f4 0x1408b3930
// CombatCoveredPathDebugData::~CombatCoveredPathDebugData
namespace f4m_1408b3940 {
struct Object;
struct Type1_10;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member18_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Member18_Object k18;
	BSFixedString k30;
};

struct Type1_10
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSTArray_dtor_5(void*);
void BSPathingSolution_dtor(Type1_10*);
void MemoryManager_UpdateInitState(void*, void*);
void CombatObjectBase_dtor(Object*);

void CombatCoveredPathDebugData_dtor(Object* apThis)
{
	apThis->k30.~BSFixedString();
	BSTArray_dtor_5(&apThis->k18);
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSPathingSolution_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	CombatObjectBase_dtor(apThis);
}
}   // namespace f4m_1408b3940

// @f4 0x1408b39c0
// CombatPathRequestCovered::~CombatPathRequestCovered
namespace f4m_1408b39d0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
protected:
    static void UpdateInitState(char*, unsigned int*) throw();
    friend struct SolutionPtr;
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct Container14249c4f0 {
    long refCount;
    ~Container14249c4f0() throw();
};

struct SolutionPtr {
    Container14249c4f0* p;
    ~SolutionPtr() throw()
    {
        Container14249c4f0* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0) {
            obj->~Container14249c4f0();
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)DAT_1438cc980)->Deallocate(obj, false);
        }
    }
};

class CoverSearch {
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};
struct CoverSearchPtr {
    CoverSearch* p;
    ~CoverSearchPtr() throw()
    {
        CoverSearch* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            obj->DeleteThis();
    }
};

class PathingObject {
public:
    virtual ~PathingObject() throw();
    long refCount;
};
struct PathingPtr {
    PathingObject* p;
    ~PathingPtr() throw()
    {
        PathingObject* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            delete obj;
    }
};

struct CombatPathRequestBase {
    PathingPtr request;
};

class CombatPathRequestCovered : public CombatPathRequestBase {
public:
    ~CombatPathRequestCovered() throw();

    CoverSearchPtr spCoverSearch;
    SolutionPtr spPath;
};

// src: PC_PDB_2019 0x1408b39d0
CombatPathRequestCovered::~CombatPathRequestCovered() throw()
{
}
}   // namespace f4m_1408b39d0

// @f4 0x1408b3aa0
// CombatPathingRequestCovered::~CombatPathingRequestCovered
#pragma push_macro("CombatPathingRequest_1408b3ab0")
#pragma push_macro("Container_1408b3ab0")
#pragma push_macro("MemoryManager_1408b3ab0")
namespace f4m_1408b3ab0 {
// addr: 0x1408b3ab0
// src: Fallout CombatPathingRequestCovered destructor (PC_PDB_2019 0x1408b3ab0)

#define MemoryManager_1408b3ab0 MemoryManager
#define Container_1408b3ab0 Container14249c4f0
#define CombatPathingRequest_1408b3ab0 CombatPathingRequest

template <class T> struct BSTSmartPointer_1408b3ab0;

class MemoryManager_1408b3ab0
{
    template <class T> friend struct BSTSmartPointer_1408b3ab0;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void Deallocate(void* apMem, bool abAligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1408b3ab0 DAT_1438cc980;

struct Container_1408b3ab0
{
    long uiRefCount;
    ~Container_1408b3ab0();
};

struct CombatCoverSearch_1408b3ab0
{
    virtual void Unk00();
    virtual void DeleteThis();
    long uiRefCount;
};

template <class T>
struct BSTSmartPointer_1408b3ab0
{
    T* pPtr;
    ~BSTSmartPointer_1408b3ab0()
    {
        T* p = pPtr;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->uiRefCount);
            if (newCount == 0)
            {
                p->~T();
                if (DAT_1438cce00 != 2)
                    MemoryManager_1408b3ab0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(p, false);
            }
        }
    }
};

template <class T>
struct NiPointer_1408b3ab0
{
    T* pObject;
    ~NiPointer_1408b3ab0()
    {
        T* p = pObject;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->uiRefCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }
};

struct __declspec(novtable) CombatPathingRequest_1408b3ab0
{
    char pad008[0x160];
    virtual ~CombatPathingRequest_1408b3ab0();
};

struct CombatPathingRequestCovered_1408b3ab0 : CombatPathingRequest_1408b3ab0
{
    NiPointer_1408b3ab0<CombatCoverSearch_1408b3ab0> spCoverSearch;
    BSTSmartPointer_1408b3ab0<Container_1408b3ab0> spSolution;

    void CombatPathingRequestCovered_dtor();
};

void CombatPathingRequestCovered_1408b3ab0::CombatPathingRequestCovered_dtor()
{
    spSolution.~BSTSmartPointer_1408b3ab0<Container_1408b3ab0>();
    spCoverSearch.~NiPointer_1408b3ab0<CombatCoverSearch_1408b3ab0>();
    CombatPathingRequest_1408b3ab0::~CombatPathingRequest_1408b3ab0();
}
}   // namespace f4m_1408b3ab0
#pragma pop_macro("CombatPathingRequest_1408b3ab0")
#pragma pop_macro("Container_1408b3ab0")
#pragma pop_macro("MemoryManager_1408b3ab0")

// @f4 0x1408b3b90
// CombatSuppressiveFireRequest::~CombatSuppressiveFireRequest
namespace f4m_1408b3ba0 {
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);
class DispatchInterface1408b3ba0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatSuppressiveFireRequest_dtor(uint64_t arg1)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value91 == 0)) {
        const uint32_t atomicValue181 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value91 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue181 != 0)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value91);
            reinterpret_cast<DispatchInterface1408b3ba0_1b*>(value91)->Invoke();
        }
    }
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value301 == 0)) {
        BSTArrayHeapAllocator_Deallocate(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    BSTArrayBase_dtor(arg1 + 0x10);
    return BSTArrayHeapAllocator_dtor(arg1);
}
}   // namespace f4m_1408b3ba0

// @f4 0x1408b3be0
// CombatMathUtilities::ShapeCollection::~ShapeCollection
namespace f4m_1408b3bf0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void CombatMathUtilities_ShapeCollection_dtor(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_1408b3bf0

// @f4 0x1408b3c20
// NiPointer<CombatCoverLocation>::operator=   nismartpointer.h:155
namespace f4m_1408b3c30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3c30

// @f4 0x1408b3c60
// NiPointer<CombatCoverSearch>::operator=   nismartpointer.h:143
namespace f4m_1408b3c70 {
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
}   // namespace f4m_1408b3c70

// @f4 0x1408b3ca0
// NiPointer<CombatCoverSearch>::operator=   nismartpointer.h:155
namespace f4m_1408b3cb0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_3(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3cb0

// @f4 0x1408b3ce0
// NiPointer<CombatCoverSearchDebugData>::operator=   nismartpointer.h:155
namespace f4m_1408b3cf0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_4(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3cf0

// @f4 0x1408b3d20
// NiPointer<CombatCoverSearchResult>::operator=   nismartpointer.h:155
namespace f4m_1408b3d30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_5(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3d30

// @f4 0x1408b3d60
// NiPointer<CombatPathingSearchArea>::operator=   nismartpointer.h:155
namespace f4m_1408b3d70 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_6(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3d70

// @f4 0x1408b3da0
// NiPointer<CombatSuppressiveFireBehavior>::operator=   nismartpointer.h:143
namespace f4m_1408b3db0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_7(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_1408b3db0

// @f4 0x1408b3de0
// NiPointer<CombatSuppressiveFireBehavior>::operator=   nismartpointer.h:155
namespace f4m_1408b3df0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_8(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3df0

// @f4 0x1408b3fd0
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone> >::`scalar deleting destructor'
namespace f4m_1408b3fe0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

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
}   // namespace f4m_1408b3fe0

// @f4 0x1408b4020
// AutoRegisterCombatObject<CombatCoveredPathDebugData>::`scalar deleting destructor'
namespace f4m_1408b4030 {
class CombatObjectBase;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* AutoRegisterCombatObject_scalar_deleting_destructor_2(IBSTCreator<CombatObjectBase>* creator, unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1408b4030

// @f4 0x1408b4070
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1408b4080 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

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
}   // namespace f4m_1408b4080

// @f4 0x1408b40c0
// AutoRegisterCreator<CombatCoveredPathDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1408b40d0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatCoveredPathDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatCoveredPathDebugData_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408b40d0

// @f4 0x1408b4110
// AutoRegisterCreator<CombatPathingRequestCovered,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1408b4120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_1408b4120

// @f4 0x1408b4160
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar
namespace f4m_1408b4170 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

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
}   // namespace f4m_1408b4170

// @f4 0x1408b41b0
// AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1408b41c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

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
}   // namespace f4m_1408b41c0

// @f4 0x1408b4200
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1408b4210 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_1408b4210

// @f4 0x1408b4250
// AutoRegisterPathBuilderFactory<CombatPathingRequestCovered,CombatPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_1408b4260 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1408b4260

// @f4 0x1408b42a0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestCovered,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1408b42b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_1408b42b0

// @f4 0x1408b42f0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >::`scalar deleting destructor'
namespace f4m_1408b4300 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_1408b4300

// @f4 0x1408b4340
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1408b4350 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408b4350

// @f4 0x1408b4390
// BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1408b43a0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatCoveredPathDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408b43a0

// @f4 0x1408b43e0
// BSTDerivedCreator<CombatPathingRequestCovered,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1408b43f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_1408b43f0

// @f4 0x1408b4430
// BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >::`scalar deleting destructor'
namespace f4m_1408b4440 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A heap object holding one counted reference at +8.
struct CountedRefHolderAt8 {
    void* unk00;               // 00
    CountedRefObject* object;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolderAt8* BSTTuple_scalar_deleting_destructor(CountedRefHolderAt8* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408b4440

// @f4 0x1408b44a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::`scalar deleting destructor'
namespace f4m_1408b44b0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_destructor(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b44b0

// @f4 0x1408b4520
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::`scalar deleting destructor'
namespace f4m_1408b4530 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_destructor_2(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b4530

// @f4 0x1408b45a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1408b45b0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_destructor_3(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b45b0

// @f4 0x1408b4620
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::`scalar deleting destructor'
namespace f4m_1408b4630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4630

// @f4 0x1408b4680
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1408b4690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4690

// @f4 0x1408b46e0
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1408b46f0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchTunnel_scalar_deleting_destructor(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b46f0

// @f4 0x1408b4760
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1408b4770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchTunnel_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4770

// @f4 0x1408b47c0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1408b47d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct GoalPolicy;
struct PathBuilder;

void CombatRayCastPath_dtor(GoalPolicy* policy) throw();
void CombatPathBuilder_dtor(PathBuilder* builder) throw();

// Goal policy state torn down by its own routine.
struct GoalPolicy
{
    ~GoalPolicy() { CombatRayCastPath_dtor(this); }

    uint8_t data[0x10];
};

// Path builder with a covered-goal policy at 0x80; the base builder's teardown runs out of line.
struct PathBuilder
{
    uint8_t baseData[0x80];
    GoalPolicy goalPolicy;  // 0x80

    PathBuilder* CombatPathBuilderT_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down the goal policy and the base builder, then frees it when asked to.
PathBuilder* PathBuilder::CombatPathBuilderT_scalar_deleting_destructor(uint32_t flags)
{
    goalPolicy.~GoalPolicy();
    CombatPathBuilder_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1408b47d0

// @f4 0x1408b4830
// CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1408b4840 {
extern "C" void CombatRayCastPath_dtor(void* self);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void CombatPathBuilder_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1408b4840 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls_1408b4840* CombatPathBuilderT_scalar_deleting_destructor_2(Cls_1408b4840* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        CombatRayCastPath_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x80);
    CombatPathBuilder_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1408b4840

// @f4 0x1408b48e0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1408b48f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0efd8[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatSharedPathT_dtor(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0efd8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatSharedPathT_dtor(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b48f0

// @f4 0x1408b4960
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1408b4970 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0f1d8[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatSharedPathT_dtor_2(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0f1d8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatSharedPathT_dtor_2(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b4970

// @f4 0x1408b49e0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1408b49f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0f0d8[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestCovered_DestinationNone* CombatPathT_CoveredPath_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0f0d8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b49f0

// @f4 0x1408b4a60
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1408b4a70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d0ee38[];
void CombatPath_Fail(CombatPathT_Path_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestCovered_DestinationNone* CombatPathT_Path_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d0ee38;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatPath_dtor(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1408b4a70

// @f4 0x1408b4ae0
// CombatCoveredPath::`scalar deleting destructor'
namespace f4m_1408b4af0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatCoveredPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoveredPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatCoveredPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4af0

// @f4 0x1408b4b40
// CombatCoveredPathDebugData::`scalar deleting destructor'
namespace f4m_1408b4b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatCoveredPathDebugData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoveredPathDebugData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatCoveredPathDebugData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4b50

// @f4 0x1408b4ba0
// CombatPathBuilderCovered::`scalar deleting destructor'
namespace f4m_1408b4bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathBuilder_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathBuilderCovered_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathBuilder_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4bb0

// @f4 0x1408b4c00
// CombatPathingRequestCovered::`scalar deleting destructor'
namespace f4m_1408b4c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathingRequestCovered_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestCovered_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathingRequestCovered_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4c10

// @f4 0x1408b4c60
// CombatPathingSearchArea::`scalar deleting destructor'
namespace f4m_1408b4c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void CombatObjectBase_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct SmallArrayHeapAllocatorCore
{
    uint32_t m_flags;
    uint32_t m_capacity;
    union
    {
        void* m_data;
        uint8_t m_inline[0x140];
    };

    void* QBuffer()
    {
        return (m_flags & 0x80000000u) ? (void*)m_inline : m_data;
    }
};

struct ShapeCollection
{
    SmallArrayHeapAllocatorCore m_allocator;
    uint32_t m_count;

    void Destroy()
    {
        if (m_allocator.QBuffer())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&m_allocator);
            m_count = 0;
        }
        BSTArrayBase_dtor(&m_count);
    }
};

struct CombatObject
{
    void* m_vfptr;
    uint32_t m_refCount;
};

class CombatPathingSearchArea : public CombatObject, public ShapeCollection
{
public:
    void* CombatPathingSearchArea_scalar_deleting_destructor(unsigned int flags);
};

void* CombatPathingSearchArea::CombatPathingSearchArea_scalar_deleting_destructor(unsigned int flags)
{
    Destroy();
    CombatObjectBase_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1408b4c70

// @f4 0x1408b4df0
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1408b4e00 {
// A BSTArray seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

// src: reasoned name. One 0x28-byte item of the array.
struct ArrayItem28 {
    char unk[0x28];
};

void BSTArray_ConstructItems(ScrapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem28& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x28-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_Add_4(ScrapArrayParts* array, const ArrayItem28& value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x28);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems(array, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1408b4e00

// @f4 0x1408b4e60
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::Add   bstarray.inl:584
namespace f4m_1408b4e70 {
namespace CombatMathUtilities
{
	class GenericShape;
}

// Small-buffer allocator: a capacity word (bit 31 set while the block is on the heap),
// then either the heap pointer or N bytes of inline storage.  src: PC_PDB_2019 0x1408b4e70
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity;
	union {
		void* heap;
		char local[N];
	} data;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b4e70
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t Add(const T& aValue);
};

typedef BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > GenericShapeArray;

void BSTArray_ConstructItems_3(GenericShapeArray* array, uint32_t aiStartIndex, uint32_t aiCount,
	const CombatMathUtilities::GenericShape& aP0);

// Appends one element and returns its index, or 0xFFFFFFFF when the array cannot grow.
// src: PC_PDB_2019 0x1408b4e70
template <>
uint32_t GenericShapeArray::Add(const CombatMathUtilities::GenericShape& aValue)
{
	uint32_t cap = capacity;
	cap &= ~0x80000000u;

	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > functor(this);

	const uint32_t index = AddUninitialized(functor, cap, 0xA0);
	if (index != static_cast<uint32_t>(-1)) {
		BSTArray_ConstructItems_3(this, index, 1, aValue);
	}
	return index;
}
}   // namespace f4m_1408b4e70

// @f4 0x1408b4ee0
// CombatCoverSearch::AddCoverKey   combatcoverutilities.h:394
namespace f4m_1408b4ef0 {
struct HashMap {
    uint8_t pad[0x20];
    void* buckets;
};

struct Owner {
    uint8_t pad[0xd8];
    HashMap map;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_4(HashMap* m, void* buckets, uint32_t hash, uint32_t* a, uint32_t* b, uint8_t* c);
void BSTScatterTableBase_Rehash_4(HashMap* m);

bool CombatCoverSearch_AddCoverKey(Owner* self, uint32_t key)
{
    uint32_t hash;
    uint8_t found;
    HashMap* m = &self->map;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_4(m, m->buckets, h, &key, &key, &found);
    while (!ok) {
        BSTScatterTableBase_Rehash_4(m);
        ok = BSTScatterTableKernel_SetAt_4(m, m->buckets, h, &key, &key, &found);
    }
    return ok;
}
}   // namespace f4m_1408b4ef0

// @f4 0x1408b6280
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1408b6290 {
// src: PC_PDB_2019 0x1408b6290 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (members)
template <class T>
class CombatPathingSearchPolicyTunnel : public T
{
public:
    float fTunnelCost;  // 18
    bool bTunneled;     // 1C
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1408b6290
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1408b6290

// @f4 0x1408b6380
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1408b6390 {
// src: PC_PDB_2019 0x1408b6390 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1408b6390
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1408b6390

// @f4 0x1408b6480
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1408b6490 {
// src: PC_PDB_2019 0x1408b6490 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1408b6490
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1408b6490

// @f4 0x1408b6820
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1408b6830 {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void CombatNavmeshSearchT_AddStartNodes(ScrapItem20Taker* taker, const ScrapItem20Array* array)
{
    const ScrapItem20* it = array->size == 0 ? 0 : array->data;
    const ScrapItem20* end = array->size == 0 ? 0 : array->data + array->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace f4m_1408b6830

// @f4 0x1408b6880
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1408b6890 {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void CombatNavmeshSearchT_AddStartNodes_2(ScrapItem20Taker* taker, const ScrapItem20Array* array)
{
    const ScrapItem20* it = array->size == 0 ? 0 : array->data;
    const ScrapItem20* end = array->size == 0 ? 0 : array->data + array->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace f4m_1408b6890

// @f4 0x1408b68e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1408b68f0 {
struct CombatEntry
{
    uint64_t data[4];
};

struct CombatEntries
{
    void* allocator;
    CombatEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    CombatEntry* Iterator(uint32_t index) const
    {
        CombatEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

class CombatEntryVisitor
{
public:
    virtual void Reset();
    virtual void Begin();
    virtual void End();
    virtual void Visit(CombatEntry& entry, float elapsed);

    void CombatNavmeshSearchT_AddStartNodes_3(const CombatEntries& entries);
};

void CombatEntryVisitor::CombatNavmeshSearchT_AddStartNodes_3(const CombatEntries& entries)
{
    CombatEntry* current = entries.Iterator(0);
    CombatEntry* end = entries.Iterator(entries.count);
    while (current != end)
    {
        Visit(*current, 0.0f);
        ++current;
    }
}
}   // namespace f4m_1408b68f0

// @f4 0x1408b6940
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1408b6950 {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void CombatNavmeshSearchT_AddStartNodes_4(ScrapItem20Taker* taker, const ScrapItem20Array* array)
{
    const ScrapItem20* it = array->size == 0 ? 0 : array->data;
    const ScrapItem20* end = array->size == 0 ? 0 : array->data + array->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace f4m_1408b6950

// @f4 0x1408b69a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1408b69b0 {
struct Entry
{
    uint64_t recordData[4];
};

struct EntryArray
{
    void* allocator;
    Entry* entries;
    uint64_t storageState;
    uint32_t count;

    const Entry* GetIterator(uint32_t index, uint32_t entryCount) const
    {
        const Entry* iterator = 0;
        if (entryCount)
            iterator = entries + index;
        return iterator;
    }
};

struct EntryProcessor
{
    virtual ~EntryProcessor();
    virtual void BeginProcessing();
    virtual void EndProcessing();
    virtual void Process(const Entry& entry, float weight);

    void CombatNavmeshSearchT_AddStartNodes_5(const EntryArray& source);
};

void EntryProcessor::CombatNavmeshSearchT_AddStartNodes_5(const EntryArray& source)
{
    uint32_t count = source.count;
    const Entry* current = source.GetIterator(0, count);
    const Entry* end = source.GetIterator(count, count);
    for (; current != end; ++current)
        Process(*current, 0.0f);
}
}   // namespace f4m_1408b69b0

// @f4 0x1408b6a00
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1408b6a10 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1408b6a10

// @f4 0x1408b6a40
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1408b6a50 {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace f4m_1408b6a50

// @f4 0x1408b6a80
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::AddUninitialized   bstarray.inl:731
namespace f4m_1408b6a90 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xa0-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(SmallArray140* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x140>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0xa0);
}
}   // namespace f4m_1408b6a90

// @f4 0x1408b6ac0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >::Allocate   bstarray.h:838
namespace f4m_1408b6ad0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 320); }
}   // namespace f4m_1408b6ad0

// @f4 0x1408b6ad0
// BSTSmallArrayHeapAllocator<320>::Allocate   bstsmallarray.inl:36
namespace f4m_1408b6ae0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x140);
}
}   // namespace f4m_1408b6ae0

// @f4 0x1408b6d90
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1408b6da0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath(char* rcx)
{
    return CombatPathRequest_Build(rcx + 208, rcx);
}
}   // namespace f4m_1408b6da0

// @f4 0x1408b6da0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1408b6db0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_2(char* rcx)
{
    return CombatPathRequest_Build(rcx + 152, rcx);
}
}   // namespace f4m_1408b6db0

// @f4 0x1408b6db0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1408b6dc0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_3(char* rcx)
{
    return CombatPathRequest_Build(rcx + 120, rcx);
}
}   // namespace f4m_1408b6dc0

// @f4 0x1408b6dc0
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1408b6dd0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_4(char* rcx)
{
    return CombatPathRequest_Build(rcx + 64, rcx);
}
}   // namespace f4m_1408b6dd0

// @f4 0x1408b6dd0
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::CalculateCost   combattunnelpath.inl:85
namespace f4m_1408b6de0 {
struct HandleValueOwner {
    uint8_t unk00[0x18];
    float value;   // 18
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct HandleValueKey {
    uint8_t unk00[8];
    uint16_t index;   // 08
};

float CombatPathingSearchPolicyStandard_CalculateCost(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x18 value for the 0xFFFF index, else CombatPathingSearchPolicyStandard_CalculateCost.
float CombatPathingSearchPolicyTunnel_CalculateCost(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key)
{
    if (key->index == 0xFFFF) {
        return owner->value;
    }
    return CombatPathingSearchPolicyStandard_CalculateCost(owner, a, b, key);
}
}   // namespace f4m_1408b6de0

// @f4 0x1408b6df0
// BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6e00 {
// Reference-counted base: vtable, then the count.  src: modding community (CommonLibF4 NiRefObject)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		const uint32_t newRefCount = static_cast<uint32_t>(_InterlockedDecrement(&refCount));
		if (newRefCount == 0) {
			DeleteThis();
		}
	}

	long refCount;
};

// Smart pointer that releases its object.  src: modding community (CommonLibF4 NiPointer)
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// src: PC_PDB_2019 0x1408b6e00 (element type)
class CombatCoverSearchDebugData : public NiRefObject {
};

// Two values kept together.  src: PC_PDB_2019 0x1408b6e00 (element type)
template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b6e00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x1408b6e00
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
	if (this->data) {
		const uint32_t count = this->size;
		T* item = static_cast<T*>(this->data);
		for (uint32_t i = 0; i < count; ++i, ++item) {
			item->~T();
		}
		if (abFreeMemory) {
			this->Deallocate();
		}
		this->size = 0;
	}
}

template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_1408b6e00

// @f4 0x1408b6e70
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6e80 {
struct BSTTupleFloatCombatController;  // BSTTuple<float,CombatController*>

// BSTArray<BSTTuple<float,CombatController*>, BSTArrayHeapAllocator>
struct BSTTupleFloatCombatControllerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatCombatControllerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6e80

// @f4 0x1408b6ea0
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6eb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1408b6eb0

// @f4 0x1408b6ed0
// BSTArray<CombatCoverEdge,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6ee0 {
struct CombatCoverEdge;  // CombatCoverEdge

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6ee0

// @f4 0x1408b6f00
// BSTArray<CombatCoverEdgeLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6f10 {
struct CombatCoverEdgeLocation;  // CombatCoverEdgeLocation

// BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
struct CombatCoverEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6f10

// @f4 0x1408b6f30
// BSTArray<CombatCoverEdgeSegment,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6f40 {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeSegmentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408b6f40

// @f4 0x1408b6f60
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408b6f70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1408b6f70

// @f4 0x1408b6f90
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::Clear   bstarray.inl:1188
namespace f4m_1408b6fa0 {
// BSTArray_Clear_3: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1408b6fa0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
};

struct SmallArray_1408b6fa0 {
    void BSTArray_Clear_3(bool a_freeMemory);

    SmallArrayAllocator_1408b6fa0 allocator;  // 00
    BSTArrayBase              base;       // 148
};

void SmallArray_1408b6fa0::BSTArray_Clear_3(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1408b6fa0

// @f4 0x1408b6fd0
// BSPathingSolution::ClearCurrentPathingNodes   bspathingsolution.h:477
namespace f4m_1408b6fe0 {
void BSPathingNode_dtor(uint64_t);

void BSPathingSolution_ClearCurrentPathingNodes(int64_t argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x90);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0xa0) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0xa0);

      do {

        BSPathingNode_dtor((uint64_t)(value1));

        value1 = value1 + 0x48;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    *(uint32_t *)(argument1 + 0xa0) = 0;

  }

  return;

}
}   // namespace f4m_1408b6fe0

// @f4 0x1408b7030
// CombatCoverSearch::ClearSearchData   combatcoverutilities.h:397
namespace f4m_1408b7040 {
struct ArrayState
{
    void* elements;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void KeepStorageAndClear()
    {
        if (elements)
            count = 0;
    }
};

struct CacheEntry
{
    void* value;
    CacheEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(CacheEntry* entry, void* value);
void BSTScatterTableKernel_NoOpFunctor_2(CacheEntry* entry, void* value);

template <void (*ReleaseEntry)(CacheEntry*, void*)>
struct CacheTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    CacheEntry* chainEnd;
    void* allocationPolicy;
    CacheEntry* entries;

    void KeepStorageAndClear()
    {
        CacheEntry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    ReleaseEntry(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            capacity = 0;
        }


    }
};

struct CacheState
{
    uint8_t ownerState[0x88];
    ArrayState pending;
    ArrayState active;
    ArrayState completed;
    void* cacheOwner;
    CacheTable<BSTScatterTableKernel_NoOpFunctor> primary;
    void* secondaryOwner;
    CacheTable<BSTScatterTableKernel_NoOpFunctor_2> secondary;

    void CombatCoverSearch_ClearSearchData();
};

void CacheState::CombatCoverSearch_ClearSearchData()
{
    pending.KeepStorageAndClear();
    active.KeepStorageAndClear();
    completed.KeepStorageAndClear();
    primary.KeepStorageAndClear();
    primary.freeCount = primary.capacity;
    primary.freeSearchIndex = primary.capacity;
    secondary.KeepStorageAndClear();
    secondary.freeCount = secondary.capacity;
    secondary.freeSearchIndex = secondary.capacity;
}
}   // namespace f4m_1408b7040

// @f4 0x1408b7140
// CombatPathingSearchArea::Clone   combatpathingrequest.h:74
namespace f4m_1408b7150 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(void*, void*) throw();
void BSTArrayBase_ctor(void*) throw();
void BSTArray_CopyTo(void*, void*) throw();

static inline void* AllocHeap(size_t size) throw() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(size, 0, false);
}

class NiRefObject {
public:
    virtual ~NiRefObject() throw() {}
    long m_uiRefCount;

    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
};

struct CombatObjectData {
    uint32_t m_unk00;
    uint8_t m_pad04[0x144];
    uint8_t m_unk148[8];

    CombatObjectData() throw() : m_unk00(0x80000000) {
        BSTArrayBase_ctor(m_unk148);
    }
};

class CombatObject : public NiRefObject {
public:
    CombatObjectData m_data;
};

class CombatPathingSearchArea : public CombatObject {
public:
    static void* operator new(size_t size) throw() {
        return AllocHeap(size);
    }
    static void operator delete(void*) throw() {}
};

CombatPathingSearchArea* CombatPathingSearchArea_Clone(void* self) {
    CombatPathingSearchArea* area = new CombatPathingSearchArea();
    BSTArray_CopyTo((uint8_t*)self + 0x10, area ? &area->m_data : nullptr);
    return area;
}
}   // namespace f4m_1408b7150

// @f4 0x1408b7200
// CombatPathRequest<CombatPathingRequestCovered>::CloneRequest   combatpath.h:295
namespace f4m_1408b7210 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1408b7210(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest_FUN_1411ed6e0* other);

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
struct CombatCoveredPathParameters
{
    CombatCoveredPathParameters() : a(0), b(0) {}
    void* a;
    void* b;
};

class CombatPathingRequestCovered : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestCovered() : spCoverSearch(0), spPath(0), Parameters(), uiPathNode(0xffffffff) {}
    virtual ~CombatPathingRequestCovered();

    static void* operator new(size_t size) { return Allocate_1408b7210(size); }

    void* spCoverSearch;            // 0x168
    void* spPath;                   // 0x170
    CombatCoveredPathParameters Parameters; // 0x178
    uint32_t uiPathNode;            // 0x188
    char pad18c[4];
};

template <class T>
class SmartPointer_1408b7210
{
public:
    SmartPointer_1408b7210& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};


// src: PC_PDB_2019 0x1408b7210
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer_1408b7210<CombatPathingRequest_FUN_1411ed6e0> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CloneRequest();
}   // namespace f4m_1408b7210

// @f4 0x1408b72f0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1408b7300 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->md0);
}
}   // namespace f4m_1408b7300

// @f4 0x1408b7300
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1408b7310 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_2(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m98);
}
}   // namespace f4m_1408b7310

// @f4 0x1408b7310
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1408b7320 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_3(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m78);
}
}   // namespace f4m_1408b7320

// @f4 0x1408b7320
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1408b7330 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_4(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m40);
}
}   // namespace f4m_1408b7330

// @f4 0x1408b7330
// BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1408b7340 {
// src: reasoned name. One 0x10-byte item: its constructor clears the word at +0x8.
struct ClearedItem10 {
    ClearedItem10() : cleared(0) {}

    char unk00[0x8];
    void* cleared;  // 8
};

// src: reasoned name. The array's block of items.
struct ClearedItemArray10 {
    ClearedItem10* items;  // 00
};

// src: reasoned name (one instance of a construct-range template). Constructs count items in place from the index.
void BSTArray_ConstructDefaultItems(ClearedItemArray10* array, uint32_t index, uint32_t count)
{
    ClearedItem10* item = &array->items[index];
    if (count) {
        uint64_t left = count;
        do {
            new (item) ClearedItem10;
            ++item;
        } while (--left);
    }
}
}   // namespace f4m_1408b7340

// @f4 0x1408b7360
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1408b7370 {
void BSTArray_ConstructDefaultItems_2(uint8_t *self,uint32_t a1,uint32_t a2)
{
    struct { uint64_t v; } w_v1;
    int64_t v2;

    v2 = *(int64_t *)self + (uint64_t)a1 * 0x28;
    if (a2 != 0) {
        w_v1.v = (uint64_t)a2;
        do {
            if (v2 != 0) {
                *(uint64_t *)(v2 + 0x20) = 0;
            }
            v2 = v2 + 0x28;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}
}   // namespace f4m_1408b7370

// @f4 0x1408b7390
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1408b73a0 {
struct FUN_1408b73a0_Struct {
    uint32_t flags;
    uint32_t pad04;
    uint8_t* data;
};

extern "C" void BSTArray_ConstructDefaultItems_3(FUN_1408b73a0_Struct* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    uint8_t* elem = base + static_cast<uint64_t>(index) * 0xA0;
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                elem[2] = 0xFF;
            }
            elem += 0xA0;
        } while (--n);
    }
}
}   // namespace f4m_1408b73a0

// @f4 0x1408b73d0
// CombatMathUtilities::ShapeCollection::CopyTo   combatmathutilities.h:348
namespace f4m_1408b73e0 {
void BSTArray_CopyTo();

void CombatMathUtilities_ShapeCollection_CopyTo(void)
{
    BSTArray_CopyTo();
    return;
}
}   // namespace f4m_1408b73e0

// @f4 0x1408b73e0
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1408b73f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatCoverSearch;
class BSPathingSolution;
class CombatPathRequestCovered {
    CombatPathingRequest* spRequest;
    CombatCoverSearch* spCoverSearch;
    BSPathingSolution* spPath;
    struct CombatCoveredPathParameters {
        unsigned __int64 values[2];
    } Parameters;
public:
    CombatPathRequestCovered() : spRequest(nullptr), spCoverSearch(nullptr), spPath(nullptr), Parameters() {}
};
class CombatPathDestinationNone {};
template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone> CoveredPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1408b73f0
CombatObjectBase* BSTDerivedCreator<CoveredPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(CoveredPath), 0, false);
    return new (storage) CoveredPath;
}
}   // namespace f4m_1408b73f0

// @f4 0x1408b7570
// BSTDerivedCreator<CombatPathingRequestCovered,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1408b7580 {
extern uint8_t DAT_142d0ea48[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatPathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(400),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatPathingRequest_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_142d0ea48;
    destination1[0x2d] = 0;
    destination1[0x2e] = 0;
    destination1[0x2f] = 0;
    destination1[0x30] = 0;
    *(uint32_t *)(destination1 + 0x31) = 0xffffffff;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_1408b7580

// @f4 0x1408b7600
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::CreateNavmeshSearch   combatpathbuilder.inl:162
namespace f4m_1408b7610 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>
extern char DAT_142d0f4b8;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1408b7610
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1408b7610
{
    void* vtbl;
    Owner_FUN_1408b7610* owner;
};

struct Search_FUN_1408b7610
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_2(void* memory, PathBuilder_FUN_1408b7610* builder, Owner_FUN_1408b7610** owner);
Search_FUN_1408b7610* CombatNavmeshSearchT_ctor_4(void* memory, PathBuilder_FUN_1408b7610* builder, Owner_FUN_1408b7610** owner);

Search_FUN_1408b7610* CombatPathBuilderT_CreateNavmeshSearch(PathBuilder_FUN_1408b7610* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1f8, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_4(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1408b7610* search = (Search_FUN_1408b7610*)MemoryManager_Allocate(&DAT_1438cc980, 0x200, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_2(search, self, &self->owner);
                search->vtbl = &DAT_142d0f4b8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1408b7610

// @f4 0x1408b7710
// CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::CreateNavmeshSearch   combatpathbuilder.inl:162
namespace f4m_1408b7720 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>
extern char DAT_142d0f398;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1408b7720
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1408b7720
{
    void* vtbl;
    Owner_FUN_1408b7720* owner;
};

struct Search_FUN_1408b7720
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_3(void* memory, PathBuilder_FUN_1408b7720* builder, Owner_FUN_1408b7720** owner);
Search_FUN_1408b7720* CombatNavmeshSearchT_ctor_5(void* memory, PathBuilder_FUN_1408b7720* builder, Owner_FUN_1408b7720** owner);

Search_FUN_1408b7720* CombatPathBuilderT_CreateNavmeshSearch_2(PathBuilder_FUN_1408b7720* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x210, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_5(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1408b7720* search = (Search_FUN_1408b7720*)MemoryManager_Allocate(&DAT_1438cc980, 0x218, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_3(search, self, &self->owner);
                search->vtbl = &DAT_142d0f398;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1408b7720

// @f4 0x1408b8b00
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1408b8b10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CreateRequest(void*);

void CombatPathT_CreateRequest(Object* apArg1)
{
    CombatPathRequest_CreateRequest(&apArg1->md0);
}
}   // namespace f4m_1408b8b10

// @f4 0x1408b8b10
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1408b8b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CreateRequest(void*);

void CombatPathT_CreateRequest_2(Object* apArg1)
{
    CombatPathRequest_CreateRequest(&apArg1->m98);
}
}   // namespace f4m_1408b8b20

// @f4 0x1408b8b20
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1408b8b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CreateRequest(void*);

void CombatPathT_CreateRequest_3(Object* apArg1)
{
    CombatPathRequest_CreateRequest(&apArg1->m78);
}
}   // namespace f4m_1408b8b30

// @f4 0x1408b8b30
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1408b8b40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CreateRequest(void*);

void CombatPathT_CreateRequest_4(Object* apArg1)
{
    CombatPathRequest_CreateRequest(&apArg1->m40);
}
}   // namespace f4m_1408b8b40

// @f4 0x1408b8b40
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >::Deallocate   bstarray.h:847
namespace f4m_1408b8b50 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_1408b8b50

// @f4 0x1408b8b50
// BSTSmallArrayHeapAllocator<320>::Deallocate   bstsmallarray.inl:59
namespace f4m_1408b8b60 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_1408b8b60

// @f4 0x1408b8b60
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1408b8b70 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8b70

// @f4 0x1408b8b80
// BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1408b8b90 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_2(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_2(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8b90

// @f4 0x1408b8ba0
// BSTDerivedCreator<CombatPathingRequestCovered,BSPathingRequest>::Destroy   bstcreatefactory.h:111
namespace f4m_1408b8bb0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_3(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_3(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8bb0

// @f4 0x1408b8bc0
// BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1408b8bd0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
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

class CombatCoverSearchDebugData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1408b8bd0
void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_1408b8bd0

// @f4 0x1408b8c90
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8ca0 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1408b8ca0

// @f4 0x1408b8cc0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8cd0 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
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
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_2(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8cd0

// @f4 0x1408b8cf0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8d00 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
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
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_3(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d00

// @f4 0x1408b8d20
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8d30 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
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
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_4(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d30

// @f4 0x1408b8d50
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8d60 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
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
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_5(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d60

// @f4 0x1408b8da0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1408b8db0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce38;
extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce78;
extern uint32_t DAT_145a5ce7c;

uint32_t CombatSharedPathT_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_2()
{
    if ((DAT_145a5ce7c & 1) == 0) {
        DAT_145a5ce7c |= 1;
        if ((DAT_145a5ce3c & 1) == 0) {
            DAT_145a5ce3c |= 1;
            DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
        }
        uint32_t value = DAT_145a5ce38;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145a5ce78 = CombatSharedPathT_GetClassType() ^ value2 ^ value;
    }
    return DAT_145a5ce78;
}
}   // namespace f4m_1408b8db0

// @f4 0x1408b8e50
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1408b8e60 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce38;
extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce88;
extern uint32_t DAT_145a5ce8c;

uint32_t CombatSharedPathT_GetClassType_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_3()
{
    if ((DAT_145a5ce8c & 1) == 0) {
        DAT_145a5ce8c |= 1;
        if ((DAT_145a5ce3c & 1) == 0) {
            DAT_145a5ce3c |= 1;
            DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
        }
        uint32_t value = DAT_145a5ce38;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145a5ce88 = CombatSharedPathT_GetClassType_2() ^ value2 ^ value;
    }
    return DAT_145a5ce88;
}
}   // namespace f4m_1408b8e60

// @f4 0x1408b8f00
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1408b8f10 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145a5ce3c;
extern unsigned int DAT_145a5ce38;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145a5ce84;
extern unsigned int DAT_145a5ce80;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    return DAT_145a5ce38;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_4()
{
    if ((DAT_145a5ce84 & 1) == 0) {
        DAT_145a5ce84 |= 1;
        DAT_145a5ce80 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145a5ce80;
}
}   // namespace f4m_1408b8f10

// @f4 0x1408b8fe0
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1408b8ff0 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145a5ce3c;
extern unsigned int DAT_145a5ce38;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145a5ce74;
extern unsigned int DAT_145a5ce70;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return DAT_145a594f0;
}

inline unsigned int SecondKey()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    return DAT_145a5ce38;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType()
{
    if ((DAT_145a5ce74 & 1) == 0) {
        DAT_145a5ce74 |= 1;
        DAT_145a5ce70 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145a5ce70;
}
}   // namespace f4m_1408b8ff0

// @f4 0x1408b90c0
// CombatCoveredPathDebugData::GetClassType   combatcoveredpath.h:220
namespace f4m_1408b90d0 {
extern uint32_t DAT_145a5ce4c;
extern const char DAT_142d0eb70[];
extern uint32_t DAT_145a5ce48;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoveredPathDebugData_GetClassType()
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = CombatObjectBase_GenerateClassType(DAT_142d0eb70);
    }
    return DAT_145a5ce48;
}
}   // namespace f4m_1408b90d0

// @f4 0x1408b9100
// CombatPathDestinationNone::GetClassType   combatpath.h:520
namespace f4m_1408b9110 {
extern uint32_t DAT_145a5ce34;
extern const char DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce30;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathDestinationNone_GetClassType()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = CombatObjectBase_GenerateClassType(DAT_142d0e8d8);
    }
    return DAT_145a5ce30;
}
}   // namespace f4m_1408b9110

// @f4 0x1408b9140
// CombatPathRequestCovered::GetClassType   combatcoveredpath.h:136
namespace f4m_1408b9150 {
// Hashes an engine name string to its 32-bit identifier.
int CombatObjectBase_GenerateClassType(const char* name);

extern int DAT_145a5ce3c; // one-time guard for the cached identifier
extern int DAT_145a5ce38; // cached identifier of the "CoveredPath" name

// src: unknown name; caches the identifier of the "CoveredPath" name
int CombatPathRequestCovered_GetClassType()
{
    if (!(DAT_145a5ce3c & 1)) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408b9150

// @f4 0x1408b9180
// CombatPathingGoalPolicyCovered::GetClassType   combatcoveredpath.cpp:852
namespace f4m_1408b9190 {
extern int DAT_145a5ce64;
extern int DAT_145a5ce60;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int CombatPathingGoalPolicyCovered_GetClassType()
{
    if ((DAT_145a5ce64 & 1) == 0)
    {
        DAT_145a5ce64 = DAT_145a5ce64 | 1;
        int result = 0;
        BSCRC32_GenerateCRC(&result, "CombatPathingGoalPolicyCovered", 0, 0);
        DAT_145a5ce60 = result;
    }
    return DAT_145a5ce60;
}
}   // namespace f4m_1408b9190

// @f4 0x1408b91d0
// CombatPathingGoalPolicyLocation::GetClassType   combatpathingpolicy.h:73
namespace f4m_1408b91e0 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce54;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce50;  // the cached type id

// src: STRING "CombatPathingGoalPolicyLocation" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathingGoalPolicyLocation_GetClassType()
{
    uint32_t id;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingGoalPolicyLocation", 0, 0);
        DAT_145a5ce50 = id;
    }
    return DAT_145a5ce50;
}
}   // namespace f4m_1408b91e0

// @f4 0x1408b9220
// CombatPathingRequestCovered::GetClassType   combatcoveredpath.h:172
namespace f4m_1408b9230 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce44;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce40;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathingRequestCovered_GetClassType()
{
    uint32_t id;
    if (!(DAT_145a5ce44 & 1)) {
        DAT_145a5ce44 |= 1;
        id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = id;
    }
    return DAT_145a5ce40;
}
}   // namespace f4m_1408b9230

// @f4 0x1408b9270
// CombatPathingSearchPolicyCovered::GetClassType   combatcoveredpath.cpp:867
namespace f4m_1408b9280 {
void BSCRC32_GenerateCRC(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);

extern uint32_t DAT_145a5ce6c;
extern uint32_t DAT_145a5ce68;

// CRC of a type name.
inline uint32_t NameCRC(const char* name)
{
    uint32_t crc = 0;
    BSCRC32_GenerateCRC(&crc, name, 0, 0);
    return crc;
}

// Type ID of CombatPathingSearchPolicyCovered, computed on first use.
uint32_t CombatPathingSearchPolicyCovered_GetClassType()
{
    if (!(DAT_145a5ce6c & 1))
    {
        DAT_145a5ce6c |= 1;
        DAT_145a5ce68 = NameCRC("CombatPathingSearchPolicyCovered");
    }
    return DAT_145a5ce68;
}
}   // namespace f4m_1408b9280

// @f4 0x1408b92c0
// CombatPathingSearchPolicyStandard::GetClassType   combatpathingpolicy.h:126
namespace f4m_1408b92d0 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce5c;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce58;  // the cached type id

// src: STRING "CombatPathingSearchPolicyStandard" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathingSearchPolicyStandard_GetClassType()
{
    uint32_t id;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = id;
    }
    return DAT_145a5ce58;
}
}   // namespace f4m_1408b92d0

// @f4 0x1408b93a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1408b93b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ed88[];
extern uint32_t DAT_145a5ce64;
extern uint32_t DAT_145a5ce60;
}

void* CombatNavmeshSearchT_GetGoalPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ed88, 0, 0);
        val = tmp;
        DAT_145a5ce60 = val;
    } else {
        val = DAT_145a5ce60;
    }
    if (val == id && obj) {
        return obj + 0x1d0;
    }
    return nullptr;
}
}   // namespace f4m_1408b93b0

// @f4 0x1408b9420
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1408b9430 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ed88[];
extern uint32_t DAT_145a5ce64;
extern uint32_t DAT_145a5ce60;
}

void* CombatNavmeshSearchT_GetGoalPolicy_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ed88, 0, 0);
        val = tmp;
        DAT_145a5ce60 = val;
    } else {
        val = DAT_145a5ce60;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1408b9430

// @f4 0x1408b94a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1408b94b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ed88[];
extern uint32_t DAT_145a5ce64;
extern uint32_t DAT_145a5ce60;
}

void* CombatNavmeshSearchT_GetGoalPolicy_3(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ed88, 0, 0);
        val = tmp;
        DAT_145a5ce60 = val;
    } else {
        val = DAT_145a5ce60;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1408b94b0

// @f4 0x1408b9520
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1408b9530 {
struct CombatPathingGoalPolicyLocation;

extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;

void BSCRC32_GenerateCRC(uint32_t* hash, const char* name, uint32_t caseMode, uint32_t seed);

inline uint32_t LocationPolicyId()
{
    if (!(DAT_145a5ce54 & 1))
    {
        DAT_145a5ce54 |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC(&hash, "CombatPathingGoalPolicyLocation", 0, 0);
        DAT_145a5ce50 = hash;
        return hash;
    }
    return DAT_145a5ce50;
}

struct CombatNavmeshSearch
{
    CombatPathingGoalPolicyLocation* LocationPolicy()
    {
        const size_t locationPolicyOffset = 0x1d0;
        return reinterpret_cast<CombatPathingGoalPolicyLocation*>(
            reinterpret_cast<uint8_t*>(this) + locationPolicyOffset);
    }


};

CombatPathingGoalPolicyLocation* CombatNavmeshSearchT_GetGoalPolicy_4(CombatNavmeshSearch* search, uint32_t policyId)
{
    if (LocationPolicyId() == policyId && search)
        return search->LocationPolicy();
    return 0;
}
}   // namespace f4m_1408b9530

// @f4 0x1408b95a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1408b95b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0eb90[];
extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
}

void* CombatNavmeshSearchT_GetGoalPolicy_5(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0eb90, 0, 0);
        val = tmp;
        DAT_145a5ce50 = val;
    } else {
        val = DAT_145a5ce50;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1408b95b0

// @f4 0x1408bb880
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1408bb890 {
void CombatPathT_GetClassType_2();

void CombatPathT_GetObjectType(void)
{
    CombatPathT_GetClassType_2();
    return;
}
}   // namespace f4m_1408bb890

// @f4 0x1408bb890
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1408bb8a0 {
void CombatPathT_GetClassType_3();

void CombatPathT_GetObjectType_2(void)
{
    CombatPathT_GetClassType_3();
    return;
}
}   // namespace f4m_1408bb8a0

// @f4 0x1408bb8a0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1408bb8b0 {
void CombatPathT_GetClassType_4();

void CombatPathT_GetObjectType_3(void)
{
    CombatPathT_GetClassType_4();
    return;
}
}   // namespace f4m_1408bb8b0

// @f4 0x1408bb8b0
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1408bb8c0 {
void CombatPathT_GetClassType();

void CombatPathT_GetObjectType_4(void)
{
    CombatPathT_GetClassType();
    return;
}
}   // namespace f4m_1408bb8c0

// @f4 0x1408bb8c0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1408bb8d0 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* CombatPathT_GetPathDestination(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 0xf8;
    }
    return nullptr;
}
}   // namespace f4m_1408bb8d0

// @f4 0x1408bb930
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1408bb940 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* CombatPathT_GetPathDestination_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 192;
    }
    return nullptr;
}
}   // namespace f4m_1408bb940

// @f4 0x1408bb9a0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1408bb9b0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0xa0];
    uint8_t unknown0a0;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_3(Actor* object, uint32_t typeId)
{
    uint32_t flags = DAT_145a5ce34;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        DAT_145a5ce34 = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a5ce30;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0a0;
    return NULL;
}
}   // namespace f4m_1408bb9b0

// @f4 0x1408bba10
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1408bba20 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* CombatPathT_GetPathDestination_4(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 104;
    }
    return nullptr;
}
}   // namespace f4m_1408bba20

// @f4 0x1408bba80
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1408bba90 {
extern int DAT_145a5ce3c;
extern int DAT_145a5ce38;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathRequest(void* a1, int a2)
{
    int& flag = DAT_145a5ce3c;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CoveredPath");
        DAT_145a5ce38 = result;
    }
    if (DAT_145a5ce38 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_1408bba90

// @f4 0x1408bbaf0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1408bbb00 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct CoveredPathData
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce38;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

void* CombatPathT_GetPathRequest_2(CoveredPathData* object, uint32_t pathId)
{
    uint32_t flags = DAT_145a5ce3c;
    if ((flags & 1) == 0)
    {
        DAT_145a5ce3c = flags | 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    if (DAT_145a5ce38 == pathId && object != NULL)
        return &object->unknown098;
    return NULL;
}
}   // namespace f4m_1408bbb00

// @f4 0x1408bbb60
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1408bbb70 {
// The path part of the combat path object.
struct CombatPathData
{
    uint8_t pathData[0x78];
};

// The covered-path part (CombatCoveredPath), the second base at 0x78.
struct CoveredPathPart
{
    uint64_t coveredData;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone, ...>
class CoveredCombatPath : public CombatPathData, public CoveredPathPart
{
public:
    CoveredPathPart* CombatPathT_GetPathRequest_3(uint32_t type);
};

extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce38;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// Returns the covered-path part when asked for that type, otherwise null.
CoveredPathPart* CoveredCombatPath::CombatPathT_GetPathRequest_3(uint32_t type)
{
    if (!(DAT_145a5ce3c & 1))
    {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    if (DAT_145a5ce38 == type)
        return this;
    return 0;
}
}   // namespace f4m_1408bbb70

// @f4 0x1408bbbd0
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1408bbbe0 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d0ea28[];
extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce38;
}

void* CombatPathT_GetPathRequest_4(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce3c & 1)) {
        DAT_145a5ce3c |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d0ea28);
        DAT_145a5ce38 = val;
    } else {
        val = DAT_145a5ce38;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_1408bbbe0

// @f4 0x1408bbc40
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1408bbc50 {
void CombatSharedPathT_GetClassType();

void CombatPathT_GetPathType(void)
{
    CombatSharedPathT_GetClassType();
    return;
}
}   // namespace f4m_1408bbc50

// @f4 0x1408bbc50
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1408bbc60 {
void CombatSharedPathT_GetClassType_2();

void CombatPathT_GetPathType_2(void)
{
    CombatSharedPathT_GetClassType_2();
    return;
}
}   // namespace f4m_1408bbc60

// @f4 0x1408bbc60
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1408bbc70 {
extern uint32_t DAT_145a59528;
extern const char DAT_142d09110[];
extern uint32_t DAT_145a59524;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetPathType_3()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = CombatObjectBase_GenerateClassType(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1408bbc70

// @f4 0x1408bbca0
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1408bbcb0 {
extern uint32_t DAT_145a594f4;
extern const char DAT_142d08f48[];
extern uint32_t DAT_145a594f0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetPathType_4()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = CombatObjectBase_GenerateClassType(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1408bbcb0

// @f4 0x1408bbcf0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1408bbd00 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd00

// @f4 0x1408bbd00
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1408bbd10 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_2(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd10

// @f4 0x1408bbd10
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1408bbd20 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_3(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd20

// @f4 0x1408bbd20
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1408bbd30 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_4(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd30

// @f4 0x1408bbd30
// CombatPathRequest<CombatPathingRequestCovered>::GetRequest   combatpath.h:293
namespace f4m_1408bbd40 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathRequest_GetRequest(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd40

// @f4 0x1408bbd40
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1408bbd50 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd50

// @f4 0x1408bbd50
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1408bbd60 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_2(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd60

// @f4 0x1408bbd60
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1408bbd70 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_3(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd70

// @f4 0x1408bbd70
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1408bbd80 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_4(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd80

// @f4 0x1408bbd80
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1408bbd90 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbd90

// @f4 0x1408bbdc0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1408bbdd0 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_2()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbdd0

// @f4 0x1408bbe00
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1408bbe10 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_3()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbe10

// @f4 0x1408bbe40
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1408bbe50 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_4()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = CombatObjectBase_GenerateClassType(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbe50

// @f4 0x1408bbe80
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1408bbe90 {
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

void BSCRC32_GenerateCRC(uint32_t* result, const char* name, uint32_t flags, uint32_t options);

// The policy stored inside the search object, at offset 0x1e0.
struct CombatPathingSearchPolicyStandard {
};

struct CombatNavmeshSearch {
    char prefix[0x1e0];
    CombatPathingSearchPolicyStandard searchPolicy;
};

// Returns the search policy sub-object when asked for the type id registered under its name, otherwise null.
void* CombatNavmeshSearchT_GetSearchPolicy(CombatNavmeshSearch* search, uint32_t typeId)
{
    uint32_t cachedId;
    if ((DAT_145a5ce5c & 1) == 0) {
        DAT_145a5ce5c |= 1;
        uint32_t resolved = 0;
        BSCRC32_GenerateCRC(&resolved, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = resolved;
        cachedId = resolved;
    } else {
        cachedId = DAT_145a5ce58;
    }
    if (cachedId == typeId && search != nullptr) {
        return &search->searchPolicy;
    }
    return nullptr;
}
}   // namespace f4m_1408bbe90

// @f4 0x1408bbf00
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1408bbf10 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x1e0];
    uint8_t unknown1e0;
};

extern int DAT_145a5ce6c;
extern int DAT_145a5ce68;

void BSCRC32_GenerateCRC(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_2(SearchPolicyObject* object, int searchPolicy)
{
    int flags = DAT_145a5ce6c;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a5ce6c |= 1;
        BSCRC32_GenerateCRC(&policyIndex, "CombatPathingSearchPolicyCovered", 0, 0);
        DAT_145a5ce68 = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5ce68;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1e0;
    return NULL;
}
}   // namespace f4m_1408bbf10

// @f4 0x1408bbf80
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1408bbf90 {
struct CombatPathingSearchPolicyStandard; // src: PDB 1.10.155

extern unsigned int DAT_145a5ce58;
extern unsigned int DAT_145a5ce5c;
extern const char DAT_142d0ebb0[];

void __fastcall BSCRC32_GenerateCRC( // BSCRC32::GenerateCRC // src: PDB 1.10.155
    unsigned int *puicResult,
    const char *pszString,
    unsigned int uiFlags,
    unsigned int uiSeed);

CombatPathingSearchPolicyStandard * CombatNavmeshSearchT_GetSearchPolicy_3( // CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::GetSearchPolicy // src: PDB 1.10.155
    void *thisPtr,
    unsigned int auiType)
{
    unsigned int uicClassType;

    if ((DAT_145a5ce5c & 1) == 0)
    {
        unsigned int auiTypea = 0;
        DAT_145a5ce5c |= 1u;
        BSCRC32_GenerateCRC(&auiTypea, DAT_142d0ebb0, 0, 0);
        uicClassType = auiTypea;
        DAT_145a5ce58 = auiTypea;
    }
    else
    {
        uicClassType = DAT_145a5ce58;
    }
    if (uicClassType == auiType && thisPtr != nullptr)
        return (CombatPathingSearchPolicyStandard *)((char *)thisPtr + 0x1e0);
    else
        return nullptr;
}
}   // namespace f4m_1408bbf90

// @f4 0x1408bc000
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1408bc010 {
extern int DAT_145a5ce5c;
extern int DAT_145a5ce58;
extern "C" void BSCRC32_GenerateCRC(int* out, const char* name, int a, int b);

// CombatNavmeshSearchT_GetSearchPolicy_4: virtual function slot 9.
// Lazily resolves the runtime type id for CombatPathingSearchPolicyStandard and
// returns the embedded policy subobject when the requested id matches.
void* CombatNavmeshSearchT_GetSearchPolicy_4(void* self, int typeId)
{
    int flags = DAT_145a5ce5c;
    int id;
    if ((flags & 1) == 0)
    {
        DAT_145a5ce5c = flags | 1;
        int local = 0;
        BSCRC32_GenerateCRC(&local, "CombatPathingSearchPolicyStandard", 0, 0);
        id = local;
        DAT_145a5ce58 = id;
    }
    else
    {
        id = DAT_145a5ce58;
    }
    if (id == typeId && self)
    {
        return (char*)self + 0x1f8;
    }
    return nullptr;
}
}   // namespace f4m_1408bc010

// @f4 0x1408bc080
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1408bc090 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy_5(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace f4m_1408bc090

// @f4 0x1408bc110
// BSTArray<BSTTuple<NiPoint3,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1408bc120 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_1408bc120

// @f4 0x1408bc150
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1408bc160 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace f4m_1408bc160

// @f4 0x1408bc3f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1408bc400 {
namespace ig_1408bc400 {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace ig_1408bc400

extern "C" void CombatNavmeshSearch_AddWaypoint(ig_1408bc400::Search* self, ig_1408bc400::Node* node);
extern "C" void AStarSearch_BuildPathStart(ig_1408bc400::Search* self);

extern "C" bool CombatNavmeshSearchT_IsGoalNode(ig_1408bc400::Search* self, ig_1408bc400::Node* node) {
    uint32_t res = static_cast<uint8_t>((node->navmesh == self->goalNavmesh && node->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart(self);
    } else if (res == 2) {
        self->bestGoal = node;
    }
    return res == 1;
}
}   // namespace f4m_1408bc400

// @f4 0x1408bc460
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1408bc470 {
namespace ig_1408bc470 {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace ig_1408bc470

extern "C" void CombatNavmeshSearch_AddWaypoint(ig_1408bc470::Search* self, ig_1408bc470::Node* node);
extern "C" void AStarSearch_BuildPathStart(ig_1408bc470::Search* self);

extern "C" bool CombatNavmeshSearchT_IsGoalNode_2(ig_1408bc470::Search* self, ig_1408bc470::Node* node) {
    uint32_t res = static_cast<uint8_t>((node->navmesh == self->goalNavmesh && node->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart(self);
    } else if (res == 2) {
        self->bestGoal = node;
    }
    return res == 1;
}
}   // namespace f4m_1408bc470

// @f4 0x1408bc570
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1408bc580 {
class BGSLoadGameBuffer;

// Reference-counted node object (count at +8, deleted through its virtual destructor).
class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
};

// Pathing request shared through an intrusive count at +0.
struct BSPathingRequest {
    long refCount;
    void BSPathingSolution_dtor();
};

class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Read stream over a load-game buffer.
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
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
    virtual void ReadRequest(BSPathingRequest*& request);
};

struct PathingStreamLoadGame {
    const void* const* vtable;
    BGSLoadGameBuffer* buffer;
};
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* stream, BGSLoadGameBuffer* buffer);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* stream);

struct CombatPathRef {
    NiRefObject* object;
    void Set(NiRefObject* incoming)
    {
        object = incoming;
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    void Release()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct CombatSharedPath {
    void CombatPathRequestCovered_LoadGame(BGSLoadGameBuffer* buffer);
};

class CombatPathManager {
public:
    void CombatPathManager_SetPath(class CombatCoveredPathT* path, const CombatPathRef& owner, BSPathingRequest*& request);
    void CombatPathManager_QueueRequest(class CombatCoveredPathT* path, const CombatPathRef& owner);
};
extern CombatPathManager* DAT_145a5c770;

class CombatCoveredPathT {
public:
    virtual ~CombatCoveredPathT();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void CombatPathT_LoadGame(BGSLoadGameBuffer* buffer);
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
    virtual NiRefObject* GetOwner();

    void CombatSharedPathT_LoadGame(BGSLoadGameBuffer* buffer);

    uint8_t unk08[0xb0];
    int32_t state;
    uint8_t unkBC[0x14];
    CombatSharedPath sharedPath;
};

void CombatCoveredPathT::CombatPathT_LoadGame(BGSLoadGameBuffer* buffer)
{
    CombatSharedPathT_LoadGame(buffer);
    sharedPath.CombatPathRequestCovered_LoadGame(buffer);
    if (state == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, buffer);
        BSPathingRequest* request = 0;
        reinterpret_cast<BSPathingStreamRead*>(&stream)->ReadRequest(request);
        CombatPathRef owner;
        owner.Set(GetOwner());
        DAT_145a5c770->CombatPathManager_SetPath(this, owner, request);
        owner.Release();
        BSPathingRequest* current = request;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->BSPathingSolution_dtor();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, current, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (state == 7) {
        CombatPathRef owner;
        owner.Set(GetOwner());
        DAT_145a5c770->CombatPathManager_QueueRequest(this, owner);
        owner.Release();
    }
}
}   // namespace f4m_1408bc580

// @f4 0x1408bc6d0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1408bc6e0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_2(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_LoadGame_2(CombatPathT* self, void* arg);
void CombatPathRequestCovered_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_2(void* arg) {
    CombatSharedPathT_LoadGame_2(this, arg);
    CombatPathRequestCovered_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1408bc6e0

// @f4 0x1408bc830
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1408bc840 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_3(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestCovered_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_3(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestCovered_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1408bc840

// @f4 0x1408bc990
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1408bc9a0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_4(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestCovered_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_4(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestCovered_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1408bc9a0

// @f4 0x1408bcb00
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1408bcb10 {
// A BSTArray of 0x18-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray18 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_MoveItems(HeapArray18* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, 0x18);
}
}   // namespace f4m_1408bcb10

// @f4 0x1408bcb30
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1408bcb40 {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x28-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_MoveItems_2(HeapArray28* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, 0x28);
}
}   // namespace f4m_1408bcb40

// @f4 0x1408bcdb0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::QSearchPolicy   combatpathbuilder.h:367
namespace f4m_1408bcdc0 {
extern "C" void* CombatNavmeshSearchT_QSearchPolicy(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace f4m_1408bcdc0

// @f4 0x1408bcdc0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::QSearchPolicy   combatpathbuilder.h:367
namespace f4m_1408bcdd0 {
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_2(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace f4m_1408bcdd0

// @f4 0x1408bcdd0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::QSearchPolicy   combatpathbuilder.h:367
namespace f4m_1408bcde0 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_3(Obj* self) { return self ? (Obj*)((char*)self + 0x1f8) : 0; }
}   // namespace f4m_1408bcde0

// @f4 0x1408bcde0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::QSearchPolicy   combatpathbuilder.h:367
namespace f4m_1408bcdf0 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_4(Obj* self) { return self ? (Obj*)((char*)self + 0x1f8) : 0; }
}   // namespace f4m_1408bcdf0

// @f4 0x1408bcdf0
// CombatSuppressiveFireBehavior::QSelfSuppression   combattacticalutilities.h:58
namespace f4m_1408bce00 {
// An object with two 32-bit values at +0x1C and +0x20.
struct Counter_1408bce00
{
	void* unk00;           // 00
	void* unk08;           // 08
	void* unk10;           // 10
	int unk18;             // 18
	unsigned int m_used;   // 1C
	unsigned int m_total;  // 20

	bool CombatSuppressiveFireBehavior_QSelfSuppression() const;
};

// True when the two values are equal.
bool Counter_1408bce00::CombatSuppressiveFireBehavior_QSelfSuppression() const
{
	return m_used == m_total;
}
}   // namespace f4m_1408bce00

// @f4 0x1408bce00
// CombatCoveredPathParameters::QStopDistance   combatcoveredpath.h:110
namespace f4m_1408bce10 {
// src: reasoned name. An object with a float field at +0x4.
struct FieldHolder_f32_4 {
    char unk00[0x4];
    float field;  // 4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatCoveredPathParameters_QStopDistance(const FieldHolder_f32_4* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bce10

// @f4 0x1408bce10
// CombatState::QTargetUnknown   combatstate.h:105
namespace f4m_1408bce20 {
// src: reasoned name. The fields this function touches.
struct Record_1408bce20 {
    char unk0[0x21];
    bool enabled;  // 21
    char unk22[0x1];
    bool blocked;  // 23
};

// src: reasoned name. Whether the record is enabled and not blocked.
bool CombatState_QTargetUnknown(const Record_1408bce20* record)
{
    if (record->enabled && !record->blocked) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408bce20

// @f4 0x1408bce30
// CombatCoverLocation::QThreatLocation   combatcoverutilities.h:498
namespace f4m_1408bce40 {
// src: reasoned name. An owner with an embedded member at +0x98.
struct MemberOwner98 {
    char unk00[0x98];
    char member[1];  // 98
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatCoverLocation_QThreatLocation(MemberOwner98* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce40

// @f4 0x1408bce40
// CombatCoverSearchData::QThreatLocation   combatcoverutilities.h:272
namespace f4m_1408bce50 {
// src: reasoned name. An owner with an embedded member at +0x3c.
struct MemberOwner3c {
    char unk00[0x3c];
    char member[1];  // 3c
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatCoverSearchData_QThreatLocation(MemberOwner3c* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce50

// @f4 0x1408bce50
// CombatSuppressiveFireBehavior::QThreatLocation   combattacticalutilities.h:53
namespace f4m_1408bce60 {
// src: reasoned name. An owner with an embedded member at +0x10.
struct MemberOwner10 {
    char unk00[0x10];
    char member[1];  // 10
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatSuppressiveFireBehavior_QThreatLocation(MemberOwner10* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce60

// @f4 0x1408bce60
// CombatSuppressiveFireRequest::QThreatLocation   combattacticalutilities.h:86
namespace f4m_1408bce70 {
// src: reasoned name. An owner with an embedded member at +0x2c.
struct MemberOwner2c {
    char unk00[0x2c];
    char member[1];  // 2c
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatSuppressiveFireRequest_QThreatLocation(MemberOwner2c* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce70

// @f4 0x1408bce70
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::QTunneled   combattunnelpath.h:40
namespace f4m_1408bce80 {
// src: reasoned name. An object with a uint8_t field at +0x1c.
struct FieldHolder_u8_1c {
    char unk00[0x1c];
    uint8_t field;  // 1c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t CombatPathingSearchPolicyTunnel_QTunneled(const FieldHolder_u8_1c* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bce80

// @f4 0x1408bce80
// CombatSuppressiveFireBehavior::QValid   combattacticalutilities.h:49
namespace f4m_1408bce90 {
// src: reasoned name. A buffer: its room at +8 and two counts at +0x1c and +0x20.
struct CountedBuffer {
    char unk00[8];
    uint32_t room;    // 08
    char unk0C[0x10];
    uint32_t first;   // 1C
    uint32_t second;  // 20
};

// src: reasoned name. Whether there is something and room for one item (two when the counts differ).
bool CombatSuppressiveFireBehavior_QValid(CountedBuffer* buffer)
{
    if (buffer->first) {
        uint32_t needed = (buffer->first != buffer->second) + 1;
        if (buffer->room >= needed) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1408bce90

// @f4 0x1408bcea0
// CombatPathRequest<CombatPathingRequestCovered>::Queue   combatpath.inl:112
namespace f4m_1408bceb0 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1408bceb0

// @f4 0x1408bcef0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1408bcf00 {
// A reference-counted handle: the count lives at +8 and the first vtable slot
// destroys the handle (with a dispose flag) when the count reaches zero.
// src: reasoned name (count at +8, first vtable slot call).
class OwnedHandle {
public:
    virtual void Destroy(int dispose);
    volatile long refCount;      // +0x08
};

// The combat path keeps the held handle at +0xd0.  src: reasoned name.
struct CombatPath {
    unsigned char pad[0xd0];
    OwnedHandle* handle;         // +0xd0
};

extern "C" void* DAT_145a5c770;
extern "C" bool CombatPathManager_QueuePath(void* manager, CombatPath* path, OwnedHandle** handle);
extern "C" long _InterlockedIncrement(long volatile* value);
extern "C" long _InterlockedDecrement(long volatile* value);

// Keeps the held handle alive across the helper call, then balances the
// reference taken above.  CombatPathT_QueueRequest is virtual slot 26 of CombatPathT
// (src: RTTI owner); the slot's own name is unknown.
bool CombatPathT_QueueRequest(CombatPath* path)
{
    OwnedHandle* handle = path->handle;
    if (handle)
        _InterlockedIncrement(&handle->refCount);

    bool result = CombatPathManager_QueuePath(DAT_145a5c770, path, &handle);

    OwnedHandle* held = handle;
    if (held)
    {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }
    return result;
}
}   // namespace f4m_1408bcf00

// @f4 0x1408bcf50
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1408bcf60 {
class RefObj_1408bcf60
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct PathHolder_1408bcf60
{
    RefObj_1408bcf60* object;
};

class Manager_1408bcf60;
extern Manager_1408bcf60* DAT_145a5c770;

bool CombatPathManager_QueuePath(Manager_1408bcf60* mgr, void* path, PathHolder_1408bcf60* holder);

class Path_1408bcf60
{
public:
    virtual void v0();
    bool CombatPathT_QueueRequest_2();

    char pad08[0x98 - 0x8];
    RefObj_1408bcf60* request;      // 0x98
};

bool Path_1408bcf60::CombatPathT_QueueRequest_2()
{
    PathHolder_1408bcf60 holder;
    holder.object = request;
    if (holder.object)
        _InterlockedIncrement(&holder.object->refCount);
    bool result = CombatPathManager_QueuePath(DAT_145a5c770, this, &holder);
    RefObj_1408bcf60* p = holder.object;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace f4m_1408bcf60

// @f4 0x1408bcfb0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1408bcfc0 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1408bcfc0

// @f4 0x1408bd010
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1408bd020 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1408bd020

// @f4 0x1408bd070
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >::Reallocate   bstarray.h:844
namespace f4m_1408bd080 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x140-byte elements.
void BSTArrayAllocatorFunctor_Reallocate(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x140);
}
}   // namespace f4m_1408bd080

// @f4 0x1408bd0a0
// BSTSmallArrayHeapAllocator<320>::Reallocate   bstsmallarray.inl:50
namespace f4m_1408bd0b0 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x140-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x140);
}
}   // namespace f4m_1408bd0b0

// @f4 0x1408bd1c0
// CombatPathRequest<CombatPathingRequestCovered>::SaveGame   combatpath.inl:175
namespace f4m_1408bd1d0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace f4m_1408bd1d0

// @f4 0x1408bd220
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1408bd230 {
struct HandlerObject;

struct HandlerTable {
    void* slots[13];
    void (*slot_68)(HandlerObject* handler, void* argument);
};

struct HandlerObject {
    HandlerTable* table;
    void* field_08;
};

struct Counted {
    long refCount;
};

struct Object {
    uint8_t field_00[0xb8];
    int field_b8;
    uint8_t field_bc[0x14];
    uint8_t field_d0[8];
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a5c770;

extern void CombatSharedPathT_SaveGame(Object* object, void* argument);
extern void CombatPathRequestCovered_SaveGame(void* member, void* argument);
extern void PathingStreamSaveGame_ctor(HandlerObject* handler, void* argument);
extern void PathingStreamSaveGame_dtor(HandlerObject* handler);
extern void CombatPathManager_GetPath(void* context, Object* object, Counted** result);
extern void MemoryManager_Deallocate(void* heap, void* memory, int flags);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void BSPathingSolution_dtor(Counted* counted);

// Runs a handler against the object, then releases the shared result.
void CombatPathT_SaveGame(Object* object, void* argument)
{
    CombatSharedPathT_SaveGame(object, argument);
    CombatPathRequestCovered_SaveGame(object->field_d0, argument);
    if (object->field_b8 == 8) {
        HandlerObject handler;
        PathingStreamSaveGame_ctor(&handler, argument);
        Counted* counted = 0;
        CombatPathManager_GetPath(DAT_145a5c770, object, &counted);
        handler.table->slot_68(&handler, &counted);
        Counted* result = counted;
        if (result != 0) {
            if (_InterlockedDecrement(&result->refCount) == 0) {
                BSPathingSolution_dtor(result);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, result, 0);
            }
        }
        PathingStreamSaveGame_dtor(&handler);
    }
}
}   // namespace f4m_1408bd230

// @f4 0x1408bd3c0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1408bd3d0 {
extern "C" {
void CombatCoveredPath_SaveGame(void* self, void* arg);
void CombatPathRequestCovered_SaveGame(void* member, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame_2(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestCovered_SaveGame(self + 0x78, arg);
    if (*reinterpret_cast<uint32_t*>(self + 0x40) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_1408bd3d0

// @f4 0x1408bd490
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1408bd4a0 {
// Owner object: the state word at +0x14 selects the lookup path.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};

// Counted object: the count word is the first field.
struct CountedObject {
    uint32_t refCount;
};

// Lookup helper held on the stack. Its table has the resolve method at slot 13.
struct LookupTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    void* slot_60;
    void (*resolve)(struct Lookup* lookup, CountedObject** result);
};

struct Lookup {
    LookupTable* table;
    uint64_t field_08;
};

extern void* DAT_145a5c770;
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;

void CombatPath_SaveGame(Owner* owner);
void CombatPathRequestCovered_SaveGame(void* field, void* argument);
void PathingStreamSaveGame_ctor(Lookup* lookup, void* argument);
void PathingStreamSaveGame_dtor(Lookup* lookup);
void CombatPathManager_GetPath(void* manager, Owner* owner, CountedObject** result);
void BSPathingSolution_dtor(CountedObject* object);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

void CombatPathT_SaveGame_3(Owner* owner, void* argument)
{
    CombatPath_SaveGame(owner);
    CombatPathRequestCovered_SaveGame(&owner->field_40, argument);
    if (owner->state == 8) {
        Lookup lookup;
        PathingStreamSaveGame_ctor(&lookup, argument);
        CountedObject* result = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, owner, &result);
        lookup.table->resolve(&lookup, &result);
        CountedObject* object = result;
        if (object) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                BSPathingSolution_dtor(object);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, object, false);
            }
        }
        PathingStreamSaveGame_dtor(&lookup);
    }
}
}   // namespace f4m_1408bd4a0

// @f4 0x1408bd570
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1408bd580 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bd580
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bd580

// @f4 0x1408bd840
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::Search   combatpathbuilder.inl:305
namespace f4m_1408bd850 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bd850
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bd850

// @f4 0x1408bdb10
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1408bdb20 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bdb20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bdb20

// @f4 0x1408bdde0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1408bddf0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyStandard {
public:
    uint8_t unk00[0x8];
    BSFastNavmeshTriLocation Goal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bddf0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->Goal.Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bddf0

// @f4 0x1408be090
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1408be0a0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyStandard {
public:
    uint8_t unk00[0x8];
    BSFastNavmeshTriLocation Goal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408be0a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->Goal.Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408be0a0

// @f4 0x1408be7e0
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1408be7f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1408be7f0

// @f4 0x1408be820
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::SetAllocSize   bstarray.inl:451
namespace f4m_1408be830 {
struct CombatMathUtilities_GenericShape;  // CombatMathUtilities::GenericShape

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
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
struct CombatMathUtilities_GenericShapeArraySmall320 : BSTSmallArrayHeapAllocator<320>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void CombatMathUtilities_GenericShapeArraySmall320::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 160  /* sizeof(CombatMathUtilities::GenericShape) */);
}
}   // namespace f4m_1408be830

// @f4 0x1408be8b0
// CombatPathingSearchPolicyCovered::SetData   combatcoveredpath.cpp:866
namespace f4m_1408be8c0 {
// src: reasoned name. Three 32-bit words (a point or direction).
struct ThreeWords {
    uint32_t x;  // 00
    uint32_t y;  // 04
    uint32_t z;  // 08
};

float NiPoint3_GetZAngleFromVector(const void* direction);  // the heading of a direction

// src: reasoned name. An object with a position at +0x18 and a heading at +0x24.
struct PositionAndHeading {
    char unk00[0x18];
    ThreeWords position;  // 18
    float heading;        // 24
};

// src: reasoned name. Sets the position and the heading from the direction.
void CombatPathingSearchPolicyCovered_SetData(PositionAndHeading* object, const ThreeWords* position, const void* direction)
{
    object->position.x = position->x;
    object->position.y = position->y;
    object->position.z = position->z;
    object->heading = NiPoint3_GetZAngleFromVector(direction);
}
}   // namespace f4m_1408be8c0

// @f4 0x1408be960
// CombatPathingRequest::SetSearchArea   combatpathingrequest.h:149
namespace f4m_1408be970 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x158.  src: reasoned name
struct Holder {
    char unknown000[0x158];
    RefObject* object;

    void CombatPathingRequest_SetSearchArea(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::CombatPathingRequest_SetSearchArea(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1408be970

// @f4 0x1408be9a0
// BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1408be9b0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatCoverSearchDebugData
{
public:
    virtual ~CombatCoverSearchDebugData();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);   // BSTArrayHeapAllocator::Allocate
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);   // BSTArrayHeapAllocator::Reallocate

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > DebugDataEntry;

// src: PC_PDB_2019 0x1408be9b0
template <>
bool BSTArray<DebugDataEntry, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DebugDataEntry* it = (DebugDataEntry*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~DebugDataEntry();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(DebugDataEntry));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(DebugDataEntry));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1408be9b0

// @f4 0x1408bead0
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1408beae0 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSFastNavmeshEdgeHandleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1408beae0

// @f4 0x1408beb60
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1408beb70 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_1408beb70 {
    uint8_t pad[0x20];
    uint64_t a;
    Elem_1408beb70() : a(0) {}
};

struct Arr_1408beb70 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_1408beb70* p = reinterpret_cast<Elem_1408beb70*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_1408beb70();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408beb70
bool Arr_1408beb70::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_1408beb70*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem_1408beb70));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_1408beb70));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1408beb70

// @f4 0x1408bec50
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::SetSize   bstarray.inl:380
namespace f4m_1408bec60 {
extern "C" {
bool __fastcall BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall BSTArray_ConstructDefaultItems_3(void* arr, uint32_t start, uint32_t count);
}

struct Arr_1408bec60 {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x140];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? static_cast<void*>(localBuf) : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408bec60
bool Arr_1408bec60::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTSmallArrayHeapAllocatorCore_Allocate(this, auiNewSize, 0xa0, 0x140);
            } else {
                bResult = BSTSmallArrayHeapAllocatorCore_Reallocate(this, auiNewSize, uiSize, 0, 0, 0xa0, 0x140);
            }
            if (bResult) {
                BSTArray_ConstructDefaultItems_3(this, uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            BSTArray_ConstructDefaultItems_3(this, uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1408bec60

// @f4 0x1408bedf0
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup   combattunnelpath.inl:20
namespace f4m_1408bee00 {
uint64_t CombatPathingSearchPolicyStandard_Setup();
float CombatTunnelPathController_CalculateTunnelCost(uint64_t);

float CombatPathingSearchPolicyTunnel_Setup(uint64_t arg1)
{
    CombatPathingSearchPolicyStandard_Setup();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x170);
    const float callResult2 = CombatTunnelPathController_CalculateTunnelCost(value3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = 0;
    *reinterpret_cast<float*>(arg1 + 0x18) = callResult2;
    return callResult2;
}
}   // namespace f4m_1408bee00

// @f4 0x1408bee40
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1408bee50 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 248, rcx);
}
}   // namespace f4m_1408bee50

// @f4 0x1408bee50
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1408bee60 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_2(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 192, rcx);
}
}   // namespace f4m_1408bee60

// @f4 0x1408bee60
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1408bee70 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 160, rcx);
}
}   // namespace f4m_1408bee70

// @f4 0x1408bee70
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1408bee80 {
// CombatPathT_SetupDestination_4: passes itself to CombatPathDestinationNone_SetupRequest of its part at +0x68.
// src: reasoned (name unknown)
struct Object_1408bee80;

struct Part_1408bee80 {
    uint64_t unk00;  // 00

    void CombatPathDestinationNone_SetupRequest(Object_1408bee80* a_owner);
};

struct Object_1408bee80 {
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
    Part_1408bee80 part;  // 68

    void CombatPathT_SetupDestination_4();
};

void Object_1408bee80::CombatPathT_SetupDestination_4()
{
    part.CombatPathDestinationNone_SetupRequest(this);
}
}   // namespace f4m_1408bee80

// @f4 0x1408bee80
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408bee90 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Membere8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	Membere0_Object ke0;
	Membere8_Object ke8;
};

void CombatPathingRequestCovered_SetData(unsigned __int64, unsigned __int64, void*, void*);

void CombatPathT_SetupRequest(Object* apThis)
{
	CombatPathingRequestCovered_SetData(apThis->ud0, apThis->ud8, &apThis->ke0, &apThis->ke8);
}
}   // namespace f4m_1408bee90

// @f4 0x1408beeb0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408beec0 {
struct Object;

struct Membera8_Object
{
	char data[0x8];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	Membera8_Object ka8;
	Memberb0_Object kb0;
};

void CombatPathingRequestCovered_SetData(unsigned __int64, unsigned __int64, void*, void*);

void CombatPathT_SetupRequest_2(Object* apThis)
{
	CombatPathingRequestCovered_SetData(apThis->u98, apThis->ua0, &apThis->ka8, &apThis->kb0);
}
}   // namespace f4m_1408beec0

// @f4 0x1408beee0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408beef0 {
// src: reasoned name. The fields this function touches.
struct Record_1408beef0 {
    char unk0[0x78];
    void* first;  // 78
    void* second;  // 80
    void* third;  // 88
    void* fourth;  // 90
};

void CombatPathingRequestCovered_SetData(void* first, void* second, void* third, void* fourth);  // the call

// src: reasoned name. Calls 0x1408adb10 with the two pointers and the addresses of the next two fields.
void CombatPathT_SetupRequest_3(Record_1408beef0* record)
{
    CombatPathingRequestCovered_SetData(record->first, record->second, &record->third, &record->fourth);
}
}   // namespace f4m_1408beef0

// @f4 0x1408bef00
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408bef10 {
class RequestTarget;
class RequestKey;

void* CombatPathingRequestCovered_SetData(RequestTarget* target, RequestKey* key, void* result, void* extra);  // runs the request

// src: reasoned name. A stored request: target at +0x40, key at +0x48, result storage at +0x50, extra at +0x58.
class StoredRequest {
public:
    void* CombatPathT_SetupRequest_4();

    char unk00[0x40];
    RequestTarget* target;  // 40
    RequestKey* key;        // 48
    char result[8];         // 50
    char extra[8];          // 58
};

// Runs the stored request.
void* StoredRequest::CombatPathT_SetupRequest_4()
{
    return CombatPathingRequestCovered_SetData(target, key, result, extra);
}
}   // namespace f4m_1408bef10

// @f4 0x1408bef20
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::SkipLoad   combatobject.h:45
namespace f4m_1408bef30 {
void CombatObjectT_Load();

void CombatObjectT_SkipLoad(void)
{
    CombatObjectT_Load();
    return;
}
}   // namespace f4m_1408bef30

// @f4 0x1408bf010
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1408bf020 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest(char* rcx)
{
    return CombatPathRequest_Start(rcx + 208, rcx);
}
}   // namespace f4m_1408bf020

// @f4 0x1408bf020
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1408bf030 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_2(char* rcx)
{
    return CombatPathRequest_Start(rcx + 152, rcx);
}
}   // namespace f4m_1408bf030

// @f4 0x1408bf030
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1408bf040 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_3(char* rcx)
{
    return CombatPathRequest_Start(rcx + 120, rcx);
}
}   // namespace f4m_1408bf040

// @f4 0x1408bf040
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1408bf050 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_4(char* rcx)
{
    return CombatPathRequest_Start(rcx + 64, rcx);
}
}   // namespace f4m_1408bf050

// @f4 0x1408bf050
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1408bf060 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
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
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1408bf060

// @f4 0x1408bf0b0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1408bf0c0 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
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
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_2(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1408bf0c0

// @f4 0x1408bf110
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1408bf120 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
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
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_3(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1408bf120

// @f4 0x1408bf170
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1408bf180 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_4(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_1408bf180

// @f4 0x1408bf1c0
// CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1408bf1d0 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_5(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_1408bf1d0

// @f4 0x1408bf220
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1408bf230 {
// The object tested here: a kind at +0x14 and a flags byte at +0x38.  src: reasoned name
struct ModeOwner {
    char unknown000[0x14];
    int kind;
    char unknown018[0x20];
    uint8_t flags;

    void CombatPathT_UpdateDestination();
};

void CombatPath_Restart(ModeOwner* owner);
void CombatPath_SetState(ModeOwner* owner, int mode);

static inline int CurrentMode(ModeOwner* owner)
{
    return (owner->kind == 2 && (owner->flags & 1)) ? 2 : 0;
}

void ModeOwner::CombatPathT_UpdateDestination()
{
    switch (CurrentMode(this)) {
    case 1:
        CombatPath_SetState(this, 6);
        break;
    case 2:
        CombatPath_Restart(this);
        break;
    }
}
}   // namespace f4m_1408bf230

// @f4 0x1408bf250
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1408bf260 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_2(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1408bf260

// @f4 0x1408bf280
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1408bf290 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_3(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1408bf290

// @f4 0x1408bf2b0
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1408bf2c0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_4(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1408bf2c0

// @f4 0x1408bf2e0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::begin   bstarray.inl:276
namespace f4m_1408bf2f0 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1408bf2f0

// @f4 0x1408bf300
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::begin   bstarray.inl:276
namespace f4m_1408bf310 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin_2(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1408bf310

// @f4 0x1408bf320
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1408bf330 {
// src: reasoned name. A 0x18-byte item.
struct ScrapItem18 {
    char bytes[0x18];
};

// src: reasoned name. The iterator handed back (one item pointer).
struct ScrapItem18Iterator {
    ScrapItem18* item;
};

// src: reasoned name (the class exists only to make the target a member). A scrap-heap array of 0x18-byte
// items (block at +8, count at +0x18).
class ScrapItem18Array_1408bf330 {
public:
    ScrapItem18Iterator BSTArray_end();

    void* heap;          // 00
    ScrapItem18* data;   // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

// src: reasoned name (BSTArray<T>::end, one instance of the template). The iterator past the last item, or a
// null one when the array is empty.
ScrapItem18Iterator ScrapItem18Array_1408bf330::BSTArray_end()
{
    ScrapItem18Iterator result;
    result.item = size == 0 ? 0 : data + size;
    return result;
}
}   // namespace f4m_1408bf330

// @f4 0x1408bf350
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1408bf360 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace f4m_1408bf360

// @f4 0x142a72320
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a72330 {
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
}   // namespace f4m_142a72330

// @f4 0x142a72350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a72360 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a72360

// @f4 0x142a72360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a72370 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a72370

// @f4 0x142a72370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a72380 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a72380

// @f4 0x142a72380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a72390 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a72390

// @f4 0x142a72390
// `dynamic initializer for 'CombatEventT<CombatSuppressiveFireRequest>::uiEventID''   combatevent.inl:23
namespace f4m_142a723a0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a723a0

// @f4 0x142a723b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a723c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a723c0

// @f4 0x142a723d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a723e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a723e0

// @f4 0x142a723f0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142a72400 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142a72400

// @f4 0x142a72410
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a72420 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a72420

// @f4 0x142a72420
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestCovered''   combatcoveredpath.cpp:75
namespace f4m_142a72430 {
extern int DAT_145a5ce44;
extern int DAT_145a5ce40;
extern unsigned char DAT_145a5cde0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestCovered();

void init_autoRegisterCombatPathingRequestCovered()
{
    if ((DAT_145a5ce44 & 1) == 0)
    {
        DAT_145a5ce44 = DAT_145a5ce44 | 1;
        int local = 0;
        BSCRC32_GenerateCRC(&local, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = local;
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a5cde0, DAT_145a5ce40);
    atexit_f(destroy_autoRegisterCombatPathingRequestCovered);
}
}   // namespace f4m_142a72430

// @f4 0x142a72490
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestCoveredBuilder''   combatcoveredpath.cpp:78
namespace f4m_142a724a0 {
extern int DAT_145a5ce44;
extern int DAT_145a5ce40;
extern unsigned char DAT_145a5cde8[];
void AutoRegisterPathBuilderFactory_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestCoveredBuilder();

void init_autoRegisterCombatPathingRequestCoveredBuilder()
{
    if ((DAT_145a5ce44 & 1) == 0)
    {
        DAT_145a5ce44 = DAT_145a5ce44 | 1;
        int local = 0;
        BSCRC32_GenerateCRC(&local, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = local;
    }
    AutoRegisterPathBuilderFactory_ctor(DAT_145a5cde8, DAT_145a5ce40);
    atexit_f(destroy_autoRegisterCombatPathingRequestCoveredBuilder);
}
}   // namespace f4m_142a724a0

// @f4 0x142a72500
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a72510 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a72510

// @f4 0x142a72520
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a72530 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a72530

// @f4 0x142a72540
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a72550 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a72550

// @f4 0x142a72560
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a72570 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a72570

// @f4 0x142a72580
// `anonymous namespace'::`dynamic initializer for 'registerCombatCoveredPathDebugData''   combatcoveredpath.cpp:82
namespace f4m_142a72590 {
extern unsigned char DAT_145a5cdf8[];
void AutoRegisterCombatObject_ctor_2(void*);
void atexit_f(void (*)());
void destroy_registerCombatCoveredPathDebugData();

void init_registerCombatCoveredPathDebugData()
{
    AutoRegisterCombatObject_ctor_2(DAT_145a5cdf8);
    atexit_f(destroy_registerCombatCoveredPathDebugData);
}
}   // namespace f4m_142a72590

// @f4 0x142a725a0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Covered_None''   combatcoveredpath.cpp:81
namespace f4m_142a725b0 {
extern unsigned char DAT_145a5cdf0[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatPath_Covered_None();

void init_registerCombatPath_Covered_None()
{
    AutoRegisterCombatObject_ctor(DAT_145a5cdf0);
    atexit_f(destroy_registerCombatPath_Covered_None);
}
}   // namespace f4m_142a725b0

// @f4 0x142a725c0
// `anonymous namespace'::`dynamic initializer for 'usCoveredPathShapeIDConst''   combatcoveredpath.cpp:84
namespace f4m_142a725d0 {
extern unsigned short usCoveredPathShapeIDConst_f;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCoveredPathShapeIDConst()
{
    usCoveredPathShapeIDConst_f = CombatObjectBase_GenerateClassType("Covered Path Shape");
}
}   // namespace f4m_142a725d0

// @f4 0x142a725e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a725f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5ce24;
extern float DAT_145a5ce28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5ce24 = fBS2HkScaleSC_f;
	DAT_145a5ce28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a725f0

// @f4 0x142a72610
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a72620 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5ce14;
extern float DAT_145a5ce18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5ce14 = fHk2BSScaleSC;
	DAT_145a5ce18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a72620

// @f4 0x142bc59c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc59d0 {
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
void DestroyNiPtrArray_142bc59d0() {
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
}   // namespace f4m_142bc59d0

// @f4 0x142bc5a20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5a30

// @f4 0x142bc5a30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5a40

// @f4 0x142bc5a40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5a50

// @f4 0x142bc5a50
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestCovered''
namespace f4m_142bc5a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a5cde0;

void destroy_autoRegisterCombatPathingRequestCovered()
{
    DAT_145a5cde0 = &DAT_142c69d18;
}
}   // namespace f4m_142bc5a60

// @f4 0x142bc5a60
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestCoveredBuilder''
namespace f4m_142bc5a70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a5cde8;

void destroy_autoRegisterCombatPathingRequestCoveredBuilder()
{
    DAT_145a5cde8 = &DAT_142c69d00;
}
}   // namespace f4m_142bc5a70

// @f4 0x142bc5a70
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatCoveredPathDebugData''
namespace f4m_142bc5a80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cdf8;

void destroy_registerCombatCoveredPathDebugData()
{
    DAT_145a5cdf8 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5a80

// @f4 0x142bc5a80
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Covered_None''
namespace f4m_142bc5a90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cdf0;

void destroy_registerCombatPath_Covered_None()
{
    DAT_145a5cdf0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5a90
