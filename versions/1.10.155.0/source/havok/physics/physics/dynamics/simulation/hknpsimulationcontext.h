#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"

class hkBlockStreamAllocator;
class hkCommand;
class hkPrimaryCommandDispatcher;
class hkThreadLocalBlockStreamAllocator;
class hknpEventDispatcher;
class hknpWorld;
struct hkTaskGraph;
struct hknpStepInput;

class hknpSimulationContext {
public:
    static int getCurrentThreadNumber();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init(hknpWorld *, const hknpStepInput &, hkBlockStreamAllocator *);
    void clear();
    int getNumCpuThreads() const;
    int getNumSpuThreads() const;
    int getNumThreads() const;
    hknpSimulationThreadContext * getThreadContext(int);
    hknpSimulationThreadContext * getThreadContext();
    void dispatchCommands(hkPrimaryCommandDispatcher *);
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher *, hknpEventDispatcher *);
    hkTaskGraph * m_taskGraph;  // 0x0
private:
    int m_numCpuThreads;  // 0x8
    int m_numSpuThreads;  // 0xc
    hknpSimulationThreadContext m_threadContexts[12];  // 0x10
    hknpCommandGrid m_commandGrid;  // 0x2e90
    hkBlockStream<hkCommand> m_deferredCommandStream;  // 0x2ea0
    hkThreadLocalBlockStreamAllocator * m_deferredCommandStreamAllocator;  // 0x2fa0
};
