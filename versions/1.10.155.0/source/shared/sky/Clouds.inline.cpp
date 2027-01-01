// The inline functions and templates of headers that the original's compiler wrote out for Clouds.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) Clouds;
class __declspec(dllexport) BSSkyShaderProperty;
class __declspec(dllexport) TESWeather;
class __declspec(dllexport) Sky;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSSkyShader;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsskyshader.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/clouds.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/world/tesweather.h"

template BSGeometry * NiPointer<BSGeometry>::operator->() const;
