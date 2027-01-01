// The inline functions and templates of headers that the original's compiler wrote out for VertibirdMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/vertibirdmenu.h"
#include "shared/misc/lipsynchanimdb.h"

template TMenuFactory<VertibirdMenu, g_pVertibirdMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<VertibirdMenu, g_pVertibirdMenuNameA>::CreateMenu(UIMessage const &);
