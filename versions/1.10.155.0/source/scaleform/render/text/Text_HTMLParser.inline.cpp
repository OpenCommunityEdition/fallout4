// The inline functions and templates of headers that the original's compiler wrote out for Text_HTMLParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) HTMLImageTagDesc; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) StyledText; } } }

#include <new>
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_htmlparser.local.h"
#include "scaleform/render/text/text_sgmlparser.h"
#include "scaleform/render/text/text_styledtext.h"

template Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> const & Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>::operator=<Scaleform::Render::Text::HTMLImageTagDesc>(Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> const &);
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::Render::Text::SGMLElementDesc const *, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t>, int (*)(Scaleform::Render::Text::SGMLElementDesc const &, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t> const &)>(Scaleform::Render::Text::SGMLElementDesc const *const &, unsigned __int64, unsigned __int64, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t> const &, int (*)(Scaleform::Render::Text::SGMLElementDesc const &, Scaleform::Render::Text::SGMLElementDesc::Comparable<wchar_t> const &));
template unsigned int Scaleform::Render::Text::PixelsToFixp<unsigned int>(unsigned int);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::Ptr(Scaleform::Render::Text::HTMLImageTagDesc &);
template Scaleform::Render::Text::SGMLCharIter<wchar_t>::SGMLCharIter(wchar_t const *, unsigned __int64);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::Render::Text::SGMLParser<wchar_t>::~SGMLParser();
template unsigned long Scaleform::Render::Text::SGMLCharIter<wchar_t>::operator*() const;
template void Scaleform::Render::Text::SGMLCharIter<wchar_t>::operator++();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy>>::Iterator & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy>>::Iterator::operator--();
template void Scaleform::Render::Text::SGMLParser<wchar_t>::AppendCharToBuf(unsigned long);
template void Scaleform::Render::Text::SGMLParser<wchar_t>::AppendToBuf(wchar_t const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>>::Construct(void *, Scaleform::Render::Text::SGMLStackElemDesc<wchar_t> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::Construct(void *, Scaleform::Render::Text::StyledText::HTMLImageTagInfo const &);
template unsigned long Scaleform::Render::Text::SGMLCharIter<wchar_t>::DecodeCurrentChar();
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::Destruct(Scaleform::Render::Text::StyledText::HTMLImageTagInfo *);
template int Scaleform::Render::Text::SGMLCharIter<wchar_t>::EncodeCharTo(unsigned long, wchar_t *);
template void Scaleform::Render::Text::SGMLCharIter<wchar_t>::EndContentParsing();
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned int Scaleform::Render::Text::SGMLCharIter<wchar_t>::GetCurCharLength() const;
template wchar_t const * Scaleform::Render::Text::SGMLCharIter<wchar_t>::GetCurCharPtr() const;
template int Scaleform::Render::Text::SGMLParser<wchar_t>::GetNext();
template bool Scaleform::Render::Text::SGMLParser<wchar_t>::GetNextAttribute(wchar_t const **, unsigned __int64 *);
template bool Scaleform::Render::Text::SGMLParser<wchar_t>::GetNextAttributeValue(wchar_t const **, unsigned __int64 *);
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template bool Scaleform::Render::Text::SGMLCharIter<wchar_t>::IsAlphaNum(unsigned long);
template bool Scaleform::Render::Text::SGMLCharIter<wchar_t>::IsDigit(unsigned long);
template bool Scaleform::Render::Text::SGMLCharIter<wchar_t>::IsEscapedChar() const;
template bool Scaleform::Render::Text::SGMLCharIter<wchar_t>::IsFinished() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::IsMovable();
template bool Scaleform::Render::Text::SGMLCharIter<wchar_t>::IsSpace(unsigned long);
template bool Scaleform::Render::Text::SGMLCharIter<wchar_t>::IsXDigit(unsigned long);
template bool Scaleform::Render::Text::SGMLParser<wchar_t>::ParseContent(wchar_t const **, unsigned __int64 *);
template bool Scaleform::Render::Text::SGMLParser<wchar_t>::ParseEndElement(wchar_t const **, unsigned __int64 *);
template bool Scaleform::Render::Text::SGMLParser<wchar_t>::ParseHexInt(unsigned long *, wchar_t const *, unsigned __int64);
template bool Scaleform::Render::Text::SGMLParser<wchar_t>::ParseInt(int *, wchar_t const *, unsigned __int64);
template void Scaleform::Render::Text::SGMLParser<wchar_t>::ParseName(wchar_t const **, unsigned __int64 *);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::Text::StyledText::HTMLImageTagInfo const &);
template void Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Text::StyledText::HTMLImageTagInfo const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::Render::Text::SGMLParser<wchar_t>::ResetBuf();
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::Text::SGMLParser<wchar_t>::SetCondenseWhite();
template void Scaleform::Render::Text::SGMLParser<wchar_t>::SkipAttribute();
template void Scaleform::Render::Text::SGMLParser<wchar_t>::SkipComment();
template void Scaleform::Render::Text::SGMLParser<wchar_t>::SkipName();
template void Scaleform::Render::Text::SGMLParser<wchar_t>::SkipSpaces();
template void Scaleform::Render::Text::SGMLCharIter<wchar_t>::StartContentParsing();
template int Scaleform::Render::Text::SGMLCharIter<wchar_t>::StrCompare(wchar_t const *, unsigned __int64, wchar_t const *, unsigned __int64);
template int Scaleform::Render::Text::SGMLParser<wchar_t>::StrCompare(wchar_t const *, unsigned __int64, wchar_t const *, unsigned __int64);
template unsigned long Scaleform::Render::Text::SGMLCharIter<wchar_t>::ToLower(unsigned long);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::MemoryHeap * a0) { ::new (p) Scaleform::Render::Text::StyledText::HTMLImageTagInfo(a0); }
#pragma inline_depth()
