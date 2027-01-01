#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1423e7900
// Scaleform::Render::Text::HighlighterPosIterator::operator++   text_highlight.cpp:546
namespace f4m_1423e7910 {
extern "C" {
    extern void Text_HighlighterPosIterator_InitCurDesc(void* rcx);
}

struct FUN_1423e7910_Object
{
    uint8_t unk00[0x8];
    void* ptr;
    void* end;
};

extern "C" void Text_HighlighterPosIterator_op_increment(FUN_1423e7910_Object* self)
{
    void* current = self->ptr;
    if (current < self->end)
    {
        void* next = (void*)((uintptr_t)current + 1);
        self->ptr = next;
        Text_HighlighterPosIterator_InitCurDesc(self);
    }
}
}   // namespace f4m_1423e7910
