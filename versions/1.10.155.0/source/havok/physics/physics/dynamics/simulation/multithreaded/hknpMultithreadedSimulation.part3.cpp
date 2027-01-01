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
