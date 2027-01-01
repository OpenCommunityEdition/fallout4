#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>

// @f4 0x140247ef0
// Workshop::MainStatusHandler::ProcessEvent   workshop.cpp:11555
namespace f4m_140247f00 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void Workshop_InitItemRecipeMaps();
extern "C" void* DAT_1458e0a28;
extern "C" void* DAT_1458e0a30;

extern "C" int Workshop_MainStatusHandler_ProcessEvent(void* self, uint32_t* mode)
{
    if (*mode == 2) {
        void* a = BSTSingletonImplicit_QInstance();
        DAT_1458e0a28 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x358);
        void* b = BSTSingletonImplicit_QInstance();
        DAT_1458e0a30 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x368);
        Workshop_InitItemRecipeMaps();
    }
    return 0;
}
}   // namespace f4m_140247f00

// @f4 0x140247f50
// Workshop::WorkshopReferenceEventSink::ProcessEvent   workshop.cpp:12017
namespace f4m_140247f60 {
// src: PC_PDB_2019 0x140247f60
// Workshop::WorkshopReferenceEventSink::ProcessEvent: when shared workshop container refills are enabled and the
// event reports the workshop keyword, the workshop reference is looked up and queued for the container refill.

enum BSEventNotifyControl
{
    kContinue = 0
};

class BGSKeyword;

namespace LocationLinked
{
    struct Event
    {
        void* pLocationA;              // 0x00
        void* pLocationB;              // 0x08
        const BGSKeyword* pKeyword;    // 0x10
        bool Linked;                   // 0x18
    };
}

template <class T>
class BSTEventSource;

// The reference-count block a handle-referenced object carries at +0x20.
struct BSHandleRefObject
{
    void** vtable;
    std::atomic<long> refCount;

    // Drops one reference; every 0x400th release deletes the object.
    void DecRefCount()
    {
        long count = refCount.fetch_sub(1) - 1;
        if ((count & 0x3ff) == 0)
        {
            void** vt = vtable;
            ((void (*)(BSHandleRefObject*))vt[1])(this);
        }
    }
};

struct TESForm
{
    void** vtable;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
};

struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;   // 0x20
};

class TaskQueueInterface;

namespace Workshop
{
    class WorkshopReferenceEventSink
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(LocationLinked::Event const& arEvt,
            BSTEventSource<LocationLinked::Event>* apSource);
    };
}

extern bool Workshop_bEnabled;         // shared workshop container refills are enabled
extern BGSKeyword* DAT_1458e01e0;  // the workshop keyword
extern void* Workshop_hCurrentWorkshop;        // handle of the workshop reference
extern void* TaskQueueInterface_pInstance;        // the task queue

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(void* apHandle, void** appOut);
extern "C" void TaskQueueInterface_QueueRefillSharedWorkshopContainer(TaskQueueInterface* apQueue);

BSEventNotifyControl Workshop::WorkshopReferenceEventSink::ProcessEvent(LocationLinked::Event const& arEvt,
    BSTEventSource<LocationLinked::Event>*)
{
    if (Workshop_bEnabled && arEvt.pKeyword == DAT_1458e01e0)
    {
        TESObjectREFR* spworkshop = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hCurrentWorkshop, (void**)&spworkshop);
        TESObjectREFR* ref = spworkshop;
        if (ref)
        {
            TaskQueueInterface_QueueRefillSharedWorkshopContainer((TaskQueueInterface*)TaskQueueInterface_pInstance);
            ref->handleRef.DecRefCount();
        }
    }
    return kContinue;
}
}   // namespace f4m_140247f60
