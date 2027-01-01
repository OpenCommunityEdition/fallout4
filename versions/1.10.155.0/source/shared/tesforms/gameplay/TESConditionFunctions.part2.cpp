#include "f4_common.h"
#include <math.h>
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <cmath>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404c6db0
// Script::IsInCritStageConditionFunction   tesconditionfunctions.cpp:5035
namespace f4m_1404c6dc0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetCriticalStage() const { return m_criticalStage; }

    uint8_t pad20[0x378 - 0x20];
    int32_t m_criticalStage;            // 378
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

extern const char* pCriticalStageNames[];                 // critical stage names
extern const char DAT_142c94948[];                  // "IS"

// src: string in the executable (console command table: IsInCriticalStage, condition function)
bool Cmd_IsInCriticalStage_Eval(ConditionCheckParams& params, int32_t stage, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef->AsActor()) {
        if (params.m_actionRef) {
            Actor* actor = params.m_actionRef->AsActor();
            if (actor && actor->GetCriticalStage() == stage)
                result = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Actor %s in stage %s.", result == 1.0f ? DAT_142c94948 : "IS NOT",
            pCriticalStageNames[stage]);
    return true;
}
}   // namespace f4m_1404c6dc0

// @f4 0x1404c76b0
// Script::GetWithinDistanceConditionFunction   tesconditionfunctions.cpp:377
namespace f4m_1404c76c0 {
struct Reference;
struct ConsoleLog;

struct ConditionSubject {
    Reference* reference;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* DAT_1458e0ae0;

float TESObjectREFR_GetDistanceSqFromReference(Reference*, Reference*, bool, bool, bool);
void ConsoleLog_PrintLine(ConsoleLog*, const char*, ...);

bool Script_GetWithinDistanceConditionFunction(const ConditionSubject& subject, Reference* target,
                   uint64_t distanceLimit, float* result)
{
    const float radius = static_cast<float>(distanceLimit);
    const float outside = 0.0f;
    memcpy(result, &outside, sizeof(outside));

    Reference* reference = subject.reference;
    if (reference && target &&
        TESObjectREFR_GetDistanceSqFromReference(reference, target, true, false, true) < radius * radius) {
        *result = 1.0f;
    }

    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GetWithinDistance >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404c76c0

// @f4 0x1404c7760
// Script::GetWithinActivateDistanceConditionFunction   tesconditionfunctions.cpp:408
namespace f4m_1404c7770 {
class TESObjectREFR;

float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* from, TESObjectREFR* to, bool arg3, bool arg4, bool arg5);  // the squared distance between two references

extern float DAT_143758d90;             // the activate distance

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWithinActivateDistance, condition function)
bool Cmd_GetWithinActivateDistance_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESObjectREFR* other = (TESObjectREFR*)param1;
    if (params.m_actionRef && other) {
        const float activateDistance = DAT_143758d90;
        if (TESObjectREFR_GetDistanceSqFromReference(params.m_actionRef, other, true, false, true) < activateDistance * activateDistance)
            result = 1.0f;
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetWithinActivateDistance >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c7770

// @f4 0x1404c7a00
// Script::GetRelativeAngleConditionFunction   tesconditionfunctions.cpp:589
namespace f4m_1404c7a10 {
// stand-in: NiPoint3
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;                            // 00
    float y;                            // 04
    float z;                            // 08
};

// stand-in: TESObjectREFR (only the rotation is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0xc0];
    NiPoint3 m_angle;                   // c0 (radians)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
extern float DEG_360;                         // 2 pi
extern float RAD_TO_DEG;                         // degrees per radian (180 / pi)

// src: reasoned name (wraps an angle in radians into [0, 2 pi))
inline float NormalizeAngle(float angle)
{
    angle = fmodf(angle, DEG_360);
    if (angle < 0.0f)
        angle += DEG_360;
    return angle;
}

// src: string in the executable (console command table: GetRelativeAngle, condition function)
bool Cmd_GetRelativeAngle_Eval(ConditionCheckParams& params, TESObjectREFR* target, char axis, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    if (ref && target) {
        NiPoint3 angle = ref->m_angle - target->m_angle;
        switch (axis) {
        case 'X':
            result = RAD_TO_DEG * NormalizeAngle(angle.x);
            break;
        case 'Y':
            result = RAD_TO_DEG * NormalizeAngle(angle.y);
            break;
        case 'Z':
            result = RAD_TO_DEG * NormalizeAngle(angle.z);
            break;
        }
        if (Script_m_bSystemOutput)
            DAT_1458e0ae0->ConsoleLog_PrintLine("GetRelAng: %c >> %0.2f", axis, result);
    }
    return true;
}
}   // namespace f4m_1404c7a10

// @f4 0x1404c8290
// Script::GetLOSConditionFunction   tesconditionfunctions.cpp:964
namespace f4m_1404c82a0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the display name

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_RequestLOS(Actor* target, int32_t mode);            // whether this actor can see another actor
    bool PlayerCharacter_HasLOSToTarget(TESObjectREFR* target, bool& result);    // the player's line of sight check
};

extern Actor* TESObjectREFR_pPlayerRefr;                        // the actor the player controls
extern Actor* pPlayer;                        // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLineOfSight, condition function)
bool Cmd_GetLineOfSight_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    TESObjectREFR* target = (TESObjectREFR*)param1;
    if (!actor || !target)
        return true;
    if (actor == TESObjectREFR_pPlayerRefr) {
        bool flag = false;
        result = pPlayer->PlayerCharacter_HasLOSToTarget(target, flag) ? 1.0f : 0.0f;
    } else {
        Actor* targetActor = target->AsActor();
        if (targetActor)
            result = actor->Actor_RequestLOS(targetActor, 3) ? 1.0f : 0.0f;
    }
    if (Script_m_bSystemOutput) {
        if (result) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s sees %s", actor->TESObjectREFR_GetBaseFullName(), target->TESObjectREFR_GetBaseFullName());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s can't see %s", actor->TESObjectREFR_GetBaseFullName(), target->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace f4m_1404c82a0

// @f4 0x1404ca0a0
// Script::IsBleedingOutConditionFunction   tesconditionfunctions.cpp:8805
namespace f4m_1404ca0b0 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type, the base object and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: AIProcess
class AIProcess {
public:
    bool AIProcess_GetDyingFromBleedout();               // whether the actor is in its bleedout animation
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t GetLifeState() const { return (m_actorFlags >> 17) & 0xf; }

    uint8_t pad0e8[0x130 - 0xe8];
    uint32_t m_actorFlags;              // 130
    uint8_t pad134[0x300 - 0x134];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsBleedingOut, condition function)
bool Cmd_IsBleedingOut_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        const int32_t lifeState = actor->GetLifeState();
        if (lifeState == 7 || lifeState == 8
                || (actor->m_currentProcess && actor->m_currentProcess->AIProcess_GetDyingFromBleedout()))
            result = 1.0f;
    }
    if (Script_m_bSystemOutput && actor) {
        const char* negation = result == 1.0f ? "" : " NOT";
        ConsoleLog* log = DAT_1458e0ae0;
        log->ConsoleLog_PrintLine("%s is%s bleeding out.", actor->TESObjectREFR_GetBaseFullName(), negation);
    }
    return true;
}
}   // namespace f4m_1404ca0b0

// @f4 0x1404ca230
// Script::GetAllowFlyingConditionFunction   tesconditionfunctions.cpp:11696
namespace f4m_1404ca240 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_CanFly();               // whether the actor may fly
};

const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsAllowedToFly, condition function)
bool Cmd_IsAllowedToFly_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = (actor && actor->Actor_CanFly()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput && actor) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is allowed to fly.", TESObjectREFR_GetBaseFullName(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not allowed to fly.", TESObjectREFR_GetBaseFullName(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ca240

// @f4 0x1404ca2f0
// Script::GetCanFlyHereConditionFunction   tesconditionfunctions.cpp:12319
namespace f4m_1404ca300 {
class Actor;

// stand-in: TESObjectREFR (only the form type and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_CanFlyHere();               // whether the actor can fly where it is
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: CanFlyHere, condition function)
bool Cmd_CanFlyHere_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor)
        result = actor->Actor_CanFlyHere() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput) {
        if (actor) {
            ConsoleLog* log = DAT_1458e0ae0;
            if (result != 0.0f)
                log->ConsoleLog_PrintLine("%s can fly here.", params.m_actionRef->TESObjectREFR_GetBaseFullName());
            else
                log->ConsoleLog_PrintLine("%s cannot fly here.", params.m_actionRef->TESObjectREFR_GetBaseFullName());
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("The reference does not exist or is not an actor.");
        }
    }
    return true;
}
}   // namespace f4m_1404ca300

// @f4 0x1404cb930
// Script::GetHeadingAngleConditionFunction   tesconditionfunctions.cpp:3459
namespace f4m_1404cb940 {
class Actor;

float NiPoint3_GetZAngleFromVector(const NiPoint3& direction);     // the heading of a direction vector (radians)

// stand-in: TESObjectREFR (virtuals up to the heading getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458(); virtual void vf460();
    virtual void vf468(); virtual void vf470(); virtual void vf478(); virtual void vf480();
    virtual void vf488(); virtual void vf490(); virtual void vf498(); virtual void vf4A0();
    virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8(); virtual void vf4C0();
    virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8(); virtual void vf4E0();
    virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8(); virtual void vf500();
    virtual void vf508(); virtual void vf510(); virtual void vf518(); virtual void vf520();
    virtual void vf528(); virtual void vf530(); virtual void vf538(); virtual void vf540();
    virtual void vf548(); virtual void vf550(); virtual void vf558(); virtual void vf560();
    virtual void vf568(); virtual void vf570(); virtual void vf578(); virtual void vf580();
    virtual void vf588(); virtual void vf590(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8(); virtual void vf5C0();
    virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8(); virtual void vf5E0();
    virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8(); virtual void vf600();
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630();
    virtual float GetHeading();         // 638

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xd0 - 0x1b];
    __m128 m_position;                  // d0 (x, y, z and padding)
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
extern float DEG_180;             // pi
extern float DEG_360;             // 2 pi
extern float RAD_TO_DEG;             // degrees per radian

// src: string in the executable (console command table: GetHeadingAngle, condition function)
bool Cmd_GetHeadingAngle_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        TESObjectREFR* target = (TESObjectREFR*)param1;
        if (actor && target) {
            const __m128 d = _mm_sub_ps(target->m_position, actor->m_position);
            NiPoint3 delta;
            delta.x = _mm_cvtss_f32(d);
            delta.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
            delta.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
            if (delta.x != 0.0f || delta.y != 0.0f) {
                const float angle = NiPoint3_GetZAngleFromVector(delta) - actor->GetHeading();
                const float pi = DEG_180;
                const float twoPi = DEG_360;
                result = angle;
                while (!(result >= -pi))
                    result += twoPi;
                while (result > pi)
                    result -= twoPi;
                result = RAD_TO_DEG * result;
            }
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Heading Angle: %0.2f", result);
    return true;
}
}   // namespace f4m_1404cb940

// @f4 0x1404cd870
// Script::GetPCExpelledConditionFunction   tesconditionfunctions.cpp:4648
namespace f4m_1404cd880 {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// The faction's flag word (TESFaction, offset 0x58).
inline uint32_t FactionFlags(const void* faction)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(faction) + 0x58);
}

// Flag 2 of the faction's flag word.
inline bool FactionFlag2(const void* faction)
{
    return ((FactionFlags(faction) >> 2) & 1) != 0;
}

// Condition: 1 if the player is expelled from the faction in the first parameter, else 0.
// src: New Vegas twin (Script_GetPCExpelledConditionFunction, 0x005a20d0)
bool Script_GetPCExpelledConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    void* pFaction = apParam1;
    if (pFaction && FactionFlag2(pFaction))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f)
            ConsoleLog_PrintLine(DAT_1458e0ae0, "PC is expelled.");
        else
            ConsoleLog_PrintLine(DAT_1458e0ae0, "PC is not expelled.");
    }
    return true;
}
}   // namespace f4m_1404cd880

// @f4 0x1404cd8e0
// Script::GetPCFactionMurderConditionFunction   tesconditionfunctions.cpp:4671
namespace f4m_1404cd8f0 {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// The faction's flag word (TESFaction, offset 0x58).
inline uint32_t FactionFlags(const void* faction)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(faction) + 0x58);
}

// Flag 5 of the faction's flag word: the player murdered a member.
inline bool FactionFlag5(const void* faction)
{
    return ((FactionFlags(faction) >> 5) & 1) != 0;
}

// Condition: 1 if the player murdered a member of the faction in the first parameter, else 0.
// src: New Vegas twin (Script_GetPCFactionMurderConditionFunction, 0x005a2150)
bool Script_GetPCFactionMurderConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    void* pFaction = apParam1;
    if (pFaction && FactionFlag5(pFaction)) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "PC murdered a faction member.");
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "PC did not Murder a faction member.");
        }
    }
    return true;
}
}   // namespace f4m_1404cd8f0

// @f4 0x1404cd950
// Script::GetPlayerEnemyofFactionConditionFunction   tesconditionfunctions.cpp:4693
namespace f4m_1404cd960 {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
class TESFaction;

bool TESFaction_GetPCAnEnemy(TESFaction* faction);

// Condition: 1 if the player is an enemy of the faction in the first parameter, else 0.
// src: New Vegas twin (GetPCIsEnemyOfFaction, 0x005a21f0)
bool GetPCIsEnemyOfFaction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESFaction* pFaction = static_cast<TESFaction*>(apParam1);
    if (pFaction && TESFaction_GetPCAnEnemy(pFaction)) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "PC Is an Enemy of the faction.");
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "PC is not an enemy of this faction.");
        }
    }
    return true;
}
}   // namespace f4m_1404cd960

// @f4 0x1404cd9d0
// Script::GetPCFactionAttackConditionFunction   tesconditionfunctions.cpp:4715
namespace f4m_1404cd9e0 {
struct FactionCrimeState
{
    uint8_t factionData[0x58];
    uint32_t crimeFlags;
};

struct ConditionLog;
extern ConditionLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_GetPCFactionAttackConditionFunction(const void* subject, const FactionCrimeState* faction,
                   const void* context, float* result)
{
    *result = 0.0f;
    if (faction && ((static_cast<uint8_t>(faction->crimeFlags >> 4) & 1) == 1))
    {
        *result = 1.0f;
    }
    if (Script_m_bSystemOutput)
    {
        ConditionLog* log = DAT_1458e0ae0;
        if (0.0f != *result)
        {
            ConsoleLog_PrintLine(log, "PC attacked a faction member.");
        }
        else
        {
            ConsoleLog_PrintLine(log, "PC did not attack a faction member.");
        }
    }
    return true;
}
}   // namespace f4m_1404cd9e0

// @f4 0x1404ce4d0
// Script::GetUnconsciousConditionFunction   tesconditionfunctions.cpp:3230
namespace f4m_1404ce4e0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (movement and life state flags of an actor)
struct ActorState {
    uint8_t pad00[0x08];
    uint32_t m_flags1;                  // 08
    uint32_t m_flags2;                  // 0c
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
};

const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetUnconscious, condition function)
bool Cmd_GetUnconscious_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        if ((actor->m_actorState.m_flags1 & 0x1e0000) == 0x60000)
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            if (result != 0.0f) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s is unconscious", TESObjectREFR_GetBaseFullName(actor));
            } else {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s is not unconscious", TESObjectREFR_GetBaseFullName(actor));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404ce4e0

// @f4 0x1404ce580
// Script::GetRestrainedConditionFunction   tesconditionfunctions.cpp:3259
namespace f4m_1404ce590 {
// Thread-local flag tested before the result is printed to the console.
extern __declspec(thread) bool Script_m_bSystemOutput;

class TESObjectREFR {
public:
    uint8_t GetFormType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

class Actor : public TESObjectREFR {
public:
    uint32_t GetStateFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x130); }
};

class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

const char* TESObjectREFR_GetBaseFullName(Actor* actor);

struct ConditionValue {
    float value;
};

// Condition function: 1 when the subject actor is restrained.
bool GetRestrained(TESObjectREFR** subject, void* param1, void* param2, ConditionValue* result)  // src: STRING "GetRestrained"
{
    ConditionValue cleared = { 0.0f };
    *result = cleared;
    TESObjectREFR* ref = *subject;
    if (ref) {
        Actor* actor = ref->GetFormType() == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            if ((actor->GetStateFlags() & 0x1e0000) == 0xc0000)
                result->value = 1.0f;
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = DAT_1458e0ae0;
                if (result->value != 0.0f)
                    log->ConsoleLog_PrintLine("%s is restrained", TESObjectREFR_GetBaseFullName(actor));
                else
                    log->ConsoleLog_PrintLine("%s is not restrained", TESObjectREFR_GetBaseFullName(actor));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404ce590

// @f4 0x1404ce630
// Script::GetOffersServiceConditionFunction   tesconditionfunctions.cpp:5169
namespace f4m_1404ce640 {
class Actor;

// src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    const char* GetBaseFullName() const;
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor, f4decomp_symbols.json
class Actor : public TESObjectREFR {
public:
    bool CalculateOffersServices();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetOffersServiceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404ce640
bool Script::GetOffersServiceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* pActor = arData.pActionRef ? arData.pActionRef->AsActor() : nullptr;
    if (pActor) {
        if (pActor->CalculateOffersServices()) {
            afReturnValue = 1.0f;
        }
        if (Script_m_bSystemOutput) {
            if (afReturnValue != 0.0f) {
                ConsoleLog::GetSingleton()->PrintLine("%s  is offering services", pActor->GetBaseFullName());
            } else {
                ConsoleLog::GetSingleton()->PrintLine("%s is not offering services", pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404ce640

// @f4 0x1404ce6e0
// Script::IsTimePassingConditionFunction   tesconditionfunctions.cpp:5222
namespace f4m_1404ce6f0 {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
class PlayerCharacter;

extern PlayerCharacter* pPlayer;

bool PlayerCharacter_IsSleepingorResting(PlayerCharacter* player);

// Condition: 1 while the player sleeps or waits (time passes fast), else unchanged; reports it when console output is on.
// src: New Vegas twin (Script_IsTimePassingConditionFunction, 0x005a2c70)
bool Script_IsTimePassingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (PlayerCharacter_IsSleepingorResting(pPlayer)) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "Time is passing");
        } else {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "Time is not passing");
        }
    }
    return true;
}
}   // namespace f4m_1404ce6f0

// @f4 0x1404ce750
// Script::GetOwnershipConditionFunction   tesconditionfunctions.cpp:5246
namespace f4m_1404ce760 {
class TESForm;
class ExtraDataList;

// stand-in: TESObjectREFR (only the base object, the extra data and the ownership query are used here)
class TESObjectREFR {
public:
    bool TESObjectREFR_IsAnOwner(TESObjectREFR* actor, bool useFaction, bool requiresOwner);    // whether the actor owns this

    uint8_t pad00[0xe0];
    TESForm* m_baseObject;              // e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};

TESForm* ExtraDataList_GetOwner(ExtraDataList* extra);       // the owner stored in the extra data
const char* TESFullName_GetFullName(TESForm* form);           // the name of a form for console output

extern TESObjectREFR* pPlayer;    // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsOwner, condition function)
bool Cmd_IsOwner_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* owner = (TESForm*)param1;
    if (!owner)
        owner = pPlayer->m_baseObject;
    if (params.m_actionRef && owner) {
        if (owner == pPlayer->m_baseObject)
            result = (float)params.m_actionRef->TESObjectREFR_IsAnOwner(pPlayer, true, false);
        else if (ExtraDataList_GetOwner(params.m_actionRef->m_extraList) == owner)
            result = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName(owner));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName(owner));
        }
    }
    return true;
}
}   // namespace f4m_1404ce760

// @f4 0x1404ce830
// Script::GetCellOwnershipConditionFunction   tesconditionfunctions.cpp:5278
namespace f4m_1404ce840 {
class TESObjectREFR;
class TESForm;
class TESObjectCELL;

struct ConditionValue
{
    float value;
};

struct ConsoleLog
{
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

TESForm* TESObjectCELL_GetOwner(TESObjectCELL* cell);
const char* TESFullName_GetFullName(TESForm* form);

bool IsCellOwner(TESObjectREFR** subject, TESObjectCELL* cell, TESForm* owner, ConditionValue* result)  // src: STRING "IsCellOwner"
{
    if (TESObjectCELL_GetOwner(cell) == owner)
        result->value = 1.0f;
    if (Script_m_bSystemOutput)
    {
        if (result->value != 0.0f)
        {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName(owner));
        }
        else
        {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName(owner));
        }
    }
    return true;
}
}   // namespace f4m_1404ce840

// @f4 0x1404ce8c0
// Script::GetActorRefOwnerConditionFunction   tesconditionfunctions.cpp:5305
namespace f4m_1404ce8d0 {
class TESForm;
class Actor;

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    TESForm* ExtraDataList_GetOwnerAsRef();               // the owner of the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

extern Actor* pPlayer;                        // the player

const char* TESFullName_GetFullName(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActorRefOwner, condition function)
bool Cmd_IsActorRefOwner_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    Actor* actor = (Actor*)param1;
    if (!actor)
        actor = pPlayer;
    if (ref && actor && ref->m_extraList->ExtraDataList_GetOwnerAsRef() == (TESForm*)actor)
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ce8d0

// @f4 0x1404ce970
// Script::HasActorRefOwnerConditionFunction   tesconditionfunctions.cpp:5334
namespace f4m_1404ce980 {
class TESForm;
class Actor;

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    bool ExtraDataList_HasOwnerRef();                  // whether the reference has an owner
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

extern Actor* pPlayer;                        // the player

const char* TESFullName_GetFullName(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasActorRefOwner, condition function)
bool Cmd_HasActorRefOwner_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    Actor* actor = (Actor*)param1;
    if (!actor)
        actor = pPlayer;
    if (ref && actor && ref->m_extraList->ExtraDataList_HasOwnerRef())
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ce980

// @f4 0x1404ceeb0
// Script::IsSneakingConditionFunction   tesconditionfunctions.cpp:5374
namespace f4m_1404ceec0 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (movement and life state flags of an actor)
struct ActorState {
    bool ActorState_DoGetMoveModeBits(uint32_t flag);  // whether a flag of the movement state is set

    uint8_t pad00[0x0c];
    uint32_t m_flags2;                  // 0c
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool PowerArmor_QActorInPowerArmor();               // whether the actor may sneak while running
    bool Actor_IsOnMount();               // whether the actor is on a mount

    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
};

const char* TESFullName_GetFullName(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSneaking, condition function)
bool Cmd_IsSneaking_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor && (actor->m_actorState.m_flags2 & 0x3800) == 0x800
            && (!actor->m_actorState.ActorState_DoGetMoveModeBits(0x400) || actor->PowerArmor_QActorInPowerArmor()) && !actor->Actor_IsOnMount())
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is sneaking", TESFullName_GetFullName((TESForm*)actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not sneaking", TESFullName_GetFullName((TESForm*)actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ceec0

// @f4 0x1404cef90
// Script::IsRunningConditionFunction   tesconditionfunctions.cpp:5401
namespace f4m_1404cefa0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_IsRunning();               // whether the actor is running
};

const char* TESFullName_GetFullName(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsRunning, condition function)
bool Cmd_IsRunning_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (actor && actor->Actor_IsRunning())
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is running", TESFullName_GetFullName(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not running", TESFullName_GetFullName(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404cefa0

// @f4 0x1404cf040
// Script::IsSprintingConditionFunction   tesconditionfunctions.cpp:5428
namespace f4m_1404cf050 {
// stand-in: ActorState (the movement state of an actor)
class ActorState {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual bool vf0f8();               // f8 whether the actor is sprinting
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
};

const char* TESFullName_GetFullName(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSprinting, condition function)
bool Cmd_IsSprinting_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (actor && actor->m_actorState.vf0f8())
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is sprinting", TESFullName_GetFullName(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not sprinting", TESFullName_GetFullName(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404cf050

// @f4 0x1404cf0f0
// Script::GetWantBlockingConditionFunction   tesconditionfunctions.cpp:5455
namespace f4m_1404cf100 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_GetBlocking();               // whether the actor is blocking
    bool WantsToBlock() const { return (m_actorFlags >> 4) & 1; }

    uint8_t pad1b[0x134 - 0x1b];
    uint32_t m_actorFlags;              // 134
};

const char* TESFullName_GetFullName(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWantBlocking, condition function)
bool Cmd_GetWantBlocking_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        if (actor->WantsToBlock())
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* wants = result != 0.0f ? "wants" : "doesn't want";
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s (%s to block) is %sblocking", TESFullName_GetFullName(actor), wants,
                actor->Actor_GetBlocking() ? "" : "not ");
        }
    }
    return true;
}
}   // namespace f4m_1404cf100

// @f4 0x1404cf1e0
// Script::IsBlockingConditionFunction   tesconditionfunctions.cpp:5473
namespace f4m_1404cf1f0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_GetBlocking();               // whether the actor is blocking
    bool WantsToBlock() const { return (m_actorFlags >> 4) & 1; }

    uint8_t pad1b[0x134 - 0x1b];
    uint32_t m_actorFlags;              // 134
};

const char* TESFullName_GetFullName(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsBlocking, condition function)
bool Cmd_IsBlocking_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        if (actor->Actor_GetBlocking())
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* blocking = result != 0.0f ? "" : "not ";
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s (%s to block) is %sblocking", TESFullName_GetFullName(actor),
                actor->WantsToBlock() ? "wants" : "doesn't want", blocking);
        }
    }
    return true;
}
}   // namespace f4m_1404cf1f0

// @f4 0x1404cf3a0
// Script::IsInCombatConditionFunction   tesconditionfunctions.cpp:5511
namespace f4m_1404cf3b0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8();
    virtual void vf6E0(); virtual void vf6E8(); virtual void vf6F0(); virtual void vf6F8();
    virtual void vf700(); virtual void vf708(); virtual void vf710(); virtual void vf718();
    virtual void vf720(); virtual void vf728(); virtual void vf730(); virtual void vf738();
    virtual void vf740(); virtual void vf748(); virtual void vf750(); virtual void vf758();
    virtual void vf760(); virtual void vf768(); virtual void vf770(); virtual void vf778();
    virtual void vf780(); virtual void vf788(); virtual void vf790(); virtual void vf798();
    virtual void vf7A0(); virtual void vf7A8(); virtual void vf7B0(); virtual void vf7B8();
    virtual void vf7C0(); virtual void vf7C8(); virtual void vf7D0(); virtual void vf7D8();
    virtual void vf7E0(); virtual void vf7E8();
    virtual bool IsInCombat();

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetDisplayFullName();        // the reference's name for console output

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_IsIgnoringCombat();               // whether the actor is only searching for its target
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInCombat, condition function)
bool Cmd_IsInCombat_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        if (actor->IsInCombat() && (!param1 || !actor->Actor_IsIgnoringCombat()))
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            if (result != 0.0f) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s is in combat", actor->TESObjectREFR_GetDisplayFullName());
            } else {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s is not in combat", actor->TESObjectREFR_GetDisplayFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404cf3b0

// @f4 0x1404cf470
// Script::IsInInteriorConditionFunction   tesconditionfunctions.cpp:5537
namespace f4m_1404cf480 {
// stand-in: TESObjectCELL (only the cell flags are used here)
class TESObjectCELL {
public:
    bool IsInterior() const { return (m_cellFlags & 1) != 0; }

    uint8_t pad00[0x40];
    uint8_t m_cellFlags;                // 40
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xb8];
    TESObjectCELL* m_parentCell;        // b8
};

const char* TESFullName_GetFullName(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInInterior, condition function)
bool Cmd_IsInInterior_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->m_parentCell && params.m_actionRef->m_parentCell->IsInterior())
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is in an Interior", TESFullName_GetFullName(params.m_actionRef));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not an Interior", TESFullName_GetFullName(params.m_actionRef));
        }
    }
    return true;
}
}   // namespace f4m_1404cf480

// @f4 0x1404cf6e0
// Script::IsActorVictimConditionFunction   tesconditionfunctions.cpp:5602
namespace f4m_1404cf6f0 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type, the base object and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

extern __declspec(thread) TESForm* Script_pCrimeVictim;  // the victim of the crime being evaluated

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActorAVictim, condition function)
bool Cmd_IsActorAVictim_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = 0;
    if (actor) {
        if (actor->m_baseObject && actor->m_baseObject == Script_pCrimeVictim)
            result = 1.0f;
        if (Script_m_bSystemOutput && result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s  crime victim ", actor->TESObjectREFR_GetBaseFullName());
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s  is not a crime victim ", actor->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace f4m_1404cf6f0

// @f4 0x1404d03c0
// Script::GetIsTurningConditionFunction   tesconditionfunctions.cpp:6248
namespace f4m_1404d03d0 {
// src: RTTI for the class names. These declarations describe the layout used by this condition.
enum FormType : uint8_t {
    kActorReference = 0x41,  // src: modding community
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;

private:
    // Reference members outside the form header are unmodeled here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    uint64_t : 64;
};

// src: reasoned name for the vector populated by the movement query.
struct TurnVelocity {
    float x;
    float y;
    float z;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void MovementSlot1();
    virtual void MovementSlot2();
    virtual void MovementSlot3();
    virtual void MovementSlot4();
    virtual void MovementSlot5();
    virtual void MovementSlot6();
    virtual void MovementSlot7();
    virtual void GetTurnVelocity(TurnVelocity& velocity) const;  // src: reasoned name
};

class Actor : public TESObjectREFR, public ActorValueOwner, public MagicTarget, public ActorState {
};

struct ConditionCheckParams {  // src: RTTI symbol names
    TESObjectREFR* reference;
};

extern const float fSmallAngleSpeedS;

// src: reasoned name from the signed turn velocity and the IsTurning script command.
bool EvaluateIsTurning(const ConditionCheckParams& params, const void*, const void*, float& result)
{
    memset(&result, 0, sizeof(result));
    TESObjectREFR* reference = params.reference;
    if (reference != nullptr) {
        Actor* actor = reference->formType == kActorReference ? static_cast<Actor*>(reference) : nullptr;
        if (actor != nullptr) {
            TurnVelocity velocity;
            static_cast<Actor*>(reference)->GetTurnVelocity(velocity);
            if (std::abs(velocity.z) > fSmallAngleSpeedS) {
                if (velocity.z > 0.0f) {
                    result = 2.0f;
                } else {
                    result = 1.0f;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d03d0

// @f4 0x1404d08f0
// Script::GetActorCrimePlayerEnemyConditionFunction   tesconditionfunctions.cpp:6509
namespace f4m_1404d0900 {
// stand-in: the crime enemy data an actor's extra data keeps
struct CrimeEnemyData {
    void* m_first;                      // 00
    void* m_second;                     // 08
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    CrimeEnemyData* ExtraDataList_GetPlayerCrimeList();    // the player crime enemy data
};

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorCrimePlayerEnemy, condition function)
bool Cmd_GetActorCrimePlayerEnemy_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            CrimeEnemyData* data = actor->m_extraList->ExtraDataList_GetPlayerCrimeList();
            if (data && (data->m_second || data->m_first))
                result = 1.0f;
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = DAT_1458e0ae0;
                if (result != 0.0f)
                    log->ConsoleLog_PrintLine("This actor is an enemy of player because of crime");
                else
                    log->ConsoleLog_PrintLine("This actor is not an enemy of player because of crime");
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d0900

// @f4 0x1404d0990
// Script::GetAggroRadiusViolatedConditionFunction   tesconditionfunctions.cpp:6649
namespace f4m_1404d09a0 {
class Actor;

// stand-in: TESPackage (only the package type is used here)
struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t m_type;                     // 24
};

// stand-in: AIProcess
class AIProcess {
public:
    TESPackage* AIProcess_GetRunOncePackage();        // the package the actor runs now
};

// stand-in: TESObjectREFR (only the form type and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorAggroRadiusViolated, condition function)
bool Cmd_GetActorAggroRadiusViolated_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->AIProcess_GetRunOncePackage()
                && actor->m_currentProcess->AIProcess_GetRunOncePackage()->m_type == 0xe)
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            if (result > 0.0f)
                log->ConsoleLog_PrintLine("%s has his aggro radius violated ", params.m_actionRef->TESObjectREFR_GetBaseFullName());
            else
                log->ConsoleLog_PrintLine("%s does not have his aggro radius violated ", params.m_actionRef->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace f4m_1404d09a0

// @f4 0x1404d0a80
// Script::IsCarryableConditionFunction   tesconditionfunctions.cpp:6677
namespace f4m_1404d0a90 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the display name

    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

bool TESContainer_ContainerCanHoldType(uint8_t formType);   // whether objects of a form type can be carried

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCarryable, condition function)
bool Cmd_IsCarryable_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (TESContainer_ContainerCanHoldType(params.m_actionRef->m_baseForm->m_formType))
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            if (result > 0.0f) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s is carryable", params.m_actionRef->TESObjectREFR_GetBaseFullName());
            } else {
                ConsoleLog* log = DAT_1458e0ae0;
                log->ConsoleLog_PrintLine("%s is not carryable ", params.m_actionRef->TESObjectREFR_GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d0a90

// @f4 0x1404d3200
// Script::GetSceneActiveConditionFunction   tesconditionfunctions.cpp:8893
namespace f4m_1404d3210 {
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSScene
class BGSScene : public TESForm {
public:
    uint8_t pad20[0x28 - 0x20];
    uint32_t m_flags;                   // 28 (bit 0: playing)
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);    // looks a form up by its ID

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsScenePlaying, condition function)
bool Cmd_IsScenePlaying_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* form = TESForm_GetFormByNumericID((uint32_t)(uintptr_t)param1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    result = 0;
    if (scene) {
        if (scene->m_flags & 1)
            result = 1.0f;
        if (Script_m_bSystemOutput && result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s  is playing  ", scene->GetFormEditorID());
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s  is not playing ", scene->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404d3210

// @f4 0x1404d32d0
// Script::GetSceneActionCompletedConditionFunction   tesconditionfunctions.cpp:8921
namespace f4m_1404d32e0 {
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSScene
class BGSScene : public TESForm {
public:
    bool BGSScene_GetSceneActionComplete(uint32_t actionID);  // whether the scene action has completed
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);    // looks a form up by its ID

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSceneActionComplete, condition function)
bool Cmd_IsSceneActionComplete_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const uint32_t actionID = (uint32_t)(uintptr_t)param2;
    TESForm* form = TESForm_GetFormByNumericID((uint32_t)(uintptr_t)param1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    result = 0;
    if (scene) {
        if (scene->BGSScene_GetSceneActionComplete(actionID))
            result = 1.0f;
        if (Script_m_bSystemOutput && result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("Action %08x in scene %s is complete.", actionID, scene->GetFormEditorID());
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("Action %08x in scene %s is not complete.", actionID, scene->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404d32e0

// @f4 0x1404d3fc0
// Script::GetIsFlyingConditionFunction   tesconditionfunctions.cpp:9436
namespace f4m_1404d3fd0 {
struct Form
{
    const void* dispatch;
    uint64_t sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ConditionSubject
{
    Form* form;
};

struct Actor : Form
{
    uint32_t MovementFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x130);
    }
};
struct ConditionLog;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLog* DAT_1458e0ae0;
const char* TESObjectREFR_GetBaseFullName(Actor* actor);
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_GetIsFlyingConditionFunction(const ConditionSubject* subject, const void* argument,
                   const void* reserved, void* result)
{
    const float grounded = 0.0f;
    memcpy(result, &grounded, sizeof(grounded));
    Form* form = subject->form;
    if (form)
    {
        Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor)
        {
            const uint32_t flightState = (actor->MovementFlags() >> 14) & 7;
            if (flightState != 0 && flightState != 5)
            {
                const float flying = 1.0f;
                memcpy(result, &flying, sizeof(flying));
            }
            if (Script_m_bSystemOutput)
            {
                ConditionLog* log = DAT_1458e0ae0;
                if (grounded != *static_cast<const float*>(result))
                    ConsoleLog_PrintLine(log, "%s is flying", TESObjectREFR_GetBaseFullName(actor));
                else
                    ConsoleLog_PrintLine(log, "%s is not flying", TESObjectREFR_GetBaseFullName(actor));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d3fd0

// @f4 0x1404d41b0
// Script::GetIsInjuredConditionFunction   tesconditionfunctions.cpp:9512
namespace f4m_1404d41c0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_GetInjured();               // whether the actor is injured
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsInjured, condition function)
bool Cmd_GetIsInjured_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->Actor_GetInjured())
                result = 1.0f;
            if (Script_m_bSystemOutput) {
                if (result != 0.0f) {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->ConsoleLog_PrintLine("%s is injured", actor->TESObjectREFR_GetBaseFullName());
                } else {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->ConsoleLog_PrintLine("%s is not injured", actor->TESObjectREFR_GetBaseFullName());
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d41c0

// @f4 0x1404d4260
// Script::GetIsCrashLandRequestConditionFunction   tesconditionfunctions.cpp:9545
namespace f4m_1404d4270 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t Actor_GetFlightLandingRequestType();            // the flying land request state (1: hasty, 2: crash)
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCrashLandRequest, condition function)
bool Cmd_GetIsCrashLandRequest_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->Actor_GetFlightLandingRequestType() == 2)
                result = 1.0f;
            if (Script_m_bSystemOutput) {
                if (result != 0.0f) {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->ConsoleLog_PrintLine("%s is acting on a crash land request", actor->TESObjectREFR_GetBaseFullName());
                } else {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->ConsoleLog_PrintLine("%s is not acting on a crash land request", actor->TESObjectREFR_GetBaseFullName());
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d4270

// @f4 0x1404d4310
// Script::GetIsHastyLandRequestConditionFunction   tesconditionfunctions.cpp:9579
namespace f4m_1404d4320 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t Actor_GetFlightLandingRequestType();            // the flying land request state (1: hasty, 2: crash)
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsHastyLandRequest, condition function)
bool Cmd_GetIsHastyLandRequest_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->Actor_GetFlightLandingRequestType() == 1)
                result = 1.0f;
            if (Script_m_bSystemOutput) {
                if (result != 0.0f) {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->ConsoleLog_PrintLine("%s is acting on a hasty land request", actor->TESObjectREFR_GetBaseFullName());
                } else {
                    ConsoleLog* log = DAT_1458e0ae0;
                    log->ConsoleLog_PrintLine("%s is not acting on a hasty land request", actor->TESObjectREFR_GetBaseFullName());
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d4320

// @f4 0x1404d43c0
// Script::HasAssociationTypeIdConditionFunction   tesconditionfunctions.cpp:9641
namespace f4m_1404d43d0 {
class Actor;
class TESForm;
class BGSAssociationType;

// stand-in: BGSRelationship (only the association type is used here)
class BGSRelationship {
public:
    static BGSRelationship* BGSRelationship_GetRelationship(TESForm* npc1, TESForm* npc2);   // the relationship between two NPCs

    uint8_t pad00[0x30];
    BGSAssociationType* m_associationType;  // 30
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasAssociationType, condition function)
bool Cmd_HasAssociationType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    Actor* other = (Actor*)param1;
    BGSAssociationType* type = (BGSAssociationType*)param2;
    if (!actor || !other || !type)
        return true;
    BGSRelationship* relationship = BGSRelationship::BGSRelationship_GetRelationship(actor->m_baseObject, other->m_baseObject);
    if (relationship && type == relationship->m_associationType)
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s has the assocation to %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s does not have the assocation to %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace f4m_1404d43d0

// @f4 0x1404d44c0
// Script::HasFamilyRelationshipConditionFunction   tesconditionfunctions.cpp:9680
namespace f4m_1404d44d0 {
class Actor;
class TESForm;

// stand-in: BGSRelationship (only the association type is used here)
class BGSRelationship {
public:
    static BGSRelationship* BGSRelationship_GetRelationship(TESForm* npc1, TESForm* npc2);   // the relationship between two NPCs

    bool BGSRelationship_GetFamilyRelationship();               // whether the relationship is a family one
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasFamilyRelationship, condition function)
bool Cmd_HasFamilyRelationship_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    Actor* other = (Actor*)param1;
    if (!actor || !other)
        return true;
    BGSRelationship* relationship = BGSRelationship::BGSRelationship_GetRelationship(actor->m_baseObject, other->m_baseObject);
    if (relationship && relationship->BGSRelationship_GetFamilyRelationship())
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        if (result) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is a family member of %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not a family member of %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace f4m_1404d44d0

// @f4 0x1404d45c0
// Script::HasParentRelationshipConditionFunction   tesconditionfunctions.cpp:9718
namespace f4m_1404d45d0 {
struct RelationshipParticipant;
struct DiagnosticOutput;

struct RelationshipForm {
    uint8_t field_00[0x1a];
    uint8_t formType;
    uint8_t field_1b[0xe0 - 0x1b];
    RelationshipParticipant* participant;
};

struct Relationship {
    uint8_t field_00[0x20];
    RelationshipParticipant* parent;
};

struct ConditionContext {
    RelationshipForm* subject;
};

extern Relationship* BGSRelationship_GetRelationship(RelationshipParticipant*, RelationshipParticipant*);
extern const char* TESObjectREFR_GetBaseFullName(RelationshipForm*);
extern void ConsoleLog_PrintLine(DiagnosticOutput*, const char*, ...);
extern DiagnosticOutput* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

inline RelationshipForm* AsParticipantForm(RelationshipForm* form)
{
    return form->formType == 0x41 ? form : 0;
}

bool Script_HasParentRelationshipConditionFunction(ConditionContext* context, RelationshipForm* other, void*, float* result)
{
    *result = 0.0f;

    if (!context->subject)
        return true;

    RelationshipForm* first = AsParticipantForm(context->subject);
    if (first && other) {
        RelationshipParticipant* participant = first->participant;
        Relationship* relationship = BGSRelationship_GetRelationship(participant, other->participant);
        if (relationship && relationship->parent == participant)
            *result = 1.0f;

        if (Script_m_bSystemOutput) {
            if (*result != 0.0f) {
                DiagnosticOutput* output = DAT_1458e0ae0;
                ConsoleLog_PrintLine(output, "%s is the parent  of %s", TESObjectREFR_GetBaseFullName(first), TESObjectREFR_GetBaseFullName(other));
            } else if (relationship) {
                DiagnosticOutput* output = DAT_1458e0ae0;
                ConsoleLog_PrintLine(output, "%s is the child of %s", TESObjectREFR_GetBaseFullName(first), TESObjectREFR_GetBaseFullName(other));
            } else {
                DiagnosticOutput* output = DAT_1458e0ae0;
                ConsoleLog_PrintLine(output, "%s has no relationship to %s", TESObjectREFR_GetBaseFullName(first), TESObjectREFR_GetBaseFullName(other));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d45d0

// @f4 0x1404d4e90
// Script::GetPlayerRadioFrequencyConditionFunction   tesconditionfunctions.cpp:10074
namespace f4m_1404d4ea0 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the player's radio state
struct PlayerRadio {
    uint8_t pad00[0x1ac];
    float m_frequency;                  // 1ac
};

extern PlayerRadio* DAT_1459d9dd0;      // the player's radio
float RadioManager_QCurrentPlayerFreq();                  // the frequency of the radio station that is playing

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerRadioFrequency, condition function)
bool Cmd_GetPlayerRadioFrequency_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = DAT_1459d9dd0->m_frequency;
    if (result == 3.402823466e+38f)
        result = RadioManager_QCurrentPlayerFreq();
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetPlayerRadioFrequency >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d4ea0

// @f4 0x1404d52c0
// Script::GetPathingTargetSpeedConditionFunction   tesconditionfunctions.cpp:10271
namespace f4m_1404d52d0 {
// src: PC_PDB_2019 0x1404d52d0

class Actor;

class AIProcess {
public:
    const NiPoint3& AIProcess_QPathingDesiredMovementSpeed();
};

class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;
};

class Actor : public TESObjectREFR {
public:
    int32_t Actor_GetProcessLevel();

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;
};

struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;
};

class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c96090[];
extern const char DAT_142c960b0[];
extern const char DAT_142c960e8[];
extern const char DAT_142c96120[];

struct TlsFlagBlock {
    uint8_t logFlag;
};
extern __declspec(thread) TlsFlagBlock Script_m_bSystemOutput;

class Script {
public:
    static bool GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script::GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->Actor_GetProcessLevel() == 0) {
                const NiPoint3& nv = process->AIProcess_QPathingDesiredMovementSpeed();
                afReturnValue = sqrtf(nv.x*nv.x + nv.y*nv.y + nv.z*nv.z);
                if (Script_m_bSystemOutput.logFlag)
                    DAT_1458e0ae0->PrintLine(DAT_142c96090, afReturnValue);
            } else {
                DAT_1458e0ae0->PrintLine(DAT_142c960b0);
            }
        } else {
            DAT_1458e0ae0->PrintLine(DAT_142c960e8);
        }
    } else {
        DAT_1458e0ae0->PrintLine(DAT_142c96120);
    }
    return true;
}
}   // namespace f4m_1404d52d0

// @f4 0x1404d53d0
// Script::GetPathingTargetSpeedAngleConditionFunction   tesconditionfunctions.cpp:10318
namespace f4m_1404d53e0 {
// src: strings in the executable ("GetPathingTargetSpeedAngle: ...")

struct PathPoint2
{
	float x;
	float y;
};

struct PathPoint3
{
	float x;
	float y;
	float z;
};

struct PathingForm
{
	char unk000[0x1A];
	uint8_t formType;
	char unk01B[0x300 - 0x1B];
	void* middleProcess;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* DAT_1458e0ae0;
extern const float RAD_TO_DEG;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
int Actor_GetProcessLevel(PathingForm* actor);
const PathPoint2* AIProcess_QPathingCurrentMovementSpeed(void* process);
const PathPoint3* AIProcess_QPathingDesiredMovementSpeed(void* process);
float NiPoint3_GetZAngleFromVector(const PathPoint2* point);

extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;
extern const float DAT_142c49dd8;
extern const char DAT_142c96220[];
extern const char DAT_142c961e8[];
extern const char DAT_142c961a8[];
extern const char DAT_142c96150[];
extern const char DAT_142c96180[];
extern const float DAT_142c66a6c;

static float SafeAcos(float value)
{
	if (value > DAT_142c4b1f0)
	{
		if (value < DAT_142c48d60)
			return acosf(value);
		return 0.0f;
	}
	return DAT_142c49dd8;
}
bool Script_GetPathingTargetSpeedAngleConditionFunction(PathingForm** reference, size_t axis, void* unused, float* result)
{
	PathingForm* form = *reference;
	if (form)
	{
		PathingForm* actor = form->formType == 0x41 ? form : 0;
		if (actor)
		{
		if (Actor_GetProcessLevel(actor) == 0)
		{
		void* process = actor->middleProcess;
		float value;
		switch ((int)axis)
		{
		case 'X':
			{
				const PathPoint3* v = AIProcess_QPathingDesiredMovementSpeed(process);
				float z = v->z;
				float flat = v->x * v->x + v->y * v->y;
				float angle = SafeAcos(sqrtf(flat) / sqrtf(z * z + flat));
				if (z > 0.0f)
					angle = -angle;
				value = RAD_TO_DEG * angle;
			}
			break;
		case 'Z':
			{
				const PathPoint2* v = AIProcess_QPathingCurrentMovementSpeed(process);
				if (v->x == 0.0f && v->y == 0.0f)
				{
					value = 0.0f;
					goto store;
				}
				value = NiPoint3_GetZAngleFromVector(AIProcess_QPathingCurrentMovementSpeed(process)) * RAD_TO_DEG;
			}
			break;
		default:
			ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c96150);
		case 'Y':
			value = 0.0f;
			goto store;
		}
		if (value > DAT_142c66a6c)
			value = fmodf(value, DAT_142c66a6c);
		else if (value < 0.0f)
			value = fmodf(value, DAT_142c66a6c) + DAT_142c66a6c;
	store:
		*result = value;
		if (Script_m_bSystemOutput)
			ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c96180, (int)axis, (double)value);
		return true;
		}
		ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c961a8);
		return true;
		}
		ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c961e8);
		return true;
	}
	ConsoleLog_PrintLine(DAT_1458e0ae0, DAT_142c96220);
	return true;
}
}   // namespace f4m_1404d53e0

// @f4 0x1404d55f0
// Script::GetPathingCurrentSpeedConditionFunction   tesconditionfunctions.cpp:10397
namespace f4m_1404d5600 {
struct ConsoleLog_1404d5600;

extern ConsoleLog_1404d5600* DAT_1458e0ae0;

void ConsoleLog_PrintLine(ConsoleLog_1404d5600* log, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput; // set while console functions should echo their results

struct Point_1404d5600
{
    float x, y, z;
};

struct Process_1404d5600
{
    const Point_1404d5600* AIProcess_QPathingCurrentMovementSpeed(); // the pathing velocity
};

struct Reference_1404d5600
{
    uint32_t Actor_GetProcessLevel(); // nonzero when the actor is not in high process

    uint8_t            unk00[0x1A];
    uint8_t            formType; // 0x1A
    uint8_t            unk1B[0x2E5];
    Process_1404d5600* process;  // 0x300
};

struct Arguments_1404d5600
{
    Reference_1404d5600* reference; // 0x00
};

// Console function GetPathingCurrentSpeed: the length of the actor's pathing velocity.
bool Script_GetPathingCurrentSpeedConditionFunction(Arguments_1404d5600* arguments, void* unk2, void* unk3, float* result)
{
    Reference_1404d5600* reference = arguments->reference;
    if (reference)
    {
        Reference_1404d5600* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor)
        {
            if (!actor->Actor_GetProcessLevel())
            {
                const Point_1404d5600* velocity = actor->process->AIProcess_QPathingCurrentMovementSpeed();
                *result = sqrtf(velocity->x * velocity->x + velocity->y * velocity->y + velocity->z * velocity->z);
                if (Script_m_bSystemOutput)
                {
                    ConsoleLog_PrintLine(DAT_1458e0ae0, "GetPathingCurrentSpeed >> %0.2f", *result);
                }
            }
            else
            {
                ConsoleLog_PrintLine(DAT_1458e0ae0, "GetPathingCurrentSpeed: actor is not in High Process");
            }
        }
        else
        {
            ConsoleLog_PrintLine(DAT_1458e0ae0, "GetPathingCurrentSpeed: Reference is not an actor");
        }
    }
    else
    {
        ConsoleLog_PrintLine(DAT_1458e0ae0, "GetPathingCurrentSpeed: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d5600

// @f4 0x1404d56f0
// Script::GetPathingCurrentSpeedAngleConditionFunction   tesconditionfunctions.cpp:10444
namespace f4m_1404d5700 {
struct Velocity {
  float x, y, z;
  float NiPoint3_GetZAngleFromVector() const;
};
struct AIProcess;
struct Actor {
  char formHeader[0x1a];
  unsigned char formType;
  char referenceData[0x2e5];
  AIProcess *currentProcess;
  bool isActor() const { return formType == 0x41; }
  Actor *asActor() { return isActor() ? this : 0; }
};
struct ConditionContext {
  Actor *reference;
};
struct Console;
extern Console *DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern const float RAD_TO_DEG;
extern void ConsoleLog_PrintLine(Console *, const char *, ...);
extern int Actor_GetProcessLevel(Actor *);
extern const Velocity &AIProcess_QPathingCurrentMovementSpeed(AIProcess *);
// src: console command name and axis diagnostics
bool GetPathingCurrentSpeedAngle_Condition(ConditionContext *context,
                                           uintptr_t axis, void *,
                                           float &result) {
  if (context->reference) {
    Actor *actor = context->reference->asActor();
    if (actor) {
      if (Actor_GetProcessLevel(actor) == 0) {
        AIProcess *process = actor->currentProcess;
        float degrees = 0.0f;
        switch (static_cast<int>(axis)) {
        case 'X': {
          const Velocity &v = AIProcess_QPathingCurrentMovementSpeed(process);
          float horizontal = v.x * v.x + v.y * v.y;
          float cosine = sqrtf(horizontal) / sqrtf(horizontal + v.z * v.z);
          float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f)
                                       : 3.14159265f;
          if (v.z > 0.0f)
            angle = -angle;
          degrees = RAD_TO_DEG * angle;
          break;
        }
        case 'Y':
          degrees = 0.0f;
          break;
        case 'Z': {
          const Velocity &velocity = AIProcess_QPathingCurrentMovementSpeed(process);
          if (velocity.x != 0.0f || velocity.y != 0.0f)
            degrees = AIProcess_QPathingCurrentMovementSpeed(process).NiPoint3_GetZAngleFromVector() * RAD_TO_DEG;
          break;
        }
        default:
          ConsoleLog_PrintLine(DAT_1458e0ae0,
                        "GetPathingCurrentSpeedAngle: Wrong axis value");
          degrees = 0.0f;
          break;
        }
        if (degrees > 360.0f)
          degrees = fmodf(degrees, 360.0f);
        else if (degrees < 0.0f)
          degrees = fmodf(degrees, 360.0f) + 360.0f;
        result = degrees;
        if (Script_m_bSystemOutput)
          ConsoleLog_PrintLine(DAT_1458e0ae0,
                        "GetPathingCurrentSpeedAngle: %c >> %0.2f",
                        static_cast<int>(axis), degrees);
      } else
        ConsoleLog_PrintLine(
            DAT_1458e0ae0,
            "GetPathingCurrentSpeedAngle: actor is not in High Process");
    } else
      ConsoleLog_PrintLine(DAT_1458e0ae0,
                    "GetPathingCurrentSpeedAngle: Reference is not an actor");
  } else
    ConsoleLog_PrintLine(DAT_1458e0ae0,
                  "GetPathingCurrentSpeedAngle: No reference passed in");
  return true;
}
}   // namespace f4m_1404d5700

// @f4 0x1404d5d80
// Script::GetLastBumpDirectionConditionFunction   tesconditionfunctions.cpp:10694
namespace f4m_1404d5d90 {
class Actor;

// stand-in: AIProcess (only the bump query is used here)
class AIProcess {
public:
    float AIProcess_GetLastBumpDirection();              // the direction of the last bump, in radians
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

extern float RAD_TO_DEG;                         // degrees per radian (180 / pi)

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLastBumpDirection, condition function)
bool Cmd_GetLastBumpDirection_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->m_currentProcess) {
                float direction = actor->m_currentProcess->AIProcess_GetLastBumpDirection() * RAD_TO_DEG;
                if (direction > 360.0f)
                    direction = fmodf(direction, 360.0f);
                else if (direction < 0)
                    direction = fmodf(direction, 360.0f) + 360.0f;
                result = direction;
                if (Script_m_bSystemOutput)
                    DAT_1458e0ae0->ConsoleLog_PrintLine("GetLastBumpDirection >> %0.2f", direction);
            } else {
                DAT_1458e0ae0->ConsoleLog_PrintLine("GetLastBumpDirection: actor does not have a process");
            }
        } else {
            DAT_1458e0ae0->ConsoleLog_PrintLine("GetLastBumpDirection: Reference is not an actor");
        }
    } else {
        DAT_1458e0ae0->ConsoleLog_PrintLine("GetLastBumpDirection: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d5d90

// @f4 0x1404d6170
// Script::GetBribeSuccessConditionFunction   tesconditionfunctions.cpp:10877
namespace f4m_1404d6180 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Actor : Form {};
struct VATSLogger;

extern VATSLogger* DAT_1458e0ae0;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool Actor_CalculateBribeSuccess(Actor* actor);
const char* TESFullName_GetFullName(const Actor* actor);
void ConsoleLog_PrintLine(VATSLogger* logger, const char* format, ...);

bool Script_GetBribeSuccessConditionFunction(Form* const* subject, const void*, const void*, float* result)
{
    const uint32_t zero = 0;
    memcpy(result, &zero, sizeof(zero));

    Form* form = *subject;
    if (form)
    {
        Actor* actor = form->type == 0x41 ? static_cast<Actor*>(form) : nullptr;
        if (actor && Actor_CalculateBribeSuccess(actor))
        {
            *result = 1.0f;
        }

        if (Script_m_bSystemOutput)
        {
            const char* outcome = *result != 0.0f ? "Success" : "Fail";
            VATSLogger* logger = DAT_1458e0ae0;
            ConsoleLog_PrintLine(logger, "%s player bribe try: %s", TESFullName_GetFullName(actor), outcome);
        }
    }
    return true;
}
}   // namespace f4m_1404d6180

// @f4 0x1404d6230
// Script::GetIntimidateSuccessConditionFunction   tesconditionfunctions.cpp:10902
namespace f4m_1404d6240 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_CalculateIntimidateSuccess();               // whether the player intimidated the actor
};

const char* TESFullName_GetFullName(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIntimidateSuccess, condition function)
bool Cmd_GetIntimidateSuccess_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->Actor_CalculateIntimidateSuccess())
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* state = result != 0.0f ? "Success" : "Fail";
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s player intimidate try: %s", TESFullName_GetFullName((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace f4m_1404d6240

// @f4 0x1404d62f0
// Script::GetArrestedStateConditionFunction   tesconditionfunctions.cpp:10927
namespace f4m_1404d6300 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess
struct AIProcess {
    bool AIProcess_GetArrested();               // whether the actor is being arrested
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

const char* TESFullName_GetFullName(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetArrestedState, condition function)
bool Cmd_GetArrestedState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->AIProcess_GetArrested())
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* state = result != 0.0f ? "True" : "False";
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s arrested state: %s", TESFullName_GetFullName((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace f4m_1404d6300

// @f4 0x1404d63b0
// Script::GetArrestingActorConditionFunction   tesconditionfunctions.cpp:10952
namespace f4m_1404d63c0 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_IsArrestingActor();               // whether the actor is arresting someone
};

const char* TESFullName_GetFullName(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetArrestingActor, condition function)
bool Cmd_GetArrestingActor_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->Actor_IsArrestingActor())
            result = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* state = result != 0.0f ? "True" : "False";
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s arresting an actor: %s", TESFullName_GetFullName((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace f4m_1404d63c0

// @f4 0x1404d6b70
// Script::EPIsDamageTypeConditionFunction   tesconditionfunctions.cpp:11390
namespace f4m_1404d6b80 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESForm* AsDamageType() { return m_formType == 0xc ? this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a perk entry point condition is evaluated on
struct ConditionCheckParams {
    uint8_t pad00[0x38];
    TESForm* m_damageTypes[5];          // 38
};


// src: string in the executable (console command table: EPIsDamageType, condition function)
bool Cmd_EPIsDamageType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1) {
        int32_t searching = 1;
        for (uint32_t i = 0; i < 5 && searching == 1; ++i) {
            TESForm* form = params.m_damageTypes[i];
            if (form) {
                if (form->m_formType == 0xc && param1 == form)
                    result = 1.0f;
                searching = result == 0.0f;
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d6b80

// @f4 0x1404d7130
// Script::PlayerKnowsConditionFunction   tesconditionfunctions.cpp:11672
namespace f4m_1404d7140 {
class TESObjectREFR;

// stand-in: TESForm (only the known flag and the name getter are used here)
class TESForm {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual bool vf0d8();               // d8 whether the player knows the form
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual const char* vf1d0();        // 1d0 the full name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: PlayerKnows, condition function)
bool Cmd_PlayerKnows_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* form = (TESForm*)param1;
    result = 0;
    if (form) {
        result = (float)form->vf0d8();
        if (Script_m_bSystemOutput) {
            const char* knows = result != 0.0f ? "Knows" : "Doesn't Know";
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("Player %s %s", knows, form->vf1d0());
        }
    }
    return true;
}
}   // namespace f4m_1404d7140

// @f4 0x1404d71f0
// Script::IsScenePackageRunningConditionFunction   tesconditionfunctions.cpp:11728
namespace f4m_1404d7200 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x43c - 0x1b];
    uint8_t m_scenePackageFlags;        // 43c (bit 0: running a scene package)
};

const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsScenePackageRunning, condition function)
bool Cmd_IsScenePackageRunning_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = (actor && (actor->m_scenePackageFlags & 1)) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput && actor) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is running scene package.", TESObjectREFR_GetBaseFullName(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("%s is not running scene package.", TESObjectREFR_GetBaseFullName(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404d7200

// @f4 0x1404d72a0
// Script::IsCloserToAThanBConditionFunction   tesconditionfunctions.cpp:11786
namespace f4m_1404d72b0 {
// stand-in: TESObjectREFR (only the distance query is used here)
class TESObjectREFR {
public:
    float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* other, bool arg2, bool arg3, bool arg4);  // the distance to another reference
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCloserToAThanB, condition function)
bool Cmd_IsCloserToAThanB_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* a = (TESObjectREFR*)param1;
    TESObjectREFR* b = (TESObjectREFR*)param2;
    result = 0;
    if (params.m_actionRef && a && b) {
        const float distanceA = a->TESObjectREFR_GetDistanceSqFromReference(params.m_actionRef, false, false, true);
        const float distanceB = b->TESObjectREFR_GetDistanceSqFromReference(params.m_actionRef, false, false, true);
        result = distanceA < distanceB ? 1.0f : 0.0f;
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsCloserToAThanBFunction >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d72b0

// @f4 0x1404d75b0
// Script::HasBoundWeaponEquippedConditionFunction   tesconditionfunctions.cpp:11938
namespace f4m_1404d75c0 {
class Actor;
class BGSEquipSlot;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectWEAP (only the weapon flags are used here)
class TESObjectWEAP : public TESForm {
public:
    bool IsBoundWeapon() const { return (m_weaponFlags >> 13) & 1; }

    uint8_t pad20[0x2a8 - 0x20];
    uint32_t m_weaponFlags;             // 2a8 (bit 13: bound weapon)
};

// stand-in: TBO_InstanceData (reference counted)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BSTSmartPointer<TBO_InstanceData>
struct InstanceDataPointer {
    ~InstanceDataPointer()
    {
        TBO_InstanceData* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->m_refCount) == 0)
            delete ptr;
    }

    TBO_InstanceData* m_ptr;
};

// stand-in: BGSObjectInstance (an object and its instance data)
struct BGSObjectInstance {
    TESForm* m_object;                  // 00
    InstanceDataPointer m_instanceData; // 08
};

// stand-in: AIProcess (only the equipped item query is used here)
class AIProcess {
public:
    BGSObjectInstance AIProcess_GetEquippedItem(BGSEquipSlot* slot);  // the item equipped in a slot
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    BGSEquipSlot* Actor_GetMagicEquipSlot(uint32_t hand);     // the equip slot of a hand

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBoundWeaponEquipped, condition function)
bool Cmd_HasBoundWeaponEquipped_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const uint32_t hand = (uint32_t)(uintptr_t)param1;
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess) {
            TESForm* item = actor->m_currentProcess->AIProcess_GetEquippedItem(actor->Actor_GetMagicEquipSlot(hand)).m_object;
            if (item && item->m_formType == 0x2b && ((TESObjectWEAP*)item)->IsBoundWeapon())
                result = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Bound weapon %sequipped in %s hand.", result == 0 ? "not " : "",
            hand == 0 ? "left" : "right");
    return true;
}
}   // namespace f4m_1404d75c0

// @f4 0x1404d76c0
// Script::HasScopeWeaponEquippedConditionFunction   tesconditionfunctions.cpp:11969
namespace f4m_1404d76d0 {
// stand-in: TESObjectWEAP::InstanceData (the weapon data an instance can override)
class WeaponInstanceData {
public:
    virtual ~WeaponInstanceData();

    bool HasScope() const { return (m_flags >> 21) & 1; }

    volatile long m_refCount;           // 08
    uint8_t pad0c[0x110 - 0x0c];
    uint32_t m_flags;                   // 110
};

// stand-in: TESObjectWEAP
class TESObjectWEAP {
public:
    uint8_t pad00[0x198];
    WeaponInstanceData m_weaponData;    // 198
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    TESObjectWEAP* m_object;            // 00
    WeaponInstanceData* m_instanceData; // 08
};

extern uint32_t BGSEquipIndex_DEFAULT;          // the equip slot of the right hand weapon

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    BGSObjectInstance Actor_GetCurrentWeapon(uint32_t slot);     // the weapon equipped in a slot
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasScopeWeaponEquipped, condition function)
bool Cmd_HasScopeWeaponEquipped_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon = actor->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            if (weapon.m_object) {
                if (weapon.m_instanceData ? weapon.m_instanceData->HasScope() : weapon.m_object->m_weaponData.HasScope())
                    result = 1.0f;
            }
            WeaponInstanceData* instanceData = weapon.m_instanceData;
            if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                delete instanceData;
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Equipped weapon does %shave a scope.", result == 0.0f ? "not " : "");
    return true;
}
}   // namespace f4m_1404d76d0

// @f4 0x1404d7c10
// Script::IsPlayerInRegionConditionFunction   tesconditionfunctions.cpp:12176
namespace f4m_1404d7c20 {
class TESObjectREFR;
class TESRegion;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a (0x3d: region)
};

class TESRegion : public TESForm {};

// stand-in: the regions a cell belongs to (a BSSimpleList<TESRegion*> after the vtable)
struct TESRegionList {
    struct Node {
        TESRegion* m_item;              // 00
        Node* m_next;                   // 08
    };

    void* m_vtable;                     // 00
    Node m_head;                        // 08
};

// stand-in: TESObjectCELL
class TESObjectCELL {
public:
    TESRegionList* TESObjectCELL_GetRegionList(bool create);  // the cell's region list
};

// stand-in: the player character (only the fields used here)
struct PlayerCharacter {
    bool IsInChargen() const { return (m_flagsDFF & 0x10) != 0; }
    bool IsTeleporting() const { return (m_flagsDFC & 8) != 0; }

    uint8_t pad00[0xb8];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xdfc - 0xc0];
    uint8_t m_flagsDFC;                 // dfc
    uint8_t m_flagsDFD;                 // dfd
    uint8_t m_flagsDFE;                 // dfe
    uint8_t m_flagsDFF;                 // dff
};

extern PlayerCharacter* pPlayer;              // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerInRegion, condition function)
bool Cmd_IsPlayerInRegion_Eval(ConditionCheckParams& params, TESForm* region, void* param2, float& result)
{
    result = 0;
    if (region && region->m_formType == 0x3d) {
        PlayerCharacter* player = pPlayer;
        if (player && player->m_parentCell && !player->IsInChargen() && !player->IsTeleporting()) {
            TESRegionList* regions = player->m_parentCell->TESObjectCELL_GetRegionList(false);
            if (regions) {
                for (TESRegionList::Node* node = &regions->m_head; node; node = node->m_next) {
                    if (node->m_item == region) {
                        result = 1.0f;
                        break;
                    }
                }
            }
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("Player is%s in region.", result == 0.0f ? " not" : "");
    return true;
}
}   // namespace f4m_1404d7c20

// @f4 0x1404d86b0
// Script::GetLastCrippledActorValueConditionFunction   tesconditionfunctions.cpp:12741
namespace f4m_1404d86c0 {
class Actor;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorValueInfo
class ActorValueInfo : public TESForm {
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess
struct AIProcess {
    ActorValueInfo* AIProcess_GetLastCrippledValue();    // the actor value of the body part crippled last
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: LastCrippledCondition, condition function)
bool Cmd_LastCrippledCondition_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    ActorValueInfo* actorValue = (ActorValueInfo*)param1;
    if (actorValue && actor && actor->m_currentProcess && actor->m_currentProcess->AIProcess_GetLastCrippledValue() == actorValue)
        result = 1.0f;
    if (Script_m_bSystemOutput && actorValue) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine(" %s is last crippled actor value ", actorValue->GetFormEditorID());
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine(" %s is not last crippled actor value ", actorValue->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_1404d86c0

// @f4 0x1404d8f00
// Script::GetSceneActionPercentConditionFunction   tesconditionfunctions.cpp:13210
namespace f4m_1404d8f10 {
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


// stand-in: BGSScene
class BGSScene : public TESForm {
public:
    float BGSScene_GetSceneActionPercent(uint32_t actionID);    // how far a scene action has got, in percent
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);    // looks a form up by its ID

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
// src: string in the executable (console command table: GetSceneActionPercent, condition function)
bool Cmd_GetSceneActionPercent_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const uint32_t actionID = (uint32_t)(uintptr_t)param2;
    TESForm* form = TESForm_GetFormByNumericID((uint32_t)(uintptr_t)param1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    result = 0;
    if (scene) {
        result = scene->BGSScene_GetSceneActionPercent(actionID);
        if (Script_m_bSystemOutput && result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->ConsoleLog_PrintLine("Action %08x in scene %s is %0.f done .", actionID, scene->GetFormEditorID(), result);
        }
    }
    return true;
}
}   // namespace f4m_1404d8f10

// @f4 0x1404d8fd0
// Script::HasSharedPowerGridConditionFunction   tesconditionfunctions.cpp:13237
namespace f4m_1404d8fe0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    bool Workshop_HaveSharedPowerGrid(TESObjectREFR* other);   // whether two references are on the same workshop power grid
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasSharedPowerGrid, condition function)
bool Cmd_HasSharedPowerGrid_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const float one = 1.0f;
    if (params.m_actionRef && param1)
        result = params.m_actionRef->Workshop_HaveSharedPowerGrid((TESObjectREFR*)param1) ? one : 0.0f;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("The references %s on the same Power Grid.", result == one ? "ARE" : "ARE NOT");
    return true;
}
}   // namespace f4m_1404d8fe0

// @f4 0x1404da190
// Script::HasKeyConditionFunction   tesconditionfunctions.cpp:13911
namespace f4m_1404da1a0 {
class Actor;
class TESForm;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: REFR_LOCK (only the key is used here)
struct REFR_LOCK {
    uint8_t pad00[0x08];
    TESForm* m_key;                     // 08
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    REFR_LOCK* TESObjectREFR_GetLock();         // the lock data, if the reference has any

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_HasObjects(TESForm* item, void* extra, uint32_t a3, uint32_t a4, int32_t* count);   // looks for an item in the inventory
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasKey, condition function)
bool Cmd_HasKey_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    TESObjectREFR* ref = (TESObjectREFR*)param1;
    if (actor && ref) {
        const uint8_t type = ref->m_baseObject->m_formType;
        if (type == 0x1f || type == 0x20 || type == 0x37) {
            REFR_LOCK* lock = ref->TESObjectREFR_GetLock();
            if (lock) {
                int32_t count = 0;
                if (lock->m_key && actor->Actor_HasObjects(lock->m_key, 0, 1, 0, &count))
                    result = 1.0f;
            }
        }
    }
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("HasKey: %s", result == 0 ? "false" : "true");
    return true;
}
}   // namespace f4m_1404da1a0

// @f4 0x1404da290
// Script::IsPlayerListeningConditionFunction   tesconditionfunctions.cpp:13953
namespace f4m_1404da2a0 {
class TESObjectREFR;

bool RadioManager_IsPlayerListening(float radius);       // whether the player is listening within a radius

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerListening, condition function)
bool Cmd_IsPlayerListening_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    float radius = 0;
    void* value = param1;
    memcpy_s(&radius, sizeof(radius), &value, sizeof(radius));
    result = RadioManager_IsPlayerListening(radius) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        DAT_1458e0ae0->ConsoleLog_PrintLine("IsPlayerListening(%0.1f): %s", radius, result == 0.0f ? "false" : "true");
    return true;
}
}   // namespace f4m_1404da2a0

// @f4 0x1404daf50
// <lambda_b0a38f995e00b6bcbab3d8c9c1b0226b>::operator()   tesconditionfunctions.cpp:7301
namespace f4m_1404daf60 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern float DAT_142c48d60;

uint64_t lambda_b0a38f99_op_call(uint64_t *argument1,int64_t *argument2)
{
  char value1;
  int64_t *value2;

  if (*(char *)(*argument2 + 0x1a) == '\x1d') {
    value2 = (int64_t *)(*argument2 + 0x1e0);
    value1 = (char)(((Callback2R)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(*(uint32_t *)*argument1)));
    if (value1 != '\0') {
      *(uint32_t *)argument1[1] = 0x3f800000;
    }
  }
  if (DAT_142c48d60 == *(float *)argument1[1]) {
    return 0;
  }
  return 1;
}
}   // namespace f4m_1404daf60

// @f4 0x1404dafd0
// <lambda_9c3f4dc8083690b980d44779e637f7c0>::operator()   tesconditionfunctions.cpp:7432
namespace f4m_1404dafe0 {
struct Item_1404dafe0
{
    char pad[0x1a];
    uint8_t type;
};

bool TESObjectREFR_WornHasKeyword(void* p);
extern float DAT_142c48d60;

class Functor_1404dafe0
{
public:
    int lambda_9c3f4dc8_op_call(Item_1404dafe0* item);

    void** owner;
    float* value;
};

int Functor_1404dafe0::lambda_9c3f4dc8_op_call(Item_1404dafe0* item)
{
    if (item->type == 4 && TESObjectREFR_WornHasKeyword(*owner))
        *value = 1.0f;
    if (*value == DAT_142c48d60)
        return 0;
    return 1;
}
}   // namespace f4m_1404dafe0

// @f4 0x1404db9a0
// <lambda_d6a1dcb58466aaf5712ce3199162261b>::operator()   tesobjectrefr.h:1072
namespace f4m_1404db9b0 {
struct Sub_1404db9b0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual bool Check(uint32_t id);
};

struct Actor_1404db9b0
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x1e0 - 0x1b];
    Sub_1404db9b0 sub;                  // 0x1e0
};

struct Ref_1404db9b0
{
    Actor_1404db9b0* actor;
};

struct Values_1404db9b0
{
    uint32_t* id;
    float* value;
};

extern const float DAT_142c48d60;
bool BGSInventoryItem_IsEquipped(Ref_1404db9b0* ref, void* arg) throw();

struct Cond_1404db9b0
{
    Values_1404db9b0* values;

    int lambda_d6a1dcb5_op_call(Ref_1404db9b0* ref);
};

int Cond_1404db9b0::lambda_d6a1dcb5_op_call(Ref_1404db9b0* ref)
{
    if (!BGSInventoryItem_IsEquipped(ref, 0))
        return 1;
    Values_1404db9b0* v = values;
    Actor_1404db9b0* actor = ref->actor;
    if (actor->type == 0x1d)
    {
        if (actor->sub.Check(*v->id))
            *v->value = 1.0f;
    }
    if (DAT_142c48d60 == *v->value)
        return 0;
    return 1;
}
}   // namespace f4m_1404db9b0

// @f4 0x1404dbb40
// <lambda_b85d3c7aa9f526bcd534d8c5119cf01d>::operator()   aiprocess.h:1441
namespace f4m_1404dbb50 {
// src: PC_PDB_2019 0x1404dbb50 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
int32_t BGSListForm_GetItemIndex(uint8_t*, uint8_t*);

uint32_t lambda_b85d3c7a_op_call(uint8_t* a0, uint8_t* a1)
{
    float v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a1);
    if ((*(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0x1a) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
        t1 = *(uint64_t*)(a0 + 0x8);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r5 = BGSListForm_GetItemIndex((uint8_t*)t4, (uint8_t*)t0);
        if (((int32_t)r5 >= 0)) {
            v0 = DAT_142c48d60;
        } else {
            v0 = 0.0f;
        }
        *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2)) = v0;
        return (uint32_t)(v0 <= 0.0f);
    } else {
        return 1;
    }
}
}   // namespace f4m_1404dbb50

// @f4 0x1404dc0b0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_b85d3c7aa9f526bcd534d8c5119cf01d> >   bstarray.h:712
namespace f4m_1404dc0c0 {
class TESForm
{
public:
    char pad[0x1a];
    uint8_t formType;               // 0x1a
};

class BGSListForm
{
public:
    int GetItemIndex(const TESForm* form) const throw();
};

struct EquippedItem
{
    TESForm* item;                  // 0x00
    char pad[0x20];
};

struct ItemArray
{
    EquippedItem* data;             // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10
};

struct ConditionResult
{
    float* result;                  // 0x00
    BGSListForm** list;             // 0x08
};

struct Functor_1404dc0c0
{
    const uint8_t* type;            // 0x00
    ConditionResult** captured;     // 0x08
};

struct Visitor_1404dc0c0
{
    const uint8_t* type;
    ConditionResult** captured;

    int operator()(const EquippedItem* it) const
    {
        if (it->item->formType == *type)
        {
            ConditionResult* c = *captured;
            BGSListForm* list = *c->list;
            int index = list->GetItemIndex(it->item);
            float value = index >= 0 ? 1.0f : 0.0f;
            *c->result = value;
            return value <= 0.0f;
        }
        return 1;
    }
};

int BSTArray_ForEach(const ItemArray* array, const Visitor_1404dc0c0* functor)
{
    const EquippedItem* it = array->size == 0 ? 0 : array->data;
    const EquippedItem* last = array->size == 0 ? 0 : array->data + array->size;
    int result = 1;
    for (; it != last; ++it)
    {
        result = (*functor)(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1404dc0c0

// @f4 0x1404dc1a0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_d6a1dcb58466aaf5712ce3199162261b> >   bstarray.h:712
namespace f4m_1404dc1b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESForm;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool BGSInventoryItem_IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESForm* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSBipedObjectForm) + modding community (TestBodyPartByIndex in vtable slot 7)
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual bool TestBodyPartByIndex(unsigned int auiIndex) const;   // slot 7 (+0x38)
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectARMO: its BGSBipedObjectForm at 0x1e0)
class TESObjectARMO : public TESForm
{
public:
    char cData2[0x1e0 - 0x1b];
    BGSBipedObjectForm BipedObjectForm;
};

// The user lambda of the condition function: marks the result once an equipped armor covers the body part.
struct ArmorCoversBodyPartLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESForm* pObject = arItem.pObject;
        if (pObject->cFormType == 0x1d && static_cast<TESObjectARMO*>(pObject)->BipedObjectForm.TestBodyPartByIndex(ruiBodyPart))
            rfResult = 1.0F;
        return rfResult == 1.0F ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiBodyPart;
    float& rfResult;
};

// The lambda that hands the equipped items to the user lambda.
struct EquippedItemLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.BGSInventoryItem_IsEquipped(0))
            return rFunctor(arItem);
        return BSContainer::Continue;
    }

    const ArmorCoversBodyPartLambda& rFunctor;
};

// BSTArray<BGSInventoryItem>::ForEach<lambda> of TESConditionFunctions.cpp: visits the items until the functor stops.
// src: PC_PDB_2019 0x1404dc1b0
BSContainer::ForEachResult BSTArray_ForEach_2(const BSTArray<BGSInventoryItem>& arItems, const EquippedItemLambda& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1404dc1b0

// @f4 0x1404dca70
// BGSListForm::ForEachInList<<lambda_9c3f4dc8083690b980d44779e637f7c0> >   bgslistform.h:75
namespace f4m_1404dca80 {
class BGSKeyword;

class TESObjectREFR : public TESForm {
public:
    bool WornHasKeyword(BGSKeyword* keyword) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const {
        T const* first = 0;
        if (size)
            first = static_cast<T const*>(data);
        return first;
    }

    T const* end() const {
        T const* last = 0;
        if (size)
            last = static_cast<T const*>(data) + size;
        return last;
    }
};

struct WornKeywordVisitor {
    TESObjectREFR*& actor;
    float& result;

    bool operator()(TESForm* form) const {
        if (form->cFormType == 4 && actor->WornHasKeyword(static_cast<BGSKeyword*>(static_cast<void*>(form))))
            result = 1.0f;
        return 1.0f != result;
    }
};

class BGSListForm : public TESForm {
public:
    template <class Visitor>
    void ForEachInList(const Visitor& visit);

private:
    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<uint32_t>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// src: PC_PDB_2019 0x1404dca80
template <>
void BGSListForm::ForEachInList(const WornKeywordVisitor& visit)
{
    TESForm* const* current = ArrayOfForms.begin();
    TESForm* const* last = ArrayOfForms.end();
    for (; current != last; ++current) {
        if (!visit(*current))
            break;
    }
}
}   // namespace f4m_1404dca80

// @f4 0x1404de540
// Sky::IsRaining   sky.h:681
namespace f4m_1404de550 {
extern const float DAT_142c5b73c;
extern const float DAT_142c66f24;
extern const float DAT_142c4b194;

struct Node {
    uint8_t pad0[0xa72];
    uint8_t b72;
    uint8_t b73;
    uint8_t pada74[0x3];
    uint8_t flags;
};

struct Owner {
    uint8_t pad0[0x48];
    Node* first;
    Node* second;
    uint8_t pad58[0x308];
    float value;

    bool Check();
};

bool Owner::Check()
{
    if (first && (first->flags & 4)) {
        float a = (float)first->b72 * DAT_142c5b73c * DAT_142c66f24;
        if (a < value)
            goto yes;
    }
    if (second && (second->flags & 4)) {
        float b = (float)second->b73 * DAT_142c5b73c * DAT_142c66f24 + DAT_142c4b194;
        if (b > value)
            goto yes;
    }
    return false;
yes:
    return true;
}
}   // namespace f4m_1404de550

// @f4 0x1404de660
// Sky::IsSnowing   sky.h:693
namespace f4m_1404de670 {
extern const float DAT_142c5b73c;
extern const float DAT_142c66f24;
extern const float DAT_142c4b194;

// Source of the two byte values checked below.
struct RangeSource
{
    uint8_t unk000[0xa72];
    uint8_t nearValue;  // 0xa72
    uint8_t farValue;   // 0xa73
    uint8_t unka74[3];
    uint8_t flags;      // 0xa77
};

struct RangeChecker
{
    uint8_t unk000[0x48];
    RangeSource* nearSource;  // 0x48
    RangeSource* farSource;   // 0x50
    uint8_t unk058[0x308];
    float distance;           // 0x360
};

// Returns whether the distance is beyond the near source's scaled value or within the far source's.
bool Sky_IsSnowing(RangeChecker* checker)
{
    RangeSource* nearSource = checker->nearSource;
    return (nearSource && (nearSource->flags & 8) &&
            nearSource->nearValue * DAT_142c5b73c * DAT_142c66f24 < checker->distance) ||
           (checker->farSource && (checker->farSource->flags & 8) &&
            checker->farSource->farValue * DAT_142c5b73c * DAT_142c66f24 + DAT_142c4b194 > checker->distance);
}
}   // namespace f4m_1404de670

// @f4 0x1404de740
// NiACos   nimath.inl:25
namespace f4m_1404de750 {
extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;
extern const float DAT_142c49dd8;
float acosf_f(float x);

// Reasoned: piecewise: a constant up to the lower limit, the curve below the upper limit, 0 above.
float NiACos(float x)
{
    if (x > DAT_142c4b1f0)
    {
        if (x < DAT_142c48d60)
            return acosf_f(x);
        return 0.0f;
    }
    return DAT_142c49dd8;
}
}   // namespace f4m_1404de750
