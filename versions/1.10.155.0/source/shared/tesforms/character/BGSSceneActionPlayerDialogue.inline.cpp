// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionPlayerDialogue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) BGSSceneActionPlayerDialogue;
class __declspec(dllexport) TESTopicInfo;
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) Actor;
class __declspec(dllexport) PlayerCharacter;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/ai/viewcaster.h"
#include "game/dialogue/menutopic.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneactionplayerdialogue.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (Actor::*)(), &Actor::GetDialogueItemTarget>;
template ViewCaster & BSTSingletonSDM<ViewCaster, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ViewCaster & BSTSingletonSDMBase<BSTSDMTraits<ViewCaster, BSTSingletonSDMOpStaticBuffer<ViewCaster>>>::QInstance();
template ViewCaster *& BSTSingletonSDMBase<BSTSDMTraits<ViewCaster, BSTSingletonSDMOpStaticBuffer<ViewCaster>>>::QInstancePtr();
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (MenuTopicManager::*)() const, &MenuTopicManager::QSpeaker>;
template struct Emit<unsigned int (*)(), &Random>;
template void NiTFlags<unsigned int, BGSScene>::SetBit(bool, unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSSceneActionPlayerDialogue::ResetSpeechChallengeTopicInfosFunctor(); }
#pragma inline_depth()
