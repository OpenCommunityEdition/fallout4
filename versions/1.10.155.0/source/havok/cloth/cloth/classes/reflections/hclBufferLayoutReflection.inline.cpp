// The inline functions and templates of headers that the original's compiler wrote out for hclBufferLayoutReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclBufferLayout;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclBufferLayout::BufferElement(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclBufferLayout::Slot(a0); }
#pragma inline_depth()
