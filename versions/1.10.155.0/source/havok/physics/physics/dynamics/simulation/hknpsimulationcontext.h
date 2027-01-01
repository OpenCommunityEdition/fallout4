#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSimulationContext);
    void init(hknpWorld *, const hknpStepInput &, hkBlockStreamAllocator *);
    void clear();
    int getNumCpuThreads() const { return m_numCpuThreads; }
    int getNumSpuThreads() const;
    int getNumThreads() const { return m_numSpuThreads + m_numCpuThreads; }
    hknpSimulationThreadContext *getThreadContext(int);
    hknpSimulationThreadContext *getThreadContext();
    void dispatchCommands(hkPrimaryCommandDispatcher *);
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher *, hknpEventDispatcher *);
    hkTaskGraph *m_taskGraph;
private:
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
    hknpCommandGrid m_commandGrid;
    hkBlockStream<hkCommand> m_deferredCommandStream;
    hkThreadLocalBlockStreamAllocator *m_deferredCommandStreamAllocator;
};
