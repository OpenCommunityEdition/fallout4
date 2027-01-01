// The inline functions and templates of headers that the original's compiler wrote out for GFx_Shape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) PathAllocator; } }

#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_treeshape.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<unsigned char * (Scaleform::GFx::PathAllocator::Page::*)(unsigned int), &Scaleform::GFx::PathAllocator::Page::GetBufferPtr>;
template struct Emit<unsigned char * (Scaleform::GFx::PathAllocator::Page::*)(), &Scaleform::GFx::PathAllocator::Page::GetBufferPtr>;
template Scaleform::Render::TreeShape * Scaleform::Ptr<Scaleform::Render::TreeShape>::GetPtr() const;
