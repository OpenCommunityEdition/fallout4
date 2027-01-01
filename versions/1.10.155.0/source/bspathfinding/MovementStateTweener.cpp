#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "IMovementInterface.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include "IMovementState.h"
#include "BSFixedString.h"
#include <locale>
#include <new>

// @f4 0x14254d680
// MovementStateTweener::MovementStateTweener   movementstatetweener.cpp:33
namespace f4m_14254d690 {
// MovementStateTweener: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateTweener {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementStateTweener and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const DAT_1430351e8[];
extern const void* const DAT_143035268[];
// base-class constructor
void MovementAgent_ctor(MovementStateTweener* object);

// src: RTTI: constructor of MovementStateTweener
MovementStateTweener* ConstructMovementStateTweener(MovementStateTweener* object)
{
    MovementAgent_ctor(object);
    object->vtable = DAT_1430351e8;
    object->interfaceVtable = DAT_143035268;
    object->unk20 = nullptr;
    return object;
}
}   // namespace f4m_14254d690

// @f4 0x14254d6c0
// MovementStateTweener::~MovementStateTweener   movementstatetweener.cpp:38
namespace f4m_14254d6d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_146594ed8;
extern unsigned char DAT_142d3f208[];
extern unsigned char DAT_1430351e8[];
extern unsigned char DAT_143035268[];
extern unsigned char typeString_f[];
void* BSFixedString_ctor(void*, const char*);
void MovementAgent_dtor(Object*);
void* IMovementInterface_dtor(void*);
void* atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void MovementStateTweener_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_1430351e8;
    apArg1->m18 = DAT_143035268;
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594ed8 & 1) == 0)
        {
            DAT_146594ed8 = DAT_146594ed8 | 1;
            BSFixedString_ctor(typeString_f, "Untweened Movement State");
            atexit_f(QClassAgentType_2_destroy_typeString);
        }
        apArg1->m20->vf4(typeString_f);
        apArg1->m20 = 0;
    }
    apArg1->m18 = DAT_142d3f208;
    IMovementInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace f4m_14254d6d0

// @f4 0x14254d760
// MovementStateTweener::GetAgentType   movementstatetweener.cpp:45
namespace f4m_14254d770 {
extern int DAT_146594ed8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementStateTweener_GetAgentType()
{
    if ((DAT_146594ed8 & 1) == 0)
    {
        DAT_146594ed8 = DAT_146594ed8 | 1;
        BSFixedString_ctor(typeString_f, "Untweened Movement State");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14254d770

// @f4 0x14254d7c0
// MovementStateTweener::QClassAgentType   movementstatetweener.cpp:52
namespace f4m_14254d7d0 {
extern int DAT_146594ed8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementStateTweener_QClassAgentType()
{
    if ((DAT_146594ed8 & 1) == 0)
    {
        DAT_146594ed8 = DAT_146594ed8 | 1;
        BSFixedString_ctor(typeString_f, "Untweened Movement State");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14254d7d0

// @f4 0x14254d820
// MovementStateTweener::GetAgentSaveType   movementstatetweener.cpp:60
namespace f4m_14254d830 {
class MovementStateTweener;

bool MovementStateTweener_GetAgentSaveType(const MovementStateTweener*)
{
    return true;
}
}   // namespace f4m_14254d830

// @f4 0x14254d830
// MovementStateTweener::QClassAgentSaveType   movementstatetweener.cpp:67
namespace f4m_14254d840 {
// Always true (a trivial override).
bool MovementStateTweener_QClassAgentSaveType()
{
    return true;
}
}   // namespace f4m_14254d840

// @f4 0x14254d840
// MovementStateTweener::GetPipelineStageInterface   movementstatetweener.cpp:75
namespace f4m_14254d850 {
class MovementStateTweener;

int MovementStateTweener_GetPipelineStageInterface(const MovementStateTweener*)
{
    return 0;
}
}   // namespace f4m_14254d850

// @f4 0x14254d850
// MovementStateTweener::RegisterWithController   movementstatetweener.cpp:82
namespace f4m_14254d860 {
struct Object_14254e890
{
    void* unk00;                     
};

struct MovementState_14254e890
{
    virtual void unk00();                                                   
    virtual void unk08(Object_14254e890* name, void* outParam); 
};

struct Event_14254e890
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    void* outParam;                  
    MovementState_14254e890* state;  
};

extern Object_14254e890 typeString_f;
extern uint32_t DAT_146594ed8;
extern char DAT_1430353f8[];
extern uint8_t QClassAgentType_2_destroy_typeString_2;

void BSFixedString_ctor(Object_14254e890* self, const char* text);
void atexit_f(void* target);

void MovementStateFollowPath_RegisterWithController(Event_14254e890* __restrict event, MovementState_14254e890* state)
{
    event->state = state;
    void* outParam = &event->outParam;
    uint32_t flags = DAT_146594ed8;
    if ((flags & 1) == 0)
    {
        DAT_146594ed8 = flags | 1;
        BSFixedString_ctor(&typeString_f, DAT_1430353f8);
        atexit_f(&QClassAgentType_2_destroy_typeString_2);
    }
    state->unk08(&typeString_f, outParam);
}
}   // namespace f4m_14254d860

// @f4 0x14254d8c0
// MovementStateTweener::UnregisterWithController   movementstatetweener.cpp:90
namespace f4m_14254d8d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_146594ed8;
extern unsigned char typeString_f[];
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void MovementStateTweener_UnregisterWithController(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594ed8 & 1) == 0)
        {
            DAT_146594ed8 = DAT_146594ed8 | 1;
            BSFixedString_ctor(typeString_f, "Untweened Movement State");
            atexit_f(QClassAgentType_2_destroy_typeString);
        }
        apArg1->m20->vf4(typeString_f);
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_14254d8d0

// @f4 0x14254d930
// MovementStateTweener::GetBaseMovementState   movementstatetweener.cpp:101
namespace f4m_14254d940 {
void* MovementStateTweener_GetBaseMovementState(void* self) {
    return *(void**)((char*)self - 8);
}
}   // namespace f4m_14254d940

// @f4 0x14254dbf0
// MovementStateTweener::DoGetEulerAngles   movementstatetweener.cpp:146
namespace f4m_14254dc00 {
class BSFixedString;

// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString IMovementQueryTweener_TypeString;

// The tween interface a movement controller publishes; GetTransform is the slot after IMovementInterface's destructor.
class IMovementQueryTweener : public IMovementInterface {
public:
    virtual void GetTransform(NiTransform& arTransform) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

// The movement state as the tweener reads it: GetRotation is a plain member function, DoGetEulerAngles is vtable slot 4
// (slots 1 and 2 have no known name; the tweener overrides them).
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementState* pMovementState;
};

struct MovementStateTransformOverride : IMovementState {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

// Q14: the inline NiMatrix3::Transpose(), shaped like its kept copy 0x14013f260: DirectX's 4x4 transpose of the three rows
// and g_XMIdentityR3; the fourth row is not stored.
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
    return result;
}

// Q14: the inline NiMatrix3::operator*(const NiMatrix3&), shaped like its kept copy 0x14013e380: row i of the result
// combines the rows of arLhs with the elements of arRhs's row i (arRhs * arLhs). The row loads are staged as the original
// stages them.
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    __m128 a2 = _mm_load_ps(arLhs.m_pEntry[2].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), a2)));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), a2)));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), a2)));
    return result;
}

// src: PC_PDB_2019 0x14254dc00

void MovementStateTweener::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    if (pRegisterInterface) {
        const IMovementQueryTweener* pQueryTweener = static_cast<const IMovementQueryTweener*>(
            pRegisterInterface->GetMutableInterface(IMovementQueryTweener_TypeString));
        if (pQueryTweener) {
            NiMatrix3 actorRot;
            pMovementState->GetRotation(actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pQueryTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(TransposeNiMatrix3(tweenerXForm.m_Rotate), actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }
    pMovementState->DoGetEulerAngles(arRetEulerAngles);
}
}   // namespace f4m_14254dc00

// @f4 0x14254df80
// MovementStateTweener::DoGetAnimationSpeed   movementstatetweener.cpp:206
namespace f4m_14254df90 {
struct ContainerAllocatorFunctor_14254df90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct BSTArrayHeapAllocator_14254df90;

void MovementStateTweener_DoGetAnimationSpeed(BSTArrayHeapAllocator_14254df90* allocator)
{
    ContainerAllocatorFunctor_14254df90* functor = *(ContainerAllocatorFunctor_14254df90**)((uint8_t*)allocator - 8);
    functor->unk30();
}
}   // namespace f4m_14254df90

// @f4 0x14254dfa0
// MovementStateTweener::DoGetCurrentSpeed   movementstatetweener.cpp:214
namespace f4m_14254dfb0 {
// An object with at least eight virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

// MovementStateTweener_DoGetCurrentSpeed: forwards to the object whose pointer sits just before this sub-object.  src: reasoned name (placeholder kept)
void MovementStateTweener_DoGetCurrentSpeed(char* self)
{
    VirtualOwner* owner = *(VirtualOwner**)(self - 8);
    owner->unk38();
}
}   // namespace f4m_14254dfb0

// @f4 0x14254dfc0
// MovementStateTweener::DoGetRotationSpeed   movementstatetweener.cpp:221
namespace f4m_14254dfd0 {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}

    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class MovementState
{
public:
    virtual ~MovementState();
    virtual void Reset();
    virtual void Update();
    virtual void GetVelocity(Point3& velocity, float& blend);
};

class MovementStateProvider
{
public:
    virtual ~MovementStateProvider();
    virtual void Reset();
    virtual void Update();
    virtual MovementState* FindState(uint32_t& typeId);
};

struct MovementSource;

struct MovementSourceDispatch
{
    void (*sourceOperations[8])();
    void (*getVelocity)(MovementSource*, Point3&);
};

struct MovementSource
{
    MovementSourceDispatch* dispatch;
};

struct MovementStateTweener
{
    const void* dispatch;
    MovementStateProvider* provider;
};

struct MovementStateOwner
{
    MovementSource* source;
    MovementStateTweener tweener;
};

extern Point3 NiPoint3_ZERO;
extern uint32_t IMovementQueryTweener_TypeString;

void MovementStateTweener_DoGetRotationSpeed(MovementStateTweener* tweener, Point3& velocity)
{
    MovementStateProvider* provider = tweener->provider;
    MovementState* state = provider ? provider->FindState(IMovementQueryTweener_TypeString) : 0;
    velocity = NiPoint3_ZERO;
    MovementStateOwner* owner = reinterpret_cast<MovementStateOwner*>(
        reinterpret_cast<char*>(tweener) - offsetof(MovementStateOwner, tweener));
    if (state) {
        Point3 previous(NiPoint3_ZERO);
        float blend = 0.0f;
        state->GetVelocity(previous, blend);
        Point3 current;
        owner->source->dispatch->getVelocity(owner->source, current);
        velocity = current;
    } else {
        owner->source->dispatch->getVelocity(owner->source, velocity);
    }
}
}   // namespace f4m_14254dfd0

// @f4 0x14254e0b0
// MovementStateTweener::DoGetMovementRotation   movementstatetweener.cpp:244
namespace f4m_14254e0c0 {
extern const float DAT_142c48d60;

static inline __m128 loadRow(const NiPoint4 &row) {
    return _mm_load_ps(row.m_pt);
}

static inline NiPoint4 rotate(const __m128& basisX, const __m128& basisY, const __m128& basisZ, __m128 v) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), basisX);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), basisY);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), basisZ);
    NiPoint4 row;
    _mm_store_ps(row.m_pt, _mm_add_ps(_mm_add_ps(x, y), z));
    return row;
}

static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
    NiMatrix3 result;
    const __m128& basisX = loadRow(rhs.m_pEntry[0]);
    const __m128& basisY = loadRow(rhs.m_pEntry[1]);
    const __m128& basisZ = loadRow(rhs.m_pEntry[2]);
    NiPoint4 first = lhs.m_pEntry[0];
    NiPoint4 second = lhs.m_pEntry[1];
    NiPoint4 rotatedFirst = rotate(basisX, basisY, basisZ, loadRow(first));
    NiPoint4 third = lhs.m_pEntry[2];
    NiPoint4 rotatedSecond = rotate(basisX, basisY, basisZ, loadRow(second));
    NiPoint4 rotatedThird = rotate(basisX, basisY, basisZ, loadRow(third));
    result.m_pEntry[0] = rotatedFirst;
    result.m_pEntry[1] = rotatedSecond;
    result.m_pEntry[2] = rotatedThird;
    return result;
}

struct BSPathingLocation;

// Slot nine is unresolved on IMovementState. Both calls pass a point by reference.
class MovementRotationSource : public IMovementInterface {
public:
  virtual ~MovementRotationSource();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};

class IMovementTransformInterface {
public:
  virtual ~IMovementTransformInterface();
  virtual void unresolved_vfunc_1();
  virtual void GetTransform(NiTransform &) const = 0;
};

extern const char IMovementQueryTweener_TypeString;

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual IMovementTransformInterface *QueryInterface(const void *) = 0;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
};

class MovementStateTransformOverride : public MovementRotationSource {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
public:
  IMovementControllerRegisterInterface *pRegisterInterface;

private:
  virtual void DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const;
};

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arOutRotation);
}

// src: PC_PDB_2019 0x14254e0c0
void MovementStateTweener::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
  NiMatrix3 actorMovementRot;
  NiMatrix3 untweenedMovementRot;
  NiPoint3 actorMovementRotEuler;
  if (pRegisterInterface) {
    IMovementTransformInterface *pTweener = pRegisterInterface->QueryInterface(&IMovementQueryTweener_TypeString);
    if (pTweener) {
      reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(actorMovementRotEuler);
      MovementUtils::ComputeRotationFromEulerAngles(actorMovementRotEuler.z, actorMovementRotEuler.x, actorMovementRotEuler.y, actorMovementRot);
      NiTransform tweenerXForm;
      tweenerXForm.m_fScale = DAT_142c48d60;
      pTweener->GetTransform(tweenerXForm);
      untweenedMovementRot = multiply(actorMovementRot, tweenerXForm.m_Rotate);
      untweenedMovementRot.ToEulerAnglesZXY(arRetMovementRotation.z, arRetMovementRotation.x, arRetMovementRotation.y);
      return;
    }
  }
  reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(arRetMovementRotation);
}
}   // namespace f4m_14254e0c0

// @f4 0x14254e240
// MovementStateTweener::MakeActorCCXform   movementstatetweener.cpp:108
namespace f4m_14254e250 {
struct Source_14254e250 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
};

void IMovementState_GetCCRotation(void* source, void* record);

// Lets the object's source (+0x10) fill the record's part at +0x30, completes the record with IMovementState_GetCCRotation and sets
// its float at +0x3C to 1.
void MovementStateTweener_MakeActorCCXform(char* object, char* record)
{
    (*reinterpret_cast<Source_14254e250**>(object + 0x10))->Fill(record + 0x30);
    IMovementState_GetCCRotation(*reinterpret_cast<Source_14254e250**>(object + 0x10), record);
    *reinterpret_cast<float*>(record + 0x3C) = 1.0f;
}
}   // namespace f4m_14254e250

// @f4 0x14254e280
// AutoRegisterCreator<MovementStateTweener,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementStateTweener,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >   bstcreatefactory.h:124
namespace f4m_14254e290 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementStateTweener;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementStateTweener, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14254e290

// @f4 0x14254e2d0
// AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener,Movement   bstfactory.h:205
namespace f4m_14254e2e0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_1430353a0[];

struct Key14254e2e0 {
    const void* data;
};

struct FactoryManager14254e2e0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14254e2e0* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key14254e2e0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14254e2e0 {
    const void* const* vftable;

    AutoRegisterFactory14254e2e0* AutoRegisterFactory_ctor(const Key14254e2e0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14254e2e0* AutoRegisterFactory14254e2e0::AutoRegisterFactory_ctor(const Key14254e2e0& key)
{
    vftable = DAT_1430353a0;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_14254e2e0

// @f4 0x14254e320
// AutoRegisterMovementAgentCreator<MovementStateTweener>::AutoRegisterMovementAgentCreator<MovementStateTweener>   movementagent.h:166
namespace f4m_14254e330 {
// Vtables stored into the object during construction.
extern void* DAT_1430353a0;
extern void* DAT_1430353e0;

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
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430353a0;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430353e0;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14254e330

// @f4 0x14254e410
// AutoRegisterCreator<MovementStateTweener,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14254e420 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e420

// @f4 0x14254e460
// AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14254e470 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e470

// @f4 0x14254e4b0
// AutoRegisterMovementAgentCreator<MovementStateTweener>::`scalar deleting destructor'
namespace f4m_14254e4c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e4c0

// @f4 0x14254e500
// BSTDerivedCreator<MovementStateTweener,MovementAgent>::`scalar deleting destructor'
namespace f4m_14254e510 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e510

// @f4 0x14254e550
// MovementStateTransformOverride::`scalar deleting destructor'
namespace f4m_14254e560 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* MovementStateTransformOverride_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementState::MovementStateTransformOverride_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e560

// @f4 0x14254e5b0
// MovementStateTweener::`scalar deleting destructor'
namespace f4m_14254e5c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementStateTweener_dtor(void*, int);

void* MovementStateTweener_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementStateTweener_dtor(apArg1, apArg2);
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
}   // namespace f4m_14254e5c0

// @f4 0x14254e610
// BSTDerivedCreator<MovementStateTweener,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_14254e620 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateTweener@@6B@
extern const void* const DAT_1430351e8[];
// src: RTTI vtable ??_7MovementStateTweener@@6BMovementStateTransformOverride@@@
extern const void* const DAT_143035268[];

// MovementStateTweener (src: RTTI), 0x28 bytes
struct MovementStateTweener {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t field20;
};

// base class constructor
void MovementAgent_ctor(MovementStateTweener* object);

// src: RTTI (allocates and constructs a MovementStateTweener)
MovementStateTweener* CreateMovementStateTweener()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementStateTweener* object = static_cast<MovementStateTweener*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementStateTweener), 0, false));
    if (object) {
        MovementAgent_ctor(object);
        object->field20 = 0;
        object->vtable = DAT_1430351e8;
        object->vtableMovementStateTransformOverride = DAT_143035268;
        return object;
    }
    return 0;
}
}   // namespace f4m_14254e620

// @f4 0x14254e690
// BSTDerivedCreator<MovementStateTweener,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14254e6a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14254e6a0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3eeb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3eec0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3eec0

// @f4 0x142b3eed0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3eee0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3eee0

// @f4 0x142b3f010
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3f020 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3f020

// @f4 0x142b3f030
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3f040 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3f040

// @f4 0x142b3f050
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3f060 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3f060

// @f4 0x142c03c10
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementStateTweener''
namespace f4m_142c03c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594ec8;

void destroy_autoRegisterMovementStateTweener()
{
    DAT_146594ec8 = &DAT_142c69048;
}
}   // namespace f4m_142c03c20

// @f4 0x142c03c20
// `MovementStateTweener::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03c30
