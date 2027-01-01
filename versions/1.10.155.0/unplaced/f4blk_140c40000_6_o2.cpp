#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>


// 1.10.163: 0x140c46998
namespace f4m_140c46998 {
struct PipboyStatusDataPrimaryBase_140c46998 {
    virtual ~PipboyStatusDataPrimaryBase_140c46998();
    char pad[0x90];
};

struct PipboyStatusDataSecondaryBase_140c46998 {
    virtual ~PipboyStatusDataSecondaryBase_140c46998();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c46998, public PipboyStatusDataSecondaryBase_140c46998 {
public:
    // src: RTTI 0x140c46998
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c46998() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c46998<PipboyStatusData>();
}   // namespace f4m_140c46998

// 1.10.163: 0x140c469a4
namespace f4m_140c469a4 {
struct PipboyStatusDataPrimaryBase_140c469a4 {
    virtual ~PipboyStatusDataPrimaryBase_140c469a4();
    char pad[0x98];
};

struct PipboyStatusDataSecondaryBase_140c469a4 {
    virtual ~PipboyStatusDataSecondaryBase_140c469a4();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469a4, public PipboyStatusDataSecondaryBase_140c469a4 {
public:
    // src: RTTI 0x140c469a4
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469a4<PipboyStatusData>();
}   // namespace f4m_140c469a4

// 1.10.163: 0x140c469b0
namespace f4m_140c469b0 {
struct PipboyStatusDataPrimaryBase_140c469b0 {
    virtual ~PipboyStatusDataPrimaryBase_140c469b0();
    char pad[0xa0];
};

struct PipboyStatusDataSecondaryBase_140c469b0 {
    virtual ~PipboyStatusDataSecondaryBase_140c469b0();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469b0, public PipboyStatusDataSecondaryBase_140c469b0 {
public:
    // src: RTTI 0x140c469b0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469b0<PipboyStatusData>();
}   // namespace f4m_140c469b0

// 1.10.163: 0x140c469bc
namespace f4m_140c469bc {
struct PipboyStatusDataPrimaryBase_140c469bc {
    virtual ~PipboyStatusDataPrimaryBase_140c469bc();
    char pad[0xa8];
};

struct PipboyStatusDataSecondaryBase_140c469bc {
    virtual ~PipboyStatusDataSecondaryBase_140c469bc();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469bc, public PipboyStatusDataSecondaryBase_140c469bc {
public:
    // src: RTTI 0x140c469bc
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469bc<PipboyStatusData>();
}   // namespace f4m_140c469bc

// 1.10.163: 0x140c469c8
namespace f4m_140c469c8 {
// src: RTTI and constructor signature for PipboyDataGroup
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;
namespace LoadingStatusChanged { struct Event; }

// src: reasoned partial layout of the primary group and preceding event sinks.
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    struct CriticalSection
    {
        void* debugInfo;
        long lockCount;
        long recursionCount;
        void* owningThread;
        void* lockSemaphore;
        uintptr_t spinCount;
    };

    CriticalSection lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> changes;
    const void* playerLifeStateChangedVtable;
    const void* playerInDialogueChangedVtable;
    const void* menuOpenCloseVtable;
    const void* inventoryListVtable;
};

// src: RTTI PipboyStatusData. Only the sink whose destructor is being
// adjusted needs a virtual destructor in this view of the base classes.
class PipboyStatusData : public PipboyDataGroup, public BSTEventSink<LoadingStatusChanged::Event>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace f4m_140c469c8

// 1.10.163: 0x140c469d4
namespace f4m_140c469d4 {
// src: RTTI PipboyStatusData, secondary event sink
namespace VATSEvents {
    struct ModeChange;
}

// src: reasoned from the position of the secondary base.
// Only the extent of the preceding subobjects is known here.
class PipboyStatusPrimary
{
public:
    virtual ~PipboyStatusPrimary();

private:
    std::aligned_storage<0xC0 - sizeof(void*), 8>::type state;
};

class PipboyStatusData :
    public PipboyStatusPrimary,
    public BSTEventSink<VATSEvents::ModeChange>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData, deleting destructor for the event sink
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace f4m_140c469d4

// 1.10.163: 0x140c469e0
namespace f4m_140c469e0 {
struct PipboyStatusDataPrimaryBase_140c469e0 {
    virtual ~PipboyStatusDataPrimaryBase_140c469e0();
    char pad[0xc0];
};

struct PipboyStatusDataSecondaryBase_140c469e0 {
    virtual ~PipboyStatusDataSecondaryBase_140c469e0();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469e0, public PipboyStatusDataSecondaryBase_140c469e0 {
public:
    // src: RTTI 0x140c469e0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469e0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469e0<PipboyStatusData>();
}   // namespace f4m_140c469e0
