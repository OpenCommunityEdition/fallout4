// The inline functions and templates of headers that the original's compiler wrote out for PackageDataUseWeapon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorPackageData;
class __declspec(dllexport) UseWeaponActorPackageData;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/packagedatauseweapon.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template bool BGSLoadGameBuffer::LoadFormID<TESObjectWEAP>(TESObjectWEAP *&);
