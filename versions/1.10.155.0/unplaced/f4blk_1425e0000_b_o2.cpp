#include "f4_common.h"
#include <vector>
#include <new>


// 1.10.163: 0x1425ebb40
namespace f4m_1425ebb40 {
struct Element_1425ebb40 {
    void* ptr;
    void (*deleter)(void*);
};

extern "C" Element_1425ebb40* FUN_1425ebb40(Element_1425ebb40* first, Element_1425ebb40* last, Element_1425ebb40* dest)
{
    if (first != last) {
        do {
            void (*tmpDeleter)(void*) = dest->deleter;
            dest->deleter = first->deleter;
            first->deleter = tmpDeleter;

            void* tmpPtr = dest->ptr;
            dest->ptr = first->ptr;
            first->ptr = tmpPtr;

            void (*deleter)(void*) = first->deleter;
            if (deleter != nullptr) {
                deleter(first->ptr);
            }
            first->ptr = nullptr;

            first += 1;
            dest += 1;
        } while (first != last);
    }

    return dest;
}
}   // namespace f4m_1425ebb40
