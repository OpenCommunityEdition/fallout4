// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionNPCResponseDialogue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DialogueItem;
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) DialogueResponse;
class __declspec(dllexport) BGSScene;

#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/dialogueresponse.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/testopic.h"

template bool NiTFlags<unsigned int, BGSScene>::GetBit(unsigned int) const;
