// The inline functions and templates of headers that the original's compiler wrote out for Text_Highlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) HighlightInfo; } } }
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) HighlightDesc; } } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/text/text_highlight.h"

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy>, unsigned int, int (*)(Scaleform::Render::Text::HighlightDesc const &, unsigned int)>(Scaleform::ArrayLH<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned int const &, int (*)(Scaleform::Render::Text::HighlightDesc const &, unsigned int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy>, unsigned int, int (*)(Scaleform::Render::Text::HighlightDesc const &, unsigned int)>(Scaleform::ArrayLH<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, unsigned int const &, int (*)(Scaleform::Render::Text::HighlightDesc const &, unsigned int));
template Scaleform::Array<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::Render::Text::HighlightDesc & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::Text::HighlightDesc & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::Text::HighlightDesc const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::Construct(void *, Scaleform::Render::Text::HighlightDesc const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::CopyArrayBackward(Scaleform::Render::Text::HighlightDesc *, Scaleform::Render::Text::HighlightDesc const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::CopyArrayForward(Scaleform::Render::Text::HighlightDesc *, Scaleform::Render::Text::HighlightDesc const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::Destruct(Scaleform::Render::Text::HighlightDesc *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::Text::HighlightDesc const &);
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::HighlightDesc>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::Text::HighlightDesc const &);
template void Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Text::HighlightDesc const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorGH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::HighlightDesc, Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
