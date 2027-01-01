// The inline functions and templates of headers that the original's compiler wrote out for Package.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DialoguePackage;
struct __declspec(dllexport) PACK_CUSTOM_DATA;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) PackageSchedule;
class __declspec(dllexport) Actor;
class __declspec(dllexport) PackageLocation;
class __declspec(dllexport) PackageEventAction;
#ifdef BETAVERSION
class __declspec(dllexport) IProcedureTreeVisitor;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/ai/packageeventaction.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packageschedule.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#ifdef BETAVERSION
#include "shared/ai/iproceduretreeitem.h"
#endif

template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(unsigned int);
