// The inline functions and templates of headers that the original's compiler wrote out for BGSTESEffectShaderBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/teseffectshader.h"

template bool BSScript::SelfTraits<TESEffectShader>::IsValid(TESEffectShader *&);
template TESEffectShader * BSScript::SelfTraits<TESEffectShader>::TypeToPointer(TESEffectShader *&);
