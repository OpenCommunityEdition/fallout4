// The inline functions and templates of headers that the original's compiler wrote out for GFx_DisplayObjContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayList; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjectBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjContainer; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) InteractiveObject; } }

#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_ampinterface.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>::Ptr(Scaleform::AmpMovieObjectDesc &);
template Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>::Ptr(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> const &);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::GFx::FontManager> const & Scaleform::Ptr<Scaleform::GFx::FontManager>::operator=(Scaleform::GFx::FontManager &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontManagerStates>, Scaleform::GFx::FontManagerStates *>;
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>>::Construct(void *, Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> const &);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>>::Destruct(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> const &);
template void Scaleform::List<Scaleform::GFx::MovieDefRootNode, Scaleform::GFx::MovieDefRootNode>::PushFront(Scaleform::GFx::MovieDefRootNode *);
template void Scaleform::List<Scaleform::GFx::MovieDefRootNode, Scaleform::GFx::MovieDefRootNode>::Remove(Scaleform::GFx::MovieDefRootNode *);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
