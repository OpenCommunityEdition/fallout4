#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <type_traits>
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "BSExtraData.h"
#include <atomic>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x140a97470
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::CopyTo<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:166
namespace f4m_140a97480 {
template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > : public BSTSmallArrayHeapAllocator<8>, public BSTArrayBase
{
    typedef uint16_t T;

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

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97480
template <>
bool BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> >::CopyTo<uint16_t, BSTSmallArrayHeapAllocator<8> >(BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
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
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >(&arDestArray), uiCapacity, size, sizeof(T)))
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
}   // namespace f4m_140a97480

// @f4 0x140a975f0
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::CopyTo<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:166
namespace f4m_140a97600 {
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

private:
    const char* pData;
};

class InventoryItemDisplayData
{
public:
    BSFixedStringCS itemName;  // 0x00
    uint32_t uiItemCount;      // 0x08
    uint32_t uiEquipState;     // 0x0C
    uint32_t uiFilterFlag;     // 0x10
    bool bLegendary;           // 0x14
    bool bFavorite;            // 0x15
    bool bTaggedForSearch;     // 0x16
    bool bBetterThanEquipped;  // 0x17
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t QCapacity() const { return uiCapacity; }

    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(localBuffer) : pHeapBuffer;
    }

    void* QBuffer()
    {
        return bLocal ? static_cast<void*>(localBuffer) : pHeapBuffer;
    }

private:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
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

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()) + size);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97600
template <>
template <>
bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::CopyTo<
    InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >(
        BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >(&arDestArray),
                                      uiCapacity, size, sizeof(InventoryItemDisplayData))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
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
}   // namespace f4m_140a97600

// @f4 0x140a98460
// ExtraDataList::ForEachDroppedItem<<lambda_bba0e22ebf88619a891ea9a12638ea7e> >   extradatalist.h:1110
namespace f4m_140a98470 {
// ExtraDataList_ForEachDroppedItem: ExtraDataList::ForEachDroppedItem<lambda>  // src: PC_PDB_2019 0x140a98470

struct TESObjectREFR;

struct DropItemHandle
{
    unsigned int iBits;
};

typedef BSSimpleList<DropItemHandle> DroppedItemList;

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

struct DropItemFunc
{
    void* arContainer;
    bool* addedTempItem;
};

// BSHandleRefObject subobject of TESObjectREFR. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Layout of TESObjectREFR for the fields this walk touches. // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad0[0x10];
    unsigned int iFormFlags; // +0x10
    char pad1[0x0c];
    BSHandleRefObject handleRefObject; // +0x20
    char pad2[0xb0];
    void* dataObjectReference; // +0xe0
    char pad3[0x18];
    void* extraListPtr; // +0x100
};

struct BGSInventoryItem
{
    char itemData[0x10];
};

extern "C" {
DroppedItemList* ExtraDataList_GetDroppedItemList(void* extraDataList);
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned int* handle, BSPointerHandleSmartPointer* out);
bool ExtraDataList_GetIsPlayableDroppedWeapon(TESObjectREFR* object);
void BGSInventoryItem_ctor(void* item, void* form, void* extraList, unsigned int count);
void TESObjectREFR_AddTemporaryInventoryItem(void* container, void* item);
void BGSInventoryItem_dtor(void* item);
void BSSimpleList_RemoveAll(void* list, void* unused1, void* unused2);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool useTempAllocator);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void ExtraDataList_ForEachDroppedItem(void* thisPtr, const DropItemFunc* arFunc)
{
    DroppedItemList* dropped = ExtraDataList_GetDroppedItemList(thisPtr);
    if (dropped != nullptr)
    {
        DropItemHandle href;
        BSPointerHandleSmartPointer spref;
        while (dropped != nullptr)
        {
            if (dropped->m_item.iBits == 0)
                break;

            href.iBits = dropped->m_item.iBits;
            spref.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(&href.iBits, &spref);
            TESObjectREFR* object = spref.m_pObject;
            if (object != nullptr)
            {
                if (ExtraDataList_GetIsPlayableDroppedWeapon(object))
                {
                    unsigned int formFlags = object->iFormFlags;
                    unsigned char batteryFlag = (unsigned char)((formFlags >> 11) & 1);
                    unsigned char questFlag = (unsigned char)((formFlags >> 5) & 1);
                    if (batteryFlag == 0 && questFlag == 0)
                    {
                        BGSInventoryItem item;
                        BGSInventoryItem_ctor(&item, object->dataObjectReference, object->extraListPtr, 1);
                        TESObjectREFR_AddTemporaryInventoryItem(arFunc->arContainer, &item);
                        *arFunc->addedTempItem = true;
                        BGSInventoryItem_dtor(&item);
                    }
                }

                dropped = dropped->m_pkNext;
                BSHandleRefObject* refObject = &object->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
            else
            {
                DroppedItemList* next = dropped->m_pkNext;
                if (next != nullptr)
                {
                    dropped->m_pkNext = next->m_pkNext;
                    dropped->m_item.iBits = next->m_item.iBits;
                    next->m_pkNext = nullptr;
                    BSSimpleList_RemoveAll(next, nullptr, nullptr);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, next, false);
                }
                else
                {
                    dropped->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace f4m_140a98470

// @f4 0x140a9f100
// BSTCachedCalculation<<lambda_ceaaa464ce59300213030e2cc19335c0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f110 {
class CachedByteKey;

uint8_t lambda_7523a3a4_op_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_39(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, lambda_7523a3a4_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9f110

// @f4 0x140a9f370
// BSTCachedCalculation<<lambda_ed4f5924dfd3ea63ec9e8a79992ab3f4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f380 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_46();
};

uint8_t lambda_ed4f5924_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_46()
{
    if (!ready) {
        value = lambda_ed4f5924_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f380

// @f4 0x140a9f490
// BSTCachedCalculation<<lambda_f37007fb35cded416410319f8be137b6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f4a0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_48();
};

uint8_t lambda_f37007fb_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_48()
{
    if (!ready) {
        value = lambda_f37007fb_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f4a0

// @f4 0x140a9f5e0
// BSTCachedCalculation<<lambda_fe182d9de1d09ef0bc25aeb21a9db7b0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f5f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_52();
};

uint8_t lambda_fe182d9d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_52()
{
    if (!ready) {
        value = lambda_fe182d9d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f5f0

// @f4 0x142a80ab0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a80ac0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a80ac0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a80ac0

// @f4 0x142a80b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a80b60 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a80b60

// @f4 0x142a80bb0
// `anonymous namespace'::`dynamic initializer for 'craft_SC''   hudquickcontainerdatamodel.cpp:209
namespace f4m_142a80bc0 {
struct BSFixedString;
extern BSFixedString craft_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_craft_SC();
int atexit_f(void (*function)());

// Builds the global "$CRAFT" string and schedules its release.  src: STRING "$CRAFT"
int init_craft_SC()
{
    BSFixedStringCS_ctor_3(&craft_SC_f, "$CRAFT");
    return atexit_f(destroy_craft_SC);
}
}   // namespace f4m_142a80bc0

// @f4 0x142a80be0
// `anonymous namespace'::`dynamic initializer for 'enter_SC''   hudquickcontainerdatamodel.cpp:206
namespace f4m_142a80bf0 {
struct BSFixedString;
extern BSFixedString enter_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_enter_SC();
int atexit_f(void (*function)());

// Builds the global "$ENTER" string and schedules its release.  src: STRING "$ENTER"
int init_enter_SC()
{
    BSFixedStringCS_ctor_3(&enter_SC_f, "$ENTER");
    return atexit_f(destroy_enter_SC);
}
}   // namespace f4m_142a80bf0

// @f4 0x142a80c90
// `anonymous namespace'::`dynamic initializer for 'steal_SC''   hudquickcontainerdatamodel.cpp:210
namespace f4m_142a80ca0 {
struct BSFixedString;
extern BSFixedString steal_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_steal_SC();
int atexit_f(void (*function)());

// Builds the global "$STEAL" string and schedules its release.  src: STRING "$STEAL"
int init_steal_SC()
{
    BSFixedStringCS_ctor_3(&steal_SC_f, "$STEAL");
    return atexit_f(destroy_steal_SC);
}
}   // namespace f4m_142a80ca0

// @f4 0x142a80cc0
// `anonymous namespace'::`dynamic initializer for 'take_SC''   hudquickcontainerdatamodel.cpp:205
namespace f4m_142a80cd0 {
struct BSFixedString;
extern BSFixedString take_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_take_SC();
int atexit_f(void (*function)());

// Builds the global "$TAKE" string and schedules its release.  src: STRING "$TAKE"
int init_take_SC()
{
    BSFixedStringCS_ctor_3(&take_SC_f, "$TAKE");
    return atexit_f(destroy_take_SC);
}
}   // namespace f4m_142a80cd0

// @f4 0x142a80cf0
// `anonymous namespace'::`dynamic initializer for 'talk_SC''   hudquickcontainerdatamodel.cpp:207
namespace f4m_142a80d00 {
struct BSFixedString;
extern BSFixedString talk_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_talk_SC();
int atexit_f(void (*function)());

// Builds the global "$TALK" string and schedules its release.  src: STRING "$TALK"
int init_talk_SC()
{
    BSFixedStringCS_ctor_3(&talk_SC_f, "$TALK");
    return atexit_f(destroy_talk_SC);
}
}   // namespace f4m_142a80d00

// @f4 0x142a80de0
// `anonymous namespace'::`dynamic initializer for 'workshop_SC''   hudquickcontainerdatamodel.cpp:208
namespace f4m_142a80df0 {
struct BSFixedString;
extern BSFixedString workshop_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_workshop_SC();
int atexit_f(void (*function)());

// Builds the global "$WORKSHOP" string and schedules its release.  src: STRING "$WORKSHOP"
int init_workshop_SC()
{
    BSFixedStringCS_ctor_3(&workshop_SC_f, "$WORKSHOP");
    return atexit_f(destroy_workshop_SC);
}
}   // namespace f4m_142a80df0

// @f4 0x142bcab30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bcab40

// @f4 0x142bcab90
// `anonymous namespace'::`dynamic atexit destructor for 'craft_SC''
namespace f4m_142bcaba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char craft_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_craft_SC() { BSFixedStringCS_dtor(&craft_SC_f); }
}   // namespace f4m_142bcaba0

// @f4 0x142bcaba0
// `anonymous namespace'::`dynamic atexit destructor for 'enter_SC''
namespace f4m_142bcabb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char enter_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_enter_SC() { BSFixedStringCS_dtor(&enter_SC_f); }
}   // namespace f4m_142bcabb0

// @f4 0x142bcabb0
// `anonymous namespace'::`dynamic atexit destructor for 'steal_SC''
namespace f4m_142bcabc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char steal_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_steal_SC() { BSFixedStringCS_dtor(&steal_SC_f); }
}   // namespace f4m_142bcabc0

// @f4 0x142bcabc0
// `anonymous namespace'::`dynamic atexit destructor for 'take_SC''
namespace f4m_142bcabd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char take_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_take_SC() { BSFixedStringCS_dtor(&take_SC_f); }
}   // namespace f4m_142bcabd0

// @f4 0x142bcabd0
// `anonymous namespace'::`dynamic atexit destructor for 'talk_SC''
namespace f4m_142bcabe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char talk_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_talk_SC() { BSFixedStringCS_dtor(&talk_SC_f); }
}   // namespace f4m_142bcabe0

// @f4 0x142bcac20
// `anonymous namespace'::`dynamic atexit destructor for 'workshop_SC''
namespace f4m_142bcac30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char workshop_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_workshop_SC() { BSFixedStringCS_dtor(&workshop_SC_f); }
}   // namespace f4m_142bcac30
