#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140239030
// BSTEventSource<Workshop::ItemRepairedEvent>::~BSTEventSource<Workshop::ItemRepairedEvent>
namespace f4m_140239040 {
struct Workshop_ItemRepairedEventSink;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemRepairedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemRepairedEvent>
struct Workshop_ItemRepairedEventSource {
    BSSpinLock lock;
    Workshop_ItemRepairedEventSinkPtrArray sinks;
    Workshop_ItemRepairedEventSinkPtrArray pendingRegisters;
    Workshop_ItemRepairedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemRepairedEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140239040

// @f4 0x1402390d0
// BSTEventSource<Workshop::ItemScrappedEvent>::~BSTEventSource<Workshop::ItemScrappedEvent>
namespace f4m_1402390e0 {
struct Workshop_ItemScrappedEventSink;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemScrappedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemScrappedEvent>
struct Workshop_ItemScrappedEventSource {
    BSSpinLock lock;
    Workshop_ItemScrappedEventSinkPtrArray sinks;
    Workshop_ItemScrappedEventSinkPtrArray pendingRegisters;
    Workshop_ItemScrappedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemScrappedEventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1402390e0

// @f4 0x140239210
// BSTEventSource<Workshop::PlacementStatusEvent>::~BSTEventSource<Workshop::PlacementStatusEvent>
namespace f4m_140239220 {
struct Workshop_PlacementStatusEventSink;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct Workshop_PlacementStatusEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PlacementStatusEvent>
struct Workshop_PlacementStatusEventSource {
    BSSpinLock lock;
    Workshop_PlacementStatusEventSinkPtrArray sinks;
    Workshop_PlacementStatusEventSinkPtrArray pendingRegisters;
    Workshop_PlacementStatusEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_4();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PlacementStatusEventSource::BSTEventSource_dtor_4()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140239220

// @f4 0x1402392b0
// BSTEventSource<Workshop::PowerOffEvent>::~BSTEventSource<Workshop::PowerOffEvent>
namespace f4m_1402392c0 {
struct Workshop_PowerOffEventSink;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct Workshop_PowerOffEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PowerOffEvent>
struct Workshop_PowerOffEventSource {
    BSSpinLock lock;
    Workshop_PowerOffEventSinkPtrArray sinks;
    Workshop_PowerOffEventSinkPtrArray pendingRegisters;
    Workshop_PowerOffEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_5();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PowerOffEventSource::BSTEventSource_dtor_5()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1402392c0

// @f4 0x140239350
// BSTEventSource<Workshop::PowerOnEvent>::~BSTEventSource<Workshop::PowerOnEvent>
namespace f4m_140239360 {
struct Workshop_PowerOnEventSink;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct Workshop_PowerOnEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PowerOnEvent>
struct Workshop_PowerOnEventSource {
    BSSpinLock lock;
    Workshop_PowerOnEventSinkPtrArray sinks;
    Workshop_PowerOnEventSinkPtrArray pendingRegisters;
    Workshop_PowerOnEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_6();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PowerOnEventSource::BSTEventSource_dtor_6()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140239360

// @f4 0x1402393f0
// BSTEventSource<Workshop::WorkshopModeEvent>::~BSTEventSource<Workshop::WorkshopModeEvent>
namespace f4m_140239400 {
struct Workshop_WorkshopModeEventSink;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct Workshop_WorkshopModeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::WorkshopModeEvent>
struct Workshop_WorkshopModeEventSource {
    BSSpinLock lock;
    Workshop_WorkshopModeEventSinkPtrArray sinks;
    Workshop_WorkshopModeEventSinkPtrArray pendingRegisters;
    Workshop_WorkshopModeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_7();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_WorkshopModeEventSource::BSTEventSource_dtor_7()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140239400
