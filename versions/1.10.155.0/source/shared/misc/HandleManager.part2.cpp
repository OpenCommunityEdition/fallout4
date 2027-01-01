#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401d4be0
// HandleManager::KillSDM   handlemanager.cpp:30
namespace f4m_1401d4bf0 {
void BSPointerHandleManager_KillSDM();

void HandleManager_KillSDM(void)
{
    BSPointerHandleManager_KillSDM();
    return;
}
}   // namespace f4m_1401d4bf0

// @f4 0x1401d4bf0
// HandleManager::WarnForUndestroyedHandles   handlemanager.cpp:43
namespace f4m_1401d4c00 {
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    long refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

struct HandleEntry {
    uint32_t flags;
    uint32_t unk04;
    BSHandleRefObject* object;
};

extern BSReadWriteLock BSPointerHandleManager_HandleManagerLock;
extern HandleEntry BSPointerHandleManager_HandleEntries[0x200000];

// Visits every live reference in the handle table under the read lock.
void HandleManager_WarnForUndestroyedHandles()
{
    BSPointerHandleManager_HandleManagerLock.BSReadWriteLock_LockForRead();
    HandleEntry* entry = BSPointerHandleManager_HandleEntries;
    for (int i = 0; i < 0x200000; ++i) {
        const HandleEntry& e = *entry;
        if (e.flags & 0x4000000) {
            BSHandleRefObject* object = e.object;
            if (object) {
                TESObjectREFR* ref = reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
                if (ref) {
                    ref->Slot58();
                }
            }
        }
        ++entry;
    }
    BSPointerHandleManager_HandleManagerLock.BSReadWriteLock_UnlockRead();
}
}   // namespace f4m_1401d4c00

// @f4 0x1401d4cf0
// <lambda_e741fc29d3e9a9e400852e57aefc4889>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d4d00 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e741fc29_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d4d00

// @f4 0x1401d4e50
// <lambda_a06b38bfa99496107920c479b587b591>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d4e60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a06b38bf_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d4e60

// @f4 0x1401d4e70
// <lambda_a06b38bfa99496107920c479b587b591>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d4e80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a06b38bf(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d4e80
