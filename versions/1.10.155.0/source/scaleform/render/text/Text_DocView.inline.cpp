// The inline functions and templates of headers that the original's compiler wrote out for Text_DocView.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_docview.local.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"

template int const Scaleform::Alg::Abs<int>(int);
template unsigned __int64 const Scaleform::Alg::Clamp<unsigned __int64>(unsigned __int64, unsigned __int64, unsigned __int64);
template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2, Scaleform::ArrayDefaultPolicy>, Scaleform::Render::Text::ImageSubstCmp::Comparable, int (*)(Scaleform::Render::Text::DocView::ImageSubstitutor::Element const &, Scaleform::Render::Text::ImageSubstCmp::Comparable const &)>(Scaleform::ArrayLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2, Scaleform::ArrayDefaultPolicy> const &, Scaleform::Render::Text::ImageSubstCmp::Comparable const &, int (*)(Scaleform::Render::Text::DocView::ImageSubstitutor::Element const &, Scaleform::Render::Text::ImageSubstCmp::Comparable const &));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2, Scaleform::ArrayDefaultPolicy>, Scaleform::Render::Text::ImageSubstCmp::Comparable, int (*)(Scaleform::Render::Text::DocView::ImageSubstitutor::Element const &, Scaleform::Render::Text::ImageSubstCmp::Comparable const &)>(Scaleform::ArrayLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, Scaleform::Render::Text::ImageSubstCmp::Comparable const &, int (*)(Scaleform::Render::Text::DocView::ImageSubstitutor::Element const &, Scaleform::Render::Text::ImageSubstCmp::Comparable const &));
template Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>();
template void * Scaleform::NewOverrideBase<74>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::Render::Text::LineBuffer::Line *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::Text::DocView::ImageSubstitutor::Element & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::Text::DocView::ImageSubstitutor::Element const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template unsigned __int64 Scaleform::IdentityHash<Scaleform::Render::Text::TextFormat const *>::operator()(Scaleform::Render::Text::TextFormat const *const &) const;
template Scaleform::Render::Rect<float> const & Scaleform::Render::Rect<float>::operator+=(Scaleform::Render::Point<float> const &);
template void * Scaleform::AllocatorBaseDH<74>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::Construct(void *, Scaleform::Render::Text::DocView::ImageSubstitutor::Element const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::CopyArrayBackward(Scaleform::Render::Text::DocView::ImageSubstitutor::Element *, Scaleform::Render::Text::DocView::ImageSubstitutor::Element const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::CopyArrayForward(Scaleform::Render::Text::DocView::ImageSubstitutor::Element *, Scaleform::Render::Text::DocView::ImageSubstitutor::Element const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::Destruct(Scaleform::Render::Text::DocView::ImageSubstitutor::Element *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::DestructArray(Scaleform::Render::Text::HighlightDesc *, unsigned __int64);
template void Scaleform::AllocatorBaseDH<74>::Free(void *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::Text::DocView::ImageSubstitutor::Element const &);
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::DocView::ImageSubstitutor::Element>::IsMovable();
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::Offset(Scaleform::Render::Point<float> const &);
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::Offset(float, float);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, Scaleform::AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
