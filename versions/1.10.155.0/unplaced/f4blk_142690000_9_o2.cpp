#include "f4_common.h"
#include <memory>
#include <new>
#include <utility>
#include <vector>


// 1.10.163: 0x142699bf0
namespace f4m_142699bf0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142699bf0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425bfc70(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142699bf0(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1425bfc70(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425bfc70(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425bfc70(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425bfc70(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142699bf0

// 1.10.163: 0x142699d70
namespace f4m_142699d70 {
struct FUN_142699d70_Element {
    uint8_t base[0x10];
    void* buffer;
    uint64_t size;
    uint64_t capacity;
    uint8_t rest[0x48];
};

extern void (*DAT_1465a34c0)(void* block);

// Destroys the elements in [first, last): frees each element's buffer and clears its size fields.
void FUN_142699d70(FUN_142699d70_Element* first, FUN_142699d70_Element* last)
{
    for (; first != last; ++first) {
        if (first && first->buffer) {
            DAT_1465a34c0(first->buffer);
            first->buffer = 0;
            first->size = 0;
            first->capacity = 0;
        }
    }
}
}   // namespace f4m_142699d70

// 1.10.163: 0x142699dd0
namespace f4m_142699dd0 {
extern void (*DAT_1465a34c0)(void* storage);

struct BufferStorage
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedEntry
{
    uint64_t key;
    uint64_t state;
    BufferStorage storage;
    uint8_t inlineBuffer[0x48];
};

void FUN_142699dd0(BufferedEntry* first, BufferedEntry* last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->storage.Release();
    }
}
}   // namespace f4m_142699dd0

// 1.10.163: 0x142699f00
namespace f4m_142699f00 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* DAT_1465a22c8;          // the log sink, when one is set
extern int DAT_1438b09d4;            // the most severe level that is logged
extern int DAT_1438b09d8;            // the logging threshold
extern const char DAT_1430383c0[];   // the library's log category

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

// FixedString<char,N,1,1>: the heap vector, the length and the characters in place.
template <class T, int N, int B1, int B2, class TAllocator>
class FixedString {
public:
    FixedString& operator=(FixedString&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            Append(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    unsigned __int64 size() const { return uiLength; }
    const T* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    std::vector<T, TAllocator> kHeap;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

// A named record (0x70 bytes): two values and a name.
struct NamedRecord_142699f00 {
    NamedRecord_142699f00& operator=(NamedRecord_142699f00&& arOther) {
        uiFirst = arOther.uiFirst;
        uiSecond = arOther.uiSecond;
        kName = std::move(arOther.kName);
        return *this;
    }

    unsigned __int64 uiFirst;                   // 0x00
    unsigned __int64 uiSecond;                  // 0x08
    bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > kName;   // 0x10
};

// src: reasoned name 0x142699f00: std::_Move over the records: move-assigns [first, last) to dest, returns the end of dest.
NamedRecord_142699f00* FUN_142699f00(NamedRecord_142699f00* apFirst, NamedRecord_142699f00* apLast, NamedRecord_142699f00* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = std::move(*apFirst);
    return apDest;
}
}   // namespace f4m_142699f00
