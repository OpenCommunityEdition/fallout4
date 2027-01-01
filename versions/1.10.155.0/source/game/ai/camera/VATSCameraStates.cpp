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

// @f4 0x14083e3f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14083e400 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083e400

// @f4 0x14083e440
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14083e450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14083e450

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

// @f4 0x14083e930
// VATSCamera::ModFuncLookAtEuler::Execute   vatscamerastates.cpp:168
namespace f4m_14083e940 {
struct NiMatrix3 {
    char pad00[0x30];
};

namespace VATSCamera {
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    struct ModFuncLookAtEuler {
        static void Execute(StateOutput& arOutput, const NiPoint3& arInput);
    };
}

struct MovingActor14083e940 {
    char pad00[0xd0];
    float x;
    float y;
    float z;
};

void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* matrix, float x, float y, float z);
bool Actor_IsOnMovingObject(MovingActor14083e940* actor, bool check);
void PlayerCamera_Get1stPersonCameraPosition(void* camera, NiPoint3* out);

extern MovingActor14083e940* pPlayer;
extern void* DAT_1458ceb28;

// src: PC_PDB_2019 0x14083e940
void VATSCamera::ModFuncLookAtEuler::Execute(StateOutput& arOutput, const NiPoint3& arInput)
{
    NiMatrix3* output = &arOutput.Rotation;
    NiMatrix3_FromEulerAnglesZXY(output, arInput.z, arInput.x, arInput.y);
    if (Actor_IsOnMovingObject(pPlayer, false)) {
        PlayerCamera_Get1stPersonCameraPosition(DAT_1458ceb28, (NiPoint3*)((uint8_t*)output + 0x30));
        MovingActor14083e940* actor = pPlayer;
        NiPoint3* translation = (NiPoint3*)((uint8_t*)output + 0x30);
        translation->x = translation->x + actor->x;
        translation->y = translation->y + actor->y;
        translation->z = translation->z + actor->z;
    }
}
}   // namespace f4m_14083e940

// @f4 0x14083e9c0
// VATSCamera::ModFuncInputLookAt::Execute   vatscamerastates.cpp:180
namespace f4m_14083e9d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class NiPoint2
{
public:
    float unknown000;
    float unknown004;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float&, float&, float&) const;
    void FromEulerAnglesZXY(float, float, float);
};

struct VATSCamera_StateOutput
{
    NiMatrix3 matrix;
};

void VATSCamera_ModFuncInputLookAt_Execute(VATSCamera_StateOutput& arOutput, const NiPoint2& arInput)
{
    NiPoint3 currentEuler;
    arOutput.matrix.ToEulerAnglesZYX(currentEuler.z, currentEuler.y, currentEuler.x);
    currentEuler.x -= arInput.unknown004;
    currentEuler.z += arInput.unknown000;
    arOutput.matrix.FromEulerAnglesZXY(currentEuler.z, currentEuler.x, currentEuler.y);
}
}   // namespace f4m_14083e9d0

// @f4 0x14083ea60
// VATSCamera::ModFuncFOVSpring::Execute   vatscamerastates.cpp:201
namespace f4m_14083ea70 {
struct DampedPosition
{
    float position;
    float velocity;
    float stiffness;
    float timeStep;
};

struct PositionController
{
    uint8_t controllerState[0x3c];
    float position;
};

void BSSpring_SpringState_Simulate(DampedPosition* spring, float timeStep, const float* target);

void VATSCamera_ModFuncFOVSpring_Execute(PositionController* controller, DampedPosition* spring)
{
    float& position = controller->position;
    BSSpring_SpringState_Simulate(spring, spring->timeStep, &position);
    memcpy(&position, &spring->position, sizeof(position));
}
}   // namespace f4m_14083ea70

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

// @f4 0x14083ec30
// VATSCamera::BaseState::PreUpdate   vatscamerastates.cpp:237
namespace f4m_14083ec40 {
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_PreUpdate()
{
}
}   // namespace f4m_14083ec40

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

// @f4 0x14083eca0
// VATSCamera::BaseState::PostUpdate   vatscamerastates.cpp:247
namespace f4m_14083ecb0 {
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_PostUpdate()
{
}
}   // namespace f4m_14083ecb0

// @f4 0x14083ecb0
// VATSCamera::BaseState::Deactivate   vatscamerastates.cpp:250
namespace f4m_14083ecc0 {
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_Deactivate()
{
}
}   // namespace f4m_14083ecc0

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

// @f4 0x14083eef0
// VATSCamera::LookAtCameraState::Data::~Data   vatscamerastates.cpp:280
namespace f4m_14083ef00 {
// The handle-refcount base of a reference.  src: reasoned name
class BSHandleRefObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A scene-graph object, released through its own refcount.  src: reasoned name
class NiAVObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A placed reference; its handle-refcount base sits at +0x20.  src: reasoned name
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    BSHandleRefObject m_handleRef;  // +0x20
};

class VATSCamera {
public:
    class LookAtCameraState {
    public:
        // The look-at state's targets.  src: PC_PDB_2019 0x14083ef00
        struct Data {
            TESObjectREFR* m_pRefr;    // +0x00
            NiAVObject* m_pObj;        // +0x08
            const void* m_state;       // +0x10
            ~Data();
        };
    };
};

// Releases both targets.
VATSCamera::LookAtCameraState::Data::~Data()
{
    NiAVObject* pObj = m_pObj;
    if (pObj)
    {
        long refs = _InterlockedDecrement(&pObj->m_uiRefCount);
        if (refs == 0)
            pObj->DeleteThis();
    }

    TESObjectREFR* pRefr = m_pRefr;
    if (pRefr)
    {
        BSHandleRefObject* pRef = &pRefr->m_handleRef;
        long refs = _InterlockedDecrement(&pRef->m_uiRefCount);
        if ((refs & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace f4m_14083ef00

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

// @f4 0x14083fa10
// VATSCamera::ActorLookCameraState::PreUpdate   vatscamerastates.cpp:386
namespace f4m_14083fa20 {
class CameraActor {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float LookPitch();
};

struct ActorLookCameraState {
    char base[0x60];
    float heading;
    char reserved[4];
    float pitch;
    CameraActor* actor;
};

extern float Actor_GetLooking(CameraActor*);

void VATSCamera_ActorLookCameraState_PreUpdate(ActorLookCameraState* state)
{
    state->pitch = state->actor->LookPitch();
    state->heading = Actor_GetLooking(state->actor);
}
}   // namespace f4m_14083fa20

// @f4 0x14083fa60
// <lambda_d690fc33b1c8b83878037949cd7f165f>::operator()   aiprocess.h:1380
namespace f4m_14083fa70 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_d690fc33_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_14083fa70

// @f4 0x14083fa90
// <lambda_a233cf686758bc811ec592ed92be1ab2>::operator()   aiprocess.h:1395
namespace f4m_14083faa0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_a233cf68_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_14083faa0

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

// @f4 0x14083fd40
// <lambda_d4a0b0e0bb418b189cafac7363774b39>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14083fd50 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_d4a0b0e0_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083fd50

// @f4 0x14083fdc0
// <lambda_6dbd5aa8266a08331477206f0ed6b53a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14083fdd0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_6dbd5aa8_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083fdd0

// @f4 0x14083fe50
// <lambda_c83b68904c2eede8b36c34b74fb881bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14083fe60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c83b6890_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14083fe60

// @f4 0x14083fe70
// <lambda_c83b68904c2eede8b36c34b74fb881bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14083fe80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c83b6890(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14083fe80

// @f4 0x14083fec0
// <lambda_537940fcd04444a850689074331d1c1b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14083fed0 {
struct ResourceQueue;
struct ResourceManager;

struct ResourceEntry
{
    void* resource;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

extern ResourceManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(ResourceQueue* queue, ResourceEntry* entry);

bool lambda_537940fc_op_call(void*, ResourceEntry* const* handle)
{
    ResourceEntry* entry = *handle;
    ResourceManager* manager = DAT_1438ccfd0;
    const uint32_t state = entry->flags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        ResourceQueue* queue = reinterpret_cast<ResourceQueue*>(
            reinterpret_cast<unsigned char*>(manager) + 0x100);
        BSResource_EntryDBBase_ForceLoadEntry_2(queue, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace f4m_14083fed0

// @f4 0x14083ff10
// <lambda_537940fcd04444a850689074331d1c1b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14083ff20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_537940fc(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14083ff20

// @f4 0x14083ffb0
// <lambda_45775258c58c3e2c66754637e18e1144>::operator()   aiprocess.h:1441
namespace f4m_14083ffc0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_45775258_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14083ffc0

// @f4 0x14083fff0
// <lambda_6872bdec13f5307dd3a5fd6719d9c936>::operator()   aiprocess.h:1453
namespace f4m_140840000 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_6872bdec_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_140840000

// @f4 0x140840030
// <lambda_87a5a5aa28cf211d3040f6036ad1b1ec>::operator()   aiprocess.h:1441
namespace f4m_140840040 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_87a5a5aa_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140840040

// @f4 0x140840060
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring,VATSCamera::ModFuncSpringData<NiPoint3> > *>   bstarray.inl:629
namespace f4m_140840070 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840070

// @f4 0x1408400c0
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring,VATSCamera::ModFuncSpringData<float> > *>   bstarray.inl:629
namespace f4m_1408400d0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1408400d0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_4(PointerArray_1408400d0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1408400d0

// @f4 0x140840120
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler,NiPoint3> *>   bstarray.inl:629
namespace f4m_140840130 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140840130 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_5(PointerArray_140840130* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840130

// @f4 0x140840180
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject,NiPointer<NiAVObject> > *>   bstarray.inl:629
namespace f4m_140840190 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140840190 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_6(PointerArray_140840190* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840190

// @f4 0x1408401e0
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr,VATSCamera::ModFuncLookAtRefr::Data> *>   bstarray.inl:629
namespace f4m_1408401f0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1408401f0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_7(PointerArray_1408401f0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1408401f0

// @f4 0x140840240
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncStateCopy,VATSCamera::StateOutput> *>   bstarray.inl:629
namespace f4m_140840250 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140840250 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_8(PointerArray_140840250* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840250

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

// @f4 0x140840450
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140840460 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140840460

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

// @f4 0x140840620
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::~BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140840630 {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSCamera_ModifierBasePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140840630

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

// @f4 0x140840890
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1408408a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408408a0

// @f4 0x1408408d0
// VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring,VATSCamera::ModFuncSpringData<NiPoint3> >::Call   vatscamerastates.h:124
namespace f4m_1408408e0 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncEulerAngleSpring_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncEulerAngleSpring_Execute(a, self->m_v); }
}   // namespace f4m_1408408e0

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

// @f4 0x140840920
// VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler,NiPoint3>::Call   vatscamerastates.h:124
namespace f4m_140840930 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtEuler_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_3(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncLookAtEuler_Execute(a, self->m_v); }
}   // namespace f4m_140840930

// @f4 0x140840930
// VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject,NiPointer<NiAVObject> >::Call   vatscamerastates.h:124
namespace f4m_140840940 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtObject_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_4(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncLookAtObject_Execute(a, self->m_v); }
}   // namespace f4m_140840940

// @f4 0x140840940
// VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr,VATSCamera::ModFuncLookAtRefr::Data>::Call   vatscamerastates.h:124
namespace f4m_140840950 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtRefr_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_5(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncLookAtRefr_Execute(a, self->m_v); }
}   // namespace f4m_140840950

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

// @f4 0x1408409f0
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140840a00 {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSCamera_ModifierBasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140840a00

// @f4 0x140840a50
// BSTArray<VATSCamera::ModifierBase *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140840a60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140840a60

// @f4 0x142a6f710
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6f720 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a6f720

// @f4 0x142a6f740
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6f750 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6f750

// @f4 0x142a6f750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6f760 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a6f760

// @f4 0x142a6f760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6f770 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6f770

// @f4 0x142a6f770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a6f780 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6f780

// @f4 0x142a6f780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6f790 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6f790

// @f4 0x142a6f790
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6f7a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6f7a0

// @f4 0x142a6f7b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6f7c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6f7c0

// @f4 0x142a6f7d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6f7e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6f7e0

// @f4 0x142a6f7e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6f7f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6f7f0

// @f4 0x142a6f800
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6f810 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6f810

// @f4 0x142a6f820
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a6f830 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a6f830

// @f4 0x142a6f840
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6f850 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6f850

// @f4 0x142a6f860
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6f870 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    const float currentValue = DEG_1_f;
    fSmallAngleSpeedS_f = currentValue;
}
}   // namespace f4m_142a6f870

// @f4 0x142a6fb20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6fb30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a592a4;
extern float DAT_145a592a8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a592a4 = fBS2HkScaleSC_f;
    DAT_145a592a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6fb30

// @f4 0x142a6fb50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6fb60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a59294;
extern float DAT_145a59298;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a59294 = fHk2BSScaleSC;
    DAT_145a59298 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6fb60

// @f4 0x142bc4080
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc4090 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc4090() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc4090

// @f4 0x142bc40e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc40f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc40f0

// @f4 0x142bc40f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc4100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc4100

// @f4 0x142bc4100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc4110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc4110

// @f4 0x142bc4110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc4120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc4120
