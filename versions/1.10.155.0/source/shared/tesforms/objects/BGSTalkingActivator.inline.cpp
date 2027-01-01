// The inline functions and templates of headers that the original's compiler wrote out for BGSTalkingActivator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectACTI;
class __declspec(dllexport) BGSTalkingActivator;
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) BGSOpenCloseForm;
class __declspec(dllexport) TESBoundAnimObject;
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) PlayerCharacter;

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
#include "game/ai/playercharacter.h"
#include "game/dialogue/menutopic.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/objects/bgstalkingactivator.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSTalkingActivator, 28>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSTalkingActivator, 28>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSTalkingActivator, 28>::GetFormID() const;
template char const * ConcreteFormFactory<BGSTalkingActivator, 28>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::GetObjectType() const;
