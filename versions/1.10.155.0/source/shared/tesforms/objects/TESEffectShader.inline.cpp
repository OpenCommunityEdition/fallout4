// The inline functions and templates of headers that the original's compiler wrote out for TESEffectShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bsbasicstreamer.h"
#include "sdk/directx/include/d3d9types.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><_D3DBLEND>(_D3DBLEND &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><_D3DBLENDOP>(_D3DBLENDOP &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><_D3DCMPFUNC>(_D3DCMPFUNC &) const;
template ConcreteFormFactory<TESEffectShader, 88>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory<TESEffectShader, 88>();
template ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>::~ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>();
template TESForm * ConcreteFormFactory<TESEffectShader, 88>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESEffectShader, 88>::GetFormID() const;
template char const * ConcreteFormFactory<TESEffectShader, 88>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>::GetObjectType() const;
