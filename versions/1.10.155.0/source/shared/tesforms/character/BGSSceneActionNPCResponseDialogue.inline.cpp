// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionNPCResponseDialogue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) DialogueItem;
class __declspec(dllexport) BGSSceneAction;
class __declspec(dllexport) BGSSceneActionConversationBase;
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) DialogueResponse;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSSceneActionNPCResponseDialogue;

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
#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/dialogueresponse.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/bgssceneactionnpcresponsedialogue.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool NiTFlags<unsigned int, BGSScene>::GetBit(unsigned int) const;
template struct Emit<DialogueItem * (TESObjectREFR::*)(), &TESObjectREFR::GetSayToDialogueItem>;
