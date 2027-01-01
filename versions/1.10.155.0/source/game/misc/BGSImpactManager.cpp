#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140d19070
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d19080 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d19080

// @f4 0x140d190c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d190d0 {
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
}   // namespace f4m_140d190d0

// @f4 0x140d19250
// BGSImpactManager::SoundHandlePool::PlayInstance   bgsimpactmanager.cpp:1094
namespace f4m_140d19260 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct NiPoint3_140d19260
{
    float x, y, z;
    NiPoint3_140d19260() {}
    NiPoint3_140d19260(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_140d19260 operator-(const NiPoint3_140d19260& other) const { return NiPoint3_140d19260(x - other.x, y - other.y, z - other.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct Source_140d19260;
struct Extra_140d19260;

// One playback slot: last use time and the distance score of its current source.
struct Slot_140d19260
{
    void* handle;                            // 0x00
    uint64_t lastUsed;                       // 0x08
    float score;                             // 0x10
    char pad14[4];

    bool BSSoundHandle_IsValid();                    // is the slot busy
    void BSSoundHandle_Stop();                    // stop the current source
    void PlayOneShot_f(Source_140d19260* source, const NiPoint3_140d19260* position, Extra_140d19260* extra, bool immediate);
};

struct Listener_140d19260
{
    const NiPoint3_140d19260* BSAudioManager_GetListenerPosition();   // listener position
};
Listener_140d19260* BSAudioManager_QInstance();

bool ImpactSoundDistanceTest(Source_140d19260* source, const NiPoint3_140d19260* position);
float BGSSoundDescriptorForm_GetMaxAudibleDistance(Source_140d19260* source);  // falloff distance

extern float DAT_142c48d60;                  // minimum falloff distance

struct SlotPool_140d19260
{
    Slot_140d19260* slots;                   // 0x00
    char pad08[8];
    uint32_t count;                          // 0x10

    bool BGSImpactManager_SoundHandlePool_PlayInstance(Source_140d19260* source, const NiPoint3_140d19260* position, Extra_140d19260* extra);
};

// Assigns the source to a free slot, or steals the oldest slot whose source scores worse.
bool SlotPool_140d19260::BGSImpactManager_SoundHandlePool_PlayInstance(Source_140d19260* source, const NiPoint3_140d19260* position, Extra_140d19260* extra)
{
    if (!source || !ImpactSoundDistanceTest(source, position))
        return false;
    Slot_140d19260* best = 0;
    NiPoint3_140d19260 listener = *BSAudioManager_QInstance()->BSAudioManager_GetListenerPosition();
    float dy = listener.y - position->y;
    float dx = listener.x - position->x;
    float dz = listener.z - position->z;
    float score = dx * dx + dy * dy + dz * dz;
    float falloff = BGSSoundDescriptorForm_GetMaxAudibleDistance(source);
    if (!(falloff > DAT_142c48d60))
        falloff = DAT_142c48d60;
    score /= falloff * falloff;
    for (uint32_t i = 0; i < count; ++i)
    {
        Slot_140d19260* data = slots;
        if (!data[i].BSSoundHandle_IsValid())
        {
            best = &slots[i];
            break;
        }
        Slot_140d19260* slot = &slots[i];
        if (!(score >= slot->score) && (!best || best->lastUsed > slot->lastUsed))
            best = slot;
    }
    if (best)
    {
        best->lastUsed = GetTickCount64();
        best->score = score;
        best->BSSoundHandle_Stop();
        best->PlayOneShot_f(source, position, extra, false);
    }
    return true;
}
}   // namespace f4m_140d19260

// @f4 0x140d19f10
// BGSImpactManager::PlayImpactDataSounds   bgsimpactmanager.cpp:654
namespace f4m_140d19f20 {
struct BGSSoundDescriptorForm; // src: PDB 1.10.155
struct NiAVObject; // src: PDB 1.10.155

struct BSSoundHandle // src: PDB 1.10.155
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;

    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
};

struct BGSImpactData // src: PDB 1.10.155
{
    char reserved[0x78];
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
};

extern bool PlayOneShot_f(BSSoundHandle*, BGSSoundDescriptorForm*, const NiPoint3&, NiAVObject*, bool);
extern bool BGSImpactManager_SoundHandlePool_PlayInstance(void*, BGSSoundDescriptorForm*, const NiPoint3&, NiAVObject*);

struct BGSImpactManager
{
    struct SoundHandlePool; // src: PDB 1.10.155

    struct ImpactSoundData // src: PDB 1.10.155
    {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        NiAVObject* pObjectToFollow;
        BSSoundHandle* pSoundHandle1;
        BSSoundHandle* pSoundHandle2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bLowPriority;
        SoundHandlePool* pPool;
    };

    struct ImpactSoundDebugData // src: PDB 1.10.155
    {
    };

    bool PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD); // src: PC_PDB_2019 0x140d19f20
};

bool BGSImpactManager::PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD)
{
    BSSoundHandle* pSoundHandle1 = arSD.pSoundHandle1;
    SoundHandlePool* pPool = arSD.pPool;
    BSSoundHandle tempSoundHandle;
    BSSoundHandle* pHandle1 = &tempSoundHandle;
    BSSoundHandle* pHandle2 = &tempSoundHandle;
    if (pSoundHandle1 != nullptr)
        pHandle1 = pSoundHandle1;
    if (arSD.pSoundHandle2 != nullptr)
        pHandle2 = arSD.pSoundHandle2;
    bool sound1Played = false;
    bool result;

    if (arSD.pPool == nullptr)
    {
        if (arSD.bPlaySound1)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound1;
            sound1Played = PlayOneShot_f(pHandle1, sound, arSD.rLocation, arSD.pObjectToFollow, arSD.bLowPriority);
        }
        if (arSD.bPlaySound2)
            result = PlayOneShot_f(pHandle2, arSD.rImpactData.pSound2, arSD.rLocation, arSD.pObjectToFollow, arSD.bLowPriority);
        else
            return sound1Played;
    }
    else
    {
        if (arSD.bPlaySound1)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound1;
            sound1Played = BGSImpactManager_SoundHandlePool_PlayInstance(arSD.pPool, sound, arSD.rLocation, arSD.pObjectToFollow);
        }
        if (arSD.bPlaySound2)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound2;
            result = BGSImpactManager_SoundHandlePool_PlayInstance(arSD.pPool, sound, arSD.rLocation, arSD.pObjectToFollow);
        }
        else
            return sound1Played;
    }
    if (result || sound1Played)
        return true;
    return false;
}
}   // namespace f4m_140d19f20

// @f4 0x140d1af60
// BGSImpactManager::ImpactDebugDataManager::Enable   bgsimpactmanager.cpp:1035
namespace f4m_140d1af70 {
struct Worker {
    char pad[0x18];
    BSSpinLock lock;
    uint64_t field_20;
    bool initialized;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
void BSTArray_SetSize(Worker* worker, uint32_t arg);

void BGSImpactManager_ImpactDebugDataManager_Enable(Worker* worker, uint32_t arg)
{
    BSSpinLock* lock = &worker->lock;
    BSSpinLock_Lock(lock, 0);
    if (!worker->initialized) {
        uint32_t saved = etMemContextS;
        etMemContextS = 8;
        BSTArray_SetSize(worker, arg);
        worker->initialized = true;
        etMemContextS = saved;
    }
    lock->Unlock();
}
}   // namespace f4m_140d1af70

// @f4 0x140d1b0d0
// BGSImpactManager::ImpactDebugDataManager::ChangeDebugLogLevel   bgsimpactmanager.cpp:1061
namespace f4m_140d1b0e0 {
// Under the object's spin lock (+0x18), raises (up to 2) or lowers (down to 0) the level at +0x24. Real names
// unknown.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();   // BSSpinLock::Lock

// BSSpinLock::Unlock, inlined.  src: modding community
inline void Unlock140d1b0e0(BSSpinLock& lock)
{
    uint32_t count = lock.lockCount;
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

struct LeveledObject140d1b0e0
{
    void AdjustLevel(bool increase);

    char unk00[0x18];
    BSSpinLock lock;   // 18
    char unk20[0x24 - 0x20];
    int32_t level;     // 24
};

void LeveledObject140d1b0e0::AdjustLevel(bool increase)
{
    BSSpinLock_Lock(&lock, 0);
    if (increase) {
        if (level < 2)
            ++level;
    } else {
        if (level > 0)
            --level;
    }
    Unlock140d1b0e0(lock);
}
}   // namespace f4m_140d1b0e0

// @f4 0x140d1b150
// BGSImpactManager::ImpactDebugDataManager::GetDebugLogLevel   bgsimpactmanager.cpp:1072
namespace f4m_140d1b160 {
// Acquires the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, uint32_t aUnused);

// The locked value.  src: reasoned name
struct LockedValue
{
    char pad0[0x18];
    BSSpinLock m_lock;  // +0x18
    unsigned int m_uiField20;  // +0x20
    int m_iField24;            // +0x24
};

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Reads the value under the lock.  src: reasoned name
int BGSImpactManager_ImpactDebugDataManager_GetDebugLogLevel(LockedValue* self)
{
    BSSpinLock_Lock(&self->m_lock, 0);
    int value = self->m_iField24;
    Unlock(&self->m_lock);
    return value;
}
}   // namespace f4m_140d1b160

// @f4 0x140d1b1b0
// BGSImpactManager::ImpactDebugDataManager::TrackImpact   bgsimpactmanager.cpp:991
namespace f4m_140d1b1c0 {
struct Obj {
    virtual void vf0(); virtual void vf8(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8();
    virtual const char* vf1d0();
};

struct Entry {
    const char* s1;
    const char* s2;
    const char* s3;
    const char* s4;
};

struct Tracker {
    Entry* entries;
    unsigned char unk8[0x8];
    unsigned int cap;
    unsigned char unk14[4];
    BSSpinLock lock;
    unsigned int idx;
    int maxLevel;
    unsigned char enabled;
    unsigned char dirty;

    void Add(Obj* a, Obj* b, Obj* c, Obj* d, int level);
};

extern const char* DAT_14378a7a8;
extern const char* BSFixedString_QString(void* p);

void Tracker::Add(Obj* a, Obj* b, Obj* c, Obj* d, int level) {
    lock.Lock();
    if (enabled && maxLevel >= level) {
        const char* s1 = a ? a->vf1d0() : DAT_14378a7a8;
        const char* s2 = b ? BSFixedString_QString((char*)b + 0x60) : DAT_14378a7a8;
        const char* s3 = c ? c->vf1d0() : DAT_14378a7a8;
        const char* s4 = d ? d->vf1d0() : DAT_14378a7a8;
        const char* def = DAT_14378a7a8;
        if (!s1) s1 = def;
        if (!s2) s2 = def;
        if (!s3) s3 = def;
        if (!s4) s4 = def;
        entries[idx].s1 = s1;
        entries[idx].s2 = s2;
        entries[idx].s3 = s3;
        entries[idx].s4 = s4;
        ++idx;
        if (idx >= cap) {
            idx = 0;
        }
        dirty = 1;
    }
    lock.Unlock();
}
}   // namespace f4m_140d1b1c0

// @f4 0x140d1b350
// BGSImpactManager::ImpactDebugDataManager::Harvest   bgsimpactmanager.cpp:1020
namespace f4m_140d1b360 {
namespace BGSImpactManager {

// One tracked impact: a material pair and the impact data names they produced.  src: PDB 1.10.155
struct BGSImpactManagerDebugDatum {
    const char* pMaterial1;
    const char* pMaterial2;
    const char* pImpactDataSet;
    const char* pImpactData;
};

// Receives the tracked data one datum at a time.  src: PDB 1.10.155
class IBGSImpactHarvester {
public:
    virtual void operator()(const BGSImpactManagerDebugDatum* apDatum) = 0;
};

}

// The engine's dynamic array over an allocator holding the block.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    uint32_t size;
};

// Hands every element of the array to the harvester:
// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ForEach<BGSImpactManager::IBGSImpactHarvester>
// src: PC_PDB_2019 0x140d1c360
void BSTArray_ForEach(BSTArray<BGSImpactManager::BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>& arArray,
                   BGSImpactManager::IBGSImpactHarvester& arHarvester);

namespace BGSImpactManager {

class ImpactDebugDataManager {
public:
    // src: PC_PDB_2019 0x140d1b360
    void Harvest(BGSImpactManager::IBGSImpactHarvester& arHarvester);

    BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator> DebugData;  // 0x00
    BSSpinLock DebugDataLock;                                               // 0x18
    uint32_t uiTrackerIndex;                                                // 0x20
    int32_t eCurrentLogLevel;                                               // 0x24
    bool bDebugEnabled;                                                     // 0x28
    bool bDataChanged;                                                      // 0x29
};

// src: PC_PDB_2019 0x140d1b360
void BGSImpactManager::ImpactDebugDataManager::Harvest(BGSImpactManager::IBGSImpactHarvester& arHarvester)
{
    DebugDataLock.Lock();

    if (bDebugEnabled && bDataChanged) {
        // Drop what the tracker slot held and let the harvester rebuild it.
        BGSImpactManagerDebugDatum emptyDatum = { 0, 0, 0, 0 };
        DebugData[uiTrackerIndex] = emptyDatum;
        BSTArray_ForEach(DebugData, arHarvester);
        bDataChanged = false;
    }

    DebugDataLock.Unlock();
}

}
}   // namespace f4m_140d1b360

// @f4 0x140d1b3f0
// BGSImpactManager::CollisionSoundPlayedRecently   bgsimpactmanager.cpp:644
namespace f4m_140d1b400 {
// addr: 0x140d1b400
// src: PC_PDB_2019 0x140d1b400
// src: reasoned list search through a lazily allocated sentinel list
extern unsigned int DAT_14378a7f8;

struct CollisionSoundItem140d1b400
{
    unsigned int hA;
    unsigned int hB;
    unsigned long long uiTime;

    bool operator==(const CollisionSoundItem140d1b400& o) const
    {
        return (hA == o.hA && hB == o.hB) || (hA == o.hB && hB == o.hA);
    }
};

struct ListNode140d1b400
{
    ListNode140d1b400* pNext;
    ListNode140d1b400* pPrev;
    CollisionSoundItem140d1b400 item;
};

struct ListIter140d1b400
{
    ListNode140d1b400* p;
    ListIter140d1b400() : p(0) {}
    ListIter140d1b400(ListNode140d1b400* n) : p(n) {}
    ~ListIter140d1b400() {}
    bool operator!=(const ListIter140d1b400& o) const { return p != o.p; }
    bool operator==(const ListIter140d1b400& o) const { return p == o.p; }
    ListIter140d1b400& operator++() { p = p->pNext; return *this; }
    CollisionSoundItem140d1b400& operator*() const { return p->item; }
};

struct ItemList140d1b400
{
    ListNode140d1b400* pHead;
};

struct BGSImpactManager140d1b400
{
    char pad[0x20];
    ItemList140d1b400 list;
    bool BGSImpactManager_CollisionSoundPlayedRecently(const CollisionSoundItem140d1b400& arSearchItem, unsigned long long auiCurrentTime);
};

bool BGSImpactManager140d1b400::BGSImpactManager_CollisionSoundPlayedRecently(const CollisionSoundItem140d1b400& arSearchItem, unsigned long long auiCurrentTime)
{
    ListIter140d1b400 it(list.pHead ? ListIter140d1b400(list.pHead->pNext).p : 0);
    ListIter140d1b400 res(list.pHead);
    ListIter140d1b400 end(list.pHead);
    for (; it != end && res == end; ++it)
    {
        if (*it == arSearchItem)
            res = it;
    }
    if (res != ListIter140d1b400(list.pHead))
    {
        if (auiCurrentTime - (*res).uiTime <= DAT_14378a7f8)
            return true;
    }
    return false;
}
}   // namespace f4m_140d1b400

// @f4 0x140d1b9a0
// `anonymous namespace'::GetDefaultWaterMaterialID   bgsimpactmanager.cpp:60
namespace f4m_140d1b9b0 {
extern unsigned char DefaultWaterName_f[];
extern uint32_t uicrc;

void BSCRC32_GenerateCRC(void*, void*, uint32_t, int);
void* BSFixedString_QString(void*);

uint32_t GetDefaultWaterMaterialID_f()
{
    if (uicrc == 0) {
        BSCRC32_GenerateCRC(&uicrc, BSFixedString_QString(DefaultWaterName_f), 1, 0);
    }
    return uicrc;
}
}   // namespace f4m_140d1b9b0

// @f4 0x140d1b9f0
// `anonymous namespace'::DetermineMovementMode   bgsimpactmanager.cpp:71
namespace f4m_140d1ba00 {
extern float DAT_142c4b1a0;

extern "C" bool ActorState_DoGetMoveModeBits(const void* actorState, uint32_t bits);
extern "C" bool IMovementState_GetCurrentWalkRunPercent(const void* movementState, float& walkPercent, float& runPercent);

struct ActorStateMovement_140d1ba00 {
    uint8_t pad00[0xc];
    uint32_t uiFlags;
};

struct ActorMovement_140d1ba00 {
    uint8_t pad00[0x128];
    void* vtable;
};

struct MovementStateVtable_140d1ba00 {
    uint8_t pad00[0xf8];
    bool (*IsRunning)(const void* movementState);
};

// src: PC_PDB_2019 0x140d1ba00
unsigned int DetermineMovementMode(const ActorMovement_140d1ba00& arActor)
{
    unsigned int result = 0;
    if (ActorState_DoGetMoveModeBits((const uint8_t*)&arActor + 0x128, 0x400))
        return result + 4;
    if ((((const ActorStateMovement_140d1ba00*)((const uint8_t*)&arActor + 0x128))->uiFlags & 0x3800) == 0x800)
        return 3;
    MovementStateVtable_140d1ba00* vtable = *(MovementStateVtable_140d1ba00**)&arActor.vtable;
    if (vtable->IsRunning((const uint8_t*)&arActor + 0x128))
        return 2;
    float frunPercent;
    float fwalkPercent;
    if (IMovementState_GetCurrentWalkRunPercent((const uint8_t*)&arActor + 0x128, fwalkPercent, frunPercent))
        result = frunPercent >= DAT_142c4b1a0;
    return result;
}
}   // namespace f4m_140d1ba00

// @f4 0x140d1bad0
// `anonymous namespace'::GetFootstepLocationDetails   bgsimpactmanager.cpp:103
namespace f4m_140d1bae0 {
struct CellState_140d1bae0;
struct WorldSpaceState_140d1bae0;
struct DataHandlerState_140d1bae0;
struct LandState_140d1bae0;
struct LandTextureState_140d1bae0;
struct WaterChainB_140d1bae0;
struct WaterChainC_140d1bae0;

struct LocationState_140d1bae0 {
    float x; 
    float y; 
    float z; 
};

struct WaterChainA_140d1bae0 {
    uint8_t unk00[0x10]; 
    WaterChainB_140d1bae0* unk10; 
};

struct WaterChainB_140d1bae0 {
    uint8_t unk00[0xa0]; 
    WaterChainC_140d1bae0* unkA0; 
};

struct WaterChainC_140d1bae0 {
    uint8_t unk00[0x68]; 
    uint32_t unk68; 
};

struct Object_140d1bae0 {
    uint8_t unk00[0xb8]; 
    CellState_140d1bae0* unkB8; 
    uint8_t unkC0[0x30]; 
    WaterChainA_140d1bae0* unkF0; 
};

struct WorldSpaceSourceState_140d1bae0 {
    uint8_t unk00[0x58]; 
    CellState_140d1bae0* unk58; 
};

struct CharControllerState_140d1bae0 {
    uint8_t unk00[0x41c]; 
    uint32_t unk41c; 
};

struct CoordData_140d1bae0 {
    uint8_t unk00[0x18]; 
    uint8_t unk18; 
    uint8_t unk19[0x23]; 
    uint16_t unk3c; 
    uint64_t unk40; 
    uint64_t unk48; 
};

struct FixedStringState_140d1bae0 {
    uint64_t unk00; 
};

extern WorldSpaceSourceState_140d1bae0* tes_f;
extern DataHandlerState_140d1bae0* DAT_1458cf080;
extern uint32_t uicrc;
extern FixedStringState_140d1bae0 DefaultWaterName_f;

WorldSpaceState_140d1bae0* TES_GetWorldSpace(WorldSpaceSourceState_140d1bae0* source);
CellState_140d1bae0* TESDataHandler_GetCellFromWorldCoord(DataHandlerState_140d1bae0* handler, float x, float y, WorldSpaceState_140d1bae0* world, bool useCached);
float Actor_IsPointDeepUnderWater(Object_140d1bae0* actor, LocationState_140d1bae0* location, CellState_140d1bae0* cell, void* handle);
const char* BSFixedString_QString(FixedStringState_140d1bae0* string);
uint32_t BSCRC32_GenerateCRC(uint32_t& crc, const char* __restrict text, uint32_t mode, uint32_t initial);
CharControllerState_140d1bae0* Actor_GetCharController(Object_140d1bae0* actor);
LandState_140d1bae0* TESObjectCELL_GetLand(CellState_140d1bae0* cell);
bool TESObjectLAND_GetCoordData(LandState_140d1bae0* land, CoordData_140d1bae0* data, LocationState_140d1bae0* location, uint32_t flags);
LandTextureState_140d1bae0* TESObjectLAND_GetMainTexture(LandState_140d1bae0* land, uint8_t surface, uint16_t texture);
uint32_t TESLandTexture_GetHavokMaterialType(LandTextureState_140d1bae0* texture);
bool TESObjectCELL_GetLandHeight(CellState_140d1bae0* cell, LocationState_140d1bae0* location, float& height);

static inline uint32_t GetWaterMaterial_140d1bae0(Object_140d1bae0* actor)
{
    WaterChainA_140d1bae0* chainA = actor->unkF0;
    if (chainA)
    {
        WaterChainB_140d1bae0* chainB = chainA->unk10;
        if (chainB)
        {
            WaterChainC_140d1bae0* chainC = chainB->unkA0;
            if (chainC)
                return chainC->unk68;
        }
    }
    if (uicrc == 0)
    {
        const char* name = BSFixedString_QString(&DefaultWaterName_f);
        BSCRC32_GenerateCRC(uicrc, name, 1u, 0u);
    }
    return uicrc;
}

void GetFootstepLocationDetails_f(Object_140d1bae0* actor, uint32_t* material, LocationState_140d1bae0* location)
{
    WorldSpaceSourceState_140d1bae0* source = tes_f;
    CellState_140d1bae0* cell = source->unk58;
    bool haveCell = cell != 0;

    if (!haveCell)
    {
        DataHandlerState_140d1bae0* handler = DAT_1458cf080;
        WorldSpaceState_140d1bae0* world = TES_GetWorldSpace(source);
        cell = TESDataHandler_GetCellFromWorldCoord(handler, location->x, location->y, world, haveCell);
    }

    *material = 0;
    if (!cell)
        return;

    float depth = Actor_IsPointDeepUnderWater(actor, location, actor->unkB8, 0);
    uint32_t value;
    if (depth > 0.0f)
    {
        value = GetWaterMaterial_140d1bae0(actor);
    }
    else
    {
        CharControllerState_140d1bae0* controller = Actor_GetCharController(actor);
        if (!controller)
            goto afterMaterial140d1bae0;
        value = controller->unk41c;
    }
    *material = value;

afterMaterial140d1bae0:
    if (*material != 0)
        return;
    if (haveCell)
        return;

    LandState_140d1bae0* land = TESObjectCELL_GetLand(cell);
    if (!land)
        return;

    CoordData_140d1bae0 coord;
    TESObjectLAND_GetCoordData(land, &coord, location, 1u);
    LandTextureState_140d1bae0* texture = TESObjectLAND_GetMainTexture(land, coord.unk18, coord.unk3c);
    if (texture)
        *material = TESLandTexture_GetHavokMaterialType(texture);

    float height = 0.0f;
    if (TESObjectCELL_GetLandHeight(cell, location, height))
        location->z = height;
}
}   // namespace f4m_140d1bae0

// @f4 0x140d1bc70
// `anonymous namespace'::PlayCollisionSound   bgsimpactmanager.cpp:156
namespace f4m_140d1bc80 {
// `anonymous namespace'::PlayCollisionSound
// src: PC_PDB_2019 0x140d1bc80
struct Owner_1404acde0;
void* ScatterTableFindValue_1404acde0(Owner_1404acde0* apOwner, unsigned __int64 auiKey); // BGSImpactDataSet::GetImpactData (bound name)

class BGSImpactData
{
public:
    char pad[0x80];
    void* pSound1; // +0x80
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const void* apMaterial) const
    {
        return (BGSImpactData*)ScatterTableFindValue_1404acde0((Owner_1404acde0*)this, (unsigned __int64)apMaterial);
    }
};

class BGSMaterialType
{
public:
    char pad[0x58];
    BGSImpactDataSet* pHavokImpactDataSet; // +0x58
};

struct BGSCollisionSoundEvent
{
    void* pRef;
    NiPoint3 kPos;     // +0x08
    float fVelocity;   // +0x14
};

class BGSImpactManager
{
public:
    struct SoundHandlePool;
    struct ImpactSoundData
    {
        BGSImpactData* pImpactData;
        const NiPoint3* pLocation;
        void* pObject;
        void* pSound1;
        void* pSound2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bFlag;
        SoundHandlePool* pPool;
    };
    struct ImpactSoundDebugData
    {
        void* pData;
    };
    bool PlayImpactDataSounds(ImpactSoundData& arData, const ImpactSoundDebugData& arDebug);
};

extern BGSImpactManager* DAT_1459da120; // BGSImpactManager::pinstanceS
extern BGSImpactManager::SoundHandlePool DAT_145a73ac8; // CollisionPool
extern float DAT_14378a810; // 200.0f

namespace {
bool PlayCollisionSound_f(const BGSMaterialType& arMType1, BGSMaterialType& arMType2, const BGSCollisionSoundEvent& arEvt)
{
    BGSImpactDataSet* pSet = arMType1.pHavokImpactDataSet;
    if (pSet)
    {
        BGSImpactData* pData = pSet->GetImpactData(&arMType2);
        if (pData)
        {
            bool bLoud = pData->pSound1 && !(DAT_14378a810 > arEvt.fVelocity);
            BGSImpactManager::ImpactSoundData soundData;
            soundData.pImpactData = pData;
            soundData.pLocation = &arEvt.kPos;
            soundData.pObject = 0;
            soundData.pSound1 = 0;
            soundData.pSound2 = 0;
            soundData.bPlaySound1 = !bLoud;
            soundData.bPlaySound2 = bLoud;
            soundData.bFlag = true;
            soundData.pPool = &DAT_145a73ac8;
            BGSImpactManager::ImpactSoundDebugData debugData;
            return DAT_1459da120->PlayImpactDataSounds(soundData, debugData);
        }
    }
    return false;
}
}

bool (*keep_140d1bc80)(const BGSMaterialType&, BGSMaterialType&, const BGSCollisionSoundEvent&) = &PlayCollisionSound_f;
}   // namespace f4m_140d1bc80

// @f4 0x140d1bdb0
// `anonymous namespace'::FootstepParticleDistanceTest   bgsimpactmanager.cpp:219
namespace f4m_140d1bdc0 {
extern void* pPlayer;

float TESObjectREFR_GetDistanceSqFromPoint(void* source, void* target);

bool FootstepParticleDistanceTest_f(void* object, float distance)
{
    return TESObjectREFR_GetDistanceSqFromPoint(pPlayer, object) <= distance * distance;
}
}   // namespace f4m_140d1bdc0

// @f4 0x140d1be00
// <lambda_63bfefe338c3cb457a5b9062bd274f05>::operator()   bgsimpactmanager.cpp:249
namespace f4m_140d1be10 {
extern "C" void AddUnique_f(void* self, void* out);

struct FUN_140d1be10_Struct {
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
};

extern "C" bool lambda_63bfefe3_op_call(void** self, void* param_rdx, FUN_140d1be10_Struct* param_r8)
{
    FUN_140d1be10_Struct* ptr = reinterpret_cast<FUN_140d1be10_Struct*>(param_r8->unk18);
    if (ptr != nullptr) {
        FUN_140d1be10_Struct* inner = reinterpret_cast<FUN_140d1be10_Struct*>(ptr->unk208);
        if (inner != nullptr) {
            void* arg = inner;
            AddUnique_f(*self, &arg);
        }
    }
    return true;
}
}   // namespace f4m_140d1be10

// @f4 0x140d1be50
// <lambda_3622c9b08efc00d65a12c1bde9925d2d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d1be60 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3622c9b0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d1be60

// @f4 0x140d1bed0
// <lambda_48435483e8ab285d9f78c02ba5b6848f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d1bee0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_48435483_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d1bee0

// @f4 0x140d1bf60
// <lambda_013217adf6d51a2013d21c4d24aac391>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d1bf70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_013217ad_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d1bf70

// @f4 0x140d1bfb0
// <lambda_013217adf6d51a2013d21c4d24aac391>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d1bfc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_013217ad(ManagedObject* const& object)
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
}   // namespace f4m_140d1bfc0

// @f4 0x140d1c030
// <lambda_cc19bfc3fb28f4201ab18f820629b41c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d1c040 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cc19bfc3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d1c040

// @f4 0x140d1c050
// <lambda_cc19bfc3fb28f4201ab18f820629b41c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d1c060 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_cc19bfc3(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d1c060

// @f4 0x140d1c0c0
// AddUnique<BGSFootstepSet *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140d1c0d0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_140d1c0d0

// @f4 0x140d1c1a0
// Find<BGSFootstepSet *,ArrayEqualFunctor<BGSFootstepSet *,BGSFootstepSet *>,BSScrapArrayAllocator,BGSFootstepSet *>   bstarrayalg.h:197
namespace f4m_140d1c1b0 {
// src: reasoned name; searches indirect pointer storage from a supplied index.
unsigned int FindIndirectPointerEntry(void* array, void* const* value, unsigned int start)
{
    char* state = static_cast<char*>(array);
    unsigned int result = 0xffffffffu;
    for (unsigned int index = start;
         index < *reinterpret_cast<unsigned int*>(state + 0x18) && result == 0xffffffffu; ++index) {
        if ((*reinterpret_cast<void***>(state + 8))[index] == *value)
            result = index;
    }
    return result;
}
}   // namespace f4m_140d1c1b0

// @f4 0x140d1c1f0
// Find<BGSFootstepSet *,BSScrapArrayAllocator,BGSFootstepSet *>   bstarrayalg.h:220
namespace f4m_140d1c200 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_f(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140d1c200

// @f4 0x140d1c350
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::ForEach<BGSImpactManager::IBGSImpactHarvester>   bstarray.h:676
namespace f4m_140d1c360 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor) const;

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach(Visitor* visitor) const
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->unknown008(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d1c360

// @f4 0x140d1c3c0
// BipedAnim::ForEachBipedObject<<lambda_63bfefe338c3cb457a5b9062bd274f05> >   bipedanim.h:189
namespace f4m_140d1c3d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140d1c3d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// What an armor addon points to at 0x208.
class Unknown140d1c3d0Item;

// An armor addon form; the collected pointer sits at 0x208.  src: PC_PDB_2019 (TESObjectARMA)
class Unknown140d1c3d0Addon {
public:
    virtual ~Unknown140d1c3d0Addon();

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
    uint64_t unk170;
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
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    Unknown140d1c3d0Item* item;
};

// A form and its instance data.  src: PC_PDB_2019 (BGSObjectInstance)
struct BGSObjectInstance {
    void* object;
    void* instanceData;
};

// An equipped object of a biped.  src: PC_PDB_2019 (BIPOBJECT)
struct BIPOBJECT {
    BGSObjectInstance Parent;
    void* pModExtra;
    Unknown140d1c3d0Addon* pArmorAddon;
    void* pPart;
    void* pSkinTexture;
    void* spPartClone;
    void* HandleList;
    void* spObjectGraphManager;
    void* spHitEffect;
    bool bSkinned;
};

// A BSScrapArray of item pointers.
struct Unknown140d1c3d0Array {
    uint32_t GetItemIndex(Unknown140d1c3d0Item* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < base.size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown140d1c3d0Item**>(allocator.data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown140d1c3d0Lambda {
    Unknown140d1c3d0Array* items;
};

// The objects a biped wears.  src: PC_PDB_2019 (BipedAnim)
class BipedAnim {
public:
    // BipedAnim::ForEachBipedObject<lambda>  src: PC_PDB_2019 0x140d1c3d0
    void BipedAnim_ForEachBipedObject(const Unknown140d1c3d0Lambda& visitor) const;

    uint32_t refCount;
    void* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    uint32_t hActorRef;
};

// Collects, once each, what the armor addons of the worn objects point to.
void BipedAnim::BipedAnim_ForEachBipedObject(const Unknown140d1c3d0Lambda& visitor) const
{
    for (uint32_t i = 0; i < 44; ++i) {
        const BIPOBJECT& bipObject = object[i];
        if (bipObject.pArmorAddon) {
            Unknown140d1c3d0Item* item = bipObject.pArmorAddon->item;
            if (item) {
                Unknown140d1c3d0Array* items = visitor.items;
                if (items->GetItemIndex(item) == (uint32_t)-1) {
                    Unknown140d1c3d0Functor functor;
                    functor.vtable = DAT_142c49db8;
                    functor.allocator = &items->allocator;
                    uint32_t index = items->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), items->allocator.capacity, sizeof(Unknown140d1c3d0Item*));
                    functor.vtable = DAT_142c496c8;
                    if (index != (uint32_t)-1) {
                        Unknown140d1c3d0Item** slot = static_cast<Unknown140d1c3d0Item**>(items->allocator.data) + index;
                        if (slot) {
                            *slot = item;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140d1c3d0

// @f4 0x140d1c4b0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::FindImpactEffectFunctor>   tesdatahandler.h:384
namespace f4m_140d1c4c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// BSFixedString::QString (the shared header does not declare it)
const char* BSFixedString_QString(const BSFixedString* apString);

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

namespace
{
    // Finds the form whose editor ID is the name (case ignored).
    // src: PC_PDB_2019 (anonymous FindImpactEffectFunctor)
    struct FindImpactEffectFunctor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm)
        {
            if (apForm)
            {
                const char* pName = BSFixedString_QString(&sName);
                if (!_stricmp(pName, apForm->GetFormEditorID()))
                {
                    pFound = apForm;
                    return BSContainer::kStop;
                }
            }
            return BSContainer::kContinue;
        }

        BSFixedString sName;   // 0x00
        TESForm* pFound;       // 0x08
    };
}

class TESObjectList;

// src: PC_PDB_2019 (TESDataHandler: its forms by type from 0x68, 159 arrays)
class TESDataHandler
{
public:
    // Calls the functor on every form of a type until it asks to stop.
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    char cData00[0x60];
    TESObjectList* pObjectList;           // 0x60
    BSTArray<TESForm*> pFormArrayA[159];  // 0x68
};

// src: PC_PDB_2019 0x140d1c4c0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& rForms = pFormArrayA[aeType];
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}

template void TESDataHandler::ForEachFormOfType<FindImpactEffectFunctor>(ENUM_FORM_ID aeType, FindImpactEffectFunctor& arFunc);
}   // namespace f4m_140d1c4c0

// @f4 0x140d1c560
// BSScrapArray<BGSFootstepSet *>::BSScrapArray<BGSFootstepSet *>   bsscraparray.inl:23
namespace f4m_140d1c570 {
// Stand-in for the object initialised here (its fields are anonymous in the
// game's type information).
struct UnkObject_140d10000 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140d10000* BSScrapArray_ctor(UnkObject_140d10000* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d1c570

// @f4 0x140d1c590
// BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>::BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140d1c5a0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d1c5a0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140d1c5a0* BSTArray_ctor(UnkObject_140d1c5a0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d1c5a0

// @f4 0x140d1c5c0
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140d1c5d0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x18);
    return fields;
}
}   // namespace f4m_140d1c5d0

// @f4 0x140d1c6d0
// `anonymous namespace'::FindImpactEffectFunctor::FindImpactEffectFunctor   bgsimpactmanager.cpp:689
namespace f4m_140d1c6e0 {
void BSFixedString_ctor(void*);

void* FindImpactEffectFunctor_ctor(void* apArg1)
{
    BSFixedString_ctor(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_140d1c6e0

// @f4 0x140d1c710
// BSScrapArray<BGSFootstepSet *>::~BSScrapArray<BGSFootstepSet *>
namespace f4m_140d1c720 {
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

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d1c720

// @f4 0x140d1c740
// BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>::~BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140d1c750 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d1c750

// @f4 0x140d1c770
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::~BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d1c780 {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManager_SoundHandlePool_HandleEntryArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d1c780

// @f4 0x140d1c820
// BGSImpactManager::SoundHandlePool::~SoundHandlePool
namespace f4m_140d1c830 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_SoundHandlePool_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140d1c830

// @f4 0x140d1c9d0
// `anonymous namespace'::FindImpactEffectFunctor::operator()   bgsimpactmanager.cpp:692
namespace f4m_140d1c9e0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* _Str1, const char* _Str2);

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace
{
// src: PC_PDB_2019 (finds the form whose editor ID is the wanted name)
class FindImpactEffectFunctor
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm);

    BSFixedString strEditorID;   // 00
    TESForm* pFoundForm;         // 08
};

// src: PC_PDB_2019 0x140d1c9e0
BSContainer::ForEachResult FindImpactEffectFunctor::operator()(TESForm* apForm)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const char* pWantedID = strEditorID.QString();
    if (_stricmp(pWantedID, apForm->GetFormEditorID()) == 0)
    {
        pFoundForm = apForm;
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}
}   // namespace f4m_140d1c9e0

// @f4 0x140d1ca40
// BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140d1ca50 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140d1ca50

// @f4 0x140d1caa0
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140d1cab0 {
// The same machine code as BSTArray<CombatTargetArc,BSTArrayHeapAllocator>::Add(CombatTargetArc&&) (0x14109c230); the declarations below are named after that copy's types.

// CombatTargetArc
struct CombatTargetArc {
    CombatTargetArc(const CombatTargetArc& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(CombatTargetArc&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CombatTargetArcArray::BSTArray_Add_2(CombatTargetArc&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(static_cast<CombatTargetArc&&>(item));
    return index;
}
}   // namespace f4m_140d1cab0

// @f4 0x140d1cb40
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::AddBack   bstlist.inl:311
namespace f4m_140d1cb50 {
// src: PC_PDB_2019 0x140d1cb50
// Appends a copy of a collision-sound history item to the impact manager's circular list, creating the list's
// sentinel node first when needed. False when an allocation fails.

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (BSTListNode<T>)
template <class T>
class BSTListNode
{
public:
    BSTListNode* pNext;   // 00
    BSTListNode* pPrev;   // 08
    T Item;               // 10
};

// src: PC_PDB_2019 (BSTListHeapAllocator<T>)
template <class T>
class BSTListHeapAllocator
{
public:
    BSTListNode<T>* AllocateNode()
    {
        return (BSTListNode<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSTListNode<T>), 0, false);
    }
};

// src: PC_PDB_2019 (BSTList<T, Allocator>)
template <class T, template <class> class Allocator>
class BSTList : public Allocator<T>
{
public:
    bool AddBack(const T& aValue);

private:
    bool CreateList()
    {
        pList = this->AllocateNode();
        if (pList)
        {
            pList->pNext = pList;
            pList->pPrev = pList;
        }
        return pList != 0;
    }

    BSTListNode<T>* CreateNode(const T& aValue)
    {
        BSTListNode<T>* pNode = this->AllocateNode();
        if (pNode)
            new (&pNode->Item) T(aValue);
        return pNode;
    }

    BSTListNode<T>* pList;   // 00
};

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T& aValue)
{
    bool bAdded = false;
    if (pList || CreateList())
    {
        BSTListNode<T>* pNode = CreateNode(aValue);
        if (pNode)
        {
            pNode->pNext = pList;
            pNode->pPrev = pList->pPrev;
            pList->pPrev->pNext = pNode;
            pList->pPrev = pNode;
            bAdded = true;
        }
    }
    return bAdded;
}

namespace BGSImpactManager
{
    // src: PC_PDB_2019 (BGSImpactManager::CollisionSoundHistoryItem)
    struct CollisionSoundHistoryItem
    {
        unsigned int MType1;                   // 00
        unsigned int MType2;                   // 04
        unsigned __int64 uiLastCollisionTime;  // 08
    };
}

template bool BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::AddBack(
    const BGSImpactManager::CollisionSoundHistoryItem& aValue);
}   // namespace f4m_140d1cb50

// @f4 0x140d1cc30
// BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d1cc40 {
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
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140d1cc40

// @f4 0x140d1cc70
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d1cc80 {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSImpactManager_SoundHandlePool_HandleEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSImpactManager::SoundHandlePool::HandleEntry) */);
}
}   // namespace f4m_140d1cc80

// @f4 0x140d1ccb0
// BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>::Allocate   bstlist.inl:1306
namespace f4m_140d1ccc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 32, 0, false);
}
}   // namespace f4m_140d1ccc0

// @f4 0x140d1cd10
// BSTArray<BGSFootstepSet *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d1cd20 {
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
}   // namespace f4m_140d1cd20

// @f4 0x140d1cd40
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d1cd50 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSImpactManagerDebugDatumArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d1cd50

// @f4 0x140d1cd70
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d1cd80 {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSImpactManager_SoundHandlePool_HandleEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d1cd80

// @f4 0x140d1cda0
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140d1cdb0 {
struct Entry_140d1cdb0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner_140d1cdb0
{
    Entry_140d1cdb0* entries;
};

void BSTArray_ConstructDefaultItems(Owner_140d1cdb0* owner, uint32_t index, uint32_t count)
{
    Entry_140d1cdb0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
            entry->unk18 = 0;
        }
        ++entry;
    }
}
}   // namespace f4m_140d1cdb0

// @f4 0x140d1cde0
// BSTListNode<BGSImpactManager::CollisionSoundHistoryItem>::ConstructT   bstlist.inl:1474
namespace f4m_140d1cdf0 {
struct FUN_140d1cdf0_Target
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void BSTListNode_ConstructT(FUN_140d1cdf0_Target* self, void* val_rdx)
{
    FUN_140d1cdf0_Target* target = (FUN_140d1cdf0_Target*)((uintptr_t)self + 0x10);
    if (target != nullptr)
    {
        void* rdx_val0 = *(void**)val_rdx;
        target->unk00 = (uint64_t)rdx_val0;
        void* rdx_val8 = *(void**)((uint8_t*)val_rdx + 0x8);
        target->unk08 = (uint64_t)rdx_val8;
    }
}
}   // namespace f4m_140d1cdf0

// @f4 0x140d1ce00
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_140d1ce10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct List_140d1ce10 {
    void** head;
};

extern "C" bool BSTList_CreateList(List_140d1ce10* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    self->head = (void**)p;
    if (p != nullptr) {
        *(void**)p = p;
        void* q = self->head;
        *(void**)((uint8_t*)q + 8) = q;
    }
    return self->head != nullptr;
}
}   // namespace f4m_140d1ce10

// @f4 0x140d1ce60
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_140d1ce70 {
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct CollisionSoundHistoryItem
{
    uint64_t uiData0;
    uint64_t uiData1;
};

struct HistoryNode
{
    HistoryNode* pNext;
    HistoryNode* pPrev;
    CollisionSoundHistoryItem kItem;
};

struct HistoryList
{
    HistoryNode* BSTList_CreateNode(const CollisionSoundHistoryItem& aP0);
};

HistoryNode* HistoryList::BSTList_CreateNode(const CollisionSoundHistoryItem& aP0)
{
    HistoryNode* pNode = (HistoryNode*)MemoryManager::GetSingleton().Allocate(sizeof(HistoryNode), 0, false);
    if (pNode)
        new (&pNode->kItem) CollisionSoundHistoryItem(aP0);
    return pNode;
}
}   // namespace f4m_140d1ce70

// @f4 0x140d1cec0
// BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>::Deallocate   bstlist.inl:1314
namespace f4m_140d1ced0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d1ced0

// @f4 0x140d1cf30
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d1cf40 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140d1cf40

// @f4 0x140d1cf40
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::End   bstlist.inl:504
namespace f4m_140d1cf50 {
void* BSTList_End(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_140d1cf50

// @f4 0x140d1cf50
// BGSImpactData::GetDecalDepth   bgsimpactdata.h:156
namespace f4m_140d1cf60 {
float BGSImpactData_GetDecalDepth(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa8);
}
}   // namespace f4m_140d1cf60

// @f4 0x140d1cf60
// BGSImpactData::GetDecalMaxHeight   bgsimpactdata.h:152
namespace f4m_140d1cf70 {
float BGSImpactData_GetDecalMaxHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_140d1cf70

// @f4 0x140d1cf70
// BGSImpactData::GetDecalMinHeight   bgsimpactdata.h:148
namespace f4m_140d1cf80 {
float BGSImpactData_GetDecalMinHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_140d1cf80

// @f4 0x140d1cf80
// BGSImpactData::GetEffectDuration   bgsimpactdata.h:197
namespace f4m_140d1cf90 {
// Returns the float at offset 0x50 of the object, its twenty-first float slot.
float BGSImpactData_GetEffectDuration(float* fields)
{
    return fields[20];
}
}   // namespace f4m_140d1cf90

// @f4 0x140d1cf90
// BGSImpactData::GetImpactOrientation   bgsimpactdata.h:202
namespace f4m_140d1cfa0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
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
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
};
int BGSImpactData_GetImpactOrientation(const UnknownRecord* record)
{
    return record->unk54;
}
}   // namespace f4m_140d1cfa0

// @f4 0x140d1cfa0
// BGSImpactData::GetSound1   bgsimpactdata.h:225
namespace f4m_140d1cfb0 {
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
    uint64_t unk70;
    void* unk78;
};

void* BGSImpactData_GetSound1(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140d1cfb0

// @f4 0x140d1cfb0
// BGSImpactData::GetSound2   bgsimpactdata.h:230
namespace f4m_140d1cfc0 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* BGSImpactData_GetSound2(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140d1cfc0

// @f4 0x140d1cfc0
// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140d1cfd0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_140d1cfd0

// @f4 0x140d1d000
// `anonymous namespace'::PlayOneShot   bgsimpactmanager.cpp:197
namespace f4m_140d1d010 {
struct Object_140d1d010
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Subject_140d1d010
{
    char unknown[1];
};

struct Manager_140d1d010
{
    char unknown[1];
};

struct Context_140d1d010
{
    char unknown[1];
};

bool ImpactSoundDistanceTest(Object_140d1d010* object, Subject_140d1d010* subject);
Manager_140d1d010* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(Manager_140d1d010* manager, Subject_140d1d010* subject);
void BSAudioManager_GetSoundHandle(Manager_140d1d010* manager, Context_140d1d010* context, void* member, float value, int flags, void* extra);
void BSSoundHandle_SetObjectToFollow(Context_140d1d010* context, void* other);
void BSSoundHandle_SetPosition(Context_140d1d010* context, Subject_140d1d010* subject);
void BSSoundHandle_SetPriority(Context_140d1d010* context, uint8_t value);
bool BSSoundHandle_Play(Context_140d1d010* context);

bool PlayOneShot_f(Context_140d1d010* context, Object_140d1d010* object, Subject_140d1d010* subject, void* other, bool restore)
{
    if (object && ImpactSoundDistanceTest(object, subject))
    {
        float value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), subject);
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), context, object->member, value, 0x10, 0);
        if (other)
            BSSoundHandle_SetObjectToFollow(context, other);
        else
            BSSoundHandle_SetPosition(context, subject);
        if (restore)
            BSSoundHandle_SetPriority(context, 0xff);
        return BSSoundHandle_Play(context);
    }
    return false;
}
}   // namespace f4m_140d1d010

// @f4 0x140d1d150
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::RemoveAt   bstlist.inl:892
namespace f4m_140d1d160 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node_140d1d160
{
    Node_140d1d160* next;       // 0x00
    Node_140d1d160* prev;       // 0x08

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

struct Iterator_140d1d160
{
    Node_140d1d160* node;
};

struct List_140d1d160
{
    Iterator_140d1d160* BSTList_RemoveAt(Iterator_140d1d160* result, Iterator_140d1d160* position);
};

Iterator_140d1d160* List_140d1d160::BSTList_RemoveAt(Iterator_140d1d160* result, Iterator_140d1d160* position)
{
    Node_140d1d160* node = position->node;
    Node_140d1d160* next = node->next;
    node->prev->next = next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    delete node;
    result->node = next;
    return result;
}
}   // namespace f4m_140d1d160

// @f4 0x140d1d1d0
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140d1d1e0 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSImpactManagerDebugDatumArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140d1d1e0

// @f4 0x142a9e470
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9e480 {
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
}   // namespace f4m_142a9e480

// @f4 0x142a9e4a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9e4b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9e4b0

// @f4 0x142a9e4b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9e4c0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9e4c0

// @f4 0x142a9e4c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9e4d0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9e4d0

// @f4 0x142a9e4d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9e4e0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9e4e0

// @f4 0x142a9e4e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9e4f0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9e4f0

// @f4 0x142a9e4f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9e500 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9e500

// @f4 0x142a9e500
// `anonymous namespace'::`dynamic initializer for 'CollisionPool''   bgsimpactmanager.cpp:55
namespace f4m_142a9e510 {
extern unsigned char DAT_145a73ac8[];
void BGSImpactManager_SoundHandlePool_ctor(void*, int);
void atexit_f(void (*)());
void destroy_CollisionPool();

void init_CollisionPool()
{
    BGSImpactManager_SoundHandlePool_ctor(DAT_145a73ac8, 6);
    atexit_f(destroy_CollisionPool);
}
}   // namespace f4m_142a9e510

// @f4 0x142a9e530
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9e540 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9e540

// @f4 0x142a9e550
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9e560 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9e560

// @f4 0x142a9e570
// `anonymous namespace'::`dynamic initializer for 'DefaultWaterName''   bgsimpactmanager.cpp:58
namespace f4m_142a9e580 {
class BSFixedString;

extern BSFixedString DefaultWaterName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_DefaultWaterName();
extern int atexit_f(void (*cleanup)());

void init_DefaultWaterName()
{
    BSFixedString_ctor(&DefaultWaterName_f, "Water");
    atexit_f(destroy_DefaultWaterName);
}
}   // namespace f4m_142a9e580

// @f4 0x142a9e5a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9e5b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9e5b0

// @f4 0x142a9e5b0
// `anonymous namespace'::`dynamic initializer for 'NPCFootPool''   bgsimpactmanager.cpp:54
namespace f4m_142a9e5c0 {
extern unsigned char DAT_145a73ab0[];
void BGSImpactManager_SoundHandlePool_ctor(void*, int);
void atexit_f(void (*)());
void destroy_NPCFootPool();

void init_NPCFootPool()
{
    BGSImpactManager_SoundHandlePool_ctor(DAT_145a73ab0, 8);
    atexit_f(destroy_NPCFootPool);
}
}   // namespace f4m_142a9e5c0

// @f4 0x142a9e5e0
// `anonymous namespace'::`dynamic initializer for 'bFootstepSoundsEnabled''   bgsimpactmanager.cpp:51
namespace f4m_142a9e5f0 {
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
extern Setting DAT_14378a820;   // INISetting "bFootstepSoundsEnabled:Audio"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bFootstepSoundsEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootstepSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bFootstepSoundsEnabled:Audio" (the key of the setting at DAT_14378a820)
void InitINISetting_bFootstepSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_14378a820);
    etMemContextS = uiSaved;
    atexit_f(destroy_bFootstepSoundsEnabled);
}
}   // namespace f4m_142a9e5f0

// @f4 0x142a9e640
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9e650 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9e650

// @f4 0x142a9e6d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9e6e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9e6e0

// @f4 0x142a9e6f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9e700 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9e700

// @f4 0x142a9e710
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9e720 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9e720

// @f4 0x142a9e790
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9e7a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73b04;
extern float DAT_145a73b08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73b04 = fBS2HkScaleSC_f;
	DAT_145a73b08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9e7a0

// @f4 0x142a9e7c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9e7d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73af4;
extern float DAT_145a73af8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73af4 = fHk2BSScaleSC;
	DAT_145a73af8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9e7d0

// @f4 0x142bd8e30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd8e40 {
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
void DestroyNiPtrArray_142bd8e40() {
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
}   // namespace f4m_142bd8e40

// @f4 0x142bd8e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8ea0

// @f4 0x142bd8ea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd8eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8eb0

// @f4 0x142bd8eb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8ec0

// @f4 0x142bd8ec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd8ed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd8ed0

// @f4 0x142bd8ed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd8ee0

// @f4 0x142bd8ee0
// `anonymous namespace'::`dynamic atexit destructor for 'CollisionPool''
namespace f4m_142bd8ef0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a73ac8;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_CollisionPool()
{
    if (DAT_145a73ac8.heap.data) {
        BSTArray_DestructItems(&DAT_145a73ac8, 0, DAT_145a73ac8.base.size);
        DAT_145a73ac8.heap.Deallocate();
        DAT_145a73ac8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a73ac8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a73ac8.heap);
}
}   // namespace f4m_142bd8ef0

// @f4 0x142bd8f40
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultWaterName''
namespace f4m_142bd8f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultWaterName_f;
void BSFixedString_dtor(void *object);

void destroy_DefaultWaterName() { BSFixedString_dtor(&DefaultWaterName_f); }
}   // namespace f4m_142bd8f50

// @f4 0x142bd8f50
// `anonymous namespace'::`dynamic atexit destructor for 'NPCFootPool''
namespace f4m_142bd8f60 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a73ab0;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_NPCFootPool()
{
    if (DAT_145a73ab0.heap.data) {
        BSTArray_DestructItems(&DAT_145a73ab0, 0, DAT_145a73ab0.base.size);
        DAT_145a73ab0.heap.Deallocate();
        DAT_145a73ab0.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a73ab0.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a73ab0.heap);
}
}   // namespace f4m_142bd8f60

// @f4 0x142bd8fb0
// `anonymous namespace'::`dynamic atexit destructor for 'bFootstepSoundsEnabled''
namespace f4m_142bd8fc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "bFootstepSoundsEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14378a820;

void SettingDestructor_bFootstepSoundsEnabled_Audio()
{
    DAT_14378a820 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_14378a820);

    Setting_dtor(&DAT_14378a820);
}
}   // namespace f4m_142bd8fc0
