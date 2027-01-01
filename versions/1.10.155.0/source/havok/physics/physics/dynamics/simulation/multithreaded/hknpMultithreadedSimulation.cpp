#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <emmintrin.h>
#include <cstddef>

// @f4 0x141778ee0
// hknpMultithreadedSimulation::hknpMultithreadedSimulation   hknpmultithreadedsimulation.cpp:29
namespace f4m_141778ef0 {
class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintStates
    {
        ConstraintStates() throw();
        char data[24];
    };
    struct ConstraintGroups
    {
        ConstraintGroups() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

template <class T>
struct hkBlockStream
{
    hkBlockStream() throw() : m_blocks(m_inplace), m_numBlocks(0), m_capacityAndFlags(0x80000018) {}
    char m_pad[0x20];
    void** m_blocks;                    // +0x20
    int m_numBlocks;                    // +0x28
    int m_capacityAndFlags;             // +0x2c
    char m_pad30[0x10];
    void* m_inplace[24];                // +0x40
};

class hknpSolverData;
class hknpPrepareNarrowPhaseTask;
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask;
class hknpPrepareConstraintsTask;
class hknpBuildConstraintJacobiansTask;
class hknpSolverTask;
struct hknpBodyIdPair;

template <class T>
struct hkRefPtr
{
    hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};

class hknpSimulation
{
public:
    virtual ~hknpSimulation();
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    hknpMultithreadedSimulation() throw();

    int m_nextStage;                                                        // 0x08
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;                     // 0x10
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;     // 0x110
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;       // 0x128
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;  // 0x138
    char pad148[8];
    hknpSolverData* m_solverData;                                           // 0x150
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;          // 0x158
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
    hkRefPtr<hknpSolverTask> m_solverTask;                                  // 0x190
};

// src: PC_PDB_2019 0x141778ef0
hknpMultithreadedSimulation::hknpMultithreadedSimulation() throw()
    : m_nextStage(0)
{
}
}   // namespace f4m_141778ef0

// @f4 0x141778fa0
// hknpMultithreadedSimulation::collide   hknpmultithreadedsimulation.cpp:680
namespace f4m_141778fb0 {
// src: PC_PDB_2019 0x141778fb0

class hknpSimulationThreadContext;
class hknpSolverData;

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
};

class hknpMultithreadedSimulation
{
public:
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut);

protected:
    hknpSolverData* collideStage1(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);
    hknpSolverData* collideStage2(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);
    hknpSolverData* collideStage3(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);

    int m_collideStage;
};

void hknpMultithreadedSimulation::collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut)
{
    hknpSimulationThreadContext* pThreadContext = simulationContext.getThreadContext();

    hknpSolverData* pSolverData = nullptr;

    switch (m_collideStage)
    {
    case 0:
        pSolverData = collideStage1(*pThreadContext, simulationContext);
        break;

    case 1:
        pSolverData = collideStage2(*pThreadContext, simulationContext);
        break;

    case 2:
        pSolverData = collideStage3(*pThreadContext, simulationContext);
        break;

    default:
        return;
    }

    if (pSolverData)
        solverDataOut = pSolverData;
}
}   // namespace f4m_141778fb0

// @f4 0x141779020
// hknpMultithreadedSimulation::solve   hknpmultithreadedsimulation.cpp:857
namespace f4m_141779030 {
class hknpSimulationThreadContext;
class hknpSolverData;

class hknpSimulationContext
{
public:
	hknpSimulationThreadContext* getThreadContext();
	struct Shared { uint64_t unk00; int m_numThreads; }* m_shared;  // 00
};

class hknpMultithreadedSimulation
{
public:
	virtual void solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData);
protected:
	void solveStage1(hknpSimulationThreadContext* tl, hknpSimulationContext& simulationContext, hknpSolverData* solverData);
	void solveStage2(hknpSimulationThreadContext* tl, hknpSimulationContext& simulationContext, hknpSolverData* solverData);
	int m_stage;  // 08
};

// src: PC_PDB_2019 0x141779030
void hknpMultithreadedSimulation::solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData)
{
	hknpSimulationThreadContext* tl = simulationContext.getThreadContext();
	switch (m_stage) {
	case 3:
		solveStage1(tl, simulationContext, solverData);
		if (simulationContext.m_shared->m_numThreads != 0)
			break;
	case 4:
		solveStage2(tl, simulationContext, solverData);
		break;
	}
}
}   // namespace f4m_141779030

// @f4 0x1417790a0
// hknpMultithreadedSimulation::checkConsistency   hknpmultithreadedsimulation.cpp:89
namespace f4m_1417790b0 {
void hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches(void*, int, int);

void hknpMultithreadedSimulation_checkConsistency(void* apArg1, void* apArg2, int apArg3)
{
    hknpMultithreadedSimulation_checkConsistencyOfCollisionCaches(apArg2, apArg3, 0);
}
}   // namespace f4m_1417790b0

// @f4 0x141779f60
// hknpMultithreadedSimulation::collideStage2   hknpmultithreadedsimulation.cpp:561
namespace f4m_141779f70 {
class hknpCollisionCacheManager;
class hknpSolverData;
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  struct Accessor {
    hknpThreadSafetyCheck &owner;
    Accessor(hknpThreadSafetyCheck &check) : owner(check) {
      owner.acquireReadAccess();
    }
    ~Accessor() { owner.releaseReadAccess(); }
  };
};
struct hknpWorld {
  char managers[288];
  struct ConstraintManager {
    char constraints[32];
    unsigned m_numAllocatedConstraints;
  } m_constraintManager;
  char collisionSetup[172];
  hknpCollisionCacheManager *m_collisionCacheManager;
  char dynamics[1176];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  unsigned getNumConstraints() const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    unsigned count = m_constraintManager.m_numAllocatedConstraints;

    return count;
  }
};
class hknpSimulationThreadContext {
public:
  hkPadSpu<hknpWorld *> m_world;
};
class hkTask : public hkReferencedObject {
public:
  virtual void process() = 0;
};
struct hkTaskGraph {
  struct TaskInfo {
    hkRefPtr<hkTask> m_task;
    int m_multiplicity;
  };
  hkArray<TaskInfo> m_tasks;
  __forceinline unsigned short addTask(hkTask *task, int multiplicity) {
    unsigned short id = (unsigned short)m_tasks.getSize();
    TaskInfo &info = m_tasks.expandOne();
    info.m_task = task;
    info.m_multiplicity = multiplicity;
    return id;
  }
};
class hknpSimulationContext {
public:
  hkTaskGraph *m_taskGraph;
  int m_numCpuThreads;
};
class hknpNarrowPhaseTask : public hkTask {
public:
  char taskState[274];
  hkBool m_waitForCacheDeactivation;
};
class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask {
public:
  char taskState[72];
  hkBool m_runningInParallelWithFirstRound;
};
class hknpMultithreadedSimulation {
  void *dispatch;
  int m_nextStage;
  char collisionStreams[324];
  hknpSolverData *m_solverData;
  hkRefPtr<hkTask> m_prepareNarrowPhaseTask, m_narrowPhaseTask;
  hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
  hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
  hkRefPtr<hkTask> m_prepareConstraintsTask, m_buildConstraintsTask,
      m_2ndRoundBuildConstraintsTask;

protected:
  hknpSolverData *collideStage2(const hknpSimulationThreadContext &,
                                hknpSimulationContext &);
  hknpSolverData *collideStage3(const hknpSimulationThreadContext &,
                                hknpSimulationContext &);
  void processNarrowPhaseResults(hknpSimulationContext &,
                                 hknpCollisionCacheManager &, hknpSolverData &);
};

// src: PC_PDB_2019 0x141779f70
hknpSolverData *hknpMultithreadedSimulation::collideStage2(
    const hknpSimulationThreadContext &threadContext,
    hknpSimulationContext &simulationContext) {
  if (!m_2ndRoundNarrowPhaseTask->m_waitForCacheDeactivation) {
    m_nextStage = 2;
    return collideStage3(threadContext, simulationContext);
  }
  processNarrowPhaseResults(simulationContext,
                            *threadContext.m_world->m_collisionCacheManager,
                            *m_solverData);
  m_prepare2ndRoundNarrowPhaseTask->m_runningInParallelWithFirstRound = false;
  m_prepare2ndRoundNarrowPhaseTask->process();
  int numThreads = simulationContext.m_numCpuThreads;
  simulationContext.m_taskGraph->addTask(m_2ndRoundNarrowPhaseTask.val(),
                                         numThreads);
  if (m_prepareConstraintsTask) {
    int count = hkMath::min2(numThreads,
                             int(threadContext.m_world->getNumConstraints()));
    if (count)
      simulationContext.m_taskGraph->addTask(
          m_2ndRoundBuildConstraintsTask.val(), count);
  }
  m_nextStage = 2;
  return m_solverData;
}
}   // namespace f4m_141779f70

// @f4 0x14177a1e0
// hknpMultithreadedSimulation::collideStage3   hknpmultithreadedsimulation.cpp:606
namespace f4m_14177a1f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    const char* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x270];
    void* m278; // +0x278
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x104];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m128; // +0x128
    int m130; // +0x130
    int m134; // +0x134
    void* m138; // +0x138
    int m140; // +0x140
    int m144; // +0x144
    uint8_t pad148[0x8];
    void* m150; // +0x150
};

struct Object5
{
    uint8_t pad0[0x1f0];
    Object6* m1f0; // +0x1f0
    uint8_t pad1f8[0x498];
    unsigned char m690; // +0x690
};

struct Object6
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x4ff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0x7];
    int ma08; // +0xa08
    uint8_t pada0c[0xf4];
    unsigned char mb00; // +0xb00
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};


extern int hkMonitorStream_m_instance;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void* hknpThreadSafetyCheck_releaseReadAccess(void*);
void* hkBlockStreamBase_Stream_reset(void*, void*);
void* hkBlockStreamBase_Stream_append(void*, void*, void*);
void* hknpMultithreadedSimulation_processNarrowPhaseResults(void*, void*, void*, void*);
void* hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults(void*, void*, void*, void*);
void* hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hknpMultithreadedSimulation_collideStage3(Object4* apArg1, Object3* apArg2, void* apArg3)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "LtPostCollide";
        value2->m10 = "StCopyCacheStreams";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m18;
    }
    Object5* value3 = apArg2->m0;
    Object6* value4 = apArg2->m0->m1f0;
    hknpMultithreadedSimulation_processNarrowPhaseResults(apArg1, apArg3, apArg2->m0->m1f0, apArg1->m150);
    hknpMultithreadedSimulation_process2ndRoundNarrowPhaseResults(apArg1, apArg3, value4, apArg1->m150);
    hknpThreadSafetyCheck_acquireReadAccess(&value3->m690);
    hknpThreadSafetyCheck_releaseReadAccess(&value3->m690);
    if (value4->ma08 != 0)
    {
        hkBlockStreamBase_Stream_append(&value4->m400, apArg2->m278, &value4->ma00);
        hkBlockStreamBase_Stream_append(&value4->m500, apArg2->m278, &value4->mb00);
        hkBlockStreamBase_Stream_reset(&value4->ma00, apArg2->m278);
        hkBlockStreamBase_Stream_reset(&value4->mb00, apArg2->m278);
    }
    hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate(&apArg1->m110);
    int value14 = apArg1->m134;
    apArg1->m130 = 0;
    if (value14 >= 0)
    {
        ((Object7*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m128, ((value14 & 0x3fffffff) + (value14 & 0x3fffffff) * 2) * 4);
    }
    apArg1->m128 = 0;
    apArg1->m134 = 0x80000000;
    int value16 = (&apArg1->m144)[0];
    apArg1->m140 = 0;
    if (value16 >= 0)
    {
        ((Object7*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m138, ((value16 & 0x3fffffff) + (value16 & 0x3fffffff) * 2) * 4);
    }
    apArg1->m138 = 0;
    apArg1->m144 = 0x80000000;
    apArg1->m8 = 3;
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value18 = result->m8;
        result->m8->m0 = "lt";
        value18->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value18->m10;
    }
    return apArg1->m150;
}
}   // namespace f4m_14177a1f0

// @f4 0x14177af30
// hknpMultithreadedSimulation::solveStage1   hknpmultithreadedsimulation.cpp:726
namespace f4m_14177af40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    Object3* m58; // +0x58
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x184];
    void* m190; // +0x190
};


extern int hkMemoryRouter_s_memoryRouter;
extern int hkMonitorStream_m_instance;
void* hknpSolverTask_ctor(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpMultithreadedSimulation_solveStage1(Object4* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtPreSolve";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object* result2 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0xc0);
    void* value7;
    if (result3 != 0)
    {
        void* result4 = hknpSolverTask_ctor(result3, apArg3, apArg4);
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    if (apArg1->m190 != 0 && (void*)apArg1->m190 != (void*)value7)
    {
        HkRemoveReference(apArg1->m190);
    }
    apArg1->m190 = value7;
    apArg1->m8 = 4;
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value8 = result->m8;
        result->m8->m0 = "Et";
        value8->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value8->m10;
    }
}
}   // namespace f4m_14177af40

// @f4 0x14177baa0
// hknpMultithreadedSimulation::checkConsistencyOfCollisionCaches   hknpmultithreadedsimulation.cpp:59
namespace f4m_14177bab0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_14177bab0;
struct Object2_14177bab0;

struct Object_14177bab0
{
    uint8_t pad0[0x1f0];
    Object2_14177bab0* m1f0; // +0x1f0
};

struct Object2_14177bab0
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x70f];
    unsigned char mc10; // +0xc10
    uint8_t padc11[0xf];
    unsigned char mc20; // +0xc20
};

void hknpSimulation_checkConsistencyOfCacheGrids(Object_14177bab0*, int, void*, void*, void*, __int64, unsigned char);
void hknpSimulation_checkConsistencyOfCacheStream(Object_14177bab0*, int, void*, void*, unsigned char);

class hknpMultithreadedSimulation
{
public:
    static void checkConsistencyOfCollisionCaches(Object_14177bab0* world, int checkFlags, unsigned char allowNewGridsToBeInvalid);
};

// src: PC_PDB_2019 0x14177bab0
void hknpMultithreadedSimulation::checkConsistencyOfCollisionCaches(Object_14177bab0* world, int checkFlags, unsigned char allowNewGridsToBeInvalid)
{
    hknpSimulation_checkConsistencyOfCacheGrids(world, checkFlags, world->m1f0, &world->m1f0->m100, &world->m1f0->mc10, 0, 0);
    hknpSimulation_checkConsistencyOfCacheStream(world, checkFlags, &world->m1f0->m400, &world->m1f0->m500, 0);
    if (allowNewGridsToBeInvalid != 0)
    {
        hknpSimulation_checkConsistencyOfCacheStream(world, checkFlags, &world->m1f0->m200, &world->m1f0->m300, 1);
        return;
    }
    hknpSimulation_checkConsistencyOfCacheGrids(world, checkFlags, &world->m1f0->m200, &world->m1f0->m300, &world->m1f0->mc20, 0, 1);
}
}   // namespace f4m_14177bab0

// @f4 0x14177bcb0
// hkArrayUtil::destruct<hknpNarrowPhaseTask::ThreadOutput>   hkarrayutil.inl:66
namespace f4m_14177bcc0 {
namespace hkTrait { template <int N> struct TraitBool {}; }

struct hknpNarrowPhaseTask
{
    struct ThreadOutput
    {
        ~ThreadOutput();
        char data[0x710];
    };
};

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x14177bcc0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; i--)
        t[i].~T();
}

template void hkArrayUtil::destruct<hknpNarrowPhaseTask::ThreadOutput>(hknpNarrowPhaseTask::ThreadOutput*, int, hkTrait::TraitBool<0>);
}   // namespace f4m_14177bcc0

// @f4 0x14177bcf0
// hkAllocateStack<hkBlockStreamBase::Range const *>   hkmemoryrouter.h:372
namespace f4m_14177bd00 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14177bd00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14177bd00 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_14177bd00* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_14177bd00* s = reinterpret_cast<StackAlloc_14177bd00*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_14177bd00

// @f4 0x14177bd40
// hkAllocateStack<hknpCsContactJacRange const *>   hkmemoryrouter.h:372
namespace f4m_14177bd50 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14177bd50)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14177bd50 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_14177bd50* self, int size);

void* hkAllocateStack_2(int n, const char*) {
    StackAlloc_14177bd50* s = reinterpret_cast<StackAlloc_14177bd50*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_14177bd50

// @f4 0x14177bd90
// hkDeallocateStack<hkBlockStreamBase::Range const *>   hkmemoryrouter.h:385
namespace f4m_14177bda0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14177bda0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14177bda0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_14177bda0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_14177bda0* s = reinterpret_cast<StackAlloc_14177bda0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_14177bda0

// @f4 0x14177be00
// hkDeallocateStack<hknpCsContactJacRange const *>   hkmemoryrouter.h:385
namespace f4m_14177be10 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14177be10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14177be10 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_14177be10* self, void* ptr, int size);

void hkDeallocateStack_2(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_14177be10* s = reinterpret_cast<StackAlloc_14177be10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_14177be10

// @f4 0x14177c090
// hkLocalArray<hknpCsContactJacRange const *>::hkLocalArray<hknpCsContactJacRange const *>   hklocalarray.h:35
namespace f4m_14177c0a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

template <class T>
class hkLocalArray;

class hknpCsContactJacRange;

class hkLifoAllocator
{

public:
    void* unk00;
    void* unk08;
    int m_slabSize;
    char* m_cur;
    char* m_end;

    void* fastBlockAlloc(int numBytes)
    {
        char* memory = m_cur;
        char* next = memory + numBytes;
        if (numBytes > m_slabSize || next > m_end)
            return allocateFromNewSlab(numBytes);
        m_cur = next;
        return memory;
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return static_cast<T*>(lifo->fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14177c0a0
template <>
hkLocalArray<const hknpCsContactJacRange*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const hknpCsContactJacRange*>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_14177c0a0

// @f4 0x14177c250
// hkTimeFunctionHelper::hkTimeFunctionHelper   hkmonitorstream.inl:295
namespace f4m_14177c260 {
extern uint32_t hkMonitorStream_m_instance;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkTimeFunctionHelper_ctor(uint64_t *argument1)
{
  uint64_t value1;

  value1 = (uint64_t)TlsGetValue((uint32_t)(hkMonitorStream_m_instance));
  *argument1 = value1;
  return argument1;
}
}   // namespace f4m_14177c260

// @f4 0x14177c330
// hkArray<hkBlockStreamBase::Range const *,hkContainerHeapAllocator>::~hkArray<hkBlockStreamBase::Range const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c340 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c340)

struct hkMemoryAllocator_14177c340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c340 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c340*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c340<Elem_14177c340>;
}   // namespace f4m_14177c340

// @f4 0x14177c390
// hkArray<hknpCsContactJacRange const *,hkContainerHeapAllocator>::~hkArray<hknpCsContactJacRange const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c3a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c3a0)

struct hkMemoryAllocator_14177c3a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c3a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c3a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c3a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c3a0<Elem_14177c3a0>;
}   // namespace f4m_14177c3a0

// @f4 0x14177c3f0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>::~hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c400 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177c400)

struct hkMemoryAllocator_14177c400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c400 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177c400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177c400() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c400*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c400<Elem_14177c400>;
}   // namespace f4m_14177c400

// @f4 0x14177c450
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>::~hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c460 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c460)

struct hkMemoryAllocator_14177c460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c460 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c460<Elem_14177c460>;
}   // namespace f4m_14177c460

// @f4 0x14177c4b0
// hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask,hkContainerHeapAllocator>::~hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c4c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c4c0)

struct hkMemoryAllocator_14177c4c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c4c0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14177c4c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c4c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c4c0<Elem_14177c4c0>;
}   // namespace f4m_14177c4c0

// @f4 0x14177c510
// hkArray<hknpNarrowPhaseTask::NewPairSubTask,hkContainerHeapAllocator>::~hkArray<hknpNarrowPhaseTask::NewPairSubTask,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c520 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c520)

struct hkMemoryAllocator_14177c520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c520 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14177c520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c520*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c520<Elem_14177c520>;
}   // namespace f4m_14177c520

// @f4 0x14177c570
// hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>::~hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c580 {
// src: PC_PDB_2019 0x14177c580
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
	};
}

template <typename T, typename A>
class hkArrayOut_14177c580
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_14177c580();
};

// src: PC_PDB_2019 0x14177c580
template <typename T, typename A>
hkArrayOut_14177c580<T, A>::~hkArrayOut_14177c580()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_14177c580<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArrayOut_14177c580();
}   // namespace f4m_14177c580

// @f4 0x14177c670
// hkBlockStream<unsigned char>::~hkBlockStream<unsigned char>   hkblockstream.inl:33
namespace f4m_14177c680 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkBlockStream_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace f4m_14177c680

// @f4 0x14177c860
// hkRefPtr<hknpBuildConstraintJacobiansTask>::~hkRefPtr<hknpBuildConstraintJacobiansTask>   hkrefptr.inl:61
namespace f4m_14177c870 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14177c870 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c870();
};

hkRefPtr_14177c870::~hkRefPtr_14177c870() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14177c870

// @f4 0x14177c8c0
// hkRefPtr<hknpNarrowPhaseTask>::~hkRefPtr<hknpNarrowPhaseTask>   hkrefptr.inl:61
namespace f4m_14177c8d0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14177c8d0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c8d0();
};

hkRefPtr_14177c8d0::~hkRefPtr_14177c8d0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14177c8d0

// @f4 0x14177c920
// hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::~hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>   hkrefptr.inl:61
namespace f4m_14177c930 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14177c930 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c930();
};

hkRefPtr_14177c930::~hkRefPtr_14177c930() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14177c930

// @f4 0x14177c980
// hkRefPtr<hknpPrepareConstraintsTask>::~hkRefPtr<hknpPrepareConstraintsTask>   hkrefptr.inl:61
namespace f4m_14177c990 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14177c990 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c990();
};

hkRefPtr_14177c990::~hkRefPtr_14177c990() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14177c990

// @f4 0x14177c9e0
// hkRefPtr<hknpPrepareNarrowPhaseTask>::~hkRefPtr<hknpPrepareNarrowPhaseTask>   hkrefptr.inl:61
namespace f4m_14177c9f0 {
class hknpPrepareNarrowPhaseTask {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    // Called when the last reference is dropped.
    virtual void OnLastRelease() {}

    union {
        long refCountAndFlags;
        struct {
            uint16_t refCount;
            uint16_t flags;
        };
    };
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x14177c9f0
template <typename T>
hkRefPtr<T>::~hkRefPtr()
{
    T* obj = m_pntr;
    if (obj && obj->flags != 0) {
        long expected;
        long desired;
        do {
            expected = obj->refCountAndFlags;
            desired = static_cast<long>(
                (static_cast<uint32_t>(expected) & 0xffff0000u) |
                (static_cast<uint32_t>(expected - 1) & 0xffffu));
        } while (_InterlockedCompareExchange(&obj->refCountAndFlags, desired, expected) != expected);
        if ((desired & 0xffff) == 0) {
            obj->OnLastRelease();
        }
    }
    m_pntr = nullptr;
}

template class hkRefPtr<hknpPrepareNarrowPhaseTask>;
}   // namespace f4m_14177c9f0

// @f4 0x14177ca40
// hkRefPtr<hknpSolverTask>::~hkRefPtr<hknpSolverTask>   hkrefptr.inl:61
namespace f4m_14177ca50 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hknpSolverTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177ca50
template <>
hkRefPtr<hknpSolverTask>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace f4m_14177ca50

// @f4 0x14177caa0
// hknpConstraintAtomSolverSetup::ConstraintGroups::~ConstraintGroups
namespace f4m_14177cab0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177cab0)

struct hkMemoryAllocator_14177cab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177cab0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177cab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177cab0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177cab0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177cab0<Elem_14177cab0>;
}   // namespace f4m_14177cab0

// @f4 0x14177cb00
// hknpConstraintAtomSolverSetup::ConstraintStates::~ConstraintStates
namespace f4m_14177cb10 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177cb10)

struct hkMemoryAllocator_14177cb10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177cb10 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177cb10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177cb10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177cb10<Elem_14177cb10>;
}   // namespace f4m_14177cb10

// @f4 0x14177d250
// hknpBuildConstraintJacobiansTask::operator new   hknpconstraintsetuptask.h:66
namespace f4m_14177d260 {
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

void hknpBuildConstraintJacobiansTask_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14177d260

// @f4 0x14177d280
// hknpNarrowPhaseTask::operator new   hknpnarrowphasetask.h:157
namespace f4m_14177d290 {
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

void hknpNarrowPhaseTask_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14177d290

// @f4 0x14177d2b0
// hknpPrepare2ndRoundNarrowPhaseTask::operator new   hknpprepare2ndroundnarrowphasetask.h:26
namespace f4m_14177d2c0 {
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

void hknpPrepare2ndRoundNarrowPhaseTask_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14177d2c0

// @f4 0x14177d2e0
// hknpPrepareConstraintsTask::operator new   hknpconstraintsetuptask.h:29
namespace f4m_14177d2f0 {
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

void hknpPrepareConstraintsTask_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14177d2f0

// @f4 0x14177d310
// hknpPrepareNarrowPhaseTask::operator new   hknppreparenarrowphasetask.h:20
namespace f4m_14177d320 {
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

void hknpPrepareNarrowPhaseTask_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14177d320

// @f4 0x14177d340
// hknpSolverTask::operator new   hknpsolvertask.h:44
namespace f4m_14177d350 {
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

void hknpSolverTask_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14177d350

// @f4 0x14177d370
// hknpNarrowPhaseTask::ThreadOutput::operator delete   hknpnarrowphasetask.h:116
namespace f4m_14177d380 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext_14177d380
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Object_14177d380
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpNarrowPhaseTask_ThreadOutput_op_delete(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_14177d380* context = (ThreadContext_14177d380*)tls;
        Object_14177d380* allocator = (Object_14177d380*)context->unk58;
        void* vtable = *(void**)allocator;
        ((void (*)(Object_14177d380*, void*, uint32_t))*(void**)((char*)vtable + 0x10))(allocator, object, 0x710);
    }
}
}   // namespace f4m_14177d380

// @f4 0x14177d3b0
// hknpMultithreadedSimulation::operator delete   hknpmultithreadedsimulation.h:32
namespace f4m_14177d3c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpMultithreadedSimulation_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x1a0));
  }
  return;
}
}   // namespace f4m_14177d3c0

// @f4 0x14177d3f0
// hknpNarrowPhaseTask::operator delete   hknpnarrowphasetask.h:157
namespace f4m_14177d400 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpNarrowPhaseTask_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14177d400

// @f4 0x14177d460
// hkRefPtr<hknpNarrowPhaseTask>::operator=   hkrefptr.inl:109
namespace f4m_14177d470 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14177d470 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d470
template <>
void hkRefPtr<Obj_14177d470>::operator=(Obj_14177d470* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177d470

// @f4 0x14177d4f0
// hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::operator=   hkrefptr.inl:109
namespace f4m_14177d500 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14177d500 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d500
template <>
void hkRefPtr<Obj_14177d500>::operator=(Obj_14177d500* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177d500

// @f4 0x14177d580
// hkRefPtr<hknpSolverTask>::operator=   hkrefptr.inl:109
namespace f4m_14177d590 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14177d590 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d590
template <>
void hkRefPtr<Obj_14177d590>::operator=(Obj_14177d590* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177d590

// @f4 0x14177d6c0
// hknpNarrowPhaseTask::ThreadOutput::`scalar deleting destructor'
namespace f4m_14177d6d0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_14177d6d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct Object_14177d6d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(uint64_t* pointer, uint32_t size);
};

void hknpNarrowPhaseTask_ThreadOutput_dtor();

void* hknpNarrowPhaseTask_ThreadOutput_scalar_deleting_destructor(uint64_t* pointer, uint32_t flags)
{
    hknpNarrowPhaseTask_ThreadOutput_dtor();
    if ((flags & 1) != 0 && pointer != 0)
    {
        ThreadData_14177d6d0* threadData = (ThreadData_14177d6d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object_14177d6d0* allocator = (Object_14177d6d0*)threadData->unk58;
        allocator->unk10(pointer, 0x710);
    }
    return pointer;
}
}   // namespace f4m_14177d6d0

// @f4 0x14177d710
// hknpMultithreadedSimulation::`scalar deleting destructor'
namespace f4m_14177d720 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpMultithreadedSimulation_dtor(void* object);

struct TaskQueue_14177d720
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData_14177d720
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    TaskQueue_14177d720* taskQueue;  
};

void* hknpMultithreadedSimulation_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hknpMultithreadedSimulation_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        ThreadData_14177d720* threadData = (ThreadData_14177d720*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadData->taskQueue->unk10(object, 0x1a0);
    }

    return object;
}
}   // namespace f4m_14177d720

// @f4 0x14177d760
// hknpNarrowPhaseTask::`scalar deleting destructor'
namespace f4m_14177d770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkTask : public hkReferencedObject {
};
class hknpNarrowPhaseTask : public hkTask {
public:
    virtual ~hknpNarrowPhaseTask();
    void* hknpNarrowPhaseTask_scalar_deleting_destructor(unsigned int flags);
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
};

// src: PC_PDB_2019 0x14177d770 (hknpNarrowPhaseTask::`vector deleting destructor')
void* hknpNarrowPhaseTask::hknpNarrowPhaseTask_scalar_deleting_destructor(unsigned int flags) {
    this->hknpNarrowPhaseTask::~hknpNarrowPhaseTask();
    if (flags & 1)
        hknpNarrowPhaseTask::operator delete(this, sizeof(hknpNarrowPhaseTask));
    return this;
}
}   // namespace f4m_14177d770

// @f4 0x14177d7c0
// hkArrayBase<hkBlockStreamBase::Range const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d7d0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14177d7d0

// @f4 0x14177d820
// hkArrayBase<hknpCsContactJacRange const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d830 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14177d830

// @f4 0x14177d880
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d890 {
// src: PC_PDB_2019 0x14177d890

struct hkMemoryAllocator_14177d890 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14177d890 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14177d890(hkArrayBase_14177d890* self, hkMemoryAllocator_14177d890* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14177d890

// @f4 0x14177d8d0
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d8e0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_3(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14177d8e0

// @f4 0x14177d930
// hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d940 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14177d940)

struct hkMemoryAllocator_14177d940 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14177d940 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_14177d940 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14177d940& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14177d940<Elem_14177d940>;
}   // namespace f4m_14177d940

// @f4 0x14177d990
// hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d9a0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14177d9a0)

struct hkMemoryAllocator_14177d9a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14177d9a0 {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase_14177d9a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14177d9a0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14177d9a0<Elem_14177d9a0>;
}   // namespace f4m_14177d9a0

// @f4 0x14177d9f0
// hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177da00 {
// src: PC_PDB_2019 0x14177da00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
	};
}

template <typename T>
class hkArrayBase_14177da00
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14177da00
template <typename T>
void hkArrayBase_14177da00<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14177da00<hknpNarrowPhaseTask::ThreadOutput>;
}   // namespace f4m_14177da00

// @f4 0x14177da80
// hkArrayBase<hkTaskGraph::Dependency>::_expandOne   hkarray.inl:361
namespace f4m_14177da90 {
struct IntArray_14177dfd0;

struct IntArray_14177da90
{
    int32_t* data;      
    int32_t size;       
    uint32_t flags;     
};
void hkArrayUtil_reserveMore(void*,IntArray_14177dfd0*,uint32_t);

int32_t* hkArrayBase_expandOne(IntArray_14177da90* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_14177dfd0*)array, 4);

    return array->data + array->size++;
}
}   // namespace f4m_14177da90

// @f4 0x14177dad0
// hknpPrepare2ndRoundNarrowPhaseTask::addCommands   hknpprepare2ndroundnarrowphasetask.h:40
namespace f4m_14177dae0 {
class hkCommand;
class hknpCommandGrid;
class hknpPrepare2ndRoundNarrowPhaseTask;

struct __declspec(align(16)) LinkedRange
{
    __m128 m_q[2];
};

class hkBlockStreamBase
{
public:
    class Writer
    {
    public:
        char pad0[8];
        char* m_buffer;
        int m_offset;
        int m_numBlocks;
        char padRest[0x28 - 0x18];
    protected:
        void* allocateAndAccessNewBlock();
        friend class hknpPrepare2ndRoundNarrowPhaseTask;
    };
};

template <class T> class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer {};
};

class hknpCommandGrid
{
public:
    LinkedRange* m_buckets;
    char padRest[16 - 8];
};

class hknpPrepare2ndRoundNarrowPhaseTask
{
public:
    char pad0[0x30];
    LinkedRange m_commandRange;
    char padRest[96 - 0x50];

    // src: PC_PDB_2019 0x14177dae0
    void addCommands(hknpCommandGrid* grid, hkBlockStream<hkCommand>::Writer& writer) const;
};

static inline void copyLinkedRange(LinkedRange& dst, const LinkedRange& src)
{
    dst.m_q[0] = src.m_q[0];
    dst.m_q[1] = src.m_q[1];
}

void hknpPrepare2ndRoundNarrowPhaseTask::addCommands(hknpCommandGrid* grid, hkBlockStream<hkCommand>::Writer& writer) const
{
    if (*(int const*)((char const*)m_commandRange.m_q + 0xc) == 0)
        return;

    LinkedRange* range = grid->m_buckets;
    if (*(int const*)((char const*)range->m_q + 0xc) == 0)
    {
        copyLinkedRange(*range, m_commandRange);
        return;
    }

    char* block;
    int offset = writer.m_offset;
    if (offset + 0x20 <= 0xfe0)
        block = writer.m_buffer + 0x20 + offset;
    else
        block = (char*)writer.allocateAndAccessNewBlock();

    _mm_store_ps((float*)&((LinkedRange*)block)->m_q[0], m_commandRange.m_q[0]);
    __m128 q1 = m_commandRange.m_q[1];
    ((LinkedRange*)block)->m_q[1] = q1;

    if (*(int const*)((char const*)range->m_q + 0xc) == 0)
        copyLinkedRange(*range, *(LinkedRange*)block);
    else
    {
        *(void**)&(((LinkedRange*)block)->m_q[1]) = *(void** const*)&range->m_q[1];
        *(void**)&range->m_q[1] = block;
    }

    writer.m_offset += 0x20;
    ++writer.m_numBlocks;
}
}   // namespace f4m_14177dae0

// @f4 0x14177db90
// hkTaskGraph::addDependency   hktaskgraph.inl:32
namespace f4m_14177dba0 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& expandOne()
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        return m_data[m_size++];
    }
};

template <class T, T N, class D>
struct hkHandle
{
    T m_value;
};

struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;
    struct TaskInfo { char pad[16]; };
    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    void addDependency(TaskId parentId, TaskId childId);

    hkArray<TaskInfo> m_tasks;          // 0x00
    hkArray<Dependency> m_dependencies; // 0x10
};

// src: PC_PDB_2019 0x14177dba0
void hkTaskGraph::addDependency(TaskId parentId, TaskId childId)
{
    Dependency& d = m_dependencies.expandOne();
    d.m_parentId = parentId;
    d.m_childId = childId;
}
}   // namespace f4m_14177dba0

// @f4 0x14177dc90
// hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::clear   hkarray.inl:90
namespace f4m_14177dca0 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x14177dca0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpNarrowPhaseTask { struct ThreadOutput
{
    ~ThreadOutput();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
};
} 

template void hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::clear();
}   // namespace f4m_14177dca0

// @f4 0x14177dcf0
// hkArray<hkBlockStreamBase::Range const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177dd00 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177dd00)

struct hkMemoryAllocator_14177dd00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177dd00 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177dd00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177dd00*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177dd00<Elem_14177dd00>;
}   // namespace f4m_14177dd00

// @f4 0x14177dd50
// hkArray<hknpCsContactJacRange const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177dd60 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177dd60)

struct hkMemoryAllocator_14177dd60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177dd60 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177dd60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177dd60*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177dd60<Elem_14177dd60>;
}   // namespace f4m_14177dd60

// @f4 0x14177ddb0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177ddc0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177ddc0)

struct hkMemoryAllocator_14177ddc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177ddc0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177ddc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177ddc0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177ddc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177ddc0<Elem_14177ddc0>;
}   // namespace f4m_14177ddc0

// @f4 0x14177de10
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177de20 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177de20)

struct hkMemoryAllocator_14177de20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177de20 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177de20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177de20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177de20<Elem_14177de20>;
}   // namespace f4m_14177de20

// @f4 0x14177de70
// hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177de80 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177de80)

struct hkMemoryAllocator_14177de80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177de80 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14177de80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177de80*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177de80<Elem_14177de80>;
}   // namespace f4m_14177de80

// @f4 0x14177ded0
// hkArray<hknpNarrowPhaseTask::NewPairSubTask,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177dee0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177dee0)

struct hkMemoryAllocator_14177dee0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177dee0 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14177dee0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177dee0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177dee0<Elem_14177dee0>;
}   // namespace f4m_14177dee0

// @f4 0x14177df30
// hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177df40 {
// src: PC_PDB_2019 0x14177df40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
	};
}

template <typename T, typename A>
class hkArrayOut_14177df40
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_14177df40();
};

// src: PC_PDB_2019 0x14177df40
template <typename T, typename A>
hkArrayOut_14177df40<T, A>::~hkArrayOut_14177df40()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_14177df40<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArrayOut_14177df40();
}   // namespace f4m_14177df40

// @f4 0x14177dfc0
// hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14177dfd0 {
struct IntArray_14177dfd0
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_14177dfd0* array, uint32_t allocatorTag);

int32_t* hkArray_expandOne(IntArray_14177dfd0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_14177dfd0

// @f4 0x14177e0c0
// hknpWorld::getStepCount   hknpworld.inl:77
namespace f4m_14177e0d0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpBodyQualityLibrary
{
public:
    unsigned char m_pad_0000[544];
};

class hknpWorld
{
public:
    unsigned int getStepCount() const;

    unsigned char m_pad_0000[0x3FC];                         // +0x000
    unsigned int m_stepCount;                                                     // +0x3FC
    unsigned char m_pad_x[0x690 - 0x400];                    // +0x400
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x14177e0d0
unsigned int hknpWorld::getStepCount() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_stepCount;
}
}   // namespace f4m_14177e0d0

// @f4 0x14177e170
// hkRefPtr<hknpBuildConstraintJacobiansTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e180 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e180 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e180
template <>
void hkRefPtr<Obj_14177e180>::setAndDontIncrementRefCount(Obj_14177e180* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e180

// @f4 0x14177e1e0
// hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e1f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    void setAndDontIncrementRefCount(T* e);
    T* m_pntr;
};

class hknpNarrowPhaseTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177e1f0
template <>
void hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount(hknpNarrowPhaseTask* e) {
    if (m_pntr && m_pntr != e)
        m_pntr->removeReference();
    m_pntr = e;
}
}   // namespace f4m_14177e1f0

// @f4 0x14177e250
// hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e260 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e260 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e260
template <>
void hkRefPtr<Obj_14177e260>::setAndDontIncrementRefCount(Obj_14177e260* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e260

// @f4 0x14177e2c0
// hkRefPtr<hknpPrepareConstraintsTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e2d0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e2d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e2d0
template <>
void hkRefPtr<Obj_14177e2d0>::setAndDontIncrementRefCount(Obj_14177e2d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e2d0

// @f4 0x14177e330
// hkRefPtr<hknpPrepareNarrowPhaseTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e340 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e340 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e340
template <>
void hkRefPtr<Obj_14177e340>::setAndDontIncrementRefCount(Obj_14177e340* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e340

// @f4 0x14177e3a0
// hkRefPtr<hknpSolverTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e3b0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14177e3b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14177e3b0
template <>
void hkRefPtr<Obj_14177e3b0>::setAndDontIncrementRefCount(Obj_14177e3b0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177e3b0
