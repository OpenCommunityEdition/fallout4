#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"


// 1.10.163: 0x14253e08c
namespace f4m_14253e08c {
struct MovementPlannerAgentPrimaryBase_14253e08c {
    virtual ~MovementPlannerAgentPrimaryBase_14253e08c();
    char pad[0x10];
};

struct MovementPlannerAgentSecondaryBase_14253e08c {
    virtual ~MovementPlannerAgentSecondaryBase_14253e08c();
};

class MovementPlannerAgent : public MovementPlannerAgentPrimaryBase_14253e08c, public MovementPlannerAgentSecondaryBase_14253e08c {
public:
    // src: RTTI 0x14253e08c
    virtual ~MovementPlannerAgent();
};


template <class T>
void InstantiateVtable_14253e08c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14253e08c<MovementPlannerAgent>();
}   // namespace f4m_14253e08c

// 1.10.163: 0x14253e098
namespace f4m_14253e098 {
struct MovementPlannerArbiterPrimaryBase_14253e098 {
    virtual ~MovementPlannerArbiterPrimaryBase_14253e098();
    char pad[0x10];
};

struct MovementPlannerArbiterSecondaryBase_14253e098 {
    virtual ~MovementPlannerArbiterSecondaryBase_14253e098();
};

class MovementPlannerArbiter : public MovementPlannerArbiterPrimaryBase_14253e098, public MovementPlannerArbiterSecondaryBase_14253e098 {
public:
    // src: RTTI 0x14253e098
    virtual ~MovementPlannerArbiter();
};


template <class T>
void InstantiateVtable_14253e098() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14253e098<MovementPlannerArbiter>();
}   // namespace f4m_14253e098
