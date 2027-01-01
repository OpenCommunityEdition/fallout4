// The inline functions and templates of headers that the original's compiler wrote out for Text_EditorKit.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) HighlightInfo; } } }
namespace Scaleform { namespace GFx { namespace Text { struct __declspec(dllexport) IMEStyle; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) EditorKitBase; } } }
namespace Scaleform { namespace GFx { namespace Text { class __declspec(dllexport) EditorKit; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) Paragraph; } } }
namespace Scaleform { namespace GFx { namespace Text { class __declspec(dllexport) CompositionString; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) DocView; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) LineBuffer; } } }

#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"
#include "scaleform/render/text/text_styledtext.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::Ptr(Scaleform::Ptr<Scaleform::GFx::Text::CompositionString> &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>::AutoPtr(Scaleform::GFx::Text::EditorKit::RestrictParams *);
template Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::CachedValue(Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>> const &);
template Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::CachedValue();
template Scaleform::Ptr<Scaleform::GFx::Clipboard>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr(Scaleform::Render::Text::DocView *);
template Scaleform::Ptr<Scaleform::Render::Text::StyledText>::Ptr(Scaleform::Render::Text::StyledText &);
template Scaleform::Ptr<Scaleform::GFx::TextKeyMap>::Ptr();
template Scaleform::RangeData<void *>::RangeData(Scaleform::RangeData<void *> const &);
template Scaleform::RangeData<void *>::RangeData(__int64, unsigned __int64, void *const &);
template Scaleform::RefCountBase<Scaleform::Render::Text::CompositionStringBase, 74>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Text::EditorKitBase, 74>::RefCountBase();
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Iterator(Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>> &);
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Iterator(Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator const &);
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Iterator();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>::~AutoPtr();
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::~RangeDataArray();
template Scaleform::RefCountBase<Scaleform::Render::Text::CompositionStringBase, 74>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Text::EditorKitBase, 74>::~RefCountBase();
template void * Scaleform::NewOverrideBase<325>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::Ptr<Scaleform::GFx::Text::CompositionString> const & Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::operator=(Scaleform::GFx::Text::CompositionString &);
template Scaleform::Ptr<Scaleform::GFx::Text::CompositionString> const & Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::operator=(Scaleform::GFx::Text::CompositionString *);
template Scaleform::RangeData<void *> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::RangeData<void *> const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::RangeData<void *> & Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>, bool>;
template Scaleform::GFx::Text::EditorKit::RestrictParams * Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>::operator->() const;
template Scaleform::Render::Rect<float> * Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::operator->() const;
template Scaleform::GFx::Clipboard * Scaleform::Ptr<Scaleform::GFx::Clipboard>::operator->() const;
template Scaleform::GFx::TextKeyMap * Scaleform::Ptr<Scaleform::GFx::TextKeyMap>::operator->() const;
template Scaleform::RangeData<void *> * Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::operator->();
template Scaleform::Render::Rect<float> & Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::operator*() const;
template Scaleform::RangeData<void *> & Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::operator*();
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator & Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::operator++();
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator & Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::operator--();
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::operator+(__int64) const;
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Begin();
template void Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::CheckIntegrity();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::RangeData<void *>>::Construct(void *, Scaleform::RangeData<void *> const &);
template void Scaleform::ConstructorMov<Scaleform::RangeData<void *>>::CopyArrayBackward(Scaleform::RangeData<void *> *, Scaleform::RangeData<void *> const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::RangeData<void *>>::CopyArrayForward(Scaleform::RangeData<void *> *, Scaleform::RangeData<void *> const *, unsigned __int64);
template unsigned __int64 Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Count() const;
template void Scaleform::ConstructorMov<Scaleform::RangeData<void *>>::Destruct(Scaleform::RangeData<void *> *);
template void Scaleform::ConstructorMov<Scaleform::RangeData<void *>>::DestructArray(Scaleform::RangeData<void *> *, unsigned __int64);
template unsigned __int64 Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::FindNearestRangeIndex(__int64) const;
template unsigned __int64 Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::FindRangeIndex(__int64) const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float> > (Scaleform::GFx::Text::EditorKit::*)() const, &Scaleform::GFx::Text::EditorKit::GetCursorRect>;
template void *& Scaleform::RangeData<void *>::GetData();
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::GetIteratorAt(__int64);
template Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::GetIteratorByNearestIndex(__int64);
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::InsertAfter(Scaleform::RangeData<void *> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::RangeData<void *> const &);
template void Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::InsertBefore(Scaleform::RangeData<void *> const &);
template void Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::Invalidate();
template struct Emit<bool (Scaleform::Render::Text::LineBuffer::GlyphEntry::*)() const, &Scaleform::Render::Text::LineBuffer::GlyphEntry::IsComposStrGlyph>;
template bool Scaleform::RangeData<void *>::IsDataEqual(void *const &) const;
template bool Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::IsFinished() const;
template bool Scaleform::ConstructorMov<Scaleform::RangeData<void *>>::IsMovable();
template bool Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::IsValid(unsigned short);
template Scaleform::GFx::Text::EditorKit::RestrictParams * Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>::Release();
template void Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Remove();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::RangeData<void *>, Scaleform::AllocatorLH<Scaleform::RangeData<void *>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy>>::SetRange(__int64, unsigned __int64, void *const &);
template void Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float>>::SetValue(Scaleform::Render::Rect<float> const &, unsigned short);
