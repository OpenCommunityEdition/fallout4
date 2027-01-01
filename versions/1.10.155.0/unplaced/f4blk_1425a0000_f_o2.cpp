#include "f4_common.h"
#include <new>
#include <stdint.h>


// 1.10.163: 0x1425af1e0
namespace f4m_1425af1e0 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425af1e0(Element_1425af1e0* begin, Element_1425af1e0* end)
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
}   // namespace f4m_1425af1e0

// 1.10.163: 0x1425af230
namespace f4m_1425af230 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425af230(Element_1425af1e0* begin, Element_1425af1e0* end)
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
}   // namespace f4m_1425af230

// 1.10.163: 0x1425af980
namespace f4m_1425af980 {
void FUN_1425ec3a0();

void FUN_1425af980(void)
{
    FUN_1425ec3a0();
    return;
}
}   // namespace f4m_1425af980

// 1.10.163: 0x1425af990
namespace f4m_1425af990 {
void FUN_1425b0d40();

void FUN_1425af990(void)
{
    FUN_1425b0d40();
    return;
}
}   // namespace f4m_1425af990
