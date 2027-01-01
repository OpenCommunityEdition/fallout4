#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141a9dd00
// hkTrackerSnapshotUtil::createSnapshot   hktrackersnapshotutil.cpp:22
namespace f4m_141a9dd10 {
extern uint64_t makeSnapshot_f(uint64_t);
extern void hkTrackerSnapshot_ctor(uint64_t);
extern void hkTrackerSnapshot_dtor(uint64_t);

uint64_t hkTrackerSnapshotUtil_createSnapshot(void)
{
  uint64_t value1;
  uint8_t buffer98 [144];

  hkTrackerSnapshot_ctor((uint64_t)(buffer98));
  value1 = makeSnapshot_f((uint64_t)(buffer98));
  hkTrackerSnapshot_dtor((uint64_t)(buffer98));
  return value1;
}
}   // namespace f4m_141a9dd10

// @f4 0x141a9dd40
// hkTrackerSnapshotUtil::createSnapshot   hktrackersnapshotutil.cpp:28
namespace f4m_141a9dd50 {
extern uint64_t makeSnapshot_f(uint64_t);
extern void hkTrackerSnapshot_ctor_2(uint64_t, uint64_t);
extern void hkTrackerSnapshot_dtor(uint64_t);

uint64_t hkTrackerSnapshotUtil_createSnapshot_2(uint64_t argument1)
{
  uint64_t value1;
  uint8_t buffer98 [144];

  hkTrackerSnapshot_ctor_2((uint64_t)(buffer98), (uint64_t)(argument1));
  value1 = makeSnapshot_f((uint64_t)(buffer98));
  hkTrackerSnapshot_dtor((uint64_t)(buffer98));
  return value1;
}
}   // namespace f4m_141a9dd50

// @f4 0x141a9dd80
// hkTrackerSnapshotUtil::createSnapshot   hktrackersnapshotutil.cpp:34
namespace f4m_141a9dd90 {
class hkTrackerSnapshot;
class hkTrackerScanSnapshot;
class hkTrackerLayoutCalculator;

class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
    hkTrackerTypeTreeCache() throw();
};

class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache) throw();
};

class hkTrackerScanCalculator
{
public:
    hkTrackerScanSnapshot* createSnapshot(const hkTrackerSnapshot* snapshot, hkTrackerLayoutCalculator* layoutCalc);
};

class hkTrackerSnapshotUtil
{
public:
    static hkTrackerScanSnapshot* createSnapshot(const hkTrackerSnapshot& snapshot, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141a9dd90
hkTrackerScanSnapshot* hkTrackerSnapshotUtil::createSnapshot(const hkTrackerSnapshot& snapshot, hkTrackerLayoutCalculator* layoutCalc)
{
    hkTrackerScanCalculator scanCalc;
    if (layoutCalc == nullptr) {
        void* cacheMem = hkMemoryRouter::getInstance().heap().blockAlloc(0x170);
        hkTrackerTypeTreeCache* typeCache = cacheMem ? new (cacheMem) hkTrackerTypeTreeCache() : nullptr;

        void* calcMem = hkMemoryRouter::getInstance().heap().blockAlloc(0x60);
        hkTrackerLayoutCalculator* calc = calcMem ? new (calcMem) hkTrackerLayoutCalculator(typeCache) : nullptr;
        typeCache->removeReference();

        hkTrackerScanSnapshot* result = scanCalc.createSnapshot(&snapshot, calc);
        calc->removeReference();
        return result;
    }

    return scanCalc.createSnapshot(&snapshot, layoutCalc);
}
}   // namespace f4m_141a9dd90

// @f4 0x141a9deb0
// makeSnapshot   hktrackersnapshotutil.cpp:13
namespace f4m_141a9dec0 {
extern "C" void hkTrackerSnapshot_init(void* snapshot, void** out, int a, int b);
extern "C" void hkTrackerSnapshotUtil_createSnapshot_3(void* snapshot, int zero);

// src: PC_PDB_2019 0x141a9dec0
void makeSnapshot_f(void* snapshot)
{
    {
        void* out;
        hkTrackerSnapshot_init(snapshot, &out, 0, 0);
    }
    return hkTrackerSnapshotUtil_createSnapshot_3(snapshot, 0);
}
}   // namespace f4m_141a9dec0

// @f4 0x141a9dee0
// hkTrackerLayoutCalculator::operator new   hktrackerlayoutcalculator.h:107
namespace f4m_141a9def0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerLayoutCalculator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a9def0

// @f4 0x141a9df10
// hkTrackerTypeTreeCache::operator new   hktrackertypetreecache.h:30
namespace f4m_141a9df20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerTypeTreeCache_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a9df20
