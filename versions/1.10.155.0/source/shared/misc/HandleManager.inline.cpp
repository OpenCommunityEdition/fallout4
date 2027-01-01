// The inline functions and templates of headers that the original's compiler wrote out for HandleManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoreutils.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template TESObjectREFR * BSBetaDyncast<TESObjectREFR *, BSHandleRefObject *>(BSHandleRefObject *);
template BSHandleRefObject & NiPointer<BSHandleRefObject>::operator*() const;
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::KillSDM();
