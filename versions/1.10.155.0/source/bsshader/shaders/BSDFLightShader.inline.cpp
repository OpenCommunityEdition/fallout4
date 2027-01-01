// The inline functions and templates of headers that the original's compiler wrote out for BSDFLightShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4; }
class __declspec(dllexport) NiColorA;
namespace DirectX { struct __declspec(dllexport) XMMATRIX; }
class __declspec(dllexport) BSLight;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSShadowLight;
class __declspec(dllexport) BSDFLightShader;
#ifdef BETAVERSION
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
#endif

#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shaders/bsdflightshader.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#ifdef BETAVERSION
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#endif

