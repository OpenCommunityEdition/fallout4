#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"

struct hkSimplexSolverInput;
struct hkSimplexSolverOutput;
struct hkSurfaceConstraintInfo;
struct hkSurfaceConstraintInteraction;

struct hkSimplexSolverActivePlanes {
    int m_index;
    const hkSurfaceConstraintInfo *m_constraint;
    hkSurfaceConstraintInteraction *m_interaction;
};

struct hkSimplexSolverInfo {
    hkSurfaceConstraintInteraction &getOutput(const hkSurfaceConstraintInfo *);
    hkSimplexSolverActivePlanes m_supportPlanes[4];
    int m_numSupportPlanes;
    hkSimdFloat32 m_currentTime;
    const hkSimplexSolverInput *m_input;
    hkSimplexSolverOutput *m_output;
};
