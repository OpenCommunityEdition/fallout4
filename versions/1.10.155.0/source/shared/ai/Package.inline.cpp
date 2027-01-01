// The inline functions and templates of headers that the original's compiler wrote out for Package.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DialoguePackage;
struct __declspec(dllexport) PACK_CUSTOM_DATA;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) PackageSchedule;
class __declspec(dllexport) PackageLocation;
class __declspec(dllexport) PackageEventAction;
#ifdef BETAVERSION
class __declspec(dllexport) IProcedureTreeVisitor;
#endif

#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/ai/packageeventaction.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packageschedule.h"
#include "shared/tesforms/character/bgsbasealias.h"
#ifdef BETAVERSION
#include "shared/ai/iproceduretreeitem.h"
#endif

template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(unsigned int);
