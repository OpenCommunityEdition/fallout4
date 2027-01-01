#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include <intrin.h>

// @f4 0x142418d70
// BSTranslator::AddTranslation   bstranslator.cpp:25
namespace f4m_142418d80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl(void*);

void BSTranslator_AddTranslation(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl(&apArg1->m8);
}
}   // namespace f4m_142418d80

// @f4 0x142418d80
// BSTranslator::GetTranslation   bstranslator.cpp:17
namespace f4m_142418d90 {
struct Inner142418d90;

struct Outer142418d90 {
    void* unk00;
    uint8_t inner[0x8];
};

void BSTScatterTableBase_GetAtImpl(void* inner, void* second, void* first);

// Forwards to the inner object with the two arguments in its order.
void BSTranslator_GetTranslation(Outer142418d90* outer, void* first, void* second)
{
    BSTScatterTableBase_GetAtImpl(outer->inner, second, first);
}
}   // namespace f4m_142418d90
