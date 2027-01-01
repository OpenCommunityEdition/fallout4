// The inline functions and templates of headers that the original's compiler wrote out for Render_DrawableImage_HW.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2D; } }

#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/renderer2d.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<Scaleform::Render::Size<long>, Scaleform::Render::Size<float>>;
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::Ptr(Scaleform::Render::FilterPrimitive &);
template Scaleform::Render::Size<float>::Size();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 67>::operator new(unsigned __int64);
template Scaleform::Render::Size<float> const Scaleform::Render::Size<float>::operator-(Scaleform::Render::Size<float> const &) const;
template Scaleform::Render::Size<float> const Scaleform::Render::Size<float>::operator/(float) const;
template Scaleform::Render::Size<long> Scaleform::Render::Rect<long>::GetSize() const;
template void Scaleform::Render::Size<float>::SetHeight(float);
template void Scaleform::Render::Size<float>::SetWidth(float);
