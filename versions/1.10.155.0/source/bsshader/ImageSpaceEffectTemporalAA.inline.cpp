// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceEffectTemporalAA.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ImageSpaceEffectTemporalAA;
class __declspec(dllexport) BSImagespaceShader;
class __declspec(dllexport) ImageSpaceEffect;
#endif

#ifdef BETAVERSION
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffecttemporalaa.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#endif

#ifdef BETAVERSION
template int *const & NiTArray<int *, NiTMallocInterface<int *>>::GetAt(unsigned int) const;
template ImageSpaceEffectParam *const & NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::GetAt(unsigned int) const;
template void NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::SetAt(unsigned int, ImageSpaceEffectParam *const &);
#endif
