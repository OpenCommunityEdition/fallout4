#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>

// @f4 0x1412504d0
// PlayerCameraTransitionState::SetTargets   playercameratransitionstate.cpp:22
namespace f4m_1412504e0 {
// src: PC_PDB_2019 0x1412504e0

struct BSTSmartPointerIntrusiveRefCount {};

class TESCameraState {
public:
    void** vtbl;            // +0
    char pad08[8];          // +8
    volatile long refCount; // +0x10
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr; // +0

    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr) _InterlockedIncrement(&((TESCameraState*)o.ptr)->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) throw()
    {
        T* p = o.ptr;
        T* old = ptr;
        if (p != old)
        {
            if (p) _InterlockedIncrement(&((TESCameraState*)p)->refCount);
            ptr = p;
            if (old && _InterlockedDecrement(&((TESCameraState*)old)->refCount) == 0)
                ((void (**)(void*, int))*(void***)old)[0](old, 1);
        }
        return *this;
    }
    ~BSTSmartPointer() throw() {}
    operator bool() const throw() { return ptr != 0; }
};

class PlayerCameraTransitionState {
public:
    enum InterpolationType { INTERP_LINEAR = 0 };

    char pad00[0x28];                          // +0x00
    unsigned __int64 uiStartTime;              // +0x28
    unsigned int uiDuration;                   // +0x30
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spStartState; // +0x38
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spEndState;   // +0x40
    InterpolationType eInterpolation;          // +0x48
    bool bUpdateStartState;                    // +0x4c
    bool bUpdateEndState;                      // +0x4d

    void SetTargets(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arStartState,
                    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arEndState,
                    unsigned int auiDuration, InterpolationType aeInterpType);
};

void PlayerCameraTransitionState::SetTargets(
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arStartState,
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arEndState,
    unsigned int auiDuration, InterpolationType aeInterpType)
{
    if (!arStartState || !arEndState)
    {
        bUpdateStartState = false;
        bUpdateEndState = false;
        return;
    }

    spStartState = arStartState;
    spEndState = arEndState;

    uiDuration = auiDuration;
    eInterpolation = aeInterpType;
    bUpdateStartState = false;
    bUpdateEndState = false;
}
}   // namespace f4m_1412504e0

// @f4 0x1412505a0
// PlayerCameraTransitionState::GetRotation   playercameratransitionstate.cpp:44
namespace f4m_1412505b0 {
uint64_t TESCamera_GetCameraRoot(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1412505b0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t NiQuaternion_FromRotation(uint64_t, uint64_t);

extern uint32_t NiQuaternion_IDENTITY;
extern uint32_t DAT_143848c04;
extern uint32_t DAT_143848c08;
extern uint32_t DAT_143848c0c;

uint64_t PlayerCameraTransitionState_GetRotation(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    outputValue1 = 0;
    const uint64_t callResult271 = TESCamera_GetCameraRoot(value61, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = outputValue1;
        const uint64_t callResult481 = NiQuaternion_FromRotation(arg2, (value361 + 0x70));
        const uint64_t value901 = outputValue1;
        if (!(value901 == 0)) {
            const uint32_t atomicValue1001 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value));
            if (!(atomicValue1001 != 0)) {
                const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(value901);
                const uint64_t callResult1091 = reinterpret_cast<DispatchInterface1412505b0_6d*>(value901)->Invoke();
                return callResult1091;
            } else {
                return callResult481;
            }
        } else {
            return callResult481;
        }
    } else {
        const uint32_t value551 = NiQuaternion_IDENTITY;
        *reinterpret_cast<uint32_t*>(arg2) = value551;
        const uint32_t value631 = DAT_143848c04;
        *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value631;
        const uint32_t value721 = DAT_143848c08;
        *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value721;
        const uint32_t value811 = DAT_143848c0c;
        *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value811;
        const uint64_t value901 = outputValue1;
        if (!(value901 == 0)) {
            const uint32_t atomicValue1001 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value));
            if (!(atomicValue1001 != 0)) {
                const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(value901);
                const uint64_t callResult1091 = reinterpret_cast<DispatchInterface1412505b0_6d*>(value901)->Invoke();
                return callResult1091;
            } else {
                return static_cast<uint64_t>(value811);
            }
        } else {
            return static_cast<uint64_t>(value811);
        }
    }
}
}   // namespace f4m_1412505b0

// @f4 0x141250620
// PlayerCameraTransitionState::GetTranslation   playercameratransitionstate.cpp:55
namespace f4m_141250630 {
extern "C" bool TESCamera_GetCameraRoot(void* self, void** out);
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Vec3_141250630 {
    float x;
    float y;
    float z;
};

struct RefCounted_141250630 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_141250630 {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" void PlayerCameraTransitionState_GetTranslation(Cls_141250630* self, Vec3_141250630* out)
{
    void* result = nullptr;
    bool ok = TESCamera_GetCameraRoot(self->unk18, &result);
    void* rc = result;
    if (ok) {
        out->x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa0);
        out->y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa4);
        out->z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa8);
    } else {
        out->x = NiPoint3_ZERO;
        out->y = DAT_145c08da4;
        out->z = DAT_145c08da8;
    }
    if (rc != nullptr) {
        RefCounted_141250630* r = reinterpret_cast<RefCounted_141250630*>(rc);
        long count40 = _InterlockedDecrement(&r->refCount);
        if (count40 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_141250630

// @f4 0x141250980
// PlayerCameraTransitionState::Begin   playercameratransitionstate.cpp:37
namespace f4m_141250990 {
// Begins the transition: the value at +0x28 takes the value of a global time.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern uint64_t DAT_145b5b6d8;   // a global time

class TESCamera;

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (PlayerCameraTransitionState)
class PlayerCameraTransitionState : public TESCameraState
{
public:
    void PlayerCameraTransitionState_Begin();   // PlayerCameraTransitionState's Begin (src: CommonLibF4 TESCamera.h, slot 09)

    unsigned char unknown020[0x8];
    uint64_t unknown028;   // 028
};

void PlayerCameraTransitionState::PlayerCameraTransitionState_Begin()
{
    unknown028 = DAT_145b5b6d8;
}
}   // namespace f4m_141250990
