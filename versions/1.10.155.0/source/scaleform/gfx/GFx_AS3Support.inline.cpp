// The inline functions and templates of headers that the original's compiler wrote out for GFx_AS3Support.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) AbcDataBuffer; } } }
namespace Scaleform { class __declspec(dllexport) StringDH; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) AS3Support; } }

#include "scaleform/gfx/as3/as3_abcdatabuffer.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/gfx_as3support.h"
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"
#include "scaleform/render/text/text_core.h"

template Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::Ptr(Scaleform::Ptr<Scaleform::GFx::ASIMEManager> &);
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::Ptr(Scaleform::GFx::ASIMEManager &);
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::Ptr(Scaleform::GFx::ASMovieRootBase &);
template Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASStringManager>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::Ptr(Scaleform::GFx::AS3::AbcDataBuffer &);
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer, 263>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::MemoryContext, 2>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 263>::RefCountBaseStatImpl();
template Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASStringManager>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer, 263>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::MemoryContext, 2>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 263>::~RefCountBaseStatImpl();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 324>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 327>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 328>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 513>::operator new(unsigned __int64);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 263>::operator delete(void *);
template Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector> const & Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::operator=(Scaleform::GFx::AS3::ASRefCountCollector &);
template Scaleform::Ptr<Scaleform::GFx::ASStringManager> const & Scaleform::Ptr<Scaleform::GFx::ASStringManager>::operator=(Scaleform::GFx::ASStringManager &);
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer> const & Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::operator=(Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer> const &);
template Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::operator Scaleform::GFx::AS3::AbcDataBuffer *() const;

#ifdef BETAVERSION
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::~Ptr();
#endif
