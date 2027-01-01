// The inline functions and templates of headers that the original's compiler wrote out for CreditsMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/creditsmenu.h"

template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[17]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[17]);
template TMenuFactory<CreditsMenu, g_pCreditsMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<CreditsMenu, g_pCreditsMenuNameA>::CreateMenu(UIMessage const &);
