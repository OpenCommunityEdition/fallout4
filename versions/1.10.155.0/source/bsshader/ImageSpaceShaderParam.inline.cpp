// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceShaderParam.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsgraphics/bsgraphicstypes.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>::~NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode>>();
template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::~NiTPrimitiveArray<BSGraphics::TextureFilterMode>();
template BSGraphics::TextureFilterMode * NiTMallocInterface<BSGraphics::TextureFilterMode>::Allocate(unsigned int);
template void NiTMallocInterface<BSGraphics::TextureFilterMode>::Deallocate(BSGraphics::TextureFilterMode *);
