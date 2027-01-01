// The inline functions and templates of headers that the original's compiler wrote out for Text_StyleSheet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) Style; } } }

#include "scaleform/gfx/text/text_stylesheet.h"
#include "scaleform/gfx/text/text_stylesheet.local.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/text/text_styledtext.h"

template Scaleform::Array<Scaleform::Render::Text::Style *, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::Array<Scaleform::GFx::Text::CSSToken<wchar_t>, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::Render::Text::Style *const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::GFx::Text::CSSToken<wchar_t> const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template unsigned __int64 Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey>::operator()(Scaleform::GFx::Text::StyleKey const &) const;
template void * Scaleform::AllocatorBaseLH<325>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::Construct(void *, Scaleform::Render::Text::Style *const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::Text::CSSToken<wchar_t>>::Construct(void *, Scaleform::GFx::Text::CSSToken<wchar_t> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::Destruct(Scaleform::Render::Text::Style **);
template void Scaleform::ConstructorMov<Scaleform::GFx::Text::CSSToken<wchar_t>>::Destruct(Scaleform::GFx::Text::CSSToken<wchar_t> *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::DestructArray(Scaleform::Render::Text::Style **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::Text::CSSToken<wchar_t>>::DestructArray(Scaleform::GFx::Text::CSSToken<wchar_t> *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::Text::CSSToken<wchar_t>>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::Text::Style *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::Text::CSSToken<wchar_t> const &);
template void Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Text::Style *const &);
template void Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::Text::CSSToken<wchar_t> const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *, Scaleform::AllocatorGH<Scaleform::Render::Text::Style *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>, Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
