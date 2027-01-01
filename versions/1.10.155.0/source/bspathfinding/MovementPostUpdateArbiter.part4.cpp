#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1425391c0
// IMovementQueryDeltas::~IMovementQueryDeltas   movementpostupdatearbiter.cpp:37
namespace f4m_1425391d0 {
struct DispatchObject1425391d0 { const void* dispatch; };
extern const char DAT_143033358[];
void IMovementInterface_dtor(DispatchObject1425391d0* self);

void IMovementQueryDeltas_dtor(DispatchObject1425391d0* self)
{
    self->dispatch = DAT_143033358;
    IMovementInterface_dtor(self);
}
}   // namespace f4m_1425391d0

// @f4 0x1425391e0
// IMovementDeltaStore::~IMovementDeltaStore   movementpostupdatearbiter.cpp:40
namespace f4m_1425391f0 {
struct DispatchObject1425391f0 { const void* dispatch; };
extern const char DAT_143033388[];
void IMovementInterface_dtor(DispatchObject1425391f0* self);

void IMovementDeltaStore_dtor(DispatchObject1425391f0* self)
{
    self->dispatch = DAT_143033388;
    IMovementInterface_dtor(self);
}
}   // namespace f4m_1425391f0

// @f4 0x142539200
// MovementPostUpdateArbiter::MovementPostUpdateArbiter   movementpostupdatearbiter.cpp:48
namespace f4m_142539210 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class MovementArbiter_FUN_14253a2b0
{
public:
    MovementArbiter_FUN_14253a2b0() throw();
    virtual void Dummy0();

    char pad08[0x18 - 0x8];
};

class __declspec(novtable) MovementArbiter : public MovementArbiter_FUN_14253a2b0
{
public:
    MovementArbiter() throw() {}
    virtual void Dummy1();
};

class __declspec(novtable) IMovementQueryDeltas
{
public:
    virtual void Dummy2();
};

class __declspec(novtable) IMovementDeltaStore
{
public:
    virtual void Dummy3();
};

struct DeltaState_FUN_142539d90
{
    DeltaState_FUN_142539d90() throw();

    char pad00[0x60];
};

struct Vec3_142539210
{
    Vec3_142539210() throw() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class MovementPostUpdateArbiter : public MovementArbiter, public IMovementQueryDeltas, public IMovementDeltaStore
{
public:
    MovementPostUpdateArbiter() throw();
    virtual void Dummy4();

    char pad28[0x30 - 0x28];
    DeltaState_FUN_142539d90 deltas;    // 0x30
    Vec3_142539210 vec;                 // 0x90
    uint8_t flag;                       // 0x9c
    char pad9d[3];
    uint64_t extra;                     // 0xa0
};

MovementPostUpdateArbiter::MovementPostUpdateArbiter() throw()
{
    flag = 0;
    extra = 0;
}
}   // namespace f4m_142539210

// @f4 0x142539290
// MovementPostUpdateArbiter::~MovementPostUpdateArbiter   movementpostupdatearbiter.cpp:54
namespace f4m_1425392a0 {
// Target vftable and the subobject vtables used during teardown.  src: RTTI / vtable layout
extern "C" {
extern char DAT_1430333a8[];
extern char DAT_143033440[];
extern char DAT_143033470[];
extern char DAT_143033358[];
extern char DAT_143033388[];
extern char IMovementQueryDeltas_TypeString[];
extern char IMovementDeltaStore_TypeString[];
void IMovementInterface_dtor(void* obj);
void MovementArbiter_dtor(void* obj);
}

struct VTable {
    void* slots[4];
    void (*invoke)(void* self, void* arg);
};

struct Polymorphic {
    VTable* vtable;
};

struct Arbiter {
    VTable* vtable;                 // 0x00
    char reserved0[0x10];           // 0x08
    Polymorphic query;              // 0x18
    Polymorphic store;              // 0x20
    char reserved1[0x78];           // 0x28
    Polymorphic* observer;          // 0xa0
};

// MovementPostUpdateArbiter teardown: release the observer, destroy the two interface subobjects, then the base.
// src: RTTI (??_R0?AVMovementPostUpdateArbiter@@@8) and the vtable it owns
void MovementPostUpdateArbiter_teardown(Arbiter* self) {
    self->vtable = (VTable*)DAT_1430333a8;
    self->query.vtable = (VTable*)DAT_143033440;
    self->store.vtable = (VTable*)DAT_143033470;

    if (self->observer) {
        Polymorphic* observer = self->observer;
        observer->vtable->invoke(observer, IMovementQueryDeltas_TypeString);
        observer = self->observer;
        observer->vtable->invoke(observer, IMovementDeltaStore_TypeString);
        self->observer = NULL;
    }

    self->store.vtable = (VTable*)DAT_143033388;
    IMovementInterface_dtor(&self->store);
    self->query.vtable = (VTable*)DAT_143033358;
    IMovementInterface_dtor(&self->query);

    MovementArbiter_dtor(self);
}
}   // namespace f4m_1425392a0

// @f4 0x142539340
// MovementPostUpdateArbiter::GetPipelineStage   movementpostupdatearbiter.cpp:64
namespace f4m_142539350 {
extern int DAT_146594b30;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPostUpdateArbiter_GetPipelineStage()
{
    if ((DAT_146594b30 & 1) == 0)
    {
        DAT_146594b30 = DAT_146594b30 | 1;
        BSFixedString_ctor(typeString_f, "Post Update Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142539350

// @f4 0x1425393a0
// MovementPostUpdateArbiter::GetArbiterType   movementpostupdatearbiter.cpp:75
namespace f4m_1425393b0 {
extern int DAT_146594b30;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPostUpdateArbiter_GetArbiterType()
{
    if ((DAT_146594b30 & 1) == 0)
    {
        DAT_146594b30 = DAT_146594b30 | 1;
        BSFixedString_ctor(typeString_f, "Post Update Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1425393b0

// @f4 0x142539400
// MovementPostUpdateArbiter::QClassArbiterType   movementpostupdatearbiter.cpp:85
namespace f4m_142539410 {
extern int DAT_146594b30;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPostUpdateArbiter_QClassArbiterType()
{
    if ((DAT_146594b30 & 1) == 0)
    {
        DAT_146594b30 = DAT_146594b30 | 1;
        BSFixedString_ctor(typeString_f, "Post Update Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142539410

// @f4 0x142539460
// MovementPostUpdateArbiter::GetArbiterSaveType   movementpostupdatearbiter.cpp:94
namespace f4m_142539470 {
// Virtual slot 3: the arbiter's stage index.
unsigned char MovementPostUpdateArbiter_GetArbiterSaveType()
{
    return 3;
}
}   // namespace f4m_142539470

// @f4 0x142539470
// MovementPostUpdateArbiter::QClassArbiterSaveType   movementpostupdatearbiter.cpp:102
namespace f4m_142539480 {
// Returns a small constant stage index.
unsigned char MovementPostUpdateArbiter_QClassArbiterSaveType()
{
    return 3;
}
}   // namespace f4m_142539480

// @f4 0x142539480
// MovementPostUpdateArbiter::RegisterWithController   movementpostupdatearbiter.cpp:110
namespace f4m_142539490 {
class MovementPostUpdateArbiter;

extern const void* IMovementQueryDeltas_TypeString;  // an interface id
extern const void* IMovementDeltaStore_TypeString;  // an interface id

struct Registry_142539490 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPostUpdateArbiter's vtable); the function's name is not known. Keeps the registry at +0xA0 and asks it
// for its two interfaces, stored at +0x18 and +0x20.
void MovementPostUpdateArbiter_RegisterWithController(MovementPostUpdateArbiter* object, Registry_142539490* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142539490**>(bytes + 0xA0) = registry;
    registry->Find(&IMovementQueryDeltas_TypeString, bytes + 0x18);
    (*reinterpret_cast<Registry_142539490**>(bytes + 0xA0))->Find(&IMovementDeltaStore_TypeString, bytes + 0x20);
}
}   // namespace f4m_142539490

// @f4 0x1425394d0
// MovementPostUpdateArbiter::UnregisterWithController   movementpostupdatearbiter.cpp:127
namespace f4m_1425394e0 {
class MovementPostUpdateArbiter;

extern const void* IMovementQueryDeltas_TypeString;  // an interface id
extern const void* IMovementDeltaStore_TypeString;  // an interface id

struct Registry_1425394e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPostUpdateArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0xA0 and forgets the registry.
void MovementPostUpdateArbiter_UnregisterWithController(MovementPostUpdateArbiter* object)
{
    Registry_1425394e0*& registry = *reinterpret_cast<Registry_1425394e0**>(reinterpret_cast<char*>(object) + 0xA0);
    if (registry) {
        registry->Remove(&IMovementQueryDeltas_TypeString);
        registry->Remove(&IMovementDeltaStore_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_1425394e0

// @f4 0x142539520
// MovementPostUpdateArbiter::Init   movementpostupdatearbiter.cpp:146
namespace f4m_142539530 {
// Polymorphic helper held by the arbiter; the two calls below are virtual slots 3 and 4.
struct PostUpdateHelper {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void collect(void* out) = 0;
    virtual void finish(void* out) = 0;
};

struct MovementPostUpdateArbiter {
    char reserved0[0x10];
    PostUpdateHelper* helper;
    char reserved1[0x58];
    char collected[0xC];
    char finished[0x4];
};

void MovementPostUpdateArbiter_Init(MovementPostUpdateArbiter* self) {
    self->helper->collect(&self->collected);
    return self->helper->finish(&self->finished);
}
}   // namespace f4m_142539530

// @f4 0x142539560
// MovementPostUpdateArbiter::UpdateSmallDelta   movementpostupdatearbiter.cpp:157
namespace f4m_142539570 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x18];
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0xc];
    int m60; // +0x60
    uint8_t pad64[0xc];
    unsigned char m70; // +0x70
    uint8_t pad71[0xb];
    unsigned char m7c; // +0x7c
    uint8_t pad7d[0xb];
    int m88; // +0x88
    uint8_t pad8c[0x10];
    unsigned char m9c; // +0x9c
};

struct Object2
{
    uint8_t pad0[0xf0];
    __m128 mf0; // +0xf0
    __m128 m100; // +0x100
    int m110; // +0x110
    uint8_t pad114[0xc];
    int m120; // +0x120
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
    virtual void vf4(void*);
};

void MovementPostUpdateArbiter_UpdateSmallDelta(Object* apArg1, Object2* apArg2)
{
    apArg1->m9c = 0;
    _mm_store_ps((float*)&apArg1->m30, _mm_load_ps((const float*)&apArg2->mf0));
    _mm_store_ps((float*)&apArg1->m40, _mm_load_ps((const float*)&apArg2->m100));
    apArg1->m50 = apArg2->m110;
    apArg1->m60 = apArg2->m120;
    apArg1->m10->vf3(&apArg1->m70);
    apArg1->m10->vf4(&apArg1->m7c);
    apArg1->m88 = apArg2->m120;
}
}   // namespace f4m_142539570

// @f4 0x1425395e0
// MovementPostUpdateArbiter::UpdateLargeDelta   movementpostupdatearbiter.cpp:173
namespace f4m_1425395f0 {
struct Point3
{
    float x;
    float y;
    float z;

    void CopyFrom(const Point3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct MovementSource
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void GetPosition(Point3& position);
    virtual void GetRotation(Point3& rotation);
};

extern Point3 NiPoint3_ZERO;

struct MovementPostUpdateArbiter
{
    void* dispatch;
    void* owner;
    MovementSource* source;
    std::aligned_storage<0x18, 8>::type arbitrationState;
    Point3 pendingPosition;
    float pendingPositionWeight;
    Point3 pendingRotation;
    float pendingRotationWeight;
    float positionBlend;
    std::aligned_storage<0xc, 4>::type positionBlendState;
    float rotationBlend;
    std::aligned_storage<0xc, 4>::type rotationBlendState;
    Point3 position;
    Point3 rotation;
    uint32_t updateId;
    std::aligned_storage<0x10, 4>::type updateState;
    bool pendingUpdate;

    void MovementPostUpdateArbiter_UpdateLargeDelta(const uint32_t& id);
};

void MovementPostUpdateArbiter::MovementPostUpdateArbiter_UpdateLargeDelta(const uint32_t& id)
{
    pendingPosition.CopyFrom(NiPoint3_ZERO);
    pendingRotation.CopyFrom(NiPoint3_ZERO);
    positionBlend = 0.0f;
    rotationBlend = 0.0f;
    pendingUpdate = false;
    source->GetPosition(position);
    source->GetRotation(rotation);
    updateId = id;
}
}   // namespace f4m_1425395f0

// @f4 0x142539690
// MovementPostUpdateArbiter::SaveGame   movementpostupdatearbiter.cpp:189
namespace f4m_1425396a0 {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	float f34;
	float f38;
	char pad3c[0x4];
	float f40;
	float f44;
	float f48;
	char pad4c[0x4];
	float f50;
	char pad54[0x1c];
	float f70;
	float f74;
	float f78;
	float f7c;
	float f80;
	float f84;
	float f88;
	char pad8c[0x4];
	float f90;
	float f94;
	float f98;
	unsigned char u9c;
};

class Arg1
{

public:
	virtual void V0();
	virtual unsigned __int64 V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual unsigned __int64 V10(unsigned int);
};



void MovementPostUpdateArbiter_SaveGame(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f7c);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f88);
	unsigned __int64 r14 = apArg1->V10(apThis->u9c);
	unsigned __int64 v0;
	v0 = r14;
	if (apThis->u9c)
	{
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f94);
	unsigned __int64 r17 = apArg1->V1(apThis->f98);
	v0 = r17;
	}
}
}   // namespace f4m_1425396a0

// @f4 0x1425397d0
// MovementPostUpdateArbiter::LoadGame   movementpostupdatearbiter.cpp:205
namespace f4m_1425397e0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }
};
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float&);
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void ReadFlag(bool&);
    void ReadPoint(NiPoint3& p) { Read(p.x); Read(p.y); Read(p.z); }
};
struct __declspec(align(16)) MovementVector { NiPoint3 value; };
class MovementPostUpdateArbiter {
public:
    virtual void LoadGame(BSPathingStreamRead&);
    char movementInterfaces[40];
    struct StateData {
        MovementVector delta, angle;
        float time;
        char stateInfo[28];
        NiPoint3 previousDelta;
        float previousTime;
        NiPoint3 previousAngle;
    } State;
    NiPoint3 LastDeltaRequested;
    bool bLastDeltaRequestedStored;
};
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1425397e0
void MovementPostUpdateArbiter::LoadGame(BSPathingStreamRead& arStream) {
    arStream.ReadPoint(State.delta.value);
    arStream.Read(State.time);
    arStream.ReadPoint(State.angle.value);
    arStream.ReadPoint(State.previousDelta);
    arStream.Read(State.previousTime);
    arStream.ReadPoint(State.previousAngle);
    LastDeltaRequested = NiPoint3_ZERO;
    arStream.ReadFlag(bLastDeltaRequestedStored);
    if (bLastDeltaRequestedStored) arStream.ReadPoint(LastDeltaRequested);
}
}   // namespace f4m_1425397e0

// @f4 0x142539940
// MovementPostUpdateArbiter::GetMovementSpeed   movementpostupdatearbiter.cpp:223
namespace f4m_142539950 {
struct Obj {
    char m_pad[0x38];
    float m_value;
};

float MovementPostUpdateArbiter_GetMovementSpeed(Obj* self) { return self->m_value; }
}   // namespace f4m_142539950

// @f4 0x142539950
// MovementPostUpdateArbiter::GetMovementDirection   movementpostupdatearbiter.cpp:231
namespace f4m_142539960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* MovementPostUpdateArbiter_GetMovementDirection(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_142539960

// @f4 0x142539960
// MovementPostUpdateArbiter::GetRotationSpeed   movementpostupdatearbiter.cpp:239
namespace f4m_142539970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* MovementPostUpdateArbiter_GetRotationSpeed(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_142539970

// @f4 0x142539c20
// MovementPostUpdateArbiter::StoreLastRequestedDelta   movementpostupdatearbiter.cpp:263
namespace f4m_142539c30 {
// src: REASONED copies three fields and sets the accompanying marker.
void CopyThreeDwordsAndSetMarkerAt7C(uint8_t* fields, const uint32_t* source) {
    *reinterpret_cast<uint32_t*>(fields + 112) = source[0];
    *reinterpret_cast<uint32_t*>(fields + 116) = source[1];
    *reinterpret_cast<uint32_t*>(fields + 120) = source[2];
    fields[124] = 1;
}
}   // namespace f4m_142539c30

// @f4 0x142539ce0
// AutoRegisterMovementArbiterCreator<MovementPostUpdateArbiter>::AutoRegisterMovementArbiterCreator<MovementPostUpdateArbiter>   movementarbiter.h:157
namespace f4m_142539cf0 {
// Vtables stored into the object during construction.
extern void* DAT_1430334a8;
extern void* DAT_1430334e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430334a8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430334e8;
    MovementArbiter_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142539cf0

// @f4 0x142539d80
// MovementPostUpdateArbiter::StateData::StateData   movementpostupdatearbiter.h:112
namespace f4m_142539d90 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    uint8_t padc[0x4];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    uint8_t pad24[0xc];
    int m30; // +0x30
    uint8_t pad34[0xc];
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    float m54; // +0x54
    int m58; // +0x58
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* MovementPostUpdateArbiter_StateData_ctor(Object* apArg1)
{
    apArg1->m0 = NiPoint3_ZERO;
    apArg1->m4 = DAT_145c08da4;
    apArg1->m8 = DAT_145c08da8;
    apArg1->m10 = NiPoint3_ZERO;
    apArg1->m14 = DAT_145c08da4;
    (&apArg1->m18)[0] = DAT_145c08da8;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m40 = NiPoint3_ZERO;
    apArg1->m44 = DAT_145c08da4;
    apArg1->m48 = DAT_145c08da8;
    apArg1->m4c = NiPoint3_ZERO;
    apArg1->m50 = DAT_145c08da4;
    apArg1->m54 = DAT_145c08da8;
    (&apArg1->m58)[0] = 0;
    apArg1->m0 = NiPoint3_ZERO;
    apArg1->m4 = DAT_145c08da4;
    apArg1->m8 = DAT_145c08da8;
    apArg1->m10 = NiPoint3_ZERO;
    apArg1->m14 = DAT_145c08da4;
    (&apArg1->m18)[0] = DAT_145c08da8;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    return apArg1;
}
}   // namespace f4m_142539d90

// @f4 0x142539ea0
// AutoRegisterMovementArbiterCreator<MovementPostUpdateArbiter>::~AutoRegisterMovementArbiterCreator<MovementPostUpdateArbiter>
namespace f4m_142539eb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ed88[];
}

void AutoRegisterMovementArbiterCreator_dtor(void* self)
{
    *(void**)self = DAT_14302ed88;
}
}   // namespace f4m_142539eb0

// @f4 0x142539f80
// AutoRegisterMovementArbiterCreator<MovementPostUpdateArbiter>::`scalar deleting destructor'
namespace f4m_142539f90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142539f90

// @f4 0x14253a020
// IMovementDeltaStore::`scalar deleting destructor'
namespace f4m_14253a030 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementDeltaStore, vtable slot 0 is its scalar deleting destructor)
class IMovementDeltaStore
{
public:
	virtual ~IMovementDeltaStore() { IMovementInterface_dtor(this); }

	void* IMovementDeltaStore_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementDeltaStore::IMovementDeltaStore_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementDeltaStore::~IMovementDeltaStore();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253a030

// @f4 0x14253a080
// IMovementQueryDeltas::`scalar deleting destructor'
namespace f4m_14253a090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryDeltas, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryDeltas
{
public:
	virtual ~IMovementQueryDeltas() { IMovementInterface_dtor(this); }

	void* IMovementQueryDeltas_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryDeltas::IMovementQueryDeltas_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryDeltas::~IMovementQueryDeltas();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253a090

// @f4 0x14253a0e0
// MovementPostUpdateArbiter::`scalar deleting destructor'
namespace f4m_14253a0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPostUpdateArbiter_dtor(void*, int);

void* MovementPostUpdateArbiter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementPostUpdateArbiter_dtor(apArg1, apArg2);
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
}   // namespace f4m_14253a0f0

// @f4 0x142b3c8b0
// `dynamic initializer for 'IMovementDeltaStore::TypeString''   movementpostupdatearbiter.cpp:41
namespace f4m_142b3c8c0 {
class BSFixedString;

extern BSFixedString IMovementDeltaStore_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementDeltaStoreFixedString()
{
    BSFixedString_ctor(&IMovementDeltaStore_TypeString, "IMovementDeltaStore");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3c8c0

// @f4 0x142b3c8e0
// `dynamic initializer for 'IMovementQueryDeltas::TypeString''   movementpostupdatearbiter.cpp:38
namespace f4m_142b3c8f0 {
class BSFixedString;

extern BSFixedString IMovementQueryDeltas_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString_2();
extern int atexit_f(void (*cleanup)());

void init_TypeString()
{
    BSFixedString_ctor(&IMovementQueryDeltas_TypeString, "IMovementQueryDeltas");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_142b3c8f0

// @f4 0x142b3ca70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3ca80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3ca80

// @f4 0x142b3ca90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3caa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3caa0

// @f4 0x142b3cab0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3cac0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3cac0

// @f4 0x142c03240
// `dynamic atexit destructor for 'IMovementDeltaStore::TypeString''
namespace f4m_142c03250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementDeltaStore_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementDeltaStore_TypeString); }
}   // namespace f4m_142c03250

// @f4 0x142c03250
// `dynamic atexit destructor for 'IMovementQueryDeltas::TypeString''
namespace f4m_142c03260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryDeltas_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementQueryDeltas_TypeString); }
}   // namespace f4m_142c03260

// @f4 0x142c03260
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPostUpdateArbiter''
namespace f4m_142c03270 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594b10;

void destroy_autoRegisterMovementPostUpdateArbiter()
{
    DAT_146594b10 = &DAT_14302ed88;
}
}   // namespace f4m_142c03270

// @f4 0x142c03270
// `MovementPostUpdateArbiter::QClassArbiterType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassArbiterType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03280
