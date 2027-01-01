// The inline functions and templates of headers that the original's compiler wrote out for BSImagespaceShaderLensFlare.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColor;
class __declspec(dllexport) BSImagespaceShaderLensFlareVisibility;
class __declspec(dllexport) BSLensFlareSpriteRenderData;
class __declspec(dllexport) BSLight;

#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslight.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator> & (BSLensFlareRenderData::*)(), &BSLensFlareRenderData::QSprites>;
