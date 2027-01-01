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
template <class T, T U, class V> struct hkHandle;
template <class T> class hkRefPtr;

#ifndef HK_DECLARE_SIGNAL
// A signal of its own type. An object subscribes its method on<NAME>.
#define HK_DECLARE_SIGNAL(NAME, ...)                                \
    struct NAME : public __VA_ARGS__ {                              \
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NAME);                \
        typedef __VA_ARGS__ BaseSignal;                             \
        NAME() : BaseSignal(#NAME) {}                               \
        template <class T>                                          \
        hkSlot *implicitSubscribe(T *object, const char *name) {    \
            return subscribe(object, &T::on##NAME, name);           \
        }                                                           \
    }
#endif

struct hknpWorldSignals {
    HK_DECLARE_SIGNAL(WorldDestroyedSignal, hkSignal1<hknpWorld *>);
    HK_DECLARE_SIGNAL(WorldShiftedSignal, hkSignal2<hknpWorld *, const hkVector4f &>);
    HK_DECLARE_SIGNAL(BodyBufferFullSignal, hkSignal2<hknpWorld *, hknpBodyManager *>);
    HK_DECLARE_SIGNAL(BodyBufferChangedSignal, hkSignal2<hknpWorld *, hknpBodyManager *>);
    HK_DECLARE_SIGNAL(BodyCreatedSignal, hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId>);
    HK_DECLARE_SIGNAL(BodyAddedSignal, hkSignal2<hknpWorld *, hknpBodyId>);
    HK_DECLARE_SIGNAL(BodyRemovedSignal, hkSignal2<hknpWorld *, hknpBodyId>);
    HK_DECLARE_SIGNAL(BodyDestroyedSignal, hkSignal2<hknpWorld *, hknpBodyId>);
    HK_DECLARE_SIGNAL(MotionBufferFullSignal, hkSignal2<hknpWorld *, hknpMotionManager *>);
    HK_DECLARE_SIGNAL(MotionBufferChangedSignal, hkSignal2<hknpWorld *, hknpMotionManager *>);
    HK_DECLARE_SIGNAL(MotionCreatedSignal, hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId>);
    HK_DECLARE_SIGNAL(MotionDestroyedSignal, hkSignal2<hknpWorld *, hknpMotionId>);
    HK_DECLARE_SIGNAL(StaticBodyMovedSignal, hkSignal2<hknpWorld *, hknpBodyId>);
    HK_DECLARE_SIGNAL(BodySwitchStaticDynamicSignal, hkSignal3<hknpWorld *, hknpBodyId, bool>);
    HK_DECLARE_SIGNAL(BodyAttachToCompoundSignal, hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>);
    HK_DECLARE_SIGNAL(BodyDetachToCompoundSignal, hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>);
    HK_DECLARE_SIGNAL(BodyShapeSetSignal, hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &>);
    HK_DECLARE_SIGNAL(BodyChangedSignal, hkSignal2<hknpWorld *, hknpBodyId>);
    HK_DECLARE_SIGNAL(ConstraintBufferFullSignal, hkSignal2<hknpWorld *, hknpConstraintManager *>);
    HK_DECLARE_SIGNAL(ConstraintBufferChangedSignal, hkSignal2<hknpWorld *, hknpConstraintManager *>);
    HK_DECLARE_SIGNAL(ConstraintCreatedSignal, hkSignal3<hknpWorld *, const hknpConstraintCinfo *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >);
    HK_DECLARE_SIGNAL(ConstraintDestroyedSignal, hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >);
    HK_DECLARE_SIGNAL(ConstraintEnabledSignal, hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >);
    HK_DECLARE_SIGNAL(ConstraintDisabledSignal, hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >);
    HK_DECLARE_SIGNAL(ImmediateConstraintAddedSignal, hkSignal2<hknpWorld *, hknpConstraint *>);
    HK_DECLARE_SIGNAL(PreCollideSignal, hkSignal2<hknpWorld *, const hknpStepInput &>);
    HK_DECLARE_SIGNAL(PostCollideSignal, hkSignal2<hknpWorld *, hknpSolverData *>);
    HK_DECLARE_SIGNAL(PreSolveSignal, hkSignal2<hknpWorld *, hknpSolverData *>);
    HK_DECLARE_SIGNAL(PostSolveSignal, hkSignal1<hknpWorld *>);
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
