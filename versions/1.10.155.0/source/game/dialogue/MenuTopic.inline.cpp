// The inline functions and templates of headers that the original's compiler wrote out for MenuTopic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DialogueResponse;
class __declspec(dllexport) Actor;
class __declspec(dllexport) MenuTopicManager;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/dialogue/dialogueresponse.h"
#include "game/dialogue/menutopic.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"

template BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::~BSTSingletonSDMOpStaticBuffer();
