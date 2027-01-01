#include "f4_common.h"
#include <utility>
#include <new>
#include <vector>


// 1.10.163: 0x1426a4840
namespace f4m_1426a4840 {
extern void (*DAT_1465a34c0)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 48, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_1426a4840(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_1426a4840

// 1.10.163: 0x1426a4930
namespace f4m_1426a4930 {
extern void (*DAT_1465a34c0)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct TextField {
    DynamicCharacters heap;
    size_t length;
    char local[72];
    void FUN_1426aca30(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    TextField& operator=(TextField&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            FUN_1426aca30(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
struct ElementContainer {
    void* pointers[3];
    unsigned char state[0x488 - 24];
    void FUN_1426aad10(ElementContainer&);
};
struct TextRecord {
    TextField text;
    ElementContainer elements;
    TextRecord& operator=(TextRecord&& other) {
        text = std::move(other.text);
        elements.FUN_1426aad10(other.elements);
        return *this;
    }
};

// src: contiguous move assignment of text records and the bound ElementContainer cleanup
TextRecord* MoveTextRecords(TextRecord* first, TextRecord* last, TextRecord* dest) {
    for (; first != last; ++first, ++dest)
        *dest = std::move(*first);
    return dest;
}
}   // namespace f4m_1426a4930

// 1.10.163: 0x1426a4a50
namespace f4m_1426a4a50 {
extern void (*DAT_1465a34c0)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct TextField {
    DynamicCharacters heap;
    size_t length;
    char local[304];
    void FUN_142690f50(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    TextField& operator=(TextField&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            FUN_142690f50(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
struct TextRecord {
    TextField text;
    unsigned int type;
    unsigned __int64 value;
    unsigned int flags;
    unsigned __int64 firstIndex;
    unsigned __int64 lastIndex;
    TextRecord& operator=(TextRecord&& other) {
        text = std::move(other.text);
        type = other.type;
        value = other.value;
        flags = other.flags;
        firstIndex = other.firstIndex;
        lastIndex = other.lastIndex;
        return *this;
    }
};
static_assert(sizeof(TextRecord)==0x178,"record stride");
// src: contiguous move assignment, including the bound inline-string fallback.
TextRecord* MoveTextValueRange(TextRecord* first, TextRecord* last, TextRecord* dest) {
    for (; first != last; ++first, ++dest)
        *dest = std::move(*first);
    return dest;
}
}   // namespace f4m_1426a4a50

// 1.10.163: 0x1426a4b80
namespace f4m_1426a4b80 {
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

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector_1426a4b80;

// FixedString<char,N,1,1>: the heap vector, the length and the characters in place.
template <size_t N>
struct FixedStringData_1426a4b80 {
    unsigned __int64 size() const { return uiLength; }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

    CharVector_1426a4b80 kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// FixedString<char,72,1,1>.
struct FixedString72_1426a4b80 : FixedStringData_1426a4b80<72> {
    FixedString72_1426a4b80& operator=(FixedString72_1426a4b80&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            FUN_1426aca30(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    void FUN_1426aca30(const char* apText, unsigned __int64 auiLength);   // Append
};

// FixedString<char,300,1,1>.
struct FixedString300_1426a4b80 : FixedStringData_1426a4b80<300> {
    FixedString300_1426a4b80& operator=(FixedString300_1426a4b80&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            FUN_142690f50(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    void FUN_142690f50(const char* apText, unsigned __int64 auiLength);   // Append
};

// A record (0x1c0 bytes): a name, a value and a text.
struct TextRecord_1426a4b80 {
    TextRecord_1426a4b80& operator=(TextRecord_1426a4b80&& arOther) {
        kName = std::move(arOther.kName);
        iValue = arOther.iValue;
        kText = std::move(arOther.kText);
        return *this;
    }

    FixedString72_1426a4b80 kName;              // 0x000
    int iValue;                                 // 0x068
    FixedString300_1426a4b80 kText;             // 0x070
};

// src: reasoned name 0x1426a4b80: std::_Move over the records: move-assigns [first, last) to dest, returns the end of dest.
TextRecord_1426a4b80* FUN_1426a4b80(TextRecord_1426a4b80* apFirst, TextRecord_1426a4b80* apLast, TextRecord_1426a4b80* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = std::move(*apFirst);
    return apDest;
}
}   // namespace f4m_1426a4b80

// 1.10.163: 0x1426a4ef0
namespace f4m_1426a4ef0 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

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
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

// src: the shared map's FixedString<char,N,1,1,StdAllocator<char> >::Append. A heap vector, the length and the
// characters in place; the vector holds the text once it outgrows the buffer.
template <class T, int N, int A, int B, class Allocator>
class FixedString {
public:
    FixedString& operator=(const FixedString& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const T* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    std::vector<T, Allocator> kHeap;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;
typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > String10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > String32;

// The map's name for FixedString<char,512,1,0,StdAllocator<char> >.
class DynFixedString_1425947f0 {
public:
    DynFixedString_1425947f0& operator=(const DynFixedString_1425947f0& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void Append(const char* apText, unsigned __int64 auiLength);

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[512];
};

// FixedString<char,40,...>, whose Append is not in the map yet.
class String40_14263ebe0 {
public:
    String40_14263ebe0& operator=(const String40_14263ebe0& arOther) {
        Clear();
        FUN_14263ebe0(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void FUN_14263ebe0(const char* apText, unsigned __int64 auiLength);   // Append

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[40];
};

// One 0x330-byte record of the bnet library: strings and two numbers, copied member by member.
struct Record_1426a4ef0 {
    String10 kShort;              // 0x000
    int iFirst;                   // 0x030
    String32 kName;               // 0x038
    DynFixedString_1425947f0 kText;  // 0x078
    int iSecond;                  // 0x298
    String40_14263ebe0 kThird;    // 0x2a0
    String40_14263ebe0 kFourth;   // 0x2e8
};

// Copies [apFirst, apLast) over the records from apDest on and returns the end of the copy (std::copy's loop).
Record_1426a4ef0* FUN_1426a4ef0(const Record_1426a4ef0* apFirst, const Record_1426a4ef0* apLast, Record_1426a4ef0* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_1426a4ef0
