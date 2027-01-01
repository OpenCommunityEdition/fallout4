#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hksignalslots.hxx"

class hkVector4f;
class hknpBodyManager;
class hknpConstraint;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpMotionManager;
class hknpShape;
class hknpSolverData;
class hknpWorld;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpConstraintIdDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpStepInput;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkRefPtr;

struct hknpWorldSignals {
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WorldDestroyedSignal);
        WorldDestroyedSignal(const WorldDestroyedSignal &);
        WorldDestroyedSignal();
    };
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *, const hkVector4f &> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WorldShiftedSignal);
        WorldShiftedSignal(const WorldShiftedSignal &);
        WorldShiftedSignal();
    };
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *, hknpBodyManager *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyBufferFullSignal);
        BodyBufferFullSignal(const BodyBufferFullSignal &);
        BodyBufferFullSignal();
    };
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *, hknpBodyManager *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyBufferChangedSignal);
        BodyBufferChangedSignal(const BodyBufferChangedSignal &);
        BodyBufferChangedSignal();
    };
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyCreatedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        BodyCreatedSignal(const BodyCreatedSignal &);
        BodyCreatedSignal();
    };
    struct BodyAddedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyAddedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        BodyAddedSignal(const BodyAddedSignal &);
        BodyAddedSignal();
    };
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyRemovedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        BodyRemovedSignal(const BodyRemovedSignal &);
        BodyRemovedSignal();
    };
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyDestroyedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        BodyDestroyedSignal(const BodyDestroyedSignal &);
        BodyDestroyedSignal();
    };
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *, hknpMotionManager *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionBufferFullSignal);
        MotionBufferFullSignal(const MotionBufferFullSignal &);
        MotionBufferFullSignal();
    };
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *, hknpMotionManager *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionBufferChangedSignal);
        MotionBufferChangedSignal(const MotionBufferChangedSignal &);
        MotionBufferChangedSignal();
    };
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionCreatedSignal);
        MotionCreatedSignal(const MotionCreatedSignal &);
        MotionCreatedSignal();
    };
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *, hknpMotionId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionDestroyedSignal);
        MotionDestroyedSignal(const MotionDestroyedSignal &);
        MotionDestroyedSignal();
    };
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(StaticBodyMovedSignal);
        StaticBodyMovedSignal(const StaticBodyMovedSignal &);
        StaticBodyMovedSignal();
    };
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *, hknpBodyId, bool> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodySwitchStaticDynamicSignal);
        BodySwitchStaticDynamicSignal(const BodySwitchStaticDynamicSignal &);
        BodySwitchStaticDynamicSignal();
    };
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyAttachToCompoundSignal);
        BodyAttachToCompoundSignal(const BodyAttachToCompoundSignal &);
        BodyAttachToCompoundSignal();
    };
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyDetachToCompoundSignal);
        BodyDetachToCompoundSignal(const BodyDetachToCompoundSignal &);
        BodyDetachToCompoundSignal();
    };
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyShapeSetSignal);
        BodyShapeSetSignal(const BodyShapeSetSignal &);
        BodyShapeSetSignal();
    };
    struct BodyChangedSignal : public hkSignal2<hknpWorld *, hknpBodyId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyChangedSignal);
        BodyChangedSignal(const BodyChangedSignal &);
        BodyChangedSignal();
    };
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintBufferFullSignal);
        ConstraintBufferFullSignal(const ConstraintBufferFullSignal &);
        ConstraintBufferFullSignal();
    };
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintBufferChangedSignal);
        ConstraintBufferChangedSignal(const ConstraintBufferChangedSignal &);
        ConstraintBufferChangedSignal();
    };
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *, const hknpConstraintCinfo *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintCreatedSignal);
        ConstraintCreatedSignal(const ConstraintCreatedSignal &);
        ConstraintCreatedSignal();
    };
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintDestroyedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        ConstraintDestroyedSignal(const ConstraintDestroyedSignal &);
        ConstraintDestroyedSignal();
    };
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintEnabledSignal);
        ConstraintEnabledSignal(const ConstraintEnabledSignal &);
        ConstraintEnabledSignal();
    };
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintDisabledSignal);
        ConstraintDisabledSignal(const ConstraintDisabledSignal &);
        ConstraintDisabledSignal();
    };
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *, hknpConstraint *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ImmediateConstraintAddedSignal);
        ImmediateConstraintAddedSignal(const ImmediateConstraintAddedSignal &);
        ImmediateConstraintAddedSignal();
    };
    struct PreCollideSignal : public hkSignal2<hknpWorld *, const hknpStepInput &> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PreCollideSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        PreCollideSignal(const PreCollideSignal &);
        PreCollideSignal();
    };
    struct PostCollideSignal : public hkSignal2<hknpWorld *, hknpSolverData *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PostCollideSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        PostCollideSignal(const PostCollideSignal &);
        PostCollideSignal();
    };
    struct PreSolveSignal : public hkSignal2<hknpWorld *, hknpSolverData *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PreSolveSignal);
        PreSolveSignal(const PreSolveSignal &);
        PreSolveSignal();
    };
    struct PostSolveSignal : public hkSignal1<hknpWorld *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PostSolveSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *, const char *);
        PostSolveSignal(const PostSolveSignal &);
        PostSolveSignal();
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpWorldSignals);
    WorldDestroyedSignal m_worldDestroyed;
    WorldShiftedSignal m_worldShifted;
    BodyBufferFullSignal m_bodyBufferFull;
    BodyBufferChangedSignal m_bodyBufferChanged;
    BodyCreatedSignal m_bodyCreated;
    BodyAddedSignal m_bodyAdded;
    BodyRemovedSignal m_bodyRemoved;
    BodyDestroyedSignal m_bodyDestroyed;
    MotionBufferFullSignal m_motionBufferFull;
    MotionBufferChangedSignal m_motionBufferChanged;
    MotionCreatedSignal m_motionCreated;
    MotionDestroyedSignal m_motionDestroyed;
    StaticBodyMovedSignal m_staticBodyMoved;
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    BodyAttachToCompoundSignal m_bodyAttached;
    BodyDetachToCompoundSignal m_bodyDetached;
    BodyShapeSetSignal m_bodyShapeChanged;
    BodyChangedSignal m_bodyChanged;
    ConstraintBufferFullSignal m_constraintBufferFull;
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    ConstraintCreatedSignal m_constraintCreated;
    ConstraintDestroyedSignal m_constraintDestroyed;
    ConstraintEnabledSignal m_constraintEnabled;
    ConstraintDisabledSignal m_constraintDisabled;
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    PreCollideSignal m_preCollide;
    PostCollideSignal m_postCollide;
    PreSolveSignal m_preSolve;
    PostSolveSignal m_postSolve;
};
