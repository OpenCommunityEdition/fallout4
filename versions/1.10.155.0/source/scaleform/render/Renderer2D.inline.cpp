// The inline functions and templates of headers that the original's compiler wrote out for Renderer2D.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }

#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/renderer2d.h"
#include "scaleform/render/renderer2dimpl.h"

template Scaleform::RefCountBase<Scaleform::Render::Renderer2D, 65>::RefCountBase<Scaleform::Render::Renderer2D, 65>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>();
template Scaleform::RefCountBase<Scaleform::Render::Renderer2D, 65>::~RefCountBase<Scaleform::Render::Renderer2D, 65>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::~RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>();
template void * Scaleform::NewOverrideBase<65>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::operator delete(void *);
template Scaleform::Render::HAL * Scaleform::Ptr<Scaleform::Render::HAL>::operator->() const;
