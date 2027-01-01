// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceShaderParam.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceEffectParam;
class __declspec(dllexport) NiColorA;

#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/imagespaceeffectparam.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture>>>::NiTArray(unsigned int, unsigned int);
template NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>::NiTArray(unsigned int, unsigned int);
template NiTObjectArray<NiPointer<NiTexture>>::NiTObjectArray(unsigned int, unsigned int);
template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture>>>::~NiTArray();
template NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>::~NiTArray();
template NiTObjectArray<NiPointer<NiTexture>>::~NiTObjectArray();
template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::~NiTPrimitiveArray();
template BSGraphics::TextureFilterMode * NiTMallocInterface<BSGraphics::TextureFilterMode>::Allocate(unsigned int);
template NiPointer<NiTexture> * NiTNewInterface<NiPointer<NiTexture>>::Allocate(unsigned int);
template void NiTMallocInterface<BSGraphics::TextureFilterMode>::Deallocate(BSGraphics::TextureFilterMode *);
template void NiTNewInterface<NiPointer<NiTexture>>::Deallocate(NiPointer<NiTexture> *);
