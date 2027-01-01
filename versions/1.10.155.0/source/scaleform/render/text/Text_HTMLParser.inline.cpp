// The inline functions and templates of headers that the original's compiler wrote out for Text_HTMLParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) HTMLImageTagDesc; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) StyledText; } } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_htmlparser.local.h"
#include "scaleform/render/text/text_styledtext.h"

template Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> const & Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>::operator=<Scaleform::Render::Text::HTMLImageTagDesc>(Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> const &);
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::Render::Text::SGMLElementDesc const *, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t>, int (*)(Scaleform::Render::Text::SGMLElementDesc const &, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t> const &)>(Scaleform::Render::Text::SGMLElementDesc const *const &, unsigned __int64, unsigned __int64, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t> const &, int (*)(Scaleform::Render::Text::SGMLElementDesc const &, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t> const &));
template unsigned int Scaleform::Render::Text::PixelsToFixp<unsigned int>(unsigned int);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::Ptr(Scaleform::Render::Text::HTMLImageTagDesc &);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy>>::Iterator & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy>>::Iterator::operator--();
template void Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>>::Construct(void *, Scaleform::Render::Text::SGMLStackElemDesc<wchar_t> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::Construct(void *, Scaleform::Render::Text::StyledText::HTMLImageTagInfo const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::Destruct(Scaleform::Render::Text::StyledText::HTMLImageTagInfo *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::Text::StyledText::HTMLImageTagInfo const &);
template void Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Text::StyledText::HTMLImageTagInfo const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
