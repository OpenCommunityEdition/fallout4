#include "f4_common.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x1423f17e0
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scalefor
namespace f4m_1423f17f0 {
// Scaleform copy constructor: calls base ctor, sets vftable, returns this // src: PDB 1.10.155

struct TreeNode_NodeData { // src: PDB 1.10.155
    void *vftable;
};

void *TreeNode_NodeData_ctor(void *thisptr, const void *that); // TreeNode::NodeData::NodeData // src: PDB 1.10.155

extern const unsigned char DAT_142f0f850[];

void *ContextImpl_ContextData_ImplMixin_ctor(void *thisptr, const void *that) { // ContextData_ImplMixin copy ctor // src: PDB 1.10.155
    TreeNode_NodeData_ctor(thisptr, that);
    *(void **)thisptr = (void *)&DAT_142f0f850;
    return thisptr;
}
}   // namespace f4m_1423f17f0

// @f4 0x1423f1930
// Scaleform::Render::TreeText::NodeData::NodeData
namespace f4m_1423f1940 {
// A reference-counted object: the base subobject, two smart pointers and a flag.
// src: reasoned name
struct RefCountedThing {
    void** m_pVtable;           // 0x00
    uint8_t m_pad08[0x88];      // 0x08
    void* m_pRef90;             // 0x90
    void* m_pRef98;             // 0x98
    uint8_t m_bFlagA0;          // 0xa0
};

// Copies the base subobject.  src: traced callee
extern "C" void TreeNode_NodeData_ctor(void* self, const void* other);

// Takes a reference on the object.  src: traced callee
extern "C" void Scaleform_RefCountImpl_AddRef(void* object);

// The vtable of the copy.  src: RTTI
extern "C" char DAT_142f0f8a0[];

// Copies the object, keeping references on the two smart pointers.
// src: reasoned name
RefCountedThing* TreeText_NodeData_ctor_2(RefCountedThing* self, const RefCountedThing* other)
{
    TreeNode_NodeData_ctor(self, other);
    self->m_pVtable = (void**)DAT_142f0f8a0;

    if (other->m_pRef90)
        Scaleform_RefCountImpl_AddRef(other->m_pRef90);
    self->m_pRef90 = other->m_pRef90;

    if (other->m_pRef98)
        Scaleform_RefCountImpl_AddRef(other->m_pRef98);
    self->m_pRef98 = other->m_pRef98;

    self->m_bFlagA0 = other->m_bFlagA0;
    return self;
}
}   // namespace f4m_1423f1940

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
