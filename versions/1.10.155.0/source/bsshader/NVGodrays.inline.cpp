// The inline functions and templates of headers that the original's compiler wrote out for NVGodrays.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
class __declspec(dllexport) BSShadowLight;
namespace BSGraphics { class __declspec(dllexport) Renderer; }

#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nirect.h"

template NiRect<unsigned int>::NiRect(unsigned int, unsigned int, unsigned int, unsigned int);
template BSTPoint3<float, BSTPointDefaultOps<float>> BSTPoint3<float, BSTPointDefaultOps<float>>::operator*(float) const;
template void BSTPointDefaultOps<float>::ComponentMultiply(BSTPoint3Base<float> &, BSTPoint3Base<float> const &, float);
