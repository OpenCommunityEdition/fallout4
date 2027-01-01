#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14082eb90
// TransitionState::SetTarget   tescamerastate.cpp:19
namespace f4m_14082eba0 {
struct TransformSource;
struct TransformSourceDispatch
{
    void (*destroy)(TransformSource* source, uint32_t flags);
    void (*operations[11])();
    void (*GetOrientation)(TransformSource* source, float* orientation);
    void (*GetPosition)(TransformSource* source, float* position);
};

struct TransformSource
{
    const TransformSourceDispatch* dispatch;
    uint64_t objectState;
    volatile long references;
};

struct TransformSourcePtr
{
    TransformSource* source;

    void Assign(TransformSource* replacement)
    {
        TransformSource* previous = source;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            source = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct TransformFollower
{
    uint8_t controllerState[0x38];
    float orientation[7];
    float position[3];
    uint64_t interpolationState;
    float blend;
    uint8_t trackingState[0x14];
    TransformSourcePtr target;

    void TransitionState_SetTarget(const TransformSourcePtr& replacement, float weight);
};

void TransformFollower::TransitionState_SetTarget(const TransformSourcePtr& replacement, float weight)
{
    target.Assign(replacement.source);
    if (target.source)
    {
        target.source->dispatch->GetOrientation(target.source, orientation);
        target.source->dispatch->GetPosition(target.source, position);
    }
    blend = weight;
}
}   // namespace f4m_14082eba0

// @f4 0x14082ef40
// TransitionState::Begin   tescamerastate.cpp:33
namespace f4m_14082ef50 {
class NiMatrix3;
class NiQuaternion;
class TransitionState;
class NiQuaternion {
public:
    void FromRotation(NiMatrix3 const &);
};
class TransitionState {
public:
    static void CorrectQuaternion(NiQuaternion &, NiQuaternion const &);
protected:
    virtual void Begin();
};

extern uint64_t DAT_145b5b6d8;
bool TESCamera_GetCameraRoot(uint8_t *, uint8_t *);

inline uint32_t decref_16(int64_t * v1, int64_t * home_10)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*home_10 + 8))(home_10);
    }
    return count;
}

// src: PC_PDB_2019 0x14082ef50
void TransitionState::Begin()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    bool v2;
    int64_t *home_10;

    home_10 = (int64_t *)0x0;
    v2 = TESCamera_GetCameraRoot(*(uint8_t **)(self + 0x18),(uint8_t *)&home_10);
    if (v2) {
        ((NiQuaternion *)((uint8_t *)(self + 0x28)))->FromRotation(*(NiMatrix3 const *)((uint8_t *)(home_10 + 6)));
        TransitionState::CorrectQuaternion(*(NiQuaternion *)((uint8_t *)(self + 0x28)), *(NiQuaternion const *)((uint8_t *)(self + 0x38)));
        *(int *)(self + 0x48) = (int)home_10[0x14];
        *(uint32_t *)(self + 0x4c) = *(uint32_t *)((int64_t)home_10 + 0xa4);
        *(int *)(self + 0x50) = (int)home_10[0x15];
        *(uint64_t *)(self + 0x60) = DAT_145b5b6d8;
    }
    if (home_10 != (int64_t *)0x0) {
        v1 = home_10 + 1;
        decref_16(v1, home_10);
    }
    return;
}
}   // namespace f4m_14082ef50

// @f4 0x14082efe0
// BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14082eff0 {
struct RefCounted_14082eff0 {
    virtual void Release(int flag);
    uint8_t unk08[8];
    volatile long refCount;
};

extern "C" RefCounted_14082eff0** BSTSmartPointer_op_assign(RefCounted_14082eff0** self, RefCounted_14082eff0** other)
{
    RefCounted_14082eff0* incoming = *other;
    RefCounted_14082eff0* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14082eff0
