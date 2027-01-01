#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>


// 1.10.163: 0x14250192c
namespace f4m_14250192c {
struct MovementPathManagerAgentPrimaryBase_14250192c {
    virtual ~MovementPathManagerAgentPrimaryBase_14250192c();
    char pad[0x10];
};

struct MovementPathManagerAgentSecondaryBase_14250192c {
    virtual ~MovementPathManagerAgentSecondaryBase_14250192c();
};

class MovementPathManagerAgent : public MovementPathManagerAgentPrimaryBase_14250192c, public MovementPathManagerAgentSecondaryBase_14250192c {
public:
    // src: RTTI 0x14250192c
    virtual ~MovementPathManagerAgent();
};


template <class T>
void InstantiateVtable_14250192c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14250192c<MovementPathManagerAgent>();
}   // namespace f4m_14250192c

// 1.10.163: 0x142501938
namespace f4m_142501938 {
struct MovementPathManagerArbiterPrimaryBase_142501938 {
    virtual ~MovementPathManagerArbiterPrimaryBase_142501938();
    char pad[0x10];
};

struct MovementPathManagerArbiterSecondaryBase_142501938 {
    virtual ~MovementPathManagerArbiterSecondaryBase_142501938();
};

class MovementPathManagerArbiter : public MovementPathManagerArbiterPrimaryBase_142501938, public MovementPathManagerArbiterSecondaryBase_142501938 {
public:
    // src: RTTI 0x142501938
    virtual ~MovementPathManagerArbiter();
};


template <class T>
void InstantiateVtable_142501938() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142501938<MovementPathManagerArbiter>();
}   // namespace f4m_142501938

// 1.10.163: 0x142501944
namespace f4m_142501944 {
struct MovementPathManagerArbiterPrimaryBase_142501944 {
    virtual ~MovementPathManagerArbiterPrimaryBase_142501944();
    char pad[0x18];
};

struct MovementPathManagerArbiterSecondaryBase_142501944 {
    virtual ~MovementPathManagerArbiterSecondaryBase_142501944();
};

class MovementPathManagerArbiter : public MovementPathManagerArbiterPrimaryBase_142501944, public MovementPathManagerArbiterSecondaryBase_142501944 {
public:
    // src: RTTI 0x142501944
    virtual ~MovementPathManagerArbiter();
};


template <class T>
void InstantiateVtable_142501944() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142501944<MovementPathManagerArbiter>();
}   // namespace f4m_142501944
