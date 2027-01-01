// The inline functions and templates of headers that the original's compiler wrote out for GFx_StaticText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextRecordList; } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) HighlighterRangeIterator; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextCharacter; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextDef; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Font; } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) LineBuffer; } } }
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) LineBufferGeometry; } } }

#include <new>
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_statictext.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_math2d.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_twips.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"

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

template int Scaleform::Render::RoundTwips<float>(float);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord *, 258, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::Ptr(Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> const &);
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::Ptr(Scaleform::GFx::StaticTextDef &);
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::Ptr(Scaleform::GFx::StaticTextDef *);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord *, 258, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> const & Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::operator=(Scaleform::GFx::StaticTextCharacter *);
template Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource> & Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource>::operator=(Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource> const &);
template Scaleform::GFx::StaticTextRecord *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::StaticTextSnapshotData::CharRef & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::StaticTextSnapshotData::CharRef const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::GFx::StaticTextRecord::GlyphEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::StaticTextRecord::GlyphEntry const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>, Scaleform::GFx::StaticTextCharacter *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::StaticTextDef>, Scaleform::GFx::StaticTextDef *>;
template Scaleform::GFx::StaticTextDef * Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::operator->() const;
template Scaleform::Render::Point<float> const & Scaleform::Render::Point<float>::operator-=(Scaleform::Render::Point<float> const &);
template void * Scaleform::AllocatorBaseLH<258>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord *>::Construct(void *, Scaleform::GFx::StaticTextRecord *const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextSnapshotData::CharRef>::Construct(void *, Scaleform::GFx::StaticTextSnapshotData::CharRef const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord::GlyphEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord::GlyphEntry>::Construct(void *, Scaleform::GFx::StaticTextRecord::GlyphEntry const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord::GlyphEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord *>::Destruct(Scaleform::GFx::StaticTextRecord **);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextSnapshotData::CharRef>::Destruct(Scaleform::GFx::StaticTextSnapshotData::CharRef *);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord::GlyphEntry>::Destruct(Scaleform::GFx::StaticTextRecord::GlyphEntry *);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord *>::DestructArray(Scaleform::GFx::StaticTextRecord **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextSnapshotData::CharRef>::DestructArray(Scaleform::GFx::StaticTextSnapshotData::CharRef *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord::GlyphEntry>::DestructArray(Scaleform::GFx::StaticTextRecord::GlyphEntry *, unsigned __int64);
template void Scaleform::AllocatorBaseLH<258>::Free(void *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<Scaleform::Render::Text::Highlighter & (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)(), &Scaleform::GFx::StaticTextCharacter::HighlightDesc::GetManager>;
template float Scaleform::Render::Matrix2x4<float>::GetRotation() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template bool Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord *>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::StaticTextSnapshotData::CharRef>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::StaticTextRecord::GlyphEntry>::IsMovable();
template struct Emit<bool (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)() const, &Scaleform::GFx::StaticTextCharacter::HighlightDesc::IsValid>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::StaticTextRecord *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::StaticTextSnapshotData::CharRef const &);
template void Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::StaticTextRecord *const &);
template void Scaleform::ArrayData<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::StaticTextSnapshotData::CharRef const &);
template void * Scaleform::AllocatorBaseLH<258>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord *, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord *, 258>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry, Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template struct Emit<void (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)(const Scaleform::Render::Color &), &Scaleform::GFx::StaticTextCharacter::HighlightDesc::SetSelectColor>;
template struct Emit<void (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)(), &Scaleform::GFx::StaticTextCharacter::HighlightDesc::Validate>;
template float Scaleform::Render::Matrix2x4<float>::_atan2(float, float);
template struct Emit<void (Scaleform::GFx::Stream::*)(const Scaleform::Render::Matrix2x4<float> &), &Scaleform::GFx::Stream::LogParseClass>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, float a1) { ::new (p) Scaleform::GFx::StaticTextRecord::GlyphEntry(a0, a1); }
#pragma inline_depth()
