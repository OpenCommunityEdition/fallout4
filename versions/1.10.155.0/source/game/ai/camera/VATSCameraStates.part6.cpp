#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Actor.h"
#include <string.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x14083e820
// VATSCamera::ModFuncLookAtObject::Execute   vatscamerastates.cpp:147
namespace f4m_14083e830 {
// src: PC_PDB_2019 0x14083e830
// VATSCamera::ModFuncLookAtObject::Execute:
// aim the camera rotation and field of view at the tracked object, then apply
// the first-person offset when the player is riding a moving object.

class NiMatrix3
{
public:
    float m_afData[12];
};

class NiAVObject
{
public:
    char acPad[0xa0];
    NiPoint3 kWorldTranslation;
};

class NiPointerNiAVObject
{
public:
    NiAVObject* m_pObject;
};

class PlayerCamera
{
public:
    char acPad[8];
};

class StateOutput
{
public:
    NiMatrix3 kRotation;
    NiPoint3 kTranslation;
    float fFOV;
};

extern "C" const float DAT_1438c7bd8;
extern "C" Actor* pPlayer;
extern "C" PlayerCamera* DAT_1458ceb28;

extern "C" float MovementUtils_ComputePitchFromVector(const NiPoint3& rkVector);
extern "C" float MovementUtils_ComputeHeadingFromVector(const NiPoint3& rkVector);
extern "C" void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* pkMatrix, float f0, float f1, float f2);
extern "C" bool Actor_IsOnMovingObject(Actor* pkActor, bool bCheck);
extern "C" void PlayerCamera_Get1stPersonCameraPosition(PlayerCamera* pkCamera, NiPoint3& rkPosition);


inline void ApplyMovingOffset(bool bMoving, NiPoint3& rkPosition)
{
    if (!bMoving)
        return;
    PlayerCamera_Get1stPersonCameraPosition(DAT_1458ceb28, rkPosition);
    Actor* pkActor = pPlayer;
    rkPosition.x += pkActor->data.Location.x;
    rkPosition.y += pkActor->data.Location.y;
    rkPosition.z += pkActor->data.Location.z;
}

extern "C" void VATSCamera_ModFuncLookAtObject_Execute(StateOutput& arOutput, const NiPointerNiAVObject& arspInput)
{
    NiAVObject* pkObject = arspInput.m_pObject;
    if (pkObject == 0)
        return;

    float fDx = pkObject->kWorldTranslation.x - arOutput.kTranslation.x;
    float fDz = pkObject->kWorldTranslation.z - arOutput.kTranslation.z;
    float fDy = pkObject->kWorldTranslation.y - arOutput.kTranslation.y;
    NiPoint3 kPartDir;
    kPartDir.x = fDx;
    kPartDir.y = fDy;
    kPartDir.z = fDz;

    float fPitch = MovementUtils_ComputePitchFromVector(kPartDir);
    float fNegPitch = -fPitch;
    float fHeading = MovementUtils_ComputeHeadingFromVector(kPartDir);
    NiMatrix3_FromEulerAnglesZXY(&arOutput.kRotation, fHeading, fNegPitch, 0.0f);
    arOutput.fFOV = DAT_1438c7bd8;

    ApplyMovingOffset(Actor_IsOnMovingObject(pPlayer, false), arOutput.kTranslation);
}
}   // namespace f4m_14083e830

// @f4 0x14083eaa0
// VATSCamera::ModFuncEulerAngleSpring::Execute   vatscamerastates.cpp:208
namespace f4m_14083eab0 {
class NiPoint3 {
public:
    float components[3];
};

class NiMatrix3 {
public:
    bool ToEulerAnglesZYX(float& z, float& y, float& x) const;
    void FromEulerAnglesZXY(float z, float x, float y);

private:
    float entry[3][3];
};

namespace BSSpring {
template <class T> class SpringState {
public:
    void Simulate(float seconds, const T& target);

    T position;
    T velocity;
    float stiffness;
};
}

extern const NiPoint3 NiPoint3_ZERO;

class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 rotation;
    };

    template <class T> class ModFuncSpringData : public BSSpring::SpringState<T> {
    public:
        float deltaTime;
    };

    struct ModFuncEulerAngleSpring {
        static void Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring);
    };
};

// src: PC_PDB_2019 0x14083eab0
void VATSCamera::ModFuncEulerAngleSpring::Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring) {
    NiPoint3 angles;
    output.rotation.ToEulerAnglesZYX(angles.components[2], angles.components[1], angles.components[0]);
    const float pi = 3.14159265358979323846f;
    const float negativePi = -pi;
    const float fullTurn = 2.0f * pi;
    for (unsigned int axis = 0; axis < 3; ++axis) {
        float difference = spring.position.components[axis] - angles.components[axis];
        if (difference > pi) {
            difference = fmodf(difference - negativePi, fullTurn) - pi;
        } else if (!(difference >= negativePi)) {
            difference = fmodf(difference - negativePi, fullTurn) + pi;
        }
        spring.position.components[axis] = difference;
    }
    spring.Simulate(spring.deltaTime, NiPoint3_ZERO);
    for (unsigned int axis = 0; axis < 3; ++axis) {
        angles.components[axis] += spring.position.components[axis];
    }
    output.rotation.FromEulerAnglesZXY(angles.components[2], angles.components[0], angles.components[1]);
}
}   // namespace f4m_14083eab0

// @f4 0x14083ebe0
// VATSCamera::BaseState::~BaseState   vatscamerastates.cpp:234
namespace f4m_14083ebf0 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// src: RTTI VATSCamera::BaseState
extern void* DAT_142d08128[];

// src: RTTI VATSCamera::BaseState
struct VATSCameraBaseState {
    void** vtable;
    HeapArray array;

    void VATSCamera_BaseState_dtor();
};

// The visitor's destructor body: back to its own vtable, then the array is torn down.
void VATSCameraBaseState::VATSCamera_BaseState_dtor()
{
    vtable = DAT_142d08128;
    array.Destroy();
}
}   // namespace f4m_14083ebf0

// @f4 0x14083ec40
// VATSCamera::BaseState::Update   vatscamerastates.cpp:242
namespace f4m_14083ec50 {
class Element
{
public:
    virtual void unknown000(void* object);
};

class Collection
{
public:
    void VATSCamera_BaseState_Update(void* object);

    uint8_t unknown000[0x8];
    Element** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void Collection::VATSCamera_BaseState_Update(void* object)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        item->unknown000(object);
    }
}
}   // namespace f4m_14083ec50

// @f4 0x14083ecc0
// VATSCamera::StationaryCameraState::StationaryCameraState   vatscamerastates.cpp:259
namespace f4m_14083ecd0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator,
                   uint32_t auiCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiPoint4 m_pEntry[3];
};

extern const NiMatrix3 NiMatrix3_IDENTITY;   // identity matrix
extern const NiPoint3 NiPoint3_ZERO;    // zero point

template <class T>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&kAllocator); BSTArrayBase_ctor(&kBase); }
    // Makes room for at least auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        return BSTArrayBase_SetAllocSize(&kBase, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, auiCount, sizeof(T));
    }
    void Push(const T& arItem)
    {
        uint32_t uiIndex = kBase.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
            new (static_cast<T*>(kAllocator.data) + uiIndex) T(arItem);
    }

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

namespace VATSCamera {

struct ModFuncStateCopy;

struct StateOutput {
    StateOutput() : kRotate(NiMatrix3_IDENTITY), kTranslate(NiPoint3_ZERO), fFOV(0.0f) {}
    NiMatrix3 kRotate;    // field names are guesses
    NiPoint3 kTranslate;
    float fFOV;
};

struct ModifierBase {
    virtual void UnknownVirtual0();
};

template <class Func, class Output>
struct Modifier : ModifierBase {
    Modifier(Output& arOutput) : pOutput(&arOutput) {}
    Output* pOutput;
};

class BaseState {
public:
    BaseState() {}
    virtual void UnknownVirtual0();

    BSTArray<ModifierBase*> kModifiers;  // name is a guess
};

class StationaryCameraState : public BaseState {
public:
    StationaryCameraState();

    StateOutput StateData;
    Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
};

// src: PC_PDB_2019 0x14083ecd0
StationaryCameraState::StationaryCameraState()
    : CopyStateMod(StateData)
{
    kModifiers.Reserve(1);
    kModifiers.Push(&CopyStateMod);
}

}
}   // namespace f4m_14083ecd0

// @f4 0x14083ee90
// VATSCamera::LookAtCameraState::Data::Data   vatscamerastates.cpp:275
namespace f4m_14083eea0 {
// src: modding community (TESObjectREFR: its BSHandleRefObject reference count at +0x28)
struct CountedReference28 {
    char unk00[0x28];
    volatile long refCount;  // 28
};

// src: reasoned name. A held reference, an empty word and an extra value.
struct HeldReferenceEntry {
    CountedReference28* reference;  // 00
    void* unk08;                    // 08
    void* extra;                    // 10
};

// src: reasoned name. Fills the entry: takes a reference to the source's object, clears the middle word and stores
// the extra value.
HeldReferenceEntry* LookAtCameraState_Data_ctor(HeldReferenceEntry* entry, CountedReference28* const* source, void* extra)
{
    entry->reference = *source;
    CountedReference28* reference = *source;
    if (reference) {
        _InterlockedIncrement(&reference->refCount);
    }
    entry->reference = reference;
    entry->unk08 = 0;
    entry->extra = extra;
    return entry;
}
}   // namespace f4m_14083eea0

// @f4 0x14083eec0
// VATSCamera::LookAtCameraState::Data::Data   vatscamerastates.cpp:278
namespace f4m_14083eed0 {
// src: reasoned name. An object with its reference count at +8.
struct CountedObject8 {
    void* unk00;
    volatile long refCount;  // 08
};

// src: reasoned name. An empty word, a held object and an extra value.
struct HeldObjectEntry {
    void* unk00;              // 00
    CountedObject8* object;   // 08
    void* extra;              // 10
};

// src: reasoned name. Fills the entry: clears the first word, takes a reference to the source's object and stores
// the extra value.
HeldObjectEntry* LookAtCameraState_Data_ctor_2(HeldObjectEntry* entry, CountedObject8* const* source, void* extra)
{
    entry->unk00 = 0;
    entry->object = *source;
    CountedObject8* object = *source;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    entry->object = object;
    entry->extra = extra;
    return entry;
}
}   // namespace f4m_14083eed0

// @f4 0x14083f2e0
// VATSCamera::LookAtCameraState::~LookAtCameraState   vatscamerastates.cpp:304
namespace f4m_14083f2f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object3* m20; // +0x20
    Object2* __restrict m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    uint32_t m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d08128[];
extern unsigned char DAT_142d081c8[];
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void VATSCamera_LookAtCameraState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d081c8;
    if (apArg1->m28 != 0)
    {
        Object2* value;
        value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    int value6 = -1;
    if (apArg1->m20 != 0)
    {
        Object4* __restrict sub = (Object4*)&apArg1->m20->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (0 == ((result2) & 0x3ff))
        {
            sub->vf1();
        }
        value6 = result2;
    }
    (&apArg1->m0)[0] = DAT_142d08128;
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
}
}   // namespace f4m_14083f2f0

// @f4 0x14083f380
// VATSCamera::LookAtCameraState::Activate   vatscamerastates.cpp:309
namespace f4m_14083f390 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    NiPoint4 &operator=(const NiPoint4 &other) {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &other) {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4 &source = other.row[i];
            row[i] = source;
        }
        return *this;
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
extern const NiPoint3 NiPoint3_ZERO;

struct CameraRef {
    virtual ~CameraRef();
    virtual void deleteThis();
    long refs;
    void retain() { _InterlockedIncrement(&refs); }
    long release() {
        const long remaining = _InterlockedDecrement(&refs);
        if (!remaining)
            deleteThis();
        return remaining;
    }
};
struct HandleRef : CameraRef {
    void release() {
        if ((_InterlockedDecrement(&refs) & 0x3ff) == 0)
            deleteThis();
    }
};
struct CameraTarget {
    unsigned char form[32];
    HandleRef handle;
    void retain() { handle.retain(); }
    void release() { handle.release(); }
};
template <class T> struct CameraPointer {
    T *ptr;
    void set(T *value) {
        T *previous = ptr;
        if (previous != value) {
            if (value)
                value->retain();
            ptr = value;
            if (previous)
                previous->release();
        }
    }
};
bool VATSCamera_GetBoundValues(CameraTarget *, NiPoint3 &, float &);
struct LookAtInput {
    CameraTarget *target;
    CameraRef *node;
    const NiTransform *transform;
};
template <class T> struct CameraSpring {
    T position, velocity;
    float stiffness, elapsed;
};
class VATSCamera {
  public:
    struct LookAtCameraState;
};

// src: RTTI LookAtCameraState and its camera modifier types
struct VATSCamera::LookAtCameraState {
    void VATSCamera_LookAtCameraState_Activate(const LookAtInput &input);
    unsigned char baseState[32];
    CameraPointer<CameraTarget> target;
    CameraPointer<CameraRef> node;
    CameraSpring<NiPoint3> angles;
    CameraSpring<float> fov;
    unsigned char modifierData[32];
    NiTransform transform;
    NiPoint3 center, direction;
    float targetScale, radius, speed, targetWeight;
};

void VATSCamera::LookAtCameraState::VATSCamera_LookAtCameraState_Activate(const LookAtInput &input) {
    angles.position = NiPoint3_ZERO;
    angles.velocity = NiPoint3_ZERO;
    angles.stiffness = 1;
    fov.position = 0;
    fov.velocity = 0;
    fov.stiffness = 1;
    center = NiPoint3_ZERO;
    direction = NiPoint3_ZERO;
    targetScale = 1;
    radius = 0;
    speed = 0;
    targetWeight = 1;
    node.set(0);
    target.set(0);
    transform = *input.transform;
    if (input.target) {
        target.set(input.target);
        NiPoint3 targetCenter;
        float targetRadius;
        if (VATSCamera_GetBoundValues(target.ptr, targetCenter, targetRadius)) {
            center = targetCenter;
            radius = targetRadius;
        }
    } else if (input.node) {
        node.set(input.node);
    }
}
}   // namespace f4m_14083f390

// @f4 0x14083f640
// VATSCamera::LookAtCameraState::PreUpdate   vatscamerastates.cpp:342
namespace f4m_14083f650 {
struct CameraAngles_14083f650 {
    float first;
    float second;
    float third;
};

struct CameraTransform_14083f650 {
    float rotation[3][4];
    float translation[3];
    float scale;
    void GetAngles(CameraAngles_14083f650& output) const;
};

void NiMatrix3_ToEulerAnglesZYX(const CameraTransform_14083f650* transform, float& third, float& second, float& first);
inline void CameraTransform_14083f650::GetAngles(CameraAngles_14083f650& output) const
{
    NiMatrix3_ToEulerAnglesZYX(this, output.third, output.second, output.first);
}

extern float DAT_14374d4d8;
extern float DAT_14374d4f0;
extern float DAT_14374d4c0;
extern float DAT_14374d4a8;

namespace VATSCamera {

struct LookAtCameraState {
    char unknown0[0x30];
    CameraAngles_14083f650 angles;
    char unknown1[0xc];
    float angleResponse;
    float angleTime;
    float scale;
    char unknown2[4];
    float positionResponse;
    float positionTime;
    char unknown3[0x18];
    float transitionTime;
    char unknown4[0x5c];
    float firstSetting;
    char unknown5[8];
    float secondSetting;

    void VATSCamera_LookAtCameraState_PreUpdate(const CameraTransform_14083f650* transform, float duration);
};

void LookAtCameraState::VATSCamera_LookAtCameraState_PreUpdate(const CameraTransform_14083f650* transform, float duration)
{
    firstSetting = DAT_14374d4d8;
    secondSetting = DAT_14374d4f0;
    transitionTime = duration;
    angleResponse = DAT_14374d4c0;
    transform->GetAngles(angles);
    angleTime = duration;
    positionResponse = DAT_14374d4a8;
    scale = transform->scale;
    positionTime = duration;
}

}
}   // namespace f4m_14083f650

// @f4 0x14083f8a0
// VATSCamera::ActorLookCameraState::~ActorLookCameraState   vatscamerastates.cpp:374
namespace f4m_14083f8b0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class StateArray_14083f8b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~StateArray_14083f8b0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct HandleRefObject_14083f8b0
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class TargetObject_14083f8b0
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject_14083f8b0 handleRef;     // 0x20
};

namespace VATSCamera
{

// src: RTTI (class names)
class BaseState
{
public:
    virtual ~BaseState() throw() {}

    StateArray_14083f8b0 array;     // 0x08
};

class ActorLookCameraState : public BaseState
{
public:
    virtual ~ActorLookCameraState() throw();

    char pad20[0x70 - 0x20];
    TargetObject_14083f8b0* target; // 0x70
};

// Destructor: releases the target reference, then runs the base destructor.
ActorLookCameraState::~ActorLookCameraState() throw()
{
    TargetObject_14083f8b0* t = target;
    if (t)
    {
        HandleRefObject_14083f8b0* h = &t->handleRef;
        if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
            h->DeleteThis();
    }
}

}
}   // namespace f4m_14083f8b0

// @f4 0x14083f920
// VATSCamera::ActorLookCameraState::Activate   vatscamerastates.cpp:379
namespace f4m_14083f930 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The handle-managed part of a reference: the low 10 bits of its count are the references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if ((uiNewRefCount & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
};

class VATSCamera
{
public:
    struct StateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseState
    {
    public:
        virtual ~BaseState();

        void* pCamera;
        unsigned int eStateID;
    };

    class ActorLookCameraState : public BaseState
    {
    public:
        struct Data
        {
            const NiPointer<Actor>& spActor;
            const StateOutput& State;
        };

        void Activate(const Data& arData);

        StateOutput SavedOutput;
        NiPoint3 ActorEuler;
        NiPointer<Actor> spActor;
    };
};

// src: PC_PDB_2019 0x14083f930
void VATSCamera::ActorLookCameraState::Activate(const Data& arData)
{
    spActor = arData.spActor;
    SavedOutput = arData.State;
}
}   // namespace f4m_14083f930

// @f4 0x14083fd00
// <lambda_0a09fba7e12f66b7278c5361cb642f65>::operator()   vatscamerastates.cpp:243
namespace f4m_14083fd10 {
// Object whose first member is the value handed to the callback.
struct CallbackSource {
    void* value;
};

// Interface invoked through the vtable's first slot.
struct Invokable {
    virtual void invoke(void* value) = 0;
};

int lambda_0a09fba7_op_call(CallbackSource* source, Invokable* target)
{
    target->invoke(source->value);
    return true;
}
}   // namespace f4m_14083fd10

// @f4 0x1408403c0
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::ForEach<<lambda_0a09fba7e12f66b7278c5361cb642f65> >   bstarray.h:700
namespace f4m_1408403d0 {
class Element;

class Target
{
public:
    virtual void unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach(Element** source);

    Target** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach(Element** source)
{
    Target** current = count == 0 ? 0 : items;
    Target** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        Target* item = *current;
        Element* element = *source;
        item->unknown000(element);
    }
    return 1;
}
}   // namespace f4m_1408403d0

// @f4 0x1408405d0
// VATSCamera::BaseState::BaseState
namespace f4m_1408405e0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace VATSCamera {
// The base of the VATS camera states.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseState {
public:
    BaseState();
    virtual ~BaseState();

    BSTArray targets;
};

// src: modding community (Buffout 4 PDB)
BaseState::BaseState()
{
}
}
}   // namespace f4m_1408405e0

// @f4 0x1408406b0
// VATSCamera::ActorLookCameraState::`scalar deleting destructor'
namespace f4m_1408406c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void VATSCamera_ActorLookCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSCamera_ActorLookCameraState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    VATSCamera_ActorLookCameraState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408406c0

// @f4 0x140840710
// VATSCamera::BaseState::`scalar deleting destructor'
namespace f4m_140840720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d08128[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* VATSCamera_BaseState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d08128;
    if ((&apArg1->m8)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8, apArg2);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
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
}   // namespace f4m_140840720

// @f4 0x1408407a0
// VATSCamera::LookAtCameraState::`scalar deleting destructor'
namespace f4m_1408407b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void VATSCamera_LookAtCameraState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VATSCamera_LookAtCameraState_scalar_deleting_destructor(void* object, uint32_t flags)
{
    VATSCamera_LookAtCameraState_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408407b0

// @f4 0x140840800
// VATSCamera::StationaryCameraState::`scalar deleting destructor'
namespace f4m_140840810 {
extern "C" {
    void BSTArrayBase_dtor(void* base);
    void BSTArrayHeapAllocator_dtor(void* allocator);
    void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
    extern uint64_t DAT_1438cc980;
    extern int DAT_1438cce00;
    extern void* DAT_142d08128[];
}

struct ItemArray_140840810 : BSTArrayHeapAllocator {
    BSTArrayBase items;                 

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct CameraState_140840810 {
    void* vtable;                       
    ItemArray_140840810 items;          
};

CameraState_140840810* VATSCamera_StationaryCameraState_scalar_deleting_destructor(CameraState_140840810* object, int flags)
{
    object->vtable = DAT_142d08128;
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140840810

// @f4 0x1408408e0
// VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring,VATSCamera::ModFuncSpringData<float> >::Call   vatscamerastates.h:124
namespace f4m_1408408f0 {
// Spring state of the FOV modifier: the current value and the target it is driven toward.
struct FOVSpringState {
    float current;
    float unknown4;
    float unknown8;
    float target;
};

// The modifier holds its spring state through a pointer at +8.
struct FOVSpringModifier {
    void* vtable;
    FOVSpringState* spring;
};

// The object whose field receives the spring output.
struct FOVSpringOutput {
    char unknown[0x3c];
    float value;
};

void BSSpring_SpringState_Simulate(FOVSpringState* spring, float target, float* out);

// Advances the spring toward its target and copies the current value into the output field.
void VATSCamera_Modifier_Call_2(FOVSpringModifier* self, FOVSpringOutput* output) {
    FOVSpringState* spring = self->spring;
    BSSpring_SpringState_Simulate(spring, spring->target, &output->value);
    output->value = spring->current;
}
}   // namespace f4m_1408408f0

// @f4 0x140840950
// VATSCamera::Modifier<VATSCamera::ModFuncStateCopy,VATSCamera::StateOutput>::Call   vatscamerastates.h:124
namespace f4m_140840960 {
// addr: 0x140840960
// src: public symbol VATSCamera Modifier ModFuncStateCopy StateOutput Call, PC_PDB_2019 0x140840960

namespace VATSCamera
{
    struct NiPoint4_140840960
    {
        float x;
        float y;
        float z;
        float w;

        NiPoint4_140840960& operator=(const NiPoint4_140840960& arOther)
        {
            float fX = arOther.x;
            float fW = arOther.w;
            float fZ = arOther.z;
            float fY = arOther.y;
            x = fX;
            y = fY;
            z = fZ;
            w = fW;
            return *this;
        }
    };

    struct NiMatrix3_140840960
    {
        NiPoint4_140840960 entry[3];
    };

    struct NiPoint3_140840960
    {
        float x;
        float y;
        float z;
    };

    struct StateOutput_140840960
    {
        NiMatrix3_140840960 Rotation;
        NiPoint3_140840960 Translation;
        float fFOV;
    };

    struct ModFuncStateCopy_140840960
    {
    };

    class ModifierBase_140840960
    {
    public:
        virtual ~ModifierBase_140840960();
    };

    template <typename T, typename U>
    class Modifier_140840960 : public ModifierBase_140840960
    {
    public:
        U& rData;

        virtual void VATSCamera_Modifier_Call_6(U& arOutput);
    };

    void Modifier_140840960<ModFuncStateCopy_140840960, StateOutput_140840960>::VATSCamera_Modifier_Call_6(StateOutput_140840960& arOutput)
    {
        arOutput = rData;
    }
}
}   // namespace f4m_140840960
