// The inline functions and templates of headers that the original's compiler wrote out for StreamingInstallMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGameStreamUtility;
class __declspec(dllexport) Movie;
class __declspec(dllexport) MoviePlayer;

#include <memory>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmovie/movieplayer.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystemutilities/bsgamestreamutility.h"
#include "scaleform/gfx/gfx_player.h"

template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[30]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[30]);
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add(BSStringT<char, -1, ::DynamicMemoryManagementPol> &&);
