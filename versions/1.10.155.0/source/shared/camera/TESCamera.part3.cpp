#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14082e630
// TESCamera::TESCamera   tescamera.cpp:17
namespace f4m_14082e640 {
extern float BSTPoint2_ZERO;
extern float DAT_143845a74;
extern float BSTPoint3_ZERO;
extern float DAT_143845b9c;
extern float DAT_143845ba0;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class TESCamera
{
public:
    TESCamera();
    virtual ~TESCamera();

    Field<float> unk08;   // 08
    Field<float> unk0c;   // 0c
    Field<float> unk10;   // 10
    Field<float> unk14;   // 14
    Field<float> unk18;   // 18
    Field<uint32_t> unk1c;   // 1c
    Field<uint64_t> unk20;   // 20
    Field<uint64_t> unk28;   // 28
    Field<uint8_t> unk30;   // 30
};

TESCamera::TESCamera() : unk08(BSTPoint2_ZERO), unk0c(DAT_143845a74), unk10(BSTPoint3_ZERO), unk14(DAT_143845b9c), unk18(DAT_143845ba0), unk1c(0), unk20(0), unk28(0), unk30(1)
{
}
}   // namespace f4m_14082e640

// @f4 0x14082e7b0
// TESCamera::GetCameraRoot   tescamera.cpp:71
namespace f4m_14082e7c0 {
struct RefCounted_14082e7c0 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool TESCamera_GetCameraRoot(RefCounted_14082e7c0* self, RefCounted_14082e7c0** out)
{
    RefCounted_14082e7c0* old = *out;
    RefCounted_14082e7c0* src = *reinterpret_cast<RefCounted_14082e7c0**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (old != src) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        *out = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(old);
                typedef void (*DtorFn)(RefCounted_14082e7c0*);
                reinterpret_cast<DtorFn>(vt[1])(old);
            }
        }
    }
    return *out != nullptr;
}
}   // namespace f4m_14082e7c0

// @f4 0x14082eb20
// TESCamera::SetState   tescamera.h:55
namespace f4m_14082eb30 {
extern "C" long _InterlockedIncrement(volatile long*);
extern "C" long _InterlockedDecrement(volatile long*);

// Ref-counted object with attach/detach hooks in its vtable.  src: vtable layout
struct RC {
    virtual void Release(int) = 0;
    virtual void hook01() = 0;
    virtual void hook02() = 0;
    virtual void hook03() = 0;
    virtual void hook04() = 0;
    virtual void hook05() = 0;
    virtual void hook06() = 0;
    virtual void hook07() = 0;
    virtual void hook08() = 0;
    virtual void OnAttach() = 0;
    virtual void OnDetach() = 0;

    void* reserved;
    volatile long refCount;
};

struct Holder {
    void* reserved[5];
    RC* ptr;
};

void TESCamera_SetState(Holder* self, RC** pending) {
    RC* incoming = *pending;
    if (self->ptr) self->ptr->OnDetach();
    if (incoming != self->ptr) {
        RC* old = self->ptr;
        if (incoming) _InterlockedIncrement(&incoming->refCount);
        self->ptr = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Release(1);
    }
    if (self->ptr) self->ptr->OnAttach();
}
}   // namespace f4m_14082eb30
