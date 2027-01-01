// The inline functions and templates of headers that the original's compiler wrote out for BGSTextureUseMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiTexture;
#endif

#ifdef BETAVERSION
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#endif

#ifdef BETAVERSION
template NiPointer<BSShaderProperty>::NiPointer(BSShaderProperty *);
template NiPointer<BSShaderProperty>::~NiPointer<BSShaderProperty>();
template BSShaderProperty * NiPointer<BSShaderProperty>::operator->() const;
template BSShaderProperty * NiPointer<BSShaderProperty>::Acquire(BSShaderProperty *);
template void NiPointer<BSShaderProperty>::Release(BSShaderProperty *);
#endif
