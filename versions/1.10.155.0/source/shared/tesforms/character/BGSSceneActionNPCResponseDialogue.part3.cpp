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

// @f4 0x1402c2ad0
// BGSSceneActionNPCResponseDialogue::GetActionType   bgssceneactionnpcresponsedialogue.cpp:536
namespace f4m_1402c2ae0 {
class BGSSceneActionNPCResponseDialogue;

unsigned int BGSSceneActionNPCResponseDialogue_GetActionType(const BGSSceneActionNPCResponseDialogue*)
{
    return 0x5u;
}
}   // namespace f4m_1402c2ae0

// @f4 0x1402c36b0
// BGSSceneActionNPCResponseDialogue::LoadGame   bgssceneactionnpcresponsedialogue.cpp:435
namespace f4m_1402c36c0 {
void BGSSceneAction_LoadGame();

void BGSSceneActionNPCResponseDialogue_LoadGame(void)
{
    BGSSceneAction_LoadGame();
    return;
}
}   // namespace f4m_1402c36c0

// @f4 0x1402c36c0
// BGSSceneActionNPCResponseDialogue::SaveGame   bgssceneactionnpcresponsedialogue.cpp:441
namespace f4m_1402c36d0 {
void BGSSceneAction_SaveGame();

void BGSSceneActionNPCResponseDialogue_SaveGame(void)
{
    BGSSceneAction_SaveGame();
    return;
}
}   // namespace f4m_1402c36d0

// @f4 0x1402c36d0
// BGSSceneActionNPCResponseDialogue::Revert   bgssceneactionnpcresponsedialogue.cpp:448
namespace f4m_1402c36e0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x74];
	unsigned __int64 u88;
};

void BGSSceneAction_Revert();

void BGSSceneActionNPCResponseDialogue_Revert(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xffffbfff;
	apThis->u88 = 0;
	BGSSceneAction_Revert();
}
}   // namespace f4m_1402c36e0

// @f4 0x1402c3c00
// <lambda_076f8508070bd37f808f49cd2759594d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c3c10 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_076f8508_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c3c10

// @f4 0x1402c3d60
// <lambda_4d6b13ef6b4f678d0740860446b17ac8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c3d70 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4d6b13ef_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c3d70

// @f4 0x1402c3d80
// <lambda_4d6b13ef6b4f678d0740860446b17ac8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c3d90 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4d6b13ef(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c3d90

// @f4 0x1402c3fb0
// BGSSceneAction::SetActionComplete   bgssceneaction.h:154
namespace f4m_1402c3fc0 {
class FlaggedObject_1402c3fc0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual bool unk30();

    uint8_t field08[0x0C];
    uint8_t flags;
};

void BGSSceneAction_SetActionComplete(FlaggedObject_1402c3fc0* object, bool enable)
{
    if (enable && object->unk30())
        return;

    object->flags &= 0xFD;
    object->flags |= (uint8_t)((enable & 1) * 2);
}
}   // namespace f4m_1402c3fc0

// @f4 0x1429c00d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c00e0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c00e0

// @f4 0x1429c0130
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c0140 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c0140

// @f4 0x1429c0170
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c0180 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c0180

// @f4 0x1429c01d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c01e0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2ad4;
extern "C" float DAT_1458e2ad8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2ad4 = v;
    DAT_1458e2ad8 = v;
}
}   // namespace f4m_1429c01e0

// @f4 0x1429c0200
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c0210 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2ac4;
extern "C" float DAT_1458e2ac8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2ac4 = v;
    DAT_1458e2ac8 = v;
}
}   // namespace f4m_1429c0210

// @f4 0x142b62200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b62210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b62210
