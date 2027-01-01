#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

struct hkSurfaceConstraintInfo;
struct hkSurfaceConstraintInteraction;

struct hkSurfaceConstraintInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_plane;  // 0x0
    hkVector4f m_velocity;  // 0x10
    float m_staticFriction;  // 0x20
    float m_extraUpStaticFriction;  // 0x24
    float m_extraDownStaticFriction;  // 0x28
    float m_dynamicFriction;  // 0x2c
    int m_priority;  // 0x30
};

struct hkSimplexSolverInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimplexSolverInput();
    hkVector4f m_position;  // 0x0
    hkVector4f m_velocity;  // 0x10
    hkVector4f m_maxSurfaceVelocity;  // 0x20
    hkVector4f m_upVector;  // 0x30
    float m_deltaTime;  // 0x40
    float m_minDeltaTime;  // 0x44
    hkSurfaceConstraintInfo * m_constraints;  // 0x48
    int m_numConstraints;  // 0x50
};

struct hkSurfaceConstraintInteraction {
    enum hkStatus {
        HK_STATUS_OK,
        HK_STATUS_3D_FAILURE,
        HK_STATUS_2D_FAILURE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    unsigned char m_touched;  // 0x0
    unsigned char m_stopped;  // 0x1
    float m_surfaceTime;  // 0x4
    float m_penaltyDistance;  // 0x8
    hkSurfaceConstraintInteraction::hkStatus m_status;  // 0xc
};

struct hkSimplexSolverOutput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_position;  // 0x0
    hkVector4f m_velocity;  // 0x10
    float m_deltaTime;  // 0x20
    hkSurfaceConstraintInteraction * m_planeInteractions;  // 0x28
};
