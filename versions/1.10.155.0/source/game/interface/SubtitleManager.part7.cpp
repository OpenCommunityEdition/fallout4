#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1412b33d0
// SubtitleManager::UpdateSubtitles   subtitlemanager.cpp:229
namespace f4m_1412b33e0 {
// The growable array of entries kept by the registry.  src: reasoned name
struct EntryArray {
    void* data;         // +0x00
    char pad08[8];
    uint32_t count;     // +0x10
    char pad14[4];
};

// The registry guarded by the global lock.  src: reasoned name
struct Registry {
    char pad00[8];
    EntryArray array;   // +0x08
    uint32_t id;        // +0x20
    char pad24[4];
    void* field28;      // +0x28
};

// A stored copy of the registry id token.  src: reasoned name
struct IdSnapshot {
    uint32_t value;
};

extern "C" char nsSubtitleMgr_SubtitleLock[];
extern "C" uint32_t BSUntypedPointerHandle_hNull;

extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void SubtitleManager_ApplyDistanceCheck(Registry* self);
extern "C" void QuickSort_f(EntryArray* array, Registry* self);
extern "C" bool SubtitleManager_DisplayNextSubtitle(Registry* self);
extern "C" void BSTValueEventSource_ClearValueIfHasValue(void* field);

// Drops stale entries from the registry, then refreshes its current id.
// src: reasoned name
void SubtitleManager_UpdateSubtitles(Registry* self)
{
    BSReadWriteLock_LockForWrite(nsSubtitleMgr_SubtitleLock);

    if (self->array.count != 0) {
        IdSnapshot saved;
        saved.value = self->id;

        SubtitleManager_ApplyDistanceCheck(self);
        QuickSort_f(&self->array, self);

        if (!SubtitleManager_DisplayNextSubtitle(self)) {
            uint32_t current = BSUntypedPointerHandle_hNull;
            if (saved.value != current || self->id != current)
                BSTValueEventSource_ClearValueIfHasValue(&self->field28);
        }
    }

    BSReadWriteLock_UnlockWrite(nsSubtitleMgr_SubtitleLock);
}
}   // namespace f4m_1412b33e0

// @f4 0x1412b3470
// SubtitleManager::SetGeneralSubtitlesEnabled   subtitlemanager.cpp:315
namespace f4m_1412b3480 {
extern char bGeneralSubtitles_G;
extern uint8_t DAT_143809e28;
void SettingHandlerMap_SettingUpdated(void *object);

void SubtitleManager_SetGeneralSubtitlesEnabled(void *, uint8_t value) {
  void *global = &bGeneralSubtitles_G;
  DAT_143809e28 = value;
  SettingHandlerMap_SettingUpdated(global);
}
}   // namespace f4m_1412b3480

// @f4 0x1412b3490
// SubtitleManager::SetDialogueSubtitlesEnabled   subtitlemanager.cpp:316
namespace f4m_1412b34a0 {
void SettingHandlerMap_SettingUpdated(char*);
extern char bDialogueSubtitles_G[];
extern uint8_t DAT_143809e40;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void SubtitleManager_SetDialogueSubtitlesEnabled(void* p0, uint8_t p1)
{
    DAT_143809e40 = p1;
    SettingHandlerMap_SettingUpdated(bDialogueSubtitles_G);
}
}   // namespace f4m_1412b34a0

// @f4 0x1412b39c0
// <lambda_28f1639018a5d2e442513a87856fbc6f>::operator()   subtitlemanager.cpp:62
namespace f4m_1412b39d0 {
extern "C" {
void* TESQuest_GetAliasedRef(void* object, void* result, unsigned int arg);
}

// The leading value of the record produced by the lookup.
struct LookupResult {
    int code;
};

// Holds the object the lookup runs against.
struct LookupHolder {
    void* object;
};

// Caches the last comparison alongside the inputs that produced it.
struct LookupContext {
    bool* matched;
    LookupHolder* holder;
    int* expected;
};

bool lambda_28f16390_op_call(LookupContext* self, unsigned int arg)
{
    LookupResult result;
    int* expected = self->expected;
    int* found = (int*)TESQuest_GetAliasedRef(self->holder->object, &result, arg);
    *self->matched = (*found == *expected);
    return *self->matched == false;
}
}   // namespace f4m_1412b39d0

// @f4 0x1412b3a70
// <lambda_a9ed18cf0a38beb83829b5515ada7324>::operator()   subtitlemanager.cpp:190
namespace f4m_1412b3a80 {
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, NiPointer<TESObjectREFR>& ref) throw();  // look up a reference by its handle

// Visits stored reference handles: a handle counts as found when it is the wanted one,
// or when it no longer resolves to a live reference.  src: reasoned name
struct StaleOrMatchingHandleFunctor
{
    const uint32_t* wanted;

    uint32_t operator()(const uint32_t& handle, bool& found) const;
};

uint32_t StaleOrMatchingHandleFunctor::operator()(const uint32_t& handle, bool& found) const
{
    found = handle == *wanted;
    if (!found)
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
        found = ref == 0;
    }
    return 1;
}
}   // namespace f4m_1412b3a80

// @f4 0x1412b4370
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_28f1639018a5d2e442513a87856fbc6f> >   bstarray.h:712
namespace f4m_1412b4380 {
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_28f1639018a5d2e442513a87856fbc6f> >
// src: PC_PDB_2019 0x1412b4380
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
    bool operator==(const BSUntypedPointerHandle& o) const { return uiHandle == o.uiHandle; }
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : H(o) {}
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

template <class T> class Array_1412b4380 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda_1412b4380
{
    bool* pbFound;
    TESQuest** ppQuest;
    const BSPointerHandle<TESObjectREFR>* phTarget;
    BSContainer::ForEachResult operator()(const unsigned int& auiAliasID) const
    {
        *pbFound = (*ppQuest)->GetAliasedRef(auiAliasID) == *phTarget;
        return (BSContainer::ForEachResult)(*pbFound == false);
    }
};

template BSContainer::ForEachResult Array_1412b4380<unsigned int>::ForEach<Lambda_1412b4380>(const Lambda_1412b4380&) const;
}   // namespace f4m_1412b4380

// @f4 0x142acef50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142acef60 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142acef60

// @f4 0x142acef60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142acef70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acef70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acef70

// @f4 0x142acf040
// nsSubtitleMgr::`dynamic initializer for 'SubtitleLock''   subtitlemanager.cpp:30
namespace f4m_142acf050 {
extern unsigned char nsSubtitleMgr_SubtitleLock[];
void BSReadWriteLock_ctor(void*);

void nsSubtitleMgr_init_SubtitleLock()
{
    BSReadWriteLock_ctor(nsSubtitleMgr_SubtitleLock);
}
}   // namespace f4m_142acf050
