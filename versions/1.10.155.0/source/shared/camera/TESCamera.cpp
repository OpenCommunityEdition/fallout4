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

// @f4 0x14082e6a0
// TESCamera::~TESCamera   tescamera.cpp:20
namespace f4m_14082e6b0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14082e6b0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At10 {
    uint8_t precedingFields[16];
    volatile long value;
};
class DispatchInterface14082e6b0_2e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d06480[];

void TESCamera_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d06480);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value231 == 0)) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At10*>(value231)->value));
        if (!(atomicValue321 != 0)) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface14082e6b0_2e*>(value231)->Invoke(1);
        }
    }
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value481 == 0)) {
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value481);
            reinterpret_cast<DispatchInterface14082e6b0_42*>(value481)->Invoke();
        }
    }
}
}   // namespace f4m_14082e6b0

// @f4 0x14082e770
// TESCamera::SetCameraRoot   tescamera.cpp:63
namespace f4m_14082e780 {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};

extern "C" void FUN_140313390_Destructor(void* self);

extern "C" void TESCamera_SetCameraRoot(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace f4m_14082e780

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

// @f4 0x14082e800
// TESCamera::SetEnabled   tescamera.cpp:100
namespace f4m_14082e810 {
// src: reasoned name. An object with a uint8_t field at +0x30.
struct FieldHolder_u8_30 {
    char unk00[0x30];
    uint8_t field;  // 30
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void TESCamera_SetEnabled(FieldHolder_u8_30* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_14082e810

// @f4 0x14082e920
// TESCamera::SetState   tescamera.cpp:50
namespace f4m_14082e930 {
// Switches the camera to a new state: the current state ends, the camera holds the new one, and that one begins.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 TESCamera.h and BSTSmartPointer.h,
// virtual slots CommonLibF4 does not name are named by their offsets.

// src: CommonLibF4 BSTSmartPointer.h
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

struct InputEvent;
struct ButtonEvent;
struct CharacterEvent;
struct MouseMoveEvent;
struct CursorMoveEvent;
struct ThumbstickEvent;
struct DeviceConnectEvent;
struct KinectEvent;

// src: CommonLibF4 BSInputEventUser.h (the overloads declared in reverse, as there)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                          // 00
    virtual bool ShouldHandleEvent(const InputEvent*);    // 01
    virtual void HandleEvent(const ButtonEvent*);         // 08
    virtual void HandleEvent(const CharacterEvent*);      // 07
    virtual void HandleEvent(const MouseMoveEvent*);      // 06
    virtual void HandleEvent(const CursorMoveEvent*);     // 05
    virtual void HandleEvent(const ThumbstickEvent*);     // 04
    virtual void HandleEvent(const DeviceConnectEvent*);  // 03
    virtual void HandleEvent(const KinectEvent*);         // 02

    bool inputEventHandlingEnabled;                       // 08
};

// src: RTTI (TESCameraState); bases and slots 09/0A after CommonLibF4 TESCamera.h
class TESCameraState :
    public BSIntrusiveRefCounted,   // 10
    public BSInputEventUser         // 00
{
public:
    virtual ~TESCameraState();   // 00
    virtual void Begin();        // 09
    virtual void End();          // 0A
};

// After CommonLibF4 BSTSmartPointer.h; assigning a new object takes it first and then releases the old one, as
// the game's code does (CommonLibF4's reset releases first).
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old) {
            if (ptr) {
                ptr->IncRef();
            }
            _ptr = ptr;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (TESCamera); members after CommonLibF4 TESCamera.h
class TESCamera
{
public:
    void SetCameraState(TESCameraState* state);   // src: F4SE 0.6.23 GameCamera.h

    uint8_t unknown000[0x28];
    BSTSmartPointer<TESCameraState> currentState;   // 28
};

void TESCamera::SetCameraState(TESCameraState* state)
{
    if (currentState.get()) {
        currentState.get()->End();
    }
    currentState = state;
    if (currentState.get()) {
        currentState.get()->Begin();
    }
}
}   // namespace f4m_14082e930

// @f4 0x14082ea50
// TESCamera::`scalar deleting destructor'
namespace f4m_14082ea60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d06480[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESCamera_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d06480;
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m10);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m20 != 0)
    {
        Object3* value3 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value3->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14082ea60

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
