#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1409be330
// `anonymous namespace'::GetEyeWorldSpaceTransforms   eyetracking.cpp:194
namespace f4m_1409be340 {
class NiNode;
class NiTimeController;
class NiExtraDataContainer;

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x, y, z;
};

class NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 kCenter;   // name is a guess
    float fRadius;     // name is a guess
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* pUnknown18;      // meaning unknown
    NiExtraDataContainer* pUnknown20;  // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
};

class NiNode : public NiAVObject
{
};

class BSGeometry : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace
{
// src: PC_PDB_2019 0x1409be340
void GetEyeWorldSpaceTransforms(const NiPointer<BSGeometry>* apNodes, const NiPointer<NiNode>* pEyeRotationParents,
                                unsigned int uiNumNodes, NiPoint3* apEyeWorldTranslations,
                                const NiMatrix3** apEyeParentWorldMatrices)
{
    for (unsigned int i = 0; i < uiNumNodes; ++i)
    {
        apEyeWorldTranslations[i] = apNodes[i]->m_kWorldBound.kCenter;
        apEyeParentWorldMatrices[i] = &pEyeRotationParents[i]->m_kWorld.m_Rotate;
    }
}
}
}   // namespace f4m_1409be340

// @f4 0x1409beea0
// `anonymous namespace'::PickRandomFromArray   eyetracking.cpp:293
namespace f4m_1409beeb0 {
// PickRandomFromArray_f: 38 bytes.
// src: disasm analysis - array lookup with bitmask
extern "C" uint32_t BSRandom_UnsignedInt(void*);

struct SomeClass {
    float array[16];  // at offset 0
};

float PickRandomFromArray_f(SomeClass* this_, uint32_t mask)
{
    uint32_t ebx = mask;
    uint32_t eax = BSRandom_UnsignedInt(this_);
    eax &= ebx;
    return this_->array[eax];
}
}   // namespace f4m_1409beeb0

// @f4 0x1409bf5e0
// `anonymous namespace'::SwapEyeTrackingEntry   eyetracking.cpp:512
namespace f4m_1409bf5f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            DeleteThis();
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& aPtr)
    {
        if (m_pObject != aPtr.m_pObject)
        {
            T* pOld = m_pObject;
            if (aPtr.m_pObject)
                aPtr.m_pObject->IncRefCount();
            m_pObject = aPtr.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// Hierarchy shortened: only the reference count matters here.
class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class BSGeometry : public NiAVObject {};
class BSFaceGenAnimationData : public NiRefObject {};

class NiPoint2
{
public:
    float x, y;
};

class NiPoint3
{
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

template <class T>
void BSSwap(T& to, T& from)
{
    T saved = from;
    from = to;
    to = saved;
}


extern unsigned int DAT_145a5d3b0[];
extern float DAT_145a5d430[];
extern unsigned short DAT_145a5d4a8[];
extern float DAT_145a5d4f0[];
extern NiPointer<NiAVObject> DAT_145a5d570[];
extern NiPointer<BSGeometry> DAT_145a5d660[];
extern NiPointer<NiNode> DAT_145a5d750[];
extern NiPoint2 DAT_145a5d840[];
extern NiPoint3 DAT_145a5d930[];
extern NiPointer<BSFaceGenAnimationData> DAT_145a5daa0[];
extern NiPointer<NiAVObject> DAT_145a5db90[];

namespace
{
// src: PC_PDB_2019 0x1409bf5f0
void SwapEyeTrackingEntry(unsigned int auiFrom, unsigned int auiTo)
{
    if (auiFrom == auiTo)
        return;

    BSSwap(DAT_145a5d3b0[auiTo], DAT_145a5d3b0[auiFrom]);
    BSSwap(DAT_145a5d660[auiTo], DAT_145a5d660[auiFrom]);
    BSSwap(DAT_145a5d750[auiTo], DAT_145a5d750[auiFrom]);
    BSSwap(DAT_145a5d570[auiTo], DAT_145a5d570[auiFrom]);
    BSSwap(DAT_145a5d4a8[auiTo], DAT_145a5d4a8[auiFrom]);
    BSSwap(DAT_145a5d430[auiTo], DAT_145a5d430[auiFrom]);
    BSSwap(DAT_145a5d840[auiTo], DAT_145a5d840[auiFrom]);
    BSSwap(DAT_145a5d930[auiTo], DAT_145a5d930[auiFrom]);
    BSSwap(DAT_145a5d4f0[auiTo], DAT_145a5d4f0[auiFrom]);
    BSSwap(DAT_145a5daa0[auiTo], DAT_145a5daa0[auiFrom]);
    BSSwap(DAT_145a5db90[auiTo], DAT_145a5db90[auiFrom]);
}
}
}   // namespace f4m_1409bf5f0

// @f4 0x1409bf7c0
// `anonymous namespace'::ZeroEyeTrackingEntry   eyetracking.cpp:543
namespace f4m_1409bf7d0 {
// Clears one eye-tracking record: releases its five owned objects, resets its
// three counters and restores its look direction to the shared default.

extern unsigned char DAT_140000000[];
extern unsigned char NiPoint3_ZERO[];
extern float DAT_145c08da8;

// Private stand-ins until the shared headers declare these types.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Point3
{
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    float x, y, z;
};

// src: PC_PDB_2019 0x1409bf7d0
void ZeroEyeTrackingEntry(unsigned int auiIndex)
{
    NiRefObject** owned0 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5d660);
    uint32_t* counter0 = reinterpret_cast<uint32_t*>(DAT_140000000 + 0x5a5d3b0);
    NiRefObject** owned1 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5d750);
    NiRefObject** owned2 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5d570);
    NiRefObject** owned3 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5daa0);
    uint32_t* counter1 = reinterpret_cast<uint32_t*>(DAT_140000000 + 0x5a5d430);
    uint32_t* counter2 = reinterpret_cast<uint32_t*>(DAT_140000000 + 0x5a5d4f0);
    NiRefObject** owned4 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5db90);
    Point3* direction = reinterpret_cast<Point3*>(DAT_140000000 + 0x5a5d930);

    NiRefObject* previous = owned0[auiIndex];
    counter0[auiIndex] = 0xFFFFFFFFu;
    if (previous)
    {
        owned0[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned1[auiIndex];
    if (previous)
    {
        owned1[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned2[auiIndex];
    if (previous)
    {
        owned2[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned3[auiIndex];
    counter1[auiIndex] = 0u;
    counter2[auiIndex] = 0u;
    if (previous)
    {
        owned3[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned4[auiIndex];
    if (previous)
    {
        owned4[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    Point3 look = *reinterpret_cast<const Point3*>(NiPoint3_ZERO);
    Point3* target = &direction[auiIndex];
    target->x = look.x;
    float lookZ = DAT_145c08da8;
    target->y = look.y;
    target->z = lookZ;
}
}   // namespace f4m_1409bf7d0

// @f4 0x1409bf8f0
// `anonymous namespace'::UpdateFaceAnimationDatas   eyetracking.cpp:566
namespace f4m_1409bf900 {
extern void* DAT_145a5daa0[];

void BSFaceGenAnimationData_SetLidsToFollowEyes(void* obj, float value);

// Applies each value in the input array to the corresponding object in the
// global table, skipping table slots that are empty.
void UpdateFaceAnimationDatas_f(float* values, uint32_t count)
{
    void** table = DAT_145a5daa0;
    for (uint32_t i = 0; i < count; ++i) {
        void* obj = table[i];
        if (obj)
            BSFaceGenAnimationData_SetLidsToFollowEyes(obj, values[i]);
    }
}
}   // namespace f4m_1409bf900

// @f4 0x1409bf950
// EyeTrackingService::InitSDM   eyetracking.cpp:583
namespace f4m_1409bf960 {
extern int DAT_145a5d3a0;
extern int DAT_145a5d3a4;
extern char DAT_145a5d3b0[0x78];
extern float DAT_145a5d430[0x1e];

extern SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;

extern char UpdateEyeUpMaximumAngleConstants;
extern char UpdateEyeDownMaximumAngleConstants;
extern char UpdateEyeLeftRightMaximumAngleConstants;
extern char UpdateMinTimeOnTargetBeforeSaccade;
extern char UpdateMaxTimeOnTargetBeforeSaccade;
extern char UpdateMinTimeOnSaccadeBeforeTransition;
extern char UpdateMaxTimeOnSaccadeBeforeTransition;
extern char UpdateLeftRightEyeSaccadePositions;
extern char UpdateUpDownEyeSaccadePositions;

extern void SettingHandlerMap_InstallSettingHandler(Setting*, void*);

void fn_1409bf960() {
    if (DAT_145a5d3a0 == 0) {
        memset(DAT_145a5d3b0, 0xff, 0x78);
        DAT_145a5d3a0 = 0;
        DAT_145a5d3a4 = 0;
        for (int i = 0; i < 0x1e; ++i) {
            DAT_145a5d430[i] = -1.0f;
        }
        SettingHandlerMap_InstallSettingHandler(&fEyeUpMaximumAngleDegrees, &UpdateEyeUpMaximumAngleConstants);
        SettingHandlerMap_InstallSettingHandler(&fEyeDownMaximumAngleDegrees, &UpdateEyeDownMaximumAngleConstants);
        SettingHandlerMap_InstallSettingHandler(&fEyeLeftRightMaximumAngleDegrees, &UpdateEyeLeftRightMaximumAngleConstants);
        SettingHandlerMap_InstallSettingHandler(&fEyeMinTimeOnTargetBeforeSaccade, &UpdateMinTimeOnTargetBeforeSaccade);
        SettingHandlerMap_InstallSettingHandler(&fEyeMaxTimeOnTargetBeforeSaccade, &UpdateMaxTimeOnTargetBeforeSaccade);
        SettingHandlerMap_InstallSettingHandler(&fEyeMinTimeOnSaccadeBeforeTransition, &UpdateMinTimeOnSaccadeBeforeTransition);
        SettingHandlerMap_InstallSettingHandler(&fEyeMaxTimeOnSaccadeBeforeTransition, &UpdateMaxTimeOnSaccadeBeforeTransition);
        SettingHandlerMap_InstallSettingHandler(&fEyeLeftRightMaximumSaccadeCoordOffset, &UpdateLeftRightEyeSaccadePositions);
        SettingHandlerMap_InstallSettingHandler(&fEyeUpMaximumSaccadeCoordOffset, &UpdateUpDownEyeSaccadePositions);
        SettingHandlerMap_InstallSettingHandler(&fEyeDownMaximumSaccadeCoordOffset, &UpdateUpDownEyeSaccadePositions);
    }
}
}   // namespace f4m_1409bf960

// @f4 0x1409bfa80
// EyeTrackingService::KillSDM   eyetracking.cpp:607
namespace f4m_1409bfa90 {
struct RefObject_1409bfa90
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    uint32_t refCount;                     
};

struct GlobalData_1409bfa90
{
    uint8_t unk0000[0x5a5d3b0];            
    uint32_t state[0x20];                  
    uint32_t unk430[0x30];                 
    uint32_t unk4f0[0x20];                 
    RefObject_1409bfa90* unk570[0x1e];     
    RefObject_1409bfa90* unk660[0x1e];     
    RefObject_1409bfa90* unk750[0x3c];     
    struct Point3 {
        float x, y, z;
        Point3() {}
        Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
        Point3& operator=(const Point3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    } unk930[0x1e];
    uint8_t unk968[8];                    
    RefObject_1409bfa90* unkaa0[0x1e];     
    RefObject_1409bfa90* unkb90[0x1e];     
};

extern GlobalData_1409bfa90 DAT_140000000;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3a4;
extern GlobalData_1409bfa90::Point3 NiPoint3_ZERO;

static inline void ReleaseRef_1409bfa90(RefObject_1409bfa90* object)
{
    uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount));
    if (newRefCount == 0)
        object->unk08();
}

// src: PC_PDB_2019 0x1409bfa90
struct EyeTrackingService { static void KillSDM(); };

void EyeTrackingService::KillSDM()
{
    uintptr_t zero = 0;
    uint32_t i = static_cast<uint32_t>(zero);

    if (DAT_145a5d3a0 > static_cast<uint32_t>(zero))
    {
        do
        {
            uint32_t index = i;

            RefObject_1409bfa90* old = (&DAT_140000000)->unk660[index];
            (&DAT_140000000)->state[index] = 0xffffffff;
            if (old)
            {
                (&DAT_140000000)->unk660[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unk750[index];
            if (old)
            {
                (&DAT_140000000)->unk750[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unk570[index];
            if (old)
            {
                (&DAT_140000000)->unk570[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unkaa0[index];
            (&DAT_140000000)->unk430[index] = static_cast<uint32_t>(zero);
            (&DAT_140000000)->unk4f0[index] = static_cast<uint32_t>(zero);
            if (old)
            {
                (&DAT_140000000)->unkaa0[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unkb90[index];
            if (old)
            {
                (&DAT_140000000)->unkb90[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            (&DAT_140000000)->unk930[index] = NiPoint3_ZERO;

            ++i;
        } while (i < DAT_145a5d3a0);
    }

    DAT_145a5d3a0 = static_cast<uint32_t>(zero);
    DAT_145a5d3a4 = static_cast<uint32_t>(zero);
}
}   // namespace f4m_1409bfa90

// @f4 0x1409bfbe0
// EyeTrackingService::ChangePlayersEye   eyetracking.cpp:620
namespace f4m_1409bfbf0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern BSSpinLock DAT_145a5d568;
extern unsigned DAT_145a5d3a0;
extern NiPointer<NiAVObject> DAT_145a5d570[];

namespace EyeTrackingService {
// src: PC_PDB_2019 0x1409bfbf0
void ChangePlayersEye(const NiPointer<NiAVObject>& aspFrom, const NiPointer<NiAVObject>& aspTo)
{
    DAT_145a5d568.Lock();
    if (aspFrom.m_pObject && aspTo.m_pObject) {
        for (unsigned i = 0; i < DAT_145a5d3a0; i++) {
            NiAVObject* old = DAT_145a5d570[i].m_pObject;
            if (old == aspFrom.m_pObject && old != aspTo.m_pObject) {
                NiAVObject* n = aspTo.m_pObject;
                if (n) _InterlockedIncrement(&n->refCount);
                DAT_145a5d570[i].m_pObject = n;
                if (old && AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
            }
        }
    }
    DAT_145a5d568.Unlock();
}
}
}   // namespace f4m_1409bfbf0

// @f4 0x1409bfcc0
// EyeTrackingService::SetNewEyeGeometry   eyetracking.cpp:635
namespace f4m_1409bfcd0 {
extern "C" void BSSpinLock_Lock(void* self, uint32_t a);
extern "C" uint32_t DAT_145a5d3a0;
extern "C" uint32_t DAT_145a5d3b0;
extern "C" uint8_t DAT_145a5d660;
extern "C" volatile long DAT_145a5d568;
extern "C" volatile long DAT_145a5d56c;

struct RefCounted_1409bfcd0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void EyeTrackingService_SetNewEyeGeometry(uint32_t id, void** value)
{
    BSSpinLock_Lock(const_cast<long*>(&DAT_145a5d568), 0);
    uint32_t count = DAT_145a5d3a0;
    uint32_t idx = 0;
    if (count != 0) {
        uint32_t* table = &DAT_145a5d3b0;
        do {
            if (*table == id) {
                uint8_t* base = &DAT_145a5d660;
                void** slot = reinterpret_cast<void**>(base + static_cast<uint64_t>(idx) * 8);
                void* newPtr = *value;
                void* oldPtr = *slot;
                if (oldPtr != newPtr) {
                    if (newPtr != nullptr) {
                        _InterlockedIncrement(&reinterpret_cast<RefCounted_1409bfcd0*>(newPtr)->refCount);
                    }
                    *slot = newPtr;
                    if (oldPtr != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1409bfcd0*>(oldPtr)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(oldPtr);
                            reinterpret_cast<void(*)(void*)>(vtbl[1])(oldPtr);
                        }
                    }
                }
                break;
            }
            ++idx;
            ++table;
        } while (idx < count);
    }
    long cur = DAT_145a5d56c;
    if (cur - 1 == 0) {
        DAT_145a5d568 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a5d56c, 0, cur);
    } else {
        _InterlockedDecrement(&DAT_145a5d56c);
    }
}
}   // namespace f4m_1409bfcd0

// @f4 0x1409bfda0
// EyeTrackingService::AddEyeTarget   eyetracking.cpp:653
namespace f4m_1409bfdb0 {
struct EyeNode {
  virtual ~EyeNode();
  virtual void DeleteThis();
  long references;
  long release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct EyeNodePtr {
  EyeNode *node;
  EyeNodePtr &operator=(const EyeNodePtr &source) {
    EyeNode *incoming = source.node;
    EyeNode *previous = node;
    if (previous != incoming) {
      if (incoming)
        _InterlockedIncrement(&incoming->references);
      node = incoming;
      if (previous)
        previous->release();
    }
    return *this;
  }
};

struct EyePoint {
  float x, y, z;
  EyePoint &operator=(const EyePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const EyePoint NiPoint3_ZERO;
extern EyePoint DAT_145a5d930[30];
extern EyeNodePtr DAT_145a5d660[30], DAT_145a5d750[30], DAT_145a5d570[30],
    DAT_145a5daa0[30];
extern unsigned DAT_145a5d3a0, DAT_145a5d3a4, DAT_145a5d3a8;
extern unsigned DAT_145a5d3b0[30], DAT_145a5d4f0[30];
extern unsigned short DAT_145a5d4a8[30];
extern float DAT_145a5d430[30];
extern BSSpinLock DAT_145a5d568;
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
extern void SwapEyeTrackingEntry_f(unsigned, unsigned);
struct EyeTrackingLock {
  BSSpinLock &lock;
  EyeTrackingLock(BSSpinLock &mutex) : lock(mutex) { BSSpinLock_Lock(&lock, 0); }
  void release() {
    long previous = lock.lockCount;
    long *count = (long*)&lock.lockCount;
    if (previous - 1 == 0) {
      lock.owningThread = 0;
      _mm_mfence();
      _InterlockedCompareExchange(count, 0, previous);
    } else
      _InterlockedDecrement(count);
  }
};
unsigned EyeTrackingService_AddEyeTarget(const EyeNodePtr &left, const EyeNodePtr &right,
                       const EyeNodePtr &focus, const EyeNodePtr &root) {
  EyeTrackingLock guard(DAT_145a5d568);
  unsigned id = ~0u;
  if (left.node && right.node && DAT_145a5d3a0 < 30) {
    DAT_145a5d660[DAT_145a5d3a0] = left;
    DAT_145a5d750[DAT_145a5d3a0] = right;
    DAT_145a5d570[DAT_145a5d3a0] = focus;
    id = DAT_145a5d3a8++;
    DAT_145a5d3b0[DAT_145a5d3a0] = id;
    DAT_145a5d430[DAT_145a5d3a0] = -1.0f;
    DAT_145a5d4f0[DAT_145a5d3a0] = 0;
    DAT_145a5d4a8[DAT_145a5d3a0] = 16;
    DAT_145a5daa0[DAT_145a5d3a0] = root;
    DAT_145a5d930[DAT_145a5d3a0] = NiPoint3_ZERO;
    if (focus.node) {
      if (DAT_145a5d3a4 != DAT_145a5d3a0)
        SwapEyeTrackingEntry_f(DAT_145a5d3a4, DAT_145a5d3a0);
      ++DAT_145a5d3a4;
    }
    ++DAT_145a5d3a0;
  }
  guard.release();
  return id;
}
}   // namespace f4m_1409bfdb0

// @f4 0x1409bffe0
// EyeTrackingService::ChangeEyeTarget   eyetracking.cpp:692
namespace f4m_1409bfff0 {
// src: PC_PDB_2019 0x1409bfff0

struct NiAVObject {
    virtual void V0();
    virtual void V1();
    uint32_t refCount;
};

struct NiPointerAV {
    NiAVObject* ptr;

    NiPointerAV& operator=(NiAVObject* rhs) {
        if (ptr != rhs) {
            NiAVObject* old = ptr;
            if (rhs) {
                _InterlockedIncrement(reinterpret_cast<long*>(&rhs->refCount));
            }
            ptr = rhs;
            if (old && _InterlockedDecrement(reinterpret_cast<long*>(&old->refCount)) == 0) {
                old->V1();
            }
        }
        return *this;
    }
};

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3& operator=(const Vec3& o) {
        float vx = o.x;
        float vy = o.y;
        float vz = o.z;
        x = vx;
        y = vy;
        z = vz;
        return *this;
    }
};

extern "C" {
extern BSSpinLock DAT_145a5d568;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3a4;
extern uint32_t DAT_145a5d3b0[];
extern float DAT_145a5d430[];
extern uint16_t DAT_145a5d4a8[];
extern NiPointerAV DAT_145a5d570[];
extern Vec3 DAT_145a5d930[];
extern NiPointerAV DAT_145a5db90[];
extern Vec3 NiPoint3_ZERO;

void SwapEyeTrackingEntry_f(uint32_t, uint32_t);
}

namespace EyeTrackingService {
void ChangeEyeTarget(uint32_t auiHandle, const NiPointerAV& aspTarget) {
    DAT_145a5d568.Lock();
    for (uint32_t i = 0; i < DAT_145a5d3a0; ++i) {
        if (DAT_145a5d3b0[i] == auiHandle) {
            NiAVObject* cur = DAT_145a5d570[i].ptr;
            DAT_145a5d4a8[i] = 16;
            DAT_145a5d430[i] = -1.0f;
            NiAVObject* target = aspTarget.ptr;
            if (target) {
                if (cur) {
                    DAT_145a5d570[i] = target;
                } else {
                    _InterlockedIncrement(reinterpret_cast<long*>(&target->refCount));
                    DAT_145a5d570[i].ptr = target;
                    SwapEyeTrackingEntry_f(i, DAT_145a5d3a4);
                    DAT_145a5d3a4++;
                }
            } else if (cur) {
                DAT_145a5d570[i].ptr = nullptr;
                long count79 = _InterlockedDecrement(reinterpret_cast<long*>(&cur->refCount));
                if (count79 == 0) {
                    cur->V1();
                }
                NiAVObject* other = DAT_145a5db90[i].ptr;
                if (other) {
                    DAT_145a5db90[i].ptr = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&other->refCount)) == 0) {
                        other->V1();
                    }
                }
                DAT_145a5d930[i] = NiPoint3_ZERO;
                SwapEyeTrackingEntry_f(i, DAT_145a5d3a4 - 1);
                DAT_145a5d3a4--;
            }
            i = DAT_145a5d3a0;
        }
    }
    DAT_145a5d568.Unlock();
}
}
}   // namespace f4m_1409bfff0

// @f4 0x1409c01d0
// EyeTrackingService::RemoveEyeTarget   eyetracking.cpp:735
namespace f4m_1409c01e0 {
struct Block64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};
struct Block128 {
    Block64 b0, b1;
};

struct Vec2 {
    float x, y;
};

struct ArrHeader {
    uint32_t f0, f4, f8;
    Vec2 items[1];
};

struct Sub {
    Block64 f00;
    uint64_t f40, f48, f50;
    ArrHeader* m58;
};

struct Obj {
    Block128 f000, f080;
    uint64_t f100, f108, f110, f118, f120, f128, f130;
    Sub* m138;
};

extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3a4;
extern uint32_t DAT_145a5d3b0[30];
extern BSSpinLock DAT_145a5d568;
extern void* DAT_145a5d570[30];
extern Obj* DAT_145a5d660[30];
extern uint32_t DAT_146721cc4;
extern "C" void SwapEyeTrackingEntry_f(uint32_t a, uint32_t b);
extern "C" void ZeroEyeTrackingEntry_f(uint32_t a);

void cand_1409c01e0(uint32_t* arg1, Vec2* out) {
    DAT_145a5d568.Lock();
    for (uint32_t i = 0; i < DAT_145a5d3a0; ++i) {
        if (DAT_145a5d3b0[i] == *arg1) {
            if (out) {
                Sub* sub = DAT_145a5d660[i]->m138;
                if (sub) {
                    Vec2 v = sub->m58->items[DAT_146721cc4];
                    out->x = v.x;
                    out->y = v.y;
                }
            }
            if (DAT_145a5d570[i] == nullptr) {
                SwapEyeTrackingEntry_f(i, DAT_145a5d3a0 - 1);
            } else {
                SwapEyeTrackingEntry_f(i, DAT_145a5d3a4 - 1);
                if (DAT_145a5d3a4 != DAT_145a5d3a0) {
                    SwapEyeTrackingEntry_f(DAT_145a5d3a4 - 1, DAT_145a5d3a0 - 1);
                }
                --DAT_145a5d3a4;
            }
            ZeroEyeTrackingEntry_f(DAT_145a5d3a0 - 1);
            --DAT_145a5d3a0;
            i = DAT_145a5d3a0;
        }
    }
    *arg1 = 0xffffffffu;
    DAT_145a5d568.Unlock();
}
}   // namespace f4m_1409c01e0

// @f4 0x1409c0350
// EyeTrackingService::TrackTargetFor   eyetracking.cpp:781
namespace f4m_1409c0360 {
extern BSSpinLock DAT_145a5d568;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3b0[];
extern float DAT_145a5d430[];
extern uint16_t DAT_145a5d4a8[];

void EyeTrackingService_TrackTargetFor(uint32_t key, float val) {
    DAT_145a5d568.Lock();
    uint32_t n = DAT_145a5d3a0;
    for (uint32_t i = 0; i < n; ++i) {
        if (DAT_145a5d3b0[i] == key) {
            DAT_145a5d430[i] = val;
            DAT_145a5d4a8[i] = 16;
            i = n;
        }
    }
    DAT_145a5d568.Unlock();
}
}   // namespace f4m_1409c0360

// @f4 0x1409c0ae0
// EyeTrackingService::ReleaseAtExtents   eyetracking.cpp:863
namespace f4m_1409c0af0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_145a5d568;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3b0[];
extern uint16_t DAT_145a5d4a8[];

// Marks the registered entry for id with flag 0x100.
void EyeTrackingService_ReleaseAtExtents(uint32_t id) {
    BSAutoLock guard(&DAT_145a5d568);
    uint32_t count = DAT_145a5d3a0;
    for (uint32_t i = 0; i < count; ++i) {
        if (DAT_145a5d3b0[i] == id) {
            DAT_145a5d4a8[i] |= 0x100;
            i = count;
        }
    }
}
}   // namespace f4m_1409c0af0

// @f4 0x1409c0b70
// EyeTrackingService::MaintainAtExtents   eyetracking.cpp:874
namespace f4m_1409c0b80 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flag);
extern "C" uint32_t DAT_145a5d3a0;
extern "C" volatile long DAT_145a5d568;
extern "C" volatile long DAT_145a5d56c;
extern "C" uint8_t DAT_140000000;

extern "C" void EyeTrackingService_MaintainAtExtents(uint32_t id)
{
    BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(const_cast<long*>(&DAT_145a5d568)), 0);
    uint32_t count = DAT_145a5d3a0;
    uint32_t i = 0;
    if (count != 0) {
        uint8_t* base = &DAT_140000000;
        do {
            if (*reinterpret_cast<uint32_t*>(base + 0x5a5d3b0 + static_cast<uint64_t>(i) * 4) == id) {
                *reinterpret_cast<uint16_t*>(base + 0x5a5d4a8 + static_cast<uint64_t>(i) * 2) &= 0xfeff;
                i = count;
            }
            ++i;
        } while (i < count);
    }
    long lockCount = DAT_145a5d56c;
    if (lockCount - 1 == 0) {
        DAT_145a5d568 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a5d56c, 0, lockCount);
    } else {
        _InterlockedDecrement(&DAT_145a5d56c);
    }
}
}   // namespace f4m_1409c0b80

// @f4 0x1409c0c20
// BSSwap<NiPointer<BSFaceGenAnimationData> >   bscoreutils.h:112
namespace f4m_1409c0c30 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_f(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0c30

// @f4 0x1409c0cb0
// BSSwap<NiPointer<BSGeometry> >   bscoreutils.h:112
namespace f4m_1409c0cc0 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_2(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0cc0

// @f4 0x1409c0d40
// BSSwap<NiPointer<NiAVObject> >   bscoreutils.h:112
namespace f4m_1409c0d50 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_3(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0d50

// @f4 0x1409c0dd0
// BSSwap<NiPointer<NiNode> >   bscoreutils.h:112
namespace f4m_1409c0de0 {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class RefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) DeleteThis();
    }

    long refCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        RefObject* old = object;
        RefObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(RefObject* rhs) {
        RefObject* old = object;
        RefObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    RefObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_4(Holder* self, SmartPointer* other) {
    RefObject* temp = other->object;
    if (temp) temp->IncRefCount();

    *other = self->pointer;
    self->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace f4m_1409c0de0

// @f4 0x142a739c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a739d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a739d0

// @f4 0x142a739d0
// `anonymous namespace'::`dynamic initializer for 'EyeRotationParents''   eyetracking.cpp:107
namespace f4m_142a739e0 {
extern "C" void destroy_EyeRotationParents();
extern "C" int atexit_f(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5d750[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_EyeRotationParents()
{
    uint64_t* slot = DAT_145a5d750;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_f(destroy_EyeRotationParents);
}
}   // namespace f4m_142a739e0

// @f4 0x142a73a30
// `anonymous namespace'::`dynamic initializer for 'EyeTrackingLock''   eyetracking.cpp:117
namespace f4m_142a73a40 {
extern int DAT_145a5d56c;

void init_EyeTrackingLock()
{
    DAT_145a5d56c = 0;
}
}   // namespace f4m_142a73a40

// @f4 0x142a73a40
// `anonymous namespace'::`dynamic initializer for 'EyesTracking''   eyetracking.cpp:106
namespace f4m_142a73a50 {
extern "C" void destroy_EyesTracking();
extern "C" int atexit_f(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5d660[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_EyesTracking()
{
    uint64_t* slot = DAT_145a5d660;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_f(destroy_EyesTracking);
}
}   // namespace f4m_142a73a50

// @f4 0x142a73aa0
// `anonymous namespace'::`dynamic initializer for 'FaceAnimationDatas''   eyetracking.cpp:114
namespace f4m_142a73ab0 {
extern void* DAT_145a5daa0[30];

void destroy_FaceAnimationDatas();          // dynamic atexit destructor for FaceAnimationDatas // src: PDB 1.10.155
__int64 atexit_f(__int64); // atexit

// dynamic initializer for FaceAnimationDatas // src: PDB 1.10.155
__int64 init_FaceAnimationDatas()
{
    for (int i = 0; i < 30; ++i)
        DAT_145a5daa0[i] = nullptr;
    return atexit_f((__int64)&destroy_FaceAnimationDatas);
}
}   // namespace f4m_142a73ab0

// @f4 0x142a73b00
// `anonymous namespace'::`dynamic initializer for 'HeadTrackTargets''   eyetracking.cpp:105
namespace f4m_142a73b10 {
extern "C" void destroy_HeadTrackTargets();
extern "C" int atexit_f(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5d570[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_HeadTrackTargets()
{
    uint64_t* slot = DAT_145a5d570;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_f(destroy_HeadTrackTargets);
}
}   // namespace f4m_142a73b10

// @f4 0x142a73b60
// `anonymous namespace'::`dynamic initializer for 'spEyeTrackingDebugSphere''   eyetracking.cpp:115
namespace f4m_142a73b70 {
extern "C" void destroy_spEyeTrackingDebugSphere();
extern "C" int atexit_f(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5db90[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_spEyeTrackingDebugSphere()
{
    uint64_t* slot = DAT_145a5db90;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_f(destroy_spEyeTrackingDebugSphere);
}
}   // namespace f4m_142a73b70

// @f4 0x142bc5fd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc5fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc5fe0

// @f4 0x142bc5fe0
// `anonymous namespace'::`dynamic atexit destructor for 'EyeRotationParents''
namespace f4m_142bc5ff0 {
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

// A static array of 30 reference-counted pointers; destroy_EyeRotationParents is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5d750[30];

void destroy_EyeRotationParents()
{
	NiPointer<NiRefObject>* element = DAT_145a5d750 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc5ff0

// @f4 0x142bc6030
// `anonymous namespace'::`dynamic atexit destructor for 'EyesTracking''
namespace f4m_142bc6040 {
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

// A static array of 30 reference-counted pointers; destroy_EyesTracking is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5d660[30];

void destroy_EyesTracking()
{
	NiPointer<NiRefObject>* element = DAT_145a5d660 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc6040

// @f4 0x142bc6080
// `anonymous namespace'::`dynamic atexit destructor for 'FaceAnimationDatas''
namespace f4m_142bc6090 {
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

// A static array of 30 reference-counted pointers; destroy_FaceAnimationDatas is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5daa0[30];

void destroy_FaceAnimationDatas()
{
	NiPointer<NiRefObject>* element = DAT_145a5daa0 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc6090

// @f4 0x142bc60d0
// `anonymous namespace'::`dynamic atexit destructor for 'HeadTrackTargets''
namespace f4m_142bc60e0 {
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

// A static array of 30 reference-counted pointers; destroy_HeadTrackTargets is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5d570[30];

void destroy_HeadTrackTargets()
{
	NiPointer<NiRefObject>* element = DAT_145a5d570 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc60e0

// @f4 0x142bc6120
// `anonymous namespace'::`dynamic atexit destructor for 'spEyeTrackingDebugSphere''
namespace f4m_142bc6130 {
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

// A static array of 30 reference-counted pointers; destroy_spEyeTrackingDebugSphere is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5db90[30];

void destroy_spEyeTrackingDebugSphere()
{
	NiPointer<NiRefObject>* element = DAT_145a5db90 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc6130
