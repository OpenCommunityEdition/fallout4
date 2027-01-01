#include "f4_common.h"


// @f4 0x1426d6b40
// ?CopyStaticToDynamic@?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426d6b50 {
// src: vector reserve diagnostic and fixed-vector storage layout
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*); }
extern void (*DAT_1465a34c0)(void*);
struct Buffer {
    char* first;
    char* last;
    char* limit;
    ~Buffer() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};
struct Record {
    Buffer firstBuffer;
    char firstInline[0x58];
    Buffer secondBuffer;
    char recordData[0x138];
};
struct RecordVector {
    Record* first;
    Record* last;
    Record* limit;
    size_t localCount;
    Record local[1];
    void std_vector_Reallocate(size_t count);
    void std_vector_push_back(Record& record);
    void impl_FixedVector_CopyStaticToDynamic(size_t capacity);
};
void RecordVector::impl_FixedVector_CopyStaticToDynamic(size_t capacity) {
    if (static_cast<size_t>(limit - first) < capacity) {
        if (capacity > size_t(-1) / sizeof(Record))
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(capacity);
    }
    for (size_t i = 0; i < localCount; ++i)
        std_vector_push_back(local[i]);
    for (size_t i = 0; i < localCount; ++i)
        local[i].~Record();
}
}   // namespace f4m_1426d6b50
