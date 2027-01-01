#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <atomic>
#include "MemoryManager.h"
#include <cstdint>
#include "BSPathingLocation.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1411191f0
// CombatBehaviorStalk::LoadGame   combatbehaviorflankingmovement.cpp:1057
namespace f4m_141119200 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public CombatObject {
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorContextFlankingMovement)
class CombatBehaviorContextFlankingMovement;

// The action base of a behavior with a flanking-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Stalks the target.  src: PC_PDB_2019 CombatBehaviorStalk
class CombatBehaviorStalk : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    AITimer StalkTimer;
    NiPointer<CombatTrackTargetAimController> spAimController;
};

// Reads the stalk timer, the path and the aim controller from a save game.  src: PC_PDB_2019 0x141119200
void CombatBehaviorStalk::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    StalkTimer.LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatTrackTargetAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_141119200

// @f4 0x141119680
// CombatBehaviorFlankDistant::Update   combatbehaviorflankingmovement.cpp:1178
namespace f4m_141119690 {
struct ScrapStack;

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack* stack);

class UnknownObject_141119690
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t type;   // 14
    bool IsRanged() const { return type >= 1 && type <= 4; }
};

struct UnknownHolder_141119690
{
    UnknownObject_141119690* object;   // 00
};

bool CombatBehavior_CheckTargetChanged(UnknownHolder_141119690* holder);

void CombatBehaviorFlankDistant_Update(UnknownHolder_141119690* holder)
{
    holder->object->Unk05();
    if (holder->object->type == 6)
    {
        ScrapStack* stack = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else if (!holder->object->IsRanged() || CombatBehavior_CheckTargetChanged(holder))
    {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_141119690

// @f4 0x141119d20
// CombatBehaviorDistract::Update   combatbehaviorflankingmovement.cpp:1441
namespace f4m_141119d30 {
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The object CombatPath virtual slot 17 returns (the CombatPathT overrides return their pointer at +0x80).
class CombatPathRequestData {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    uint32_t uiUnknown30;
    uint32_t uiUnknown34;
    uint16_t usUnknown38;
    uint8_t ucUnknown3A;
    uint8_t ucFlags;            // +0x3b
    uint32_t uiUnknown3C;
    float fUnknown40;           // +0x40
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class NiPoint3;

class CombatPath : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void VirtualSlot08();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void VirtualSlot16();
    virtual CombatPathRequestData* VirtualSlot17();

    bool IsStateActive() const { return uiState >= 1 && uiState <= 4; }

    void Restart();

    uint32_t uiUnknown10;
    uint32_t uiState;           // +0x14
};

class CombatDisableAimController : public NiRefObject {
};

class CombatFlankingSearchData : public NiRefObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    uint32_t uiSide;            // +0x58, toggled between 0 and 1
};

class CombatBehaviorThread {
public:
    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimer {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fStartTime; }
    bool IsExpired() const { return GetElapsedTime() >= fDuration; }
    void Start(float afDuration) {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    float fStartTime;
    float fDuration;
};

namespace BSRandom {
    float Float0To1();
}

extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime;
extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax;
extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance;
extern SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance;

class CombatBehavior {
protected:
    bool CheckTargetChanged();
};

class CombatBehaviorAction : public CombatBehavior {
};

class CombatBehaviorContextFlankingMovement {
public:
    bool CheckShouldDistract() const;
};

template <class Context, class Base>
class CombatBehaviorContextChild : public Base {
public:
    Context* GetContext() const;
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction> {
};

class CombatBehaviorDistract : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Update();

    NiPointer<CombatPath> spPath;                             // +0x00
    NiPointer<CombatDisableAimController> spAimController;    // +0x08
    NiPointer<CombatFlankingSearchData> spSearchData;         // +0x10
    AITimer UpdateTimer;                                      // +0x18
};

// src: PC_PDB_2019 0x141119d30
void CombatBehaviorDistract::Update()
{
    spPath->Update();
    if (!spPath->IsStateActive() || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }
    float fpathDistance = 0.0f;
    if (spPath->uiState == 2) {
        if (UpdateTimer.GetElapsedTime() >= fCombatFlankingDistractUpdateTimeMax.uValue.f
            || (UpdateTimer.IsExpired() && spPath->GetPathDistance(fpathDistance) && !(fpathDistance >= fCombatFlankingDistractUpdateDistance.uValue.f))) {
            if (!GetContext()->CheckShouldDistract()) {
                CombatBehaviorController_pCurrentThread->Ascend();
                return;
            }
            spPath->Restart();
            UpdateTimer.Start(fCombatFlankingDistractUpdateTime.uValue.f);
            const float fChance = fCombatFlankingDistractSwitchDirectionChance.uValue.f;
            if (!(BSRandom::Float0To1() > fChance)) {
                spSearchData->uiSide = !spSearchData->uiSide;
                CombatPathRequestData* pRequest = spPath->VirtualSlot17();
                pRequest->ucFlags &= ~3;
                pRequest->fUnknown40 = FLT_MAX;
            }
        }
    }
}
}   // namespace f4m_141119d30

// @f4 0x14111a8e0
// CombatFlankingSearchData::CombatFlankingSearchData   combatbehaviorflankingmovement.cpp:267
namespace f4m_14111a8f0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}

    float x, y, z;
};

extern long NiRefObject_ms_uiObjects;          // live NiRefObject count
extern NiPoint3 NiPoint3_ZERO;      // NiPoint3 zero

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    CombatObjectBase() {}
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    CombatObjectT() {}
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    CombatObject() {}
};

class CombatFlankingSearchData : public CombatObject {
public:
    CombatFlankingSearchData(float afFlankDistance, float afRange);
    virtual void* DeleteThis(uint32_t flags);

    NiPoint3 StartLocation;     // 0x10
    NiPoint3 GoalLocation;      // 0x1c
    NiPoint3 StartDirection;    // 0x28
    NiPoint3 ChosenLocation;    // 0x34
    float fStartAngle;          // 0x40
    float fGoalAngle;           // 0x44
    float fCurrentAngle;        // 0x48
    float fStartDistance;       // 0x4c
    float fFlankDistance;       // 0x50
    float fRange;               // 0x54
    uint32_t uiDirection;       // 0x58
};

// src: PC_PDB_2019 0x14111a8f0
CombatFlankingSearchData::CombatFlankingSearchData(float afFlankDistance, float afRange)
    : StartLocation(NiPoint3_ZERO),
      GoalLocation(NiPoint3_ZERO),
      StartDirection(NiPoint3_ZERO),
      ChosenLocation(NiPoint3_ZERO),
      fStartAngle(0.0f),
      fGoalAngle(0.0f),
      fCurrentAngle(0.0f),
      fStartDistance(0.0f),
      fFlankDistance(afFlankDistance),
      fRange(afRange),
      uiDirection(0)
{
}
}   // namespace f4m_14111a8f0

// @f4 0x14111af20
// CombatPathingSearchPolicyFlank::GetNodeKey   combatbehaviorflankingmovement.cpp:433
namespace f4m_14111af30 {
struct Inner_14111af30
{
    char pad000[0x30];
    void* ptr30;            // 0x30
    uint16_t id38;          // 0x38
    char pad03a[0x48 - 0x3a];
    uint32_t flags48;       // 0x48
    char pad04c[0x50 - 0x4c];
    void* ptr50;            // 0x50
};

struct Holder_14111af30
{
    char pad000[0x58];
    uint32_t fallback58;    // 0x58
};

struct Owner_14111af30
{
    char pad000[0x118];
    Inner_14111af30* inner; // 0x118
};

struct Context_14111af30
{
    Owner_14111af30* owner;     // 0x00
    char pad008[0x10];
    Holder_14111af30* holder;   // 0x18
};

struct Position_14111af30
{
    char pad000[0x10];
    float x;                // 0x10
    float y;                // 0x14
};

uint32_t CombatPathingSearchPolicyFlank_GetNodeKey(Context_14111af30* context, const Position_14111af30* pos)
{
    Inner_14111af30* inner = context->owner->inner;
    uint32_t low;
    if (inner)
    {
        if (inner->ptr50 && !inner->ptr30 && inner->id38 == 0xffff)
            low = 0xf;
        else
            low = inner->flags48 & 0xf;
    }
    else
        low = context->holder->fallback58;
    int y = (int)pos->y;
    int x = (int)pos->x;
    return ((uint32_t)(x << 18) & 0xfffc0000) | (((uint32_t)y & 0x3fff) << 4) | low;
}
}   // namespace f4m_14111af30

// @f4 0x14111c180
// CombatPathingSearchPolicyFlank::CalculateCost   combatbehaviorflankingmovement.cpp:670
namespace f4m_14111c190 {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

class CombatNavmeshSearchNode {
public:
    const NiPoint3& GetPosition() const { return location.point; }

private:
    BSFastNavmeshTriLocation location;
    float cost;
    unsigned short index;
    unsigned char edge;
    unsigned char flags;
};

template <class Node, class Edge> class AStarNode {
public:
    uint64_t GetKey() const { return key; }

private:
    float cost;
    float heuristic;
    Node node;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** previous;
    AStarNode* next;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

class CombatNavmeshSearch {
public:
    const CombatAStarNode* GetFallbackNode() const { return fallbackNode; }

private:
    unsigned char searchState[0x118];
    const CombatAStarNode* fallbackNode;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }
};

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value> class BSTHashMap {
    typedef BSTScatterTableEntry<Key, Value> Entry;

public:
    bool Get(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = Find(key, hash);
        const bool found = entry != nullptr;
        if (found && &entry->value != &value)
            value = entry->value;
        return found;
    }

private:
    const Entry* Find(const Key& key, unsigned int hash) const
    {
        const Entry* found = nullptr;
        const Entry* table = entries;
        if (table) {
            const Entry* entry = &table[hash & (size - 1)];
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

    unsigned int tableFlags;
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    unsigned int allocatorState;
    Entry* entries;
};

class CombatPathingRequest;
class CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& source, const CombatNavmeshSearchNode& destination,
                        const BSFastNavmeshEdgeHandle& edge, float distance) const;

protected:
    CombatNavmeshSearch* search;
    CombatPathingRequest* request;
    uint8_t traversalFlags[8];
};

class CombatFlankingSearchData;
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& source, const CombatNavmeshSearchNode& destination,
                        const BSFastNavmeshEdgeHandle& edge, float distance);

private:
    CombatFlankingSearchData* flankingData;
    unsigned char flankingState[0x10];
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>> visitedLocations;
};

extern "C" const float DAT_14371f4a8;
extern "C" const float DAT_14371f4c0;
extern "C" const float DAT_14371f4d8;
extern "C" const float DAT_142c48d60;

struct FlankGridKey {
    unsigned int tier : 4;
    unsigned int y : 14;
    unsigned int x : 14;

    unsigned int GetWord() const
    {
        unsigned int word;
        static_assert(sizeof(word) == sizeof(FlankGridKey), "flank grid key is one word");
        memcpy(&word, this, sizeof(word));
        return word;
    }
};

// src: PC_PDB_2019 0x14111c190
float CombatPathingSearchPolicyFlank::CalculateCost(const CombatNavmeshSearchNode& source,
                                                   const CombatNavmeshSearchNode& destination,
                                                   const BSFastNavmeshEdgeHandle& edge, float distance)
{
    float cost = CombatPathingSearchPolicyStandard::CalculateCost(source, destination, edge, distance);
    const unsigned int tier = static_cast<unsigned int>(search->GetFallbackNode()->GetKey()) & 0xf;
    const unsigned int scaledTier = tier / 2;
    if (scaledTier != 0)
        cost *= ((scaledTier + 1) / 2) * DAT_14371f4a8;

    const float inverseGridSize = DAT_142c48d60 / DAT_14371f4d8;
    const NiPoint3& position = destination.GetPosition();
    const unsigned int x = static_cast<int>(inverseGridSize * position.x);
    const unsigned int y = static_cast<int>(inverseGridSize * position.y);
    const FlankGridKey gridKey = {tier, y, x};
    const unsigned int key = gridKey.GetWord();
    BSTTuple<unsigned char, bool> visits;
    if (visitedLocations.Get(key, visits) && visits.first != 0)
        cost *= ((visits.first + 1) / 2) * DAT_14371f4c0;
    return cost;
}
}   // namespace f4m_14111c190

// @f4 0x14111c830
// CombatPathingSearchPolicyFlank::operator=   combatbehaviorflankingmovement.cpp:766
namespace f4m_14111c840 {
// src: PC_PDB_2019 0x14111c840 (declaration types; members are read and written at byte offsets)

void BSTHashMapBase_CopyTo(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyFlank_op_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(self) = *(uint64_t*)(a1);
    *(uint64_t*)(self + 0x8) = *(uint64_t*)(a1 + 0x8);
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint64_t*)(self + 0x20);
    t1 = *(uint64_t*)(a1 + 0x20);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x20) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x18);
    t4 = *(uint64_t*)(a1 + 0x18);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x18) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    BSTHashMapBase_CopyTo((a1 + 0x28), (self + 0x28));
}
}   // namespace f4m_14111c840

// @f4 0x14111d6d0
// <lambda_600aafb83368a0bdf5bae2906e982b0d>::operator()   combatsharedpath.inl:260
namespace f4m_14111d6e0 {
struct Object_14111d6e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14111d6e0 handleRef;
};

struct PathSource_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14111d6e0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14111d6e0 {
    Params_14111d6e0* params;
};

struct __declspec(align(16)) ReferenceHolder_14111d6e0 {
    Reference_14111d6e0* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_14111d6e0** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_14111d6e0* reference, const void* points);

static inline const void* PointsOrNull_14111d6e0(const PathSource_14111d6e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14111d6e0(const Filter_14111d6e0* self, Reference_14111d6e0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_14111d6e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14111d6e0
int lambda_600aafb8_op_call(Filter_14111d6e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14111d6e0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_14111d6e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14111d6e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14111d6e0

// @f4 0x14111d7a0
// <lambda_5e0c38323293c18675ab2fb38a7abd9e>::operator()   combatsharedpath.inl:260
namespace f4m_14111d7b0 {
struct Reference_14111d6e0;
struct Reference_140853bf0;

struct Object_14111d7b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14111d7b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14111d7b0 handleRef;
};

struct PathSource_14111d7b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14111d7b0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14111d7b0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14111d7b0 {
    Params_14111d7b0* params;
};

struct __declspec(align(16)) ReferenceHolder_14111d7b0 {
    Reference_14111d7b0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_14111d6e0**);
float CombatUtilities_CalculateDistanceSquared(Reference_14111d6e0*,const void*);

static inline const void* PointsOrNull_14111d7b0(const PathSource_14111d7b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14111d7b0(const Filter_14111d7b0* self, Reference_14111d7b0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_14111d6e0*)((Reference_140853bf0*)reference), PointsOrNull_14111d7b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14111d7b0
int lambda_5e0c3832_op_call(Filter_14111d7b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14111d7b0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_14111d6e0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_14111d7b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14111d7b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14111d7b0

// @f4 0x14111de90
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_5e0c38323293c18675ab2fb38a7abd9e> >   bstarray.h:614
namespace f4m_14111dea0 {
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
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_14111dea0

// @f4 0x14111e0a0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_600aafb83368a0bdf5bae2906e982b0d> >   bstarray.h:614
namespace f4m_14111e0b0 {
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
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor &visit,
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
}   // namespace f4m_14111e0b0

// @f4 0x14111f540
// Find<BSFastNavmeshEdgeHandle,<lambda_ee5bc0ed227472b6e00ebfca5c6f694d>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14111f550 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14111f550(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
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
}   // namespace f4m_14111f550

// @f4 0x1411206e0
// AutoRegisterCombatObject<CombatFlankingSearchData>::AutoRegisterCombatObject<CombatFlankingSearchData>   combatobject.h:106
namespace f4m_1411206f0 {
// AutoRegisterCombatObject<CombatFlankingSearchData>: registers a combat object
// type with the combat object factory. The registration object becomes the
// creator of its own type, keyed by the type's class type.  src: PDB 1.10.155

extern const char DAT_142d6b9e0[];    // "CombatFlankingSearch"
extern const unsigned char DAT_142d6ba20[];  // vtable of the registration base class  src: PDB 1.10.155
extern const unsigned char DAT_142d6ba60[];  // vtable of the registered creator  src: PDB 1.10.155
extern unsigned int DAT_145ad9360;    // cached class type of CombatFlankingSearch  src: PDB 1.10.155
extern unsigned int DAT_145ad9364;    // guard of the cached class type  src: PDB 1.10.155

unsigned int CombatObjectBase_GenerateClassType(const char* name);  // CombatObjectBase::GenerateClassType
void* BSTSingletonImplicit_QInstance_2();                         // BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance
void BSCRC32_GenerateCRC_2(unsigned int* crc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC

// One entry of the factory's scatter table: key, creator, chain link.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager: capacity, free count and the entry block.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager; its scatter table sits behind the manager's header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that keeps the value an overwritten bucket held.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool BSTScatterTableKernel_SetAt(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void BSTScatterTableBase_Rehash(FactoryScatterTable* table);                   // Rehash

void* AutoRegisterCombatObject_ctor_13(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    // Class types are generated once and cached.
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        classType = CombatObjectBase_GenerateClassType(DAT_142d6b9e0);
        DAT_145ad9360 = classType;
    }
    else
    {
        classType = DAT_145ad9360;
    }

    key = classType;
    value = self;
    *(void**)self = (void*)DAT_142d6ba20;

    manager = (FactoryManager*)BSTSingletonImplicit_QInstance_2();
    table = &manager->factories;
    BSCRC32_GenerateCRC_2(&crc, classType, 0);
    hash = crc;

    entries = table->entries;
    // Insert the pair, growing the table until a free bucket takes it.
    while (!BSTScatterTableKernel_SetAt(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        BSTScatterTableBase_Rehash(table);
        entries = table->entries;
    }

    *(void**)self = (void*)DAT_142d6ba60;
    return self;
}
}   // namespace f4m_1411206f0

// @f4 0x141121e20
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolic   combatpathbuilder.inl:203
namespace f4m_141121e30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

extern "C" uint8_t DAT_14374dd40[];
extern "C" unsigned char DAT_142d6dda8[];
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);
void* CombatPathingSearchPolicyTunnel_Setup(Object2*, void*);

struct Object2
{
    void* __restrict m0;
    void* m8;
    int m10;
    uint8_t m14;
    uint8_t pad15[0x3];
    void* m18;
    void* m20;
    bool pad28[0xc];
    uint32_t m3c;
    void* m34;
    void* __restrict m40;
    char pad48[0x8];
    void* m50;
    int32_t m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual bool vf8(void*);
};

struct Object4
{
    bool pad0[0x170];
    Object3* m170;
};

struct Object
{
    void* vftable;
    char pad8[0x168];
    Object3* m170;
    bool pad178[0x50];
    int m1c8;
    int8_t pad1cc[0x4];
    Object4* m1d0;
    uint8_t pad1d8[0x20u];
    void* m1f8;
    Object2 m200;
};

void* CombatNavmeshSearchT_ctor(Object* __restrict apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    Object2* sub;
    apArg1->m1f8 = 0;
    sub = &apArg1->m200;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 65536;
    (&sub->m14)[0] = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    *(uint64_t*)((uint8_t*)sub + 0x34) = 0;
    *(uint32_t*)((uint8_t*)sub + 0x3c) = 0;
    sub->m50 = 0;
    (&sub->m40)[0] = DAT_14374dd40;
    sub->m58 = 0;
    sub->m5c = 0;
    apArg1->vftable = DAT_142d6dda8;
    if (!((apArg1->m170)->vf8(apArg1)))
    {
        apArg1->m1c8 = 2;
    }
    (&apArg1->m1d0)[0] = (Object4*)(apArg1);
    auto t1 = apArg1->m170;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1d0, ((((t1)))));
    CombatPathingSearchPolicyTunnel_Setup(sub, apArg1);
    return apArg1;
}
}   // namespace f4m_141121e30

// @f4 0x141121ef0
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>   combatpathbuilder.inl:203
namespace f4m_141121f00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x168];
    Object3* __restrict m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4];
    void* m1d0;
    uint8_t pad1d8[0x20];
    void* m1f8;
    unsigned char m200;
};

struct Object2
{
    Object4* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    Object7* m18;
    void* m20;
    int8_t pad28[0xc];
    int m3c;
    void* __restrict m34;
    void* __restrict m40;
    uint8_t pad48[0x8];
    void* m50;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    uint8_t pad0[0x168];
    Object6* __restrict m168;
    Object5* m170;
};

struct Object5
{
    uint8_t pad0[0x58];
    unsigned char m58;
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object7
{
    uint8_t pad0[0x44];
    float m44;
};

extern float DAT_14371f6a0;
extern unsigned char DAT_142d6dd48[];
extern unsigned char DAT_14374dd40[];
void* CombatFlankingSearchData_Setup(void*, void*, void*);
void* CombatPathingSearchPolicyFlank_Setup(Object2*, void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);

void* CombatNavmeshSearchT_ctor_2(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1f8 = 0;
    Object2* sub = (Object2*)&apArg1->m200;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0x10000;
    (&sub->m14)[0] = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    *(uint64_t*)((uint8_t*)sub + 0x34) = 0;
    *(uint32_t*)((uint8_t*)sub + 0x3c) = 0;
    sub->m40 = DAT_14374dd40;
    sub->m50 = 0;
    apArg1->m0 = DAT_142d6dd48;
    unsigned char result2 = ((apArg1->m170))->vf8(apArg1);
    if (result2 == 0)
    {
        (&apArg1->m1c8)[0] = 2;
    }
    apArg1->m1d0 = apArg1;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1d0, (&apArg1->m170)[0]);
    CombatPathingSearchPolicyFlank_Setup(sub, apArg1);
    {
      auto t1 = sub->m18;
      CombatFlankingSearchData_Setup(t1, &sub->m0->m168->m18, &sub->m0->m170->m58);
    }
    CombatPathingSearchPolicyFlank_Setup(sub, apArg1);
    (&sub->m18->m44)[0] = DAT_14371f6a0;
    return apArg1;
}
}   // namespace f4m_141121f00

// @f4 0x141122190
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSea   combatpathbuilder.inl:203
namespace f4m_1411221a0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <typename T, typename Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSPathingSolution {
    uint8_t pad0[0xad];
    bool fieldAD;
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual bool Validate(CombatNavmeshSearch* search);

    uint8_t pad8[0x08];
    NiPoint3 pos1;
    uint8_t pad1C[0x3c];
    NiPoint3 pos2;
};

class CombatPathBuilder {
public:
    uint8_t pad0[0x10];
    BSPathingSolution* spSolution;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& request);
};

class CombatNavmeshSearch {
public:
    uint8_t pad8[0x160];
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    const CombatPathingRequest& GetRequest() const { return *spRequest.pPtr; }
    uint8_t pad178[0x50];
    uint32_t eStatus;
    uint32_t pad1CC;

    CombatNavmeshSearch(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void Unused();
};

class CombatPathingGoalPolicyFlankDistant {
public:
    CombatNavmeshSearch* pSearch;
    NiPoint3 pos1;
    NiPoint3 pos2;
    uint64_t pad20;

    CombatPathingGoalPolicyFlankDistant() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* search) {
        pSearch = search;
        CombatPathingRequest* req = search->spRequest.pPtr;
        pos1 = req->pos1;
        pos2 = req->pos2;
        search->pBuilder->spSolution->fieldAD = true;
    }
};

class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* pSearch;
    void* field8;
    uint32_t field10;
    bool field14;
    uint8_t pad15[3];

    CombatPathingSearchPolicyStandard()
        : pSearch(0), field8(0), field10(0x10000), field14(false) {}

    void Setup(CombatNavmeshSearch* search);
};

template <typename BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float tunnelCost;
    bool flag1C;
    uint8_t pad1D[3];

    CombatPathingSearchPolicyTunnel() : tunnelCost(0.0f), flag1C(false) {}

    void Setup(CombatNavmeshSearch* search) {
        BasePolicy::Setup(search);
        const CombatPathingRequest& req = this->pSearch->GetRequest();
        tunnelCost = CombatTunnelPathController::CalculateTunnelCost(req);
        flag1C = false;
    }
};

template <typename GoalPolicy, typename SearchPolicy>
class CombatNavmeshSearchT
    : public CombatNavmeshSearch,
      public GoalPolicy,
      public SearchPolicy {
public:
    // src: PC_PDB_2019 0x1411221a0
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void Unused();
};

template <>
CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlankDistant,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest.pPtr->Validate(this)) {
        eStatus = 2;
    }
    CombatPathingGoalPolicyFlankDistant::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace f4m_1411221a0

// @f4 0x141122280
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_141122290 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};
class CombatNavmeshSearch;
class BSPathingRequest;
struct Point3 {
    float x, y, z;
};

class CombatPathingRequest {
public:
    // Slot names from the vtable symbols (CopyTo, UpdateRequest, and the CombatPathingRequestGeneric
    // SetupSearch overrides in slot 8). Slots 1, 3-6 are placeholders.
    virtual ~CombatPathingRequest();
    virtual void Slot1();
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);

    unsigned __int64 uiUnknown08;   // meaning unknown
    Point3 vUnknown10;              // meaning unknown
    unsigned int uiUnknown1C;       // meaning unknown
    unsigned __int64 uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // meaning unknown
    unsigned __int64 uiUnknown40, uiUnknown48, uiUnknown50;                // meaning unknown
    Point3 vUnknown58;              // meaning unknown
};

// Layout unknown; only the flag at +AD is written here.
class BSPathingSolution {
public:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0;
    unsigned int uiUnknownA8;
    unsigned char ucUnknownAC;
    unsigned char ucUnknownAD;      // meaning unknown (set to 1)
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

// Field names and offsets are from the PDB.
class CombatPathBuilder : public IPathBuilder {
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +08
    BSTSmartPointer<BSPathingSolution> spSolution;     // +10
};

// Size 0x1D0 is from the PDB (offset of the goal policy base); most members are unknown.
class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder,
                        const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160;
    CombatPathBuilder* pBuilder;                       // +168 (the constructor stores apBuilder here)
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +170 (inferred from use)
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    unsigned int uiUnknown1C8;                         // +1C8 meaning unknown (set to 2)
    unsigned int uiUnknown1CC;
};

// Size 0x28 from the PDB base offsets (0x1D0 to 0x1F8).
class CombatPathingGoalPolicyFlankDistant {
public:
    CombatPathingGoalPolicyFlankDistant() : pSearch(0) {}
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        const CombatPathingRequest& rRequest = *apSearch->spRequest;
        vUnknown08 = rRequest.vUnknown10;
        vUnknown14 = rRequest.vUnknown58;
        apSearch->pBuilder->spSolution->ucUnknownAD = 1;
    }
    CombatNavmeshSearch* pSearch;
    Point3 vUnknown08;              // meaning unknown
    Point3 vUnknown14;              // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bUnknown10(false), bLargeCreature(false), bUnknown12(true), bUnknown13(false),
          bUnknown14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    // Names from what Setup stores (guesses): +00 the search, +08 its request, +11 GetLargeCreature.
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bUnknown10;                // meaning unknown
    bool bLargeCreature;
    bool bUnknown12, bUnknown13, bUnknown14;   // request flag bits, meaning unknown
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
};

// src: PC_PDB_2019 0x141122290
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::
CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->SetupSearch(this))
        uiUnknown1C8 = 2;
    CombatPathingGoalPolicyFlankDistant::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace f4m_141122290

// @f4 0x141124160
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCo   combatblackboard.inl:580
namespace f4m_141124170 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_141124170

// @f4 0x14112e940
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112e950 {
struct MainObject;

struct VTableObject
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
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void CombatNavmeshSearchT_FinishSearch();
};

void MainObject::CombatNavmeshSearchT_FinishSearch()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e950

// @f4 0x14112e990
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112e9a0 {
struct MainObject;

struct VTableObject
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
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void CombatNavmeshSearchT_FinishSearch_2();
};

void MainObject::CombatNavmeshSearchT_FinishSearch_2()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e9a0

// @f4 0x14112e9e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112e9f0 {
class OuterObject;

class PolymorphicObject
{
public:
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
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void CombatNavmeshSearchT_FinishSearch_3();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::CombatNavmeshSearchT_FinishSearch_3()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e9f0

// @f4 0x14112ea30
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112ea40 {
class OuterObject;

class PolymorphicObject
{
public:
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
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void CombatNavmeshSearchT_FinishSearch_4();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::CombatNavmeshSearchT_FinishSearch_4()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112ea40

// @f4 0x14112fe00
// CombatFlankingSearchData::GetClassType   combatbehaviorflankingmovement.cpp:244
namespace f4m_14112fe10 {
// The registered class id and the one-time initialization guard.
extern uint32_t DAT_145ad9360;
extern uint32_t DAT_145ad9364;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetClassType()
{
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        DAT_145ad9360 = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return DAT_145ad9360;
}
}   // namespace f4m_14112fe10

// @f4 0x141130070
// CombatPathingGoalPolicyDistract::GetGoalLocation   combatbehaviorflankingmovement.cpp:1231
namespace f4m_141130080 {
// src: REASONED copies three fields from the referenced object into the output.
bool CopyThreeDwordsFromPointerAt28(const uint32_t* const* fields, uint32_t* dest) {
    const uint32_t* values = fields[5];
    dest[0] = values[13];
    dest[1] = values[14];
    dest[2] = values[15];
    return true;
}
}   // namespace f4m_141130080

// @f4 0x1411331f0
// CombatFlankingSearchData::GetObjectType   combatbehaviorflankingmovement.cpp:243
namespace f4m_141133200 {
// The registered class id and the one-time initialization guard.
extern uint32_t DAT_145ad9360;
extern uint32_t DAT_145ad9364;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetObjectType()
{
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        DAT_145ad9360 = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return DAT_145ad9360;
}
}   // namespace f4m_141133200

// @f4 0x141134520
// CombatPathingGoalPolicyFlank::IsGoal   combatbehaviorflankingmovement.cpp:348
namespace f4m_141134530 {
extern "C" bool CombatPathingGoalPolicyFindTargetLocation_IsGoal(void* self);

struct Cls_141134530 {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    void* ptr30;
};

struct Cls_141134530_aux {
    uint8_t unk00[0x68];
    uint32_t field68;
};

struct Cls_141134530_vt {
    uint8_t unk00[0x118];
    void* ptr118;
};

struct Cls_141134530_118 {
    uint8_t unk00[0x48];
    uint32_t field48;
};

struct Cls_141134530_58 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" uint32_t CombatPathingGoalPolicyFlank_IsGoal(Cls_141134530* self)
{
    uint32_t result = 0;
    void* p = self->ptr28;
    if (p != nullptr) {
        if (static_cast<Cls_141134530_aux*>(p)->field68 == 3) {
            result = 1;
        }
    } else {
        result = CombatPathingGoalPolicyFindTargetLocation_IsGoal(self) ? 1U : 0U;
    }
    if (result == 1) {
        Cls_141134530_vt* vt = static_cast<Cls_141134530_vt*>(self->vtable);
        Cls_141134530_58* r = static_cast<Cls_141134530_58*>(self->ptr30);
        Cls_141134530_118* q = static_cast<Cls_141134530_118*>(vt->ptr118);
        uint32_t v = q->field48 & 0xF;
        r->field58 = v;
    }
    return result;
}
}   // namespace f4m_141134530

// @f4 0x141134580
// CombatPathingGoalPolicyFlankDistant::IsGoal   combatbehaviorflankingmovement.cpp:1107
namespace f4m_141134590 {
struct BSFastNavmeshTriHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;
    uint32_t iLocationState;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

class CombatPathingGoalPolicy
{
public:
    uint64_t unk00;
};

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fFlankDistance;
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x141134590
bool CombatPathingGoalPolicyFlankDistant::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    NiPoint3 delta;
    delta.x = arNode.Position.x - GoalLocation.x;
    delta.y = arNode.Position.y - GoalLocation.y;
    delta.z = arNode.Position.z - GoalLocation.z;
    float distanceSq = delta.x * delta.x;
    distanceSq += delta.y * delta.y;
    distanceSq += delta.z * delta.z;
    bool result = false;
    __assume(distanceSq == distanceSq);
    if (distanceSq > fFlankDistance * fFlankDistance)
    {
        NiPoint3 direction;
        direction.x = StartLocation.x - GoalLocation.x;
        direction.z = StartLocation.z - GoalLocation.z;
        direction.y = StartLocation.y - GoalLocation.y;
        delta.y *= direction.y;
        delta.x *= direction.x;
        delta.z *= direction.z;
        if (!(delta.y + delta.x + delta.z >= 0.0f))
            result = true;
    }
    return result;
}
}   // namespace f4m_141134590

// @f4 0x141134750
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_141134760 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_141134760(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_141134760, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_141134760(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141134760

// @f4 0x141134810
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_141134820 {
// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141134820

// @f4 0x141136570
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_141136580 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_141136580

// @f4 0x141138080
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::Search   combatpathbuilder.inl:305
namespace f4m_141138090 {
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

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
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

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    DistractTarget* pTarget;
    DistractHelper* pHelper;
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

// src: PC_PDB_2019 0x141138090
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::Search()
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
                NiPoint3 goalLocation = this->pTarget->Location;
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace f4m_141138090

// @f4 0x141138340
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::Search   combatpathbuilder.inl:305
namespace f4m_141138350 {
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

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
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

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    DistractTarget* pTarget;
    DistractHelper* pHelper;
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

// src: PC_PDB_2019 0x141138350
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >::Search()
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
                NiPoint3 goalLocation = this->pTarget->Location;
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace f4m_141138350

// @f4 0x141138c20
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_141138c30 {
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

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFlankDistant {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

// src: PC_PDB_2019 0x141138c30
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
}   // namespace f4m_141138c30

// @f4 0x141138d90
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_141138da0 {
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

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFlankDistant {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

// src: PC_PDB_2019 0x141138da0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
}   // namespace f4m_141138da0

// @f4 0x1411396f0
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::Setup   combattunnelpath.inl:20
namespace f4m_141139700 {
// src: PC_PDB_2019 0x141139700 (declaration types; members are read and written at byte offsets)

extern float DAT_14371f6a0;
float CombatTunnelPathController_CalculateTunnelCost(uint8_t*);
void CombatFlankingSearchData_Setup(uint8_t*, uint8_t*, uint8_t*);
void CombatPathingSearchPolicyFlank_Setup(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyTunnel_Setup(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    float r2;
    CombatPathingSearchPolicyFlank_Setup(self, a1);
    CombatFlankingSearchData_Setup((uint8_t*)*(uint64_t*)(self + 0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x168) + (uint64_t)0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x170) + (uint64_t)0x58));
    CombatPathingSearchPolicyFlank_Setup(self, a1);
    *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x44) = DAT_14371f6a0;
    t0 = *(uint64_t*)(self);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x170);
    r2 = CombatTunnelPathController_CalculateTunnelCost((uint8_t*)t1);
    *(uint8_t*)(self + 0x5c) = (uint8_t)0x0;
    *(float*)(self + 0x58) = r2;
}
}   // namespace f4m_141139700

// @f4 0x1411397b0
// CombatPathingSearchPolicyDistract::Setup   combatbehaviorflankingmovement.cpp:1282
namespace f4m_1411397c0 {
extern "C" void CombatPathingSearchPolicyFlank_Setup(void* self, void* arg);
extern "C" void CombatFlankingSearchData_Setup(void* a, void* b, void* c);
extern "C" float DAT_14371f6a0;

struct Cls_1411397c0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void CombatPathingSearchPolicyDistract_Setup(Cls_1411397c0* self, void* arg)
{
    CombatPathingSearchPolicyFlank_Setup(self, arg);
    void* v0 = self->unk00;
    void* v18 = self->unk18;
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x170);
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x168);
    rdx = reinterpret_cast<uint8_t*>(rdx) + 0x18;
    r8 = reinterpret_cast<uint8_t*>(r8) + 0x58;
    CombatFlankingSearchData_Setup(v18, rdx, r8);
    CombatPathingSearchPolicyFlank_Setup(self, arg);
    void* rax = self->unk18;
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0x44) = DAT_14371f6a0;
}
}   // namespace f4m_1411397c0
