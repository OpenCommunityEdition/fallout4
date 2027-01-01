// The inline functions and templates of headers that the original's compiler wrote out for DebugTextWeapon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) EquippedWeaponData;
class __declspec(dllexport) AimModel;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/playercharacter.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#endif

