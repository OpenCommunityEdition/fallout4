#include "f4_common.h"
#include <string>
#include <vector>
#include <memory>

// @f4 0x14148f010
// std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Tidy   vector:1535
namespace f4m_14148f020 {
void FreeDefaultAlignedAllocation(void* memory);

// The allocator of the engine's standard containers.  src: reasoned name
template <class T>
class GameAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef GameAllocator<U> other;
    };

    GameAllocator() {}
    GameAllocator(const GameAllocator&) {}
    template <class U>
    GameAllocator(const GameAllocator<U>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    pointer allocate(size_type count);
    pointer allocate(size_type count, const void*) { return allocate(count); }
    void deallocate(pointer memory, size_type) { FreeDefaultAlignedAllocation(memory); }
    void construct(pointer where, const T& value) { new (static_cast<void*>(where)) T(value); }
    template <class U>
    void destroy(U* where) { where->~U(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

template <class T, class U>
inline bool operator==(const GameAllocator<T>&, const GameAllocator<U>&) { return true; }
template <class T, class U>
inline bool operator!=(const GameAllocator<T>&, const GameAllocator<U>&) { return false; }

typedef std::basic_string<char, std::char_traits<char>, GameAllocator<char> > GameString;
// A vector of strings (begin, end, capacity end).
struct GameStringList {
    GameString* first;
    GameString* last;
    GameString* end;
};

// Destroys every string and frees the block.
void std_vector_Tidy(GameStringList* list) {
    if (list->first) {
        GameString* last = list->last;
        for (GameString* string = list->first; string != last; ++string) {
            string->~GameString();
        }
        FreeDefaultAlignedAllocation(list->first);
        list->first = 0;
        list->last = 0;
        list->end = 0;
    }
}
}   // namespace f4m_14148f020

// @f4 0x14148f090
// std::vector<Json::PathArgument,std::allocator<Json::PathArgument> >::_Tidy   vector:1535
namespace f4m_14148f0a0 {
// src: RTTI / modding community -- an array of short-string elements with
// a heap fallback for long strings; this is its destructor.

void FreeDefaultAlignedAllocation(void* ptr);

struct StringElement {
    union {
        void* data;
        char inlineBuffer[8];
    };
    uint64_t unk08;
    uint64_t length;
    uint64_t capacity;
    uint64_t unk20;
};

struct StringArray {
    StringElement* first;
    StringElement* last;
    void* unk10;
};

void std_vector_Tidy_2(StringArray* array)
{
    StringElement* item = array->first;
    if (!item)
        return;

    StringElement* const end = array->last;
    for (; item != end; ++item) {
        if (item->capacity >= 0x10)
            FreeDefaultAlignedAllocation(item->data);
        item->capacity = 0xf;
        item->length = 0;
        item->inlineBuffer[0] = 0;
    }

    FreeDefaultAlignedAllocation(array->first);
    array->first = nullptr;
    array->last = nullptr;
    array->unk10 = nullptr;
}
}   // namespace f4m_14148f0a0

// @f4 0x14148f1d0
// std::deque<Json::Value *,std::allocator<Json::Value *> >::_Xlen   deque:1792
namespace f4m_14148f1e0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), first instantiation.
void std_deque_Xlen()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace f4m_14148f1e0

// @f4 0x14148f1f0
// std::deque<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> >::_Xlen   deque:1792
namespace f4m_14148f200 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), second instantiation.
void std_deque_Xlen_2()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace f4m_14148f200

// @f4 0x14148f210
// std::deque<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo> >::_Xlen   deque:1792
namespace f4m_14148f220 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), third instantiation.
void std_deque_Xlen_3()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace f4m_14148f220

// @f4 0x14148f230
// std::vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >::_Xlen   vector:1666
namespace f4m_14148f240 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f240

// @f4 0x14148f250
// std::vector<Json::OurReader::StructuredError,std::allocator<Json::OurReader::StructuredError> >::_Xlen   vector:1666
namespace f4m_14148f260 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f260

// @f4 0x14148f270
// std::vector<Json::Reader::StructuredError,std::allocator<Json::Reader::StructuredError> >::_Xlen   vector:1666
namespace f4m_14148f280 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f280

// @f4 0x14148f290
// std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Xlen   vector:1666
namespace f4m_14148f2a0 {
// std_vector_Xlen_4: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_4()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f2a0

// @f4 0x14148f2b0
// std::vector<Json::PathArgument,std::allocator<Json::PathArgument> >::_Xlen   vector:1666
namespace f4m_14148f2c0 {
// std_vector_Xlen_5: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_5()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14148f2c0

// @f4 0x14148f6a0
// Json::Reader::addErrorAndRecover   jsoncpp.cpp:967
namespace f4m_14148f6b0 {
struct Entry_14148f6b0 {
    uint32_t id;
    uint8_t rest[0x1c];
};

struct Queue_14148f6b0 {
    uint8_t pad0[0x28];
    uint8_t list[0x20];     // 0x28
    int32_t cursor;         // 0x48

    bool Json_Reader_addErrorAndRecover(void* a, void* b, uint32_t target);
};

void Json_Reader_addError(Queue_14148f6b0* q, void* a, void* b, int zero);
bool Json_Reader_readToken(Queue_14148f6b0* q, Entry_14148f6b0* out);
void std_deque_resize(void* list, int64_t index);

bool Queue_14148f6b0::Json_Reader_addErrorAndRecover(void* a, void* b, uint32_t target)
{
    Json_Reader_addError(this, a, b, 0);
    int64_t index = cursor;
    Entry_14148f6b0 value;
    do {
        if (!Json_Reader_readToken(this, &value))
            std_deque_resize(list, index);
    } while (value.id != target && value.id != 0);
    std_deque_resize(list, index);
    return false;
}
}   // namespace f4m_14148f6b0

// @f4 0x14148f750
// std::_Wrap_alloc<std::allocator<Json::Value * *> >::allocate   xmemory0:875
namespace f4m_14148f760 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_allocate(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f760

// @f4 0x14148f790
// std::_Wrap_alloc<std::allocator<Json::OurReader::ErrorInfo *> >::allocate   xmemory0:875
namespace f4m_14148f7a0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_allocate_2(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f7a0

// @f4 0x14148f7d0
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *> >::allocate   xmemory0:875
namespace f4m_14148f7e0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_allocate_3(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f7e0

// @f4 0x14148f810
// std::_Wrap_alloc<std::allocator<Json::Value *> >::allocate   xmemory0:875
namespace f4m_14148f820 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_allocate_4(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f820

// @f4 0x14148f850
// std::_Wrap_alloc<std::allocator<Json::PathArgument const *> >::allocate   xmemory0:875
namespace f4m_14148f860 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_allocate_5(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148f860

// @f4 0x14148f890
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> > >::allocate   xmemory0:875
namespace f4m_14148f8a0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 88-byte element
struct Element_14148f8a0 {
    char data[88];
};

// src: reasoned (std::_Allocate<T> for a 88-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f8a0* std_Wrap_alloc_allocate_6(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f8a0) < count || (p = op_new(count * sizeof(Element_14148f8a0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f8a0*>(p);
}
}   // namespace f4m_14148f8a0

// @f4 0x14148f8d0
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> > >::allocate   xmemory0:875
namespace f4m_14148f8e0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148f8e0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f8e0* std_Wrap_alloc_allocate_7(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f8e0) < count || (p = op_new(count * sizeof(Element_14148f8e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f8e0*>(p);
}
}   // namespace f4m_14148f8e0

// @f4 0x14148f910
// std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >::allocate   xmemory0:875
namespace f4m_14148f920 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148f920 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f920* std_Wrap_alloc_allocate_8(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f920) < count || (p = op_new(count * sizeof(Element_14148f920))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f920*>(p);
}
}   // namespace f4m_14148f920

// @f4 0x14148f950
// std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> >::allocate   xmemory0:875
namespace f4m_14148f960 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148f960 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f960* std_Wrap_alloc_allocate_9(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f960) < count || (p = op_new(count * sizeof(Element_14148f960))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f960*>(p);
}
}   // namespace f4m_14148f960

// @f4 0x14148f990
// std::_Wrap_alloc<std::allocator<std::_Container_proxy> >::allocate   xmemory0:875
namespace f4m_14148f9a0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element_14148f9a0 {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f9a0* std_Wrap_alloc_allocate_10(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f9a0) < count || (p = op_new(count * sizeof(Element_14148f9a0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f9a0*>(p);
}
}   // namespace f4m_14148f9a0

// @f4 0x14148f9d0
// std::_Wrap_alloc<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::allocate   xmemory0:875
namespace f4m_14148f9e0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element_14148f9e0 {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148f9e0* std_Wrap_alloc_allocate_11(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148f9e0) < count || (p = op_new(count * sizeof(Element_14148f9e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148f9e0*>(p);
}
}   // namespace f4m_14148f9e0

// @f4 0x14148fa10
// std::_Wrap_alloc<std::allocator<Json::OurReader::ErrorInfo> >::allocate   xmemory0:875
namespace f4m_14148fa20 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fa20 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fa20* std_Wrap_alloc_allocate_12(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fa20) < count || (p = op_new(count * sizeof(Element_14148fa20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fa20*>(p);
}
}   // namespace f4m_14148fa20

// @f4 0x14148fa50
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> >::allocate   xmemory0:875
namespace f4m_14148fa60 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fa60 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fa60* std_Wrap_alloc_allocate_13(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fa60) < count || (p = op_new(count * sizeof(Element_14148fa60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fa60*>(p);
}
}   // namespace f4m_14148fa60

// @f4 0x14148fa90
// std::_Wrap_alloc<std::allocator<Json::PathArgument> >::allocate   xmemory0:875
namespace f4m_14148faa0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element_14148faa0 {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148faa0* std_Wrap_alloc_allocate_14(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148faa0) < count || (p = op_new(count * sizeof(Element_14148faa0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148faa0*>(p);
}
}   // namespace f4m_14148faa0

// @f4 0x14148fad0
// std::allocator<Json::Value * *>::allocate   xmemory0:590
namespace f4m_14148fae0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_allocate(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fae0

// @f4 0x14148fb10
// std::allocator<Json::OurReader::ErrorInfo *>::allocate   xmemory0:590
namespace f4m_14148fb20 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_allocate_2(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fb20

// @f4 0x14148fb50
// std::allocator<Json::Reader::ErrorInfo *>::allocate   xmemory0:590
namespace f4m_14148fb60 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_allocate_3(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fb60

// @f4 0x14148fb90
// std::allocator<Json::Value *>::allocate   xmemory0:590
namespace f4m_14148fba0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_allocate_4(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fba0

// @f4 0x14148fbd0
// std::allocator<Json::PathArgument const *>::allocate   xmemory0:590
namespace f4m_14148fbe0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_allocate_5(void* apThis, unsigned __int64 auiCount)
{
	void* pMemory = 0;
	if (auiCount == 0)
		;
	else if (0x1fffffffffffffff < auiCount || (pMemory = AllocateDefaultAlignedBytes(auiCount * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace f4m_14148fbe0

// @f4 0x14148fc10
// std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> >::allocate   xmemory0:590
namespace f4m_14148fc20 {
void* AllocateDefaultAlignedBytes(size_t size); // the engine's default allocator

// src: reasoned (an 88-byte element)
struct Element_14148fc20
{
    uint8_t data[0x58];
};

// src: reasoned (an STL allocator on the engine heap)
struct Allocator_14148fc20
{
    Element_14148fc20* std_allocator_allocate_6(size_t count);
};

// allocate(count): room for count elements; throws bad_alloc on overflow or failure.
Element_14148fc20* Allocator_14148fc20::std_allocator_allocate_6(size_t count)
{
    void* memory = NULL;
    if (count != 0)
    {
        if ((size_t)-1 / sizeof(Element_14148fc20) < count ||
            (memory = AllocateDefaultAlignedBytes(count * sizeof(Element_14148fc20))) == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    return static_cast<Element_14148fc20*>(memory);
}
}   // namespace f4m_14148fc20

// @f4 0x14148fc50
// std::allocator<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> >::allocate   xmemory0:590
namespace f4m_14148fc60 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fc60 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fc60* std_allocator_allocate_7(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fc60) < count || (p = op_new(count * sizeof(Element_14148fc60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fc60*>(p);
}
}   // namespace f4m_14148fc60

// @f4 0x14148fc90
// std::allocator<Json::OurReader::StructuredError>::allocate   xmemory0:590
namespace f4m_14148fca0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148fca0 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fca0* std_allocator_allocate_8(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fca0) < count || (p = op_new(count * sizeof(Element_14148fca0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fca0*>(p);
}
}   // namespace f4m_14148fca0

// @f4 0x14148fcd0
// std::allocator<Json::Reader::StructuredError>::allocate   xmemory0:590
namespace f4m_14148fce0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_14148fce0 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fce0* std_allocator_allocate_9(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fce0) < count || (p = op_new(count * sizeof(Element_14148fce0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fce0*>(p);
}
}   // namespace f4m_14148fce0

// @f4 0x14148fd10
// std::allocator<std::_Container_proxy>::allocate   xmemory0:590
namespace f4m_14148fd20 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element_14148fd20 {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fd20* std_allocator_allocate_10(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fd20) < count || (p = op_new(count * sizeof(Element_14148fd20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fd20*>(p);
}
}   // namespace f4m_14148fd20

// @f4 0x14148fd50
// std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::allocate   xmemory0:590
namespace f4m_14148fd60 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element_14148fd60 {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fd60* std_allocator_allocate_11(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fd60) < count || (p = op_new(count * sizeof(Element_14148fd60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fd60*>(p);
}
}   // namespace f4m_14148fd60

// @f4 0x14148fd90
// std::allocator<Json::OurReader::ErrorInfo>::allocate   xmemory0:590
namespace f4m_14148fda0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fda0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fda0* std_allocator_allocate_12(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fda0) < count || (p = op_new(count * sizeof(Element_14148fda0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fda0*>(p);
}
}   // namespace f4m_14148fda0

// @f4 0x14148fdd0
// std::allocator<Json::Reader::ErrorInfo>::allocate   xmemory0:590
namespace f4m_14148fde0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_14148fde0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fde0* std_allocator_allocate_13(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fde0) < count || (p = op_new(count * sizeof(Element_14148fde0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fde0*>(p);
}
}   // namespace f4m_14148fde0

// @f4 0x14148fe10
// std::allocator<Json::PathArgument>::allocate   xmemory0:590
namespace f4m_14148fe20 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element_14148fe20 {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_14148fe20* std_allocator_allocate_14(void* allocator, unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_14148fe20) < count || (p = op_new(count * sizeof(Element_14148fe20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_14148fe20*>(p);
}
}   // namespace f4m_14148fe20
