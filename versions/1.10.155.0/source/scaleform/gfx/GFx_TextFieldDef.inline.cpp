// The inline functions and templates of headers that the original's compiler wrote out for GFx_TextFieldDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Clipboard; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) TextFieldDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Stream; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextDef; } }

#include <new>
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_core.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy>, unsigned int, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, unsigned int)>(Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned int const &, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, unsigned int));
template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy>, Scaleform::GFx::TextKeyMap::KeyMapEntry, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, Scaleform::GFx::TextKeyMap::KeyMapEntry const &)>(Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy> const &, Scaleform::GFx::TextKeyMap::KeyMapEntry const &, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, Scaleform::GFx::TextKeyMap::KeyMapEntry const &));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy>, unsigned int, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, unsigned int)>(Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, unsigned int const &, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, unsigned int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy>, Scaleform::GFx::TextKeyMap::KeyMapEntry, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, Scaleform::GFx::TextKeyMap::KeyMapEntry const &)>(Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, Scaleform::GFx::TextKeyMap::KeyMapEntry const &, int (*)(Scaleform::GFx::TextKeyMap::KeyMapEntry const &, Scaleform::GFx::TextKeyMap::KeyMapEntry const &));
template Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::Ptr<Scaleform::Render::Text::Allocator>::Ptr(Scaleform::Render::Text::Allocator &);
template Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource>::ResourcePtr();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource>::~ResourcePtr();
template Scaleform::GFx::TextKeyMap::KeyMapEntry const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template void Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::Construct(void *, Scaleform::GFx::TextKeyMap::KeyMapEntry const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::CopyArrayBackward(Scaleform::GFx::TextKeyMap::KeyMapEntry *, Scaleform::GFx::TextKeyMap::KeyMapEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::Destruct(Scaleform::GFx::TextKeyMap::KeyMapEntry *);
template void Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::DestructArray(Scaleform::GFx::TextKeyMap::KeyMapEntry *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::GFx::TextKeyMap::KeyMapEntry const &);
template bool Scaleform::ConstructorMov<Scaleform::GFx::TextKeyMap::KeyMapEntry>::IsMovable();
template void Scaleform::ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource>::SetFromHandle(Scaleform::GFx::ResourceHandle const &);

#ifndef SF_BUILD_SHIPPING
template struct Emit<short (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::ReadS16>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::GFx::TextKeyMap::KeyAction a0, unsigned int a1, unsigned char a2, Scaleform::GFx::TextKeyMap::KeyState a3) { ::new (p) Scaleform::GFx::TextKeyMap::KeyMapEntry(a0, a1, a2, a3); }
void EmitCall2(void *p) { ::new (p) Scaleform::GFx::TextKeyMap::KeyMapEntry(); }
#pragma inline_depth()
