#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b37b40
// nsHUDTypes::ObjectiveData::ObjectiveData   hudtypes.cpp:56
namespace f4m_140b37b50 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);
extern "C" void* HUDCRC32_HDT_OBJECTIVE_ADDED;

struct Cls_140b37b50 {
    uint8_t unk00[8];
    bool field_08;
    bool field_09;
};

extern "C" Cls_140b37b50* nsHUDTypes_ObjectiveData_ctor(Cls_140b37b50* self, void* other)
{
    BSFixedStringCS_ctor(self, static_cast<uint8_t*>(other) + 8);
    self->field_08 = *static_cast<void**>(other) != HUDCRC32_HDT_OBJECTIVE_ADDED;
    if (*static_cast<void**>(other) == HUDCRC32_HDT_OBJECTIVE_ADDED &&
        (static_cast<uint8_t*>(*reinterpret_cast<void**>(static_cast<uint8_t*>(other) + 0x18))[0x20] & 1) > 0) {
        self->field_09 = true;
        return self;
    }
    self->field_09 = false;
    return self;
}
}   // namespace f4m_140b37b50

// @f4 0x140b37ea0
// <lambda_825a184fdca8eda232b70a2d058d5234>::operator()   bgsbasealias.h:166
namespace f4m_140b37eb0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_825a184f_op_call: notify the optional object, then report success.
int lambda_825a184f_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b37eb0

// @f4 0x140b37ed0
// <lambda_825a184fdca8eda232b70a2d058d5234>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140b37ee0 {
// src: PDB 1.10.155  (BGSBaseAlias_vtbl)
struct BGSBaseAlias
{
    virtual void Destroy() {}
    virtual bool Load(void*) { return false; }
    virtual void InitItem(void*) {}
    virtual void* QType() { return nullptr; }
    virtual void* QExternalQuest() { return nullptr; }
    virtual void ClearExternalQuest() {}
    virtual void UpdateFromExternalAlias() {}
    virtual void* GetLinkedAlias() { return nullptr; }
};

// Callback that refreshes an alias from its external source; result is a ForEachRes.
// src: PDB 1.10.155
__int64 lambda_825a184f(BGSBaseAlias* apAlias)
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}
}   // namespace f4m_140b37ee0

// @f4 0x140b37f00
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b37f10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b37f10

// @f4 0x142a843e0
// `anonymous namespace'::`dynamic initializer for 'strCompleteQuestSound''   hudtypes.cpp:29
namespace f4m_142a843f0 {
class BSFixedString;

extern BSFixedString strCompleteQuestSound_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strCompleteQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestCompleteFixedString()
{
    BSFixedString_ctor(&strCompleteQuestSound_f, "UIQuestComplete");
    atexit_f(destroy_strCompleteQuestSound);
}
}   // namespace f4m_142a843f0

// @f4 0x142a84410
// `anonymous namespace'::`dynamic initializer for 'strMUSQuestComplete_BoS''   hudtypes.cpp:43
namespace f4m_142a84420 {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_BoS_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMUSQuestComplete_BoS();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteBrotherhoodFixedString()
{
    BSFixedString_ctor(&strMUSQuestComplete_BoS_f, "MUSQuestCompleteBrotherhood");
    atexit_f(destroy_strMUSQuestComplete_BoS);
}
}   // namespace f4m_142a84420

// @f4 0x142a84440
// `anonymous namespace'::`dynamic initializer for 'strMUSQuestComplete_Inst''   hudtypes.cpp:44
namespace f4m_142a84450 {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_Inst_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMUSQuestComplete_Inst();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteInstituteFixedString()
{
    BSFixedString_ctor(&strMUSQuestComplete_Inst_f, "MUSQuestCompleteInstitute");
    atexit_f(destroy_strMUSQuestComplete_Inst);
}
}   // namespace f4m_142a84450

// @f4 0x142a84470
// `anonymous namespace'::`dynamic initializer for 'strMUSQuestComplete_MM''   hudtypes.cpp:46
namespace f4m_142a84480 {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_MM_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMUSQuestComplete_MM();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMinutemenFixedString()
{
    BSFixedString_ctor(&strMUSQuestComplete_MM_f, "MUSQuestCompleteMinutemen");
    atexit_f(destroy_strMUSQuestComplete_MM);
}
}   // namespace f4m_142a84480

// @f4 0x142a844a0
// `anonymous namespace'::`dynamic initializer for 'strMUSQuestComplete_MQ''   hudtypes.cpp:45
namespace f4m_142a844b0 {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_MQ_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMUSQuestComplete_MQ();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMainQuestFixedString()
{
    BSFixedString_ctor(&strMUSQuestComplete_MQ_f, "MUSQuestCompleteMainQuest");
    atexit_f(destroy_strMUSQuestComplete_MQ);
}
}   // namespace f4m_142a844b0

// @f4 0x142a844d0
// `anonymous namespace'::`dynamic initializer for 'strMUSQuestComplete_RR''   hudtypes.cpp:47
namespace f4m_142a844e0 {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_RR_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMUSQuestComplete_RR();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteRailroadFixedString()
{
    BSFixedString_ctor(&strMUSQuestComplete_RR_f, "MUSQuestCompleteRailroad");
    atexit_f(destroy_strMUSQuestComplete_RR);
}
}   // namespace f4m_142a844e0

// @f4 0x142a84500
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundBoS''   hudtypes.cpp:37
namespace f4m_142a84510 {
class BSFixedString;

extern BSFixedString strMarkerSoundBoS_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundBoS();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryBrotherhoodFixedString()
{
    BSFixedString_ctor(&strMarkerSoundBoS_f, "MUSDiscoveryBrotherhood");
    atexit_f(destroy_strMarkerSoundBoS);
}
}   // namespace f4m_142a84510

// @f4 0x142a84530
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundCity''   hudtypes.cpp:34
namespace f4m_142a84540 {
class BSFixedString;

extern BSFixedString strMarkerSoundCity_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundCity();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryCityFixedString()
{
    BSFixedString_ctor(&strMarkerSoundCity_f, "MUSDiscoveryCity");
    atexit_f(destroy_strMarkerSoundCity);
}
}   // namespace f4m_142a84540

// @f4 0x142a84560
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundDungeon''   hudtypes.cpp:35
namespace f4m_142a84570 {
class BSFixedString;

extern BSFixedString strMarkerSoundDungeon_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundDungeon();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryDungeonFixedString()
{
    BSFixedString_ctor(&strMarkerSoundDungeon_f, "MUSDiscoveryDungeon");
    atexit_f(destroy_strMarkerSoundDungeon);
}
}   // namespace f4m_142a84570

// @f4 0x142a84590
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundGeneric''   hudtypes.cpp:41
namespace f4m_142a845a0 {
class BSFixedString;

extern BSFixedString strMarkerSoundGeneric_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundGeneric();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryGenericFixedString()
{
    BSFixedString_ctor(&strMarkerSoundGeneric_f, "MUSDiscoveryGeneric");
    atexit_f(destroy_strMarkerSoundGeneric);
}
}   // namespace f4m_142a845a0

// @f4 0x142a845c0
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundInstitute''   hudtypes.cpp:38
namespace f4m_142a845d0 {
class BSFixedString;

extern BSFixedString strMarkerSoundInstitute_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundInstitute();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryInstituteFixedString()
{
    BSFixedString_ctor(&strMarkerSoundInstitute_f, "MUSDiscoveryInstitute");
    atexit_f(destroy_strMarkerSoundInstitute);
}
}   // namespace f4m_142a845d0

// @f4 0x142a845f0
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundMinutemen''   hudtypes.cpp:39
namespace f4m_142a84600 {
class BSFixedString;

extern BSFixedString strMarkerSoundMinutemen_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundMinutemen();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryMinutemenFixedString()
{
    BSFixedString_ctor(&strMarkerSoundMinutemen_f, "MUSDiscoveryMinutemen");
    atexit_f(destroy_strMarkerSoundMinutemen);
}
}   // namespace f4m_142a84600

// @f4 0x142a84620
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundRailroad''   hudtypes.cpp:40
namespace f4m_142a84630 {
class BSFixedString;

extern BSFixedString strMarkerSoundRailroad_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundRailroad();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryRailroadFixedString()
{
    BSFixedString_ctor(&strMarkerSoundRailroad_f, "MUSDiscoveryRailroad");
    atexit_f(destroy_strMarkerSoundRailroad);
}
}   // namespace f4m_142a84630

// @f4 0x142a84650
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundSanctuary''   hudtypes.cpp:36
namespace f4m_142a84660 {
class BSFixedString;

extern BSFixedString strMarkerSoundSanctuary_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundSanctuary();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownSanctuaryReturnFixedString()
{
    BSFixedString_ctor(&strMarkerSoundSanctuary_f, "MUSDiscoveryTownSanctuaryReturn");
    atexit_f(destroy_strMarkerSoundSanctuary);
}
}   // namespace f4m_142a84660

// @f4 0x142a84680
// `anonymous namespace'::`dynamic initializer for 'strMarkerSoundTown''   hudtypes.cpp:33
namespace f4m_142a84690 {
class BSFixedString;

extern BSFixedString strMarkerSoundTown_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strMarkerSoundTown();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownFixedString()
{
    BSFixedString_ctor(&strMarkerSoundTown_f, "MUSDiscoveryTown");
    atexit_f(destroy_strMarkerSoundTown);
}
}   // namespace f4m_142a84690

// @f4 0x142a846b0
// `anonymous namespace'::`dynamic initializer for 'strNewQuestSound''   hudtypes.cpp:28
namespace f4m_142a846c0 {
class BSFixedString;

extern BSFixedString strNewQuestSound_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strNewQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestNewFixedString()
{
    BSFixedString_ctor(&strNewQuestSound_f, "UIQuestNew");
    atexit_f(destroy_strNewQuestSound);
}
}   // namespace f4m_142a846c0

// @f4 0x142a846e0
// `anonymous namespace'::`dynamic initializer for 'strUpdateQuestSound''   hudtypes.cpp:30
namespace f4m_142a846f0 {
class BSFixedString;

extern BSFixedString strUpdateQuestSound_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strUpdateQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestUpdateFixedString()
{
    BSFixedString_ctor(&strUpdateQuestSound_f, "UIQuestUpdate");
    atexit_f(destroy_strUpdateQuestSound);
}
}   // namespace f4m_142a846f0

// @f4 0x142a84710
// `anonymous namespace'::`dynamic initializer for 'strUpdateSkillSound''   hudtypes.cpp:31
namespace f4m_142a84720 {
class BSFixedString;

extern BSFixedString strUpdateSkillSound_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strUpdateSkillSound();

// src: The initializer's string literal supplies the name.
void InitializeUISkillIncreaseFixedString()
{
    BSFixedString_ctor(&strUpdateSkillSound_f, "UISkillIncrease");
    atexit_f(destroy_strUpdateSkillSound);
}
}   // namespace f4m_142a84720

// @f4 0x142bcc600
// `anonymous namespace'::`dynamic atexit destructor for 'strCompleteQuestSound''
namespace f4m_142bcc610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCompleteQuestSound_f;
void BSFixedString_dtor(void *object);

void destroy_strCompleteQuestSound() { BSFixedString_dtor(&strCompleteQuestSound_f); }
}   // namespace f4m_142bcc610

// @f4 0x142bcc610
// `anonymous namespace'::`dynamic atexit destructor for 'strMUSQuestComplete_BoS''
namespace f4m_142bcc620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_BoS_f;
void BSFixedString_dtor(void *object);

void destroy_strMUSQuestComplete_BoS() { BSFixedString_dtor(&strMUSQuestComplete_BoS_f); }
}   // namespace f4m_142bcc620

// @f4 0x142bcc620
// `anonymous namespace'::`dynamic atexit destructor for 'strMUSQuestComplete_Inst''
namespace f4m_142bcc630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_Inst_f;
void BSFixedString_dtor(void *object);

void destroy_strMUSQuestComplete_Inst() { BSFixedString_dtor(&strMUSQuestComplete_Inst_f); }
}   // namespace f4m_142bcc630

// @f4 0x142bcc630
// `anonymous namespace'::`dynamic atexit destructor for 'strMUSQuestComplete_MM''
namespace f4m_142bcc640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_MM_f;
void BSFixedString_dtor(void *object);

void destroy_strMUSQuestComplete_MM() { BSFixedString_dtor(&strMUSQuestComplete_MM_f); }
}   // namespace f4m_142bcc640

// @f4 0x142bcc640
// `anonymous namespace'::`dynamic atexit destructor for 'strMUSQuestComplete_MQ''
namespace f4m_142bcc650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_MQ_f;
void BSFixedString_dtor(void *object);

void destroy_strMUSQuestComplete_MQ() { BSFixedString_dtor(&strMUSQuestComplete_MQ_f); }
}   // namespace f4m_142bcc650

// @f4 0x142bcc650
// `anonymous namespace'::`dynamic atexit destructor for 'strMUSQuestComplete_RR''
namespace f4m_142bcc660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_RR_f;
void BSFixedString_dtor(void *object);

void destroy_strMUSQuestComplete_RR() { BSFixedString_dtor(&strMUSQuestComplete_RR_f); }
}   // namespace f4m_142bcc660

// @f4 0x142bcc660
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundBoS''
namespace f4m_142bcc670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundBoS_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundBoS() { BSFixedString_dtor(&strMarkerSoundBoS_f); }
}   // namespace f4m_142bcc670

// @f4 0x142bcc670
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundCity''
namespace f4m_142bcc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundCity_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundCity() { BSFixedString_dtor(&strMarkerSoundCity_f); }
}   // namespace f4m_142bcc680

// @f4 0x142bcc680
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundDungeon''
namespace f4m_142bcc690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundDungeon_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundDungeon() { BSFixedString_dtor(&strMarkerSoundDungeon_f); }
}   // namespace f4m_142bcc690

// @f4 0x142bcc690
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundGeneric''
namespace f4m_142bcc6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundGeneric_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundGeneric() { BSFixedString_dtor(&strMarkerSoundGeneric_f); }
}   // namespace f4m_142bcc6a0

// @f4 0x142bcc6a0
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundInstitute''
namespace f4m_142bcc6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundInstitute_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundInstitute() { BSFixedString_dtor(&strMarkerSoundInstitute_f); }
}   // namespace f4m_142bcc6b0

// @f4 0x142bcc6b0
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundMinutemen''
namespace f4m_142bcc6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundMinutemen_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundMinutemen() { BSFixedString_dtor(&strMarkerSoundMinutemen_f); }
}   // namespace f4m_142bcc6c0

// @f4 0x142bcc6c0
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundRailroad''
namespace f4m_142bcc6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundRailroad_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundRailroad() { BSFixedString_dtor(&strMarkerSoundRailroad_f); }
}   // namespace f4m_142bcc6d0

// @f4 0x142bcc6d0
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundSanctuary''
namespace f4m_142bcc6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundSanctuary_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundSanctuary() { BSFixedString_dtor(&strMarkerSoundSanctuary_f); }
}   // namespace f4m_142bcc6e0

// @f4 0x142bcc6e0
// `anonymous namespace'::`dynamic atexit destructor for 'strMarkerSoundTown''
namespace f4m_142bcc6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundTown_f;
void BSFixedString_dtor(void *object);

void destroy_strMarkerSoundTown() { BSFixedString_dtor(&strMarkerSoundTown_f); }
}   // namespace f4m_142bcc6f0

// @f4 0x142bcc6f0
// `anonymous namespace'::`dynamic atexit destructor for 'strNewQuestSound''
namespace f4m_142bcc700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strNewQuestSound_f;
void BSFixedString_dtor(void *object);

void destroy_strNewQuestSound() { BSFixedString_dtor(&strNewQuestSound_f); }
}   // namespace f4m_142bcc700

// @f4 0x142bcc700
// `anonymous namespace'::`dynamic atexit destructor for 'strUpdateQuestSound''
namespace f4m_142bcc710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateQuestSound_f;
void BSFixedString_dtor(void *object);

void destroy_strUpdateQuestSound() { BSFixedString_dtor(&strUpdateQuestSound_f); }
}   // namespace f4m_142bcc710

// @f4 0x142bcc710
// `anonymous namespace'::`dynamic atexit destructor for 'strUpdateSkillSound''
namespace f4m_142bcc720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateSkillSound_f;
void BSFixedString_dtor(void *object);

void destroy_strUpdateSkillSound() { BSFixedString_dtor(&strUpdateSkillSound_f); }
}   // namespace f4m_142bcc720
