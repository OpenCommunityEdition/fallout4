#include "f4_common.h"
#include <new>
#include <memory>
#include <windows.h>
#include <intrin.h>
#include <vector>


// 1.10.163: 0x1425ef250
namespace f4m_1425ef250 {
struct Element_1425ebb40 {
    void* ptr;
    void (*deleter)(void*);
};

extern "C" Element_1425ebb40* FUN_1425ef250(Element_1425ebb40* first, Element_1425ebb40* last, Element_1425ebb40* dest)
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
}   // namespace f4m_1425ef250

// 1.10.163: 0x1425ef2e0
namespace f4m_1425ef2e0 {
struct BnetFixedString
{
    uint64_t reserved;
    uint64_t length;
    char data[256];
};

struct BNetErrorResult
{
    uint64_t identifier;
    BnetFixedString text;
};

extern void FUN_14257a330(BnetFixedString* destination, const char* text, uint64_t length);

// std::_Move over BNetErrorResult objects // src: PDB 1.10.155
BNetErrorResult* FUN_1425ef2e0(BNetErrorResult* first, BNetErrorResult* last, BNetErrorResult* result)
{
    for (; first != last; ++result, ++first)
    {
        BnetFixedString* source = &first->text;
        BnetFixedString* destination = &result->text;
        result->identifier = first->identifier;
        destination->length = 0;
        destination->data[0] = 0;
        FUN_14257a330(destination, source->data, source->length);
        source->length = 0;
        source->data[0] = 0;
    }
    return result;
}
}   // namespace f4m_1425ef2e0
