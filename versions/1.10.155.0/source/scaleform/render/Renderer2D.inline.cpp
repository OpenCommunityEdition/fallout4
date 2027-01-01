// The inline functions and templates of headers that the original's compiler wrote out for Renderer2D.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }

#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/renderer2d.h"
#include "scaleform/render/renderer2dimpl.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::RefCountBase<Scaleform::Render::Renderer2D, 65>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::RefCountBaseStatImpl();
template Scaleform::RefCountBase<Scaleform::Render::Renderer2D, 65>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::~RefCountBaseStatImpl();
template void * Scaleform::NewOverrideBase<65>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::operator delete(void *);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::GlyphCache>, Scaleform::Render::GlyphCache *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::HAL>, Scaleform::Render::HAL *>;
template Scaleform::Render::HAL * Scaleform::Ptr<Scaleform::Render::HAL>::operator->() const;
