#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1409b9490
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b94a0 {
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
}   // namespace f4m_1409b94a0

// @f4 0x1409b94e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b94f0 {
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
}   // namespace f4m_1409b94f0

// @f4 0x1409b9570
// <lambda_0c1d30567efec8c13991f80fe4eb2336>::operator()   combatpathingrequest.h:70
namespace f4m_1409b9580 {
struct Node_1409b9580
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b9580* a_node, Node_1409b9580* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1409b9580
{
    Node_1409b9580* node;
};

uint32_t lambda_0c1d3056_op_call(NodeRef_1409b9580* a_this, Node_1409b9580* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b9580

// @f4 0x1409b95e0
// <lambda_ef5766b2c211f1b53c10f2ccb7977d13>::operator()   combatpathingrequest.h:71
namespace f4m_1409b95f0 {
struct Node_1409b95f0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b95f0* a_node, Node_1409b95f0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1409b95f0
{
    Node_1409b95f0* node;
};

uint32_t lambda_ef5766b2_op_call(NodeRef_1409b95f0* a_this, Node_1409b95f0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b95f0

// @f4 0x1409b9650
// <lambda_56963371b76f917ee12e3d6b50d2dc9b>::operator()   combatpathingrequest.h:72
namespace f4m_1409b9660 {
struct ConditionOperand
{
    uint16_t value;
    uint8_t kind;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*CompareOperands)(const ConditionOperand*, const ConditionOperand*);
extern const CompareOperands* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t lambda_56963371_op_call(const ConditionContext* context, const ConditionOperand* condition)
{
    if (condition->flags & 0x80)
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->kind][operand->kind](condition, operand);
        const bool expected = (condition->flags & 1) != 0;
        if (result != expected)
            return 0;
    }
    return 1;
}
}   // namespace f4m_1409b9660

// @f4 0x1409b9710
// CombatTunnelPathController::CombatTunnelPathController   combattunnelpath.cpp:61
namespace f4m_1409b9720 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d10128[];
extern uint32_t NiRefObject_ms_uiObjects;
void Actor_GetActorHandle(uint64_t, uint64_t);

uint64_t * CombatTunnelPathController_ctor(uint64_t *argument1,uint64_t argument2)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  argument1[2] = 0;
  *argument1 = (uint64_t)DAT_142d10128;
  Actor_GetActorHandle((uint64_t)(argument2),(uint64_t)(argument1 + 3));
  *(uint32_t *)(argument1 + 6) = 0xff7fffff;
  *(uint32_t *)((int64_t)argument1 + 0x34) = 0xff7fffff;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 7) = 0xff7fffff;
  *(uint32_t *)((int64_t)argument1 + 0x3c) = 0xff7fffff;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 8) = 0;
  return argument1;
}
}   // namespace f4m_1409b9720

// @f4 0x1409b9d40
// CombatTunnelPathController::ProcessEvent   combattunnelpath.cpp:168
namespace f4m_1409b9d50 {
struct RefCounted
{
    void** vtable; // +0x0
    long refCount; // +0x8
};

typedef void (*release_t)(RefCounted*);

extern "C" __declspec(noalias) void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

struct SmartPtr
{
    void* ptr; // +0x0
    void* extra; // +0x8
};

void CombatTunnelPathController_ProcessEvent(void* __restrict ctrl, void* formal)
{
    uint64_t spactorValue;
    {
        uint32_t handle;
        SmartPtr spactor;
        handle = *(uint32_t*)((uint8_t*)ctrl + 0x18);
        spactor.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &spactor);
        spactorValue = (uint64_t)spactor.ptr;
    }
    if (spactorValue != 0)
    {
        if (-3.402823466e+38f >= *(float*)((uint8_t*)ctrl + 0x34))
        {
            *(uint32_t*)((uint8_t*)ctrl + 0x3c) = 0xbf800000;
        }
        RefCounted* ref = (RefCounted*)((uint8_t*)spactorValue + 0x20);
        long oldCount = _InterlockedExchangeAdd(&ref->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = (void**)ref->vtable;
            return ((release_t)vt[1])(ref);
        }
    }
}
}   // namespace f4m_1409b9d50

// @f4 0x1409b9ea0
// CombatTunnelPathController::CalculateTunnelCost   combattunnelpath.cpp:321
namespace f4m_1409b9eb0 {
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost;
extern SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin;

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

class BSPathingRequest {
public:
    enum {
        kNoGoalLocation = 2
    };

    // Squared distance from the start to the goal, or the largest float when there is no goal location.
    float GetDistanceSquared() const
    {
        if ((ucGoalFlags & static_cast<unsigned int>(kNoGoalLocation)) > 0) {
            return FLT_MAX;
        }
        float fDeltaX = StartLocation.x - GoalLocation.x;
        float fDeltaY = StartLocation.y - GoalLocation.y;
        float fDeltaZ = StartLocation.z - GoalLocation.z;
        return fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
    }

    uint64_t unk00[2];
    NiPoint3 StartLocation;
    uint32_t unk1C;
    uint64_t unk20[7];
    NiPoint3 GoalLocation;
    uint32_t unk64;
    uint64_t unk68[3];
    uint16_t usFlags;
    uint8_t ucGoalFlags;
    uint8_t unk83;
    uint32_t unk84;
    uint64_t unk88[23];
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
};

class CombatPathingRequest : public BSPathingRequest {
public:
    enum {
        kCurvedPath = 0x10000,
        kSearchTypeShift = 30,
        kSearchTypeMask = 3
    };


    uint32_t hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    void* spSearchArea;
    void* spUpdatingPath;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

// src: PC_PDB_2019 0x1409b9eb0
float CombatTunnelPathController::CalculateTunnelCost(const CombatPathingRequest& arRequest)
{
    float fDistanceSquared = arRequest.GetDistanceSquared();

    int iFlags = arRequest.Flags.Flags;
    float fCost = FLT_MAX;
    if (!(static_cast<uint8_t>(static_cast<unsigned int>(iFlags) >> 16) & 1) || fDistanceSquared >= fCombatPathingTunnelSearchCurvedPathDistanceMin.uValue.f * fCombatPathingTunnelSearchCurvedPathDistanceMin.uValue.f) {
        int iSearchType = (iFlags >> CombatPathingRequest::kSearchTypeShift) & CombatPathingRequest::kSearchTypeMask;
        if (iSearchType == 1) {
            fCost = MapRangeClamped(fDistanceSquared,
                                    fCombatPathingTunnelSearchCostDistanceMin.uValue.f *
                                        fCombatPathingTunnelSearchCostDistanceMin.uValue.f,
                                    fCombatPathingTunnelSearchCostDistanceMax.uValue.f *
                                        fCombatPathingTunnelSearchCostDistanceMax.uValue.f,
                                    fCombatPathingTunnelSearchCostMax.uValue.f,
                                    fCombatPathingTunnelSearchCostMin.uValue.f);
        } else if (iSearchType == 2) {
            fCost = fCombatPathingTunnelRestrictedSearchCost.uValue.f;
        } else {
            fCost = fCombatPathingTunnelExitSearchCost.uValue.f;
        }
    }
    return fCost;
}
}   // namespace f4m_1409b9eb0

// @f4 0x1409b9f80
// CombatTunnelPathController::SaveGame   combattunnelpath.cpp:338
namespace f4m_1409b9f90 {
class BGSLoadGameBuffer;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingCell;
class BSPathingDoor;
class CombatPath;
class Actor;
class TESFile;

// src: modding community
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        const long referenceAndHandle = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((referenceAndHandle & 0x3FF) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI
class Actor : public TESObjectREFR
{
};

// src: modding community
template <class T>
class NiPointer
{
public:
    // src: reasoned tag for adopting a reference acquired by the handle lookup
    enum AdoptReference { kAdoptReference };

    NiPointer(T* object, AdoptReference) : ptr(object) {}
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRef();
    }

    operator T*() const { return ptr; }

private:
    T* ptr;
};

// src: modding community
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t handle;
};

// src: modding community
template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class BGSSaveGameBuffer;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, Actor*& actor);
extern "C" void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer* buffer, const TESForm* form, unsigned int flags);

// src: PC_PDB_2019 0x140e8f060
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    // src: reasoned names for the timing state
    float startTime;
    float duration;
};

// src: PC_PDB_2019 0x1408ab100
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    T flags;
};

// src: modding community
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
    T* ptr;
};

// src: RTTI
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();

    bool Write(const BSTSmartPointer<BSPathingSolution>& solution)
    {
        return DoWritePathingSolution(solution);
    }

protected:
    // src: reasoned names for the stream's serialization operations
    virtual bool DoWriteBytes(const void*, unsigned int);
    virtual bool DoWriteBool(bool);
    virtual bool DoWriteByte(uint8_t);
    virtual bool DoWriteShort(uint16_t);
    virtual bool DoWriteInt(uint32_t);
    virtual bool DoWriteFloat(float);
    virtual bool DoWriteString(const char*);
    virtual bool DoWriteNumericID(uint32_t);
    virtual bool DoWriteForm(const TESForm*);
    virtual bool DoWriteCell(const BSTSmartPointer<BSPathingCell>&);
    virtual bool DoWriteDoor(const BSTSmartPointer<BSPathingDoor>&);
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest>&);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>&);
};

// src: PC_PDB_2019 0x140f3fe10
class PathingStreamSaveGame : public BSPathingStreamWrite
{
private:
    // src: reasoned name for the destination passed to the constructor
    BGSSaveGameBuffer* saveGameBuffer;
};

extern "C" void PathingStreamSaveGame_ctor(PathingStreamSaveGame* stream, BGSSaveGameBuffer* buffer);
extern "C" void PathingStreamSaveGame_dtor(PathingStreamSaveGame* stream);

// src: PC_PDB_2019 0x14108bbf0
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* buffer, Object* object);
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: RTTI
class CombatTargetSelector : public CombatObject
{
};

// src: PC_PDB_2019 0x1411de7e0
class CombatPathController
{
public:
    virtual ~CombatPathController();
    virtual void Init(CombatPath* path);
    virtual void Start(CombatPath* path);
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

private:
    // src: reasoned names for the controller's reference count and controlled path
    uint32_t refCount;
    CombatPath* path;
};

// src: PC_PDB_2019 0x1409b9f90
class CombatTunnelPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b9f90
void CombatTunnelPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);

    {
        // src: reasoned names for the mutable handle copy and resolved actor
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = hActor;
        Actor* actor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, actor);
        const NiPointer<Actor> resolvedActor(actor, NiPointer<Actor>::kAdoptReference);
        BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, resolvedActor, 0);
    }

    TunnelTimer.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);

    // src: reasoned name for the owned pathing stream
    std::aligned_storage<sizeof(PathingStreamSaveGame), __alignof(PathingStreamSaveGame)>::type streamStorage;
    PathingStreamSaveGame& stream = reinterpret_cast<PathingStreamSaveGame&>(streamStorage);
    PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
    stream.Write(spPath);
    CombatObject::Save(apSaveGameBuffer, spTargetSelector);
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace f4m_1409b9f90

// @f4 0x1409ba200
// CombatTunnelPathController::GetObjectType   combattunnelpath.cpp:331
namespace f4m_1409ba210 {
extern uint32_t DAT_145a5d174;
extern const char DAT_142d10180[];
extern uint32_t DAT_145a5d170;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTunnelPathController_GetObjectType()
{
    if ((DAT_145a5d174 & 1) == 0) {
        DAT_145a5d174 |= 1;
        DAT_145a5d170 = CombatObjectBase_GenerateClassType(DAT_142d10180);
    }
    return DAT_145a5d170;
}
}   // namespace f4m_1409ba210

// @f4 0x1409bab50
// CanTunnel   combattunnelpath.cpp:243
namespace f4m_1409bab60 {
class LookupTable;
extern LookupTable* tes_f;  // the table looked in

// src: reasoned name. What the lookup finds: its flags word at +0x7c.
struct FoundRecord7C {
    char unk00[0x7c];
    uint32_t flags;  // 7C
};

FoundRecord7C* TES_GetMaterial(LookupTable* table, void* key);  // finds the record for the key

// Whether flag bit 2 of the record is set.
inline bool HasFlag2(FoundRecord7C* record)
{
    return (record->flags >> 2) & 1;
}

// src: reasoned name. Whether the key's record exists and has flag bit 2.
bool CanTunnel_f(void* key)
{
    FoundRecord7C* record = TES_GetMaterial(tes_f, key);
    if (record && HasFlag2(record)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1409bab60

// @f4 0x1409baba0
// <lambda_8f3d73ded68c4f137128d1836facf3ba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409babb0 {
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
bool lambda_8f3d73de_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409babb0

// @f4 0x1409bac20
// <lambda_a1923cab9f57660cf900be607c15e5c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409bac30 {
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
bool lambda_a1923cab_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bac30

// @f4 0x1409bacb0
// <lambda_1c5463366a572c3342dee93fa74a9f9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409bacc0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1c546336_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409bacc0

// @f4 0x1409bacd0
// <lambda_1c5463366a572c3342dee93fa74a9f9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409bace0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_1c546336(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409bace0

// @f4 0x1409bad20
// <lambda_e72e52a52b3c400033fc602e02a5fe64>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409bad30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e72e52a5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409bad30

// @f4 0x1409bad70
// <lambda_e72e52a52b3c400033fc602e02a5fe64>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409bad80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e72e52a5(ManagedObject* const& object)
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
}   // namespace f4m_1409bad80

// @f4 0x1409bae10
// CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController,void,CombatPathStartedEvent const &>::CreateDelegate<&CombatTunnelPathController::ProcessEvent>   combatdelegate.h:88
namespace f4m_1409bae20 {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction;
    return apArg1;
}
}   // namespace f4m_1409bae20

// @f4 0x1409bae40
// CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController,void,CombatPathTeleportEvent const &>::CreateDelegate<&CombatTunnelPathController::ProcessEvent>   combatdelegate.h:88
namespace f4m_1409bae50 {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_2(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2;
    return apArg1;
}
}   // namespace f4m_1409bae50

// @f4 0x1409bae70
// CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController,void,CombatPathStartedEvent const &>::EvaluateFunction<&CombatTunnelPathController::ProcessEvent>   combatdelegate.h:88
namespace f4m_1409bae80 {
void CombatTunnelPathController_ProcessEvent_2(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void* apArg1, void* apArg2)
{
    void* result = CombatPtr_GetObjectA(apArg1, apArg2);
    CombatTunnelPathController_ProcessEvent_2(result, apArg2);
}
}   // namespace f4m_1409bae80

// @f4 0x1409bae90
// CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController,void,CombatPathTeleportEvent const &>::EvaluateFunction<&CombatTunnelPathController::ProcessEvent>   combatdelegate.h:88
namespace f4m_1409baea0 {
void CombatTunnelPathController_ProcessEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(void* apArg1, void* apArg2)
{
    void* result = CombatPtr_GetObjectA(apArg1, apArg2);
    CombatTunnelPathController_ProcessEvent(result, apArg2);
}
}   // namespace f4m_1409baea0

// @f4 0x1409baf20
// CombatBlackboard::GetValue<AITimer>   combatblackboard.inl:89
namespace f4m_1409baf30 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409baf30
template <>
AITimer CombatBlackboard::GetValue<AITimer>(const CombatBlackboardKey<AITimer>& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0;
    char buffer[sizeof(AITimer)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const AITimer& rvalue = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000)
                                    ? *(const AITimer*)Stack.GetData(uiOffset)
                                    : *new (buffer) AITimer();
    AITimer value = rvalue;
    lock.Release();
    return value;
}
}   // namespace f4m_1409baf30

// @f4 0x1409bb060
// CombatBlackboard::Set<AITimer>   combatblackboard.inl:38
namespace f4m_1409bb070 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409bb070
template <>
void CombatBlackboard::Set<AITimer>(const CombatBlackboardKey<AITimer>& arKey, const AITimer& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(AITimer*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace f4m_1409bb070

// @f4 0x1409bb250
// CombatBlackboard::Set<AITimer,float>   combatblackboard.h:101
namespace f4m_1409bb260 {
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned name. A value stamped with the time it was taken.
struct TimedValue {
    float time;   // 00
    float value;  // 04
};

void CombatBlackboard_Set(void* owner, void* key, const TimedValue* entry);  // records the entry

// src: reasoned name. Records the value stamped with the current game time.
void CombatBlackboard_Set_2(void* owner, void* key, const float* value)
{
    TimedValue entry;
    entry.time = AITimer_fTimer;
    entry.value = *value;
    CombatBlackboard_Set(owner, key, &entry);
}
}   // namespace f4m_1409bb260

// @f4 0x1409bb2a0
// AutoRegisterCombatObject<CombatTunnelPathController>::AutoRegisterCombatObject<CombatTunnelPathController>   combatobject.h:106
namespace f4m_1409bb2b0 {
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

extern char DAT_142d102a0;
extern char DAT_142d102e0;
extern unsigned int DAT_145a5d170;
extern unsigned int DAT_145a5d174;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145a5d174 & 1) == 0) {
        DAT_145a5d174 |= 1;
        DAT_145a5d170 = CombatObjectBase_GenerateClassType("CombatTunnelPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d170;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d102a0;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d102e0;
    return object;
}
}   // namespace f4m_1409bb2b0

// @f4 0x1409bb390
// AutoRegisterCreator<CombatTunnelPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTunnelPathController,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1409bb3a0 {
class CombatTunnelPathController;
class CombatObjectBase;

template<class Derived, class Base>
struct BSTDerivedCreator
{
    virtual Base* Create() const;
};

struct FactoryTable;
struct CombatFactoryManager
{
    void* registrationState;
    FactoryTable* Table()
    {
        return reinterpret_cast<FactoryTable*>(this + 1);
    }
};

CombatFactoryManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(FactoryTable* table, const uint32_t* key, const void* creator);

template<class Key, class Base, unsigned Capacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory : public Creator
{
public:
    AutoRegisterFactory(const uint32_t* key)
    {
        AutoRegisterFactory* creator = this;
        BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->Table(), key, &creator);
    }
};

template<class Derived, class Manager>
class AutoRegisterCreator :
    public AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t* key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>(key) {}
    AutoRegisterCreator* AutoRegisterCreator_ctor(const uint32_t* key);
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> Manager;

template<>
AutoRegisterCreator<CombatTunnelPathController, Manager>*
AutoRegisterCreator<CombatTunnelPathController, Manager>::AutoRegisterCreator_ctor(const uint32_t* key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1409bb3a0

// @f4 0x1409bb3e0
// AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathC   bstfactory.h:205
namespace f4m_1409bb3f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTunnelPathController;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1409bb3f0

// @f4 0x1409bb440
// CombatBlackboardKey<AITimer>::CombatBlackboardKey<AITimer>   combatblackboard.inl:513
namespace f4m_1409bb450 {
extern void* DAT_142d10218[];  // the vtable of CombatBlackboardKey<AITimer> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimer>), seen as its vtable.
struct CombatBlackboardKeyView_AITimer {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimer* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_QInstance_2();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimer* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimer>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimer* CombatBlackboardKey_ctor(CombatBlackboardKeyView_AITimer* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = DAT_142d10218;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_QInstance_2(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace f4m_1409bb450

// @f4 0x1409bb4b0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>   combatblackboard.h:54
namespace f4m_1409bb4c0 {
extern char DAT_142d101c8;

struct VtableObject {
    void* vtable;
};

void CombatBlackboardMemberBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBlackboardMember_ctor(VtableObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &DAT_142d101c8;
    return object;
}
}   // namespace f4m_1409bb4c0

// @f4 0x1409bb4e0
// CombatDelegate<void __cdecl(CombatPathTeleportEvent const &)>::CombatDelegate<void __cdecl(CombatPathTeleportEvent const &)>   combatdelegate.h:87
namespace f4m_1409bb4f0 {
struct Object_1409bb4f0;

Object_1409bb4f0* CombatPtr_ctor(Object_1409bb4f0* object, uint64_t arg); // base constructor

struct Object_1409bb4f0
{
    Object_1409bb4f0* CombatDelegate_ctor(uint64_t arg, uint64_t value);

    uint8_t  unk00[0x10];
    uint64_t value; // 0x10
};

// Constructor: builds the base, then stores the value.
Object_1409bb4f0* Object_1409bb4f0::CombatDelegate_ctor(uint64_t arg, uint64_t value)
{
    CombatPtr_ctor(this, arg);
    this->value = value;
    return this;
}
}   // namespace f4m_1409bb4f0

// @f4 0x1409bb5b0
// CombatPathController::~CombatPathController
namespace f4m_1409bb5c0 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long referenceCount;
};

struct ReferenceOwner : NiRefObject
{
    NiRefObject* object;
};

void CombatObjectBase_dtor(NiRefObject* owner);

void CombatPathController_dtor(ReferenceOwner* owner)
{
    NiRefObject* object = owner->object;
    if (object && !_InterlockedDecrement(&object->referenceCount))
    {
        object->DeleteThis();
    }
    return CombatObjectBase_dtor(owner);
}
}   // namespace f4m_1409bb5c0

// @f4 0x1409bb620
// AutoRegisterCombatObject<CombatTunnelPathController>::`scalar deleting destructor'
namespace f4m_1409bb630 {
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
}   // namespace f4m_1409bb630

// @f4 0x1409bb670
// AutoRegisterCreator<CombatTunnelPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bb680 {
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
}   // namespace f4m_1409bb680

// @f4 0x1409bb6c0
// AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bb6d0 {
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
}   // namespace f4m_1409bb6d0

// @f4 0x1409bb710
// BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1409bb720 {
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
//   BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatTunnelPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1409bb720

// @f4 0x1409bb760
// CombatBlackboardKey<AITimer>::`scalar deleting destructor'
namespace f4m_1409bb770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardKey_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409bb770

// @f4 0x1409bb7c0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::`scalar deleting destructor'
namespace f4m_1409bb7d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardMember_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409bb7d0

// @f4 0x1409bb820
// CombatPathController::`scalar deleting destructor'
namespace f4m_1409bb830 {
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

// src: reasoned name. An object that holds a counted reference at +0x10 on top of its base part.
struct CountedRefMemberHolder10 {
    char base[0x10];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 10
};

void CombatObjectBase_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder10* CombatPathController_scalar_deleting_destructor(CountedRefMemberHolder10* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1409bb830

// @f4 0x1409bb890
// CombatTunnelPathController::`scalar deleting destructor'
namespace f4m_1409bb8a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatTunnelPathController_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatTunnelPathController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatTunnelPathController_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409bb8a0

// @f4 0x1409bb8f0
// BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1409bb900 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    void* path;
};

// Moves a combat actor through a tunnel.  src: RTTI (vtable name); layout src: reasoned
class CombatTunnelPathController : public CombatPathController {
public:
    CombatTunnelPathController()
    {
    }
    ~CombatTunnelPathController();

    Counter state;
    uint32_t unknown1c;
    NiPointer<void> entry;
    NiPointer<void> exit;
    FloatRange enterTime;
    FloatRange exitTime;
    Counter count;
};

// Allocates and constructs a new CombatTunnelPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x48, 0, false);  // sizeof(CombatTunnelPathController)
    return memory ? new (memory) CombatTunnelPathController : 0;
}
}   // namespace f4m_1409bb900

// @f4 0x1409bb990
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::CreateObject   combatblackboard.h:58
namespace f4m_1409bb9a0 {
// src: reasoned name. A pointer-sized item.
struct PlacedPointerItem {
    void* value;
};

// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// value into the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject(void* owner, PlacedPointerItem* slot, const PlacedPointerItem* value)
{
    new (slot) PlacedPointerItem(*value);
}
}   // namespace f4m_1409bb9a0

// @f4 0x1409bb9a0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::CreateObject   combatblackboard.h:57
namespace f4m_1409bb9b0 {
// src: reasoned name. A pair of float bounds.
struct FloatBounds {
    float low;   // 00
    float high;  // 04
};

// src: reasoned name (one instance of a reset helper). Sets both bounds of a non-null pair to -FLT_MAX; the first
// argument is unused.
void CombatBlackboardMember_CreateObject_2(void* unused, FloatBounds* bounds)
{
    if (bounds) {
        bounds->low = -FLT_MAX;
        bounds->high = -FLT_MAX;
    }
}
}   // namespace f4m_1409bb9b0

// @f4 0x1409bb9c0
// BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1409bb9d0 {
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
}   // namespace f4m_1409bb9d0

// @f4 0x1409bb9e0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::DestroyObject   combatblackboard.h:59
namespace f4m_1409bb9f0 {
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject()
{
}
}   // namespace f4m_1409bb9f0

// @f4 0x1409bb9f0
// CombatPathController::Fail   combatpath.h:660
namespace f4m_1409bba00 {
// Does nothing (an empty override or callback).
void CombatPathController_Fail()
{
}
}   // namespace f4m_1409bba00

// @f4 0x1409bba00
// CombatPathController::Finish   combatpath.h:659
namespace f4m_1409bba10 {
// Does nothing (an empty override or callback).
void CombatPathController_Finish()
{
}
}   // namespace f4m_1409bba10

// @f4 0x1409bba10
// CombatEvent::GenerateClassType   combatevent.h:30
namespace f4m_1409bba20 {
uint32_t* BSCRC32_GenerateCRC_2(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a template). Looks the name up and returns the id it gives.
uint32_t CombatEvent_GenerateClassType(const char* name)
{
    uint32_t id;
    BSCRC32_GenerateCRC_2(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_1409bba20

// @f4 0x1409bba40
// CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetClassType   combatpathutilities.h:287
namespace f4m_1409bba50 {
extern uint32_t DAT_145a5d188;
extern uint32_t DAT_145a5d180;
extern uint32_t DAT_145a5d17c;
extern uint32_t DAT_145a5d184;

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* string, int unk1, int unk2);
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);

struct CombatPathTeleportEvent {
};

struct CombatPathMovementMessage {
};

template <typename T>
struct CombatPathMovementMessageEvent : CombatPathMovementMessage {
    static uint32_t GetClassType();
};

inline uint32_t GetCombatPathTeleportEventCRC()
{
    if (!(DAT_145a5d180 & 1)) {
        DAT_145a5d180 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, "CombatPathTeleportEvent", 0, 0);
        DAT_145a5d17c = hash;
    }
    return DAT_145a5d17c;
}

// src: PC_PDB_2019 0x1409bba50
uint32_t CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetClassType()
{
    if (!(DAT_145a5d188 & 1)) {
        DAT_145a5d188 |= 1;
        uint32_t crc = GetCombatPathTeleportEventCRC();
        DAT_145a5d184 = CombatObjectBase_GenerateClassType("CombatPathMovementMessageEvent") ^ crc;
    }
    return DAT_145a5d184;
}
}   // namespace f4m_1409bba50

// @f4 0x1409bbad0
// CombatPathTeleportEvent::GetClassType   combatevents.h:127
namespace f4m_1409bbae0 {
uint32_t* BSCRC32_GenerateCRC_2(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5d180;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5d17c;  // the cached type id

// src: STRING "CombatPathTeleportEvent" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathTeleportEvent_GetClassType()
{
    uint32_t id;
    if (!(DAT_145a5d180 & 1)) {
        DAT_145a5d180 |= 1;
        BSCRC32_GenerateCRC_2(&id, "CombatPathTeleportEvent", 0, 0);
        DAT_145a5d17c = id;
    }
    return DAT_145a5d17c;
}
}   // namespace f4m_1409bbae0

// @f4 0x1409bbb20
// CombatTunnelPathController::GetClassType   combattunnelpath.h:78
namespace f4m_1409bbb30 {
extern uint32_t DAT_145a5d174;
extern const char DAT_142d10180[];
extern uint32_t DAT_145a5d170;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTunnelPathController_GetClassType()
{
    if ((DAT_145a5d174 & 1) == 0) {
        DAT_145a5d174 |= 1;
        DAT_145a5d170 = CombatObjectBase_GenerateClassType(DAT_142d10180);
    }
    return DAT_145a5d170;
}
}   // namespace f4m_1409bbb30

// @f4 0x1409bbb60
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::GetObjectSize   combatblackboard.h:56
namespace f4m_1409bbb70 {
// Returns the fixed value 0x8; what the value means is not known yet.
int CombatBlackboardMember_GetObjectSize()
{
    return 0x8;
}
}   // namespace f4m_1409bbb70

// @f4 0x1409bbb70
// CombatPathController::Init   combatpath.h:656
namespace f4m_1409bbb80 {
// Does nothing (an empty override or callback).
void CombatPathController_Init()
{
}
}   // namespace f4m_1409bbb80

// @f4 0x1409bbba0
// BSPathingNode::IsWaypointNode   bspathingnode.h:258
namespace f4m_1409bbbb0 {
struct Object_1409bbbb0
{
    uint32_t BSPathingNode_IsWaypointNode() const;

    uint8_t unk00[0x2B];
    uint8_t unkBits : 3; // 0x2B
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_1409bbbb0::BSPathingNode_IsWaypointNode() const
{
    return flag;
}
}   // namespace f4m_1409bbbb0

// @f4 0x1409bbbb0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::LoadObject   combatblackboard.inl:488
namespace f4m_1409bbbc0 {
void AITimer_LoadGame(void*, void*, void*);

void CombatBlackboardMember_LoadObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimer_LoadGame(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1409bbbc0

// @f4 0x1409bbbc0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::MergeObjects   combatblackboard.inl:470
namespace f4m_1409bbbd0 {
// src: reasoned name. Two floats compared by their sum.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name (one instance of a min-by-sum template; the first parameter is unused). Keeps in the first
// pair whichever of the two has the smaller sum.
void CombatBlackboardMember_MergeObjects(void* owner, FloatPair* pair, const FloatPair* other)
{
    const FloatPair* smaller = (pair->second + pair->first > other->second + other->first) ? other : pair;
    *pair = *smaller;
}
}   // namespace f4m_1409bbbd0

// @f4 0x1409bbbf0
// BGSMaterialType::QCanTunnel   bgsmaterialtype.h:67
namespace f4m_1409bbc00 {
struct Object_1409bbc00
{
    uint32_t BGSMaterialType_QCanTunnel() const;

    uint8_t unk00[0x7C];
    uint32_t unkBits : 2; // 0x7C
    uint32_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_1409bbc00::BGSMaterialType_QCanTunnel() const
{
    return flag;
}
}   // namespace f4m_1409bbc00

// @f4 0x1409bbc00
// CombatEventT<CombatPathTeleportEvent>::QEventID   combatevent.h:38
namespace f4m_1409bbc10 {
extern uint32_t CombatEventT_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_QEventID()
{
    return CombatEventT_uiEventID;
}
}   // namespace f4m_1409bbc10

// @f4 0x1409bbc10
// CombatTunnelPathController::QFlag   combattunnelpath.h:64
namespace f4m_1409bbc20 {
bool CombatTunnelPathController_QFlag(unsigned* flags, uint32_t mask)
{
    return (flags[16] & mask) != 0;
}
}   // namespace f4m_1409bbc20

// @f4 0x1409bbc20
// CombatPathStartedEvent::QPath   combatevents.h:114
namespace f4m_1409bbc30 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatPathStartedEvent_QPath(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_1409bbc30

// @f4 0x1409bbc30
// bhkCharacterController::QSupportLayer   bhkcharactercontroller.h:721
namespace f4m_1409bbc40 {
// src: reasoned name. An object with a uint32_t field at +0x420.
struct FieldHolder_u32_420 {
    char unk00[0x420];
    uint32_t field;  // 420
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t bhkCharacterController_QSupportLayer(const FieldHolder_u32_420* holder)
{
    return holder->field;
}
}   // namespace f4m_1409bbc40

// @f4 0x1409bbc40
// bhkCharacterController::QSupportMaterial   bhkcharactercontroller.h:719
namespace f4m_1409bbc50 {
// src: reasoned name. An object with a uint32_t field at +0x41c.
struct FieldHolder_u32_41c {
    char unk00[0x41c];
    uint32_t field;  // 41c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t bhkCharacterController_QSupportMaterial(const FieldHolder_u32_41c* holder)
{
    return holder->field;
}
}   // namespace f4m_1409bbc50

// @f4 0x1409bbc50
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimer>::SaveObject   combatblackboard.inl:479
namespace f4m_1409bbc60 {
void AITimer_SaveGame(void*, void*, void*);

void CombatBlackboardMember_SaveObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimer_SaveGame(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1409bbc60

// @f4 0x1409bbc60
// CombatPathingRequest::SetFlag   combatpathingrequest.h:89
namespace f4m_1409bbc70 {
// src: reasoned name. An object with a 32-bit flag word at +0x144.
class FlaggedObject144 {
public:
    void CombatPathingRequest_SetFlag(uint32_t mask, bool set);

    char unk000[0x144];
    uint32_t flags;  // 144
};

// Sets or clears the given flags.
void FlaggedObject144::CombatPathingRequest_SetFlag(uint32_t mask, bool set)
{
    if (set) {
        flags |= mask;
    } else {
        flags &= ~mask;
    }
}
}   // namespace f4m_1409bbc70

// @f4 0x1409bbc80
// CombatTunnelPathController::SetFlag   combattunnelpath.h:64
namespace f4m_1409bbc90 {
// An object with 32-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint32_t bits;

    void CombatTunnelPathController_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::CombatTunnelPathController_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_1409bbc90

// @f4 0x1409bbc90
// CombatPathingRequest::SetSearchType   combatpathingrequest.h:113
namespace f4m_1409bbca0 {
// src: reasoned name. The fields this function touches.
struct Record_1409bbca0 {
    char unk0[0x144];
    uint32_t flags;  // 144
};

// src: reasoned name. Stores the 2-bit value in the top bits of the flags.
void CombatPathingRequest_SetSearchType(Record_1409bbca0* record, uint32_t value)
{
    record->flags &= 0x3FFFFFFF;
    record->flags |= value << 30;
}
}   // namespace f4m_1409bbca0

// @f4 0x1409bbcb0
// CombatPathController::Shutdown   combatpath.h:661
namespace f4m_1409bbcc0 {
// Does nothing (an empty override or callback).
void CombatPathController_Shutdown()
{
}
}   // namespace f4m_1409bbcc0

// @f4 0x1409bbcc0
// CombatPathController::Start   combatpath.h:657
namespace f4m_1409bbcd0 {
// Does nothing (an empty override or callback).
void CombatPathController_Start()
{
}
}   // namespace f4m_1409bbcd0

// @f4 0x142a73520
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a73530 {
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
}   // namespace f4m_142a73530

// @f4 0x142a73550
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a73560 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a73560

// @f4 0x142a73560
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a73570 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a73570

// @f4 0x142a73570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a73580 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a73580

// @f4 0x142a73580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a73590 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a73590

// @f4 0x142a73590
// `dynamic initializer for 'CombatEventT<CombatPathStartedEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a735a0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID_2;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_2 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a735a0

// @f4 0x142a735b0
// `dynamic initializer for 'CombatEventT<CombatPathTeleportEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a735c0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a735c0

// @f4 0x142a735d0
// `dynamic initializer for 'CombatTunnelPathRestrictTimerKey''   combattunnelpath.cpp:45
namespace f4m_142a735e0 {
extern char DAT_142d10258;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatTunnelPathRestrictTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_2();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatTunnelPathRestrictTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatTunnelPathRestrictTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatTunnelPathRestrictTimerKey_f, &DAT_142d10258);
    CombatTunnelPathRestrictTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_2();
    CombatBlackboardManager_AddMember(manager, &CombatTunnelPathRestrictTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatTunnelPathRestrictTimerKey);
}
}   // namespace f4m_142a735e0

// @f4 0x142a73650
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a73660 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a73660

// @f4 0x142a73670
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a73680 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a73680

// @f4 0x142a73690
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a736a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a736a0

// @f4 0x142a736a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a736b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a736b0

// @f4 0x142a736c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a736d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a736d0

// @f4 0x142a736e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a736f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a736f0

// @f4 0x142a73700
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a73710 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a73710

// @f4 0x142a73720
// `anonymous namespace'::`dynamic initializer for 'registerCombatTunnelPathController''   combattunnelpath.cpp:50
namespace f4m_142a73730 {
extern unsigned char DAT_145a5d140[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatTunnelPathController();

void init_registerCombatTunnelPathController()
{
    AutoRegisterCombatObject_ctor(DAT_145a5d140);
    atexit_f(destroy_registerCombatTunnelPathController);
}
}   // namespace f4m_142a73730

// @f4 0x142a73740
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a73750 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5d164;
extern float DAT_145a5d168;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5d164 = fBS2HkScaleSC_f;
	DAT_145a5d168 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a73750

// @f4 0x142a73770
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a73780 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5d154;
extern float DAT_145a5d158;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5d154 = fHk2BSScaleSC;
	DAT_145a5d158 = fHk2BSScaleSC;
}
}   // namespace f4m_142a73780

// @f4 0x142bc5e60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5e70 {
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
void DestroyNiPtrArray_142bc5e70() {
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
}   // namespace f4m_142bc5e70

// @f4 0x142bc5ec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5ed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5ed0

// @f4 0x142bc5ed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5ee0

// @f4 0x142bc5ee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5ef0

// @f4 0x142bc5ef0
// `dynamic atexit destructor for 'CombatTunnelPathRestrictTimerKey''
namespace f4m_142bc5f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatTunnelPathRestrictTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatTunnelPathRestrictTimerKey() { CombatBlackboardMemberBase_dtor(&CombatTunnelPathRestrictTimerKey_f); }
}   // namespace f4m_142bc5f00

// @f4 0x142bc5f00
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatTunnelPathController''
namespace f4m_142bc5f10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d140;

void destroy_registerCombatTunnelPathController()
{
    DAT_145a5d140 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5f10
