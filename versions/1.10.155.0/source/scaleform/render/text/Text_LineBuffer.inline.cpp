// The inline functions and templates of headers that the original's compiler wrote out for Text_LineBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) LineBufferGeometry; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) LineBuffer; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) HighlighterPosIterator; } } }
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) ImageDesc; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) FontHandle; } } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) GlyphParam; } }

#include <new>
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_fontmanager.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy>, unsigned int, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, int)>(Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned int const &, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, int));
template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy>, float, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, float)>(Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy> const &, float const &, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, float));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy>, unsigned int, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, int)>(Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, unsigned int const &, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy>, float, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, float)>(Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, float const &, int (*)(Scaleform::Render::Text::LineBuffer::Line const *, float));
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Render::Text::LineBuffer::Line *const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct Emit<const Scaleform::Render::Text::LineBuffer::Line * (Scaleform::Render::Text::LineBuffer::ConstIterator::*)() const, &Scaleform::Render::Text::LineBuffer::ConstIterator::operator->>;
template struct Emit<const Scaleform::Render::Text::LineBuffer::Line & (Scaleform::Render::Text::LineBuffer::ConstIterator::*)() const, &Scaleform::Render::Text::LineBuffer::ConstIterator::operator*>;
template struct Emit<Scaleform::Render::Text::LineBuffer::ConstIterator & (Scaleform::Render::Text::LineBuffer::ConstIterator::*)(), &Scaleform::Render::Text::LineBuffer::ConstIterator::operator++>;
template Scaleform::Render::Point<float> const Scaleform::Render::Point<float>::operator-() const;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::operator-=(Scaleform::Render::Point<float> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template struct Emit<int (*)(const Scaleform::Render::Text::LineBuffer::Line *, int), &Scaleform::Render::Text::LineBuffer::LineIndexComparator::Compare>;
template struct Emit<int (*)(const Scaleform::Render::Text::LineBuffer::Line *, float), &Scaleform::Render::Text::LineBuffer::LineYOffsetComparator::Compare>;
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::Construct(void *, Scaleform::Render::Text::LineBuffer::Line *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::CopyArrayBackward(Scaleform::Render::Text::LineBuffer::Line **, Scaleform::Render::Text::LineBuffer::Line *const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::CopyArrayForward(Scaleform::Render::Text::LineBuffer::Line **, Scaleform::Render::Text::LineBuffer::Line *const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::Destruct(Scaleform::Render::Text::LineBuffer::Line **);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::DestructArray(Scaleform::Render::Text::LineBuffer::Line **, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<Scaleform::Render::Color (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::GetSelectionColor>;
template struct Emit<Scaleform::Render::Color (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::GetUnderlineColor>;
template struct Emit<Scaleform::Render::Text::HighlightInfo::UnderlineStyle (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::GetUnderlineStyle>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::HasFmtColor>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::HasFmtFont>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::HasImage>;
template struct Emit<void (Scaleform::Render::Text::LineBuffer::LineData8::*)(), &Scaleform::Render::Text::LineBuffer::LineData8::Init>;
template struct Emit<void (Scaleform::Render::Text::LineBuffer::Line::*)(), &Scaleform::Render::Text::LineBuffer::Line::InitLine8>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::Text::LineBuffer::Line *const &);
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::IsCharInvisible>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::IsEOFChar>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::IsFauxBold>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::IsFauxItalic>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::ConstIterator::*)() const, &Scaleform::Render::Text::LineBuffer::ConstIterator::IsFinished>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::Line::*)() const, &Scaleform::Render::Text::LineBuffer::Line::IsInitialized>;
template bool Scaleform::ConstructorMov<Scaleform::Render::Text::LineBuffer::Line *>::IsMovable();
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::IsNextFormat>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::IsSelected>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::IsUnderline>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphIterator::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphIterator::IsUnderline>;
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::IsWordWrapSeparator>;
template struct Emit<int (*)(const Scaleform::Render::Text::LineBuffer::Line *, int), &Scaleform::Render::Text::LineBuffer::LineIndexComparator::Less>;
template struct Emit<int (*)(const Scaleform::Render::Text::LineBuffer::Line *, float), &Scaleform::Render::Text::LineBuffer::LineYOffsetComparator::Less>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveMultipleAt(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line *, Scaleform::AllocatorLH<Scaleform::Render::Text::LineBuffer::Line *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const Scaleform::Render::Text::LineBuffer & a0, unsigned int a1, float a2) { ::new (p) Scaleform::Render::Text::LineBuffer::ConstIterator(a0, a1, a2); }
void EmitCall2(void *p, void * a0, unsigned int a1, Scaleform::Render::Text::LineBuffer::FormatDataEntry * a2, const Scaleform::Render::Text::Highlighter & a3, unsigned __int64 a4) { ::new (p) Scaleform::Render::Text::LineBuffer::GlyphIterator(a0, a1, a2, a3, a4); }
void EmitCall3(void *p) { ::new (p) Scaleform::Render::Text::LineBuffer::Iterator(); }
#pragma inline_depth()
