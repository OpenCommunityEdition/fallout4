// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceEffect;

#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiTArray<int *, NiTMallocInterface<int *>>::NiTArray<int *, NiTMallocInterface<int *>>(unsigned int, unsigned int);
template NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>::NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>(unsigned int, unsigned int);
template NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>(unsigned int, unsigned int);
template NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>(unsigned int, unsigned int);
template NiTPrimitiveArray<int *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTPrimitiveArray<ImageSpaceEffect::EffectInput *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTPrimitiveArray<ImageSpaceEffectParam *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTPrimitiveArray<ImageSpaceTexture *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<int *, NiTMallocInterface<int *>>::~NiTArray<int *, NiTMallocInterface<int *>>();
template NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>::~NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>();
template NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::~NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>();
template NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::~NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>();
template NiTPrimitiveArray<int *>::~NiTPrimitiveArray();
template NiTPrimitiveArray<ImageSpaceEffect::EffectInput *>::~NiTPrimitiveArray();
template NiTPrimitiveArray<ImageSpaceEffectParam *>::~NiTPrimitiveArray();
template NiTPrimitiveArray<ImageSpaceTexture *>::~NiTPrimitiveArray();
template int ** NiTMallocInterface<int *>::Allocate(unsigned int);
template ImageSpaceEffect::EffectInput ** NiTMallocInterface<ImageSpaceEffect::EffectInput *>::Allocate(unsigned int);
template ImageSpaceEffectParam ** NiTMallocInterface<ImageSpaceEffectParam *>::Allocate(unsigned int);
template void NiTMallocInterface<int *>::Deallocate(int **);
template void NiTMallocInterface<ImageSpaceEffect::EffectInput *>::Deallocate(ImageSpaceEffect::EffectInput **);
template void NiTMallocInterface<ImageSpaceEffectParam *>::Deallocate(ImageSpaceEffectParam **);
template unsigned int NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::GetAllocatedSize() const;
template ImageSpaceEffect::EffectInput *const & NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>::GetAt(unsigned int) const;
template bool const & NiTArray<bool, NiTMallocInterface<bool>>::GetAt(unsigned int) const;
template unsigned int NiTArray<int *, NiTMallocInterface<int *>>::GetSize() const;
template unsigned int NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>::GetSize() const;
template unsigned int NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::GetSize() const;
template void NiTArray<int *, NiTMallocInterface<int *>>::SetAt(unsigned int, int *const &);
template void NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>::SetAt(unsigned int, ImageSpaceEffect::EffectInput *const &);
template void NiTArray<int *, NiTMallocInterface<int *>>::SetSize(unsigned int);
template void NiTArray<ImageSpaceEffect::EffectInput *, NiTMallocInterface<ImageSpaceEffect::EffectInput *>>::SetSize(unsigned int);
template void NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::SetSize(unsigned int);
template void NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::SetSize(unsigned int);
