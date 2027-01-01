// The inline functions and templates of headers that the original's compiler wrote out for hclScratchBufferDefinitionReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclScratchBufferDefinition;
class __declspec(dllexport) hclBufferDefinition;
struct __declspec(dllexport) hclBufferLayout;

#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbufferdefinition.h"
#include <new>
#include "havok/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hclBufferLayout::SlotFlags, unsigned char>::hkEnum();
template hkEnum<hclBufferLayout::TriangleFormat, unsigned char>::hkEnum();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hclBufferLayout::BufferElement(); }
void EmitCall2(void *p) { ::new (p) hclBufferLayout::Slot(); }
#pragma inline_depth()
