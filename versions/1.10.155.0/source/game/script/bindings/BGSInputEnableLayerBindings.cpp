#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <stddef.h>

// @f4 0x1413cfd70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413cfd80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413cfd80

// @f4 0x1413cfdc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413cfdd0 {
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
}   // namespace f4m_1413cfdd0

// @f4 0x1413cff20
// GameScript::`anonymous namespace'::mem_InputEnableLayer_Delete   bgsinputenablelayerbindings.cpp:48
namespace f4m_1413cff30 {
extern "C" void* DAT_1458d3308;
extern "C" void GameVM_ForceReleaseObject(void* a, void* b);

struct Cls_1413cff30 {
    void* vtbl;
};

struct Vtbl_1413cff30 {
    uint8_t unk00[0x198];
    void* (__fastcall* get198)(Cls_1413cff30* self);
};

struct Obj_1413cff30 {
    void* vtbl;
};

struct Vtbl2_1413cff30 {
    uint8_t unk00[0x38];
    void* (__fastcall* call38)(Obj_1413cff30* self, uint32_t a2, void* a3);
};

extern "C" void GameScript_mem_InputEnableLayer_Delete(Cls_1413cff30* self, uint32_t a2, void* a3)
{
    void* r = reinterpret_cast<Vtbl_1413cff30*>(self->vtbl)->get198(self);
    void* g = DAT_1458d3308;
    Obj_1413cff30* obj = static_cast<Obj_1413cff30*>(r);
    void* out = reinterpret_cast<Vtbl2_1413cff30*>(obj->vtbl)->call38(obj, 0xa4, a3);
    GameVM_ForceReleaseObject(g, out);
}
}   // namespace f4m_1413cff30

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

// @f4 0x1413d0670
// GameScript::BindBSInputEnableLayerTypeToScript   bgsinputenablelayerbindings.cpp:460
namespace f4m_1413d0680 {
// src: STRING "InputEnableLayer" (the script object type name it passes); reasoned name. It forwards the type id 0xA4 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBSInputEnableLayerTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA4, "InputEnableLayer");
}
}   // namespace f4m_1413d0680

// @f4 0x1413d0690
// GameScript::BindBSInputEnableLayerToScript   bgsinputenablelayerbindings.cpp:467
namespace f4m_1413d06a0 {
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

struct BSInputEnableLayer;
struct StaticFunctionTag;
extern const void* const DAT_142d9f8e8[];
extern const void* const DAT_142d9fa78[];
extern const void* const DAT_142d9fc08[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void NF_util_NativeFunctionBase_ctor(NativeFunction*, const char*, const char*, bool isStatic, uint32_t parameterCount);
NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
NativeFunction* BSScript_NativeFunction11_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);

BSInputEnableLayer* GameScript_st_InputEnableLayer_Create(VirtualMachine*, uint32_t, StaticFunctionTag*);
void GameScript_mem_InputEnableLayer_Delete(VirtualMachine*, uint32_t, BSInputEnableLayer*);
void GameScript_mem_InputEnableLayer_DisablePlayerControls(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool);
void GameScript_mem_InputEnableLayer_EnableActivate(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableVATS(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableCamSwitch(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableFastTravel(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableFavorites(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableFighting(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableJournal(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableJumping(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableLooking(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableMenu(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableMovement(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableRunning(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableSprinting(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableZKey(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnablePlayerControls(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool);
void GameScript_mem_InputEnableLayer_EnableSneaking(VirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
bool GameScript_mem_InputEnableLayer_IsActivateEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsVATSEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsCamSwitchEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsFastTravelEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsFavoritesEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsFightingEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsJournalEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsJumpingEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsLookingEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsMenuEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsMovementEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsRunningEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsSprintingEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsZKeyEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsSneakingEnabled(VirtualMachine*, uint32_t, BSInputEnableLayer*);
void f_2_mem_InputEnableLayer_Reset_InputEnableLayer_Reset(VirtualMachine*, uint32_t, BSInputEnableLayer*);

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

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

void GameScript_BindBSInputEnableLayerToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_ctor, "Create", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_st_InputEnableLayer_Create), machine));
    machine->BindNativeMethod(NewFunction0("Delete", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_Delete), DAT_142d9f8e8, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction11_ctor, "DisablePlayerControls", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_DisablePlayerControls), machine));
    machine->BindNativeMethod(NewFunction1("EnableActivate", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableActivate), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableVATS", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableVATS), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableCamSwitch", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableCamSwitch), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableFastTravel", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableFastTravel), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableFavorites", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableFavorites), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableFighting", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableFighting), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableJournal", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableJournal), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableJumping", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableJumping), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableLooking", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableLooking), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableMenu", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableMenu), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableMovement", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableMovement), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableRunning", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableRunning), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableSprinting", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableSprinting), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableZKey", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableZKey), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction11_ctor, "EnablePlayerControls", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnablePlayerControls), machine));
    machine->BindNativeMethod(NewFunction1("EnableSneaking", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableSneaking), DAT_142d9fa78, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsActivateEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsActivateEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsVATSEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsVATSEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsCamSwitchEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsCamSwitchEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsFastTravelEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsFastTravelEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsFavoritesEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsFavoritesEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsFightingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsFightingEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsJournalEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsJournalEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsJumpingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsJumpingEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsLookingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsLookingEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsMenuEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsMenuEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsMovementEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsMovementEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsRunningEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsRunningEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsSprintingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsSprintingEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsZKeyEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsZKeyEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsSneakingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsSneakingEnabled), DAT_142d9fc08, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Reset", "InputEnableLayer", reinterpret_cast<NativeCallback>(f_2_mem_InputEnableLayer_Reset_InputEnableLayer_Reset), DAT_142d9f8e8, ScriptType::kNone));
    context.Leave();
}
}   // namespace f4m_1413d06a0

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

// @f4 0x1413d1c50
// BSScript::Internal::CreateVarFromValue<GameScript::Internal::BSInputEnableLayerWrapper>   bsscripttypetraitsobject.inl:44
namespace f4m_1413d1c60 {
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

// Builds the script variable for a game object of form type 0xa4: finds the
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
            if (vm->GetScriptObjectType(0xa4, typeInfo))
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
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0xa4, form);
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
}   // namespace f4m_1413d1c60

// @f4 0x1413d1e80
// BSScript::Internal::BindCObject<GameScript::Internal::BSInputEnableLayerWrapper>   bsscripttypetraitsobject.inl:21
namespace f4m_1413d1e90 {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct _1413d1e90_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1413d1e90_Holder {
    void* f00;
    _1413d1e90_Ref* ref;
};

struct _1413d1e90_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1413d1e90_Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1413d1e90_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1413d1e90_Self {
    _1413d1e90_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1413d1e90_Ctx* ctx, _1413d1e90_Target* tgt);
};

void __fastcall _1413d1e90_Self::ApplyValue(void* key, _1413d1e90_Ctx* ctx, _1413d1e90_Target* tgt) {
    _1413d1e90_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0xa4, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1413d1e90

// @f4 0x1413d1f60
// <lambda_222d1549d7baf28442f76c24a4554cda>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413d1f70 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_222d1549_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413d1f70

// @f4 0x1413d1fe0
// <lambda_3c72d18fca41f2b13f465b3b8a29b1fe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413d1ff0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3c72d18f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413d1ff0

// @f4 0x1413d2070
// <lambda_ed76cdc4e132643cec0b6476874097a1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413d2080 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ed76cdc4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413d2080

// @f4 0x1413d2090
// <lambda_ed76cdc4e132643cec0b6476874097a1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413d20a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ed76cdc4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413d20a0

// @f4 0x1413d20e0
// <lambda_e3c15462b9741722a5978656e73a8300>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413d20f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e3c15462_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413d20f0

// @f4 0x1413d2130
// <lambda_e3c15462b9741722a5978656e73a8300>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413d2140 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e3c15462(ManagedObject* const& object)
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
}   // namespace f4m_1413d2140

// @f4 0x1413d2190
// BSInputEnableManager::AllocateNewLayer<<lambda_c1a5d136e23c384256600c16035810b3> >   bsinputenablemanager.h:157
namespace f4m_1413d21a0 {
extern const void* const DAT_142d9fe00[];
struct DebugNameFunctor_1413d21a0 { const void* const* vtable; void* name; };
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor_1413d21a0* functor);
void ForEachWithDebugName_1413d21a0(void* a, void* b, void* name) { DebugNameFunctor_1413d21a0 f; f.vtable = DAT_142d9fe00; f.name = name; BSInputEnableManager_AllocateNewLayerImpl(a, b, &f); }
}   // namespace f4m_1413d21a0

// @f4 0x1413d22c0
// BSScript::NativeFunction0<BSInputEnableLayer,void>::NativeFunction0<BSInputEnableLayer,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d22d0 {
class BSInputEnableLayer;
struct NativeInputLayerFunction;

typedef void (*InputLayerCallback)(BSInputEnableLayer*);

extern void* DAT_142d9f8e8;
extern __declspec(thread) int32_t etMemContextS;

NativeInputLayerFunction* NF_util_NativeFunctionBase_ctor(NativeInputLayerFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kNone = 0 };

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

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeInputLayerFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    InputLayerCallback callbackFunction;

    NativeInputLayerFunction* BSScript_NativeFunction0_ctor_2(const char* name, const char* scriptClass, InputLayerCallback callback);
};

NativeInputLayerFunction* NativeInputLayerFunction::BSScript_NativeFunction0_ctor_2(const char* name, const char* scriptClass,
                                                          InputLayerCallback callback)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, false, 0);
    callbackFunction = callback;
    dispatch = &DAT_142d9f8e8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kNone);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413d22d0

// @f4 0x1413d2340
// BSScript::NativeFunction0<BSInputEnableLayer,bool>::NativeFunction0<BSInputEnableLayer,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d2350 {
extern char DAT_142d9fc08;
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
    object->vtable = &DAT_142d9fc08;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413d2350

// @f4 0x1413d23c0
// BSScript::NativeFunction11<BSInputEnableLayer,void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool>::NativeFunction11<BSInputEnableLayer,void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,b   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d23d0 {
class BSInputEnableLayer;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9, class Arg10, class Arg11>
    class NativeFunction11 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9, Arg10, Arg11);

        NativeFunction11(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413d23d0
    template <>
    NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::NativeFunction11(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 11)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(5);
        paramType = &params[1].type;
        *paramType = MakeType(5);
        paramType = &params[2].type;
        *paramType = MakeType(5);
        paramType = &params[3].type;
        *paramType = MakeType(5);
        paramType = &params[4].type;
        *paramType = MakeType(5);
        paramType = &params[5].type;
        *paramType = MakeType(5);
        paramType = &params[6].type;
        *paramType = MakeType(5);
        paramType = &params[7].type;
        *paramType = MakeType(5);
        paramType = &params[8].type;
        *paramType = MakeType(5);
        paramType = &params[9].type;
        *paramType = MakeType(5);
        paramType = &params[10].type;
        *paramType = MakeType(5);
    }
}
}   // namespace f4m_1413d23d0

// @f4 0x1413d2550
// BSScript::NativeFunction1<BSInputEnableLayer,void,bool>::NativeFunction1<BSInputEnableLayer,void,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d2560 {
extern char DAT_142d9fa78;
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
ScopeObject* BSScript_NativeFunction1_ctor(ScopeObject* object, void* first, void* second, void* extra)
{
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 1);
    object->vtable = &DAT_142d9fa78;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_1413d2560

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

// @f4 0x1413d26c0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSInputEnableLayer *>::`scalar deleting destructor'
namespace f4m_1413d26d0 {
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
}   // namespace f4m_1413d26d0

// @f4 0x1413d2720
// BSScript::NativeFunction0<BSInputEnableLayer,void>::`scalar deleting destructor'
namespace f4m_1413d2730 {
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
}   // namespace f4m_1413d2730

// @f4 0x1413d2780
// BSScript::NativeFunction0<BSInputEnableLayer,bool>::`scalar deleting destructor'
namespace f4m_1413d2790 {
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
}   // namespace f4m_1413d2790

// @f4 0x1413d27e0
// BSScript::NativeFunction11<BSInputEnableLayer,void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_1413d27f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction11_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d27f0

// @f4 0x1413d2840
// BSScript::NativeFunction1<BSInputEnableLayer,void,bool>::`scalar deleting destructor'
namespace f4m_1413d2850 {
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
}   // namespace f4m_1413d2850

// @f4 0x1413d28a0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSInputEnableLayer *>::StubHandler<BSInputEnableLayer *,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSInputEnableLayer *>::DummyStruct   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413d28b0 {
typedef uint64_t (*HelperCallback1413d28b0_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t NativeFunction0_StubHandler_CallStub(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413d28b0_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    BSScript_Internal_CreateVarFromValue(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413d28b0

// @f4 0x1413d2900
// BSScript::NativeFunction0<BSInputEnableLayer,void>::StubHandler<void,0,BSScript::NativeFunction0<BSInputEnableLayer,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413d2910 {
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

typedef void (*NativeFunction1413d2910)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413d2910(void* stack, NativeFunction1413d2910 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument);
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
}   // namespace f4m_1413d2910

// @f4 0x1413d29e0
// BSScript::NativeFunction1<BSInputEnableLayer,void,bool>::StubHandler<void,bool,0,BSScript::NativeFunction1<BSInputEnableLayer,void,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413d29f0 {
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
}   // namespace f4m_1413d29f0

// @f4 0x1413d2ac0
// BSScript::NativeFunction11<BSInputEnableLayer,void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool>::StubHandler<void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,0,BSScript::NativeFu   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413d2ad0 {
struct Variable_1413d2ad0 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_ExtractFromVariable(const void* var, void* vm);
    extern Variable_1413d2ad0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*QNoneValue_2_destroy_noneVar_2)();
    int atexit_f(void (*fn)());
    void BSScript_Variable_Assign(Variable_1413d2ad0* dst, const Variable_1413d2ad0* src);
    void BSScript_Variable_Cleanup(Variable_1413d2ad0* var);
}

static __forceinline void ResetToEmpty_1413d2ad0(Variable_1413d2ad0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        atexit_f(reinterpret_cast<void (*)()>(&QNoneValue_2_destroy_noneVar_2));
    }
    Variable_1413d2ad0 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1413d2ad0
bool CallStub_1413d2ad0(
    Variable_1413d2ad0& self,
    void (*fn)(void*, uint32_t, void*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool),
    bool a1,
    bool a2,
    bool a3,
    bool a4,
    bool a5,
    bool a6,
    bool a7,
    bool a8,
    bool a9,
    bool a10,
    bool a11,
    void* vm,
    uint32_t stackId,
    Variable_1413d2ad0& outResult)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_ExtractFromVariable(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
    } else {
        ok = false;
    }
    ResetToEmpty_1413d2ad0(outResult);
    return ok;
}
}   // namespace f4m_1413d2ad0

// @f4 0x1413d2c40
// BSScript::NativeFunction0<BSInputEnableLayer,bool>::StubHandler<bool,0,BSScript::NativeFunction0<BSInputEnableLayer,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413d2c50 {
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
struct TypeInfo_1413d2c50
{
	TypeInfo_1413d2c50() {}
	explicit TypeInfo_1413d2c50(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413d2c50
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413d2c50(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413d2c50(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413d2c50() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413d2c50& operator=(Variable_1413d2c50&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413d2c50 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413d2c50& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413d2c50 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413d2c50

// @f4 0x1413d2d00
// BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_1413d2d10 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_1413d2d10

// @f4 0x1413d2d20
// BSScript::TypeTraits<BSInputEnableLayer *>::CreateVarFromValue   bgsgamescripttypetraits.h:92
namespace f4m_1413d2d30 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_1413d2d30

// @f4 0x1413d2d40
// BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413d2d50 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1412c7e30* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1412c7e30* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa4u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa4u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413d2d50

// @f4 0x1413d2e10
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSInputEnableLayer *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d2e20 {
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
}   // namespace f4m_1413d2e20

// @f4 0x1413d2e20
// BSScript::NativeFunction0<BSInputEnableLayer,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d2e30 {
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
}   // namespace f4m_1413d2e30

// @f4 0x1413d2e30
// BSScript::NativeFunction0<BSInputEnableLayer,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d2e40 {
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
}   // namespace f4m_1413d2e40

// @f4 0x1413d2e40
// BSScript::NativeFunction11<BSInputEnableLayer,void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d2e50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction11_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d2e50

// @f4 0x1413d2e50
// BSScript::NativeFunction1<BSInputEnableLayer,void,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d2e60 {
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
}   // namespace f4m_1413d2e60

// @f4 0x1413d2e60
// BSScript::SelfTraits<BSInputEnableLayer>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413d2e70 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413d2e70

// @f4 0x1413d2e70
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSInputEnableLayer *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d2e80 {
class BSInputEnableLayer;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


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

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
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
BSScript::Variable BSScript_Internal_CreateVarFromValue(BSInputEnableLayer* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = BSScript_Internal_CreateVarFromValue(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d2e80

// @f4 0x1413d2f00
// BSScript::NativeFunction0<BSInputEnableLayer,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d2f10 {
class BSInputEnableLayer;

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
bool NativeFunction0_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSInputEnableLayer, void>::Callback callback,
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

template bool NativeFunction0<BSInputEnableLayer, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d2f10

// @f4 0x1413d2f60
// BSScript::NativeFunction0<BSInputEnableLayer,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d2f70 {
class BSInputEnableLayer;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSInputEnableLayer, bool>::Callback callback,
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

template bool NativeFunction0<BSInputEnableLayer, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d2f70

// @f4 0x1413d2fc0
// BSScript::NativeFunction11<BSInputEnableLayer,void,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d2fd0 {
class BSInputEnableLayer;
namespace BSScript {
struct Variable {
    unsigned __int64 type, value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
    Stack *parent;
    char invocationState[0x30];
    unsigned size;
};
}
using BSScript::Variable;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::IVirtualMachine;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template<class Base, class Result, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
struct NativeFunction11 {
    typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2, A3, A4, A5, A6, A7, A8, A9, A10);
    char functionState[0x50];
    Callback callback;
    bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &, const StackFrame &) const;
};
}
typedef BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool> InputFunction;
extern bool NativeFunction11_StubHandler_CallStub(Variable &, InputFunction::Callback, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, IVirtualMachine &, unsigned, Variable &);

static inline bool unpack(const StackFrame &frame, unsigned index, unsigned page) {
    if (index >= frame.size)
        return false;
    Variable *argument = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page);
    if (BSScript_TypeInfo_GetRawType(argument) == 5)
        return argument->value != 0;
    return false;
}

// src: RTTI for the input layer specialization, native dispatch slot 22.
template<>
bool InputFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm, unsigned stackID,
                                       Variable &result, const StackFrame &frame) const {
    unsigned page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    bool first = unpack(frame, 0, page);
    bool second = unpack(frame, 1, page);
    bool third = unpack(frame, 2, page);
    bool fourth = unpack(frame, 3, page);
    bool fifth = unpack(frame, 4, page);
    bool sixth = unpack(frame, 5, page);
    bool seventh = unpack(frame, 6, page);
    bool eighth = unpack(frame, 7, page);
    bool ninth = unpack(frame, 8, page);
    bool tenth = unpack(frame, 9, page);
    bool eleventh = unpack(frame, 10, page);
    return NativeFunction11_StubHandler_CallStub(base, callback, first, second, third, fourth, fifth, sixth, seventh,
                         eighth, ninth, tenth, eleventh, vm, stackID, result);
}
}   // namespace f4m_1413d2fd0

// @f4 0x1413d3330
// BSScript::NativeFunction1<BSInputEnableLayer,void,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d3340 {
// Object that owns the native function; only the field this function reads is named.
struct NativeFunctionOwner {
    char pad0[0x50];
    void* target;
};

// Argument block: the first pointer is the object the calls below operate on, and the count is checked before use.
struct ScriptArgumentBlock {
    void* first;
    char pad8[0x30];
    uint32_t count;
};

// Value returned by the lookup; its second word is tested for presence.
struct ScriptValueRef {
    void* key;
    void* value;
};

uint32_t BSScript_Stack_GetPageForFrame(void* head, ScriptArgumentBlock* args, void* object, int32_t mode);
ScriptValueRef* BSScript_Stack_GetStackFrameVariable(void* head, ScriptArgumentBlock* args, void* none, int32_t status);
int32_t BSScript_TypeInfo_GetRawType(ScriptValueRef* ref);
bool NativeFunction1_StubHandler_CallStub_2(void* frame, void* target, bool matches, void* object, int32_t mode, void* context);

bool BSScript_NativeFunction1_MarshallAndDispatch(NativeFunctionOwner* self, void* frame, void* object, int32_t mode, void* context,
                   ScriptArgumentBlock* args)
{
    int32_t status = BSScript_Stack_GetPageForFrame(args->first, args, object, mode);
    bool matches;
    if (args->count > 0) {
        ScriptValueRef* ref = BSScript_Stack_GetStackFrameVariable(args->first, args, nullptr, status);
        if (BSScript_TypeInfo_GetRawType(ref) == 5) {
            matches = ref->value != nullptr;
        } else {
            matches = false;
        }
    } else {
        matches = false;
    }
    return NativeFunction1_StubHandler_CallStub_2(frame, self->target, matches, object, mode, context);
}
}   // namespace f4m_1413d3340

// @f4 0x1413d3480
// BSScript::TypeTraits<BSInputEnableLayer *>::QTypeInfo   bgsgamescripttypetraits.h:54
namespace f4m_1413d3490 {
void BSScript_TypeTraits_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_QTypeInfo_2(void* apThis)
{
	BSScript_TypeTraits_QTypeInfo(apThis);
	return apThis;
}
}   // namespace f4m_1413d3490

// @f4 0x1413d3520
// BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413d3530 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413d3530_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413d3530_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413d3530(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0xa4, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413d3530

// @f4 0x142ad91d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad91e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad91e0

// @f4 0x142ad91f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad9200 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad9200

// @f4 0x142ad9210
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad9220 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad9220

// @f4 0x142ad9220
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad9230 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad9230

// @f4 0x142ad9240
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad9250 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad9250

// @f4 0x142ad9260
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad9270 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad9270

// @f4 0x142ad9280
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad9290 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad9290

// @f4 0x142ad92a0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad92b0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad92b0

// @f4 0x142ad92d0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad92e0 {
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
}   // namespace f4m_142ad92e0

// @f4 0x142ad9300
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad9310 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad9310

// @f4 0x142ad9330
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad9340 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad9340

// @f4 0x142ad9360
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad9370 {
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
}   // namespace f4m_142ad9370

// @f4 0x142ad9390
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad93a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade6e4;
extern float DAT_145ade6e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade6e4 = fBS2HkScaleSC_f;
	DAT_145ade6e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad93a0

// @f4 0x142ad93c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad93d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade6d4;
extern float DAT_145ade6d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade6d4 = fHk2BSScaleSC;
	DAT_145ade6d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad93d0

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

// @f4 0x142bf9840
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9850

// @f4 0x142bf9850
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9860

// @f4 0x142bf9860
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9870

// @f4 0x142bf9870
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9880

// @f4 0x142bf9880
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9890
