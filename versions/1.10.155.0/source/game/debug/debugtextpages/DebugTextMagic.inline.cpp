// The inline functions and templates of headers that the original's compiler wrote out for DebugTextMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ShaderReferenceEffect;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) ModelReferenceEffect;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) ReferenceEffect;
class __declspec(dllexport) MagicItem;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsspinlock.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/shaderreferenceeffect.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/lipsynchanimdb.h"
#endif

#ifdef BETAVERSION
template void BSSwap<BSSpinLock *>(BSSpinLock *&, BSSpinLock *&);
template BSSpinLock *&& std::move<BSSpinLock *&>(BSSpinLock *&);
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> & BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::operator=(BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> &&);
#endif
