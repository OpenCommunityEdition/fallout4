#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"

struct hkSimplexSolverInput;
struct hkSimplexSolverOutput;
struct hkSurfaceConstraintInfo;
struct hkSurfaceConstraintInteraction;

struct hkSimplexSolverActivePlanes {
    int m_index;  // 0x0
    const hkSurfaceConstraintInfo * m_constraint;  // 0x8
    hkSurfaceConstraintInteraction * m_interaction;  // 0x10
};

struct hkSimplexSolverInfo {
    hkSurfaceConstraintInteraction & getOutput(const hkSurfaceConstraintInfo *);
    hkSimplexSolverActivePlanes m_supportPlanes[4];  // 0x0
    int m_numSupportPlanes;  // 0x60
    hkSimdFloat32 m_currentTime;  // 0x70
    const hkSimplexSolverInput * m_input;  // 0x80
    hkSimplexSolverOutput * m_output;  // 0x88
};
