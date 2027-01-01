// The inline functions and templates of headers that the original's compiler wrote out for AlarmPackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Crime;
class __declspec(dllexport) ProcessLists;
class __declspec(dllexport) BGSCrimeGoldEvent;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/processlists.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/misc/lipsynchanimdb.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSCrimeGoldEvent>(BGSCrimeGoldEvent const &);
