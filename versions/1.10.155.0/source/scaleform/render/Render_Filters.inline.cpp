// The inline functions and templates of headers that the original's compiler wrote out for Render_Filters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BevelFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilterImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlowFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ShadowFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheAsBitmapFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ColorMatrixFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DisplacementMapFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Filter; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::Filter>::Ptr(Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter> &);
template Scaleform::Array<Scaleform::Ptr<Scaleform::Render::Filter>, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::Ptr(Scaleform::Render::CacheAsBitmapFilter *);
template Scaleform::Ptr<Scaleform::Render::Filter>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::FilterSet, 2>::RefCountBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::FilterSet, 2>::~RefCountBase();
template Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter> const & Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::operator=(Scaleform::Render::CacheAsBitmapFilter &);
template bool Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::operator==(Scaleform::Render::CacheAsBitmapFilter *) const;
template bool Scaleform::Ptr<Scaleform::Render::Filter>::operator==(Scaleform::Render::Filter *) const;
template Scaleform::Ptr<Scaleform::Render::Filter> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::Filter> const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>, Scaleform::Render::CacheAsBitmapFilter *>;
template Scaleform::Render::CacheAsBitmapFilter * Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter>::operator->() const;
template Scaleform::Render::Filter * Scaleform::Ptr<Scaleform::Render::Filter>::operator->() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::Construct(void *, Scaleform::Ptr<Scaleform::Render::Filter> const &);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::CopyArrayBackward(Scaleform::Ptr<Scaleform::Render::Filter> *, Scaleform::Ptr<Scaleform::Render::Filter> const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::CopyArrayForward(Scaleform::Ptr<Scaleform::Render::Filter> *, Scaleform::Ptr<Scaleform::Render::Filter> const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::Destruct(Scaleform::Ptr<Scaleform::Render::Filter> *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::DestructArray(Scaleform::Ptr<Scaleform::Render::Filter> *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::Render::Filter * Scaleform::Ptr<Scaleform::Render::Filter>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Ptr<Scaleform::Render::Filter> const &);
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Filter>>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::Render::Filter> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::Render::Filter> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Filter>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Filter>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
