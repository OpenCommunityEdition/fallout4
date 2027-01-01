// The inline functions and templates of headers that the original's compiler wrote out for MenuTopic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DialogueResponse;
class __declspec(dllexport) MenuTopicManager;

#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/dialogue/dialogueresponse.h"
#include "game/dialogue/menutopic.h"
#include "shared/tesforms/character/bgsbasealias.h"

template BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::~BSTSingletonSDMOpStaticBuffer();
