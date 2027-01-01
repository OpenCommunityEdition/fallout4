// The inline functions and templates of headers that the original's compiler wrote out for ReferenceEffectControllers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) OwnedController;
#ifdef BETAVERSION
class __declspec(dllexport) ReferenceEffect;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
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
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/teseffectshader.h"

template bool BGSLoadGameBuffer::LoadFormID<TESEffectShader>(TESEffectShader *&);
template void BSSimpleList<ReferenceEffect *>::Remove(ReferenceEffect *const &, void (*)(BSSimpleList<ReferenceEffect *> *, void *), void *);
