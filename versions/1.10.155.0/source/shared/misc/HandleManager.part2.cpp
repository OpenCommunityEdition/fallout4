#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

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
