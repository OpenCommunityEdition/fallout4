#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <stddef.h>

// @f4 0x1413cff70
// GameScript::`anonymous namespace'::mem_InputEnableLayer_DisablePlayerControls   bgsinputenablelayerbindings.cpp:68
namespace f4m_1413cff80 {
struct VirtualMachine;

// Input-enable layer object; the first field is its handle.
struct BSInputEnableLayer {
    uint32_t handle;
};

extern void* DAT_1458d0780;
extern void* pPlayer;

void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t handle, uint32_t mask, uint32_t zero, uint32_t flags);
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t handle, uint32_t mask, uint32_t zero, uint32_t flags);
void Actor_ForceUpdateCachedMovementType(void* player);

void GameScript_mem_InputEnableLayer_DisablePlayerControls(VirtualMachine* vm, uint32_t stackId, BSInputEnableLayer* layer,
                   bool abMovement, bool abFighting, bool abCamSwitch, bool abLooking,
                   bool abSneaking, bool abMenu, bool abActivate, bool abJournalTabs,
                   bool abVATS, bool abFavorites, bool abRunning)
{
    uint32_t userMask = 0;
    if (abMovement) {
        userMask = 0x401;
    }
    if (abFighting) {
        userMask |= 0x40;
    }
    uint32_t otherMask = 0;
    if (abCamSwitch) {
        otherMask = 8;
    }
    if (abLooking) {
        userMask |= 2;
    }
    if (abSneaking) {
        userMask |= 0x80;
    }
    if (abMenu) {
        userMask |= 0x100;
    }
    if (abActivate) {
        otherMask |= 2;
    }
    if (abJournalTabs) {
        otherMask |= 1;
    }
    if (abVATS) {
        otherMask |= 0x10;
    }
    if (abFavorites) {
        otherMask |= 0x20;
    }
    if (abRunning) {
        otherMask |= 0x100;
    }
    if (userMask != 0) {
        BSInputEnableManager_EnableUserEvent(DAT_1458d0780, layer->handle, userMask, 0, 3);
    }
    if (otherMask != 0) {
        BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, layer->handle, otherMask, 0, 3);
        Actor_ForceUpdateCachedMovementType(pPlayer);
    }
}
}   // namespace f4m_1413cff80

// @f4 0x1413d0070
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableActivate   bgsinputenablelayerbindings.cpp:100
namespace f4m_1413d0080 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 2 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableActivate(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 2, extra, 3);
}
}   // namespace f4m_1413d0080

// @f4 0x1413d00a0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableVATS   bgsinputenablelayerbindings.cpp:111
namespace f4m_1413d00b0 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 16 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableVATS(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 16, extra, 3);
}
}   // namespace f4m_1413d00b0

// @f4 0x1413d00d0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableCamSwitch   bgsinputenablelayerbindings.cpp:122
namespace f4m_1413d00e0 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 8 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableCamSwitch(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 8, extra, 3);
}
}   // namespace f4m_1413d00e0

// @f4 0x1413d0100
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableFastTravel   bgsinputenablelayerbindings.cpp:133
namespace f4m_1413d0110 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 4 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableFastTravel(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 4, extra, 3);
}
}   // namespace f4m_1413d0110

// @f4 0x1413d0130
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableFavorites   bgsinputenablelayerbindings.cpp:144
namespace f4m_1413d0140 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 32 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableFavorites(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 32, extra, 3);
}
}   // namespace f4m_1413d0140

// @f4 0x1413d0160
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableFighting   bgsinputenablelayerbindings.cpp:155
namespace f4m_1413d0170 {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 64 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableFighting(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, 64, extra, 3);
}
}   // namespace f4m_1413d0170

// @f4 0x1413d0190
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableJournal   bgsinputenablelayerbindings.cpp:166
namespace f4m_1413d01a0 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 1 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableJournal(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 1, extra, 3);
}
}   // namespace f4m_1413d01a0

// @f4 0x1413d01c0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableJumping   bgsinputenablelayerbindings.cpp:177
namespace f4m_1413d01d0 {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 1024 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableJumping(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, 1024, extra, 3);
}
}   // namespace f4m_1413d01d0

// @f4 0x1413d01f0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableLooking   bgsinputenablelayerbindings.cpp:188
namespace f4m_1413d0200 {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 2 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableLooking(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, 2, extra, 3);
}
}   // namespace f4m_1413d0200

// @f4 0x1413d0220
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableMenu   bgsinputenablelayerbindings.cpp:199
namespace f4m_1413d0230 {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 256 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableMenu(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, 256, extra, 3);
}
}   // namespace f4m_1413d0230

// @f4 0x1413d0250
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableMovement   bgsinputenablelayerbindings.cpp:210
namespace f4m_1413d0260 {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 1025 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableMovement(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, 1025, extra, 3);
}
}   // namespace f4m_1413d0260

// @f4 0x1413d0280
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableRunning   bgsinputenablelayerbindings.cpp:221
namespace f4m_1413d0290 {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d0780;
extern unsigned __int64 pPlayer;
void BSInputEnableManager_EnableOtherEvent(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned int);
void Actor_ForceUpdateCachedMovementType(unsigned __int64);

void GameScript_mem_InputEnableLayer_EnableRunning(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	unsigned int v0 = apArg2->u0;
	BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, v0, 0x100, auiArg3, 3);
	Actor_ForceUpdateCachedMovementType(pPlayer);
}
}   // namespace f4m_1413d0290

// @f4 0x1413d02c0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableSprinting   bgsinputenablelayerbindings.cpp:233
namespace f4m_1413d02d0 {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d0780;
extern unsigned __int64 pPlayer;
void BSInputEnableManager_EnableOtherEvent(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned int);
void Actor_ForceUpdateCachedMovementType(unsigned __int64);

void GameScript_mem_InputEnableLayer_EnableSprinting(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	unsigned int v0 = apArg2->u0;
	BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, v0, 0x400, auiArg3, 3);
	Actor_ForceUpdateCachedMovementType(pPlayer);
}
}   // namespace f4m_1413d02d0

// @f4 0x1413d0300
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableZKey   bgsinputenablelayerbindings.cpp:245
namespace f4m_1413d0310 {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 128 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableZKey(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, 128, extra, 3);
}
}   // namespace f4m_1413d0310

// @f4 0x1413d0330
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnablePlayerControls   bgsinputenablelayerbindings.cpp:266
namespace f4m_1413d0340 {
struct Manager_1413d0340;
struct Target_1413d0340;

extern Manager_1413d0340* DAT_1458d0780;
extern Target_1413d0340* pPlayer;

void BSInputEnableManager_EnableUserEvent(Manager_1413d0340* manager, uint32_t id, uint32_t flags, bool enable, uint32_t mode);
void BSInputEnableManager_EnableOtherEvent(Manager_1413d0340* manager, uint32_t id, uint32_t flags, bool enable, uint32_t mode);
void Actor_ForceUpdateCachedMovementType(Target_1413d0340* target);

void GameScript_mem_InputEnableLayer_EnablePlayerControls(void* a, void* b, const uint32_t* id, bool b1, bool b2, bool b3, bool b4, bool b5, bool b6,
                   bool b7, bool b8, bool b9, bool b10, bool b11)
{
    uint32_t setFlags = 0;
    uint32_t clearFlags = 0;
    if (b1) setFlags = 0x401;
    if (b2) setFlags |= 0x40;
    if (b3) clearFlags = 8;
    if (b4) setFlags |= 2;
    if (b5) setFlags |= 0x80;
    if (b6) setFlags |= 0x100;
    if (b7) clearFlags |= 2;
    if (b8) clearFlags |= 1;
    if (b9) clearFlags |= 0x10;
    if (b10) clearFlags |= 0x20;
    if (b11) clearFlags |= 0x100;
    if (setFlags)
        BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, setFlags, true, 3);
    if (clearFlags)
    {
        BSInputEnableManager_EnableOtherEvent(DAT_1458d0780, *id, clearFlags, true, 3);
        Actor_ForceUpdateCachedMovementType(pPlayer);
    }
}
}   // namespace f4m_1413d0340

// @f4 0x1413d0430
// GameScript::`anonymous namespace'::mem_InputEnableLayer_EnableSneaking   bgsinputenablelayerbindings.cpp:299
namespace f4m_1413d0440 {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* DAT_1458d0780;

// src: reasoned name (forwards the id it is given by reference, with the constants 128 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global DAT_1458d0780).
void GameScript_mem_InputEnableLayer_EnableSneaking(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *id, 128, extra, 3);
}
}   // namespace f4m_1413d0440

// @f4 0x1413d0460
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsActivateEnabled   bgsinputenablelayerbindings.cpp:309
namespace f4m_1413d0470 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsActivateEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 2);
}
}   // namespace f4m_1413d0470

// @f4 0x1413d0480
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsVATSEnabled   bgsinputenablelayerbindings.cpp:319
namespace f4m_1413d0490 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsVATSEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x10);
}
}   // namespace f4m_1413d0490

// @f4 0x1413d04a0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsCamSwitchEnabled   bgsinputenablelayerbindings.cpp:329
namespace f4m_1413d04b0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsCamSwitchEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 8);
}
}   // namespace f4m_1413d04b0

// @f4 0x1413d04c0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsFastTravelEnabled   bgsinputenablelayerbindings.cpp:339
namespace f4m_1413d04d0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFastTravelEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 4);
}
}   // namespace f4m_1413d04d0

// @f4 0x1413d04e0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsFavoritesEnabled   bgsinputenablelayerbindings.cpp:349
namespace f4m_1413d04f0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFavoritesEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x20);
}
}   // namespace f4m_1413d04f0

// @f4 0x1413d0500
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsFightingEnabled   bgsinputenablelayerbindings.cpp:359
namespace f4m_1413d0510 {
extern void* DAT_1458d0780;
void BSInputEnableManager_UserEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFightingEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_UserEventEnabled(DAT_1458d0780, *id, 0x40);
}
}   // namespace f4m_1413d0510

// @f4 0x1413d0520
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsJournalEnabled   bgsinputenablelayerbindings.cpp:369
namespace f4m_1413d0530 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsJournalEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 1);
}
}   // namespace f4m_1413d0530

// @f4 0x1413d0540
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsJumpingEnabled   bgsinputenablelayerbindings.cpp:380
namespace f4m_1413d0550 {
extern void* DAT_1458d0780;
void BSInputEnableManager_UserEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsJumpingEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_UserEventEnabled(DAT_1458d0780, *id, 0x400);
}
}   // namespace f4m_1413d0550

// @f4 0x1413d0560
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsLookingEnabled   bgsinputenablelayerbindings.cpp:390
namespace f4m_1413d0570 {
extern void* DAT_1458d0780;
void BSInputEnableManager_UserEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsLookingEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_UserEventEnabled(DAT_1458d0780, *id, 2);
}
}   // namespace f4m_1413d0570

// @f4 0x1413d0580
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsMenuEnabled   bgsinputenablelayerbindings.cpp:400
namespace f4m_1413d0590 {
extern void* DAT_1458d0780;
void BSInputEnableManager_UserEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsMenuEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_UserEventEnabled(DAT_1458d0780, *id, 0x100);
}
}   // namespace f4m_1413d0590

// @f4 0x1413d05a0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsMovementEnabled   bgsinputenablelayerbindings.cpp:410
namespace f4m_1413d05b0 {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d0780;
unsigned char BSInputEnableManager_UserEventEnabled(unsigned __int64, unsigned int, unsigned int);

unsigned char GameScript_mem_InputEnableLayer_IsMovementEnabled(void*, void*, Arg2* apArg2)
{
	unsigned char r0 = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, apArg2->u0, 1);
	if ((unsigned char)r0)
	{
	unsigned char r1 = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, apArg2->u0, 0x400);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1413d05b0

// @f4 0x1413d05f0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsRunningEnabled   bgsinputenablelayerbindings.cpp:420
namespace f4m_1413d0600 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsRunningEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x100);
}
}   // namespace f4m_1413d0600

// @f4 0x1413d0610
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsSprintingEnabled   bgsinputenablelayerbindings.cpp:430
namespace f4m_1413d0620 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsSprintingEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x400);
}
}   // namespace f4m_1413d0620

// @f4 0x1413d0630
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsZKeyEnabled   bgsinputenablelayerbindings.cpp:440
namespace f4m_1413d0640 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsZKeyEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x80);
}
}   // namespace f4m_1413d0640

// @f4 0x1413d0650
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsSneakingEnabled   bgsinputenablelayerbindings.cpp:450
namespace f4m_1413d0660 {
extern void* DAT_1458d0780;
void BSInputEnableManager_UserEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsSneakingEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_UserEventEnabled(DAT_1458d0780, *id, 0x80);
}
}   // namespace f4m_1413d0660

// @f4 0x1413d1c30
// `GameScript::BindBSInputEnableLayerToScript'::`2'::mem_InputEnableLayer_Reset::InputEnableLayer_Reset   bgsinputenablelayerbindings.cpp:503
namespace f4m_1413d1c40 {
extern void* DAT_1458d0780;
void BSInputEnableManager_ResetLayer(void*, unsigned);

void f_2_mem_InputEnableLayer_Reset_InputEnableLayer_Reset(void*, void*, const unsigned* id)
{
    BSInputEnableManager_ResetLayer(DAT_1458d0780, *id);
}
}   // namespace f4m_1413d1c40

// @f4 0x1413d2190
// BSInputEnableManager::AllocateNewLayer<<lambda_c1a5d136e23c384256600c16035810b3> >   bsinputenablemanager.h:157
namespace f4m_1413d21a0 {
extern const void* const DAT_142d9fe00[];
struct DebugNameFunctor_1413d21a0 { const void* const* vtable; void* name; };
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor_1413d21a0* functor);
void ForEachWithDebugName_1413d21a0(void* a, void* b, void* name) { DebugNameFunctor_1413d21a0 f; f.vtable = DAT_142d9fe00; f.name = name; BSInputEnableManager_AllocateNewLayerImpl(a, b, &f); }
}   // namespace f4m_1413d21a0

// @f4 0x1413d2650
// BSInputEnableManager::DebugNameFunctor<<lambda_c1a5d136e23c384256600c16035810b3> >::operator()   bsinputenablemanager.h:148
namespace f4m_1413d2660 {
void GameVM_GetStackFrame(void*, uint32_t, uint32_t, void*);
extern void* DAT_1458d3308;

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls GameVM_GetStackFrame).
void BSInputEnableManager_DebugNameFunctor_op_call(void* p0, void* p1)
{
    GameVM_GetStackFrame(DAT_1458d3308, *static_cast<uint32_t*>(*static_cast<void**>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8))), 0x1, p1);
}
}   // namespace f4m_1413d2660

// @f4 0x1413d2670
// BSInputEnableManager::DebugNameFunctor<<lambda_c1a5d136e23c384256600c16035810b3> >::`scalar deleting destructor'
namespace f4m_1413d2680 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d9fe00[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1413d2680 {
    const void* const* vftable;

    EventSink1413d2680* BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1413d2680* EventSink1413d2680::BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d9fe00;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413d2680

// @f4 0x142bf97b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf97c0 {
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
void DestroyNiPtrArray_142bf97c0() {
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
}   // namespace f4m_142bf97c0
