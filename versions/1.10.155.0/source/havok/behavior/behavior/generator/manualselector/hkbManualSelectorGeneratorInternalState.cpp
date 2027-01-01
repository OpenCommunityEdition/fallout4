#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141fd2700
// hkbManualSelectorGenerator::createInternalState   hkbmanualselectorgeneratorinternalstate.cpp:16
namespace f4m_141fd2710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return threadMemory->m_allocator->allocate(numBytes);
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

struct hkManualSelectorGenerator_InternalState;

struct hkInternalStates
{
    hkManualSelectorGenerator_InternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkInternalStates()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject
{
public:
    hkbManualSelectorGeneratorInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
    hkInternalStates m_internalStates;
};

class hkbManualSelectorGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fd2710
hkReferencedObject* hkbManualSelectorGenerator::createInternalState()
{
    hkbManualSelectorGeneratorInternalState* state = new hkbManualSelectorGeneratorInternalState();
    return state;
}
}   // namespace f4m_141fd2710

// @f4 0x141fd2760
// hkbManualSelectorGenerator::getInternalState   hkbmanualselectorgeneratorinternalstate.cpp:21
namespace f4m_141fd2770 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void getInternalState(hkbManualSelectorGeneratorInternalState &state) const;
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2770
void hkbManualSelectorGenerator::getInternalState(hkbManualSelectorGeneratorInternalState &state) const {
  state.m_currentGeneratorIndex = m_currentGeneratorIndex;
  state.m_generatorIndexAtActivate = m_generatorIndexAtActivate;
  state.m_activeTransitions = m_activeTransitions;
}
}   // namespace f4m_141fd2770

// @f4 0x141fd28f0
// hkbManualSelectorGenerator::setInternalState   hkbmanualselectorgeneratorinternalstate.cpp:30
namespace f4m_141fd2900 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void setInternalState(const hkbManualSelectorGeneratorInternalState &state);
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2900
void hkbManualSelectorGenerator::setInternalState(
    const hkbManualSelectorGeneratorInternalState &state) {
  m_currentGeneratorIndex = state.m_currentGeneratorIndex;
  m_generatorIndexAtActivate = state.m_generatorIndexAtActivate;
  m_activeTransitions = state.m_activeTransitions;
}
}   // namespace f4m_141fd2900

// @f4 0x141fd2aa0
// hkbManualSelectorGeneratorInternalState::operator new   hkbmanualselectorgeneratorinternalstate.h:24
namespace f4m_141fd2ab0 {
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

void hkbManualSelectorGeneratorInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd2ab0
