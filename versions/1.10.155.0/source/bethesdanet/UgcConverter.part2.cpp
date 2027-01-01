#include "f4_common.h"
#include <algorithm>
#include <vector>
#include <new>
#include <utility>
#include <stdlib.h>
#include <type_traits>

// @f4 0x1426a5ae0
// ??$_Rotate@PEAVUgcReleaseNote@bnet@@_JV12@@std@@YAXPEAVUgcReleaseNote@bnet@@00PEA_J0@Z
namespace f4m_1426a5af0 {
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
template <unsigned Capacity> class FixedString {
  char *m_data;
  char *m_end, *m_capacityEnd;
  size_t m_length;
  char m_buffer[Capacity];

public:
  void releaseDynamicStorage() {
    if (m_data) {
      DAT_1465a34c0(m_data);
      m_data = 0;
      m_end = 0;
      m_capacityEnd = 0;
    }
  }
};

class UgcReleaseNote;
extern void bnet_UgcReleaseNote_ctor(UgcReleaseNote *, const UgcReleaseNote &);
extern UgcReleaseNote &bnet_UgcReleaseNote_op_assign(UgcReleaseNote *, const UgcReleaseNote &);
class UgcReleaseNote {
  FixedString<10> m_id;
  int m_version;
  FixedString<32> m_versionName;
  FixedString<512> m_description;
  int m_platform;
  FixedString<33> m_published, m_updated;

public:
  UgcReleaseNote(const UgcReleaseNote &other) { bnet_UgcReleaseNote_ctor(this, other); }
  UgcReleaseNote &operator=(const UgcReleaseNote &other) {
    return bnet_UgcReleaseNote_op_assign(this, other);
  }
  ~UgcReleaseNote() {
    m_updated.releaseDynamicStorage();
    m_published.releaseDynamicStorage();
    m_description.releaseDynamicStorage();
    m_versionName.releaseDynamicStorage();
    m_id.releaseDynamicStorage();
  }
};
} // namespace bnet
// src: PDB 1.10.155
template void std::_Rotate(bnet::UgcReleaseNote *, bnet::UgcReleaseNote *,
                           bnet::UgcReleaseNote *, __int64 *,
                           bnet::UgcReleaseNote *);
}   // namespace f4m_1426a5af0

// @f4 0x1426a8470
// ??$swap@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXAEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0@Z
namespace f4m_1426a8480 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            DAT_1465a34c0(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_1426a8480

// @f4 0x1426a85c0
// ??$swap@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXAEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0@Z
namespace f4m_1426a85d0 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            DAT_1465a34c0(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap_2(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_1426a85d0

// @f4 0x1426a8870
// ??$swap@VMediaImageFile@bnet@@@std@@YAXAEAVMediaImageFile@bnet@@0@Z
namespace f4m_1426a8880 {
extern void (*DAT_1465a34c0)(void*);

struct FixedString_1426a8e00 {
    char* begin;
    char* cur;
    char* storage;
    unsigned long long size;
    char inlineChar;
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
    ~FixedString_1426a8e00() { if (begin) DAT_1465a34c0(begin); }
};

struct ScanState {
    int mode;
    void* source;
    int flags;
    void* first;
    void* second;
};

struct Scanner : FixedString_1426a8e00 {
    char buffer[0x150 - sizeof(FixedString_1426a8e00)];
    ScanState state;
    Scanner(Scanner& other)
        : FixedString_1426a8e00(static_cast<FixedString_1426a8e00&&>(other))
    {
        state.mode = other.state.mode;
        state.source = other.state.source;
        state.flags = other.state.flags;
        state.first = other.state.first;
        state.second = other.state.second;
    }
};

void bnet_MediaImageFile_op_assign(Scanner* self, Scanner* out);
void std_vector_op_assign(Scanner* out, FixedString_1426a8e00* text);
void detail_FixedString_Append(Scanner* out, char* data, unsigned long long size);

// reasoned name
void std_swap_3(Scanner* self, Scanner* out)
{
    Scanner snapshot(*self);
    bnet_MediaImageFile_op_assign(self, out);
    out->size = 0;
    out->inlineChar = 0;
    out->cur = out->begin;
    if (snapshot.storage - snapshot.begin) {
        std_vector_op_assign(out, &snapshot);
        out->size = snapshot.size;
    } else {
        detail_FixedString_Append(out, &snapshot.inlineChar, snapshot.size);
    }
    snapshot.size = 0;
    snapshot.inlineChar = 0;
    snapshot.cur = snapshot.begin;
    out->state.mode = snapshot.state.mode;
    out->state.source = snapshot.state.source;
    out->state.flags = snapshot.state.flags;
    out->state.first = snapshot.state.first;
    out->state.second = snapshot.state.second;
}
}   // namespace f4m_1426a8880

// @f4 0x1426a89d0
// ??$swap@VMediaLink@bnet@@@std@@YAXAEAVMediaLink@bnet@@0@Z
namespace f4m_1426a89e0 {
// src: reasoned name. std::swap for a Bethesda.net record made of a short fixed-capacity string, an int and a long
// fixed-capacity string: move the first into a temporary, move the second over the first, move the temporary over
// the second (the record's move assignment, bnet_MediaLink_op_assign, is not inlined), then destroy the temporary.

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };
}
}

// src: shared symbol map (FixedString_1426a9130: Bethesda.net fixed-capacity string, 0x68 bytes; heap vector first)
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;   // 00
    size_t m_length;                                              // 18
    char m_local[0x48];                                           // 20
};

// src: shared symbol map (FixedString_1426a8e00: Bethesda.net fixed-capacity string, 0x150 bytes; heap vector first)
struct FixedString_1426a8e00
{
    FixedString_1426a8e00(FixedString_1426a8e00&& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;   // 00
    size_t m_length;                                              // 18
    char m_local[0x130];                                          // 20
};

// The record (layout from the member-wise move).
struct Record_1426a89e0
{
    Record_1426a89e0(Record_1426a89e0&& other)
        : m_name(static_cast<FixedString_1426a9130&&>(other.m_name)),
          m_type(other.m_type),
          m_value(static_cast<FixedString_1426a8e00&&>(other.m_value))
    {
    }

    Record_1426a89e0& operator=(Record_1426a89e0&& other);

    FixedString_1426a9130 m_name;    // 000
    int m_type;                      // 068
    FixedString_1426a8e00 m_value;   // 070
};

void bnet_MediaLink_op_assign(Record_1426a89e0* dest, Record_1426a89e0* src);   // the record's move assignment

inline Record_1426a89e0& Record_1426a89e0::operator=(Record_1426a89e0&& other)
{
    bnet_MediaLink_op_assign(this, &other);
    return *this;
}

void std_swap_4(Record_1426a89e0& a, Record_1426a89e0& b)
{
    Record_1426a89e0 tmp(static_cast<Record_1426a89e0&&>(a));
    a = static_cast<Record_1426a89e0&&>(b);
    b = static_cast<Record_1426a89e0&&>(tmp);
}
}   // namespace f4m_1426a89e0

// @f4 0x1426a8ab0
// ??$swap@VPrice@VCCS@bnet@@@std@@YAXAEAVPrice@VCCS@bnet@@0@Z
namespace f4m_1426a8ac0 {
extern unsigned __int64 DAT_1465a34c0;

extern void VCCS_Price_ctor(void* dest, const void* src);
extern void VCCS_Price_op_assign(void* dest, const void* src);
extern void Currency_Info_dtor(void* info);
extern void impl_FixedVector_dtor(void* vector);

// src: PDB 1.10.155 bnet::_impl::FixedString<200,1,1>
struct PriceTag
{
    unsigned __int64 m_begin;
    unsigned __int64 m_end;
    unsigned __int64 m_capacity;
    unsigned __int64 m_length;
    char m_buffer[200];

    ~PriceTag()
    {
        if (m_begin)
            reinterpret_cast<void (*)(void*)>(DAT_1465a34c0)(reinterpret_cast<void*>(m_begin));
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia,1,1>
struct PriceMedia
{
    char m_data[0x518];

    ~PriceMedia()
    {
        impl_FixedVector_dtor(m_data);
    }
};

// src: PDB 1.10.155 bnet::Optional<bnet::VCCS::Currency::Info,1>
struct PriceCurrencyInfo
{
    char m_data[0xd8];
    bool m_has;
    char m_pad[7];

    ~PriceCurrencyInfo()
    {
        if (m_has)
        {
            Currency_Info_dtor(m_data);
            m_has = false;
        }
    }
};

// src: PDB 1.10.155 bnet::VCCS::Price
struct Price
{
    int m_id;                        // 0x000
    char m_pad0[4];
    unsigned __int64 m_amount;       // 0x008
    unsigned __int64 m_originalAmount; // 0x010
    bool m_isOnSale;                 // 0x018
    char m_pad1[7];
    PriceTag m_tag;                  // 0x020
    unsigned __int64 m_startTime;    // 0x108
    unsigned __int64 m_endTime;      // 0x110
    PriceMedia m_media;              // 0x118
    PriceCurrencyInfo m_currencyInfo; // 0x630

    Price(const Price* other)
    {
        VCCS_Price_ctor(this, other);
    }
};

// src: PDB 1.10.155 std::swap<bnet::VCCS::Price>
void std_swap_5(Price* first, Price* second)
{
    Price temp(first);
    VCCS_Price_op_assign(first, second);
    VCCS_Price_op_assign(second, &temp);
}
}   // namespace f4m_1426a8ac0

// @f4 0x1426a8b70
// ??$swap@VUgcReleaseNote@bnet@@@std@@YAXAEAVUgcReleaseNote@bnet@@0@Z
namespace f4m_1426a8b80 {
// src: reasoned. A swap of two Bethesda.net records (0x330 bytes, a run of bnet FixedString fields): copy the first into a
// temporary, assign the second to the first, then the temporary to the second (std::swap before move semantics).

struct BnetRecord1426a8b80;
void bnet_UgcReleaseNote_ctor(BnetRecord1426a8b80* self, const BnetRecord1426a8b80* other);                         // copy constructor
BnetRecord1426a8b80* bnet_UgcReleaseNote_op_assign(BnetRecord1426a8b80* self, const BnetRecord1426a8b80* other);         // operator=
void bnet_UgcReleaseNote_dtor(BnetRecord1426a8b80* self);                                                           // destructor

struct BnetRecord1426a8b80
{
    BnetRecord1426a8b80(const BnetRecord1426a8b80& other) { bnet_UgcReleaseNote_ctor(this, &other); }
    ~BnetRecord1426a8b80() { bnet_UgcReleaseNote_dtor(this); }
    BnetRecord1426a8b80& operator=(const BnetRecord1426a8b80& other) { return *bnet_UgcReleaseNote_op_assign(this, &other); }

    char m_fields[0x330];   // strings and values, not used here
};

void SwapBnetRecords(BnetRecord1426a8b80& a, BnetRecord1426a8b80& b)
{
    BnetRecord1426a8b80 tmp(a);
    a = b;
    b = tmp;
}
}   // namespace f4m_1426a8b80

// @f4 0x1426acf70
// ?ConvertAuthorArray@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAV?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$
namespace f4m_1426acf80 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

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
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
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

// A FixedString without overflow: the characters always in place.  src: bnet SDK (mangled names)
template <class Char, unsigned N, bool Overflow, bool Terminate, class Allocator>
class FixedString {
public:
    FixedString& operator=(const Char* apText) {
        Clear();
        detail_FixedString_Append_2(apText, impl_StringUtil_CodePointLength(apText));
        return *this;
    }
    void Clear() {
        uiSize = 0;
        aStorage[0] = 0;
    }
    static unsigned __int64 impl_StringUtil_CodePointLength(const Char* apText);   // the text's length (char_traits)

private:
    void detail_FixedString_Append_2(const Char* apText, unsigned __int64 auiCount);   // Append

    void* pReserved;
    unsigned __int64 uiSize;
    Char aStorage[N];
};

}  // namespace _detail

template <unsigned N, bool Overflow, bool Terminate, class Allocator>
class FixedString : public _detail::FixedString<char, N, Overflow, Terminate, Allocator> {
public:
    FixedString& operator=(const char* apText) {
        _detail::FixedString<char, N, Overflow, Terminate, Allocator>::operator=(apText);
        return *this;
    }
};

}  // namespace _impl

enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedString<512, false, false, bnet::_impl::StdAllocator<char> > ErrorText_1426acf80;

// The map's FixedString_1426a90a0: a FixedString of 40 characters (heap vector, length, characters in place).
struct FixedString_1426a90a0 {
    FixedString_1426a90a0() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    FixedString_1426a90a0(FixedString_1426a90a0&& arOther);

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[40];
};

// The map's DynArray_1426b0230: a FixedVector of 20 strings (heap vector, count, strings in place).
class DynArray_1426b0230 {
public:
    unsigned __int64 size() const { return uiCount; }
    unsigned __int64 capacity() const { return !kHeap.empty() ? kHeap.capacity() : 20; }
    void reserve(unsigned __int64 auiCount) {
        if (auiCount > capacity())
            std_vector_reserve(auiCount);
    }
    void push_back(FixedString_1426a90a0&& arValue);
    FixedString_1426a90a0& impl_FixedVector_back();          // back()
    void std_vector_reserve(unsigned __int64 auiCount);   // the heap vector's reserve

private:
    std::vector<FixedString_1426a90a0, bnet::_impl::StdAllocator<FixedString_1426a90a0> > kHeap;
    unsigned __int64 uiCount;
    unsigned char acStatic[20 * sizeof(FixedString_1426a90a0)];
};

// One child node of the reply (16 bytes).
struct NodeRef_1426acf80 {
    const void* pNode;
    const void* pExtra;
};

// A FixedVector of 40 child nodes: the heap vector, the count and the nodes in place.
struct NodeArray_1426acf80 {
    NodeArray_1426acf80() : pFirst(0), pLast(0), pEnd(0), uiCount(0) {}
    NodeRef_1426acf80* data() const { return pFirst; }
    const NodeRef_1426acf80* beginFrom(const NodeRef_1426acf80* pFirst) const { return pFirst != pLast ? pFirst : acStatic; }
    const NodeRef_1426acf80* endFrom(const NodeRef_1426acf80* pFirst, unsigned __int64 uiSize) const { return pFirst != pLast ? pFirst + uiSize : acStatic + uiSize; }
    unsigned __int64 size() const { return uiCount; }

    NodeRef_1426acf80* pFirst;
    NodeRef_1426acf80* pLast;
    NodeRef_1426acf80* pEnd;
    unsigned __int64 uiCount;
    NodeRef_1426acf80 acStatic[40];
};

struct ElementNode_1426acf80;
int bnet_ElementNode_GetSubStringArray(const ElementNode_1426acf80* apNode, const char* apName, NodeArray_1426acf80& arNodes);   // GetElementNodeArray
void bnet_JsonSubString_CopyTo(const NodeRef_1426acf80* apNode, FixedString_1426a90a0* apText);                        // converts one user

namespace bnet {
struct UgcConverter {
    static void ConvertAuthorArray(const ElementNode_1426acf80* apNode, DynArray_1426b0230& arUsers, BNetError& arError, ErrorText_1426acf80& arErrorText);
};
}  // namespace bnet

// src: PC_PDB_2019 0x1426acf80: reads the "users" array of an author reply into the user names.
void bnet::UgcConverter::ConvertAuthorArray(const ElementNode_1426acf80* apNode, DynArray_1426b0230& arUsers, bnet::BNetError& arError, ErrorText_1426acf80& arErrorText)
{
    arError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    NodeArray_1426acf80 kNodes;
    const int iError = bnet_ElementNode_GetSubStringArray(apNode, "users", kNodes);
    NodeRef_1426acf80* pData = kNodes.data();
    if (iError != 0) {
        arErrorText = "Author array converter: \"users\" not found in Json";
        if (pData != 0)
            DAT_1465a34c0(pData);
        return;
    }
    arError = bnet::BNET_OK;
    const unsigned __int64 uiUsersSize = arUsers.size();
    const unsigned __int64 uiSize = kNodes.size();
    arUsers.reserve(uiUsersSize + uiSize);
    for (const NodeRef_1426acf80* pNode = kNodes.beginFrom(pData), *pEnd = kNodes.endFrom(pData, uiSize); pNode != pEnd; ++pNode) {
        arUsers.push_back(FixedString_1426a90a0());
        bnet_JsonSubString_CopyTo(pNode, &arUsers.impl_FixedVector_back());
        if (arError != bnet::BNET_OK)
            break;
    }
    if (pData != 0)
        DAT_1465a34c0(pData);
}
}   // namespace f4m_1426acf80

// @f4 0x1426ad130
// ?ConvertComment@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAVUgcComment@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426ad140 {
namespace bnet {
struct JsonSubString {
  const char *data;
  size_t size;
  JsonSubString() : data(0), size(0) {}
};
extern void (*DAT_1465a34c0)(void *);
class ElementNode;
namespace _impl {
template <class T> class StdAllocator {};
template <int Capacity, int Grow = 0, int Flags = 0,
          class Allocator = StdAllocator<char>>
class FixedString {
public:
  char *first, *last, *limit;
  size_t length;
  char buffer[Capacity];
  FixedString() : first(0), limit(0), length(0) {
    buffer[0] = 0;
    last = first;
  }
  ~FixedString() {
    if (first)
      DAT_1465a34c0(first);
  }
  size_t heapCapacity() const { return limit - first; }
  const char *text() const { return heapCapacity() ? first : buffer; }
};
template <> class FixedString<512> {
public:
  size_t capacity, length;
  char buffer[512];
};
} // namespace _impl
class UgcComment {
public:
  _impl::FixedString<64, 1, 1> m_username;
  _impl::FixedString<10, 1, 1> m_authorId;
  _impl::FixedString<32, 1, 1> m_commentId;
  _impl::FixedString<512, 1, 0> m_comment;
  _impl::FixedString<256, 1, 1> m_avatar;
  _impl::FixedString<33, 1, 1> m_published, m_updated;
};
enum BNetError : unsigned __int64 {
  Success = 0,
  MissingField = 0x2000000000005ULL
};
class UgcConverter {
public:
  static void ConvertComment(const ElementNode *, UgcComment &, BNetError &,
                             _impl::FixedString<512> &);
};
extern int bnet_ElementNode_GetString(const ElementNode *, const char *, JsonSubString *);
extern int bnet_ElementNode_GetInteger(const ElementNode *, const char *, unsigned *);
extern size_t impl_StringUtil_CodePointLength(const char *);
extern void detail_FixedString_Append_2(void *, const char *, size_t);
extern void bnet_JsonSubString_CopyTo_2(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_3(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_4(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_5(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_6(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_7(const JsonSubString *, void *);
extern _impl::FixedString<128, 1, 1> &
detail_FixedString_format(_impl::FixedString<128, 1, 1> *, const char *, ...);
extern const char DAT_14306dea8[], DAT_14306dee0[], DAT_14306df20[],
    DAT_14306df60[], DAT_14306df98[], DAT_14306dfd8[];
inline void missing(_impl::FixedString<512> &error, const char *message) {
  error.length = 0;
  error.buffer[0] = 0;
  detail_FixedString_Append_2(&error, message, impl_StringUtil_CodePointLength(message));
}
// src: PDB 1.10.155
void UgcConverter::ConvertComment(const ElementNode *node, UgcComment &out,
                                  BNetError &result,
                                  _impl::FixedString<512> &error) {
  result = MissingField;
  JsonSubString field;
  if (bnet_ElementNode_GetString(node, "username", &field))
    return missing(error, DAT_14306dea8);
  bnet_JsonSubString_CopyTo_2(&field, &out.m_username);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "comment_id", &field))
    return missing(error, DAT_14306dee0);
  bnet_JsonSubString_CopyTo_3(&field, &out.m_commentId);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "comment", &field))
    return missing(error, DAT_14306df20);
  bnet_JsonSubString_CopyTo_4(&field, &out.m_comment);
  field.data = 0;
  field.size = 0;
  if (!bnet_ElementNode_GetString(node, "updated", &field))
    bnet_JsonSubString_CopyTo_5(&field, &out.m_updated);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "avatar", &field))
    return missing(error, DAT_14306df60);
  bnet_JsonSubString_CopyTo_6(&field, &out.m_avatar);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "published", &field))
    return missing(error, DAT_14306df98);
  bnet_JsonSubString_CopyTo_5(&field, &out.m_published);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "author_id", &field)) {
    unsigned authorId = 0;
    if (bnet_ElementNode_GetInteger(node, "author_id", &authorId))
      return missing(error, DAT_14306dfd8);
    _impl::FixedString<128, 1, 1> formatted;
    detail_FixedString_format(&formatted, "\"%d\"", authorId);
    field.data = formatted.text();
    field.size = formatted.length;
  }
  bnet_JsonSubString_CopyTo_7(&field, &out.m_authorId);
  result = Success;
}
} // namespace bnet
}   // namespace f4m_1426ad140

// @f4 0x1426ad470
// ?ConvertCommentArray@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAV?$FixedVector@VUgcComment@bnet@@$0BE@$00V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@_impl@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0
namespace f4m_1426ad480 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            std_vector_reserve_2(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void std_vector_reserve_2(size_t auiCount);
    // Appends a copy (FixedVector::PushBack).
    void impl_FixedVector_push_back(const T& arValue);
    // The last element (LastSlotAddress).
    T* impl_FixedVector_back_2();

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return reinterpret_cast<T**>(m_acFixed); }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = static_cast<T**>(impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with a fixed buffer.  src: bnet SDK (mangled names)
template <unsigned __int64 Capacity, int A, int B, class Allocator>
class FixedString {
public:
    // Appends text.
    void detail_FixedString_Append_2(const char* apText, size_t auiLength);

    FixedString& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        detail_FixedString_Append_2(apText, impl_StringUtil_CodePointLength(apText));
        return *this;
    }

    // char_traits length.
    static size_t impl_StringUtil_CodePointLength(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;
    // This unit's own copy of GetElementNodeArray (the linker kept both); it touches only what it is given.
    __declspec(noalias) ErrorCode bnet_ElementNode_GetElementNodeArray(const char* apName,
        _impl::FixedVector<const ElementNode*, 25, 1, _impl::StdAllocator<const ElementNode*> >& arNodes) const;

    // Finds the named child element of the given kind.
    ErrorCode bnet_ElementNode_GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};

// Collects the children of the named array element.
template <class Vector>
ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, Vector& arNodes) const
{
    arNodes.clear();
    const ElementNode* pArray;
    ErrorCode eResult = bnet_ElementNode_GetNodeReference(apName, pArray, 2);
    if (eResult == kOK) {
        const ElementNode* pChild = pArray->m_pChildren;
        arNodes.reserve(arNodes.size() + pArray->m_uiChildCount);
        for (; pChild != pArray->m_pChildren + pArray->m_uiChildCount; ++pChild) {
            arNodes.push_back(pChild);
        }
    }
    return eResult;
}



// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// One comment on user-generated content (layout opaque here: built and destroyed out of line).
class UgcComment {
public:
    char acData[0x4a0];
};

// A comment being built: constructed by the SDK's out-of-line constructor, destroyed by its destructor.
class UgcCommentStorage_FUN_1426aa550 : public UgcComment {
public:
    ~UgcCommentStorage_FUN_1426aa550();
};
class UgcCommentTemp_FUN_1426a9b00 : public UgcCommentStorage_FUN_1426aa550 {
public:
    UgcCommentTemp_FUN_1426a9b00();
};

class UgcConverter {
public:
    static void ConvertComment(const ElementNode* apNode, UgcComment& arComment, BNetError& arError,
        _impl::FixedString<0x200, 0, 0, _impl::StdAllocator<char> >& arErrorText);
    // src: PC_PDB_2019 0x1426ad480
    static void ConvertCommentArray(const ElementNode* apRoot,
        _impl::FixedVector<UgcComment, 20, 1, _impl::StdAllocator<UgcComment> >& arComments, BNetError& arError,
        _impl::FixedString<0x200, 0, 0, _impl::StdAllocator<char> >& arErrorText);
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 25, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::UgcComment, 20, 1, bnet::_impl::StdAllocator<bnet::UgcComment> > UgcCommentArray;

// "missing comments array" message.
extern const char DAT_14306e018[];

// Parses the "comments" array of a reply into comments; stops at the first element that fails.
// src: PC_PDB_2019 0x1426ad480
void bnet::UgcConverter::ConvertCommentArray(const bnet::ElementNode* apRoot, UgcCommentArray& arComments,
    bnet::BNetError& arError, bnet::_impl::FixedString<0x200, 0, 0, bnet::_impl::StdAllocator<char> >& arErrorText)
{
    arError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    ElementNodeArray kNodes;
    if (apRoot->bnet_ElementNode_GetElementNodeArray("comments", kNodes) != bnet::ElementNode::kOK) {
        arErrorText = DAT_14306e018;
        return;
    }
    arError = bnet::BNET_OK;
    arComments.reserve(arComments.size() + kNodes.size());
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        arComments.impl_FixedVector_push_back(bnet::UgcCommentTemp_FUN_1426a9b00());
        bnet::UgcConverter::ConvertComment(*pNode, *arComments.impl_FixedVector_back_2(), arError, arErrorText);
        if (arError != bnet::BNET_OK) {
            break;
        }
    }
}
}   // namespace f4m_1426ad480

// @f4 0x1426ad600
// ?ConvertContent@UgcConverter@bnet@@SAXPEBVElementNode@2@_NAEAVUgcContent@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426ad610 {


// Heap free and CRT container orphan function pointers used by bnet::_impl::StdAllocator / std::vector.
extern void (*DAT_1465a34c0)(void*);
extern void (*DAT_142c176f8)(void*);

extern const char DAT_142d13068[];  // "version"
extern const char DAT_142d13070[];  // "lang"
extern const char DAT_142d1bce0[];  // "description"
extern const char DAT_142d1edac[];  // "name"
extern const char DAT_142d1f800[];  // "price"
extern const char DAT_142d20894[];  // "rating"
extern const char DAT_142e7ea14[];  // "state"
extern const char DAT_143052db8[];  // "content_id"
extern const char DAT_1430543b0[];  // "categories"
extern const char DAT_143054420[];  // "required_mods"
extern const char DAT_143054430[];  // "required_dlc"
extern const char DAT_143054440[];  // "wip"
extern const char DAT_143054444[];  // "cc_mod"
extern const char DAT_143054460[];  // "bundle"
extern const char DAT_143054468[];  // "entitlement_id"
extern const char DAT_143054628[];  // "is_public"
extern const char DAT_143054638[];  // "is_published"
extern const char DAT_143054e28[];  // "product"
extern const char DAT_1430567e8[];  // "platform"
extern const char DAT_14305cd08[];  // "username"
extern const char DAT_143069110[];  // "catalog_item_id"
extern const char DAT_14306d818[];  // "Content converter: \"content_id\" not found in Json"
extern const char DAT_14306d84c[];  // "\"%d\""
extern const char DAT_14306d858[];  // "Content converter: \"name\" not found in Json"
extern const char DAT_14306d888[];  // "Content converter: \"description\" not found in Json"
extern const char DAT_14306d8c0[];  // "Content converter: \"product\" not found in Json"
extern const char DAT_14306d8f0[];  // "published"
extern const char DAT_14306d900[];  // "updated"
extern const char DAT_14306d908[];  // "Content converter: \"updated\" not found in Json"
extern const char DAT_14306d940[];  // "Content converter: \"content_id\" not found a required mod in Json"
extern const char DAT_14306d988[];  // "platform_data"
extern const char DAT_14306d998[];  // "Content converter: \"entitlement_id\" not found in Json"
extern const char DAT_14306d9d0[];  // "author_id"
extern const char DAT_14306d9e0[];  // "Content converter: \"author_id\" not found in Json"
extern const char DAT_14306da18[];  // "Content converter: \"username\" not found in Json"
extern const char DAT_14306da48[];  // "cdp_branch_id"
extern const char DAT_14306da58[];  // "cdp_product_id"
extern const char DAT_14306da68[];  // "Content converter: \"version\" not found in Json"
extern const char DAT_14306da98[];  // "depot_size"
extern const char DAT_14306daa8[];  // "preview_file_url"
extern const char DAT_14306dac0[];  // "preview_file_size"
extern const char DAT_14306dad8[];  // "Content converter: \"preview_file_size\" not found in Json"
extern const char DAT_14306db18[];  // "view_count"
extern const char DAT_14306db28[];  // "Content converter: \"view_count\" not found in Json"
extern const char DAT_14306db60[];  // "follower_count"
extern const char DAT_14306db70[];  // "Content converter: \"follower_count\" not found in Json"
extern const char DAT_14306dba8[];  // "like_count"
extern const char DAT_14306dbb8[];  // "Content converter: \"like_count\" not found in Json"
extern const char DAT_14306dbf0[];  // "rating_count"
extern const char DAT_14306dc00[];  // "is_subscribed"
extern const char DAT_14306dc10[];  // "Content converter: \"is_subscribed\" not found in Json"
extern const char DAT_14306dc48[];  // "can_mark_as_public"
extern const char DAT_14306dc60[];  // "mark_public_date"
extern const char DAT_14306dc78[];  // "download_count_all"
extern const char DAT_14306dc90[];  // "Content converter: \"download_count_all\" not found in Json"
extern const char DAT_14306dcd0[];  // "download_count_week"
extern const char DAT_14306dce8[];  // "Content converter: \"download_count_week\" not found in Json"
extern const char DAT_14306dd24[];  // "media"
extern const char DAT_14306dd30[];  // "Content converter: \"catalog_item_id\" not found in Json"
extern const char DAT_14306dd68[];  // "prices"
extern const char DAT_14306dd70[];  // "ConvertItem: \"prices\" or \"price\" not found in JSON"
extern const char DAT_14306ddb0[];  // "Content converter: \"state\" not found on a platform in platform_data"
extern const char DAT_14306ddf8[];  // "Content converter: \"state\" contained an invalid value"

// Callees by bound address.
extern int bnet_ElementNode_GetString(const void* node, const char* key, void* out);
extern int bnet_ElementNode_GetInteger(const void* node, const char* key, int* out);
extern int bnet_ElementNode_GetBool(const void* node, const char* key, bool* out);
extern int bnet_ElementNode_GetDouble(const void* node, const char* key, double* out);
extern int bnet_ElementNode_GetNode(const void* node, const char* key, void** out);
extern int bnet_ElementNode_GetSizeType(const void* node, const char* key, unsigned __int64* out);
extern int bnet_ElementNode_GetUnsignedLongLong(const void* node, const char* key, unsigned __int64* out);
extern int bnet_ElementNode_GetSubStringArray(const void* node, const char* key, void* out);
extern int bnet_ElementNode_GetElementNodeArray_2(const void* node, const char* key, void* out);
extern int GetJsonElementHelper(const void* node, const char* key, const void** out, int elementType);
extern void* bnet_ElementNode_GetChildren(void* node);

extern void impl_FixedString_dtor(void* self);
extern void impl_FixedVector_dtor_2(void* self);
extern void detail_FixedString_format(void* self, const char* format, ...);
extern unsigned __int64 impl_StringUtil_CodePointLength(const char* text);
extern void detail_FixedString_Append_2(void* self, const char* text, unsigned __int64 length);
extern void detail_FixedString_Append_3(void* self, const char* text);
extern void impl_FixedString_op_assign(void* self, const char* text);
extern char bnet_JsonSubString_GetSpecialChar(char escaped);
extern unsigned __int64 impl_StringUtil_UTF16toUTF8(const char* text, unsigned __int64 length, void* out);
extern unsigned __int64 impl_StringUtil_UTF16toUTF8_2(const char* text, unsigned __int64 length, void* out);
extern void detail_FixedString_Append_4(void* self, const char* text, unsigned __int64 length);
extern void detail_FixedString_Append_5(void* self, const char* text, unsigned __int64 length);
extern void detail_FixedString_Append_6(void* self, const char* text, unsigned __int64 length);
extern void bnet_JsonSubString_CopyTo_8(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_4(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_5(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_6(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_2(void* subString, void* out);
extern int bnet_PlatformStringToEnum(const char* platformText);

namespace bnet
{
    enum Platform
    {
        PlatformUnknown = 0
    };

    namespace _impl
    {
        template <class T>
        class StdAllocator;
        template <int CharacterCount, int Flag1, int Flag2, class Allocator = StdAllocator<char> >
        class FixedString;
    }

    namespace VCCS
    {
        struct Price;
    }
}

extern void impl_FixedVector_push_back_2(void* self, const bnet::_impl::FixedString<64, 1, 1>& value);
extern void impl_FixedVector_push_back_3(void* self, const bnet::_impl::FixedString<10, 1, 1>& value);
extern void impl_FixedVector_push_back_4(void* self, const bnet::_impl::FixedString<128, 1, 1>& value);

extern void impl_FixedVector_ctor(void* self);
extern void impl_FixedVector_dtor_3(void* self);
extern unsigned __int64 impl_FixedVector_size(void* self);
extern void* impl_FixedVector_begin(void* self);
extern void* impl_FixedVector_end(void* self);

extern void bnet_MediaConverter_ConvertMedia(void* children, void* mediaImages, void* mediaLinks, void* error, void* message);
extern void bnet_UgcConverter_ConvertReleaseNoteArray(const void* node, void* releaseNotes, void* error, void* message);
extern void VCCS_Converter_ConvertPrice(const void* node, void* price, void* error, void* message);
extern void* bnet_UgcContent_GetMediaImagesInternal(void* content);
extern void* bnet_UgcContent_GetMediaLinksInternal(void* content);
extern void* bnet_UgcContent_GetRefReleaseNotes(void* content);
extern void bnet_UgcContent_SetIsBrief(void* content, bool isBrief);
extern void bnet_UgcContent_SetWeekDownloadCount(void* content, int weekDownloadCount);
extern bool bnet_UgcContent_IsCreationClubContent(const void* content);
extern void impl_FixedVector_push_back_5(void* self, const bnet::VCCS::Price& value);
extern void impl_FixedVector_reserve(void* self, unsigned __int64 count);
extern void* impl_FixedVector_back_3(void* self);
extern void VCCS_Price_dtor(void* self);

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        public:
            typedef T value_type;
            typedef T* pointer;
            typedef const T* const_pointer;
            typedef T& reference;
            typedef const T& const_reference;
            typedef size_t size_type;
            typedef ptrdiff_t difference_type;

            template <class U>
            struct rebind
            {
                typedef StdAllocator<U> other;
            };

            StdAllocator() {}
            StdAllocator(const StdAllocator&) {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type count)
            {
                return static_cast<pointer>(::operator new(count * sizeof(T)));
            }

            void deallocate(pointer ptr, size_type)
            {
                DAT_1465a34c0(ptr);
            }

            void construct(pointer ptr, const T& value)
            {
                ::new ((void*)ptr) T(value);
            }

            void construct(pointer ptr, T&& value)
            {
                ::new ((void*)ptr) T(std::move(value));
            }

            void destroy(pointer ptr)
            {
                ptr->~T();
            }

            size_type max_size() const
            {
                return static_cast<size_type>(-1) / sizeof(T);
            }

            bool operator==(const StdAllocator&) const { return true; }
            bool operator!=(const StdAllocator&) const { return false; }
        };

        namespace _detail
        {
            template <class Character, int CharacterCount, int Flag1, int Flag2, class Allocator>
            class FixedString
            {
            public:
                std::vector<Character, Allocator> m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[CharacterCount];

                void clear()
                {
                    m_length = 0;
                    m_buffer[0] = 0;
                    m_dynamicBuffer.clear();
                }

                FixedString() : m_dynamicBuffer()
                {
                    clear();
                }

                FixedString(const Character* text, unsigned __int64 length) : m_dynamicBuffer()
                {
                    clear();
                    detail_FixedString_Append_6(this, text, length);
                }

                ~FixedString()
                {
                }

                const Character* c_str() const
                {
                    return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_buffer;
                }
            };
        }

        template <int CharacterCount, int Flag1, int Flag2, class Allocator>
        class FixedString : public _detail::FixedString<char, CharacterCount, Flag1, Flag2, Allocator>
        {
        public:
            typedef _detail::FixedString<char, CharacterCount, Flag1, Flag2, Allocator> Base;

            FixedString() : Base()
            {
            }

            FixedString(const char* text, unsigned __int64 length) : Base(text, length)
            {
            }
        };

        template <int CharacterCount, class Allocator>
        class FixedString<CharacterCount, 0, 0, Allocator>
        {
        public:
            char* m_text;
            unsigned __int64 m_length;
            char m_buffer[CharacterCount];

            void clear()
            {
                m_length = 0;
                m_buffer[0] = 0;
            }

            void Append(const char* text)
            {
                detail_FixedString_Append_2(this, text, impl_StringUtil_CodePointLength(text));
            }

            void Assign(const char* text)
            {
                clear();
                Append(text);
            }

            void AssignShort(const char* text)
            {
                clear();
                detail_FixedString_Append_3(this, text);
            }
        };

        // Raw std::vector<char> buffer layout without a member destructor, for out-of-line dtor types.
        struct RawCharVector : std::_Container_base0
        {
            char* _Myfirst;
            char* _Mylast;
            char* _Myend;

            RawCharVector() : _Myfirst(nullptr), _Mylast(nullptr), _Myend(nullptr)
            {
            }

            void clear()
            {
                _Orphan_all();
                _Mylast = _Myfirst;
            }

            unsigned __int64 capacity() const
            {
                return static_cast<unsigned __int64>(_Myend - _Myfirst);
            }
        };

        // Out-of-line destructor specialization for function-scoped FixedString<128> locals.
        class LongStringLocal
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            void clear()
            {
                m_length = 0;
                m_buffer[0] = 0;
                m_dynamicBuffer.clear();
            }

            LongStringLocal() : m_dynamicBuffer()
            {
                clear();
            }

            ~LongStringLocal()
            {
                impl_FixedString_dtor(this);
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        // Out-of-line destructor specialization for authorIdText (with out-of-line _Orphan_all in clear).
        class AuthorLongStringLocal
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            AuthorLongStringLocal() : m_dynamicBuffer()
            {
                m_length = 0;
                m_buffer[0] = 0;
                DAT_142c176f8(&m_dynamicBuffer);
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            ~AuthorLongStringLocal()
            {
                impl_FixedString_dtor(this);
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        // Temporary FixedString<128> whose inlined destructor calls _Orphan_all before deallocating.
        class LongStringWithOrphan
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            ~LongStringWithOrphan()
            {
                if (m_dynamicBuffer._Myfirst != nullptr)
                {
                    DAT_142c176f8(&m_dynamicBuffer);
                    DAT_1465a34c0(m_dynamicBuffer._Myfirst);
                }
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        template <class T, int Capacity, int Flag, class Allocator = StdAllocator<T> >
        class FixedVector
        {
        public:
            std::vector<T, Allocator> m_dynamic;
            unsigned __int64 m_size;
            typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type m_static[Capacity];

            FixedVector() : m_dynamic(), m_size(0)
            {
            }

            ~FixedVector()
            {
            }

            T* static_data()
            {
                return reinterpret_cast<T*>(m_static);
            }

            T* begin()
            {
                return !m_dynamic.empty() ? &m_dynamic[0] : static_data();
            }

            T* end()
            {
                return !m_dynamic.empty() ? &m_dynamic[0] + m_size : static_data() + m_size;
            }

            void clear_raw()
            {
                if (m_dynamic._Myfirst != m_dynamic._Mylast)
                    m_dynamic._Mylast = m_dynamic._Myfirst;
                m_size = 0;
            }

            void grow_raw(unsigned __int64 newCap)
            {
                if (newCap > static_cast<unsigned __int64>(-1) / sizeof(T))
                    std::_Xlength_error("vector<T> too long");
                unsigned __int64 curCap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                if (newCap <= curCap)
                    return;
                unsigned __int64 count = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                T* buf = static_cast<T*>(::operator new(newCap * sizeof(T)));
                for (unsigned __int64 i = 0; i < count; ++i)
                    ::new ((void*)(buf + i)) T(m_dynamic._Myfirst[i]);
                if (m_dynamic._Myfirst != nullptr)
                    DAT_1465a34c0(m_dynamic._Myfirst);
                m_dynamic._Myfirst = buf;
                m_dynamic._Mylast = buf + count;
                m_dynamic._Myend = buf + newCap;
            }

            void reserve_raw(unsigned __int64 count)
            {
                unsigned __int64 cap = (m_dynamic._Myfirst != m_dynamic._Mylast)
                    ? static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst)
                    : static_cast<unsigned __int64>(Capacity);
                if (count > cap)
                    grow_raw(count);
            }

            void push_back_raw(const T& value)
            {
                if (m_dynamic._Myfirst != m_dynamic._Mylast)
                {
                    if (&value < m_dynamic._Mylast && m_dynamic._Myfirst <= &value)
                    {
                        __int64 idx = &value - m_dynamic._Myfirst;
                        if (m_dynamic._Mylast == m_dynamic._Myend)
                        {
                            unsigned __int64 cap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                            grow_raw(cap + (cap >> 1) + 1);
                        }
                        ::new ((void*)m_dynamic._Mylast) T(m_dynamic._Myfirst[idx]);
                    }
                    else
                    {
                        if (m_dynamic._Mylast == m_dynamic._Myend)
                        {
                            unsigned __int64 cap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                            grow_raw(cap + (cap >> 1) + 1);
                        }
                        ::new ((void*)m_dynamic._Mylast) T(value);
                    }
                    ++m_dynamic._Mylast;
                    m_size = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > static_cast<unsigned __int64>(Capacity))
                    {
                        grow_raw(required);
                        for (unsigned __int64 i = 0; i < m_size; ++i)
                        {
                            ::new ((void*)m_dynamic._Mylast) T(static_data()[i]);
                            ++m_dynamic._Mylast;
                        }
                        ::new ((void*)m_dynamic._Mylast) T(value);
                        ++m_dynamic._Mylast;
                        m_size = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                    }
                    else
                    {
                        ::new ((void*)(static_data() + m_size)) T(value);
                        ++m_size;
                    }
                }
            }
        };

        // Platform FixedVector<Platform, 10, 1> using external vector growth helpers.
        class PlatformFixedVector
        {
        public:
            Platform* m_first;
            Platform* m_last;
            Platform* m_end;
            unsigned __int64 m_size;
            Platform m_static[10];

            void impl_FixedVector_CopyStaticToDynamic(unsigned __int64 required);
            void std_vector_Reserve(unsigned __int64 count);

            void std_vector_push_back(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 idx = &value - m_first;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, m_first[idx]);
                }
                else
                {
                    Platform copied = value;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, copied);
                }
                ++m_last;
            }

            void std_vector_push_back_2(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 idx = &value - m_first;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, m_first[idx]);
                }
                else
                {
                    Platform copied = value;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, copied);
                }
                ++m_last;
            }

            bool empty_dynamic() const
            {
                return m_first == m_last;
            }

            unsigned __int64 dynamic_size() const
            {
                return static_cast<unsigned __int64>(m_last - m_first);
            }

            bool inside(const Platform* ptr) const
            {
                return ptr < m_last && m_first <= ptr;
            }

            static void construct_at(Platform* ptr, const Platform& value)
            {
                ::new ((void*)ptr) Platform(value);
            }

            void push_back_dynamic(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 index = &value - m_first;
                    if (m_last == m_end)
                        std_vector_Reserve(1);
                    construct_at(m_last, m_first[index]);
                }
                else
                {
                    if (m_last == m_end)
                        std_vector_Reserve(1);
                    construct_at(m_last, value);
                }
                ++m_last;
                m_size = dynamic_size();
            }

            void push_back(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        impl_FixedVector_CopyStaticToDynamic(required);
                        std_vector_push_back(value);
                        m_size = dynamic_size();
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }

            void push_back_public(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        impl_FixedVector_CopyStaticToDynamic(required);
                        push_back_dynamic(value);
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }

            void push_back_private(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        impl_FixedVector_CopyStaticToDynamic(required);
                        std_vector_push_back_2(value);
                        m_size = dynamic_size();
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }
        };

        typedef FixedString<10, 1, 1> ContentIdString;
        typedef FixedString<16, 1, 1> PlatformNameString;
        typedef FixedString<40, 1, 1> AuthorIdString;
        typedef FixedString<50, 1, 1> LanguageString;
        typedef FixedString<64, 1, 1> CategoryString;
        typedef FixedString<128, 1, 1> LongString;
        typedef FixedString<512, 0, 0> ErrorMessageString;
    }

    struct JsonSubString
    {
        char* m_str;
        unsigned __int64 m_length;

        JsonSubString() : m_str(nullptr), m_length(0)
        {
        }

        void Set(const char* text, unsigned __int64 length)
        {
            m_str = const_cast<char*>(text);
            m_length = length;
        }

        _impl::CategoryString bnet_JsonSubString_str() const;
        _impl::ContentIdString bnet_JsonSubString_str_2() const;
        _impl::LongString bnet_JsonSubString_str_3() const
        {
            _impl::LongString out;
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += impl_StringUtil_UTF16toUTF8(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = bnet_JsonSubString_GetSpecialChar(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                detail_FixedString_Append_6(&out, &decoded, 1);
            }
            return out;
        }
        _impl::LongStringWithOrphan bnet_JsonSubString_str_3();
        _impl::LongString bnet_JsonSubString_str_4() const
        {
            _impl::LongString out;
            const char* text = m_str;
            unsigned __int64 len = m_length;
            for (unsigned __int64 i = 0; i < len; ++i)
            {
                char c = text[i];
                detail_FixedString_Append_6(&out, &c, 1);
            }
            return out;
        }

        void CopyToContentId(_impl::ContentIdString& out) const
        {
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += impl_StringUtil_UTF16toUTF8(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = bnet_JsonSubString_GetSpecialChar(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                detail_FixedString_Append_4(&out, &decoded, 1);
            }
        }

        void CopyToLanguage(_impl::LanguageString& out) const
        {
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += impl_StringUtil_UTF16toUTF8_2(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = bnet_JsonSubString_GetSpecialChar(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                detail_FixedString_Append_5(&out, &decoded, 1);
            }
        }
    };

    class ElementNode
    {
    public:
        unsigned __int64 m_type;
        JsonSubString m_name;
        unsigned __int64 m_value;
        unsigned __int64 m_flags;
        unsigned __int64 m_subType;
        unsigned __int64 m_childCount;
        ElementNode* m_children;
        unsigned __int64 m_reserved;

        int bnet_ElementNode_GetElementNodeArray_3(const char* key, _impl::FixedVector<const ElementNode*, 16, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
                out.push_back_raw(child);
            return err;
        }

        int bnet_ElementNode_GetSubStringArray_2(const char* key, _impl::FixedVector<JsonSubString, 16, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
            {
                if (child->m_type != 1)
                {
                    out.clear_raw();
                    return 2;
                }
                JsonSubString s;
                s.m_str = child->m_name.m_str;
                s.m_length = child->m_name.m_length;
                out.push_back_raw(s);
            }
            return err;
        }

        int bnet_ElementNode_GetSubStringArray_3(const char* key, _impl::FixedVector<JsonSubString, 10, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
            {
                if (child->m_type != 1)
                {
                    out.clear_raw();
                    return 2;
                }
                JsonSubString s;
                s.m_str = child->m_name.m_str;
                s.m_length = child->m_name.m_length;
                out.push_back_raw(s);
            }
            return err;
        }
    };

    namespace _impl
    {
        // Out-of-line destructor wrapper for the function-scoped category vector.
        class CategoryVectorLocal
        {
        public:
            JsonSubString* m_first;
            JsonSubString* m_last;
            JsonSubString* m_end;
            unsigned __int64 m_size;
            std::aligned_storage<sizeof(JsonSubString), std::alignment_of<JsonSubString>::value>::type m_static[40];

            CategoryVectorLocal() : m_first(nullptr), m_last(nullptr), m_end(nullptr), m_size(0)
            {
            }

            ~CategoryVectorLocal()
            {
                impl_FixedVector_dtor_2(this);
            }

            JsonSubString* static_data()
            {
                return reinterpret_cast<JsonSubString*>(m_static);
            }

            JsonSubString* begin()
            {
                return m_first != m_last ? m_first : static_data();
            }

            JsonSubString* end()
            {
                return m_first != m_last ? m_first + m_size : static_data() + m_size;
            }
        };

        // Out-of-line ctor/dtor/accessors wrapper for the 32-element price node vector.
        class PriceNodeVectorLocal
        {
        public:
            ElementNode** m_first;
            ElementNode** m_last;
            ElementNode** m_end;
            unsigned __int64 m_size;
            ElementNode* m_static[32];

            PriceNodeVectorLocal()
            {
                impl_FixedVector_ctor(this);
            }

            ~PriceNodeVectorLocal()
            {
                impl_FixedVector_dtor_3(this);
            }

            unsigned __int64 size()
            {
                return impl_FixedVector_size(this);
            }

            ElementNode** begin()
            {
                return static_cast<ElementNode**>(impl_FixedVector_begin(this));
            }

            ElementNode** end()
            {
                return static_cast<ElementNode**>(impl_FixedVector_end(this));
            }
        };
    }

    struct MediaImageFile
    {
        unsigned char m_storage[376];
    };

    struct MediaImage
    {
        _impl::FixedString<70, 1, 1> m_name;
        _impl::FixedVector<MediaImageFile, 3, 1> m_files;
    };

    struct MediaLink
    {
        _impl::FixedString<70, 1, 1> m_name;
        int m_linkType;
        _impl::FixedString<300, 1, 1> m_url;
    };

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1> m_id;
        int m_version;
        _impl::FixedString<32, 1, 1> m_versionName;
        _impl::FixedString<512, 1, 0> m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1> m_published;
        _impl::FixedString<33, 1, 1> m_updated;
    };

    namespace VCCS
    {
        struct Price
        {
            unsigned char m_storage[0x710];

            ~Price()
            {
                VCCS_Price_dtor(this);
            }
        };
    }

    class UgcContent
    {
    public:
        _impl::FixedString<10, 1, 1> m_contentId;                                 // +0x0000
        _impl::FixedString<128, 1, 1> m_name;                                     // +0x0030
        _impl::FixedString<512, 1, 0> m_description;                              // +0x00D0
        _impl::FixedString<128, 1, 1> m_product;                                  // +0x02F0
        _impl::FixedString<33, 1, 1> m_published;                                 // +0x0390
        _impl::FixedString<33, 1, 1> m_updated;                                   // +0x03D8
        _impl::FixedVector<_impl::CategoryString, 40, 1> m_categories;            // +0x0420
        _impl::FixedVector<_impl::ContentIdString, 16, 1> m_requiredMods;         // +0x1340
        _impl::FixedVector<_impl::LongString, 16, 1> m_requiredDlc;               // +0x1660
        _impl::FixedString<50, 1, 1> m_language;                                  // +0x2080
        _impl::PlatformFixedVector m_platforms;                                   // +0x20D8
        int m_entitlementId;                                                      // +0x2120
        _impl::FixedString<40, 1, 1> m_authorId;                                  // +0x2128
        _impl::FixedString<64, 1, 1> m_username;                                  // +0x2170
        int m_projectId;                                                          // +0x21D0
        int m_branchId;                                                           // +0x21D4
        int m_version;                                                            // +0x21D8
        unsigned __int64 m_fileSize;                                              // +0x21E0
        _impl::FixedString<256, 1, 1> m_urlPreview;                               // +0x21E8
        unsigned __int64 m_previewSize;                                           // +0x2308
        int m_viewCount;                                                          // +0x2310
        int m_followerCount;                                                      // +0x2314
        int m_likeCount;                                                          // +0x2318
        float m_rating;                                                           // +0x231C
        int m_ratingCount;                                                        // +0x2320
        bool m_isPublished;                                                       // +0x2324
        bool m_isSubscribed;                                                      // +0x2325
        bool m_isPublic;                                                          // +0x2326
        bool m_canBeMarkedPublic;                                                 // +0x2327
        _impl::FixedString<33, 1, 1> m_canBeMarkedPublicDate;                     // +0x2328
        bool m_isWip;                                                             // +0x2370
        int m_downloadCount;                                                      // +0x2374
        int m_weekDownloadCount;                                                  // +0x2378
        bool m_isBrief;                                                           // +0x237C
        _impl::FixedVector<MediaImage, 10, 1> m_mediaImages;                      // +0x2380
        _impl::FixedVector<MediaLink, 10, 1> m_mediaLinks;                        // +0x55E0
        _impl::FixedVector<UgcReleaseNote, 10, 1> m_releaseNotes;                 // +0x69E0
        _impl::PlatformFixedVector m_publicPlatforms;                             // +0x86A0
        _impl::PlatformFixedVector m_privatePlatforms;                            // +0x86E8
        bool m_cc_isCreationClubContent;                                          // +0x8730
        int m_cc_catalogItemId;                                                   // +0x8734
        _impl::FixedVector<VCCS::Price, 8, 1> m_priceList;                        // +0x8738
        bool m_isBundle;                                                          // +0xBFD8

        // Q14: the platform is taken by value; this reproduces the shared frame slot of the platform loop
        void AddPlatform(Platform p) { m_platforms.push_back(p); }
        void AddPublicPlatform(const Platform& p) { m_publicPlatforms.push_back_public(p); }
        void AddPrivatePlatform(const Platform& p) { m_privatePlatforms.push_back_private(p); }
        _impl::FixedString<10, 1, 1>& GetContentId() { return m_contentId; }
        _impl::FixedString<128, 1, 1>& GetName() { return m_name; }
        _impl::FixedString<512, 1, 0>& GetDescription() { return m_description; }
        _impl::FixedString<128, 1, 1>& GetProduct() { return m_product; }
        _impl::FixedString<33, 1, 1>& GetPublished() { return m_published; }
        _impl::FixedString<33, 1, 1>& GetUpdated() { return m_updated; }
        _impl::FixedVector<_impl::CategoryString, 40, 1>& GetCategories() { return m_categories; }
        _impl::FixedVector<_impl::ContentIdString, 16, 1>& GetRequiredMods() { return m_requiredMods; }
        _impl::FixedVector<_impl::LongString, 16, 1>& GetRequiredDlc() { return m_requiredDlc; }
        _impl::FixedString<50, 1, 1>& GetLanguage() { return m_language; }
        void SetEntitlementId(int v) { m_entitlementId = v; }
        _impl::FixedString<40, 1, 1>& GetAuthorId() { return m_authorId; }
        _impl::FixedString<64, 1, 1>& GetUsername() { return m_username; }
        void SetProjectId(int v) { m_projectId = v; }
        void SetBranchId(int v) { m_branchId = v; }
        void SetVersion(int v) { m_version = v; }
        void SetFileSize(unsigned __int64 v) { m_fileSize = v; }
        _impl::FixedString<256, 1, 1>& GetUrlPreview() { return m_urlPreview; }
        void SetPreviewSize(unsigned __int64 v) { m_previewSize = v; }
        void SetViewCount(int v) { m_viewCount = v; }
        void SetFollowerCount(int v) { m_followerCount = v; }
        void SetLikeCount(int v) { m_likeCount = v; }
        void SetRating(float v) { m_rating = v; }
        void SetRatingCount(int v) { m_ratingCount = v; }
        void SetIsPublished(bool v) { m_isPublished = v; }
        void SetIsSubscribed(bool v) { m_isSubscribed = v; }
        void SetIsPublic(bool v) { m_isPublic = v; }
        _impl::FixedString<33, 1, 1>& GetCanBeMarkedPublicDate() { return m_canBeMarkedPublicDate; }
        void SetDownloadCount(int v) { m_downloadCount = v; }
    };

    // 64-bit error enum (the decorated name of the target takes BNetError as an enum); enumerator names are stand-ins
    enum BNetError : unsigned __int64
    {
        BNetError_None = 0,
        BNetError_InvalidData = 0x2000000000005
    };

    struct UgcConverter
    {
        // src: PDB 1.10.155 0x1426ad610
        static void ConvertContent(const ElementNode* node, bool allowMissing, UgcContent& content, BNetError& error,
                                   _impl::ErrorMessageString& message);
    };
}

extern bnet::VCCS::Price VCCS_Price_ctor_2();

using bnet::_impl::AuthorLongStringLocal;
using bnet::_impl::CategoryVectorLocal;
using bnet::_impl::ErrorMessageString;
using bnet::_impl::FixedString;
using bnet::_impl::FixedVector;
using bnet::_impl::LongStringLocal;
using bnet::_impl::PlatformNameString;
using bnet::_impl::PriceNodeVectorLocal;
using bnet::ElementNode;
using bnet::JsonSubString;
using bnet::Platform;
using bnet::UgcContent;

// Q14: the platform state lookup and its missing-state message sit in a small helper; this keeps the two platform error tails separate
inline bool ReadPlatformState(const ElementNode* platformNode, int& state, ErrorMessageString& message)
{
    if (bnet_ElementNode_GetInteger(platformNode, DAT_142e7ea14, &state) != 0)
    {
        message.Assign(DAT_14306ddb0);
        return false;
    }
    return true;
}

// Q14: the missing-field option is carried in a small local object with a constructor; this reproduces the frame and the saved-register layout
struct ConvertOptions
{
    bool allowMissing;

    explicit ConvertOptions(bool allow) : allowMissing(allow)
    {
    }
};
// src: PDB 1.10.155 0x1426ad610
void bnet::UgcConverter::ConvertContent(const ElementNode* node, bool allowMissing, UgcContent& content,
                                        BNetError& error, ErrorMessageString& message)
{
    const ConvertOptions options(allowMissing);
    error = BNetError_InvalidData;

    LongStringLocal contentIdText;

    JsonSubString contentIdValue;

    if (bnet_ElementNode_GetString(node, DAT_143052db8, &contentIdValue) != 0)
    {
        int contentIdNumber = 0;
        if (bnet_ElementNode_GetInteger(node, DAT_143052db8, &contentIdNumber) != 0)
        {
            message.Assign(DAT_14306d818);
            return;
        }
        detail_FixedString_format(&contentIdText, DAT_14306d84c, contentIdNumber);
        contentIdValue.m_str = const_cast<char*>(contentIdText.c_str());
        contentIdValue.m_length = contentIdText.m_length;
    }

    contentIdValue.CopyToContentId(content.GetContentId());

    JsonSubString nameValue;
    if (bnet_ElementNode_GetString(node, DAT_142d1edac, &nameValue) != 0)
    {
        message.Assign(DAT_14306d858);
        return;
    }
    bnet_JsonSubString_CopyTo_8(&nameValue, &content.GetName());

    JsonSubString descriptionValue;
    if (bnet_ElementNode_GetString(node, DAT_142d1bce0, &descriptionValue) != 0 && !options.allowMissing)
    {
        message.Assign(DAT_14306d888);
        return;
    }
    bnet_JsonSubString_CopyTo_4(&descriptionValue, &content.GetDescription());

    JsonSubString productValue;
    if (bnet_ElementNode_GetString(node, DAT_143054e28, &productValue) != 0 && !options.allowMissing)
    {
        message.Assign(DAT_14306d8c0);
        return;
    }
    bnet_JsonSubString_CopyTo_8(&productValue, &content.GetProduct());

    JsonSubString publishedValue;
    bnet_ElementNode_GetString(node, DAT_14306d8f0, &publishedValue);
    bnet_JsonSubString_CopyTo_5(&publishedValue, &content.GetPublished());

    JsonSubString updatedValue;
    if (bnet_ElementNode_GetString(node, DAT_14306d900, &updatedValue) != 0)
    {
        message.Assign(DAT_14306d908);
        return;
    }
    bnet_JsonSubString_CopyTo_5(&updatedValue, &content.GetUpdated());

    CategoryVectorLocal categoryValues;
    if (bnet_ElementNode_GetSubStringArray(node, DAT_1430543b0, &categoryValues) == 0)
    {
        JsonSubString* category = categoryValues.begin();
        JsonSubString* categoryEnd = categoryValues.end();
        for (; category != categoryEnd; ++category)
        {
            impl_FixedVector_push_back_2(&content.GetCategories(), category->bnet_JsonSubString_str());
        }
    }

    {
        FixedVector<const ElementNode*, 16, 1> requiredModNodes;
        if (node->bnet_ElementNode_GetElementNodeArray_3(DAT_143054420, requiredModNodes) == 0)
        {
            const ElementNode** requiredMod = requiredModNodes.begin();
            const ElementNode** requiredModEnd = requiredModNodes.end();
            for (; requiredMod != requiredModEnd; ++requiredMod)
            {
                JsonSubString requiredModId;
                if (bnet_ElementNode_GetString(*requiredMod, DAT_143052db8, &requiredModId) != 0)
                {
                    message.Assign(DAT_14306d940);
                    return;
                }
                impl_FixedVector_push_back_3(&content.GetRequiredMods(), requiredModId.bnet_JsonSubString_str_2());
            }
        }
    }

    {
        FixedVector<JsonSubString, 16, 1> dlcValues;
        if (node->bnet_ElementNode_GetSubStringArray_2(DAT_143054430, dlcValues) == 0)
        {
            const JsonSubString* dlc = dlcValues.begin();
            const JsonSubString* dlcEnd = dlcValues.end();
            for (; dlc != dlcEnd; ++dlc)
            {
                impl_FixedVector_push_back_4(&content.GetRequiredDlc(), dlc->bnet_JsonSubString_str_3());
            }
        }
    }

    JsonSubString languageValue;
    if (bnet_ElementNode_GetString(node, DAT_142d13070, &languageValue) == 0)
    {
        languageValue.CopyToLanguage(content.GetLanguage());
    }

    {
        FixedVector<JsonSubString, 10, 1> platformValues;
        if (node->bnet_ElementNode_GetSubStringArray_3(DAT_1430567e8, platformValues) == 0)
        {
            JsonSubString* platform = platformValues.begin();
            JsonSubString* platformEnd = platformValues.end();
            for (; platform != platformEnd; ++platform)
            {
                content.AddPlatform(static_cast<Platform>(bnet_PlatformStringToEnum(platform->bnet_JsonSubString_str_4().c_str())));
            }
        }
    }

    {
        ElementNode* platformData;
        if (bnet_ElementNode_GetNode(node, DAT_14306d988, reinterpret_cast<void**>(&platformData)) == 0)
        {
            ElementNode* platformNode = platformData->m_children;
            ElementNode* platformNodeEnd = platformNode + platformData->m_childCount;
            for (; platformNode != platformNodeEnd; ++platformNode)
            {
                const Platform platform = static_cast<Platform>(bnet_PlatformStringToEnum(
                    PlatformNameString(platformNode->m_name.m_str, platformNode->m_name.m_length).c_str()));

                int platformState;
                if (!ReadPlatformState(platformNode, platformState, message))
                    return;
                switch (platformState)
                {
                case 0:
                    content.AddPrivatePlatform(platform);
                    break;
                case 1:
                    content.AddPublicPlatform(platform);
                    break;
                default:
                    message.Assign(DAT_14306ddf8);
                    return;
                }
            }
        }
    }

    int entitlementId = -1;
    if (bnet_ElementNode_GetInteger(node, DAT_143054468, &entitlementId) != 0 && !options.allowMissing)
    {
        message.Assign(DAT_14306d998);
        return;
    }
    content.SetEntitlementId(entitlementId);

    AuthorLongStringLocal authorIdText;

    JsonSubString authorIdValue;
    if (bnet_ElementNode_GetString(node, DAT_14306d9d0, &authorIdValue) != 0 && !options.allowMissing)
    {
        int authorIdNumber = 0;
        if (bnet_ElementNode_GetInteger(node, DAT_14306d9d0, &authorIdNumber) != 0)
        {
            message.AssignShort(DAT_14306d9e0);
            return;
        }
        detail_FixedString_format(&authorIdText, DAT_14306d84c, authorIdNumber);
        authorIdValue.Set(authorIdText.c_str(), authorIdText.m_length);
    }
    bnet_JsonSubString_CopyTo(&authorIdValue, &content.GetAuthorId());

    JsonSubString usernameValue;
    if (bnet_ElementNode_GetString(node, DAT_14305cd08, &usernameValue) != 0)
    {
        message.Assign(DAT_14306da18);
        return;
    }
    bnet_JsonSubString_CopyTo_2(&usernameValue, &content.GetUsername());

    int projectId = -1;
    int branchId = -1;
    if (bnet_ElementNode_GetInteger(node, DAT_14306da48, &branchId) != 0)
    {
        branchId = -1;
    }
    else if (bnet_ElementNode_GetInteger(node, DAT_14306da58, &projectId) != 0)
    {
        projectId = 20;
    }
    content.SetProjectId(projectId);
    content.SetBranchId(branchId);

    int version = -1;
    if (bnet_ElementNode_GetInteger(node, DAT_142d13068, &version) != 0)
    {
        message.AssignShort(DAT_14306da68);
        return;
    }
    content.SetVersion(version);

    unsigned __int64 fileSize = 0;
    if (bnet_ElementNode_GetUnsignedLongLong(node, DAT_14306da98, &fileSize) != 0)
    {
        fileSize = 0;
        JsonSubString fileSizeValue;
        if (bnet_ElementNode_GetString(node, DAT_14306da98, &fileSizeValue) == 0)
        {
            int fileSizeNumber = atoi(fileSizeValue.bnet_JsonSubString_str_3().c_str());
            fileSize = static_cast<unsigned __int64>(std::max(0, fileSizeNumber));
        }
    }
    content.SetFileSize(fileSize);

    JsonSubString previewValue;
    if (bnet_ElementNode_GetString(node, DAT_14306daa8, &previewValue) != 0)
    {
        previewValue.m_str = nullptr;
        previewValue.m_length = 0;
    }
    bnet_JsonSubString_CopyTo_6(&previewValue, &content.GetUrlPreview());

    unsigned __int64 previewSize = 0;
    if (bnet_ElementNode_GetSizeType(node, DAT_14306dac0, &previewSize) != 0)
    {
        previewSize = 0;
        if (previewValue.m_length != 0)
        {
            message.AssignShort(DAT_14306dad8);
            return;
        }
    }
    content.SetPreviewSize(previewSize);

    int viewCount = 0;
    if (bnet_ElementNode_GetInteger(node, DAT_14306db18, &viewCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306db28);
        return;
    }
    content.SetViewCount(viewCount);

    int followerCount = 0;
    if (bnet_ElementNode_GetInteger(node, DAT_14306db60, &followerCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306db70);
        return;
    }
    content.SetFollowerCount(followerCount);

    int likeCount = 0;
    if (bnet_ElementNode_GetInteger(node, DAT_14306dba8, &likeCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306dbb8);
        return;
    }
    content.SetLikeCount(likeCount);

    double rating = 0.0;
    bnet_ElementNode_GetDouble(node, DAT_142d20894, &rating);
    content.SetRating(static_cast<float>(rating));

    int ratingCount = 0;
    bnet_ElementNode_GetInteger(node, DAT_14306dbf0, &ratingCount);
    content.SetRatingCount(ratingCount);

    bool isPublished = true;
    bnet_ElementNode_GetBool(node, DAT_143054638, &isPublished);
    content.SetIsPublished(isPublished);

    bool isSubscribed = true;
    if (bnet_ElementNode_GetBool(node, DAT_14306dc00, &isSubscribed) != 0)
    {
        message.AssignShort(DAT_14306dc10);
        return;
    }
    content.SetIsSubscribed(isSubscribed);

    bool isPublic = true;
    bnet_ElementNode_GetBool(node, DAT_143054628, &isPublic);
    content.SetIsPublic(isPublic);

    if (bnet_ElementNode_GetBool(node, DAT_14306dc48, &content.m_canBeMarkedPublic) != 0)
        content.m_canBeMarkedPublic = true;

    {
        JsonSubString publicDateValue;
        bnet_ElementNode_GetString(node, DAT_14306dc60, &publicDateValue);
        bnet_JsonSubString_CopyTo_5(&publicDateValue, &content.GetCanBeMarkedPublicDate());
    }

    if (bnet_ElementNode_GetBool(node, DAT_143054440, &content.m_isWip) != 0)
        content.m_isWip = false;

    int downloadCount = 0;
    if (bnet_ElementNode_GetInteger(node, DAT_14306dc78, &downloadCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306dc90);
        return;
    }
    content.SetDownloadCount(downloadCount);

    int weekDownloadCount = 0;
    if (bnet_ElementNode_GetInteger(node, DAT_14306dcd0, &weekDownloadCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306dce8);
        return;
    }
    bnet_UgcContent_SetWeekDownloadCount(&content, weekDownloadCount);
    bnet_UgcContent_SetIsBrief(&content, options.allowMissing);

    ElementNode* mediaNode = nullptr;
    if (bnet_ElementNode_GetNode(node, DAT_14306dd24, reinterpret_cast<void**>(&mediaNode)) == 0)
    {
        void* mediaLinks = bnet_UgcContent_GetMediaLinksInternal(&content);
        void* mediaImages = bnet_UgcContent_GetMediaImagesInternal(&content);
        bnet_MediaConverter_ConvertMedia(bnet_ElementNode_GetChildren(mediaNode), mediaImages, mediaLinks, &error, &message);
        if (error != BNetError_None)
            return;
    }

    bnet_UgcConverter_ConvertReleaseNoteArray(node, bnet_UgcContent_GetRefReleaseNotes(&content), &error, &message);
    if (error != BNetError_None)
        return;

    if (bnet_ElementNode_GetBool(node, DAT_143054444, &content.m_cc_isCreationClubContent) != 0)
        content.m_cc_isCreationClubContent = false;

    if (bnet_UgcContent_IsCreationClubContent(&content))
    {
        if (bnet_ElementNode_GetInteger(node, DAT_143069110, &content.m_cc_catalogItemId) != 0)
        {
            impl_FixedString_op_assign(&message, DAT_14306dd30);
            return;
        }

        PriceNodeVectorLocal priceNodes;
        if (bnet_ElementNode_GetElementNodeArray_2(node, DAT_14306dd68, &priceNodes) != 0)
        {
            ElementNode* priceNode = nullptr;
            if (bnet_ElementNode_GetNode(node, DAT_142d1f800, reinterpret_cast<void**>(&priceNode)) == 0)
            {
                impl_FixedVector_push_back_5(&content.m_priceList, VCCS_Price_ctor_2());
                VCCS_Converter_ConvertPrice(priceNode, impl_FixedVector_back_3(&content.m_priceList), &error, &message);
                if (error != BNetError_None)
                    return;
            }
            else
            {
                error = BNetError_InvalidData;
                impl_FixedString_op_assign(&message, DAT_14306dd70);
                return;
            }
        }
        else
        {
            impl_FixedVector_reserve(&content.m_priceList, priceNodes.size());
            ElementNode** priceNodeIt = priceNodes.begin();
            ElementNode** priceNodeEnd = priceNodes.end();
            for (; priceNodeIt != priceNodeEnd; ++priceNodeIt)
            {
                ElementNode* priceNode = *priceNodeIt;
                impl_FixedVector_push_back_5(&content.m_priceList, VCCS_Price_ctor_2());
                VCCS_Converter_ConvertPrice(priceNode, impl_FixedVector_back_3(&content.m_priceList), &error, &message);
                if (error != BNetError_None)
                    return;
            }
        }
    }

    if (bnet_ElementNode_GetBool(node, DAT_143054460, &content.m_isBundle) != 0)
        content.m_isBundle = false;

    error = BNetError_None;
}
}   // namespace f4m_1426ad610

// @f4 0x1426aebc0
// ?ConvertCreationClubAuthorData@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAVCreationClubAuthorData@Ugc@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426aebd0 {
// src: reasoned from the heap buffer destructor.
// The bnet heap's deallocator, called with the block to release.
extern void (*DAT_1465a34c0)(void* apBlock);
// Returns the length of a null-terminated message.
__declspec(noalias) size_t impl_StringUtil_CodePointLength(const char* apText);

namespace bnet
{

// src: reasoned from the JSON field lookups.
class ElementNode;
enum Country
{
    kCountryUnknown = 0xed
};

// src: reasoned from the status values returned to the caller.
enum BNetError : __int64
{
    kError_None = 0,
    kError_AuthorFieldMissing = 0x2000000000005LL,
    kError_AuthorCountryInvalid = 0x2000000000006LL
};

namespace _impl
{

// src: reasoned from the fixed string layout and heap cleanup.
template<class T>
class StdAllocator
{
public:
    typedef T value_type;

    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }

    template<class U> struct rebind { typedef StdAllocator<U> other; };
};

namespace _detail
{

// A string of Capacity characters: an in-place buffer, an optional heap overflow buffer and the length.
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator>
class FixedString;

// The short form, with a heap overflow buffer.
template<unsigned Capacity, class Allocator>
class FixedString<char, Capacity, true, true, Allocator>
{
public:
    const char* data() const
    {
        if (m_dynamicBuffer.capacity() == 0)
            return m_buffer;
        return m_dynamicBuffer.data();
    }

    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};

// The long form, with the in-place buffer only.
template<class Allocator>
class FixedString<char, 512, false, false, Allocator>
{
public:
    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
    }
    void detail_FixedString_Append_2(const char* apText, unsigned __int64 auiLength);
    void Append(const char* apText) { detail_FixedString_Append_2(apText, impl_StringUtil_CodePointLength(apText)); }
    void Append(const char* text, size_t length) { detail_FixedString_Append_2(text, length); }
    void detail_FixedString_format_2(const char* apFormat, ...);

    Allocator m_allocator;
    unsigned __int64 m_length;
    char m_buffer[512];
};

} // namespace _detail
} // namespace _impl

typedef _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > FixedString64;
typedef _impl::_detail::FixedString<char, 128, true, true, _impl::StdAllocator<char> > FixedString128;
typedef _impl::_detail::FixedString<char, 512, false, false, _impl::StdAllocator<char> > FixedString512;

// src: reasoned from the character pointer and length.
struct StringRef
{
    StringRef() : mpText(0), muiLength(0) {}
    FixedString128 bnet_JsonSubString_str_4() const;

    const char* mpText;
    unsigned __int64 muiLength;
};

// The author record of a Creation Club item.
// src: PDB 1.10.155
struct CreationClubAuthorData
{
    FixedString64 m_firstName;
    FixedString64 m_lastName;
    FixedString64 m_username;
    Country m_country;
};

// src: PDB 1.10.155
class UgcConverter
{
public:
    static void ConvertCreationClubAuthorData(const ElementNode* apAuthorNode, CreationClubAuthorData& arAuthor,
                                              BNetError& arError, FixedString512& arErrorText);
};

} // namespace bnet

// The converter's callees.
int bnet_ElementNode_GetString(const bnet::ElementNode* apNode, const char* apName, bnet::StringRef& arValue);
void bnet_JsonSubString_CopyTo_2(bnet::StringRef& arValue, bnet::FixedString64& arText);
bnet::Country bnet_CountryStringToEnum(const char* apText);

// Reads the author block of a Creation Club item: the first and last names, the user name and the
// country, and reports the first field that is missing or invalid.
// src: PDB 1.10.155
void bnet::UgcConverter::ConvertCreationClubAuthorData(const bnet::ElementNode* apAuthorNode,
    bnet::CreationClubAuthorData& arAuthor, bnet::BNetError& arError, bnet::FixedString512& arErrorText)
{
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "first_name", kValue) == 0)
            bnet_JsonSubString_CopyTo_2(kValue, arAuthor.m_firstName);
    }
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "last_name", kValue) == 0)
            bnet_JsonSubString_CopyTo_2(kValue, arAuthor.m_lastName);
    }
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "username", kValue) != 0)
        {
            arErrorText.Clear();
            const size_t length = impl_StringUtil_CodePointLength("Content converter: \"username\" not found in Json (author)");
            arErrorText.Append("Content converter: \"username\" not found in Json (author)", length);
            arError = bnet::kError_AuthorFieldMissing;
            return;
        }
        bnet_JsonSubString_CopyTo_2(kValue, arAuthor.m_username);
    }
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "country", kValue) != 0)
        {
            arErrorText.Clear();
            const size_t length = impl_StringUtil_CodePointLength("Content converter: \"country\" not found in Json (author)");
            arErrorText.Append("Content converter: \"country\" not found in Json (author)", length);
            arError = bnet::kError_AuthorFieldMissing;
            return;
        }
        arAuthor.m_country = bnet_CountryStringToEnum(kValue.bnet_JsonSubString_str_4().data());
        if (arAuthor.m_country == bnet::kCountryUnknown)
        {
            arErrorText.detail_FixedString_format_2("Content converter: \"country\":\"%.*s\"  not a valid country (author)",
                               (int)kValue.muiLength, kValue.mpText);
            arError = bnet::kError_AuthorCountryInvalid;
            return;
        }
    }
    arError = bnet::kError_None;
}
}   // namespace f4m_1426aebd0

// @f4 0x1426aed90
// ?ConvertNotification@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAVUgcNotification@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426aeda0 {
// src: reasoned names from the notification fields and nearby element and string types
struct ElementNode;

struct BasicSubString
{
    const char* data;
    size_t length;
};

extern void (*DAT_1465a34c0)(void*);

template <size_t InlineCapacity>
struct FixedString
{
    char* allocation;
    size_t capacity;
    const char* end;
    size_t length;
    char inlineText[InlineCapacity];

    FixedString() : allocation(0), end(0), length(0)
    {
        inlineText[0] = '\0';
        capacity = 0;
    }

    ~FixedString()
    {
        if (allocation)
            DAT_1465a34c0(allocation);
    }

    const char* Data() const
    {
        return end - allocation != 0 ? allocation : inlineText;
    }
};

struct UgcNotification
{
    FixedString<16> action;
    FixedString<24> text;
    FixedString<256> url;
    FixedString<40> published;
    FixedString<128> contentId;
};

struct NotificationParseError
{
    size_t messageCapacity;
    size_t messageLength;
    char message[1];
};

extern const char DAT_14306e060[];
extern const char DAT_14306e0a0[];
extern const char DAT_14306e0e0[];
extern const char DAT_14306e120[];

int bnet_ElementNode_GetString(ElementNode* parser, const char* key, BasicSubString* value);
int bnet_ElementNode_GetInteger(ElementNode* parser, const char* key, int* value);
void bnet_JsonSubString_CopyTo_9(const BasicSubString* value, FixedString<16>* action);
void bnet_JsonSubString_CopyTo_10(const BasicSubString* value, FixedString<24>* text);
void bnet_JsonSubString_CopyTo_6(const BasicSubString* value, FixedString<256>* url);
void bnet_JsonSubString_CopyTo_5(const BasicSubString* value, FixedString<40>* published);
void bnet_JsonSubString_CopyTo_7(const BasicSubString* value, FixedString<128>* contentId);
void detail_FixedString_format(FixedString<128>* buffer, const char* format, ...);
size_t impl_StringUtil_CodePointLength(const char* message);
void detail_FixedString_Append_2(NotificationParseError* error, const char* message, size_t length);

// src: reasoned names for the failure status and field conversions
void bnet_UgcConverter_ConvertNotification(ElementNode* parser, UgcNotification* item, uint64_t* status, NotificationParseError* error)
{
    const uint64_t invalidNotification = 0x2000000000005ULL;
    *status = invalidNotification;

    BasicSubString action = {0, 0};
    if (bnet_ElementNode_GetString(parser, "action", &action) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        detail_FixedString_Append_2(error, DAT_14306e060, impl_StringUtil_CodePointLength(DAT_14306e060));
        return;
    }
    bnet_JsonSubString_CopyTo_9(&action, &item->action);

    BasicSubString text = {0, 0};
    if (bnet_ElementNode_GetString(parser, "text", &text) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        detail_FixedString_Append_2(error, DAT_14306e0a0, impl_StringUtil_CodePointLength(DAT_14306e0a0));
        return;
    }
    bnet_JsonSubString_CopyTo_10(&text, &item->text);

    BasicSubString url = {0, 0};
    bnet_ElementNode_GetString(parser, "url", &url);
    bnet_JsonSubString_CopyTo_6(&url, &item->url);

    BasicSubString published = {0, 0};
    if (bnet_ElementNode_GetString(parser, "published", &published) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        detail_FixedString_Append_2(error, DAT_14306e0e0, impl_StringUtil_CodePointLength(DAT_14306e0e0));
        return;
    }
    bnet_JsonSubString_CopyTo_5(&published, &item->published);

    BasicSubString contentId = {0, 0};
    if (bnet_ElementNode_GetString(parser, "content_id", &contentId) != 0)
    {
        int numericId = 0;
        if (bnet_ElementNode_GetInteger(parser, "content_id", &numericId) != 0)
        {
            error->messageLength = 0;
            error->message[0] = '\0';
            detail_FixedString_Append_2(error, DAT_14306e120, impl_StringUtil_CodePointLength(DAT_14306e120));
            return;
        }

        FixedString<128> formattedId;
        detail_FixedString_format(&formattedId, "\"%d\"", numericId);
        contentId.data = formattedId.Data();
        contentId.length = formattedId.length;
    }

    bnet_JsonSubString_CopyTo_7(&contentId, &item->contentId);
    *status = 0;
}
}   // namespace f4m_1426aeda0

// @f4 0x1426af310
// ?ConvertReleaseNote@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAVUgcReleaseNote@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426af320 {
struct JsonObject;
struct PlatformString;
struct EscapedStringView {
  PlatformString bnet_JsonSubString_str_4() const;
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
template <unsigned N> struct FixedString {
  char *begin, *end, *heapEnd;
  size_t capacity;
  char local[N];
};
struct ResponseError {
  size_t capacity, length;
  char text[1];
  void assign(const char *message);
};

extern int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
extern size_t impl_StringUtil_CodePointLength(const char *);
extern void detail_FixedString_Append_2(ResponseError *, const char *, size_t);
extern int bnet_ElementNode_GetInteger(const JsonObject *, const char *, unsigned *);
inline void ResponseError::assign(const char *message) {
  length = 0;
  text[0] = 0;
  detail_FixedString_Append_2(this, message, impl_StringUtil_CodePointLength(message));
}

extern void (*DAT_1465a34c0)(void *);
struct PlatformString : FixedString<128> {
  ~PlatformString() {
    if (begin)
      DAT_1465a34c0(begin);
  }
  const char *c_str() const {
    if (heapEnd - begin)
      return begin;
    return local;
  }
};
struct Note {
  FixedString<16> id;
  unsigned version;
  FixedString<32> versionName;
  FixedString<512> description;
  unsigned platform;
  FixedString<40> published, updated;
};
extern void bnet_JsonSubString_CopyTo_7(const EscapedStringView *, FixedString<16> *);
extern void bnet_JsonSubString_CopyTo_3(const EscapedStringView *, FixedString<32> *);
extern void bnet_JsonSubString_CopyTo_5(const EscapedStringView *, FixedString<40> *);
extern void bnet_JsonSubString_CopyTo_4(const EscapedStringView *, FixedString<512> *);
extern int bnet_PlatformStringToEnum(const char *);
extern void detail_FixedString_format_3(FixedString<16> *, const char *, ...);
extern void detail_FixedString_format_4(FixedString<32> *, const char *, ...);
extern const char DAT_142c4c18c[], DAT_14306e3c0[], DAT_14306e400[],
    DAT_14306e440[], DAT_14306e480[], DAT_14306e4c0[], DAT_14306e500[],
    DAT_14306e540[];
void bnet_UgcConverter_ConvertReleaseNote(const JsonObject *object, Note *note,
                   unsigned __int64 *result, ResponseError *error) {
  *result = 0x2000000000005ULL;
  {
    EscapedStringView id;
    int status = bnet_ElementNode_GetString(object, "note_id", &id);
    if (status) {
      if (status == 32) {
        unsigned value;
        if (bnet_ElementNode_GetInteger(object, "note_id", &value))
          return error->assign(DAT_14306e3c0);
        detail_FixedString_format_3(&note->id, DAT_142c4c18c, value);
      } else
        return error->assign(DAT_14306e400);
    } else
      bnet_JsonSubString_CopyTo_7(&id, &note->id);
  }
  {
    unsigned version = -1;
    if (bnet_ElementNode_GetInteger(object, "version", &version))
      return error->assign(DAT_14306e440);
    note->version = version;
  }
  {
    EscapedStringView name;
    if (!bnet_ElementNode_GetString(object, "version_name", &name))
      bnet_JsonSubString_CopyTo_3(&name, &note->versionName);
    else
      detail_FixedString_format_4(&note->versionName, DAT_142c4c18c, note->version);
  }
  {
    EscapedStringView updated;
    if (bnet_ElementNode_GetString(object, "updated", &updated))
      return error->assign(DAT_14306e480);
    bnet_JsonSubString_CopyTo_5(&updated, &note->updated);
  }
  {
    EscapedStringView published;
    if (bnet_ElementNode_GetString(object, "published", &published))
      return error->assign(DAT_14306e4c0);
    bnet_JsonSubString_CopyTo_5(&published, &note->published);
  }
  {
    EscapedStringView description;
    if (bnet_ElementNode_GetString(object, "description", &description))
      return error->assign(DAT_14306e500);
    bnet_JsonSubString_CopyTo_4(&description, &note->description);
  }
  {
    EscapedStringView platform;
    if (bnet_ElementNode_GetString(object, "platform", &platform))
      return error->assign(DAT_14306e540);
    note->platform = bnet_PlatformStringToEnum(platform.bnet_JsonSubString_str_4().c_str());
  }
  *result = 0;
}
}   // namespace f4m_1426af320

// @f4 0x1426af670
// ?ConvertReleaseNoteArray@UgcConverter@bnet@@SAXPEBVElementNode@2@AEAV?$FixedVector@VUgcReleaseNote@bnet@@$09$00V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@_impl@2@AEAW4BNetError@2@AEAV?$FixedStrin
namespace f4m_1426af680 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

// Inline element storage: raw bytes, or a plain array for pointers.
template <class T, int N>
struct FixedStorage {
    __declspec(align(8)) char acBytes[N * sizeof(T)];
    T* Get() { return reinterpret_cast<T*>(acBytes); }
    const T* Get() const { return reinterpret_cast<const T*>(acBytes); }
};

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            std_vector_reserve_3(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void std_vector_reserve_3(size_t auiCount);
    // Appends a copy (FixedVector::push_back).
    void impl_FixedVector_push_back_6(const T& arValue);
    // The last element (LastSlotAddress).
    T* impl_FixedVector_back_4();

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return reinterpret_cast<T**>(m_acFixed); }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = static_cast<T**>(impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void detail_FixedString_Append_2(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        detail_FixedString_Append_2(apText, impl_StringUtil_CodePointLength(apText));
        return *this;
    }

    // char_traits length.
    static size_t impl_StringUtil_CodePointLength(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Finds the named child element of the given kind.
    ErrorCode bnet_ElementNode_GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};



// One release note entry.  src: layout from the code (five strings and an index)
struct ReleaseNote {
    ReleaseNote() : iIndex(-1) {}

    _impl::HeapString<0x10> kId;            // 000
    int iIndex;                             // 030
    _impl::HeapString<0x20> kVersion;       // 038
    _impl::HeapString<0x208> kText;         // 078
    _impl::HeapString<0x28> kDate;          // 2a0
    _impl::HeapString<0x28> kPlatform;      // 2e8
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 10, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::ReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::ReleaseNote> > ReleaseNoteArray;

// Parses one release note element.
void bnet_UgcConverter_ConvertReleaseNote(const bnet::ElementNode* apNode, bnet::ReleaseNote* apNote, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText);

// Parses the "release_notes" array of a reply; stops at the first element that fails.
// src: reasoned from the code (bnet SDK release notes reply parser)
void bnet_UgcConverter_ConvertReleaseNoteArray(const bnet::ElementNode& arRoot, ReleaseNoteArray& arNotes, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText)
{
    arError = 0;
    ElementNodeArray kNodes;
    if (arRoot.GetElementNodeArray("release_notes", kNodes) == bnet::ElementNode::kOK) {
        arNotes.reserve(arNotes.size() + kNodes.size());
        for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
            arNotes.impl_FixedVector_push_back_6(bnet::ReleaseNote());
            bnet_UgcConverter_ConvertReleaseNote(*pNode, arNotes.impl_FixedVector_back_4(), arError, arErrorText);
            if (arError != 0) {
                break;
            }
        }
    }
}
}   // namespace f4m_1426af680
