// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceEffectVatsTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSImagespaceShader;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
class __declspec(dllexport) ImageSpaceEffect;
#ifdef BETAVERSION
class __declspec(dllexport) ImageSpaceEffectVatsTarget;
#endif

#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#ifdef BETAVERSION
#include "bsshader/imagespaceeffectvatstarget.h"
#endif

template ImageSpaceEffectParam *const & NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::GetAt(unsigned int) const;
template void NiTArray<ImageSpaceEffectParam *, NiTMallocInterface<ImageSpaceEffectParam *>>::SetAt(unsigned int, ImageSpaceEffectParam *const &);
