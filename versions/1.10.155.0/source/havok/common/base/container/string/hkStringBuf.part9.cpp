#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <atomic>

// @f4 0x14175b840
// hkStringBuf::hkStringBuf   hkstringbuf.cpp:38
namespace f4m_14175b850 {
struct String_14175b850
{
    char* data;          
    uint32_t size;       
    uint32_t capacity;   
    char inlineBuffer[8];
};
uint32_t hkString_strLen(const void*);
void hkStringBuf_setLength(String_14175b850* str, int length);
void hkString_memCpy(char* dest, const void* source, int length);

String_14175b850* hkStringBuf_ctor(String_14175b850* str, const void* source)
{
    str->data = str->inlineBuffer;
    str->size = 0;
    str->capacity = 0x80000080;

    if (source != 0)
    {
        int length = hkString_strLen(source);
        hkStringBuf_setLength(str, length);
        hkString_memCpy(str->data, source, length);
    }
    else
    {
        str->size = 1;
        str->inlineBuffer[0] = 0;
    }

    return str;
}
}   // namespace f4m_14175b850

// @f4 0x14175b8d0
// hkStringBuf::hkStringBuf   hkstringbuf.cpp:52
namespace f4m_14175b8e0 {
struct Node_14175b8e0 {
    Node_14175b8e0* link; 
    uint32_t unk08;       
    uint32_t unk0c;       
};

void hkStringBuf_op_assign(Node_14175b8e0* self, uint64_t flags);

Node_14175b8e0* hkStringBuf_ctor_2(Node_14175b8e0* self, uint64_t* source)
{
    self->link = self + 1;
    self->unk08 = 0;
    self->unk0c = 0x80000080;
    uint64_t flags = *source & 0xfffffffffffffffe;
    hkStringBuf_op_assign(self, flags);
    return self;
}
}   // namespace f4m_14175b8e0

// @f4 0x14175b910
// hkStringBuf::hkStringBuf   hkstringbuf.cpp:57
namespace f4m_14175b920 {
struct StringState_14175b920
{
    char* data;                  
    uint32_t refCount;           
    uint32_t capacity;           
    char buffer[0x10];           
};

void hkStringBuf_appendJoin(StringState_14175b920* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7);

StringState_14175b920* hkStringBuf_ctor_3(StringState_14175b920* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    char* buffer = self->buffer;
    self->refCount = 0;
    self->capacity = 0x80000080;
    self->data = buffer;
    *buffer = 0;
    ++self->refCount;
    hkStringBuf_appendJoin(self, arg2, arg3, arg4, arg5, arg6, arg7);
    return self;
}
}   // namespace f4m_14175b920

// @f4 0x14175b970
// hkStringBuf::hkStringBuf   hkstringbuf.cpp:63
namespace f4m_14175b980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);
void* hkString_memCpy(void*, void*, int);

Object* hkStringBuf_ctor_4(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    apArg1->m8 = 0;
    apArg1->m0 = &apArg1->m10;
    apArg1->mc = 0x80000080;
    if ((apArg3 + 1) > 0x80)
    {
        hkArrayUtil_reserve(&tmp, hkContainerTempAllocator_s_alloc, apArg1, ((apArg3 + 1) < 0x100 ? 0x100 : apArg3 + 1), 1);
    }
    (&apArg1->m8)[0] = apArg3 + 1;
    ((unsigned char*)apArg1->m0)[(__int64)apArg3] = 0;
    hkString_memCpy(apArg1->m0, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_14175b980

// @f4 0x14175ba10
// hkStringBuf::hkStringBuf   hkstringbuf.cpp:69
namespace f4m_14175ba20 {
struct StringSource_14175ba20
{
    char* data;
    int length;
};

struct StringDest_14175ba20
{
    char* data;
    int length;
    int capacity;
};

struct AllocatorVtbl_14175ba20
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*unk18)(void* self, int* requested);
};

extern uint8_t hkContainerTempAllocator_s_alloc;

StringDest_14175ba20* hkStringBuf_ctor_5(StringDest_14175ba20* dest, StringSource_14175ba20* source)
{
    dest->data = (char*)(dest + 1);
    dest->length = 0;
    dest->capacity = 0x80000080;

    int length = source->length;
    if (length > 0x80)
    {
        int requested = length;
        dest->data = (char*)(*reinterpret_cast<AllocatorVtbl_14175ba20**>(&hkContainerTempAllocator_s_alloc))->unk18(reinterpret_cast<AllocatorVtbl_14175ba20**>(&hkContainerTempAllocator_s_alloc), &requested);
        dest->capacity = requested;
    }

    int count = source->length;
    dest->length = count;
    char* src = source->data;
    char* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace f4m_14175ba20

// @f4 0x14175bab0
// hkStringBuf::operator=   hkstringbuf.cpp:74
namespace f4m_14175bac0 {
// Havok's memory allocator interface, as used by the string buffer. The game reaches it
// through the vtable of the global temp allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The allocator object is only known by address here.
extern char hkContainerTempAllocator_s_alloc[];

// hkString: the shared string header (pointer, size, capacity and flags).
struct hkString {
    char* m_string;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringBuf : hkString {
};

// src: PDB 1.10.155 (hkStringBuf::operator=)
hkStringBuf* hkStringBuf_op_assign_2(hkStringBuf* self, const hkString* rhs)
{
    hkMemoryAllocator* const allocator = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
    const int capacityAndFlags = self->m_capacityAndFlags;
    if ((capacityAndFlags & 0x3fffffff) < rhs->m_size) {
        if (capacityAndFlags >= 0) {
            allocator->bufFree(self->m_string, capacityAndFlags & 0x3fffffff);
        }
        int newCapacity = rhs->m_size;
        self->m_string = (char*)allocator->bufAlloc(newCapacity);
        self->m_capacityAndFlags = newCapacity;
    }

    const int size = rhs->m_size;
    self->m_size = size;

    char* dst = self->m_string;
    const char* src = rhs->m_string;
    for (int i = 0; i < size; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_14175bac0

// @f4 0x14175bb60
// hkStringBuf::operator=   hkstringbuf.cpp:80
namespace f4m_14175bb70 {
struct HashSlot_14175e1d0;
struct HashTable_14175e1d0;
struct String_14175b850;
uint32_t hkString_strLen(const void*);
void hkStringBuf_setLength(String_14175b850*,int);
void hkString_memCpy(char*,const void*,int);
void hkArrayUtil_reserve(HashSlot_14175e1d0*,void*,HashTable_14175e1d0*,int,int);

extern uint8_t hkContainerTempAllocator_s_alloc;

struct Object_14175bb70 {
    uint8_t* buffer;       
    uint32_t field08;      
    int32_t flags;         
};

Object_14175bb70* hkStringBuf_op_assign(Object_14175bb70* object, void* argument)
{
    if (argument != 0)
    {
        uint32_t index = hkString_strLen((const void*)argument);
        hkStringBuf_setLength((String_14175b850*)object, index);
        hkString_memCpy((char*)object->buffer, (const void*)argument, index);
    }
    else
    {
        int32_t state = object->flags & 0x3fffffff;
        if (state < 1)
        {
            int32_t count = state * 2;
            uint32_t result;
            hkArrayUtil_reserve((HashSlot_14175e1d0*)&result, (void*)&hkContainerTempAllocator_s_alloc, (HashTable_14175e1d0*)object, count > 1 ? count : 1, 1);
        }
        (&object->field08)[0] = 1;
        *object->buffer = 0;
    }
    return object;
}
}   // namespace f4m_14175bb70

// @f4 0x14175bc10
// hkStringBuf::indexOf   hkstringbuf.cpp:95
namespace f4m_14175bc20 {
struct ByteBuffer_14175bc20 {
    uint8_t* data;    
    int32_t count;    
};

int32_t hkStringBuf_indexOf(ByteBuffer_14175bc20* buffer, uint8_t value, int32_t start, int32_t end)
{
    int32_t last = buffer->count - 1;
    int32_t limit = end < last ? end : last;
    for (int32_t i = start; i < limit; ++i) {
        if (buffer->data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_14175bc20

// @f4 0x14175bc50
// hkStringBuf::indexOf   hkstringbuf.cpp:108
namespace f4m_14175bc60 {
struct Object_14175bc60
{
    char* data;   
};

void* hkString_strStr(char* ptr);

int hkStringBuf_indexOf_2(Object_14175bc60* buffer, int unused, int offset)
{
    char* result = (char*)hkString_strStr(buffer->data + offset);
    if (result != 0)
        return (int)(result - buffer->data);
    return -1;
}
}   // namespace f4m_14175bc60

// @f4 0x14175bd40
// hkStringBuf::lastIndexOf   hkstringbuf.cpp:146
namespace f4m_14175bd50 {
struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    int lastIndexOf(char c, int start, int end) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bd50
int hkStringBuf::lastIndexOf(char c, int start, int end) const
{
    if (end > getLength())
    {
        end = getLength();
    }
    for (int i = end - 1; i >= start; --i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_14175bd50

// @f4 0x14175bd80
// hkStringBuf::lastIndexOf   hkstringbuf.cpp:161
namespace f4m_14175bd90 {
namespace hkString
{
    const char* strStr(const char* haystack, const char* needle);
}

class hkStringBuf
{
public:
    int lastIndexOf(const char* needle, int startIndex, int endIndex) const;

    char* m_data;       // hkInplaceArray<char,128>::m_data
    char pad08[0x88];
};

// src: PC_PDB_2019 0x14175bd90
int hkStringBuf::lastIndexOf(const char* needle, int startIndex, int endIndex) const
{
    int result = -1;
    const char* found = hkString::strStr(m_data, needle);
    while (found)
    {
        result = (int)(found - m_data);
        found = hkString::strStr(found + 1, needle);
    }
    return result;
}
}   // namespace f4m_14175bd90

// @f4 0x14175bdf0
// hkStringBuf::compareTo   hkstringbuf.cpp:175
namespace f4m_14175be00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkString_strCmp(void*);

void hkStringBuf_compareTo(Object* apArg1)
{
    hkString_strCmp(apArg1->m0);
}
}   // namespace f4m_14175be00

// @f4 0x14175be00
// hkStringBuf::compareToIgnoreCase   hkstringbuf.cpp:180
namespace f4m_14175be10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkString_strCasecmp(void*);

void hkStringBuf_compareToIgnoreCase(Object* apArg1)
{
    hkString_strCasecmp(apArg1->m0);
}
}   // namespace f4m_14175be10

// @f4 0x14175be10
// hkStringBuf::operator<   hkstringbuf.cpp:185
namespace f4m_14175be20 {
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

namespace hkString {
int strCmp(const char* a, const char* b);
}

class hkStringBuf {
public:
    const char* cString() const { return m_string; }
    hkBool operator<(const char* other) const;
    char* m_string;   // 00 (hkInplaceArray<char,128> data)
};

// src: PC_PDB_2019 0x14175be20
hkBool hkStringBuf::operator<(const char* other) const {
    return hkString::strCmp(cString(), other) < 0;
}
}   // namespace f4m_14175be20

// @f4 0x14175be40
// hkStringBuf::operator==   hkstringbuf.cpp:190
namespace f4m_14175be50 {
int hkStringBuf_compareTo(const void* apThis, const char* apOther);

// src: PC_PDB_2019 0x14175be50
unsigned int hkStringBuf_op_equals(const void* apThis, const char* apOther)
{
    return hkStringBuf_compareTo(apThis, apOther) == 0;
}
}   // namespace f4m_14175be50

// @f4 0x14175be60
// hkStringBuf::startsWith   hkstringbuf.cpp:195
namespace f4m_14175be70 {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 startsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175be70
// src: PC_PDB_2019 0x14175be70
hkBool32 hkStringBuf::startsWith(const char* s) const
{
    int i = 0;
    for (; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (m_string[i] != s[i])
        {
            return false;
        }
    }
    return s[i] == 0;
}
}   // namespace f4m_14175be70

// @f4 0x14175beb0
// hkStringBuf::startsWithCase   hkstringbuf.cpp:208
namespace f4m_14175bec0 {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);

    inline char toLower(char c)
    {
        return static_cast<char>((c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c);
    }
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 startsWithCase(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bec0
hkBool32 hkStringBuf::startsWithCase(const char* s) const
{
    for (int i = 0; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (hkString::toLower(m_string[i]) != hkString::toLower(s[i]))
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14175bec0

// @f4 0x14175bf10
// hkStringBuf::endsWith   hkstringbuf.cpp:220
namespace f4m_14175bf20 {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 endsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bf20
hkBool32 hkStringBuf::endsWith(const char* s) const
{
    int len = hkString::strLen(s);
    if (len > getLength())
    {
        return false;
    }
    int offset = getLength() - len;
    for (int i = 0; i < len; ++i)
    {
        if (m_string.begin()[offset + i] != s[i])
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14175bf20

// @f4 0x14175bf80
// hkStringBuf::endsWithCase   hkstringbuf.cpp:239
namespace f4m_14175bf90 {
struct String_14175bf90 {
    char* data;      
    int32_t length;  
};
uint32_t hkString_strLen(const void*);

static inline int lower_14175bf90(char c)
{
    if ((uint8_t)(c - 0x41) <= 0x19)
        return (int)(int8_t)c + 0x20;
    return (int)(int8_t)c;
}

int hkStringBuf_endsWithCase(String_14175bf90* str, const char* text)
{
    int start = hkString_strLen((const void*)text);
    int length = str->length;
    if (start > length - 1)
        return 0;

    int tail = length - start - 1;
    int64_t skip = (int64_t)tail;
    int64_t limit = (int64_t)start;

    for (int64_t i = 0; i < limit; ++i)
    {
        if ((char)lower_14175bf90(str->data[skip + i]) != (char)lower_14175bf90(text[i]))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14175bf90

// @f4 0x14175c020
// hkStringBuf::split   hkstringbuf.cpp:258
namespace f4m_14175c030 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerTempAllocator::s_alloc)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size++] = e;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkInplaceArray<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

// src: PC_PDB_2019 (hkStringBuf)
class hkStringBuf
{
public:
    int indexOf(char c, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int split(int sep, hkArray<const char*, hkContainerTempAllocator>& bits);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 00
};

// src: PC_PDB_2019 0x14175c030
int hkStringBuf::split(int sep, hkArray<const char*, hkContainerTempAllocator>& bits)
{
    bits.pushBack(m_string.begin());
    int numBits = bits.getSize();
    int cur = 0;
    int i;
    while ((i = indexOf(char(sep), cur)) >= 0)
    {
        m_string[i] = 0;
        cur = i + 1;
        bits.pushBack(m_string.begin() + cur);
        numBits = bits.getSize();
    }
    return numBits;
}
}   // namespace f4m_14175c030

// @f4 0x14175c130
// hkStringBuf::clear   hkstringbuf.cpp:279
namespace f4m_14175c140 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& operator[](int i) { return m_data[i]; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(this), n); }
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    void clear();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// Leaves just the terminator.
// src: PC_PDB_2019 0x14175c140
void hkStringBuf::clear()
{
    m_string.setSize(1);
    m_string[0] = 0;
}
}   // namespace f4m_14175c140

// @f4 0x14175c490
// hkStringBuf::operator+=   hkstringbuf.cpp:346
namespace f4m_14175c4a0 {
extern uint8_t hkContainerTempAllocator_s_alloc;

uint32_t hkString_strLen(const void* key);
void hkArrayBase_insertAt(void* self, const void* table, uint32_t index, const void* key, uint32_t hint);

struct Context_14175c4a0
{
    void* unk00;
    uint32_t count;
};

void* hkStringBuf_op_add(Context_14175c4a0* self, const void* key)
{
    if (key != 0)
    {
        uint32_t hint = hkString_strLen(key);
        hkArrayBase_insertAt(self, &hkContainerTempAllocator_s_alloc, self->count - 1, key, hint);
    }
    return self;
}
}   // namespace f4m_14175c4a0

// @f4 0x14175c620
// hkStringBuf::setJoin   hkstringbuf.cpp:377
namespace f4m_14175c630 {
extern void hkStringBuf_clear(void);
extern void hkStringBuf_appendJoin(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkStringBuf_setJoin(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7)
{
  hkStringBuf_clear();
  hkStringBuf_appendJoin((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7));
  return argument1;
}
}   // namespace f4m_14175c630

// @f4 0x14175c6a0
// hkStringBuf::chompStart   hkstringbuf.cpp:384
namespace f4m_14175c6b0 {
namespace hkMath
{
    template<typename T>
    inline T min2(T a, T b)
    {
        return (a < b) ? a : b;
    }
}

namespace hkMemUtil
{
    inline void memMove(void* dst, const void* src, int nbytes)
    {
        char* d = static_cast<char*>(dst);
        const char* s = static_cast<const char*>(src);
        if (nbytes > 0)
        {
            for (unsigned i = 0; i < unsigned(nbytes); ++i)
            {
                d[i] = s[i];
            }
        }
    }
}

struct hkContainerTempAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }

    void removeAtAndCopy(int index, int numToRemove)
    {
        m_size -= numToRemove;
        hkMemUtil::memMove(m_data + index, m_data + index + numToRemove, (m_size - index) * int(sizeof(T)));
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    void chompStart(int n);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// Removes the first n characters (at most the whole string).
// src: PC_PDB_2019 0x14175c6b0
void hkStringBuf::chompStart(int n)
{
    n = hkMath::min2(n, getLength());
    if (n > 0)
    {
        m_string.removeAtAndCopy(0, n);
    }
}
}   // namespace f4m_14175c6b0

// @f4 0x14175c6f0
// hkStringBuf::chompEnd   hkstringbuf.cpp:393
namespace f4m_14175c700 {
// src: PC_PDB_2019 0x14175c700

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this member needs is declared here.

// The allocator the array would use once it grows past the in-place storage.
class hkContainerTempAllocator
{
};

// An array whose first N elements live inside the object itself. The top bit of the capacity
// word says the storage is still the in-place one.
template <class T, int N, class Alloc>
class hkInplaceArray
{
public:
    hkInplaceArray(int aSize, const T& aFill)
    {
        m_capacityAndFlags = (int)(N | 0x80000000u);
        m_size = aSize;
        m_data = m_localStore;
        for (int i = 0; i < aSize; ++i)
            m_localStore[i] = aFill;
    }

    int getSize() const
    {
        return m_size;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T m_localStore[N];          // 0x10
};

// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    // Drops the last characters, keeping the string terminated.
    void chompEnd(int aNumChars);

private:
    void setLength(int aLength);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// Cuts the length back by the given number of characters, never below the terminator.
void hkStringBuf::chompEnd(int aNumChars)
{
    if (aNumChars > 0)
    {
        int iNewLength = m_string.getSize() - aNumChars - 1;
        setLength(iNewLength < 0 ? 0 : iNewLength);
    }
}
}   // namespace f4m_14175c700

// @f4 0x14175c720
// hkStringBuf::slice   hkstringbuf.cpp:401
namespace f4m_14175c730 {
struct hkResult { int m_enum; hkResult(int value) : m_enum(value) {} };
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};
namespace hkMemUtil { void memMove(void* dest, const void* src, int bytes); }
namespace hkMath { template <class T> T max2(T a, T b) { return b < a ? a : b; } }
struct hkArrayChar {
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    void setSize(int size) {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < size) {
            int newCapacity = hkMath::max2(capacity * 2, size);
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newCapacity, 1);
        }
        m_size = size;
    }
    char& operator[](int index) { return m_data[index]; }
};
class hkStringBuf {
public:
    hkArrayChar m_string;
    void slice(int startOffset, int length);
};

// src: PC_PDB_2019 0x14175c730
void hkStringBuf::slice(int startOffset, int length)
{
    if (startOffset != 0)
        hkMemUtil::memMove(m_string.m_data, m_string.m_data + startOffset, length);
    m_string.setSize(length + 1);
    m_string[length] = 0;
}
}   // namespace f4m_14175c730

// @f4 0x14175c7a0
// hkStringBuf::set   hkstringbuf.cpp:412
namespace f4m_14175c7b0 {
// src: PC_PDB_2019 0x14175c7b0
// hkStringBuf::set (Havok/Common/Base/Container/String/hkStringBuf.cpp): copies len characters of s (the whole string
// when len is negative) into the buffer and terminates it.

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc (src: Havok)

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkString)
namespace hkString
{
    int strLen(const char* s);
}

// src: Havok (hkMemUtil)
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}

// src: Havok (hkInplaceArray<char, 128, hkContainerTempAllocator>, reduced)
class hkInplaceArrayChar128
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newCapacity, sizeof(char));
        }
        m_size = n;
    }

    char& operator[](int i) { return m_data[i]; }
    char* begin() { return m_data; }

    char* m_data;                 // 00
    int m_size;                   // 08
    int m_capacityAndFlags;       // 0c
    char m_storage[128];          // 10
};

// src: PC_PDB_2019 (hkStringBuf)
class hkStringBuf
{
public:
    void set(const char* s, int len);

    hkInplaceArrayChar128 m_string;   // 00
};

void hkStringBuf::set(const char* s, int len)
{
    if (len < 0) {
        len = hkString::strLen(s);
    }
    m_string.setSize(len + 1);
    m_string[len] = 0;
    hkMemUtil::memCpy(m_string.begin(), s, len);
}
}   // namespace f4m_14175c7b0

// @f4 0x14175c840
// hkStringBuf::append   hkstringbuf.cpp:423
namespace f4m_14175c850 {
extern void hkStringBuf_setLength(uint64_t, uint32_t);
extern uint32_t hkString_strLen(uint64_t);
extern void hkMemUtil_memCpy(uint64_t, uint64_t, uint32_t);

void hkStringBuf_append(int64_t *argument1,int64_t argument2,int argument3)
{
  int value1;

  if (argument2 != 0) {
    if (argument3 < 0) {
      argument3 = hkString_strLen((uint64_t)(argument2));
    }
    value1 = (int)argument1[1] + -1;
    hkStringBuf_setLength((uint64_t)(argument1), (uint32_t)(value1 + argument3));
    hkMemUtil_memCpy((uint64_t)((int64_t)value1 + *argument1), (uint64_t)(argument2), (uint32_t)(argument3));
  }
  return;
}
}   // namespace f4m_14175c850

// @f4 0x14175c8d0
// hkStringBuf::insert   hkstringbuf.cpp:444
namespace f4m_14175c8e0 {
extern uint8_t hkContainerTempAllocator_s_alloc;
uint32_t hkString_strLen(const void*);
void hkArrayBase_insertAt(void*,const void*,uint32_t,const void*,uint32_t);

void hkStringBuf_insert(void* a, int b, void* c, int d)
{
    if (c == 0)
        return;

    int value = d;
    if (value < 0)
        value = hkString_strLen((const void*)c);

    hkArrayBase_insertAt(a, (const void*)&hkContainerTempAllocator_s_alloc, b, (const void*)c, value);
}
}   // namespace f4m_14175c8e0

// @f4 0x14175c930
// hkStringBuf::pathBasename   hkstringbuf.cpp:456
namespace f4m_14175c940 {
struct Parser_14175ccf0;
int hkStringBuf_lastIndexOf(Parser_14175ccf0*,uint8_t,uint32_t,int);
void hkStringBuf_chompStart(Parser_14175ccf0*,int);

void hkStringBuf_pathBasename(char* path)
{
    char* current = path;
    int backward = hkStringBuf_lastIndexOf((Parser_14175ccf0*)current, 0x2f, 0, 0x7fffffff);
    int forward = hkStringBuf_lastIndexOf((Parser_14175ccf0*)current, 0x5c, 0, 0x7fffffff);
    int longest = backward;
    if (forward > longest)
        longest = forward;
    if (longest >= 0)
        hkStringBuf_chompStart((Parser_14175ccf0*)current, (uint32_t)(longest + 1));
}
}   // namespace f4m_14175c940

// @f4 0x14175c990
// hkStringBuf::pathDirname   hkstringbuf.cpp:465
namespace f4m_14175c9a0 {
struct Parser_14175ccf0;
int hkStringBuf_lastIndexOf(Parser_14175ccf0*,uint8_t,uint32_t,int);
void hkStringBuf_slice(void* object, int start, int count);
void hkStringBuf_clear(Parser_14175ccf0*);

void hkStringBuf_pathDirname(void* object)
{
    int slash = hkStringBuf_lastIndexOf((Parser_14175ccf0*)object, '/', 0, 0x7fffffff);
    int backslash = hkStringBuf_lastIndexOf((Parser_14175ccf0*)object, '\\', 0, 0x7fffffff);
    int pos = slash;
    if (backslash > pos)
        pos = backslash;
    if (pos >= 0)
    {
        hkStringBuf_slice(object, 0, pos);
        return;
    }
    hkStringBuf_clear((Parser_14175ccf0*)object);
}
}   // namespace f4m_14175c9a0

// @f4 0x14175cce0
// hkStringBuf::pathExtension   hkstringbuf.cpp:524
namespace f4m_14175ccf0 {
struct Parser_14175ccf0;

int hkStringBuf_lastIndexOf(Parser_14175ccf0* parser, uint8_t delimiter, uint32_t flags, int maxCount);
void hkStringBuf_chompStart(Parser_14175ccf0* parser, int value);
void hkStringBuf_clear(Parser_14175ccf0* parser);

void hkStringBuf_pathExtension(Parser_14175ccf0* parser)
{
    int value = hkStringBuf_lastIndexOf(parser, 0x2e, 0, 0x7fffffff);
    if (value != -1)
        hkStringBuf_chompStart(parser, value);
    else
        hkStringBuf_clear(parser);
}
}   // namespace f4m_14175ccf0

// @f4 0x14175ce80
// hkStringBuf::replace   hkstringbuf.cpp:572
namespace f4m_14175ce90 {
typedef unsigned int hkBool32;

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    hkBool32 replace(char from, char to, ReplaceType rt);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175ce90
hkBool32 hkStringBuf::replace(char from, char to, ReplaceType rt)
{
    hkBool32 replaced = false;
    for (int i = 0; i < getLength(); ++i)
    {
        if (m_string[i] == from)
        {
            m_string[i] = to;
            replaced = true;
            if (rt == REPLACE_ONE)
            {
                break;
            }
        }
    }
    return replaced;
}
}   // namespace f4m_14175ce90

// @f4 0x14175d170
// hkStringBuf::lowerCase   hkstringbuf.cpp:652
namespace f4m_14175d180 {
struct AsciiString_14175d180 {
    char* data;      
    int32_t length;  
};

void hkStringBuf_lowerCase(AsciiString_14175d180* str)
{
    for (int32_t i = 0; i < str->length - 1; ++i)
    {
        char* data = str->data;
        char c = data[i];
        data[i] = (c >= 'A' && c <= 'Z') ? c + 0x20 : c;
    }
}
}   // namespace f4m_14175d180

// @f4 0x14175d1c0
// hkStringBuf::upperCase   hkstringbuf.cpp:660
namespace f4m_14175d1d0 {
namespace hkString
{
    inline char toUpper(char c)
    {
        return static_cast<char>((c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c);
    }
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    void upperCase();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175d1d0
void hkStringBuf::upperCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = hkString::toUpper(m_string[i]);
    }
}
}   // namespace f4m_14175d1d0

// @f4 0x14175d210
// hkStringBuf::getArray   hkstringbuf.cpp:668
namespace f4m_14175d220 {
// src: PC_PDB_2019 0x14175d220  hkArray<char,hkContainerTempAllocator>& hkStringBuf::getArray()
struct hkStringBuf_getArray
{
    hkStringBuf_getArray();
};

hkStringBuf_getArray::hkStringBuf_getArray()
{
}
}   // namespace f4m_14175d220

// @f4 0x14175d220
// tolower   hkstringbuf.cpp:14
namespace f4m_14175d230 {
char tolower_f(char i)
{
    return i >= 'A' && i <= 'Z' ? i + ('a' - 'A') : i;
}
}   // namespace f4m_14175d230

// @f4 0x14175d240
// toupper   hkstringbuf.cpp:21
namespace f4m_14175d250 {
int toupper_f(char c)
{
    if ((uint8_t)(c - 'a') <= 'z' - 'a')
        return c - ('a' - 'A');
    return c;
}
}   // namespace f4m_14175d250

// @f4 0x14175d260
// hkMath::min2<int,int>   hkssemathfuncs.inl:856
namespace f4m_14175d270 {
int hkMath_min2(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14175d270

// @f4 0x14175d270
// hkMath::max2<int,int>   hkssemathfuncs.inl:823
namespace f4m_14175d280 {
int hkMath_max2(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14175d280

// @f4 0x14175d940
// hkArray<char,hkContainerTempAllocator>::insertAt   hkarray.h:355
namespace f4m_14175d950 {
// src: PC_PDB_2019 0x14175d950
// hkArray<char, hkContainerTempAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkContainerTempAllocator
{
};

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerTempAllocator_s_alloc, i, t, count);
}

template void hkArray<char, hkContainerTempAllocator>::insertAt(int i, char const* t, int count);
}   // namespace f4m_14175d950
