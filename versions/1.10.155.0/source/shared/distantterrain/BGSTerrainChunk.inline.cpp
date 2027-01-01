// The inline functions and templates of headers that the original's compiler wrote out for BGSTerrainChunk.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiBoundShape;

#include "bsmain/bsmultiboundshape.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSLightingShaderProperty>::NiPointer(BSLightingShaderProperty *);
template NiPointer<BSLightingShaderProperty>::~NiPointer<BSLightingShaderProperty>();
template NiPointer<BSLightingShaderProperty> & NiPointer<BSLightingShaderProperty>::operator=(BSLightingShaderProperty *);
template BSLightingShaderProperty * NiPointer<BSLightingShaderProperty>::operator->() const;
template BSLightingShaderProperty * NiPointer<BSLightingShaderProperty>::Acquire(BSLightingShaderProperty *);
template void NiPointer<BSLightingShaderProperty>::Release(BSLightingShaderProperty *);
