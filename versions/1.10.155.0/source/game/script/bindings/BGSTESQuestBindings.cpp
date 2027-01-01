#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include <utility>
#include <cstdint>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x141448ca0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141448cb0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141448cb0

// @f4 0x141448cf0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141448d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141448d00

// @f4 0x141448d40
// <lambda_3aa5d32dad945a536724fddc0153adf6>::operator()   bgsbasealias.h:166
namespace f4m_141448d50 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_3aa5d32d_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141448d50

// @f4 0x141448d70
// <lambda_3aa5d32dad945a536724fddc0153adf6>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141448d80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_3aa5d32d(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141448d80

// @f4 0x141448da0
// GameScript::`anonymous namespace'::mem_Quest_CompleteQuest   bgstesquestbindings.cpp:31
namespace f4m_141448db0 {
struct Arg2;

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

extern char DAT_142cde780[];
void TESQuest_SetCompleted(Arg2*, unsigned char);
unsigned int GameScript_GetQuestFormIDToTrack(unsigned __int64);
void GameScript_LogFormError(Arg2*, void*, unsigned __int64, unsigned int, unsigned int);

void GameScript_mem_Quest_CompleteQuest(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2)
{
	TESQuest_SetCompleted(apArg2, 1);
	unsigned int v0 = apArg2->u14;
	unsigned int r1 = GameScript_GetQuestFormIDToTrack(auiArg0);
	if ((unsigned int)r1 == v0)
	{
	GameScript_LogFormError(apArg2, DAT_142cde780, auiArg0, (unsigned int)auiArg1, 0);
	}
}
}   // namespace f4m_141448db0

// @f4 0x141448e10
// GameScript::`anonymous namespace'::mem_Quest_HasObjective   bgstesquestbindings.cpp:52
namespace f4m_141448e20 {
void* TESQuest_GetObjective(void* object, unsigned int index);

// src: reasoned; true when TESQuest_GetObjective finds something for the last two arguments. Name unknown.
bool GameScript_mem_Quest_HasObjective(void* unused0, void* unused1, void* object, unsigned int index)
{
    return TESQuest_GetObjective(object, index) != 0;
}
}   // namespace f4m_141448e20

// @f4 0x141448e30
// GameScript::`anonymous namespace'::mem_Quest_IsStageDone   bgstesquestbindings.cpp:65
namespace f4m_141448e40 {
// src: PC_PDB_2019 0x141448e40
// GameScript::`anonymous namespace'::mem_Quest_IsStageDone (Game/Script/Bindings/BGSTESQuestBindings.cpp): the
// Papyrus Quest.IsStageDone native; stage indices past 16 bits are reported as an error.

// src: PC_PDB_2019 (TESQuest, reduced)
class TESQuest : public TESForm
{
public:
    bool IsStageDone(unsigned short ausStage);
};

namespace BSScript
{
    class IVirtualMachine;

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity);
}

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace GameScript
{
    namespace
    {
        bool mem_Quest_IsStageDone(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf,
                                   unsigned int arg1)
        {
            if (arg1 <= 0xffff)
                return apSelf->IsStageDone((unsigned short)arg1);

            char acBuffer[260];
            FormatTextBuffer(acBuffer, sizeof(acBuffer), "stage index %u is out of range", arg1);
            LogFormError(apSelf, acBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
            return false;
        }
    }
}
}   // namespace f4m_141448e40

// @f4 0x141448eb0
// GameScript::`anonymous namespace'::mem_Quest_IsObjectiveCompleted   bgstesquestbindings.cpp:85
namespace f4m_141448ec0 {
// Engine text formatter, bound to the symbol in the executable.
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

struct QuestObjective
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t state; // 0x1F
};

extern QuestObjective* TESQuest_GetObjective(void* context, unsigned int objectiveId);
extern void GameScript_LogFormError(void* context, const char* message, void* source, unsigned int objectiveId, int severity);

// Returns whether a quest objective is in a valid reporting state; an unknown id is logged instead.
// src: reasoned name from the format string "unknown quest objective %u" in the executable.
bool IsQuestObjectiveStateValid(void* a1, unsigned int a2, void* a3, unsigned int a4)
{
    QuestObjective* objective = TESQuest_GetObjective(a3, a4);
    if (objective)
    {
        switch (objective->state)
        {
        case 2:
        case 3:
            return true;
        default:
            return false;
        }
    }

    char text[0x104];
    FormatTextBuffer(text, sizeof(text), "unknown quest objective %u", a4);
    GameScript_LogFormError(a3, text, a1, a2, 2);
    return false;
}
}   // namespace f4m_141448ec0

// @f4 0x141448f50
// GameScript::`anonymous namespace'::mem_Quest_IsObjectiveDisplayed   bgstesquestbindings.cpp:106
namespace f4m_141448f60 {
int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142db1680[];

struct Objective_141448f60 { char pad[0x1f]; uint8_t type; };

Objective_141448f60* TESQuest_GetObjective(void* quest, uint32_t id);
void GameScript_LogFormError(void* quest, const char* text, void* owner, uint32_t arg, int level);

bool GameScript_mem_Quest_IsObjectiveDisplayed(void* owner, uint32_t arg, void* quest, uint32_t id)
{
    Objective_141448f60* o = TESQuest_GetObjective(quest, id);
    if (o)
    {
        uint8_t t = o->type;
        if (((uint8_t)(t - 1) & 0xf9) == 0 && t != 7)
            return true;
    }
    else
    {
        char buffer[260];
        BSsprintf(buffer, sizeof(buffer), DAT_142db1680, id);
        GameScript_LogFormError(quest, buffer, owner, arg, 2);
    }
    return false;
}
}   // namespace f4m_141448f60

// @f4 0x141448ff0
// GameScript::`anonymous namespace'::mem_Quest_IsObjectiveFailed   bgstesquestbindings.cpp:127
namespace f4m_141449000 {
extern const char DAT_142db1680[];
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct BGSQuestObjective {
    uint8_t unk00[0x1f];
    uint8_t state;
};

class TESQuest;
BGSQuestObjective* TESQuest_GetObjective(TESQuest* quest, uint32_t index);
void GameScript_LogFormError(TESQuest* quest, const char* message, void* context, uint32_t stackID, uint32_t severity);

struct QuestFunctions {
    bool GameScript_mem_Quest_IsObjectiveFailed(uint32_t stackID, TESQuest* quest, uint32_t index);
};

// Returns whether the objective is completed or failed; logs unknown objectives.
bool QuestFunctions::GameScript_mem_Quest_IsObjectiveFailed(uint32_t stackID, TESQuest* quest, uint32_t index) {
    BGSQuestObjective* objective = TESQuest_GetObjective(quest, index);
    if (objective) {
        bool done = objective->state == 4 || objective->state == 5;
        return done;
    }
    char buffer[0x104];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_142db1680, index);
    GameScript_LogFormError(quest, buffer, this, stackID, 2);
    return false;
}
}   // namespace f4m_141449000

// @f4 0x141449090
// GameScript::`anonymous namespace'::mem_Quest_Reset   bgstesquestbindings.cpp:146
namespace f4m_1414490a0 {
// GameScript::`anonymous namespace'::mem_Quest_Reset
// src: PC_PDB_2019 0x1414490a0
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger { enum Severity { kInfo = 0, kWarning, kError }; }
}

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};

class TESQuest : public TESForm
{
public:
    char pad18[0xdc];
    volatile unsigned char ucFlags; // +0xf4
    void ResetQuest();
    bool IsRunning() const { unsigned char f = ucFlags; return f & 1; }
    bool StartsEnabled() const { unsigned char f = ucFlags >> 4; return f & 1; }
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);
    void BeginShutDownQuest(TESQuest* apQuest);
};
extern BGSStoryTeller* DAT_1458d0778; // BGSStoryTeller::pinstanceS

namespace GameScript {
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
void GameScript_mem_Quest_Reset(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf)
{
    apSelf->ResetQuest();
    bool bStartEnabled = apSelf->StartsEnabled();
    if (apSelf->IsRunning() != bStartEnabled)
    {
        if (bStartEnabled)
            DAT_1458d0778->BeginStartUpQuest(apSelf);
        else
            DAT_1458d0778->BeginShutDownQuest(apSelf);
    }
    unsigned int uiFormID = apSelf->formID;
    if (GetQuestFormIDToTrack(*apVM) == uiFormID)
        LogFormError(apSelf, "Quest reset", apVM, auiStackID, BSScript::ErrorLogger::kInfo);
}
}
}

void (*keep_1414490a0)(BSScript::IVirtualMachine*, unsigned int, TESQuest*) = &GameScript::GameScript_mem_Quest_Reset;
}   // namespace f4m_1414490a0

// @f4 0x141449140
// GameScript::`anonymous namespace'::mem_Quest_SetObjectiveCompleted   bgstesquestbindings.cpp:176
namespace f4m_141449150 {
namespace BSScript
{
class IVirtualMachine;
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
}
} // namespace BSScript

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};

enum QUEST_OBJECTIVE_STATE
{
    QUEST_OBJECTIVE_DORMANT,
    QUEST_OBJECTIVE_DISPLAYED,
    QUEST_OBJECTIVE_COMPLETED,
    QUEST_OBJECTIVE_COMPLETED_DISPLAYED,
    QUEST_OBJECTIVE_FAILED,
    QUEST_OBJECTIVE_FAILED_DISPLAYED
};

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    bool IsCompleted() const { return cState == QUEST_OBJECTIVE_COMPLETED || cState == QUEST_OBJECTIVE_COMPLETED_DISPLAYED; }
    bool IsFailed() const { return cState == QUEST_OBJECTIVE_FAILED || cState == QUEST_OBJECTIVE_FAILED_DISPLAYED; }
    bool IsCompletedOrFailed() const { return IsCompleted() || IsFailed(); }
    bool IsDisplayed() const { return cState == QUEST_OBJECTIVE_DISPLAYED || cState == QUEST_OBJECTIVE_COMPLETED_DISPLAYED || cState == QUEST_OBJECTIVE_FAILED_DISPLAYED; }
    void SetState(QUEST_OBJECTIVE_STATE aeState);

    char pad00[0x1f];
    unsigned char cState;
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    BGSQuestObjective* GetObjective(unsigned int auiIndex);
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449150
void mem_Quest_SetObjectiveCompleted(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf, unsigned int arg1, bool arg2)
{
    BGSQuestObjective* pObjective = apSelf->GetObjective(arg1);
    if (pObjective)
    {
        if (arg2)
        {
            if (!pObjective->IsCompletedOrFailed())
                pObjective->SetState(pObjective->IsDisplayed() ? QUEST_OBJECTIVE_COMPLETED_DISPLAYED : QUEST_OBJECTIVE_COMPLETED);
        }
        else
        {
            if (pObjective->IsCompletedOrFailed())
                pObjective->SetState(pObjective->IsDisplayed() ? QUEST_OBJECTIVE_DISPLAYED : QUEST_OBJECTIVE_DORMANT);
        }
        if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, 1024, "Objective %u %s", arg1, arg2 ? "completed" : "not completed");
            LogFormError(apSelf, sbuffer, apVM, auiStackID, BSScript::ErrorLogger::kInfo);
        }
    }
    else
    {
        char serrorBuffer[260];
        FormatTextBuffer(serrorBuffer, 260, "unknown quest objective %u", arg1);
        LogFormError(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_141449150

// @f4 0x1414492a0
// GameScript::`anonymous namespace'::mem_Quest_SetObjectiveDisplayed   bgstesquestbindings.cpp:222
namespace f4m_1414492b0 {
// src: PC_PDB_2019 0x1414492b0
struct BGSQuestObjective_1414492b0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10;
    uint32_t unk18; uint16_t unk1C; uint8_t unk1E; uint8_t eType;
};
struct IVirtualMachine_1414492b0;
struct TESQuest_1414492b0 {
    uint64_t unk00; uint64_t unk08; uint32_t unk10; uint32_t formID14;
    uint8_t unk18[0xf4 - 0x18];
    volatile uint8_t flagsF4;
};
extern "C" {
BGSQuestObjective_1414492b0* TESQuest_GetObjective(TESQuest_1414492b0* quest, uint32_t objectiveID);
void BGSQuestObjective_SetState(BGSQuestObjective_1414492b0* objective, uint32_t state);
uint32_t GameScript_GetQuestFormIDToTrack(const IVirtualMachine_1414492b0* vm);
void GameScript_LogFormError(const TESQuest_1414492b0* form, const char* message, IVirtualMachine_1414492b0* vm, uint32_t stackID, uint32_t severity);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
}
extern char DAT_142db16c0[];
extern char DAT_142db16d0[];
extern char DAT_142db16e0[];
extern char DAT_142db1680[];

void GameScript_mem_Quest_SetObjectiveDisplayed(IVirtualMachine_1414492b0* apVM, uint32_t auiStackID, TESQuest_1414492b0* apSelf, uint32_t arg1, bool arg2, bool arg3)
{
    BGSQuestObjective_1414492b0* objective = TESQuest_GetObjective(apSelf, arg1);
    if (objective) {
        uint8_t f = (uint8_t)(apSelf->flagsF4 >> (uint8_t)1);
        if ((uint8_t)(f & (uint8_t)1)) return;
        if (arg2) {
            uint8_t type = objective->eType;
            uint32_t adj = type - 1;
            if ((adj & 0xf9) != 0 || type == 7 || arg3)
                BGSQuestObjective_SetState(objective, 1);

        } else {
            BGSQuestObjective_SetState(objective, 0);
        }
        uint32_t expected = apSelf->formID14;
        if (GameScript_GetQuestFormIDToTrack(apVM) != expected)
            return;
        char buffer[0x400];
        BSsprintf(buffer, sizeof(buffer), DAT_142db16c0, arg1, arg2 ? DAT_142db16d0 : DAT_142db16e0);
        GameScript_LogFormError(apSelf, buffer, apVM, auiStackID, 0);
    } else {
        char buffer[0x104];
        BSsprintf(buffer, sizeof(buffer), DAT_142db1680, arg1);
        GameScript_LogFormError(apSelf, buffer, apVM, auiStackID, 2);
    }
}
}   // namespace f4m_1414492b0

// @f4 0x1414493f0
// GameScript::`anonymous namespace'::mem_Quest_SetObjectiveFailed   bgstesquestbindings.cpp:263
namespace f4m_141449400 {
// src: PC_PDB_2019 0x141449400
struct BGSQuestObjective_141449400 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10;
    uint32_t unk18; uint16_t unk1C; uint8_t unk1E; uint8_t state1F;
};
struct IVirtualMachine_141449400;
struct TESQuest_141449400 {
    uint64_t unk00; uint64_t unk08; uint32_t unk10; uint32_t formID14;
    uint8_t unk18[0xf4 - 0x18];
    volatile uint8_t flagsF4;
};
extern "C" {
BGSQuestObjective_141449400* TESQuest_GetObjective(TESQuest_141449400* quest, uint32_t objectiveID);
void BGSQuestObjective_SetState(BGSQuestObjective_141449400* objective, uint32_t state);
uint32_t GameScript_GetQuestFormIDToTrack(const IVirtualMachine_141449400* vm);
void GameScript_LogFormError(const TESQuest_141449400* form, const char* message, IVirtualMachine_141449400* vm, uint32_t stackID, uint32_t severity);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
}
extern char DAT_142c9c63c[];
extern char DAT_142db16c0[];
extern char DAT_142db16f0[];
extern char DAT_142db1680[];

void GameScript_mem_Quest_SetObjectiveFailed(IVirtualMachine_141449400* apVM, uint32_t auiStackID, TESQuest_141449400* apSelf, uint32_t arg1, bool arg2)
{
    BGSQuestObjective_141449400* objective = TESQuest_GetObjective(apSelf, arg1);
    if (objective) {
        uint8_t f = (uint8_t)(apSelf->flagsF4 >> (uint8_t)1);
        if ((uint8_t)(f & (uint8_t)1)) return;
        if (arg2) {
            uint8_t state = objective->state1F;
            if (!((uint8_t)(state - 2) <= 3)) {
            bool one = (1 == state);
            if (one == false) one = (bool)(0);
            BGSQuestObjective_SetState(objective, one ? 5 : 4);

            }
        } else {
            BGSQuestObjective_SetState(objective, 0);
        }
        uint32_t expected = apSelf->formID14;
        if (GameScript_GetQuestFormIDToTrack(apVM) != expected)
            return;
        char buffer[0x400];
        BSsprintf(buffer, sizeof(buffer), DAT_142db16c0, arg1, arg2 ? DAT_142c9c63c : DAT_142db16f0);
        GameScript_LogFormError(apSelf, buffer, apVM, auiStackID, 0);
    } else {
        char buffer[0x104];
        BSsprintf(buffer, sizeof(buffer), DAT_142db1680, arg1);
        GameScript_LogFormError(apSelf, buffer, apVM, auiStackID, 2);
    }
}
}   // namespace f4m_141449400

// @f4 0x1414498d0
// GameScript::`anonymous namespace'::mem_Quest_Stop   bgstesquestbindings.cpp:399
namespace f4m_1414498e0 {
// GameScript_mem_Quest_Stop: quest-stopped handler: stops the quest's running stage when flagged, and when
// the quest is the one this task waits for, finishes the task with "Quest stopped".

struct StoppedQuest
{
    void TESQuest_SetEnabled(bool a_unk);
    void GameScript_LogFormError(const char* a_reason, struct QuestWaitTask* a_task, unsigned int a_stackID, int a_unk);

    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0xdc];
    unsigned char flags;
};

struct QuestWaitTask
{
    void GameScript_mem_Quest_Stop(unsigned int a_stackID, StoppedQuest* a_quest);
    unsigned int GameScript_GetQuestFormIDToTrack();
};

void QuestWaitTask::GameScript_mem_Quest_Stop(unsigned int a_stackID, StoppedQuest* a_quest)
{
    if (a_quest->flags & 1) {
        a_quest->TESQuest_SetEnabled(false);
    }
    unsigned int questID = a_quest->formID;
    if (GameScript_GetQuestFormIDToTrack() == questID) {
        a_quest->GameScript_LogFormError("Quest stopped", this, a_stackID, 0);
    }
}
}   // namespace f4m_1414498e0

// @f4 0x141449950
// GameScript::BindTESQuestTypeToScript   bgstesquestbindings.cpp:418
namespace f4m_141449960 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 80 as "Quest".  src: STRING "Quest"
void GameScript_BindTESQuestTypeToScript(Holder* holder)
{
    holder->sink->Report(80, "Quest");
}
}   // namespace f4m_141449960

// @f4 0x141449970
// GameScript::BindTESQuestToScript   bgstesquestbindings.cpp:425
namespace f4m_141449980 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void f_2_mem_Quest_CompleteAllObjectives_Quest_CompleteAllObjectives();
extern const void* const DAT_142db17d8[];
void GameScript_mem_Quest_CompleteQuest();
void f_3_mem_Quest_FailAllObjectives_Quest_FailAllObjectives();
void f_4_mem_Quest_GetAlias_Quest_GetAlias();
NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_5_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID();
extern const void* const DAT_142db1968[];
void GameScript_mem_Quest_HasObjective();
extern const void* const DAT_142db1a48[];
void f_6_mem_Quest_IsActive_Quest_IsActive();
extern const void* const DAT_142db1b18[];
void f_7_mem_Quest_IsCompleted_Quest_IsCompleted();
void GameScript_mem_Quest_IsObjectiveCompleted();
void GameScript_mem_Quest_IsObjectiveDisplayed();
void GameScript_mem_Quest_IsObjectiveFailed();
void f_8_mem_Quest_IsRunning_Quest_IsRunning();
void GameScript_mem_Quest_IsStageDone();
void f_9_mem_Quest_IsStarting_Quest_IsStarting();
void f_10_mem_Quest_IsStopping_Quest_IsStopping();
void f_11_mem_Quest_IsStopped_Quest_IsStopped();
void GameScript_mem_Quest_Reset();
void f_12_mem_Quest_ResetSpeechChallenges_Quest_ResetSpeechChallenges();
void f_13_mem_Quest_SetActive_Quest_SetActive();
extern const void* const DAT_142db1c88[];
void GameScript_latentMem_Quest_SetCurrentStageID();
extern const void* const DAT_142db1d58[];
extern const void* const DAT_142db1e18[];
void GameScript_mem_Quest_SetObjectiveCompleted();
extern const void* const DAT_142db1ed8[];
void GameScript_mem_Quest_SetObjectiveDisplayed();
extern const void* const DAT_142db1f98[];
void GameScript_mem_Quest_SetObjectiveFailed();
void GameScript_latentMem_Quest_Start();
extern const void* const DAT_142db2058[];
void GameScript_mem_Quest_Stop();
void f_14_mem_Quest_UpdateCurrentInstanceGlobal_Quest_UpdateCurrentInstanceGlobal();
NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
extern void *DAT_145adcff0;
extern char DAT_145adefb0;
void *GameScript_QuestCallbackMgr_ctor(void *);

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    function->parameters[2].type = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructLatentFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result)
{
    ConstructFunction0(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction0(function, name, scriptClass, callback, baseDispatch, dispatch, result)
        : 0;
}


void GameScript_BindTESQuestToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    if (!DAT_145adcff0)
        DAT_145adcff0 = GameScript_QuestCallbackMgr_ctor(&DAT_145adefb0);
    machine->BindNativeMethod(NewFunction0("CompleteAllObjectives", "Quest", f_2_mem_Quest_CompleteAllObjectives_Quest_CompleteAllObjectives, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("CompleteQuest", "Quest", GameScript_mem_Quest_CompleteQuest, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("FailAllObjectives", "Quest", f_3_mem_Quest_FailAllObjectives_Quest_FailAllObjectives, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor, "GetAlias", "Quest", f_4_mem_Quest_GetAlias_Quest_GetAlias, machine));
    machine->BindNativeMethod(NewFunction0("GetCurrentStageID", "Quest", f_5_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID, DAT_142db1968, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("HasObjective", "Quest", GameScript_mem_Quest_HasObjective, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsActive", "Quest", f_6_mem_Quest_IsActive_Quest_IsActive, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsCompleted", "Quest", f_7_mem_Quest_IsCompleted_Quest_IsCompleted, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("IsObjectiveCompleted", "Quest", GameScript_mem_Quest_IsObjectiveCompleted, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("IsObjectiveDisplayed", "Quest", GameScript_mem_Quest_IsObjectiveDisplayed, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("IsObjectiveFailed", "Quest", GameScript_mem_Quest_IsObjectiveFailed, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsRunning", "Quest", f_8_mem_Quest_IsRunning_Quest_IsRunning, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("IsStageDone", "Quest", GameScript_mem_Quest_IsStageDone, DAT_142db1a48, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsStarting", "Quest", f_9_mem_Quest_IsStarting_Quest_IsStarting, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsStopping", "Quest", f_10_mem_Quest_IsStopping_Quest_IsStopping, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsStopped", "Quest", f_11_mem_Quest_IsStopped_Quest_IsStopped, DAT_142db1b18, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Reset", "Quest", GameScript_mem_Quest_Reset, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("ResetSpeechChallenges", "Quest", f_12_mem_Quest_ResetSpeechChallenges_Quest_ResetSpeechChallenges, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction1("SetActive", "Quest", f_13_mem_Quest_SetActive_Quest_SetActive, DAT_142db1c88, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewLatentFunction1("SetCurrentStageID", "Quest", GameScript_latentMem_Quest_SetCurrentStageID, DAT_142db1d58, DAT_142db1e18, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction2("SetObjectiveCompleted", "Quest", GameScript_mem_Quest_SetObjectiveCompleted, DAT_142db1ed8, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction3("SetObjectiveDisplayed", "Quest", GameScript_mem_Quest_SetObjectiveDisplayed, DAT_142db1f98, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("SetObjectiveFailed", "Quest", GameScript_mem_Quest_SetObjectiveFailed, DAT_142db1ed8, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewLatentFunction0("Start", "Quest", GameScript_latentMem_Quest_Start, DAT_142db1b18, DAT_142db2058, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Stop", "Quest", GameScript_mem_Quest_Stop, DAT_142db17d8, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_2, "UpdateCurrentInstanceGlobal", "Quest", f_14_mem_Quest_UpdateCurrentInstanceGlobal_Quest_UpdateCurrentInstanceGlobal, machine));
    context.Leave();
}
}   // namespace f4m_141449980

// @f4 0x14144aa60
// `GameScript::BindTESQuestToScript'::`2'::mem_Quest_CompleteAllObjectives::Quest_CompleteAllObjectives   bgstesquestbindings.cpp:428
namespace f4m_14144aa70 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESQuest_SetAllObjectivesComplete(void*, void*, void*);

void f_2_mem_Quest_CompleteAllObjectives_Quest_CompleteAllObjectives_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESQuest_SetAllObjectivesComplete(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aa70

// @f4 0x14144aa70
// `GameScript::BindTESQuestToScript'::`3'::mem_Quest_FailAllObjectives::Quest_FailAllObjectives   bgstesquestbindings.cpp:430
namespace f4m_14144aa80 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESQuest_SetAllObjectivesFailed(void*, void*, void*);

void f_3_mem_Quest_FailAllObjectives_Quest_FailAllObjectives_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESQuest_SetAllObjectivesFailed(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aa80

// @f4 0x14144aa80
// `GameScript::BindTESQuestToScript'::`4'::mem_Quest_GetAlias::Quest_GetAlias   bgstesquestbindings.cpp:431
namespace f4m_14144aa90 {
namespace BSScript { class IVirtualMachine; }
class BGSBaseAlias;
class TESQuest
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

// src: STRING "GetAlias" (native function of the script class Quest)
BGSBaseAlias* mem_Quest_GetAlias(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest, unsigned int auiAliasID)
{
    return apQuest->GetAlias(auiAliasID);
}

}
}   // namespace f4m_14144aa90

// @f4 0x14144aaa0
// `GameScript::BindTESQuestToScript'::`5'::mem_Quest_GetCurrentStageID::Quest_GetCurrentStageID   bgstesquestbindings.cpp:432
namespace f4m_14144aab0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESQuest_GetCurrentStage(void*, void*, void*);

void f_5_mem_Quest_GetCurrentStageID_Quest_GetCurrentStageID_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESQuest_GetCurrentStage(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aab0

// @f4 0x14144aab0
// `GameScript::BindTESQuestToScript'::`6'::mem_Quest_IsActive::Quest_IsActive   bgstesquestbindings.cpp:434
namespace f4m_14144aac0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESQuest_GetActive(void*, void*, void*);

void f_6_mem_Quest_IsActive_Quest_IsActive_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESQuest_GetActive(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aac0

// @f4 0x14144aac0
// `GameScript::BindTESQuestToScript'::`7'::mem_Quest_IsCompleted::Quest_IsCompleted   bgstesquestbindings.cpp:435
namespace f4m_14144aad0 {
struct Record_14144aad0
{
    unsigned char unknown[0xf4];
    unsigned short value;
};

unsigned f_7_mem_Quest_IsCompleted_Quest_IsCompleted_2(void*, void*, const Record_14144aad0* self)
{
    return (self->value >> 1) & 1;
}
}   // namespace f4m_14144aad0

// @f4 0x14144aae0
// `GameScript::BindTESQuestToScript'::`8'::mem_Quest_IsRunning::Quest_IsRunning   bgstesquestbindings.cpp:439
namespace f4m_14144aaf0 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsRunning" (native function of the script class Quest)
bool mem_Quest_IsRunning(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return apQuest->QEnabled() && !apQuest->QStartStopPending() && !apQuest->pPendingStart;
}

}
}   // namespace f4m_14144aaf0

// @f4 0x14144ab10
// `GameScript::BindTESQuestToScript'::`9'::mem_Quest_IsStarting::Quest_IsStarting   bgstesquestbindings.cpp:441
namespace f4m_14144ab20 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStarting" (native function of the script class Quest)
bool mem_Quest_IsStarting(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return apQuest->QEnabled() && (apQuest->QStartStopPending() || apQuest->pPendingStart);
}

}
}   // namespace f4m_14144ab20

// @f4 0x14144ab40
// `GameScript::BindTESQuestToScript'::`10'::mem_Quest_IsStopping::Quest_IsStopping   bgstesquestbindings.cpp:442
namespace f4m_14144ab50 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStopping" (native function of the script class Quest)
bool mem_Quest_IsStopping(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return !apQuest->QEnabled() && apQuest->QStartStopPending();
}

}
}   // namespace f4m_14144ab50

// @f4 0x14144ab70
// `GameScript::BindTESQuestToScript'::`11'::mem_Quest_IsStopped::Quest_IsStopped   bgstesquestbindings.cpp:443
namespace f4m_14144ab80 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStopped" (native function of the script class Quest)
bool mem_Quest_IsStopped(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return !apQuest->QEnabled() && !apQuest->QStartStopPending();
}

}
}   // namespace f4m_14144ab80

// @f4 0x14144aba0
// `GameScript::BindTESQuestToScript'::`12'::mem_Quest_ResetSpeechChallenges::Quest_ResetSpeechChallenges   bgstesquestbindings.cpp:445
namespace f4m_14144abb0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESQuest_ResetAllSpeechChallenges(void*, void*, void*);

void f_12_mem_Quest_ResetSpeechChallenges_Quest_ResetSpeechChallenges_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESQuest_ResetAllSpeechChallenges(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144abb0

// @f4 0x14144abb0
// `GameScript::BindTESQuestToScript'::`13'::mem_Quest_SetActive::Quest_SetActive   bgstesquestbindings.cpp:446
namespace f4m_14144abc0 {
namespace BSScript { class IVirtualMachine; }
class TESQuest
{
public:
    void SetActive(bool abActive);
};

namespace GameScript {

// src: STRING "SetActive" (native function of the script class Quest)
void mem_Quest_SetActive(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest, bool abActive)
{
    apQuest->SetActive(abActive);
}

}
}   // namespace f4m_14144abc0

// @f4 0x14144abd0
// `GameScript::BindTESQuestToScript'::`14'::mem_Quest_UpdateCurrentInstanceGlobal::Quest_UpdateCurrentInstanceGlobal   bgstesquestbindings.cpp:453
namespace f4m_14144abe0 {
namespace BSScript { class IVirtualMachine; }
class TESGlobal;
class TESQuest
{
public:
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
};

namespace GameScript {

// src: STRING "UpdateCurrentInstanceGlobal" (native function of the script class Quest)
bool mem_Quest_UpdateCurrentInstanceGlobal(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest, TESGlobal* apGlobal)
{
    return apQuest->UpdateCurrentInstanceGlobal(apGlobal);
}

}
}   // namespace f4m_14144abe0

// @f4 0x14144abf0
// GameScript::CleanupTESQuestBindings   bgstesquestbindings.cpp:460
namespace f4m_14144ac00 {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct Singleton {
    virtual ~Singleton();
};

extern Singleton* DAT_145adcff0;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void GameScript_CleanupTESQuestBindings()
{
    AllocationContext context(0x17);
    if (DAT_145adcff0) {
        DAT_145adcff0->~Singleton();
        DAT_145adcff0 = 0;
    }
    context.Restore();
}
}   // namespace f4m_14144ac00

// @f4 0x14144ac60
// <lambda_2b03e299215523f59422b0c11311c7ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14144ac70 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2b03e299_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144ac70

// @f4 0x14144ace0
// <lambda_69ec0daccd22b9c5154814a91962928e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14144acf0 {
struct Callback;
struct EventTable { void* buckets; };
struct EventRegistry
{
    uint8_t registryState[0x200];
    EventTable events;
};

extern EventRegistry* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(EventTable* table, Callback* callback, uint32_t eventId);

bool lambda_69ec0dac_op_call(const uint32_t* eventId, Callback* const* callbackSlot)
{
    Callback* callback = *callbackSlot;
    if (callback)
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->events, callback, *eventId);
    return false;
}
}   // namespace f4m_14144acf0

// @f4 0x14144ad70
// <lambda_767cd635f275b3603b2015bd4b1226a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14144ad80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_767cd635_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14144ad80

// @f4 0x14144ad90
// <lambda_767cd635f275b3603b2015bd4b1226a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14144ada0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_767cd635(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14144ada0

// @f4 0x14144ade0
// <lambda_310c70959d1c053a10dfabc3d16e906c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14144adf0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14144adf0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14144adf0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14144adf0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14144adf0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_310c7095_op_call(void* context, Entry14144adf0** item)
{
    EntryManager14144adf0* manager = DAT_1438ccfd0;
    Entry14144adf0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14144adf0

// @f4 0x14144ae30
// <lambda_310c70959d1c053a10dfabc3d16e906c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14144ae40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_310c7095(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14144ae40

// @f4 0x14144ae90
// BSScript::Internal::CreateVarFromValue<BGSBaseAlias>   bsscripttypetraitsobject.inl:44
namespace f4m_14144aea0 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa0: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0xa0, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0xa0, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14144aea0

// @f4 0x14144b0c0
// BSScript::Internal::BindCObject<BGSBaseAlias>   bsscripttypetraitsobject.inl:21
namespace f4m_14144b0d0 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0xa0, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_14144b0d0

// @f4 0x14144b190
// BSScript::NativeFunction0<TESQuest,unsigned int>::NativeFunction0<TESQuest,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b1a0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db1968[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db1968;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_14144b1a0

// @f4 0x14144b210
// BSScript::NativeFunction0<TESQuest,void>::NativeFunction0<TESQuest,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b220 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db17d8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db17d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_14144b220

// @f4 0x14144b290
// BSScript::NativeFunction0<TESQuest,bool>::NativeFunction0<TESQuest,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b2a0 {
extern char DAT_142db1b18;
extern __declspec(thread) int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_ctor_3(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142db1b18;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_14144b2a0

// @f4 0x14144b420
// BSScript::NativeFunction1<TESQuest,void,bool>::NativeFunction1<TESQuest,void,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b430 {
extern char DAT_142db1c88;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void NF_util_NativeFunctionBase_ctor(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_ctor_3(ScopeObject* object, void* first, void* second, void* extra)
{
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 1);
    object->vtable = &DAT_142db1c88;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_14144b430

// @f4 0x14144b4c0
// BSScript::NativeFunction1<TESQuest,bool,int>::NativeFunction1<TESQuest,bool,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b4d0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db1d58[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_4(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db1d58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_14144b4d0

// @f4 0x14144b560
// BSScript::NativeFunction1<TESQuest,bool,unsigned int>::NativeFunction1<TESQuest,bool,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b570 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db1a48[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_5(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db1a48;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_14144b570

// @f4 0x14144b700
// BSScript::NativeFunction2<TESQuest,void,unsigned int,bool>::NativeFunction2<TESQuest,void,unsigned int,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b710 {
class TESQuest;
typedef void (*QuestCallback)(TESQuest*, uint32_t, bool);

extern void* DAT_142db1ed8;
extern __declspec(thread) int32_t etMemContextS;

struct NativeQuestFunction;
void NF_util_NativeFunctionBase_ctor(NativeQuestFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kNone = 0, kInteger = 3, kBoolean = 5 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct NativeQuestFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    QuestCallback callback;

    NativeQuestFunction* BSScript_NativeFunction2_ctor(const char* name, const char* scriptClass, QuestCallback function);
};

NativeQuestFunction* NativeQuestFunction::BSScript_NativeFunction2_ctor(const char* name, const char* scriptClass,
                                                            QuestCallback function)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, false, 2);
    callback = function;
    dispatch = &DAT_142db1ed8;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kNone);
    parameters[0].type = ScriptType(ScriptType::kInteger);
    parameters[1].type = ScriptType(ScriptType::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace f4m_14144b710

// @f4 0x14144b7b0
// BSScript::NativeFunction3<TESQuest,void,unsigned int,bool,bool>::NativeFunction3<TESQuest,void,unsigned int,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144b7c0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db1f98[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db1f98;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_14144b7c0

// @f4 0x14144b880
// BSScript::NativeLatentFunction0<TESQuest,bool>::NativeLatentFunction0<TESQuest,bool>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_14144b890 {
extern const void* const DAT_142db2058; // BSScript::NativeLatentFunction0<TESQuest, bool> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<TESQuest, bool>: a latent native member function of TESQuest.
class TESQuestLatentNativeFunction0
{
public: // members
    typedef void* Callback;

    TESQuestLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_ctor_3(BSScript::TESQuestLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::TESQuestLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<TESQuest, bool> vtable); bool is script type 5
TESQuestLatentNativeFunction0::TESQuestLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction0_ctor_3(this, name, className, callback, extra);
    vtable = &DAT_142db2058;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14144b890

// @f4 0x14144b8d0
// BSScript::NativeLatentFunction1<TESQuest,bool,int>::NativeLatentFunction1<TESQuest,bool,int>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_14144b8e0 {
extern const void* const DAT_142db1e18; // BSScript::NativeLatentFunction1<TESQuest, bool, int> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESQuest, bool, int>: a latent native member function of TESQuest.
class TESQuestLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    TESQuestLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_ctor_4(BSScript::TESQuestLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESQuestLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESQuest, bool, int> vtable); bool is script type 5
TESQuestLatentNativeFunction1::TESQuestLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction1_ctor_4(this, name, className, callback, extra);
    vtable = &DAT_142db1e18;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14144b8e0

// @f4 0x14144b9e0
// BSScript::NativeFunction0<TESQuest,unsigned int>::`scalar deleting destructor'
namespace f4m_14144b9f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144b9f0

// @f4 0x14144ba40
// BSScript::NativeFunction0<TESQuest,void>::`scalar deleting destructor'
namespace f4m_14144ba50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144ba50

// @f4 0x14144baa0
// BSScript::NativeFunction0<TESQuest,bool>::`scalar deleting destructor'
namespace f4m_14144bab0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bab0

// @f4 0x14144bb00
// BSScript::NativeFunction1<TESQuest,BGSBaseAlias *,unsigned int>::`scalar deleting destructor'
namespace f4m_14144bb10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bb10

// @f4 0x14144bb60
// BSScript::NativeFunction1<TESQuest,void,bool>::`scalar deleting destructor'
namespace f4m_14144bb70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bb70

// @f4 0x14144bbc0
// BSScript::NativeFunction1<TESQuest,bool,int>::`scalar deleting destructor'
namespace f4m_14144bbd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bbd0

// @f4 0x14144bc20
// BSScript::NativeFunction1<TESQuest,bool,unsigned int>::`scalar deleting destructor'
namespace f4m_14144bc30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bc30

// @f4 0x14144bc80
// BSScript::NativeFunction1<TESQuest,bool,TESGlobal *>::`scalar deleting destructor'
namespace f4m_14144bc90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bc90

// @f4 0x14144bce0
// BSScript::NativeFunction2<TESQuest,void,unsigned int,bool>::`scalar deleting destructor'
namespace f4m_14144bcf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bcf0

// @f4 0x14144bd40
// BSScript::NativeFunction3<TESQuest,void,unsigned int,bool,bool>::`scalar deleting destructor'
namespace f4m_14144bd50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bd50

// @f4 0x14144bda0
// BSScript::NativeLatentFunction0<TESQuest,bool>::`scalar deleting destructor'
namespace f4m_14144bdb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144bdb0

// @f4 0x14144be00
// BSScript::NativeLatentFunction1<TESQuest,bool,int>::`scalar deleting destructor'
namespace f4m_14144be10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14144be10

// @f4 0x14144bfc0
// BSScript::NativeFunction0<TESQuest,void>::StubHandler<void,0,BSScript::NativeFunction0<TESQuest,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_14144bfd0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction0_StubHandler_CallStub: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction0_StubHandler_CallStub(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_14144bfd0

// @f4 0x14144c0a0
// BSScript::NativeFunction2<TESQuest,void,unsigned int,bool>::StubHandler<void,unsigned int,bool,0,BSScript::NativeFunction2<TESQuest,void,unsigned int,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_14144c0b0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction14144c0b0)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction_14144c0b0(void* stack, NativeFunction14144c0b0 function, uint32_t first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace f4m_14144c0b0

// @f4 0x14144c1a0
// BSScript::NativeFunction3<TESQuest,void,unsigned int,bool,bool>::StubHandler<void,unsigned int,bool,bool,0,BSScript::NativeFunction3<TESQuest,void,unsigned int,bool,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_14144c1b0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction14144c1b0)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second, bool third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction_14144c1b0(void* stack, NativeFunction14144c1b0 function, uint32_t first, bool second, bool third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace f4m_14144c1b0

// @f4 0x14144c2b0
// BSScript::NativeFunction1<TESQuest,void,bool>::StubHandler<void,bool,0,BSScript::NativeFunction1<TESQuest,void,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_14144c2c0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction1_StubHandler_CallStub_2(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_14144c2c0

// @f4 0x14144c390
// BSScript::NativeFunction0<TESQuest,bool>::StubHandler<bool,0,BSScript::NativeFunction0<TESQuest,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14144c3a0 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144c3a0
{
	TypeInfo_14144c3a0() {}
	explicit TypeInfo_14144c3a0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144c3a0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14144c3a0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14144c3a0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14144c3a0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144c3a0& operator=(Variable_14144c3a0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14144c3a0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14144c3a0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144c3a0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144c3a0

// @f4 0x14144c5f0
// BSScript::NativeFunction1<TESQuest,bool,TESGlobal *>::StubHandler<bool,TESGlobal *,0,BSScript::NativeFunction1<TESQuest,bool,TESGlobal *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14144c600 {
// The object the native function is bound to.
struct Self_14144c600;
// The native function's one argument; only passed on by reference here.
struct Param_14144c600;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14144c600;
struct VirtualMachine_14144c600;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144c600
{
	TypeInfo_14144c600() {}
	explicit TypeInfo_14144c600(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144c600
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14144c600(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14144c600(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14144c600() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144c600& operator=(Variable_14144c600&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14144c600 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub_3(Variable_14144c600& arSelf,
	bool (*apStub)(IVirtualMachine_14144c600*, unsigned int, Self_14144c600*, const Param_14144c600&), const Param_14144c600& p1,
	VirtualMachine_14144c600* apVM, unsigned int auiStackID, Variable_14144c600& arRetValue)
{
	Self_14144c600* pSelf = reinterpret_cast<Self_14144c600*>(BSScript_TypeTraits_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144c600 kResult(apStub(reinterpret_cast<IVirtualMachine_14144c600*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144c600

// @f4 0x14144c6d0
// BSScript::TypeTraits<BGSBaseAlias *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_14144c6e0 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_14144c6e0

// @f4 0x14144c700
// BSScript::TypeTraits<TESGlobal *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_14144c710 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_ExtractFromVariable_2(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14144c710(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14144c710

// @f4 0x14144c740
// BSScript::NativeFunction0<TESQuest,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c750 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c750

// @f4 0x14144c750
// BSScript::NativeFunction0<TESQuest,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c760 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c760

// @f4 0x14144c760
// BSScript::NativeFunction0<TESQuest,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c770 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c770

// @f4 0x14144c770
// BSScript::NativeFunction1<TESQuest,BGSBaseAlias *,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c780 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c780

// @f4 0x14144c780
// BSScript::NativeFunction1<TESQuest,void,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c790 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c790

// @f4 0x14144c790
// BSScript::NativeFunction1<TESQuest,bool,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c7a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c7a0

// @f4 0x14144c7a0
// BSScript::NativeFunction1<TESQuest,bool,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c7b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c7b0

// @f4 0x14144c7b0
// BSScript::NativeFunction1<TESQuest,bool,TESGlobal *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c7c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_5(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c7c0

// @f4 0x14144c7c0
// BSScript::NativeFunction2<TESQuest,void,unsigned int,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c7d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c7d0

// @f4 0x14144c7d0
// BSScript::NativeFunction3<TESQuest,void,unsigned int,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144c7e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144c7e0

// @f4 0x14144c7e0
// BSTSingletonSDM<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14144c7f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcff0;
extern SingletonSource DAT_145adefb0;
Singleton* GameScript_QuestCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145adcff0)
        DAT_145adcff0 = GameScript_QuestCallbackMgr_ctor(&DAT_145adefb0);
}
}   // namespace f4m_14144c7f0

// @f4 0x14144c810
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr> > >::InitSDM   bstsingleton.h:101
namespace f4m_14144c820 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcff0;
extern SingletonSource DAT_145adefb0;
Singleton* GameScript_QuestCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145adcff0)
        DAT_145adcff0 = GameScript_QuestCallbackMgr_ctor(&DAT_145adefb0);
}
}   // namespace f4m_14144c820

// @f4 0x14144c850
// BSTSingletonSDM<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14144c860 {
// GameScript::QuestCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_QuestCallbackMgr {
public:
    virtual ~GameScript_QuestCallbackMgr();
};

extern GameScript_QuestCallbackMgr* g_145adcff0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_QuestCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_QuestCallbackMgrSDM::KillSDM()
{
    if (g_145adcff0) {
        g_145adcff0->~GameScript_QuestCallbackMgr();
        g_145adcff0 = nullptr;
    }
}
}   // namespace f4m_14144c860

// @f4 0x14144c880
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr> > >::KillSDM   bstsingleton.h:128
namespace f4m_14144c890 {
// GameScript::QuestCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_QuestCallbackMgr {
public:
    virtual ~GameScript_QuestCallbackMgr();
};

extern GameScript_QuestCallbackMgr* g_145adcff0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>
struct GameScript_QuestCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_QuestCallbackMgrSDMBase::KillSDM()
{
    if (g_145adcff0) {
        g_145adcff0->~GameScript_QuestCallbackMgr();
        g_145adcff0 = nullptr;
    }
}
}   // namespace f4m_14144c890

// @f4 0x14144c8b0
// BSScript::NativeFunction0<TESQuest,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144c8c0 {
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESQuest, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_3(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESQuest, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144c8c0

// @f4 0x14144c910
// BSScript::NativeFunction0<TESQuest,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144c920 {
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESQuest, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESQuest, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144c920

// @f4 0x14144c970
// BSScript::NativeFunction0<TESQuest,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144c980 {
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESQuest, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_2(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESQuest, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144c980

// @f4 0x14144c9d0
// BSScript::NativeFunction1<TESQuest,BGSBaseAlias *,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144c9e0 {
class BGSBaseAlias;
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction1_StubHandler_CallStub_4(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESQuest, BGSBaseAlias*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    return NativeFunction1_StubHandler_CallStub_4(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_14144c9e0

// @f4 0x14144ca80
// BSScript::NativeFunction1<TESQuest,void,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144ca90 {
class TESQuest;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool NativeFunction1_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESQuest, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESQuest, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144ca90

// @f4 0x14144cb30
// BSScript::NativeFunction1<TESQuest,bool,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144cb40 {
class TESQuest;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 3 ? variable->value.i : 0;
}

bool NativeFunction1_StubHandler_CallStub_5(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESQuest, bool, int>::Callback callback, int arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_5(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESQuest, bool, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144cb40

// @f4 0x14144cbd0
// BSScript::NativeFunction1<TESQuest,bool,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144cbe0 {
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction1_StubHandler_CallStub_6(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESQuest, bool, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    return NativeFunction1_StubHandler_CallStub_6(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_14144cbe0

// @f4 0x14144cc80
// BSScript::NativeFunction1<TESQuest,bool,TESGlobal *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144cc90 {
class TESGlobal;
class TESQuest;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESGlobal* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESQuest, bool, TESGlobal*>::Callback callback, TESGlobal* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_3(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESQuest, bool, TESGlobal*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144cc90

// @f4 0x14144cd20
// BSScript::NativeFunction2<TESQuest,void,unsigned int,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144cd30 {
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, unsigned int arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_14144cd30

// @f4 0x14144ce20
// BSScript::NativeFunction3<TESQuest,void,unsigned int,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144ce30 {
class TESQuest;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction3_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, unsigned int arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : false;
    return NativeFunction3_StubHandler_CallStub(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_14144ce30

// @f4 0x14144cfb0
// BSScript::TypeTraits<BGSBaseAlias *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_14144cfc0 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 160, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_14144cfc0

// @f4 0x14144d030
// BSScript::TypeTraits<TESGlobal *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_14144d040 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 11, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_14144d040

// @f4 0x14144d0b0
// BSScript::TypeTraits<BGSBaseAlias const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_14144d0c0 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo_3(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 160, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_14144d0c0

// @f4 0x14144d140
// GameScript::QuestCallbackMgr::WaitForQuestStart   bgsgamescriptquestcallbackmgr.h:41
namespace f4m_14144d150 {
uint64_t GameScript_QuestCallbackMgr_WaitForQuestStartImpl(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint64_t);

uint64_t GameScript_QuestCallbackMgr_WaitForQuestStart(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = GameScript_QuestCallbackMgr_WaitForQuestStartImpl(arg1, arg2, 1, static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4), arg5);
    return callResult1;
}
}   // namespace f4m_14144d150

// @f4 0x14144d170
// GameScript::QuestCallbackMgr::WaitForQuestStart   bgsgamescriptquestcallbackmgr.h:45
namespace f4m_14144d180 {
void* GameScript_QuestCallbackMgr_WaitForQuestStartImpl(void* a, void* b, void* c, void* d, unsigned int e, void* f);

// src: reasoned; forwards to GameScript_QuestCallbackMgr_WaitForQuestStartImpl with two null arguments in between. Name unknown.
void* GameScript_QuestCallbackMgr_WaitForQuestStart_2(void* a, void* b, unsigned int e, void* f)
{
    return GameScript_QuestCallbackMgr_WaitForQuestStartImpl(a, b, 0, 0, e, f);
}
}   // namespace f4m_14144d180

// @f4 0x142adc990
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142adc9a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142adc9a0

// @f4 0x142adc9b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142adc9c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142adc9c0

// @f4 0x142adc9d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adc9e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adc9e0

// @f4 0x142adc9e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142adc9f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142adc9f0

// @f4 0x142adca00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142adca10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142adca10

// @f4 0x142adca20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142adca30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142adca30

// @f4 0x142adca40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142adca50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142adca50

// @f4 0x142adca60
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142adca70 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142adca70

// @f4 0x142adca90
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adcaa0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142adcaa0

// @f4 0x142adcac0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142adcad0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142adcad0

// @f4 0x142adcaf0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adcb00 {
// Constructs the "::State" fixed string for BSScript::Constants and registers the
// matching dynamic destructor with atexit.
extern const char DAT_142c56c40[]; // "::State"
extern unsigned char sStateVarNameC_f[];

void BSFixedString_ctor(void* fixedString, const char* stateName);
int atexit_f(void (*destructor)());
void BSScript_Constants_destroy_sStateVarNameC();

int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(sStateVarNameC_f, DAT_142c56c40);
    return atexit_f(&BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142adcb00

// @f4 0x142adcb20
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adcb30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142adcb30

// @f4 0x142adcb50
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142adcb60 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142adcb60

// @f4 0x142adcb80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142adcb90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adefa4;
extern float DAT_145adefa8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adefa4 = fBS2HkScaleSC_f;
	DAT_145adefa8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142adcb90

// @f4 0x142adcbb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142adcbc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adef94;
extern float DAT_145adef98;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adef94 = fHk2BSScaleSC;
	DAT_145adef98 = fHk2BSScaleSC;
}
}   // namespace f4m_142adcbc0

// @f4 0x142bfae90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bfaea0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bfaea0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfaea0

// @f4 0x142bfaf20
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfaf30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfaf30

// @f4 0x142bfaf30
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfaf40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfaf40

// @f4 0x142bfaf40
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfaf50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfaf50

// @f4 0x142bfaf50
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfaf60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfaf60

// @f4 0x142bfaf60
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfaf70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfaf70

// @f4 0x142bfaf70
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bfaf80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bfaf80
