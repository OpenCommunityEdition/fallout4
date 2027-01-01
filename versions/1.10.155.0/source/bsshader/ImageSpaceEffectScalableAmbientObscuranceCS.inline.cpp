// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceEffectScalableAmbientObscuranceCS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceEffect;
#ifdef BETAVERSION
class __declspec(dllexport) ImageSpaceEffectScalableAmbientObscuranceCS;
#endif

#include <new>
#include "bsshader/imagespaceeffect.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#ifdef BETAVERSION
#include "bsshader/imagespaceeffectscalableambientobscurancecs.h"
#endif

template int *const & NiTArray<int *, NiTMallocInterface<int *>>::GetAt(unsigned int) const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) ImageSpaceEffect::EffectDesc(); }
#pragma inline_depth()
