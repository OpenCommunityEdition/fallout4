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
