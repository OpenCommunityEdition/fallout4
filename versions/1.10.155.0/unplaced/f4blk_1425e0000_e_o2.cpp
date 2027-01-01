#include "f4_common.h"
#include <memory>
#include <new>
#include <stdarg.h>
#include <stdint.h>
#include <type_traits>
#include <cstdint>
#include <string.h>


// 1.10.163: 0x1425eef10
namespace f4m_1425eef10 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425eef10(Element_1425af1e0* begin, Element_1425af1e0* end)
{
    if (begin == end) {
        return;
    }
    Element_1425af1e0* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_1425eef10

// 1.10.163: 0x1425eef60
namespace f4m_1425eef60 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425eef60(Element_1425af1e0* begin, Element_1425af1e0* end)
{
    if (begin == end) {
        return;
    }
    Element_1425af1e0* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_1425eef60
