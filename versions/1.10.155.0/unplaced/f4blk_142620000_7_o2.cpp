#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <xmemory>
#include <stdint.h>
#include <vector>
#include <string.h>


// 1.10.163: 0x142627130
namespace f4m_142627130 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142627130 {
    void* a;
    void* b;
    void* c;
    char pad[0x68 - 0x18];
};

struct Vec_142627130 {
    Elem_142627130* first;
    Elem_142627130* last;

    void FUN_142627130();
};

void Vec_142627130::FUN_142627130()
{
    Elem_142627130* end = last;
    Elem_142627130* it = first;
    if (it != end) {
        for (; it != end; ++it) {
            if (it && it->a) {
                DAT_1465a34c0(it->a);
                it->a = 0;
                it->b = 0;
                it->c = 0;
            }
        }
        last = first;
        return;
    }
    last = it;
}
}   // namespace f4m_142627130
