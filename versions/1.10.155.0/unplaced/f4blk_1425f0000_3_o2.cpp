#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <vector>
#include <xutility>


// 1.10.163: 0x1425f3690
namespace f4m_1425f3690 {
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0;

extern void FUN_142577820(int aLevel, const char* aCategory, const char* aMessage);

struct FixedString {
    size_t reserved;
    size_t length;
    char buffer[0x100];
};

void FUN_1425f3690(FixedString* self, const char* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        if (self->length + count > 0x100) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
        }

        const size_t available = 0x100 - self->length;
        const size_t toCopy = std::min(available, count);
        memcpy(self->buffer + self->length, source, toCopy);
        self->length += toCopy;
        self->buffer[self->length] = 0;
    } else {
        if (count && DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425f3690

// 1.10.163: 0x1425f3b00
namespace f4m_1425f3b00 {
struct _1425f3b00_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425c2090(_1425f3b00_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425c2130(_1425f3b00_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1425f3b00_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1425f3b00

// 1.10.163: 0x1425f3bf0
namespace f4m_1425f3bf0 {
struct _1425f3bf0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425f6710(_1425f3bf0_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425f6a00(_1425f3bf0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1425f3bf0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6710(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425f6a00(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425f6a00(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1425f3bf0

// 1.10.163: 0x1425f3ce0
namespace f4m_1425f3ce0 {
struct VectorEntry
{
    uint8_t storage[0x118];
};

struct EntryVector
{
    VectorEntry* begin;
    VectorEntry* end;
    VectorEntry* capacityEnd;
};

struct EntryBatch
{
    EntryVector output;
    size_t pendingCount;
    const VectorEntry* Pending() const
    {
        return reinterpret_cast<const VectorEntry*>(this + 1);
    }
};

void FUN_1425f6880(EntryVector* vector, size_t capacity);
void FUN_1425f8310(EntryVector* vector, const VectorEntry& value);

void FUN_1425f3ce0(EntryBatch* batch, size_t capacity)
{
    EntryVector& output = batch->output;
    if (static_cast<size_t>(output.capacityEnd - output.begin) < capacity)
    {
        if (capacity > SIZE_MAX / sizeof(VectorEntry))
        {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6880(&output, capacity);
    }

    for (size_t index = 0; index < batch->pendingCount; ++index)
    {
        FUN_1425f8310(&output, batch->Pending()[index]);
    }
}
}   // namespace f4m_1425f3ce0

// 1.10.163: 0x1425f3d80
namespace f4m_1425f3d80 {
extern const char DAT_142c67f50[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Storage layout of bnet::_impl::FixedVector<unsigned __int64,4,1,StdAllocator<unsigned __int64> > (src: PDB 1.10.155)
struct FixedVectorU64
{
    unsigned __int64* first;            // 0x00
    unsigned __int64* lastElt;          // 0x08
    unsigned __int64* storageEnd;       // 0x10
    size_t staticCount;                 // 0x18
    unsigned __int64 staticData[4];     // 0x20
};

extern "C" void FUN_1425f6940(FixedVectorU64* self, size_t n);  // _Reallocate  // src: PDB 1.10.155
extern "C" void FUN_1425f6bc0(FixedVectorU64* self, size_t n);  // _Reserve     // src: PDB 1.10.155

// CopyStaticToDynamic (src: PDB 1.10.155)
void FUN_1425f3d80(FixedVectorU64* self, size_t n)
{
    if ((size_t)(self->storageEnd - self->first) < n)
    {
        if (n > 0x1FFFFFFFFFFFFFFFULL)
            std::_Xlength_error(DAT_142c67f50);
        FUN_1425f6940(self, n);
    }

    for (size_t i = 0; i < self->staticCount; ++i)
    {
        unsigned __int64* staticPtr = self->staticData + i;
        unsigned __int64* lastPtr = self->lastElt;
        if (staticPtr < lastPtr && self->first <= staticPtr)
        {
            size_t index = staticPtr - self->first;
            if (lastPtr == self->storageEnd)
                FUN_1425f6bc0(self, 1);
            if (self->lastElt != nullptr)
                *self->lastElt = self->first[index];
        }
        else
        {
            if (lastPtr == self->storageEnd)
                FUN_1425f6bc0(self, 1);
            if (self->lastElt != nullptr)
                *self->lastElt = *staticPtr;
        }
        ++self->lastElt;
    }
}
}   // namespace f4m_1425f3d80

// 1.10.163: 0x1425f3e70
namespace f4m_1425f3e70 {
class LargeArrayElement
{
public:
    virtual ~LargeArrayElement();
    char data[0xd588];
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (destroys each element in place, then frees the block)
void LargeArray_DestroyAndFree(void* owner, LargeArrayElement* elements, size_t count)
{
    if (count) {
        LargeArrayElement* element = elements;
        size_t remaining = count;
        do {
            if (element)
                element->~LargeArrayElement();
            ++element;
        } while (--remaining);
    }
    DAT_1465a34c0(elements);
}
}   // namespace f4m_1425f3e70

// 1.10.163: 0x1425f3ed0
namespace f4m_1425f3ed0 {
extern "C" void FUN_1425ed7e0(void* self);
extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425f3ed0(void* a, void* b, uint64_t count)
{
    if (count != 0) {
        uint8_t* p = static_cast<uint8_t*>(b);
        do {
            if (p != nullptr) {
                FUN_1425ed7e0(p);
            }
            p += 0x20;
            --count;
        } while (count != 0);
    }
    void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_1465a34c0);
    fn(b);
}
}   // namespace f4m_1425f3ed0
