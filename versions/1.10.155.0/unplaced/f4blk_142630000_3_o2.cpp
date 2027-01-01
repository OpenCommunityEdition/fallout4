#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <stdexcept>
#include <intrin.h>


// 1.10.163: 0x142633350
namespace f4m_142633350 {
typedef void (*FreeFn)(void*);
extern FreeFn DAT_1465a34c0;

struct FixedVectorHeader {
    void* m_first;
    void* m_last;
    void* m_end;
    unsigned __int64 m_size;
};

// src: reasoned
void FUN_142633350(FixedVectorHeader* aVector)
{
    if (aVector != nullptr) {
        void* first = aVector->m_first;
        if (first != aVector->m_last) {
            aVector->m_last = first;
        }
        aVector->m_size = 0;
        if (first != nullptr) {
            DAT_1465a34c0(first);
            aVector->m_first = nullptr;
            aVector->m_last = nullptr;
            aVector->m_end = nullptr;
        }
        DAT_1465a34c0(aVector);
    }
}
}   // namespace f4m_142633350

// 1.10.163: 0x1426333a0
namespace f4m_1426333a0 {
typedef void (*DataReleaser)(void* data);

extern "C" DataReleaser DAT_1465a34c0;

struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

void FUN_1426333a0(ArrayBuffer* object)
{
    if (object == NULL)
        return;
    void* data = object->data;
    if (data != object->end)
        object->end = data;
    object->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        object->data = NULL;
        object->end = NULL;
        object->capacity = NULL;
    }
    DAT_1465a34c0(object);
}
}   // namespace f4m_1426333a0
