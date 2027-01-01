#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"
#include <DirectXMath.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x14254e6b0
// MovementStateFollowPath::MovementStateFollowPath   movementstatefollowpath.cpp:34
namespace f4m_14254e6c0 {
// MovementStateFollowPath: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateFollowPath {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementStateFollowPath and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const DAT_143035438[];
extern const void* const DAT_1430354b8[];
// base-class constructor
void MovementAgent_ctor(MovementStateFollowPath* object);

// src: RTTI: constructor of MovementStateFollowPath
MovementStateFollowPath* ConstructMovementStateFollowPath(MovementStateFollowPath* object)
{
    MovementAgent_ctor(object);
    object->vtable = DAT_143035438;
    object->interfaceVtable = DAT_1430354b8;
    object->unk20 = nullptr;
    return object;
}
}   // namespace f4m_14254e6c0

// @f4 0x14254e6f0
// MovementStateFollowPath::~MovementStateFollowPath   movementstatefollowpath.cpp:39
namespace f4m_14254e700 {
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

extern int DAT_146594f08;
extern unsigned char DAT_142d3f208[];
extern unsigned char DAT_143035438[];
extern unsigned char DAT_1430354b8[];
extern unsigned char typeString_f[];
void* BSFixedString_ctor(void*, const char*);
void MovementAgent_dtor(Object*);
void* IMovementInterface_dtor(void*);
void* atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void MovementStateFollowPath_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_143035438;
    apArg1->m18 = DAT_1430354b8;
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594f08 & 1) == 0)
        {
            DAT_146594f08 = DAT_146594f08 | 1;
            BSFixedString_ctor(typeString_f, "Path Following Movement State");
            atexit_f(QClassAgentType_2_destroy_typeString);
        }
        apArg1->m20->vf4(typeString_f);
        apArg1->m20 = 0;
    }
    apArg1->m18 = DAT_142d3f208;
    IMovementInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace f4m_14254e700

// @f4 0x14254e790
// MovementStateFollowPath::GetAgentType   movementstatefollowpath.cpp:46
namespace f4m_14254e7a0 {
extern int DAT_146594f08;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementStateFollowPath_GetAgentType()
{
    if ((DAT_146594f08 & 1) == 0)
    {
        DAT_146594f08 = DAT_146594f08 | 1;
        BSFixedString_ctor(typeString_f, "Path Following Movement State");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14254e7a0

// @f4 0x14254e7f0
// MovementStateFollowPath::QClassAgentType   movementstatefollowpath.cpp:53
namespace f4m_14254e800 {
extern int DAT_146594f08;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementStateFollowPath_QClassAgentType()
{
    if ((DAT_146594f08 & 1) == 0)
    {
        DAT_146594f08 = DAT_146594f08 | 1;
        BSFixedString_ctor(typeString_f, "Path Following Movement State");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14254e800

// @f4 0x14254e850
// MovementStateFollowPath::GetAgentSaveType   movementstatefollowpath.cpp:61
namespace f4m_14254e860 {
class MovementStateFollowPath;

bool MovementStateFollowPath_GetAgentSaveType(const MovementStateFollowPath*)
{
    return false;
}
}   // namespace f4m_14254e860

// @f4 0x14254e860
// MovementStateFollowPath::QClassAgentSaveType   movementstatefollowpath.cpp:68
namespace f4m_14254e870 {
// Always false (a trivial override).
bool MovementStateFollowPath_QClassAgentSaveType()
{
    return false;
}
}   // namespace f4m_14254e870

// @f4 0x14254e870
// MovementStateFollowPath::GetPipelineStageInterface   movementstatefollowpath.cpp:76
namespace f4m_14254e880 {
class MovementStateFollowPath;

int MovementStateFollowPath_GetPipelineStageInterface(const MovementStateFollowPath*)
{
    return 0;
}
}   // namespace f4m_14254e880

// @f4 0x14254e880
// MovementStateFollowPath::RegisterWithController   movementstatefollowpath.cpp:83
namespace f4m_14254e890 {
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
extern uint32_t DAT_146594f08;
extern char DAT_143035648[];
extern uint8_t QClassAgentType_2_destroy_typeString_2;

void BSFixedString_ctor(Object_14254e890* self, const char* text);
void atexit_f(void* target);

void MovementStateFollowPath_RegisterWithController(Event_14254e890* __restrict event, MovementState_14254e890* state)
{
    event->state = state;
    void* outParam = &event->outParam;
    uint32_t flags = DAT_146594f08;
    if ((flags & 1) == 0)
    {
        DAT_146594f08 = flags | 1;
        BSFixedString_ctor(&typeString_f, DAT_143035648);
        atexit_f(&QClassAgentType_2_destroy_typeString_2);
    }
    state->unk08(&typeString_f, outParam);
}
}   // namespace f4m_14254e890

// @f4 0x14254e8f0
// MovementStateFollowPath::UnregisterWithController   movementstatefollowpath.cpp:91
namespace f4m_14254e900 {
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

extern int DAT_146594f08;
extern unsigned char typeString_f[];
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void MovementStateFollowPath_UnregisterWithController(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594f08 & 1) == 0)
        {
            DAT_146594f08 = DAT_146594f08 | 1;
            BSFixedString_ctor(typeString_f, "Path Following Movement State");
            atexit_f(QClassAgentType_2_destroy_typeString);
        }
        apArg1->m20->vf4(typeString_f);
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_14254e900

// @f4 0x14254e960
// MovementStateFollowPath::GetBaseMovementState   movementstatefollowpath.cpp:103
namespace f4m_14254e970 {
void* MovementStateFollowPath_GetBaseMovementState(void* self) {
    return *(void**)((char*)self - 8);
}
}   // namespace f4m_14254e970

// @f4 0x14254e970
// MovementStateFollowPath::DoGetLocation   movementstatefollowpath.cpp:111
namespace f4m_14254e980 {
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class BSPathingLocation;
class IMovementInterface;
class IMovementState;

extern unsigned char IMovementQueryPathFollowing_TypeString[];  // IMovementQueryPathFollowing::TypeString, src: PDB 1.10.155

// src: PDB 1.10.155 (IMovementInterface / IMovementState)
class IMovementInterface
{
public:
    virtual ~IMovementInterface() = 0;                                                                      // 00
};

class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                                                        // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0;                            // 02
    virtual void MovementStateFollowPath_DoGetLocation(NiPoint3* arRetLocation) = 0;                                                // 03
};

// src: RTTI (MovementStateFollowPath : MovementAgent, MovementStateTransformOverride; PDB 1.10.155)
class MovementStateTransformOverride : public IMovementState
{
};

// src: PDB 1.10.155 (IMovementControllerRegisterInterface_vtbl: RegisterInterface / GetInterface x2 / UnregisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                                                    // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0;                        // 02
    virtual const IMovementInterface* GetInterface(const BSFixedString* acsTypeString) const = 0;            // 03
    virtual void UnregisterInterface(const BSFixedString* acsTypeString) = 0;                                // 04
};

// src: PDB 1.10.155 (IMovementQueryPathFollowing_vtbl, slot 16 = FindClosestPointOnPath at vtable offset 0x80)
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing() = 0;                                                             // 00
    virtual bool QLastGoalReached() = 0;                                                                    // 01
    virtual bool QLastPathInterrupted() = 0;                                                                // 02
    virtual float QCurrentPathParameter() = 0;                                                              // 03
    virtual bool IsPathing() = 0;                                                                           // 04
    virtual bool IsMoving() = 0;                                                                            // 05
    virtual bool GetCurrentRequest(void* apRequest) = 0;                                                    // 06
    virtual bool GetCurrentPath(void* apPath) = 0;                                                          // 07
    virtual bool GetCurrentGoalAndRadius(NiPoint3* arRetGoal, float* afRetRadius) = 0;                      // 08
    virtual bool GetDistanceToCurrentGoal(float* afRetDistance) = 0;                                        // 09
    virtual bool HasCurrentGoalAngle() = 0;                                                                 // 0A
    virtual bool CalculateAnticipatedLocation(float afAhead, NiPoint3* arRetLocation) = 0;                  // 0B
    virtual bool CalculateAnticipatedLocationAndDirection(float afAhead, NiPoint3* arRetLocation, NiPoint3* arRetDirection) = 0; // 0C
    virtual bool CalculateMaximumSpeedToFollowPath(float afX, float afY, float afZ, float afA, float afB, float afC, float* afRet) = 0; // 0D
    virtual bool FindPointOnPath(float afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection, float* afRet) = 0;         // 0E
    virtual bool FindPointOnPathFromParameter(float afParameter, NiPoint3A* arRetPoint) = 0;                // 0F
    virtual bool FindClosestPointOnPath(const NiPoint3A* acpLocation, const float& afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection) = 0; // 10
};

// src: PDB 1.10.155 (MovementAgent : BSIntrusiveRefCounted, member pMovementState)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    unsigned long uiRefCount;         // BSIntrusiveRefCounted
    IMovementState* pMovementState;   // +0x10, the base movement state this agent drives
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x20, src: PDB 1.10.155
    void MovementStateFollowPath_DoGetLocation(NiPoint3* arRetLocation);               // IMovementState slot 03
};

// 0x14254e980 - MovementStateFollowPath::DoGetLocation // src: RTTI (vtable slot 3), PDB 1.10.155
void MovementStateFollowPath::MovementStateFollowPath_DoGetLocation(NiPoint3* arRetLocation)
{
    NiPoint3A actorLoc;
    NiPoint3A tempLocation;
    NiPoint3A ignoreTangent;
    IMovementQueryPathFollowing* pQuery;

    pMovementState->MovementStateFollowPath_DoGetLocation(&actorLoc);

    if (pRegisterInterface != nullptr &&
        ((pQuery = reinterpret_cast<IMovementQueryPathFollowing*>(pRegisterInterface->GetInterface(
              (const BSFixedString*)IMovementQueryPathFollowing_TypeString))) != nullptr) &&
        pQuery->FindClosestPointOnPath(&actorLoc, 0.0f, &tempLocation, &ignoreTangent)) {
        arRetLocation->x = tempLocation.x;
        arRetLocation->y = tempLocation.y;
        arRetLocation->z = tempLocation.z;
    } else {
        arRetLocation->x = actorLoc.x;
        arRetLocation->y = actorLoc.y;
        arRetLocation->z = actorLoc.z;
    }
}
}   // namespace f4m_14254e980

// @f4 0x14254ea30
// MovementStateFollowPath::DoGetEulerAngles   movementstatefollowpath.cpp:130
namespace f4m_14254ea40 {
// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString IMovementQueryTweener_TypeString;

// The tween interface a movement controller publishes: destructor, GetTransform, GetCCTransform (MovementTweenerArbiter).
class IMovementQueryTweener : public IMovementInterface {
public:
    virtual bool GetTransform(NiTransform& arTransform) const = 0;
};

// The wrapped state as this function reads it: IMovementState's slot 4 is GetEulerAngles (the shared header leaves it unnamed,
// and without the NiPoint3& it takes).
struct IMovementStateEuler_14254ea40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementStateEuler_14254ea40* pMovementState;
};

// Introduces the DoGet... implementation slots the derived states override (vtable slot 4: DoGetEulerAngles).
struct MovementStateTransformOverride : IMovementState {
private:
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const = 0;
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float fZAngle, float fXAngle, float fYAngle, NiMatrix3& kRot);
}

// Q14: the inline NiMatrix3::Transpose(NiMatrix3&), shaped like its kept copies 0x14013f2c0 / 0x14013f260: DirectX's 4x4
// transpose of the three padded rows and g_XMIdentityR3; the fourth row is not stored.
static inline void TransposeNiMatrix3(const NiMatrix3& arMat, NiMatrix3& result)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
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

// src: PC_PDB_2019 0x14254ea40

void MovementStateFollowPath::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    NiPoint3 baseEulerAngles;
    pMovementState->GetEulerAngles(baseEulerAngles);

    IMovementControllerRegisterInterface* pRegister = pRegisterInterface;
    if (pRegister)
    {
        const IMovementQueryTweener* pTweener = static_cast<const IMovementQueryTweener*>(
            pRegister->GetMutableInterface(IMovementQueryTweener_TypeString));
        if (pTweener)
        {
            NiMatrix3 actorRot;
            MovementUtils::ComputeRotationFromEulerAngles(baseEulerAngles.z, baseEulerAngles.x, baseEulerAngles.y, actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 transposed;
            TransposeNiMatrix3(tweenerXForm.m_Rotate, transposed);
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(transposed, actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }

    arRetEulerAngles = baseEulerAngles;
}
}   // namespace f4m_14254ea40

// @f4 0x14254ee00
// MovementStateFollowPath::DoGetAnimationSpeed   movementstatefollowpath.cpp:193
namespace f4m_14254ee10 {
class FUN_14254ee10_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct FUN_14254ee10_Outer
{
    FUN_14254ee10_Target* target;
};

struct FUN_14254ee10_Inner
{
    void MovementStateFollowPath_DoGetAnimationSpeed();
};

void FUN_14254ee10_Inner::MovementStateFollowPath_DoGetAnimationSpeed()
{
    reinterpret_cast<FUN_14254ee10_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}
}   // namespace f4m_14254ee10

// @f4 0x14254ee20
// MovementStateFollowPath::DoGetCurrentSpeed   movementstatefollowpath.cpp:200
namespace f4m_14254ee30 {
class FUN_14254ee30_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct FUN_14254ee30_Outer
{
    FUN_14254ee30_Target* target;
};

struct FUN_14254ee30_Inner
{
    void MovementStateFollowPath_DoGetCurrentSpeed();
};

void FUN_14254ee30_Inner::MovementStateFollowPath_DoGetCurrentSpeed()
{
    reinterpret_cast<FUN_14254ee30_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}
}   // namespace f4m_14254ee30

// @f4 0x14254ee40
// MovementStateFollowPath::DoGetRotationSpeed   movementstatefollowpath.cpp:208
namespace f4m_14254ee50 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

// Interface id passed to the controller's interface lookup (name unknown).
extern const char IMovementQueryTweener_TypeString[];

// The interface IMovementQueryTweener_TypeString identifies (name unknown): slot 3 reports a translation and a heading change.
class IMovementQueryHeadingDelta
{
public:
    virtual ~IMovementQueryHeadingDelta();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void GetDelta(NiPoint3& arTranslation, float& arHeading) const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementStateTransformOverride; slot 8 is DoGetRotationSpeed)
struct MovementStateTransformOverride
{
    virtual ~MovementStateTransformOverride();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const = 0;
};

// src: PC_PDB_2019 (MovementAgent, reduced; the field at 0x10 is the transform the state falls back to, reasoned name)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pName;                                        // 08
    MovementStateTransformOverride* pBaseTransform;     // 10
};

// src: PC_PDB_2019 (MovementStateFollowPath)
class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;

    IMovementControllerRegisterInterface* pRegisterInterface;   // 20
};

// src: PC_PDB_2019 0x14254ee50 (BSPathfinding/MovementStateFollowPath.cpp)
// The rotation speed of the fallback transform; when the controller offers a heading change, it is taken off the
// rotation speed's z.
void MovementStateFollowPath::DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const
{
    arOutRotationSpeed = NiPoint3_ZERO;
    if (pRegisterInterface)
    {
        IMovementQueryHeadingDelta* pQuery = (IMovementQueryHeadingDelta*)pRegisterInterface->QueryInterface(IMovementQueryTweener_TypeString);
        if (pQuery)
        {
            NiPoint3 kTranslation = NiPoint3_ZERO;
            float fHeading = 0.0f;
            pQuery->GetDelta(kTranslation, fHeading);
            NiPoint3 kRotationSpeed;
            pBaseTransform->DoGetRotationSpeed(kRotationSpeed);
            arOutRotationSpeed.x = kRotationSpeed.x;
            arOutRotationSpeed.y = kRotationSpeed.y;
            arOutRotationSpeed.z = kRotationSpeed.z - fHeading;
            return;
        }
    }
    pBaseTransform->DoGetRotationSpeed(arOutRotationSpeed);
}
}   // namespace f4m_14254ee50

// @f4 0x14254f0c0
// AutoRegisterCreator<MovementStateFollowPath,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementStateFollowPath,BSTCreateFactoryManager<BSFixedString,MovementAgent,6   bstcreatefactory.h:124
namespace f4m_14254f0d0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_1430355f0[];
extern const void* const DAT_143035610[];

struct FixedString14254f0d0 {
    const char* data;
};

struct FactoryManager14254f0d0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14254f0d0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString14254f0d0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14254f0d0 {
    const void* const* vftable;

    AutoRegisterCreator14254f0d0* AutoRegisterCreator_ctor(const FixedString14254f0d0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14254f0d0* AutoRegisterCreator14254f0d0::AutoRegisterCreator_ctor(const FixedString14254f0d0& name)
{
    vftable = DAT_1430355f0;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_143035610;
    return this;
}
}   // namespace f4m_14254f0d0

// @f4 0x14254f110
// AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath,Mo   bstfactory.h:205
namespace f4m_14254f120 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementStateFollowPath;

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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14254f120

// @f4 0x14254f160
// AutoRegisterMovementAgentCreator<MovementStateFollowPath>::AutoRegisterMovementAgentCreator<MovementStateFollowPath>   movementagent.h:166
namespace f4m_14254f170 {
// Both via the DAT address form (claim 155 rule): literal address bindings.
extern char DAT_1430355f0;      // ??_7?$AutoRegisterFactory@...MovementStateFollowPath...
extern char DAT_143035630;      // ??_7?$AutoRegisterMovementAgentCreator@VMovementStateFollowPath@@@@6B@

extern void* BSTSingletonImplicit_QInstance(void*, void*);
extern void BSTScatterTableBase_SetAtImpl(void*, void*, void*);
extern void MovementAgent_RegisterSaveType(uint8_t, void*);

// Return of call 1: inner member at +8 whose address is taken.
struct R161 {
    uint64_t unk00;         // +0x00
    uint64_t f08;           // +0x08 (address taken)
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14254f170 {
public:
    void* vtbl;             // +0x00 (two phase stores)

    Cls14254f170* AutoRegisterMovementAgentCreator_ctor(void* p2, uint8_t flag);
};

Cls14254f170* Cls14254f170::AutoRegisterMovementAgentCreator_ctor(void* p2, uint8_t flag)
{
    Cls14254f170* v = this;
    vtbl = &DAT_1430355f0;
    R161* r = (R161*)BSTSingletonImplicit_QInstance(this, p2);
    BSTScatterTableBase_SetAtImpl(&r->f08, p2, &v);
    vtbl = &DAT_143035630;
    MovementAgent_RegisterSaveType(flag, p2);
    return this;
}
}   // namespace f4m_14254f170

// @f4 0x14254f230
// AutoRegisterCreator<MovementStateFollowPath,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14254f240 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14254f240

// @f4 0x14254f280
// AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14254f290 {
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
}   // namespace f4m_14254f290

// @f4 0x14254f2d0
// AutoRegisterMovementAgentCreator<MovementStateFollowPath>::`scalar deleting destructor'
namespace f4m_14254f2e0 {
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
}   // namespace f4m_14254f2e0

// @f4 0x14254f320
// BSTDerivedCreator<MovementStateFollowPath,MovementAgent>::`scalar deleting destructor'
namespace f4m_14254f330 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementStateFollowPath, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14254f330

// @f4 0x14254f370
// MovementStateFollowPath::`scalar deleting destructor'
namespace f4m_14254f380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementStateFollowPath_dtor(void*, int);

void* MovementStateFollowPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementStateFollowPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_14254f380

// @f4 0x14254f3d0
// BSTDerivedCreator<MovementStateFollowPath,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_14254f3e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateFollowPath@@6B@
extern const void* const DAT_143035438[];
// src: RTTI vtable ??_7MovementStateFollowPath@@6BMovementStateTransformOverride@@@
extern const void* const DAT_1430354b8[];

// MovementStateFollowPath (src: RTTI), 0x28 bytes
struct MovementStateFollowPath {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t field20;
};

// base class constructor
void MovementAgent_ctor(MovementStateFollowPath* object);

// src: RTTI (allocates and constructs a MovementStateFollowPath)
MovementStateFollowPath* CreateMovementStateFollowPath()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementStateFollowPath* object = static_cast<MovementStateFollowPath*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementStateFollowPath), 0, false));
    if (object) {
        MovementAgent_ctor(object);
        object->field20 = 0;
        object->vtable = DAT_143035438;
        object->vtableMovementStateTransformOverride = DAT_1430354b8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14254f3e0

// @f4 0x14254f450
// BSTDerivedCreator<MovementStateFollowPath,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14254f460 {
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
}   // namespace f4m_14254f460
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3f070
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3f080 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3f080

// @f4 0x142b3f090
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3f0a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3f0a0

// @f4 0x142b3f1d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3f1e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3f1e0

// @f4 0x142b3f1f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3f200 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3f200

// @f4 0x142b3f210
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3f220 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3f220

// @f4 0x142c03c30
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementStateFollowPath''
namespace f4m_142c03c40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594ef8;

void destroy_autoRegisterMovementStateFollowPath()
{
    DAT_146594ef8 = &DAT_142c69048;
}
}   // namespace f4m_142c03c40

// @f4 0x142c03c40
// `MovementStateFollowPath::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03c50
