// The inline functions and templates of headers that the original's compiler wrote out for BSDFLightShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4; }
class __declspec(dllexport) NiColorA;
namespace DirectX { struct __declspec(dllexport) XMMATRIX; }
class __declspec(dllexport) BSLight;
#ifdef BETAVERSION
class __declspec(dllexport) BSShadowLight;
#endif

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#ifdef BETAVERSION
#include "bsshader/bsshadowlight.h"
#endif

