#include "f4_common.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x1423f2f50
// Scaleform::Render::TreeText::SetBackgroundColor   render_treetext.cpp:565
namespace f4m_1423f2f60 {
void Render_TreeText_SetBackgroundColor(void* block, uint32_t value);

// Forwards the value pointed to by the second argument to the block handler.
void Render_TreeText_SetBackgroundColor_2(void* block, uint32_t* value)
{
    Render_TreeText_SetBackgroundColor(block, *value);
}
}   // namespace f4m_1423f2f60

// @f4 0x1423f2ff0
// Scaleform::Render::TreeText::SetBorderColor   render_treetext.cpp:538
namespace f4m_1423f3000 {
extern void Render_TreeText_SetBorderColor(void* context, unsigned int value);
void Render_TreeText_SetBorderColor_2(void* context, const unsigned int* value)
{
    Render_TreeText_SetBorderColor(context, *value);
}
}   // namespace f4m_1423f3000
