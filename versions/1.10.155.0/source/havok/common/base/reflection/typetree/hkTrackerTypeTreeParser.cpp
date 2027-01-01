#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac6280
// hkTrackerTypeTreeParser::parseType   hktrackertypetreeparser.cpp:673
namespace f4m_141ac6290 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode;

namespace hkString
{
    int strLen(const char* s);
}

class hkTrackerTypeTreeCache
{
public:
    hkBool getTypeExpressionTree(const char* name, const hkTrackerTypeTreeNode** out) const;
    void setTypeExpressionTree(const char* name, const hkTrackerTypeTreeNode* node);
};

class hkTrackerTypeTreeParser
{
public:
    static const hkTrackerTypeTreeNode* parseType(const char* typeName, hkTrackerTypeTreeCache& cache);
    static const hkTrackerTypeTreeNode* parseNewType(const hkSubString& str, hkTrackerTypeTreeCache& cache);
};

// src: PC_PDB_2019 0x141ac6290
const hkTrackerTypeTreeNode* hkTrackerTypeTreeParser::parseType(const char* typeName, hkTrackerTypeTreeCache& cache)
{
    const hkTrackerTypeTreeNode* node;
    if (!cache.getTypeExpressionTree(typeName, &node))
    {
        hkSubString str;
        str.m_start = typeName;
        str.m_end = typeName + hkString::strLen(typeName);
        node = parseNewType(str, cache);
        cache.setTypeExpressionTree(typeName, node);
    }
    return node;
}
}   // namespace f4m_141ac6290

// @f4 0x141ac6300
// hkTrackerTypeTreeParser::parseType   hktrackertypetreeparser.cpp:689
namespace f4m_141ac6310 {
// Copies the string range [begin, end) into a NUL-terminated scratch buffer taken from the thread's LIFO allocator
// (hkAllocateStack / hkDeallocateStack), runs hkTrackerTypeTreeParser_parseType on it with `context`, frees the buffer and returns the
// result. Real names unknown.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* p = m_cur;
        void* nextCur = (char*)p + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end) {
            m_cur = nextCur;
            return p;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);              // hkLifoAllocator::slowBlockAlloc
    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);      // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
T* hkAllocateStack141ac6310(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return (T*)stack.fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127);
}

template <class T>
void hkDeallocateStack141ac6310(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkString::memCpy)
void hkString_strNcpy(void* dst, const void* src, int n);

struct Context141ac6310;
void* hkTrackerTypeTreeParser_parseType(const char* text, Context141ac6310* context);

struct StringRange141ac6310
{
    const char* begin;   // 00
    const char* end;     // 08
};

void* hkTrackerTypeTreeParser_parseType_2(const StringRange141ac6310& range, Context141ac6310* context)
{
    int size = (int)(range.end - range.begin) + 1;
    char* text = hkAllocateStack141ac6310<char>(size);
    hkString_strNcpy(text, range.begin, (int)(range.end - range.begin));
    text[(int)(range.end - range.begin)] = 0;
    void* result = hkTrackerTypeTreeParser_parseType(text, context);
    hkDeallocateStack141ac6310(text, size);
    return result;
}
}   // namespace f4m_141ac6310

// @f4 0x141ac63e0
// hkTrackerTypeTreeParser::parseNewType   hktrackertypetreeparser.cpp:650
namespace f4m_141ac63f0 {
struct Pair_141ac63f0
{
    Pair_141ac63f0() throw() : first(0), second(0) {}
    void* first;
    void* second;
};

struct Entry_141ac63f0
{
    uint64_t key;               // 0x00
    Pair_141ac63f0 pair;        // 0x08
};

struct List_141ac63f0
{
    List_141ac63f0() throw() : count(0) {}

    int count;                  // 0x00
    int pad04;
    Entry_141ac63f0 entries[64];    // 0x08
};

struct QueryResult_141ac63f0
{
    bool ok;
    char pad01[7];
};

struct Range_141ac63f0
{
    Entry_141ac63f0* current;
    Entry_141ac63f0* last;
};

struct Owner_141ac63f0;

void hkTrackerTypeTreeParser_parseTokens(QueryResult_141ac63f0* result, Owner_141ac63f0* owner, List_141ac63f0* list);
void* hkTrackerTypeTreeParser_parseType_3(Range_141ac63f0* range, void* key);

void* hkTrackerTypeTreeParser_parseNewType(Owner_141ac63f0* owner, void* key)
{
    List_141ac63f0 list;
    QueryResult_141ac63f0 query;
    hkTrackerTypeTreeParser_parseTokens(&query, owner, &list);
    if (!query.ok)
        return 0;
    Range_141ac63f0 range;
    range.current = &list.entries[0];
    range.last = list.entries + list.count - 1;
    void* found = hkTrackerTypeTreeParser_parseType_3(&range, key);
    void* result = 0;
    if (range.current == range.last)
        result = found;
    return result;
}
}   // namespace f4m_141ac63f0

// @f4 0x141ac6990
// hkTrackerTypeTreeParser::_calcBuiltInType   hktrackertypetreeparser.cpp:463
namespace f4m_141ac69a0 {
struct MatchResult {
    bool equal;
    MatchResult(bool value) : equal(value) {}
    operator bool() const { return equal; }
};


struct TypeName {
    const char* begin;
    const char* end;
    MatchResult hkSubString_op_equals(const char*) const;
};

enum BuiltinType {
    Unknown = 0, Signed8 = 4, Signed16, Signed32, Signed64,
    Unsigned8, Unsigned16, Unsigned32, Unsigned64, Float32, Float64, Boolean, Void
};

BuiltinType hkTrackerTypeTreeParser_calcBuiltInType(const TypeName* name)
{
    int length = static_cast<int>(name->end - name->begin);
    if (length > 0) {
        switch (*name->begin) {
        case 'f': {
            if (name->hkSubString_op_equals("float")) return Float32;
            break;
        }
        case 'd': {
            if (name->hkSubString_op_equals("double")) return Float64;
            break;
        }
        case 's': {
            if (name->hkSubString_op_equals("short")) return Signed16;
            break;
        }
        case 'i': {
            if (name->hkSubString_op_equals("int")) return Signed32;
            break;
        }
        case 'l': {
            if (name->hkSubString_op_equals("long")) return Signed32;
            break;
        }
        case 'h': {
            if (length < 2 || name->begin[1] != 'k') break;
            if (name->hkSubString_op_equals("hkUint8")) return Unsigned8;
            if (name->hkSubString_op_equals("hkInt8")) return Signed8;
            if (name->hkSubString_op_equals("hkUint16")) return Unsigned16;
            if (name->hkSubString_op_equals("hkInt16")) return Signed16;
            if (name->hkSubString_op_equals("hkUint32")) return Unsigned32;
            if (name->hkSubString_op_equals("hkInt32")) return Signed32;
            if (name->hkSubString_op_equals("hkUint64")) return Unsigned64;
            if (name->hkSubString_op_equals("hkInt64")) return Signed64;
            if (name->hkSubString_op_equals("hkUlong")) return Unsigned64;
            if (name->hkSubString_op_equals("hkLong")) return Signed64;
            if (name->hkSubString_op_equals("hkReal")) return Float32;
            if (name->hkSubString_op_equals("hkFloat32")) return Float32;
            if (name->hkSubString_op_equals("hkDouble64")) return Float64;
            break;
        }
        case '_': {
            if (name->hkSubString_op_equals("__int8")) return Signed8;
            if (name->hkSubString_op_equals("__int16")) return Signed16;
            if (name->hkSubString_op_equals("__int32")) return Signed32;
            if (name->hkSubString_op_equals("__int64")) return Signed64;
            if (name->hkSubString_op_equals("__uint8")) return Unsigned8;
            if (name->hkSubString_op_equals("__uint16")) return Unsigned16;
            if (name->hkSubString_op_equals("__uint32")) return Unsigned32;
            if (name->hkSubString_op_equals("__uint64")) return Unsigned64;
            break;
        }
        case 'c': {
            if (name->hkSubString_op_equals("char")) return Signed8;
            break;
        }
        case 'v': {
            if (name->hkSubString_op_equals("void")) return Void;
            break;
        }
        case 'b': {
            if (name->hkSubString_op_equals("bool")) return Boolean;
            break;
        }
        }
    }
    return Unknown;
}
}   // namespace f4m_141ac69a0

// @f4 0x141ac7440
// `hkTrackerTypeTreeParser::_parseTerminalType'::`40'::UndoPlaceHolders::~UndoPlaceHolders   hktrackertypetreeparser.cpp:286
namespace f4m_141ac7450 {
class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
struct hkArray : hkArrayBase<T>
{
    void clearAndDeallocate()
    {
        this->m_size = 0;
        int capacityAndFlags = this->m_capacityAndFlags;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
            void** vtable = *(void***)allocator;
            T* data = this->m_data;
            int size = (capacityAndFlags & 0x3fffffff) * sizeof(T);
            ((void (__fastcall *)(hkMemoryAllocator*, T*, int))vtable[4])(allocator, data, size);
        }
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
};

class hkTrackerTypeTreeParser
{
    struct PlaceHolder
    {
        uint64_t value;
    };

    struct UndoPlaceHolders
    {
        hkArray<PlaceHolder*> m_placeHolders;

        ~UndoPlaceHolders();
    };
};

// src: PC_PDB_2019 0x141ac7450
hkTrackerTypeTreeParser::UndoPlaceHolders::~UndoPlaceHolders()
{
    int index = 0;
    for (int i = 0; i < m_placeHolders.m_size; ++i)
    {
        PlaceHolder* holder = m_placeHolders.m_data[i];
        if (holder->value == 16)
            holder->value = 0;
    }
    m_placeHolders.clearAndDeallocate();
}
}   // namespace f4m_141ac7450

// @f4 0x141ac74d0
// `hkTrackerTypeTreeParser::_parseTerminalType'::`40'::UndoPlaceHolders::addPlaceHolder   hktrackertypetreeparser.cpp:297
namespace f4m_141ac74e0 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerTempAllocator_s_alloc;

struct Cls_141ac74e0 {
    void** data;
    uint32_t size;
    uint32_t flags;
};

extern "C" void f_40_UndoPlaceHolders_addPlaceHolder(Cls_141ac74e0* self, void** item)
{
    *item = reinterpret_cast<void*>(0x10);
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (self->size == cap) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, self, 8);
    }
    int32_t idx = static_cast<int32_t>(self->size);
    self->data[idx] = item;
    self->size++;
}
}   // namespace f4m_141ac74e0

// @f4 0x141ac7610
// hkArray<hkTrackerTypeTreeNode const * *,hkContainerTempAllocator>::~hkArray<hkTrackerTypeTreeNode const * *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141ac7620 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ac7620

// @f4 0x141ac7690
// hkArrayBase<hkTrackerTypeTreeNode const * *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ac76a0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ac76a0

// @f4 0x141ac7720
// hkArrayBase<hkTrackerTypeTreeNode const * *>::_pushBack   hkarray.inl:274
namespace f4m_141ac7730 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141ac7730

// @f4 0x141ac77b0
// hkArray<hkTrackerTypeTreeNode const * *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ac77c0 {
struct PhysicsAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern PhysicsAllocator hkContainerTempAllocator_s_alloc;

struct HandleArray
{
    uint64_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate();
};

void HandleArray::hkArray_clearAndDeallocate()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        PhysicsAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(*entries)));
    }
    entries = 0;
    capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141ac77c0

// @f4 0x141ac7840
// hkArray<hkTrackerTypeTreeNode const * *,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_141ac7850 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141ac7850
