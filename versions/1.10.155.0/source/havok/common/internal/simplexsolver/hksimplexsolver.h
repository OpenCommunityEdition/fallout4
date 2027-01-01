#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkSurfaceConstraintInfo;
struct hkSurfaceConstraintInteraction;

struct hkSurfaceConstraintInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSurfaceConstraintInfo);
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

struct hkSimplexSolverInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimplexSolverInput);
    hkSimplexSolverInput();
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    float m_deltaTime;
    float m_minDeltaTime;
    hkSurfaceConstraintInfo *m_constraints;
    int m_numConstraints;
};

struct hkSurfaceConstraintInteraction {
    enum hkStatus {
        HK_STATUS_OK,
        HK_STATUS_3D_FAILURE,
        HK_STATUS_2D_FAILURE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSurfaceConstraintInteraction);
    unsigned char m_touched;
    unsigned char m_stopped;
    float m_surfaceTime;
    float m_penaltyDistance;
    hkStatus m_status;
};

struct hkSimplexSolverOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimplexSolverOutput);
    hkVector4f m_position;
    hkVector4f m_velocity;
    float m_deltaTime;
    hkSurfaceConstraintInteraction *m_planeInteractions;
};
