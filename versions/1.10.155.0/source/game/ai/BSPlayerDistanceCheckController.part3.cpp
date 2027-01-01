#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e91330
// BSPlayerDistanceCheckController::CreateClone   bsplayerdistancecheckcontroller.cpp:123
namespace f4m_140e91340 {
class NiCloningProcess;
class NiObjectNET;

// src: PC_PDB_2019 (NiObject, 16 bytes)
// src: PC_PDB_2019 (NiTimeController, 0x48 bytes: its flags at 0x10)
class NiTimeController : public NiObject
{
public:
    NiTimeController() throw();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& kCloning);

    struct Flags
    {
        void Set(unsigned short ausMask) { usValue |= ausMask; }
        unsigned short usValue;
    };
    Flags m_uFlags;                            // 0x10
    NiObjectNET* m_pkTarget;                   // 0x18
    unsigned char unknown_0020[0x48 - 0x20];
};

// src: PC_PDB_2019 (BSPlayerDistanceCheckController, 96 bytes)
class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    typedef void (*DistanceCheckCallback)();

    BSPlayerDistanceCheckController()
    {
        for (int i = 0; i < 2; ++i)
            fCheckDistance[i] = -1.0f;
        fLastDistance = -1.0f;
        pfnCallback = 0;
        m_uFlags.Set(0x100);
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    // The index is clamped to the last entry, as in the out-of-line copies of these two.
    void SetCheckDistance(unsigned int auiIndex, float afDistance)
    {
        if (auiIndex > 1)
            auiIndex = 1;
        fCheckDistance[auiIndex] = afDistance;
    }
    float GetCheckDistance(unsigned int auiIndex) const
    {
        unsigned int uiIndex = 1;
        if (auiIndex < uiIndex)
            uiIndex = auiIndex;
        return fCheckDistance[uiIndex];
    }

    float fCheckDistance[2];             // 0x48
    float fLastDistance;                 // 0x50
    DistanceCheckCallback pfnCallback;   // 0x58
};

// src: PC_PDB_2019 0x140e91340
NiObject* BSPlayerDistanceCheckController::CreateClone(NiCloningProcess& kCloning)
{
    BSPlayerDistanceCheckController* pClone = new BSPlayerDistanceCheckController;
    // Q14: the callback is read through a __restrict copy of this, so its load may pass the clone's stores.
    BSPlayerDistanceCheckController* __restrict pSrc = this;
    float fFirst = GetCheckDistance(0);
    pClone->SetCheckDistance(0, fFirst);
    float fSecond = GetCheckDistance(1);
    pClone->pfnCallback = pSrc->pfnCallback;
    pClone->SetCheckDistance(1, fSecond);

    NiTimeController::CopyMembers(pClone, kCloning);
    return pClone;
}
}   // namespace f4m_140e91340

// @f4 0x140e91430
// BSPlayerDistanceCheckController::BSPlayerDistanceCheckController   bsplayerdistancecheckcontroller.cpp:30
namespace f4m_140e91440 {
extern uint8_t DAT_142d42ec8[];
void NiTimeController_ctor();

uint64_t * BSPlayerDistanceCheckController_ctor(uint64_t *argument1)

{
  NiTimeController_ctor();
  *argument1 = (uint64_t)DAT_142d42ec8;
  argument1[9] = 0xbf800000bf800000;
  *(uint32_t *)(argument1 + 10) = 0xbf800000;
  argument1[0xb] = 0;
  *(uint16_t *)(argument1 + 2) = *(uint16_t *)(argument1 + 2) | 0x100;
  return argument1;
}
}   // namespace f4m_140e91440

// @f4 0x140e914e0
// BSPlayerDistanceCheckController::GetCallback   bsplayerdistancecheckcontroller.cpp:66
namespace f4m_140e914f0 {
struct UnkObject {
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
    uint64_t unk50;
    void* unk58;
};

void* BSPlayerDistanceCheckController_GetCallback(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140e914f0

// @f4 0x142aa9480
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa9490 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aa9490

// @f4 0x142aa94b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa94c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa94c0

// @f4 0x142aa94f0
// `dynamic initializer for 'BSPlayerDistanceCheckController::ms_RTTI''   bsplayerdistancecheckcontroller.cpp:26
namespace f4m_142aa9500 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSPlayerDistanceCheckController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSPlayerDistanceCheckController; registers this Gamebryo type.
void RegisterType_BSPlayerDistanceCheckController()
{
    NiRTTI_ctor(&BSPlayerDistanceCheckController_ms_RTTI, "BSPlayerDistanceCheckController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142aa9500

// @f4 0x142bdffc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdffd0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdffd0
