#include "f4_common.h"
#include <new>
#include <memory>
#include <vector>


// 1.10.163: 0x142693f80
namespace f4m_142693f80 {
// A 0x448-byte element; FUN_142693960 is its per-element operation.
struct Element142693f80 {
    char data[0x448];
};
void FUN_142693960(Element142693f80* element);

struct ElementSet142693f80 {
    char pad00[0x18];
    uint64_t count;               // 18
    Element142693f80 elements[1]; // 20

    void FUN_142693f80();
};

// Apply FUN_142693960 to every element.
void ElementSet142693f80::FUN_142693f80()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        FUN_142693960(&elements[i]);
    }
}
}   // namespace f4m_142693f80

// 1.10.163: 0x142693fd0
namespace f4m_142693fd0 {
// A vector of pointers, laid out and behaving as the standard vector of this compiler's library; its two growing
// functions are out of line in the game.
struct PointerVector {
    void FUN_142626b60(size_t count);
    void FUN_142626cf0(size_t count);

    size_t capacity() const { return end - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(void*); }
    bool Inside(void* const* item) const { return item < last && first <= item; }

    void reserve(size_t count)
    {
        if (capacity() < count) {
            if (max_size() < count) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(count);
        }
    }

    void push_back(void* const& value)
    {
        if (Inside(&value)) {
            size_t index = &value - first;
            if (last == end) {
                FUN_142626cf0(1);
            }
            new (last) void*(first[index]);
            ++last;
        } else {
            if (last == end) {
                FUN_142626cf0(1);
            }
            new (last) void*(value);
            ++last;
        }
    }

    void** first;
    void** last;
    void** end;
};

// A list that keeps its first pointers inside itself and can move them into a vector.
struct SmallPointerList {
    void FUN_142693fd0(size_t capacity);

    PointerVector vector;
    size_t inlineCount;
    void* inlineItems[1];  // the first of the inline pointers; how many there is room for is not known
};

// Moves to vector storage: reserves room for the given number of pointers and appends the inline ones.
void SmallPointerList::FUN_142693fd0(size_t capacity)
{
    vector.reserve(capacity);
    for (size_t i = 0; i < inlineCount; ++i) {
        vector.push_back(inlineItems[i]);
    }
}
}   // namespace f4m_142693fd0
