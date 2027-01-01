// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceEffectBokehDepthOfField.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColorA;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
class __declspec(dllexport) ImageSpaceManager;
#ifdef BETAVERSION
class __declspec(dllexport) ImageSpaceEffectBokehDepthOfField;
#endif

#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#ifdef BETAVERSION
#include "bsshader/imagespaceeffectbokehdepthoffield.h"
#endif

template NiTArray<bool, NiTMallocInterface<bool>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<bool>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<bool, NiTMallocInterface<bool>>::~NiTArray();
template NiTPrimitiveArray<bool>::~NiTPrimitiveArray();
template bool * NiTMallocInterface<bool>::Allocate(unsigned int);
template void NiTMallocInterface<bool>::Deallocate(bool *);
template void NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::SetAt(unsigned int, ImageSpaceTexture *const &);
template void NiTArray<bool, NiTMallocInterface<bool>>::SetSize(unsigned int);
