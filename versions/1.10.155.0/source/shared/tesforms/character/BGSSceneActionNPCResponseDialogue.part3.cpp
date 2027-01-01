#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1402c2a60
// BGSSceneActionNPCResponseDialogue::Load   bgssceneactionnpcresponsedialogue.cpp:40
namespace f4m_1402c2a70 {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool BGSSceneAction_Load(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool BGSSceneActionConversationBase_LoadChunk(TESFile* file);                            // loads the chunks shared by the conversation actions

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionNPCResponseDialogue)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    virtual bool Load(TESFile* file);                             // slot 1
};

// src: RTTI (vtable slot 1 of BGSSceneActionNPCResponseDialogue)
bool BGSSceneActionNPCResponseDialogue::Load(TESFile* file)
{
    bool result = BGSSceneAction_Load(file);
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        if (!BGSSceneActionConversationBase_LoadChunk(file) && file->TESFile_GetTESChunk() == CHUNK_ANAM)
            done = true;
    }
    return result;
}
}   // namespace f4m_1402c2a70
