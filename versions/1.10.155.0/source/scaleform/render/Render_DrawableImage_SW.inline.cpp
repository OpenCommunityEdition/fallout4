// The inline functions and templates of headers that the original's compiler wrote out for Render_DrawableImage_SW.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_types2d.h"

template unsigned char Scaleform::Alg::Lerp<unsigned char, float>(unsigned char, unsigned char, float);
template Scaleform::Array<Scaleform::Render::Point<long>, 2, Scaleform::ArrayDefaultPolicy>::Array<Scaleform::Render::Point<long>, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::Render::Rect<long>::Rect(Scaleform::Render::Point<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>();
template bool Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator!=(Scaleform::Render::DrawableImage *) const;
template Scaleform::Render::Point<long> const Scaleform::Render::Point<long>::operator-(Scaleform::Render::Point<long> const &) const;
template long Scaleform::Render::Rect<long>::Area() const;
template long Scaleform::Render::Size<long>::Area() const;
template Scaleform::Render::Point<long> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::Render::Point<long> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::Back();
template void Scaleform::ConstructorMov<Scaleform::Render::Point<long>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<long>>::Construct(void *, Scaleform::Render::Point<long> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<long>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<long>>::Destruct(Scaleform::Render::Point<long> *);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<long>>::DestructArray(Scaleform::Render::Point<long> *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template bool Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::IsEmpty() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::Point<long>>::IsMovable();
template Scaleform::Render::Rect<long> & Scaleform::Render::Rect<long>::Offset(Scaleform::Render::Point<long> const &);
template Scaleform::Render::Rect<long> & Scaleform::Render::Rect<long>::Offset(long, long);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::Point<long> const &);
template void Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Point<long> const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Point<long>, Scaleform::AllocatorGH<Scaleform::Render::Point<long>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::Rect<long>::SetRect(Scaleform::Render::Point<long> const &, Scaleform::Render::Point<long> const &);
