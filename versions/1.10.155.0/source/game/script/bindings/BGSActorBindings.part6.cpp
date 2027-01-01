// @f4 0x141387880
// GameScript::`anonymous namespace'::mem_Actor_AllowPCDialogue   bgsactorbindings.cpp:629
#include "f4_common.h"
#include "Actor.h"

namespace BSScript {
class IVirtualMachine;
}

class ExtraDataList
{
public:
    void ExtraDataList_SetTalkToPlayer(bool abAllow);   // stores the choice in an extra data entry
};

namespace GameScript {

// src: STRING "AllowPCDialogue" (native function of the script class Actor)
void AllowPCDialogue(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abAllow)
{
    apActor->spExtraList.pPtr->ExtraDataList_SetTalkToPlayer(abAllow);
}

}
