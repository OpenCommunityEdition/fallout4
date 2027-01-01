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
