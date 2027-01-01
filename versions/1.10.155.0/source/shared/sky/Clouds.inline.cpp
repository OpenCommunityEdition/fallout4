// The inline functions and templates of headers that the original's compiler wrote out for Clouds.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Clouds;
class __declspec(dllexport) BSSkyShaderProperty;
class __declspec(dllexport) TESWeather;
class __declspec(dllexport) BSShaderProperty;

#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/clouds.h"
#include "shared/tesforms/world/tesweather.h"

template BSGeometry * NiPointer<BSGeometry>::operator->() const;
