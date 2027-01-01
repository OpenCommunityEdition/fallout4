// The inline functions and templates of headers that the original's compiler wrote out for GFx_ResourceHandle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { struct __declspec(dllexport) ResourceBindData; } }

#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/kernel/sf_allocator.h"

template Scaleform::GFx::ResourceBindData * Scaleform::Construct<Scaleform::GFx::ResourceBindData>(void *);
template void Scaleform::ConstructArray<Scaleform::GFx::ResourceBindData>(void *, unsigned __int64);
template void Scaleform::DestructArray<Scaleform::GFx::ResourceBindData>(Scaleform::GFx::ResourceBindData *, unsigned __int64);
