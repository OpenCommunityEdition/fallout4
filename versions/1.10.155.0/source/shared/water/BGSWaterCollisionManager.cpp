#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x1407d66b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d66c0 {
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
}   // namespace f4m_1407d66c0

// @f4 0x1407d6700
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d6710 {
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
}   // namespace f4m_1407d6710

// @f4 0x1407d6750
// BGSWaterCollisionManager::PlaySplashEffects   bgswatercollisionmanager.cpp:115
namespace f4m_1407d6760 {
class NiMatrix3 {
public:
  __m128 axes[3];
};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class BSSoundHandle {
public:
  unsigned iSoundID;
  unsigned char bAssumeSuccess, eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(0), eState(0) {}
};
class TESObjectCELL;
class NiAVObject;
class BSTempEffectParticle;
class TaskQueueInterface;
class TESWaterForm {
public:
  bool SuppressesSplashParticles() {
    typedef bool (*Predicate)(TESWaterForm *);
    return (*reinterpret_cast<Predicate **>(this))[32](this);
  }
};
struct PlayerCharacter {
  char actorData[0xb8];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
extern PlayerCharacter *pPlayer;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern const char *DAT_14372b550;
extern const float DAT_14372b4c0, DAT_14372b4d8, DAT_14372b4f0, DAT_14372b568,
    DAT_14372b580, DAT_14372b598, DAT_142c48d60, DAT_142c4b198;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern class BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition);
extern void BSAudioManager_GetSoundHandleByName(BSAudioManager *self, class BSSoundHandle &arHandle,
                          char const *apSoundName, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern unsigned int BSSoundHandle_IsValid(BSSoundHandle const *self);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern class TESWaterForm *TESObjectCELL_GetWaterType(TESObjectCELL const *self);
extern float BSRandom_FloatTwoPi();
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern class BSTempEffectParticle *
BSTempEffectParticle_Spawn(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void TaskQueueInterface_QueueAddRipple(TaskQueueInterface *self, float afSize,
                          class NiPoint3 const &aLocation);
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6760
void PlaySplashEffects(float afSplashingBodySize,
                       const NiPoint3 &arSplashLocation) {
  BSSoundHandle waterSound;
  float scale = DAT_142c48d60;
  float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), arSplashLocation);
  if (afSplashingBodySize > DAT_14372b4c0) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterLarge", distance, 17, 0);
    scale = DAT_14372b568;
  } else if (afSplashingBodySize > DAT_14372b4d8) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterMedium", distance, 17,
                  0);
    scale = DAT_14372b580;
  } else if (afSplashingBodySize > DAT_14372b4f0) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterSmall", distance, 17, 0);
    scale = DAT_14372b598;
  }

  if (static_cast<unsigned char>(BSSoundHandle_IsValid(&waterSound))) {
    BSSoundHandle_SetPosition(&waterSound, arSplashLocation);
    BSSoundHandle_Play(&waterSound);
  }
  if (scale > 0 && pPlayer->GetParentCell() &&
      TESObjectCELL_GetWaterType(pPlayer->GetParentCell()) &&
      !TESObjectCELL_GetWaterType(pPlayer->GetParentCell())
           ->SuppressesSplashParticles()) {
    RotationMatrix result = RotationMatrix::aroundZ(-BSRandom_FloatTwoPi());
    NiMatrix3 rotation;
    rotation.axes[0] = result.x;
    rotation.axes[1] = result.y;
    rotation.axes[2] = result.z;
    BSTempEffectParticle_Spawn(pPlayer->GetParentCell(), DAT_142c48d60, DAT_14372b550,
                  rotation, arSplashLocation, scale, 1, 0);
  }
  TaskQueueInterface_QueueAddRipple(TaskQueueInterface_pInstance, DAT_142c4b198, arSplashLocation);
}
} // namespace BGSWaterCollisionManager
}   // namespace f4m_1407d6760

// @f4 0x1407d6c70
// BGSWaterCollisionManager::SetAllEnabled   bgswatercollisionmanager.cpp:1518
namespace f4m_1407d6c80 {
class NodeBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

class Node : public NodeBase
{
public:
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x18];
    Node* next;
};

extern Node* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BGSWaterCollisionManager_SetAllEnabled(bool enable)
{
    Node* node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node)
    {
        if (!enable)
        {
            node->unknown00c |= 1;
            node->unknown028();
        }
        else
            node->unknown00c &= 0xfffffffe;
        node = node->next;
    }
}
}   // namespace f4m_1407d6c80

// @f4 0x1407d77e0
// BGSWaterCollisionManager::Update   bgswatercollisionmanager.cpp:106
namespace f4m_1407d77f0 {
void BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll();

void BGSWaterCollisionManager_Update(void)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll();
    return;
}
}   // namespace f4m_1407d77f0

// @f4 0x1407d77f0
// BGSWaterCollisionManager::BGSWaterUpdateI::BGSWaterUpdateI   bgswatercollisionmanager.cpp:784
namespace f4m_1407d7800 {
void BSTArrayBase_ctor(BSTArrayBase* pArray);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);

extern const char DAT_1437187b8[];

class TESWaterForm;
class hknpBodyId;
namespace BSCurrent { class ActionArray; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        IncRef(pObject);
    }

    static void IncRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->IncRefCount();
    }

    T* m_pObject;
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class Entry>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)DAT_1437187b8), pEntries(0)
    {
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key key;
        Entry* pNext;
    };

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;
};

namespace BGSWaterCollisionManager {

class RefInWater;

class BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);
    virtual ~BGSWaterUpdateI();

    unsigned int uiFlags;                        // 0c
    BSTArray<RefInWater*> ObjectA;               // 10
    BGSWaterUpdateI* pNext;                      // 28
    TESWaterForm* pWaterType;                    // 30
    BSCurrent::ActionArray* pCurrents;           // 38
    NiPointer<bhkNPCollisionObject> spColObj;    // 40
    BSTSet<hknpBodyId*> RemovePostUpdate;        // 48
};

extern BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

// src: PC_PDB_2019 0x1407d7800
BGSWaterUpdateI::BGSWaterUpdateI(bhkNPCollisionObject* apColObj)
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(apColObj)
{
    BGSWaterUpdateI* pHead = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    bool bFound = false;
    for (BGSWaterUpdateI* p = pHead; p && !bFound; )
    {
        if (p == this)
            bFound = true;
        else
            p = p->pNext;
    }
    if (!bFound)
    {
        pNext = pHead;
        BGSWaterCollisionManager_BGSWaterUpdateI_pHead = this;
    }
}

}
}   // namespace f4m_1407d7800

// @f4 0x1407d78c0
// BGSWaterCollisionManager::BGSWaterUpdateI::~BGSWaterUpdateI   bgswatercollisionmanager.cpp:790
namespace f4m_1407d78d0 {
class TESWaterForm;
namespace BSCurrent {
class ActionArray;
}

class BSIntrusiveRefCounted {  // src: PC_PDB_2019 0x1407d78d0
protected:
    uint32_t refCount;
};

class bhkNPCollisionObject {  // src: PC_PDB_2019 0x1407d78d0
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();  // src: reasoned name from the final reference release

    long refCount;
};

template <class T>
struct NiPointer {  // src: PC_PDB_2019 0x1407d78d0
    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    T* pointer;
};

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: PC_PDB_2019 0x1407d78d0
    struct Iterator {  // src: reasoned name for the array iterator
        explicit Iterator(T* item) : entry(item) {}

        T* entry;

        T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++()
        {
            ++entry;
            return *this;
        }
    };

    Iterator Begin() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data));
    }

    Iterator End() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data) + base.size);
    }

    template <class Visitor>
    void ForEach(const Visitor& visitor) const
    {
        Iterator entry = Begin();
        Iterator& cursor = *std::addressof(entry);
        Iterator end = End();
        for (; cursor != end; ++cursor) {
            if (visitor(*cursor) != 1) {
                break;
            }
        }
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};

struct hknpBodyId {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t value;
};

template <class T>
struct BSTScatterTableBase {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const T* sentinel;
    void* entries;
    void* allocator;
};

void BSTScatterTableBase_dtor(BSTScatterTableBase<hknpBodyId>*);

template <class T>
struct BSTSet {  // src: PC_PDB_2019 0x1407d78d0
    const void* emptyEntry;
    BSTScatterTableBase<T> table;
};

class BGSWaterCollisionManager {  // src: PC_PDB_2019 0x1407d78d0
public:
    class RefInWater;

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();

    protected:
        virtual void ResetAllWaterRefData() const;

        uint32_t uiFlags;
        BSTArray<RefInWater*> ObjectA;
        BGSWaterUpdateI* pNext;
        TESWaterForm* pWaterType;
        BSCurrent::ActionArray* pCurrents;
        NiPointer<bhkNPCollisionObject> spColObj;
        BSTSet<hknpBodyId> RemovePostUpdate;
    };
};

struct WaterRefVisitor {  // src: reasoned name for the array visitation callback
    int operator()(BGSWaterCollisionManager::RefInWater* ref) const;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
int lambda_7caa45bb_op_call(const WaterRefVisitor*, BGSWaterCollisionManager::RefInWater*);

inline int WaterRefVisitor::operator()(BGSWaterCollisionManager::RefInWater* ref) const
{
    return lambda_7caa45bb_op_call(this, ref);
}

// src: PC_PDB_2019 0x1407d78d0
BGSWaterCollisionManager::BGSWaterUpdateI::~BGSWaterUpdateI()
{
    ResetAllWaterRefData();

    BGSWaterUpdateI* previous = nullptr;
    for (BGSWaterUpdateI* update = BGSWaterCollisionManager_BGSWaterUpdateI_pHead; update; update = update->pNext) {
        if (update == this) {
            if (previous) {
                previous->pNext = pNext;
            } else {
                BGSWaterCollisionManager_BGSWaterUpdateI_pHead = pNext;
            }
            pNext = nullptr;
            break;
        }
        previous = update;
    }

    {
        WaterRefVisitor visitor;
        ObjectA.ForEach(visitor);
    }

    BSTScatterTableBase_dtor(&RemovePostUpdate.table);
    spColObj.Release();
    ObjectA.Clear();
    BSTArrayBase_dtor(&ObjectA.base);
    BSTArrayHeapAllocator_dtor(&ObjectA.allocator);
}
}   // namespace f4m_1407d78d0

// @f4 0x1407d79d0
// BGSWaterCollisionManager::BGSWaterUpdateI::RefreshCameraInWater   bgswatercollisionmanager.cpp:1022
namespace f4m_1407d79e0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_BGSWaterUpdateI_RefreshCameraInWater() {}
}   // namespace f4m_1407d79e0

// @f4 0x1407d79e0
// BGSWaterCollisionManager::BGSWaterUpdateI::SetCurrent   bgswatercollisionmanager.cpp:836
namespace f4m_1407d79f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1407d79f0

// @f4 0x1407d79f0
// BGSWaterCollisionManager::BGSWaterUpdateI::SetDisabled   bgswatercollisionmanager.cpp:818
namespace f4m_1407d7a00 {
// Reasoned: flag 1 at 0x0c; turning it on also notifies (virtual 0x28).
class FUN_1407d7a00_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void OnEnabled(); // 0x28

    void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(bool on);

    uint32_t unk08;
    uint32_t flags; // 0x0c
};

void FUN_1407d7a00_Object::BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(bool on)
{
    if (on)
    {
        flags |= 1;
        OnEnabled();
    }
    else
        flags &= ~1u;
}
}   // namespace f4m_1407d7a00

// @f4 0x1407d7a10
// BGSWaterCollisionManager::BGSWaterUpdateI::IsEnabled   bgswatercollisionmanager.cpp:1291
namespace f4m_1407d7a20 {
struct Data_1407d7a20
{
    uint8_t unk00[0x6c];
    int32_t index; // 0x6c, -1 when unset
};

Data_1407d7a20* bhkNPCollisionObject_GetBody(void* source);

struct Object_1407d7a20
{
    bool BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled();

    uint8_t unk00[0xc];
    uint8_t flags;  // 0x0c
    uint8_t unk0D[0x33];
    void*   source; // 0x40
};

bool Object_1407d7a20::BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled()
{
    return !(flags & 1) && bhkNPCollisionObject_GetBody(source) && bhkNPCollisionObject_GetBody(source)->index + 1 != 0;
}
}   // namespace f4m_1407d7a20

// @f4 0x1407d7a60
// BGSWaterCollisionManager::BGSWaterUpdateI::RemoveFromList   bgswatercollisionmanager.cpp:873
namespace f4m_1407d7a70 {
extern void* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        uint32_t uiFlags;
        uint8_t pad14[4];
        uint8_t ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        uint8_t spColObj[8];
        uint8_t RemovePostUpdate[48];

        void RemoveFromList();
    };
};

// src: PC_PDB_2019 0x1407d7a70
void BGSWaterCollisionManager::BGSWaterUpdateI::RemoveFromList()
{
    BGSWaterUpdateI* prev = nullptr;
    BGSWaterUpdateI* cur = (BGSWaterUpdateI*)BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (cur)
    {
        if (cur == this)
        {
            BGSWaterUpdateI* next = pNext;
            if (prev)
                prev->pNext = next;
            else
                BGSWaterCollisionManager_BGSWaterUpdateI_pHead = next;
            pNext = nullptr;
            return;
        }
        prev = cur;
        cur = cur->pNext;
    }
}
}   // namespace f4m_1407d7a70

// @f4 0x1407d7ab0
// BGSWaterCollisionManager::BGSWaterUpdateI::onTriggerEvent   bgswatercollisionmanager.cpp:1107
namespace f4m_1407d7ac0 {
// The data object: a qword at 0x00 and a count/index dword at 0x20.
struct Data {
    uint64_t field00;  // 0x00
    uint64_t field08;  // 0x08
    uint64_t field10;  // 0x10
    uint64_t field18;  // 0x18
    uint32_t index20;  // 0x20
};

// The item: a qword, two dwords at 0x08 and a kind byte at 0x11.
struct Entry {
    uint64_t field00;    // 0x00
    uint32_t values[2];  // 0x08
    uint8_t field10;     // 0x10
    uint8_t mode;        // 0x11
};

void BGSWaterCollisionManager_BGSWaterUpdateI_Add(void* self, uint32_t value, uint64_t ptr);
void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(void* self, uint32_t value, uint64_t ptr);

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent(void* self, Data* data, Entry* entry)
{
    if (entry->mode == 0) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Add(self, entry->values[1 - data->index20], data->field00);
    } else if (entry->mode == 1) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Remove(self, entry->values[1 - data->index20], data->field00);
    }
}
}   // namespace f4m_1407d7ac0

// @f4 0x1407d7b00
// BGSWaterCollisionManager::BGSWaterUpdateI::SetAllEnabled   bgswatercollisionmanager.cpp:904
namespace f4m_1407d7b10 {
extern "C" void* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

struct Node_1407d6c80 {
    void** vtable;
    uint32_t unk08;
    uint32_t flags;
    uint8_t unk10[0x18];
    Node_1407d6c80* next;
};

extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled(uint8_t flag)
{
    Node_1407d6c80* node = static_cast<Node_1407d6c80*>(BGSWaterCollisionManager_BGSWaterUpdateI_pHead);
    if (node != nullptr) {
        do {
            if (flag == 0) {
                void** vt = node->vtable;
                node->flags |= 1;
                typedef void (*Fn)(Node_1407d6c80*);
                reinterpret_cast<Fn>(vt[5])(node);
            } else {
                node->flags &= 0xFFFFFFFE;
            }
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1407d7b10

// @f4 0x1407d7b60
// BGSWaterCollisionManager::BGSWaterUpdateI::UpdateAll   bgswatercollisionmanager.cpp:978
namespace f4m_1407d7b70 {
// src: PC_PDB_2019 0x1407d7b70

struct BGSWaterCollisionManager {
    struct BGSWaterUpdateI {
        static void UpdateAll(float afDeltaTime);
    };
};


struct Entry_1407d7b70 {
    uint64_t unk00;  
    void* unk08;     
};

struct Node_1407d7b70 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20(float value) = 0;
    virtual void unk28() = 0;

    uint64_t data08;        
    uint64_t data10;        
    uint64_t data18;        
    uint64_t data20;        
    Node_1407d7b70* next;   
};

struct State_1407d7b70 {
    uint64_t unk000;  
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
    __m128 unk0d0;    
};

extern uint32_t DAT_14374a1c4;
extern uint32_t DAT_14374a1c8;
extern uint32_t DAT_14374a1cc;
extern Entry_1407d7b70* DAT_14374a1e0;
extern float DAT_14372b448;
extern float fBS2HkScaleSC_f;
extern float fDistanceLODSquared;
extern float fSplashTimer;
extern __m128 vBS2HkScaleSC_f;
extern __m128 DirectX_g_XMMask3;
extern __m128 PlayerPosition;
extern State_1407d7b70* pPlayer;
extern Node_1407d7b70* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BSTScatterTableKernel_NoOpFunctor(Entry_1407d7b70* entry, Entry_1407d7b70* other);

void BGSWaterCollisionManager::BGSWaterUpdateI::UpdateAll(float value)
{
    Entry_1407d7b70* entries = DAT_14374a1e0;
    if (entries != 0) {
        uint32_t remaining = DAT_14374a1c4;
        while (remaining--) {
            if (entries->unk08 != 0) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries);
                entries->unk08 = 0;
            }
            ++entries;
        }
    } else {
        DAT_14374a1c4 = 0;
    }

    DAT_14374a1c8 = DAT_14374a1c4;
    DAT_14374a1cc = DAT_14374a1c4;

    State_1407d7b70* pState = pPlayer;
    float scale = DAT_14372b448;
    float lod = scale * scale * fBS2HkScaleSC_f;
    __m128 vec = _mm_mul_ps(pState->unk0d0, vBS2HkScaleSC_f);
    PlayerPosition = _mm_and_ps(vec, DirectX_g_XMMask3);
    fDistanceLODSquared = lod;
    fSplashTimer = fSplashTimer - value;

    Node_1407d7b70* node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node != 0) {
        if (node->unk18())
            node->unk28();
        node = node->next;
    }

    node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node != 0) {
        if (node->unk18())
            node->unk20(value);
        node = node->next;
    }
}
}   // namespace f4m_1407d7b70

// @f4 0x1407d7ca0
// BGSWaterCollisionManager::BGSWaterUpdateI::UpdateCameraInWater   bgswatercollisionmanager.cpp:1031
namespace f4m_1407d7cb0 {
class DispatchInterface1407d7cb0_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407d7cb0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater()
{
    const uint64_t value61 = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value61;
        for (;;) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(loopValue1);
            const uint64_t callResult241 = reinterpret_cast<DispatchInterface1407d7cb0_18*>(loopValue1)->Invoke();
            if (!(static_cast<uint8_t>(callResult241) == 0)) {
                const uint64_t value311 = *reinterpret_cast<const uint64_t*>(loopValue1);
                reinterpret_cast<DispatchInterface1407d7cb0_25*>(loopValue1)->Invoke();
            }
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x28);
            loopValue1 = value401;
            if (loopValue1 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1407d7cb0

// @f4 0x1407d7d20
// BGSWaterCollisionManager::BGSWaterUpdateI::Update   bgswatercollisionmanager.cpp:918
namespace f4m_1407d7d30 {
class TESObjectCELL;
class TESWaterForm;
class hknpBSWorld;

struct hknpBodyId {
    unsigned int uiSerialAndIndex;
};

namespace BSCurrent {
    class ActionArray;
}

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTScatterTableDefaultHashPolicy;

extern void BSTScatterTableKernel_NoOpFunctor(const hknpBodyId &arKey, const hknpBodyId &arValue) throw();

template <class Key, class HashPolicy> class BSTSet {
public:
    struct Entry {
        Key kKey;
        Entry *pNext;
    };

    static bool AtOccupiedOrEnd(const Entry *apEntry, const Entry *apLast) { return apEntry >= apLast || apEntry->pNext; }

    class iterator {
    public:
        iterator(Entry *apEntry, Entry *apLast) : pCurrent(apEntry), pLast(apLast) {}
        Key operator*() const { return pCurrent->kKey; }
        void operator++() {
            do {
                ++pCurrent;
            } while (pCurrent < pLast && !pCurrent->pNext);
        }
        bool operator!=(const iterator &arRight) const { return pCurrent != arRight.pCurrent; }

    private:
        Entry *pCurrent;
        Entry *pLast;
    };

    iterator begin() {
        Entry *pentry = 0;
        Entry *plast = 0;
        if (pTable) {
            plast = pTable + uiSize;
            pentry = pTable;
            while (!AtOccupiedOrEnd(pentry, plast))
                ++pentry;
        }
        return iterator(pentry, plast);
    }

    iterator end() {
        Entry *plast = pTable ? pTable + uiSize : 0;
        return iterator(plast, plast);
    }

    template <class Functor> void ForEach(Functor aFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last && eresult == BSContainer::kContinue; ++it)
            eresult = aFunctor(*it);
    }

    void clear() {
        if (pTable) {
            Entry *pentry = pTable;
            unsigned int uicount = uiSize;
            while (uicount--) {
                if (pentry->pNext) {
                    BSTScatterTableKernel_NoOpFunctor(pentry->kKey, pentry->kKey);
                    pentry->pNext = 0;
                }
                ++pentry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char cPolicy[12];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pTerminator;
    void *pAllocator;
    Entry *pTable;
};

class bhkWorld {
public:
    char cData[0x60];
    hknpBSWorld *spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld *GetbhkWorld() const throw();
};

class TES {
public:
    TESObjectCELL *GetCurrentCell() throw();
};

extern TES *tes_f;

namespace BGSWaterCollisionManager {
    class RefInWater {
    public:
        bool Update(float afDeltaTime, float afWaterHeight, TESWaterForm *apWaterType, const BSCurrent::ActionArray *apCurrents,
                    bool abSwimmable, BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> &arBodyToRemoveSet) const throw();
    };

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();
        virtual float GetWaterHeight() const;
        virtual void RefreshCameraInWater();
        virtual bool IsEnabled() const;

    protected:
        virtual void Update(float afDeltaTime);
        virtual void ResetAllWaterRefData() const;
        virtual bool GetIsSwimmable() const;
        bool Remove(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld) throw();

    public:
        unsigned int uiFlags;
        BSTArray<RefInWater *, BSTArrayHeapAllocator> ObjectA;
        BGSWaterUpdateI *pNext;
        TESWaterForm *pWaterType;
        BSCurrent::ActionArray *pCurrents;
        void *spColObj;
        BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> RemovePostUpdate;
    };
}

// src: PC_PDB_2019 0x1407d7d30
void BGSWaterCollisionManager::BGSWaterUpdateI::Update(float afDeltaTime)
{
    float fwaterHeight = GetWaterHeight();
    unsigned int uicount = ObjectA.size;
    for (unsigned int i = 0; i < uicount; ++i) {
        RefInWater *pref = static_cast<RefInWater **>(ObjectA.data)[i];
        TESWaterForm *pwater = pWaterType;
        pref->Update(afDeltaTime, fwaterHeight, pwater, pCurrents, GetIsSwimmable(), RemovePostUpdate);
    }
    TESObjectCELL *pcell = tes_f->GetCurrentCell();
    hknpBSWorld *pworld = pcell ? pcell->GetbhkWorld()->spWorldNP : 0;
    RemovePostUpdate.ForEach([&](hknpBodyId aBodyId) -> BSContainer::ForEachResult {
        Remove(aBodyId, pworld);
        return BSContainer::kContinue;
    });
    RemovePostUpdate.clear();
}
}   // namespace f4m_1407d7d30

// @f4 0x1407d7f70
// BGSWaterCollisionManager::BGSWaterUpdateI::GetIsSwimmable   bgswatercollisionmanager.cpp:1024
namespace f4m_1407d7f80 {
// Returns a fixed byte-sized constant.
unsigned char BGSWaterCollisionManager_BGSWaterUpdateI_GetIsSwimmable() { return 1; }
}   // namespace f4m_1407d7f80

// @f4 0x1407d84f0
// BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater   bgswatercollisionmanager.cpp:1299
namespace f4m_1407d8500 {
// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventHandlerInput;
struct hknpEvent;

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};

// src: PC_PDB_2019 0x141d7f7c0
struct hknpBodyId {
    hknpBodyId();

    unsigned int index; // src: reasoned name for the body identifier
};

// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};

hknpWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* collisionObject);
hknpWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collisionObject);

// src: reasoned intrusive reference count from the water update smart pointers
struct BSIntrusiveRefCounted {
protected:
    unsigned int refCount;
};

// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkPlaceableWater : public BGSWaterUpdateI {
public:
    bhkPlaceableWater(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && bhkNPCollisionObject_GetWorld(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        bhkNPCollisionObject_AccessWorld(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkPlaceableWater");
    }
}
}   // namespace f4m_1407d8500

// @f4 0x1407d85a0
// BGSWaterCollisionManager::bhkPlaceableWater::~bhkPlaceableWater   bgswatercollisionmanager.cpp:1309
namespace f4m_1407d85b0 {
namespace BGSWaterCollisionManager
{
class bhkPlaceableWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent();
void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(void* self);
void* bhkNPCollisionObject_GetWorld(void* p);
int* bhkNPCollisionObject_GetBodyId(void* p, int* out);
void* bhkNPCollisionObject_AccessWorld(void* p);
void* hknpWorld_getEventSignal(void* z, int zero, int index);
void* hkSignal2_unsubscribe(void* set, bool* found, void* key, WaterCallback cb);

void BGSWaterCollisionManager_bhkPlaceableWater_dtor(BGSWaterCollisionManager::bhkPlaceableWater* self)
{
    self->BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater();
    if (self->unk40 != 0)
    {
        if (bhkNPCollisionObject_GetWorld(self->unk40) != 0)
        {
            WaterCallback cb = { &BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            hkSignal2_unsubscribe(
                hknpWorld_getEventSignal(bhkNPCollisionObject_AccessWorld(p), 0, *bhkNPCollisionObject_GetBodyId(p, &out48)),
                &out40, self, cb);
        }
    }
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(self);
}
}   // namespace f4m_1407d85b0

// @f4 0x1407d8650
// BGSWaterCollisionManager::bhkPlaceableWater::GetWaterHeight   bgswatercollisionmanager.cpp:1322
namespace f4m_1407d8660 {
// Returns the node that owns the water plane.  src: traced callee
extern "C" void* bhkNPCollisionObject_GetBody(void* pObject);

// The component mask for the water plane's third lane.  src: data in the
// executable (0, 0, -1, 0)
extern "C" __declspec(align(16)) const float DAT_142d025c0[4];

// The placeable water object.  src: RTTI
// (BGSWaterCollisionManager::bhkPlaceableWater)
struct bhkPlaceableWater {
    uint8_t m_pad00[0x40];
    void* m_pField40;   // +0x40
};

// Returns the masked plane vector with its third lane broadcast.
// src: RTTI (bhkPlaceableWater, virtual function slot 1)
//
// `_mm_load_ps` on the aligned mask forces the mask into xmm0 first and leaves
// the plane vector as the `andps` memory operand, which is the game's order.
__m128 BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight(bhkPlaceableWater* self)
{
    void* pNode = bhkNPCollisionObject_GetBody(self->m_pField40);

    __m128 kMask = _mm_load_ps(DAT_142d025c0);
    __m128 kValue = _mm_and_ps(kMask, *(const __m128*)((char*)pNode + 0x30));

    __m128 kPairs = _mm_or_ps(kValue, _mm_shuffle_ps(kValue, kValue, 0x4e));
    return _mm_or_ps(kPairs, _mm_shuffle_ps(kPairs, kPairs, 0xb1));
}
}   // namespace f4m_1407d8660

// @f4 0x1407d8690
// BGSWaterCollisionManager::bhkPlaceableWater::RefreshCameraInWater   bgswatercollisionmanager.cpp:1375
namespace f4m_1407d86a0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_bhkPlaceableWater_RefreshCameraInWater() {}
}   // namespace f4m_1407d86a0

// @f4 0x1407d86a0
// BGSWaterCollisionManager::bhkWaterfall::bhkWaterfall   bgswatercollisionmanager.cpp:1395
namespace f4m_1407d86b0 {
// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventHandlerInput;
struct hknpEvent;

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};

// src: PC_PDB_2019 0x141d7f7c0
struct hknpBodyId {
    hknpBodyId();

    unsigned int index; // src: reasoned name for the body identifier
};

// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};

hknpWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* collisionObject);
hknpWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collisionObject);

// src: reasoned intrusive reference count from the water update smart pointers
struct BSIntrusiveRefCounted {
protected:
    unsigned int refCount;
};

// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkWaterfall : public BGSWaterUpdateI {
public:
    bhkWaterfall(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkWaterfall::bhkWaterfall(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && bhkNPCollisionObject_GetWorld(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        bhkNPCollisionObject_AccessWorld(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkWaterfall");
    }
}
}   // namespace f4m_1407d86b0

// @f4 0x1407d8800
// BGSWaterCollisionManager::bhkWaterfall::GetWaterHeight   bgswatercollisionmanager.cpp:1416
namespace f4m_1407d8810 {
// Clears the vector result and returns zero.
float BGSWaterCollisionManager_bhkWaterfall_GetWaterHeight()
{
    return 0.0f;
}
}   // namespace f4m_1407d8810

// @f4 0x1407d8810
// BGSWaterCollisionManager::bhkWaterfall::Update   bgswatercollisionmanager.cpp:1424
namespace f4m_1407d8820 {
class ActionArray;
struct hknpBodyId {
    uint32_t value;
};

// Reference-counted handle target; its vtable and count live in the subobject at +0x20.
class RefCountBase {
public:
    virtual void Release();
    virtual void DeleteThis();
    uint32_t refCount;  // +8
};

class TESObjectREFR {
public:
    void* vtable;              // +0
    uint64_t unk08;            // +8
    uint64_t unk10;            // +0x10
    uint64_t unk18;            // +0x18
    RefCountBase handleRef;    // +0x20
};

struct SmartPtr {
    TESObjectREFR* object;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI {
    public:
        virtual ~BGSWaterUpdateI();
        virtual void Update(float afDeltaTime) = 0;
        uint64_t unk08;
    };

    class bhkWaterfall : public BGSWaterUpdateI {
    public:
        virtual void Update(float afDeltaTime);  // src: PC_PDB_2019 0x1407d8820

        struct WaterBodyList {
            uint32_t capacityAndFlags;  // +0
            union {
                hknpBodyId inlineBody;
                hknpBodyId* bodyIds;
            };  // +8
            uint32_t bodyCount;  // +0x10
        };

        struct WaterUpdate {
            WaterBodyList bodies;  // +0
            uint32_t objectHandle; // +0x18
        };

        WaterUpdate** updates;      // +0x10
        uint64_t unk18;             // +0x18
        uint32_t updateCount;       // +0x20
        uint32_t unk24;             // +0x24
        uint64_t unk28;             // +0x28
        uint64_t unk30;             // +0x30
        const ActionArray* current; // +0x38
    };
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, SmartPtr* out);
extern "C" void BGSWaterCollisionManager_ApplyCurrent(float delta, TESObjectREFR* target, hknpBodyId bodyId, const ActionArray& current);

void BGSWaterCollisionManager::bhkWaterfall::Update(float afDeltaTime) {
    uint32_t iSize = updateCount;
    if (iSize != 0) {
        int64_t remaining = iSize;
        uint64_t byteOffset = 0;
        do {
            WaterUpdate* update = *(WaterUpdate**)((char*)updates + byteOffset);
            const ActionArray* current = this->current;
            if (current != nullptr) {
                SmartPtr smart;
                smart.object = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer(&update->objectHandle, &smart);
                SmartPtr held = smart;
                if (held.object != nullptr) {
                    for (uint32_t bodyIndex = 0; bodyIndex < update->bodies.bodyCount; ++bodyIndex) {
                        const hknpBodyId* ids = (update->bodies.capacityAndFlags & 0x80000000u) != 0
                                                    ? &update->bodies.inlineBody
                                                    : update->bodies.bodyIds;
                        BGSWaterCollisionManager_ApplyCurrent(afDeltaTime, held.object, ids[bodyIndex], *current);
                    }

                    RefCountBase* ref = &held.object->handleRef;
                    if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3ff) == 0) {
                        ref->DeleteThis();
                    }
                }
            }
            byteOffset += 8;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1407d8820

// @f4 0x1407d8920
// BGSWaterCollisionManager::bhkWaterfall::ResetAllWaterRefData   bgswatercollisionmanager.cpp:1414
namespace f4m_1407d8930 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_bhkWaterfall_ResetAllWaterRefData() {}
}   // namespace f4m_1407d8930

// @f4 0x1407d8930
// BGSWaterCollisionManager::bhkWaterfall::GetIsSwimmable   bgswatercollisionmanager.cpp:1415
namespace f4m_1407d8940 {
// Returns false.
bool BGSWaterCollisionManager_bhkWaterfall_GetIsSwimmable() { return false; }
}   // namespace f4m_1407d8940

// @f4 0x1407d8d70
// BGSWaterCollisionManager::AutoWater::~AutoWater   bgswatercollisionmanager.cpp:1488
namespace f4m_1407d8d80 {
namespace BGSWaterCollisionManager
{
class AutoWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent();
void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(void* self);
void* bhkNPCollisionObject_GetWorld(void* p);
int* bhkNPCollisionObject_GetBodyId(void* p, int* out);
void* bhkNPCollisionObject_AccessWorld(void* p);
void* hknpWorld_getEventSignal(void* z, int zero, int index);
void* hkSignal2_unsubscribe_2(void* set, bool* found, void* key, WaterCallback cb);

void BGSWaterCollisionManager_AutoWater_dtor(BGSWaterCollisionManager::AutoWater* self)
{
    self->BGSWaterCollisionManager::AutoWater::AutoWater();
    if (self->unk40 != 0)
    {
        if (bhkNPCollisionObject_GetWorld(self->unk40) != 0)
        {
            WaterCallback cb = { &BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            hkSignal2_unsubscribe_2(
                hknpWorld_getEventSignal(bhkNPCollisionObject_AccessWorld(p), 0, *bhkNPCollisionObject_GetBodyId(p, &out48)),
                &out40, self, cb);
        }
    }
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(self);
}
}   // namespace f4m_1407d8d80

// @f4 0x1407d8e20
// BGSWaterCollisionManager::AutoWater::GetWaterHeight   bgswatercollisionmanager.cpp:1505
namespace f4m_1407d8e30 {
extern __declspec(align(16)) const float DAT_142d025c0[4];

struct MaskedState_1407d8e30 {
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
    __m128 mask;
};

__m128 BGSWaterCollisionManager_AutoWater_GetWaterHeight(const MaskedState_1407d8e30* state)
{
    const __m128 constant = _mm_load_ps(DAT_142d025c0);
    __m128 result = _mm_and_ps(constant, state->mask);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    return result;
}
}   // namespace f4m_1407d8e30

// @f4 0x1407d8e50
// BGSWaterCollisionManager::AutoWater::IsEnabled   bgswatercollisionmanager.cpp:1496
namespace f4m_1407d8e60 {
// src: reasoned name
struct Object {
    char unknown000[0xc];
    uint8_t flags;
    char unknown00d[0x33];
    void* data;

    bool BGSWaterCollisionManager_AutoWater_IsEnabled() const;
};

// True when flag 1 is clear and there is data.
bool Object::BGSWaterCollisionManager_AutoWater_IsEnabled() const
{
    return !(flags & 1) && data != 0;
}
}   // namespace f4m_1407d8e60

// @f4 0x1407d9310
// BGSWaterCollisionManager::FindByHandle   bgswatercollisionmanager.cpp:764
namespace f4m_1407d9320 {
// src: REASONED compares the selected object field with the supplied field.
bool CompareDwordAt18WithArgumentField0E(const uint32_t* fields, const uint32_t* expected) {
    return fields[6] == expected[0];
}
}   // namespace f4m_1407d9320

// @f4 0x1407d9320
// BGSWaterCollisionManager::FindByBodyId   bgswatercollisionmanager.cpp:770
namespace f4m_1407d9330 {
struct hknpBodyId {
    uint32_t value;
};

struct BGSWaterCollisionManager {
    class RefInWater {
    public:
        struct BodyIdArray {
            uint32_t capacityAndFlags;
            uint32_t pad04;
            union {
                hknpBodyId* heapEntries;
                hknpBodyId localEntries[1];
            };
            uint32_t size;
        };

        BodyIdArray BodyIdA;
        uint32_t hRef;
        hknpBodyId CameraBodyId;
    };

    static bool FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x1407d9330
bool BGSWaterCollisionManager::FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId)
{
    int index = -1;
    for (uint32_t i = 0; i < apObject1->BodyIdA.size && index == -1; ++i) {
        hknpBodyId const* entries = (apObject1->BodyIdA.capacityAndFlags & 0x80000000)
            ? apObject1->BodyIdA.localEntries
            : apObject1->BodyIdA.heapEntries;
        if (entries[i].value == aBodyId.value)
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace f4m_1407d9330

// @f4 0x1407d94b0
// <lambda_88d50a503d50315095209e347da75963>::operator()   bgswatercollisionmanager.cpp:940
namespace f4m_1407d94c0 {
struct First;
struct Second;
struct Item;
void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(First* first, Item* item, Second* second);

// A callback's captured state.  src: reasoned name
struct Capture {
    First* first;
    Second** second;
};

// Hands each item to the captured state; always continues.
int lambda_88d50a50_op_call(const Capture* capture, Item* item)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_Remove(capture->first, item, *capture->second);
    return 1;
}
}   // namespace f4m_1407d94c0

// @f4 0x1407d94f0
// <lambda_8863b402a64bb150196c1fb2025357ce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d9500 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8863b402_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d9500

// @f4 0x1407d9570
// <lambda_4cca1c7edd788a00a15922d94bfc0518>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d9580 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4cca1c7e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d9580

// @f4 0x1407d9600
// <lambda_f94e63a801a020698eab5d6fdbb8fde4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d9610 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f94e63a8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407d9610

// @f4 0x1407d9650
// <lambda_f94e63a801a020698eab5d6fdbb8fde4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407d9660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f94e63a8(ManagedObject* const& object)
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
}   // namespace f4m_1407d9660

// @f4 0x1407d96d0
// <lambda_32451c1fd8868307f9eba5770277f828>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d96e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_32451c1f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407d96e0

// @f4 0x1407d96f0
// <lambda_32451c1fd8868307f9eba5770277f828>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407d9700 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_32451c1f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407d9700

// @f4 0x1407d9820
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:606
namespace f4m_1407d9830 {
struct ScatterTableEntry1407d9830
{
    uint32_t key;
    ScatterTableEntry1407d9830* next;
};

struct ScatterTable1407d9830
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1407d9830* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1407d9830(ScatterTable1407d9830* table, ScatterTableEntry1407d9830* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1407d9830* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1407d9830* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1407d9830* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1407d9830

// @f4 0x1407d9910
// Find<BGSWaterCollisionManager::RefInWater *,bool __cdecl(BGSWaterCollisionManager::RefInWater const *,hknpBodyId),BSTArrayHeapAllocator,hknpBodyId>   bstarrayalg.h:197
namespace f4m_1407d9920 {
// Finds, from a start index on, the first element of an array that a test function accepts for a given value, and
// answers its index (-1 when there is none). Here: the water collision manager's references in water, tested
// against a physics body id.
// Names from the PDB (src: PDB 1.10.155): the Find template, QBuffer, BGSWaterCollisionManager::RefInWater, hknpBodyId and its
// handle value; the array is a private stand-in over include/ BSTArray.h until the BSTArray template arrives.

// src: PDB 1.10.155 (a Havok physics body handle)
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class BGSWaterCollisionManager
{
public:
    class RefInWater;
};

// BSTArray<T, Allocator>: only what this function reads.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Function, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& array, const Key& value, uint32_t startIndex, Function* test)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array.QSize();
    for (uint32_t i = startIndex; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (test(array[i], value))
            index = i;
    }
    return index;
}

template uint32_t Find<BGSWaterCollisionManager::RefInWater*,
                       bool(const BGSWaterCollisionManager::RefInWater*, hknpBodyId), BSTArrayHeapAllocator,
                       hknpBodyId>(const BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>& array,
                                   const hknpBodyId& value, uint32_t startIndex,
                                   bool (*test)(const BGSWaterCollisionManager::RefInWater*, hknpBodyId));
}   // namespace f4m_1407d9920

// @f4 0x1407d99a0
// Find<BGSWaterCollisionManager::RefInWater *,bool __cdecl(BGSWaterCollisionManager::RefInWater const *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >),BSTArrayHeapAllocator,BSPointerHandl   bstarrayalg.h:197
namespace f4m_1407d99b0 {
template<class T> struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() const { return static_cast<T*>(data); }
};
uint32_t Find_f(PointerArray<void*>* array, const uint32_t* key, uint32_t start,
    bool (*predicate)(void* item, uint32_t* key))
{
    uint32_t size = array->size;
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < size && result == 0xffffffff; ++i)
    {
        uint32_t current = *key;
        if (predicate(array->items()[i], &current))
            result = i;
    }
    return result;
}
}   // namespace f4m_1407d99b0

// @f4 0x1407d9a20
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::ForEach<<lambda_7caa45bbede2d6866a8b192258b6a05f> >   bstarray.h:700
namespace f4m_1407d9a30 {
struct Item;
struct Context;

uint32_t lambda_7caa45bb_op_call(Context* context, Item* item);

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
        result = lambda_7caa45bb_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1407d9a30

// @f4 0x1407d9a90
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_88d50a503d50315095209e347da75963> >   bstset.h:102
namespace f4m_1407d9aa0 {
extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(void* ctx, uint32_t key, void* extra);
struct _1407d9aa0_Ctx {
    void* p0;
    void** p8;
};
struct _1407d9aa0_Entry {
    uint32_t key;
    uint32_t pad04;
    _1407d9aa0_Entry* next;
};

struct _1407d9aa0_Iter {
    _1407d9aa0_Entry* cur;
    _1407d9aa0_Entry* end;

    _1407d9aa0_Iter(_1407d9aa0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1407d9aa0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1407d9aa0_Entry* entries;

    _1407d9aa0_Iter Begin() const {
        return _1407d9aa0_Iter(entries, cap);
    }

    _1407d9aa0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1407d9aa0
void _1407d9aa0_TraverseEntries(_1407d9aa0_Table* table, _1407d9aa0_Ctx* ctx) {
    _1407d9aa0_Iter it = table->Begin();
    _1407d9aa0_Entry* end = table->End();
    while (it.cur != end) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Remove(ctx->p0, it.cur->key, *ctx->p8);
        it.Advance();
    }
}
}   // namespace f4m_1407d9aa0

// @f4 0x1407d9b30
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1505
namespace f4m_1407d9b40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The id of a physics body.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (32 bits)
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// The physics world.  src: RTTI
class hknpBSWorld;

// The water collision manager.  src: modding community (Buffout 4 PDB, name)
class BGSWaterCollisionManager {
public:
    // One update of the water collision.  src: modding community (Buffout 4 PDB, name)
    class BGSWaterUpdateI {
    public:
        // BGSWaterCollisionManager::BGSWaterUpdateI::Remove  // src: modding community (Buffout 4 PDB)
        void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(hknpBodyId body, hknpBSWorld* world);
    };
};

// A hash table: a set of physics body ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BodySet {
public:
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_88d50a503d50315095209e347da75963_: removes each body from the update (its type has no name in C++).
struct RemoveBodies {
    void operator()(hknpBodyId body) const
    {
        update->BGSWaterCollisionManager_BGSWaterUpdateI_Remove(body, world);
    }

    BGSWaterCollisionManager::BGSWaterUpdateI* update;
    hknpBSWorld*& world;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BodySet::BSTScatterTableBase_ForEachImpl<SetForEachConstShimFunctor<RemoveBodies>>(SetForEachConstShimFunctor<RemoveBodies>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1407d9b40

// @f4 0x1407d9c30
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hknp   hksignalslots.hxx:97
namespace f4m_1407d9c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142d02928[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142d02928);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1407d9c40

// @f4 0x1407d9cc0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput cons   hksignalslots.hxx:97
namespace f4m_1407d9cd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142d028e8[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_2(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142d028e8);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1407d9cd0

// @f4 0x1407d9d50
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,h   hksignalslots.hxx:97
namespace f4m_1407d9d60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct MemoryRouter
{
    std::aligned_storage<0x58, 8>::type routerState;
    HavokAllocator* heap;
};

struct Waterfall;

struct MemberCallback
{
    uintptr_t method;
    int32_t thisAdjustment;
};

struct WaterfallSlot;
extern const void* const DAT_142c86ac8[];

struct SlotLink
{
    const void* const* dispatch;
    WaterfallSlot* next;

    SlotLink(const uintptr_t& head) : dispatch(DAT_142c86ac8)
    {
        next = reinterpret_cast<WaterfallSlot*>(head & ~uintptr_t(3));
    }
};

struct WaterfallSignal;

struct WaterfallSlot : SlotLink
{
    struct Receiver
    {
        Waterfall* target;
        explicit Receiver(Waterfall* waterfall) : target(waterfall) {}
    } receiver;
    MemberCallback callback;

    WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler);
};

struct WaterfallSignal
{
    uintptr_t taggedHead;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* const DAT_142c86ac8[];
extern const void* const DAT_142d02908[];

inline WaterfallSlot::WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler)
    : SlotLink(signal->taggedHead), receiver(target)
{
    signal->taggedHead = (static_cast<uint32_t>(signal->taggedHead) & 3) |
                         reinterpret_cast<uintptr_t>(this);
    dispatch = DAT_142d02908;
    _mm_storeu_ps(reinterpret_cast<float*>(&callback), handler);
}

WaterfallSlot* hkSignal2_subscribe_3(WaterfallSignal* signal, Waterfall* receiver,
                            const MemberCallback& callback)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    WaterfallSlot* slot = static_cast<WaterfallSlot*>(router->heap->Allocate(sizeof(WaterfallSlot)));
    return slot ? new (slot) WaterfallSlot(signal, receiver,
        _mm_loadu_ps(reinterpret_cast<const float*>(&callback))) : 0;
}
}   // namespace f4m_1407d9d60

// @f4 0x1407d9de0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::unsubscribe<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hk   hksignalslots.hxx:110
namespace f4m_1407d9df0 {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407d9df0

// @f4 0x1407d9e00
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::unsubscribe<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput co   hksignalslots.hxx:110
namespace f4m_1407d9e10 {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407d9e10

// @f4 0x1407d9e20
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::unsubscribe<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &   hksignalslots.hxx:110
namespace f4m_1407d9e30 {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407d9e30

// @f4 0x1407d9e40
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407d9e50 {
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
}   // namespace f4m_1407d9e50

// @f4 0x1407d9f80
// BGSWaterCollisionManager::BGSWaterUpdateI::BGSWaterUpdateI   bgswatercollisionmanager.h:95
namespace f4m_1407d9f90 {
extern char DAT_1437187b8;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);
void BSTArrayBase_ctor(BSTArrayBase* a);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct ObjectArray
{
    ObjectArray() throw() { BSTArrayHeapAllocator_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct RemoveSet
{
    RemoveSet() throw() : uiSize(0), uiFreeCount(0), uiFreeIdx(0), pEol(&DAT_1437187b8), pTable(0) {}
    char pad[12];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    void* pEol;
    void* pPad;
    void* pTable;
};

class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI;
    static BGSWaterUpdateI* spListHead;
};

class BGSWaterCollisionManager::BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI();
    virtual ~BGSWaterUpdateI();

    uint32_t uiFlags;                       // 0x0c
    ObjectArray ObjectA;                    // 0x10
    BGSWaterUpdateI* pNext;                 // 0x28
    void* pWaterType;                       // 0x30
    void* pCurrents;                        // 0x38
    void* spColObj;                         // 0x40
    RemoveSet RemovePostUpdate;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

// src: PC_PDB_2019 0x1407d9f90
BGSWaterCollisionManager::BGSWaterUpdateI::BGSWaterUpdateI()
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(0)
{
    BGSWaterUpdateI* head = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    BGSWaterUpdateI* p = head;
    bool found = false;
    while (p) {
        if (found)
            break;
        if (p == this)
            found = true;
        else
            p = p->pNext;
    }
    if (!found) {
        pNext = head;
        BGSWaterCollisionManager_BGSWaterUpdateI_pHead = this;
    }
}
}   // namespace f4m_1407d9f90

// @f4 0x1407da030
// BGSWaterCollisionManager::RefInWater::RefInWater   bgswatercollisionmanager.cpp:596
namespace f4m_1407da040 {
struct hknpBodyId { unsigned int value; hknpBodyId() : value(0x7fffffff) {} };
template<int Size> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Size]; } buffer;
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}
    unsigned int GetCapacity() const { return capacity & 0x7fffffff; }
    void* GetData() {return (capacity & 0x80000000) ? buffer.local : buffer.heap;}
};
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedArrayBase : BSTArrayBase {ConstructedArrayBase() {BSTArrayBase_ctor(this);}};
template<class T,int Count> class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T)*Count>, public ConstructedArrayBase
{
public:
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(T)*Count> > allocator(this);
        unsigned int index=this->AddUninitialized(allocator,this->GetCapacity(),sizeof(T));
        if(index != 0xffffffff) new (static_cast<T*>(this->GetData())+index) T(value);
    }
};
template<int Bits,int GenerationBits> class BSUntypedPointerHandle {public: unsigned int value;};
template<class T,class Base> class BSPointerHandle : public Base {};
class TESObjectREFR;
class BGSWaterCollisionManager
{
public:
    class RefInWater
    {
        BSTSmallArray<hknpBodyId,1> BodyIdA;
        BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hRef;
        hknpBodyId CameraBodyId;
    public:
        RefInWater(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahRef,hknpBodyId aBodyId,bool aIsCamera);
    };
};
// src: PC_PDB_2019 0x1407da040
BGSWaterCollisionManager::RefInWater::RefInWater(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahRef,hknpBodyId aBodyId,bool aIsCamera) : hRef(ahRef), CameraBodyId(aIsCamera ? aBodyId : hknpBodyId()) { BodyIdA.push_back(aBodyId); }
}   // namespace f4m_1407da040

// @f4 0x1407da0f0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::~BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407da100 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSWaterCollisionManager_RefInWaterPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407da100

// @f4 0x1407da180
// BGSWaterCollisionManager::RefInWater::~RefInWater
namespace f4m_1407da190 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BGSWaterCollisionManager_RefInWater_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BGSWaterCollisionManager_RefInWater_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1407da190

// @f4 0x1407da1c0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hkn   hksignalslots.hxx:51
namespace f4m_1407da1d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* Allocate(int32_t size);
};

struct MemoryRouter
{
    uint8_t routerState[0x58];
    HavokAllocator* heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void* hkSignal2_MemberSlot_op_new()
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t allocationSize = 0x28;
    return router->heap->Allocate(allocationSize);
}
}   // namespace f4m_1407da1d0

// @f4 0x1407da1f0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput con   hksignalslots.hxx:51
namespace f4m_1407da200 {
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
void* hkSignal2_MemberSlot_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1407da200

// @f4 0x1407da220
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,   hksignalslots.hxx:51
namespace f4m_1407da230 {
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
void* hkSignal2_MemberSlot_op_new_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1407da230

// @f4 0x1407da250
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hkn   hksignalslots.hxx:51
namespace f4m_1407da260 {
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
void hkSignal2_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_1407da260

// @f4 0x1407da290
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput con   hksignalslots.hxx:51
namespace f4m_1407da2a0 {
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
void hkSignal2_MemberSlot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_1407da2a0

// @f4 0x1407da2d0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,   hksignalslots.hxx:51
namespace f4m_1407da2e0 {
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
void hkSignal2_MemberSlot_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_1407da2e0

// @f4 0x1407da310
// BGSWaterCollisionManager::AutoWater::operator delete   bgswatercollisionmanager.h:208
namespace f4m_1407da320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BGSWaterCollisionManager_AutoWater_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1407da320

// @f4 0x1407da410
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_88d50a503d50315095209e347da75963> >::operator()   bstset.h:155
namespace f4m_1407da420 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_8;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned int u0;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(unsigned __int64, unsigned int, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_op_call(Object* apThis, Arg1* apArg1)
{
	BGSWaterCollisionManager_BGSWaterUpdateI_Remove(apThis->p0->u0, apArg1->u0, apThis->p0->p8->u0);
	return 1;
}
}   // namespace f4m_1407da420

// @f4 0x1407da450
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hkn
namespace f4m_1407da460 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfAutoWater; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfAutoWater(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1407da460

// @f4 0x1407da490
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput con
namespace f4m_1407da4a0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkPlaceableWater; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkPlaceableWater(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1407da4a0

// @f4 0x1407da4d0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,
namespace f4m_1407da4e0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkWaterfall; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkWaterfall(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1407da4e0

// @f4 0x1407da510
// BGSWaterCollisionManager::AutoWater::`scalar deleting destructor'
namespace f4m_1407da520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSWaterCollisionManager_AutoWater_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSWaterCollisionManager_AutoWater_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSWaterCollisionManager_AutoWater_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1407da520

// @f4 0x1407da570
// BGSWaterCollisionManager::BGSWaterUpdateI::`scalar deleting destructor'
namespace f4m_1407da580 {
// Forward declarations

struct BGSWaterCollisionManager_BGSWaterUpdateI { // src: PDB 1.10.155
    // BSIntrusiveRefCounted base (vtable pointer at offset 0)
};

extern void *DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(BGSWaterCollisionManager_BGSWaterUpdateI *this_ptr);
void MemoryManager_UpdateInitState(void *a1, unsigned int *a2);
void MemoryManager_Deallocate(void *a1, void *a2, int a3);

BGSWaterCollisionManager_BGSWaterUpdateI *BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_destructor(
    BGSWaterCollisionManager_BGSWaterUpdateI *this_ptr, int flags)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(this_ptr);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this_ptr, 0);
    }
    return this_ptr;
}
}   // namespace f4m_1407da580

// @f4 0x1407da5d0
// BGSWaterCollisionManager::RefInWater::`scalar deleting destructor'
namespace f4m_1407da5e0 {
struct OwnedObject;

struct InnerArray_1407da5e0
{
    uint32_t size;                   
    uint32_t unk04;                  
    void* data;                      
};

struct DataOwner_1407da5e0
{
    uint32_t flags;                  
    uint32_t unk04;                  
    void* data;                      
    InnerArray_1407da5e0 array;      
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void BSTSmallArrayHeapAllocatorCore_Deallocate(DataOwner_1407da5e0*);
void BSTArrayBase_dtor(InnerArray_1407da5e0*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

DataOwner_1407da5e0* BGSWaterCollisionManager_RefInWater_scalar_deleting_destructor(DataOwner_1407da5e0* object, uint32_t flags)
{
    void* data = (object->flags & 0x80000000u) ? (void*)&object->data : object->data;
    if (data != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace f4m_1407da5e0

// @f4 0x1407da650
// BGSWaterCollisionManager::bhkPlaceableWater::`scalar deleting destructor'
namespace f4m_1407da660 {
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

class bhkPlaceableWater;

void BGSWaterCollisionManager_bhkPlaceableWater_dtor(bhkPlaceableWater* object);

// Placeable water collision object (BGSWaterCollisionManager::bhkPlaceableWater).
class bhkPlaceableWater
{
public:
    bhkPlaceableWater* BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
bhkPlaceableWater* bhkPlaceableWater::BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_destructor(uint32_t flags)
{
    BGSWaterCollisionManager_bhkPlaceableWater_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1407da660

// @f4 0x1407da6b0
// BGSWaterCollisionManager::bhkWaterfall::`scalar deleting destructor'
namespace f4m_1407da6c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSWaterCollisionManager_bhkWaterfall_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSWaterCollisionManager_bhkWaterfall_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407da6c0

// @f4 0x1407da710
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407da720 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1407da720

// @f4 0x1407da770
// BGSWaterCollisionManager::RefInWater::AddIfNew   bgswatercollisionmanager.cpp:605
namespace f4m_1407da780 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator;

struct hknpBodyId
{
    uint32_t value;
};

uint32_t BSTArrayBase_AddUninitialized(void* arrayBase, void* functor, uint32_t capacity, uint32_t elemSize);

namespace BGSWaterCollisionManager {

struct RefInWater
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        uint32_t local[2];
        uint32_t* heap;
    } data;
    uint32_t size;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t cameraBodyId;

    uint32_t* GetData()
    {
        return (capacity & 0x80000000U) ? data.local : data.heap;
    }

    // src: PC_PDB_2019 0x1407da780
    bool AddIfNew(hknpBodyId aBodyId, bool aIsCamera);
};

bool RefInWater::AddIfNew(hknpBodyId aBodyId, bool aIsCamera)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        uint32_t* buf = (capacity & 0x80000000U) ? data.local : data.heap;
        if (buf[i] == aBodyId.value)
        {
            found = i;
        }
    }

    bool isNew = (found == 0xFFFFFFFF);
    if (isNew)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(reinterpret_cast<BSTSmallArrayHeapAllocator<4>*>(this));
        uint32_t idx = BSTArrayBase_AddUninitialized(&size, &functor, capacity & 0x7FFFFFFFU, sizeof(uint32_t));
        if (idx != 0xFFFFFFFF)
        {
            uint32_t* buf = (capacity & 0x80000000U) ? data.local : data.heap;
            uint32_t* slot = buf + idx;
            if (slot)
            {
                *slot = aBodyId.value;
            }
        }
        if (aIsCamera)
        {
            cameraBodyId = aBodyId.value;
        }
    }
    return isNew;
}

} // namespace BGSWaterCollisionManager
}   // namespace f4m_1407da780

// @f4 0x1407da860
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407da870 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSWaterCollisionManager_RefInWaterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace f4m_1407da870

// @f4 0x1407da8a0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407da8b0 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSWaterCollisionManager_RefInWaterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407da8b0

// @f4 0x1407da8d0
// BGSWaterCollisionManager::RefInWater::ContainsBody   bgswatercollisionmanager.cpp:627
namespace f4m_1407da8e0 {
struct hknpBodyId
{
    uint32_t value;
};

namespace BGSWaterCollisionManager
{
    class RefInWater
    {
    public:
        bool ContainsBody(hknpBodyId aBodyId) const;

        uint32_t capacity;          // 0x00 (top bit: inline storage in use)
        char pad04[4];
        union
        {
            hknpBodyId* heapData;   // 0x08
            hknpBodyId inlineData[1];
        };
        uint32_t size;              // 0x10
    };
}

// src: PC_PDB_2019 0x1407da8e0
bool BGSWaterCollisionManager::RefInWater::ContainsBody(hknpBodyId aBodyId) const
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i)
    {
        if (((capacity & 0x80000000) ? inlineData : heapData)[i].value == aBodyId.value)
            found = i;
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1407da8e0

// @f4 0x1407da980
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1133
namespace f4m_1407da990 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_1407da990

// @f4 0x1407daa10
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_1407daa20 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1407daa20 { uint32_t key; Entry_1407daa20* next; };

struct Table_1407daa20 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1407daa20* sentinel;
    uint8_t pad18[0x8];
    Entry_1407daa20* entries;

    __forceinline Entry_1407daa20* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1407daa20* result = 0;
        if (entries) {
            Entry_1407daa20* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1407daa20 {
    uint8_t pad0[0x8];
    Table_1407daa20 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_1407daa20(Owner_1407daa20* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_1407daa20

// @f4 0x1407daad0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407daae0 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSWaterCollisionManager_RefInWaterPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace f4m_1407daae0

// @f4 0x1407daba0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:691
namespace f4m_1407dabb0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_1407dabb0

// @f4 0x1407dabc0
// BGSWaterCollisionManager::RefInWater::Remove   bgswatercollisionmanager.cpp:635
namespace f4m_1407dabd0 {
// src: PC_PDB_2019 0x1407dabd0

struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int v) : hkHandle(v) {}
    hknpBodyId(const hkHandle& o) : hkHandle(o) {}
};

template <class T, class Handle>
class BSPointerHandle {
public:
    unsigned int bits;
};

class TESObjectREFR;
template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle;

template <uint32_t NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };

    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T* QData() { return (T*)Allocator::Data(); }
    __forceinline const T* QData() const { return (const T*)Allocator::Data(); }

    __forceinline uint32_t Find(const T& val) const {
        uint32_t found = (uint32_t)-1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && found == (uint32_t)-1; ++i) {
            if (QData()[i] == val) {
                found = i;
            }
        }
        return found;
    }

    __forceinline void RemoveFast(uint32_t index, uint32_t count = 1) {
        uint32_t tail = size - index - count;
        uint32_t moveCount = (tail < count) ? tail : count;
        uint32_t srcIndex = size - moveCount;
        MoveItems(QData(), index, srcIndex, moveCount, sizeof(T));
        size -= count;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

namespace BGSWaterCollisionManager {
class RefInWater {
public:
    BSTSmallArray<hknpBodyId, 1> BodyIdA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    hknpBodyId CameraBodyId;

    unsigned int Remove(hknpBodyId aBodyId);
};
}

unsigned int BGSWaterCollisionManager::RefInWater::Remove(hknpBodyId aBodyId) {
    uint32_t idx = BodyIdA.Find(aBodyId);
    if (idx != (uint32_t)-1) {
        BodyIdA.RemoveFast(idx, 1);
        if (aBodyId == CameraBodyId) {
            CameraBodyId = hknpBodyId::invalid();
        }
    }
    return BodyIdA.QSize();
}
}   // namespace f4m_1407dabd0

// @f4 0x1407dac90
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_1407daca0 {
struct UnkMap_1407daca0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1407daca0
{
    uint64_t unk00;
    UnkMap_1407daca0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1407daca0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement(UnkOwner_1407daca0* a_this, const uint32_t* a_key)
{
    UnkMap_1407daca0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1407daca0

// @f4 0x1407dace0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407dacf0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1407dacf0

// @f4 0x1407dad40
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1159
namespace f4m_1407dad50 {
struct UnkMap_1407dad50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1407dad50* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1407dad50* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1407dad50

// @f4 0x1407db0d0
// BGSWaterCollisionManager::RefInWater::UpdateCurrents   bgswatercollisionmanager.cpp:723
namespace f4m_1407db0e0 {
// addr: 0x1407db0e0
// src: reasoned, PC_PDB_2019 0x1407db0e0 RefInWater::UpdateCurrents

struct BSHandleRefObject_1407db0e0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1407db0e0
{
    char pad00[0x20];
    BSHandleRefObject_1407db0e0 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_1407db0e0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct hknpBodyId_1407db0e0
{
    uint32_t value;
};

struct ActionArray_1407db0e0
{
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiEffectiveSize;
    uint32_t uiCount;
};

struct BSTSmallArray_1407db0e0
{
    uint32_t uiAllocSize;
    union
    {
        hknpBodyId_1407db0e0* pData;
        hknpBodyId_1407db0e0 Local[1];
    };
    uint32_t uiSize;

    hknpBodyId_1407db0e0* GetData() throw()
    {
        return (uiAllocSize & 0x80000000) ? Local : pData;
    }
};

struct RefInWater_1407db0e0
{
    void BGSWaterCollisionManager_RefInWater_UpdateCurrents(float afDeltaTime, const ActionArray_1407db0e0* apCurrents);

    BSTSmallArray_1407db0e0 BodyIdA;
    uint32_t hRef;
    hknpBodyId_1407db0e0 CameraBodyId;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_1407db0e0** out) throw();
void BGSWaterCollisionManager_ApplyCurrent(float afDeltaTime, TESObjectREFR_1407db0e0* apRef, hknpBodyId_1407db0e0 aBodyId, const ActionArray_1407db0e0& apCurrents) throw();

struct RefHolder_1407db0e0
{
    TESObjectREFR_1407db0e0* m_pObject;
    RefHolder_1407db0e0(TESObjectREFR_1407db0e0* p) throw() : m_pObject(p) {}
    ~RefHolder_1407db0e0() throw() { m_pObject->DecRefCount(); }
};

void RefInWater_1407db0e0::BGSWaterCollisionManager_RefInWater_UpdateCurrents(float afDeltaTime, const ActionArray_1407db0e0* apCurrents)
{
    if (apCurrents)
    {
        TESObjectREFR_1407db0e0* spref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&hRef, &spref);
        if (spref)
        {
            RefHolder_1407db0e0 ref(spref);
            for (uint32_t i = 0; i < BodyIdA.uiSize; ++i)
                BGSWaterCollisionManager_ApplyCurrent(afDeltaTime, ref.m_pObject, BodyIdA.GetData()[i], *apCurrents);
        }
    }
}
}   // namespace f4m_1407db0e0

// @f4 0x1407db190
// hknpWorld::accessMotionPropertiesLibrary   hknpworld.inl:392
namespace f4m_1407db1a0 {
// The first sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct Sub
{
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct Self
{
    uint8_t m_pad000[0x5d0];
    void* m_pField5d0;   // +0x5d0
    uint8_t m_pad5d8[0xb8];
    Sub m_sub690;        // +0x690
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle
{
    Sub* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* hknpWorld_accessMotionPropertiesLibrary(Self* self)
{
    SubHandle handle;
    handle.m_pSub = &self->m_sub690;

    hknpThreadSafetyCheck_acquireWriteAccess(handle.m_pSub);
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);

    void* r = self->m_pField5d0;

    hknpThreadSafetyCheck_releaseWriteAccess(handle.m_pSub);
    return r;
}
}   // namespace f4m_1407db1a0

// @f4 0x1407db200
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hkn   hksignalslots.hxx:58
namespace f4m_1407db210 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_1407db210

// @f4 0x1407db210
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput con   hksignalslots.hxx:58
namespace f4m_1407db220 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_2(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_1407db220

// @f4 0x1407db220
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,   hksignalslots.hxx:58
namespace f4m_1407db230 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_3(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_1407db230

// @f4 0x1407db230
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1407db240 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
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
}   // namespace f4m_1407db240

// @f4 0x1407db260
// hknpMotionPropertiesLibrary::getEntry   hknpmotionpropertieslibrary.inl:21
namespace f4m_1407db270 {
struct FUN_1407db270_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at a 16-bit index (entries at 0x28).
struct FUN_1407db270_Table
{
    FUN_1407db270_Entry* hknpMotionPropertiesLibrary_getEntry(uint16_t index);

    uint8_t              unk00[0x28];
    FUN_1407db270_Entry* entries; // 0x28
};

FUN_1407db270_Entry* FUN_1407db270_Table::hknpMotionPropertiesLibrary_getEntry(uint16_t index)
{
    return &entries[index];
}
}   // namespace f4m_1407db270

// @f4 0x1407db270
// hknpWorld::getGravity   hknpworld.inl:10
namespace f4m_1407db280 {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* self);

extern "C" void* hknpWorld_getGravity(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hknpThreadSafetyCheck_acquireReadAccess(p + 0x690);
    hknpThreadSafetyCheck_releaseReadAccess(p + 0x690);
    return p + 0x5B0;
}
}   // namespace f4m_1407db280

// @f4 0x1407db2b0
// hknpWorld::getMotionPropertiesLibrary   hknpworld.inl:383
namespace f4m_1407db2c0 {
struct Lock_1407db2c0
{
    void hknpThreadSafetyCheck_acquireReadAccess() throw();     // Lock
    void hknpThreadSafetyCheck_releaseReadAccess() throw();     // Unlock
};

struct AutoLock_1407db2c0
{
    explicit AutoLock_1407db2c0(Lock_1407db2c0* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~AutoLock_1407db2c0() throw() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }

    Lock_1407db2c0* lock;
};

struct Owner_1407db2c0
{
    char pad00[0x5d0];
    void* value;                      // 0x5d0
    char pad5d8[0x690 - 0x5d8];
    Lock_1407db2c0 lock;              // 0x690

    void* hknpWorld_getMotionPropertiesLibrary();
};

void* Owner_1407db2c0::hknpWorld_getMotionPropertiesLibrary()
{
    AutoLock_1407db2c0 guard(&lock);
    return value;
}
}   // namespace f4m_1407db2c0

// @f4 0x1407db320
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::AutoWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,hkn   hksignalslots.hxx:61
namespace f4m_1407db330 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407db330

// @f4 0x1407db360
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkPlaceableWater,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput con   hksignalslots.hxx:61
namespace f4m_1407db370 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_2(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407db370

// @f4 0x1407db3a0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<BGSWaterCollisionManager::bhkWaterfall,void (__cdecl BGSWaterCollisionManager::BGSWaterUpdateI::*)(hknpEventHandlerInput const &,   hksignalslots.hxx:61
namespace f4m_1407db3b0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_3(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407db3b0

// @f4 0x1407db3e0
// hkVector4f::mul4   hkvector4f.inl:861
namespace f4m_1407db3f0 {
// A four-component float vector stored as one SSE register.
struct Vec4f
{
    __m128 m;
    void hkVector4f_mul4(const Vec4f* factor);
};

// Component-wise multiply of this vector by another, in place.
void Vec4f::hkVector4f_mul4(const Vec4f* factor)
{
    m = _mm_mul_ps(factor->m, m);
}
}   // namespace f4m_1407db3f0

// @f4 0x1407db3f0
// hkVector4f::setSub4   hkvector4f.inl:910
namespace f4m_1407db400 {
// src: Havok hkVector4
struct hkVector4_1407db400
{
    void hkVector4f_setSub4(const hkVector4_1407db400& a, const hkVector4_1407db400& b); // setSub
    __m128 quad;
};

void hkVector4_1407db400::hkVector4f_setSub4(const hkVector4_1407db400& a, const hkVector4_1407db400& b)
{
    quad = _mm_sub_ps(a.quad, b.quad);
}
}   // namespace f4m_1407db400

// @f4 0x1407db400
// hkVector4f::setW   hkssevector4.inl:681
namespace f4m_1407db410 {
// hkVector4f_setW: recombine the four-float vector at [rcx], taking the high
// pair of the unpack of [rcx] with [rdx] and the low pair of [rcx] itself.
// src: reasoned name (SSE shuffle/unpack sequence on a four-float vector)
void hkVector4f_setW(float* dst, const float* src)
{
    __m128 a = _mm_load_ps(dst);
    __m128 hi = _mm_unpackhi_ps(a, _mm_load_ps(src));
    __m128 result = _mm_shuffle_ps(a, hi, 0xC4);
    _mm_store_ps(dst, result);
}
}   // namespace f4m_1407db410

// @f4 0x1407db420
// hkRefPtr<hknpMotionPropertiesLibrary>::val   hkrefptr.inl:127
namespace f4m_1407db430 {
// Holds the pointer this accessor returns.
struct Holder_1407db430
{
    void* value; // 00
};

// Returns the held pointer.
void* hkRefPtr_val(Holder_1407db430* self)
{
    return self->value;
}
}   // namespace f4m_1407db430

// @f4 0x1407db430
// hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>::value   hkhandle.h:67
namespace f4m_1407db440 {
// Holds the word this accessor returns.
struct Holder_1407db440
{
    uint16_t value; // 00
};

// Returns the held word.
uint16_t hkHandle_value(Holder_1407db440* self)
{
    return self->value;
}
}   // namespace f4m_1407db440

// @f4 0x142a68250
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a68260 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a68260

// @f4 0x142a68270
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a68280 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a68280

// @f4 0x142a68290
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a682a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a682a0

// @f4 0x142a682a0
// BGSWaterCollisionManager::`dynamic initializer for 'FrameProcessedBodySet''   bgswatercollisionmanager.cpp:103
namespace f4m_142a682b0 {
extern uint8_t BGSWaterCollisionManager_destroy_FrameProcessedBodySet;
void* atexit_f(void*);

void* BGSWaterCollisionManager_init_FrameProcessedBodySet(void) {
    return atexit_f(&BGSWaterCollisionManager_destroy_FrameProcessedBodySet);
}
}   // namespace f4m_142a682b0

// @f4 0x142a682b0
// BGSWaterCollisionManager::`dynamic initializer for 'UnderwaterBodySet''   bgswatercollisionmanager.cpp:104
namespace f4m_142a682c0 {
extern uint8_t BGSWaterCollisionManager_destroy_UnderwaterBodySet;
void* atexit_f(void*);

void* BGSWaterCollisionManager_init_UnderwaterBodySet(void) {
    return atexit_f(&BGSWaterCollisionManager_destroy_UnderwaterBodySet);
}
}   // namespace f4m_142a682c0

// @f4 0x142a682c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a682d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a682d0

// @f4 0x142a684a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a684b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a684b0

// @f4 0x142a684c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a684d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a684d0

// @f4 0x142a684e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a684f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a684f0

// @f4 0x142a68570
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a68580 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a57a84;
extern float DAT_145a57a88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a57a84 = fBS2HkScaleSC_f;
    DAT_145a57a88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a68580

// @f4 0x142a685a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a685b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a57a74;
extern float DAT_145a57a78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a57a74 = fHk2BSScaleSC;
    DAT_145a57a78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a685b0

// @f4 0x142bbf4d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbf4e0 {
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
void DestroyNiPtrArray_142bbf4e0() {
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
}   // namespace f4m_142bbf4e0

// @f4 0x142bbf580
// BGSWaterCollisionManager::`dynamic atexit destructor for 'FrameProcessedBodySet''
namespace f4m_142bbf590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a1c0;
void BSTScatterTableBase_dtor(void *object);

void BGSWaterCollisionManager_destroy_FrameProcessedBodySet_2() { BSTScatterTableBase_dtor(&DAT_14374a1c0); }
}   // namespace f4m_142bbf590

// @f4 0x142bbf590
// BGSWaterCollisionManager::`dynamic atexit destructor for 'UnderwaterBodySet''
namespace f4m_142bbf5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a1f0;
void BSTScatterTableBase_dtor(void *object);

void BGSWaterCollisionManager_destroy_UnderwaterBodySet_2() { BSTScatterTableBase_dtor(&DAT_14374a1f0); }
}   // namespace f4m_142bbf5a0
