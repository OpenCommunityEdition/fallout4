#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/world/simulation/continuous/hkpcontinuoussimulation.h"

class hkpWorld;
struct hkpToiEvent;

class __declspec(align(16)) hkpBackstepSimulation : public hkpContinuousSimulation {
public:
    enum BackstepMode {
        SIMPLE,
        NON_PENETRATING,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpBackstepSimulation);
    hkpBackstepSimulation(hkpWorld *, BackstepMode);
protected:
    virtual void simulateToi(hkpWorld *, hkpToiEvent &, float, float);
    BackstepMode m_backsteppingMode;
};
