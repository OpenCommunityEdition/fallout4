// The inline functions and templates of headers that the original's compiler wrote out for StreamingInstallMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGameStreamUtility;
class __declspec(dllexport) MoviePlayer;
class __declspec(dllexport) Movie;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"
#include "bscore/bsstringutilities.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsmovie/movieplayer.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystemutilities/bsgamestreamutility.h"
#include "game/interface/menus/streaminginstallmenu.h"
#include "scaleform/gfx/gfx_player.h"

template void BSStringUtilities::SplitString<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>(char const *, char const *, BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &, bool);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[30]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[30]);
template TMenuFactory<StreamingInstallMenu, g_pStreamingInstallMenuNameA>::TMenuFactory(void (*)());
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add(BSStringT<char, -1, ::DynamicMemoryManagementPol> &&);
template IMenu * TMenuFactory<StreamingInstallMenu, g_pStreamingInstallMenuNameA>::CreateMenu(UIMessage const &);
