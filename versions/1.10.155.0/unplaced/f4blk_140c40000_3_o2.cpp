#include "f4_common.h"
#include "BSTEventSink.h"
#include <type_traits>
#include "MemoryManager.h"
#include <string.h>


// 1.10.163: 0x140c432ac
namespace f4m_140c432ac {
struct PipboyStatsDataPrimaryBase_140c432ac {
    virtual ~PipboyStatsDataPrimaryBase_140c432ac();
    char pad[0x90];
};

struct PipboyStatsDataSecondaryBase_140c432ac {
    virtual ~PipboyStatsDataSecondaryBase_140c432ac();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432ac, public PipboyStatsDataSecondaryBase_140c432ac {
public:
    // src: RTTI 0x140c432ac
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432ac() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432ac<PipboyStatsData>();
}   // namespace f4m_140c432ac

// 1.10.163: 0x140c432b8
namespace f4m_140c432b8 {
// src: RTTI PipboyStatsData
class PipboyThrottleManager;
class PipboyObject;
namespace BGSInventoryListEvent { struct Event; }

// src: reasoned from the secondary base position. The preceding base
// subobjects are opaque to the deleting destructor.
class PipboyStatsPrimaryBases
{
public:
    virtual ~PipboyStatsPrimaryBases();

private:
    std::aligned_storage<0xA0 - sizeof(void*), 8>::type state;
};

class PipboyStatsData : public PipboyStatsPrimaryBases, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    PipboyStatsData(PipboyThrottleManager&, PipboyObject&);
    virtual ~PipboyStatsData();
};

PipboyStatsData::PipboyStatsData(PipboyThrottleManager&, PipboyObject&)
{
}
}   // namespace f4m_140c432b8

// 1.10.163: 0x140c432c4
namespace f4m_140c432c4 {
struct PipboyStatsDataPrimaryBase_140c432c4 {
    virtual ~PipboyStatsDataPrimaryBase_140c432c4();
    char pad[0xa0];
};

struct PipboyStatsDataSecondaryBase_140c432c4 {
    virtual ~PipboyStatsDataSecondaryBase_140c432c4();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432c4, public PipboyStatsDataSecondaryBase_140c432c4 {
public:
    // src: RTTI 0x140c432c4
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432c4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432c4<PipboyStatsData>();
}   // namespace f4m_140c432c4

// 1.10.163: 0x140c432d0
namespace f4m_140c432d0 {
struct PipboyStatsDataPrimaryBase_140c432d0 {
    virtual ~PipboyStatsDataPrimaryBase_140c432d0();
    char pad[0xa8];
};

struct PipboyStatsDataSecondaryBase_140c432d0 {
    virtual ~PipboyStatsDataSecondaryBase_140c432d0();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432d0, public PipboyStatsDataSecondaryBase_140c432d0 {
public:
    // src: RTTI 0x140c432d0
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432d0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432d0<PipboyStatsData>();
}   // namespace f4m_140c432d0

// 1.10.163: 0x140c432dc
namespace f4m_140c432dc {
struct PipboyStatsDataPrimaryBase_140c432dc {
    virtual ~PipboyStatsDataPrimaryBase_140c432dc();
    char pad[0xb0];
};

struct PipboyStatsDataSecondaryBase_140c432dc {
    virtual ~PipboyStatsDataSecondaryBase_140c432dc();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432dc, public PipboyStatsDataSecondaryBase_140c432dc {
public:
    // src: RTTI 0x140c432dc
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432dc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432dc<PipboyStatsData>();
}   // namespace f4m_140c432dc

// 1.10.163: 0x140c432e8
namespace f4m_140c432e8 {
struct PipboyStatsDataPrimaryBase_140c432e8 {
    virtual ~PipboyStatsDataPrimaryBase_140c432e8();
    char pad[0xb8];
};

struct PipboyStatsDataSecondaryBase_140c432e8 {
    virtual ~PipboyStatsDataSecondaryBase_140c432e8();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase_140c432e8, public PipboyStatsDataSecondaryBase_140c432e8 {
public:
    // src: RTTI 0x140c432e8
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable_140c432e8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c432e8<PipboyStatsData>();
}   // namespace f4m_140c432e8
