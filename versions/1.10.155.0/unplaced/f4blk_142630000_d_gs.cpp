#include "f4_common.h"
#include <vector>


// 1.10.163: 0x14263d430
namespace f4m_14263d430 {
extern const char DAT_142c4bde0[];
extern void (*DAT_1465a34c0)(void* ptr);

struct EntryRecord {
    uint32_t value;
    uint32_t extra;
};

template <class T>
struct BNetAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef BNetAllocator<U> other;
    };

    BNetAllocator() {}
    template <class U>
    BNetAllocator(const BNetAllocator<U>&) {}

    pointer allocate(size_type count);
    void deallocate(pointer ptr, size_type)
    {
        DAT_1465a34c0(ptr);
    }

    void construct(pointer ptr, const T& val) { new (ptr) T(val); }
    void destroy(pointer ptr) { ptr->~T(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

template <size_t BufferSize>
class DynFixedString {
public:
    DynFixedString()
        : heapBuffer(), length(0)
    {
        buffer[0] = '\0';
        heapBuffer.clear();
    }

    const char* CStr() const
    {
        return (heapBuffer.capacity() == 0) ? buffer : &heapBuffer[0];
    }

    std::vector<char, BNetAllocator<char>> heapBuffer;
    size_t length;
    char buffer[BufferSize];
};

struct JsonWriter;
void FUN_1426b5540(JsonWriter* writer);
void FUN_1426b5500(JsonWriter* writer);
void FUN_1426b56e0(JsonWriter* writer, const char* text, bool escape);
DynFixedString<0x20>* FUN_1425e5c50(DynFixedString<0x20>* out, const char* format, ...);

struct JsonWriter {
    JsonWriter()
        : text(), depth(0), needComma(true), compact(true)
    {}

    DynFixedString<500> text;
    uint64_t depth;
    bool needComma;
    bool compact;
};

struct EntryList {
    EntryRecord* items;
    size_t count;

    JsonWriter FUN_14263d430() const;
};

JsonWriter EntryList::FUN_14263d430() const
{
    JsonWriter writer;
    FUN_1426b5540(&writer);

    EntryRecord* current = items;
    EntryRecord* finish = current + count;
    for (; current != finish; ++current) {
        DynFixedString<0x20> formatted;
        DynFixedString<0x20>* result = FUN_1425e5c50(&formatted, DAT_142c4bde0, current->value);
        FUN_1426b56e0(&writer, result->CStr(), false);
    }

    FUN_1426b5500(&writer);
    return writer;
}
}   // namespace f4m_14263d430
