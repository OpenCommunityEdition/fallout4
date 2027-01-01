#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14069af00
// GetStanceKey   actordefshared.cpp:178
namespace f4m_14069af10 {
uint32_t GetStanceKey_f(uint32_t value, uint32_t value2)
{
    return value2 << 8 | value;
}
}   // namespace f4m_14069af10

// @f4 0x14069af10
// GetStanceFireLocationKey   actordefshared.cpp:188
namespace f4m_14069af20 {
// Packs a 16-bit low part and two bytes into one 32-bit value: low | byte2 << 16 | byte3 << 24.  src: reasoned name
unsigned int PackLowAndHighBytes(unsigned int low, unsigned int byte2, unsigned int byte3)
{
    return ((byte3 << 8 | byte2) << 16) | low;
}
}   // namespace f4m_14069af20

// @f4 0x142a555c0
// `dynamic initializer for 'ActionGunChange''   actordefshared.cpp:28
namespace f4m_142a555d0 {
extern unsigned char ActionGunChange_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionGunChange();

void init_ActionGunChange()
{
    BGSDefaultObject_ctor(ActionGunChange_f, "ActionGunChange_DO", 6, "The action sent when the player is switching weapons.");
    atexit_f(destroy_ActionGunChange);
}
}   // namespace f4m_142a555d0

// @f4 0x142a55600
// `dynamic initializer for 'ActionSwimStart''   actordefshared.cpp:25
namespace f4m_142a55610 {
extern unsigned char ActionSwimStart_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionSwimStart();

void init_ActionSwimStart()
{
    BGSDefaultObject_ctor(ActionSwimStart_f, "ActionSwimStart_DO", 6, "The action sent when an actor should start swimming.");
    atexit_f(destroy_ActionSwimStart);
}
}   // namespace f4m_142a55610

// @f4 0x142a55640
// `dynamic initializer for 'ActionSwimStop''   actordefshared.cpp:26
namespace f4m_142a55650 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition ActionSwimStop_f;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void destroy_ActionSwimStop();
int atexit_f(void (*cleanup)());

int init_ActionSwimStop()
{
    BGSDefaultObject_ctor(&ActionSwimStop_f, "ActionSwimStop_DO", 6,
                   "The action sent when an actor should stop swimming.");
    return atexit_f(destroy_ActionSwimStop);
}
}   // namespace f4m_142a55650

// @f4 0x142a55680
// `dynamic initializer for 'Chargen3rdPersonCamera''   actordefshared.cpp:29
namespace f4m_142a55690 {
extern unsigned char Chargen3rdPersonCamera_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Chargen3rdPersonCamera();

void init_Chargen3rdPersonCamera()
{
    BGSDefaultObject_ctor(Chargen3rdPersonCamera_f, "Chargen3rdPersonCamera_DO", 4, "This keyword is used to ignore user input data for the 3rd person camera. (0=normal, any other value=skip user data)");
    atexit_f(destroy_Chargen3rdPersonCamera);
}
}   // namespace f4m_142a55690

// @f4 0x142a556c0
// `dynamic initializer for 'JumpHeightModifyingActorValueDO''   actordefshared.cpp:42
namespace f4m_142a556d0 {
extern unsigned char JumpHeightModifyingActorValueDO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_JumpHeightModifyingActorValueDO();

void init_JumpHeightModifyingActorValueDO()
{
    BGSDefaultObject_ctor(JumpHeightModifyingActorValueDO_f, "JumpHeighModifyingActorValueDO", 0x62, "Multiplies the actor's jump height");
    atexit_f(destroy_JumpHeightModifyingActorValueDO);
}
}   // namespace f4m_142a556d0

// @f4 0x142a55700
// `dynamic initializer for 'KeywordActorTypeDogDO_SC''   actordefshared.cpp:21
namespace f4m_142a55710 {
extern unsigned char KeywordActorTypeDogDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordActorTypeDogDO_SC();

void init_KeywordActorTypeDogDO_SC()
{
    BGSDefaultObject_ctor(KeywordActorTypeDogDO_SC_f, "KeywordActorTypeDog_DO", 4, "This identifies an actor that is a dog.");
    atexit_f(destroy_KeywordActorTypeDogDO_SC);
}
}   // namespace f4m_142a55710

// @f4 0x142a55740
// `dynamic initializer for 'KeywordPlayerCanStimpak''   actordefshared.cpp:23
namespace f4m_142a55750 {
extern unsigned char KeywordPlayerCanStimpak_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPlayerCanStimpak();

void init_KeywordPlayerCanStimpak()
{
    BGSDefaultObject_ctor(KeywordPlayerCanStimpak_f, "KeywordPlayerCanStimpak", 4, "This identifies an actor that can get a stimpak from the player when in bleedout.");
    atexit_f(destroy_KeywordPlayerCanStimpak);
}
}   // namespace f4m_142a55750

// @f4 0x142a55780
// `dynamic initializer for 'KeywordRoboticsExpertCommandMode''   actordefshared.cpp:40
namespace f4m_142a55790 {
extern unsigned char KeywordRoboticsExpertCommandMode_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordRoboticsExpertCommandMode();

void init_KeywordRoboticsExpertCommandMode()
{
    BGSDefaultObject_ctor(KeywordRoboticsExpertCommandMode_f, "KeywordRoboticsExpertCommandMode_DO", 4, "This actor is in Robotics Expert Command Mode.");
    atexit_f(destroy_KeywordRoboticsExpertCommandMode);
}
}   // namespace f4m_142a55790

// @f4 0x142a557c0
// `dynamic initializer for 'NoPathFailureWarpingKeyword_SC''   actordefshared.cpp:22
namespace f4m_142a557d0 {
extern unsigned char NoPathFailureWarpingKeyword_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NoPathFailureWarpingKeyword_SC();

void init_NoPathFailureWarpingKeyword_SC()
{
    BGSDefaultObject_ctor(NoPathFailureWarpingKeyword_SC_f, "NoPathFailureWarping_DO", 4, "This disables path failure warping.");
    atexit_f(destroy_NoPathFailureWarpingKeyword_SC);
}
}   // namespace f4m_142a557d0

// @f4 0x142a55800
// `dynamic initializer for 'PerkGrenadeTrajectoryObject_DO''   actordefshared.cpp:31
namespace f4m_142a55810 {
extern unsigned char PerkGrenadeTrajectoryObject_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PerkGrenadeTrajectoryObject_DO();

void init_PerkGrenadeTrajectoryObject_DO()
{
    BGSDefaultObject_ctor(PerkGrenadeTrajectoryObject_DO_f, "PerkGrenadeTrajectoryObject_DO", 0x24, "The object used for the grenade trajectory perk");
    atexit_f(destroy_PerkGrenadeTrajectoryObject_DO);
}
}   // namespace f4m_142a55810

// @f4 0x142a55840
// `dynamic initializer for 'PerkGrenadeTrajectoryShader_DO''   actordefshared.cpp:32
namespace f4m_142a55850 {
extern unsigned char PerkGrenadeTrajectoryShader_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PerkGrenadeTrajectoryShader_DO();

void init_PerkGrenadeTrajectoryShader_DO()
{
    BGSDefaultObject_ctor(PerkGrenadeTrajectoryShader_DO_f, "PerkGrenadeTrajectoryShader_DO", 0x58, "The effect shader used for the grenade trajectory perk");
    atexit_f(destroy_PerkGrenadeTrajectoryShader_DO);
}
}   // namespace f4m_142a55850

// @f4 0x142bb7fd0
// `dynamic atexit destructor for 'ActionGunChange''
namespace f4m_142bb7fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionGunChange_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionGunChange() { BGSDefaultObject_dtor(&ActionGunChange_f); }
}   // namespace f4m_142bb7fe0

// @f4 0x142bb7fe0
// `dynamic atexit destructor for 'ActionSwimStart''
namespace f4m_142bb7ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionSwimStart_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionSwimStart() { BGSDefaultObject_dtor(&ActionSwimStart_f); }
}   // namespace f4m_142bb7ff0

// @f4 0x142bb7ff0
// `dynamic atexit destructor for 'ActionSwimStop''
namespace f4m_142bb8000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionSwimStop_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionSwimStop() { BGSDefaultObject_dtor(&ActionSwimStop_f); }
}   // namespace f4m_142bb8000

// @f4 0x142bb8000
// `dynamic atexit destructor for 'Chargen3rdPersonCamera''
namespace f4m_142bb8010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Chargen3rdPersonCamera_f;
void BGSDefaultObject_dtor(void *object);

void destroy_Chargen3rdPersonCamera() { BGSDefaultObject_dtor(&Chargen3rdPersonCamera_f); }
}   // namespace f4m_142bb8010

// @f4 0x142bb8010
// `dynamic atexit destructor for 'JumpHeightModifyingActorValueDO''
namespace f4m_142bb8020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JumpHeightModifyingActorValueDO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_JumpHeightModifyingActorValueDO() { BGSDefaultObject_dtor(&JumpHeightModifyingActorValueDO_f); }
}   // namespace f4m_142bb8020

// @f4 0x142bb8020
// `dynamic atexit destructor for 'KeywordActorTypeDogDO_SC''
namespace f4m_142bb8030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordActorTypeDogDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordActorTypeDogDO_SC() { BGSDefaultObject_dtor(&KeywordActorTypeDogDO_SC_f); }
}   // namespace f4m_142bb8030

// @f4 0x142bb8030
// `dynamic atexit destructor for 'KeywordPlayerCanStimpak''
namespace f4m_142bb8040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlayerCanStimpak_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPlayerCanStimpak() { BGSDefaultObject_dtor(&KeywordPlayerCanStimpak_f); }
}   // namespace f4m_142bb8040

// @f4 0x142bb8040
// `dynamic atexit destructor for 'KeywordRoboticsExpertCommandMode''
namespace f4m_142bb8050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRoboticsExpertCommandMode_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordRoboticsExpertCommandMode() { BGSDefaultObject_dtor(&KeywordRoboticsExpertCommandMode_f); }
}   // namespace f4m_142bb8050

// @f4 0x142bb8050
// `dynamic atexit destructor for 'NoPathFailureWarpingKeyword_SC''
namespace f4m_142bb8060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoPathFailureWarpingKeyword_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NoPathFailureWarpingKeyword_SC() { BGSDefaultObject_dtor(&NoPathFailureWarpingKeyword_SC_f); }
}   // namespace f4m_142bb8060

// @f4 0x142bb8060
// `dynamic atexit destructor for 'PerkGrenadeTrajectoryObject_DO''
namespace f4m_142bb8070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkGrenadeTrajectoryObject_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkGrenadeTrajectoryObject_DO() { BGSDefaultObject_dtor(&PerkGrenadeTrajectoryObject_DO_f); }
}   // namespace f4m_142bb8070

// @f4 0x142bb8070
// `dynamic atexit destructor for 'PerkGrenadeTrajectoryShader_DO''
namespace f4m_142bb8080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkGrenadeTrajectoryShader_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkGrenadeTrajectoryShader_DO() { BGSDefaultObject_dtor(&PerkGrenadeTrajectoryShader_DO_f); }
}   // namespace f4m_142bb8080
