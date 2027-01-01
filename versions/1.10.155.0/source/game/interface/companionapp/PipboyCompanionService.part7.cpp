// @f4 0x1409ff5a0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::replace   xstring:1421
#include <string>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class T> class EngineAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef EngineAllocator<U> other; };
    EngineAllocator() {}
    template <class U> EngineAllocator(const EngineAllocator<U> &) {}

    T *allocate(size_t count) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        T *block = static_cast<T *>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(T), 0, false));
        if (!block)
            std::_Xbad_alloc();
        return block;
    }
    void deallocate(T *block, size_t) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};


// src: REASONED from the short-string storage and the engine heap used for growth.
typedef std::basic_string<char, std::char_traits<char>, EngineAllocator<char> > EngineString;
void std_basic_string_Copy(EngineString *, size_t, size_t);

namespace std {
template <> inline void EngineString::_Copy(size_t capacity, size_t oldLength) {
    std_basic_string_Copy(this, capacity, oldLength);
}
}

EngineString &std_basic_string_replace(EngineString *, size_t, size_t, const EngineString &, size_t, size_t);

namespace std {
template <> inline EngineString &EngineString::replace(size_t pos, size_t count, const EngineString &source, size_t start, size_t length) {
    return std_basic_string_replace(this, pos, count, source, start, length);
}
}

template EngineString &EngineString::replace(size_t, size_t, const char *, size_t);
