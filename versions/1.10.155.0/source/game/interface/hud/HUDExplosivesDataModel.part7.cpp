#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x140a30a50
// HUDExplosivesDataModel::HUDExplosivesDataModel   hudexplosivesdatamodel.cpp:42
namespace f4m_140a30a60 {
extern "C" void BSTValueEventSource_ctor(void* self);
extern "C" void* nsHUDModes_QExplosiveIndicatorsModesA();
extern "C" void HUDModes_ctor(void* self, void* arg);
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* self, void* arg);
extern "C" void BSTEventSource_RegisterSink(void* self, void* arg);
extern "C" void* DAT_145a60e70;
extern "C" void* DAT_1458cec18;
extern "C" void* DAT_145a60e90;
extern "C" void* DAT_142d15998;

struct Cls_140a30a60 {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x8];
};

extern "C" void* HUDExplosivesDataModel_ctor(Cls_140a30a60* self)
{
    self->vftable = &DAT_142d15998;
    BSTValueEventSource_ctor(&self->unk08);
    void* r = nsHUDModes_QExplosiveIndicatorsModesA();
    HUDModes_ctor(&self->unk38, r);
    void* ev = DAT_145a60e70;
    if (ev == nullptr) {
        ev = BSTGlobalEvent_EventSource_ctor(&DAT_145a60e90, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a60e70 = ev;
    }
    BSTEventSource_RegisterSink(static_cast<uint8_t*>(ev) + 0x10, self);
    return self;
}
}   // namespace f4m_140a30a60

// @f4 0x140a31b60
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::CopyTo<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140a31b70 {
struct HUDExplosiveIndicatorData
{
    HUDExplosiveIndicatorData& operator=(const HUDExplosiveIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk00 = arOther.unk00;
            unk04 = arOther.unk04;
            unk08 = arOther.unk08;
        }
        return *this;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a31b70
template <>
template <>
bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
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
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDExplosiveIndicatorData)))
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
}   // namespace f4m_140a31b70

// @f4 0x140a31e30
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ForEach<<lambda_598f664a146d83291167b7301a9d453b> >   bstarray.h:676
namespace f4m_140a31e40 {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t lambda_e0dea8c4_op_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = lambda_e0dea8c4_op_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach(FilteredElementArray* array, FilterVisitor** visitor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140a31e40

// @f4 0x140a32160
// LoadedReferenceMap::ForEachRef<<lambda_28899d4a1dd87cda080105e5209b22bb> >   bgsloadedreferencecollection.h:59
namespace f4m_140a32170 {
// LoadedReferenceMap_ForEachRef: adds a_item to the locked list under the list's lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void BSTScatterTableBase_ForEachImpl(void** a_item) throw();
};

struct LockedItemList
{
    void LoadedReferenceMap_ForEachRef(void* a_item);

    ReadWriteLock lock;
    unsigned char pad08[8];
    ItemList items;
};

void LockedItemList::LoadedReferenceMap_ForEachRef(void* a_item)
{
    ScopedLock locker(&lock);
    void* item = a_item;
    items.BSTScatterTableBase_ForEachImpl(&item);
}
}   // namespace f4m_140a32170

// @f4 0x140a333c0
// HUDExplosivesDataModel::`scalar deleting destructor'
namespace f4m_140a333d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDExplosivesDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDExplosivesDataModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDExplosivesDataModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a333d0

// @f4 0x142a79fa0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79fb0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79fb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79fb0
