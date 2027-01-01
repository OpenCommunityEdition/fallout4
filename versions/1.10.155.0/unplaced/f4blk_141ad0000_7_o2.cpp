#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>


// 1.10.163: 0x141ad7140
namespace f4m_141ad7140 {
struct Manager;
struct Source;

struct Instance {
    uint8_t unk00[0x38];
    uint32_t id;
};

Instance* FUN_141ad1eb0(Manager* manager, Source* source);
int FUN_141ace260(Manager* manager, Instance* instance);
void FUN_141ad1f60(Manager* manager, Instance* instance);

struct BuildContext {
    Manager* manager;
    Source** source;
};

struct IdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() {
        uint32_t* first = 0;
        if (size) first = static_cast<uint32_t*>(data);
        return first;
    }
    uint32_t* end() {
        uint32_t* last = 0;
        if (size) last = static_cast<uint32_t*>(data) + size;
        return last;
    }
};

struct IdList {
    void* unk00;
    IdArray ids;

    int FUN_141ad7140(BuildContext& context);
};

// Creates one instance per id and registers each that is not already handled.
int IdList::FUN_141ad7140(BuildContext& context) {
    for (uint32_t id : ids) {
        Instance* instance = FUN_141ad1eb0(context.manager, *context.source);
        instance->id = id;
        if (FUN_141ace260(context.manager, instance) != 1) FUN_141ad1f60(context.manager, instance);
    }
    return 1;
}
}   // namespace f4m_141ad7140

// 1.10.163: 0x141ad7260
namespace f4m_141ad7260 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The buffer of an allocator, read inline.
inline void* QAllocatorBuffer(BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* QAllocatorBuffer(BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.QBuffer();
}

// src: modding community (BSTArray over an allocator and the shared base)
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

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(QAllocatorBuffer(*this))); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(QAllocatorBuffer(*this)) + size); }

    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QAllocatorBuffer(*this))[auiIndex]; }

    // The index of the first element equal to arItem, or -1.
    unsigned int GetItemIndex(const T& arItem)
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < GetSize() && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>: N elements in the local buffer)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// The lambda in SyncedPlaybackManager::GetSyncFamily that finds the family holding a sound.
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apFamily->GetItemIndex(uiSoundID) != (unsigned int)-1)
        {
            rpFamily = apFamily;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    BSTSmallArray<unsigned int, 2>*& rpFamily;
    unsigned int uiSoundID;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x141ad7260
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2>*>::ForEach<lambda_5c0da07845efcd8ae3b243489e475e74>(
    const lambda_5c0da07845efcd8ae3b243489e475e74& functor);
}   // namespace f4m_141ad7260

// 1.10.163: 0x141ad7350
namespace f4m_141ad7350 {
typedef void (*Callback)(__int64, int, __int64, int);
extern __int64 DAT_142c18048;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_141add660(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b107a0(__int64, int, int);

int FUN_141ad7350(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    unsigned int count;
    __int64 cursor;
    __int64 value;
    unsigned int value2;
    __int64 ptr2;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value6;
    __int64 value7;
    __int64 ptr5;
    __int64 ptr6;
    __int64 ptr7;
    __int64 value8;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 8);
    count = *(int*)((char*)obj + 0x38);
    cursor = *(__int64*)((char*)obj + 0x30);
    value = ptr + 128;
    if (count != 0) {
        do {
            value2 = *(int*)cursor;
            ptr2 = *(__int64*)obj2;
            value3 = (__int64)&value4;
            value5 = value2;
            --count;
            ptr3 = ptr2 + 288;
            FUN_141b107a0(value3, value5, 0);
            ptr4 = *(__int64*)((char*)ptr3 + 0x20);
            if (ptr4 != 0) {
                value6 = ((unsigned int)*(int*)((char*)ptr3 + 4) - 1) & (__int64)(unsigned int)(int)value4;
                value7 = value6 + (value6 << 1);
                ptr5 = ptr4 + (value7 << 3);
                if (*(__int64*)((char*)ptr4 + value7 * 8 + 16) != 0) {
                    ptr6 = 0;
                    again:
                    if (*(int*)ptr5 != (int)value2) {
                        ptr6 = ptr5;
                        ptr5 = *(__int64*)((char*)ptr5 + 0x10);
                        if (ptr5 != *(__int64*)((char*)ptr3 + 0x10)) goto again;
                        goto done;
                    }
                    ptr7 = *(__int64*)((char*)ptr5 + 0x10);
                    value8 = *(__int64*)((char*)ptr3 + 0x10);
                    value9 = *(__int64*)((char*)ptr5 + 8);
                    if (ptr7 == value8) {
                        if (ptr6 != 0) {
                            *(__int64*)((char*)ptr6 + 0x10) = value8;
                        }
                        *(__int64*)((char*)ptr5 + 0x10) = 0;
                    } else {
                        *(__int64*)((char*)ptr5 + 0x10) = 0;
                        ((Callback)DAT_142c18048)(ptr5, 24, ptr7, 24);
                        *(__int64*)((char*)ptr7 + 0x10) = 0;
                    }
                    *(int*)((char*)ptr3 + 8) += 1;
                    if (value9 != 0) {
                        FUN_141add660(value9);
                        if (*(int*)DAT_1438cce00 != 2) {
                            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                        }
                        FUN_141b0f2e0((__int64)DAT_1438cc980, value9, 0);
                    }
                }
            }
            done:
            cursor += 4;
            if ((unsigned __int64)cursor >= (unsigned __int64)value) {
                ptr = *(__int64*)((char*)ptr + 0x80);
                if (ptr != 0) {
                    cursor = ptr;
                    value = ptr + 128;
                }
            }
        } while (count != 0);
    }
    return 1;
}
}   // namespace f4m_141ad7350
