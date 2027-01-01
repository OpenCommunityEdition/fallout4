#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stdlib.h>
#include "Actor.h"
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140f67390
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f673a0 {
struct Manager140f673a0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140f673a0* DAT_1458cd0a0;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140f673a0 {
    uint32_t id;

    bool lambda_3917b636_op_call(void* const* object);
};

bool Visitor140f673a0::lambda_3917b636_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140f673a0

// @f4 0x140f673e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f673f0 {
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
}   // namespace f4m_140f673f0

// @f4 0x140f70e60
// <lambda_a2367a4cd4b9f252c7023c069e5012cf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f70e70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a2367a4c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70e70

// @f4 0x140f70f60
// <lambda_0d46dc28b9232f727cf5f2b8d790a623>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f70f70 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0d46dc28_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70f70

// @f4 0x140f70fe0
// <lambda_37bc8f009b866798cec79aaee916a48c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f70ff0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_37bc8f00_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70ff0

// @f4 0x140f71100
// <lambda_ec7c26de7d8d67e51868bbdd38e9aeb9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f71110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ec7c26de_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f71110

// @f4 0x140f71150
// <lambda_ec7c26de7d8d67e51868bbdd38e9aeb9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f71160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ec7c26de(ManagedObject* const& object)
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
}   // namespace f4m_140f71160

// @f4 0x140f712f0
// <lambda_dbfea667e3a602138170c438c05afb1e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f71300 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_dbfea667_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140f71300

// @f4 0x140f71310
// <lambda_dbfea667e3a602138170c438c05afb1e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f71320 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_dbfea667(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_140f71320

// @f4 0x140f8bde0
// PipboyManager::GetItemAnimOnClose   pipboymanager.h:97
namespace f4m_140f8bdf0 {
// PipboyManager_GetItemAnimOnClose: qword field getter at far offset 0x1b0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long PipboyManager_GetItemAnimOnClose(void* self) { return *(long long*)((char*)self + 0x1b0); }
}   // namespace f4m_140f8bdf0
