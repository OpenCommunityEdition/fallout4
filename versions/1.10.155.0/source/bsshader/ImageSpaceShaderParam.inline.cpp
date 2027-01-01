// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceShaderParam.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsgraphics/bsgraphicstypes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture>>>::NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture>>>(unsigned int, unsigned int);
template NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>::NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>(unsigned int, unsigned int);
template NiTObjectArray<NiPointer<NiTexture>>::NiTObjectArray(unsigned int, unsigned int);
template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture>>>::~NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture>>>();
template NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>::~NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>();
template NiTObjectArray<NiPointer<NiTexture>>::~NiTObjectArray();
template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::~NiTPrimitiveArray();
template BSGraphics::TextureFilterMode * NiTMallocInterface<BSGraphics::TextureFilterMode>::Allocate(unsigned int);
template NiPointer<NiTexture> * NiTNewInterface<NiPointer<NiTexture>>::Allocate(unsigned int);
template void NiTMallocInterface<BSGraphics::TextureFilterMode>::Deallocate(BSGraphics::TextureFilterMode *);
template void NiTNewInterface<NiPointer<NiTexture>>::Deallocate(NiPointer<NiTexture> *);
