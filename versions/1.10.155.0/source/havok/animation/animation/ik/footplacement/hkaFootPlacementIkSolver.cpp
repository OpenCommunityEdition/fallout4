#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14171eb50
// hkaRaycastInterface::castRay   hkafootplacementiksolver.cpp:26
namespace f4m_14171eb60 {
unsigned char* hkaRaycastInterface_castRay(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_14171eb60

// @f4 0x14171eb60
// hkaRaycastInterface::castRay   hkafootplacementiksolver.cpp:33
namespace f4m_14171eb70 {
// hkaRaycastInterface::castRay -- ray cast stub that refuses the cast.
// hkaRaycastInterface_castRay_2: hkaRaycastInterface, virtual function slot 1.
char* hkaRaycastInterface_castRay_2(void* self, char* result) {
    *result = 0;
    return result;
}
}   // namespace f4m_14171eb70

// @f4 0x14171eb70
// hkaFootPlacementIkSolver::Setup::Setup   hkafootplacementiksolver.cpp:103
namespace f4m_14171eb80 {
// src: PC_PDB_2019 0x14171eb80
// Havok/Animation/Animation/Ik/FootPlacement/hkaFootPlacementIkSolver.cpp

class hkaSkeleton;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

extern __declspec(align(16)) const hkVector4f DAT_143828470;

class hkaFootPlacementIkSolver
{
public:
    struct Setup
    {
        Setup();

        const hkaSkeleton* m_skeleton;      // +0x00
        short m_hipIndex;                   // +0x08
        short m_kneeIndex;                  // +0x0A
        short m_ankleIndex;                 // +0x0C
        hkVector4f m_kneeAxisLS;            // +0x10
        hkVector4f m_footEndLS;             // +0x20
        hkVector4f m_worldUpDirectionWS;    // +0x30
        hkVector4f m_modelUpDirectionMS;    // +0x40
        float m_originalGroundHeightMS;     // +0x50
        float m_footPlantedAnkleHeightMS;   // +0x54
        float m_footRaisedAnkleHeightMS;    // +0x58
        float m_maxAnkleHeightMS;           // +0x5C
        float m_minAnkleHeightMS;           // +0x60
        float m_cosineMaxKneeAngle;         // +0x64
        float m_cosineMinKneeAngle;         // +0x68
        float m_raycastDistanceUp;          // +0x6C
        float m_raycastDistanceDown;        // +0x70
        bool m_useFootLocking;              // +0x74
    };
};

hkaFootPlacementIkSolver::Setup::Setup()
{
    m_skeleton = nullptr;
    m_hipIndex = -1;
    m_kneeIndex = -1;
    m_ankleIndex = -1;
    m_kneeAxisLS = DAT_143828470;
    m_footEndLS = DAT_143828470;
    m_worldUpDirectionWS = DAT_143828470;
    m_modelUpDirectionMS = DAT_143828470;
    m_originalGroundHeightMS = 0.0f;
    m_footPlantedAnkleHeightMS = 0.0f;
    m_footRaisedAnkleHeightMS = 0.0f;
    m_maxAnkleHeightMS = 0.7f;
    m_minAnkleHeightMS = -0.1f;
    m_cosineMaxKneeAngle = -1.0f;
    m_cosineMinKneeAngle = 1.0f;
    m_raycastDistanceUp = 0.5f;
    m_raycastDistanceDown = 0.8f;
    m_useFootLocking = false;
}
}   // namespace f4m_14171eb80

// @f4 0x14171ebf0
// hkaFootPlacementIkSolver::Input::Input   hkafootplacementiksolver.cpp:122
namespace f4m_14171ec00 {
// src: PC_PDB_2019 0x14171ec00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkaRaycastInterface;

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xe];
};

namespace hkaFootPlacementIkSolver {
class Input
{
public:
    Input();

    uint8_t m_originalAnkleTransformMS[0x30];   // 00 hkQsTransformf
    uint8_t m_worldFromModel[0x30];   // 30 hkQsTransformf
    bool m_footPlacementOn;   // 60
    hkaRaycastInterface* m_raycastInterface;   // 68
    float m_onOffGain;   // 70
    float m_groundAscendingGain;   // 74
    float m_groundDescendingGain;   // 78
    float m_footPlantedGain;   // 7C
    float m_footRaisedGain;   // 80
    float m_footLockingGain;   // 84
    float m_maxKneeAngleDifference;   // 88
    unsigned int m_collisionFilterInfo;   // 8C
    bool m_useCollisionFilterInfo;   // 90
    hkBool m_keepSourceFootEndAboveGround;   // 91 hkBool
};
}


hkaFootPlacementIkSolver::Input::Input()
    : m_footPlacementOn(true), m_raycastInterface(0), m_onOffGain(0.2f), m_groundAscendingGain(1.0f), m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f), m_footRaisedGain(1.0f), m_footLockingGain(1.0f), m_maxKneeAngleDifference(0.0f), m_collisionFilterInfo(0), m_useCollisionFilterInfo(false), m_keepSourceFootEndAboveGround()
{
}
}   // namespace f4m_14171ec00

// @f4 0x141720120
// hkaFootPlacementIkSolver::setFootNotPlanted   hkafootplacementiksolver.cpp:436
namespace f4m_141720130 {
// src: PC_PDB_2019 0x141720130
// hkaFootPlacementIkSolver::setFootNotPlanted -- clear the planted-foot state and
// refresh the ground normal / target position / ground height outputs.

class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };
class hkQuaternionf { public: __m128 m_quad; };
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaFootPlacementIkSolver {
public:
    struct Output {
        hkVector4f m_groundNormal;          // 0x00
        float m_verticalError;              // 0x10
        char m_pad14[0x4];                  // 0x14
        hkVector4f m_targetProjectedPositionWS; // 0x20
        bool m_hitSomething;                // 0x30
        char m_pad31[0x0f];                 // 0x31
    };

    char m_pad00[0x40];                     // 0x00..0x3f (base + m_setup)
    hkVector4f m_groundNormalMS;            // 0x40 (Setup member)
    char m_pad50[0x50];                     // 0x50..0x9f
    hkVector4f m_previousGroundNormalWS;    // 0xa0
    float m_previousVerticalDisplacement;   // 0xb0
    bool m_isFootLocked;                    // 0xb4
    char m_padB5[0x4b];                     // 0xb5..0xff

private:
    void setFootNotPlanted(hkVector4f const& worldUpMS,
        hkSimdFloat32 const& desiredFootHeightMS,
        hkQsTransformf const& footCurrentMS,
        hkVector4f const& footCurrentPosWS,
        Output& output,
        bool& footPlacementOn,
        hkSimdFloat32& blendedGroundHeightWS,
        hkSimdFloat32& actualGroundHeightWS,
        hkVector4f& groundNormalWS,
        hkVector4f& footTargetPosMS);
};

void hkaFootPlacementIkSolver::setFootNotPlanted(hkVector4f const& worldUpMS,
    hkSimdFloat32 const& desiredFootHeightMS,
    hkQsTransformf const& footCurrentMS,
    hkVector4f const& footCurrentPosWS,
    Output& output,
    bool& footPlacementOn,
    hkSimdFloat32& blendedGroundHeightWS,
    hkSimdFloat32& actualGroundHeightWS,
    hkVector4f& groundNormalWS,
    hkVector4f& footTargetPosMS)
{
    output.m_hitSomething = false;
    output.m_verticalError = 0.0f;
    groundNormalWS.m_quad = m_previousGroundNormalWS.m_quad;

    __m128 disp = _mm_load_ss(&m_previousVerticalDisplacement);
    __m128 up = worldUpMS.m_quad;
    disp = _mm_shuffle_ps(disp, disp, 0);
    __m128 target = _mm_mul_ps(up, disp);
    target = _mm_add_ps(target, footCurrentMS.m_translation.m_quad);
    footTargetPosMS.m_quad = target;

    __m128 scaled = _mm_mul_ps(m_groundNormalMS.m_quad, footCurrentPosWS.m_quad);
    __m128 y = _mm_shuffle_ps(scaled, scaled, 0x55);
    __m128 x = _mm_shuffle_ps(scaled, scaled, 0x00);
    __m128 z = _mm_shuffle_ps(scaled, scaled, 0xaa);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), disp);
    sum = _mm_sub_ps(sum, desiredFootHeightMS.m_real);
    actualGroundHeightWS.m_real = sum;
    blendedGroundHeightWS.m_real = sum;

    footPlacementOn = false;
    m_isFootLocked = false;
}
}   // namespace f4m_141720130

// @f4 0x1417201b0
// hkaTwoJointsIkSolver::Setup::Setup   hkatwojointsiksolver.h:109
namespace f4m_1417201c0 {
extern "C" __m128 DAT_143828470;
extern "C" __m128 DAT_143828650;

namespace hkaTwoJointsIkSolver
{

struct hkVector4f
{
    float x, y, z, w;
};

struct hkQuaternionf
{
    float x, y, z, w;
};

struct hkBool
{
    hkBool() : value(0) {}
    hkBool(bool abValue) : value(abValue ? 1 : 0) {}
    uint8_t value;
};

struct Setup
{
    Setup();

    int16_t m_firstJointIdx;
    int16_t m_secondJointIdx;
    int16_t m_endBoneIdx;
    int16_t m_firstJointTwistIdx;
    int16_t m_secondJointTwistIdx;
    uint8_t pad0A[6];
    hkVector4f m_hingeAxisLS;
    float m_cosineMaxHingeAngle;
    float m_cosineMinHingeAngle;
    float m_maxHingeAngleDifference;
    float m_firstJointIkGain;
    float m_secondJointIkGain;
    float m_endJointIkGain;
    uint8_t pad38[8];
    hkVector4f m_endTargetMS;
    hkQuaternionf m_endTargetRotationMS;
    hkVector4f m_endBoneOffsetLS;
    hkQuaternionf m_endBoneRotationOffsetLS;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    uint8_t pad82[14];
};

// src: PC_PDB_2019 0x1417201c0
Setup::Setup()
    : m_firstJointIdx(-1)
    , m_secondJointIdx(-1)
    , m_endBoneIdx(-1)
    , m_firstJointTwistIdx(-1)
    , m_secondJointTwistIdx(-1)
    , m_hingeAxisLS(*reinterpret_cast<hkVector4f*>(&DAT_143828470))
    , m_cosineMaxHingeAngle(-1.0f)
    , m_cosineMinHingeAngle(1.0f)
    , m_maxHingeAngleDifference(0.0f)
    , m_firstJointIkGain(1.0f)
    , m_secondJointIkGain(1.0f)
    , m_endJointIkGain(1.0f)
    , m_endTargetMS(*reinterpret_cast<hkVector4f*>(&DAT_143828470))
    , m_endTargetRotationMS(*reinterpret_cast<hkQuaternionf*>(&DAT_143828650))
    , m_endBoneOffsetLS(*reinterpret_cast<hkVector4f*>(&DAT_143828470))
    , m_endBoneRotationOffsetLS(*reinterpret_cast<hkQuaternionf*>(&DAT_143828650))
    , m_enforceEndPosition(true)
    , m_enforceEndRotation(false)
{
}

}
}   // namespace f4m_1417201c0

// @f4 0x141720230
// hkaFootPlacementIkSolver::~hkaFootPlacementIkSolver
namespace f4m_141720240 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkaFootPlacementIkSolver_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141720240

// @f4 0x141720240
// hkaFootPlacementIkSolver::operator delete   hkafootplacementiksolver.h:54
namespace f4m_141720250 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaFootPlacementIkSolver_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141720250

// @f4 0x1417202a0
// hkaFootPlacementIkSolver::`scalar deleting destructor'
namespace f4m_1417202b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417202b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417202b0

// @f4 0x141720300
// hkaFootPlacementIkSolver::castRay   hkafootplacementiksolver.cpp:41
namespace f4m_141720310 {
// The out-parameter block handed to the virtual method.  src: reasoned name
struct Local
{
    uint32_t value;
};

// The forwarded interface reached through the object at +0x68.  src: reasoned name
struct Impl
{
    virtual void slot0();
    virtual bool* withLimit(Local* out, uint64_t a3, uint64_t a4, uint32_t limit,
                            uint64_t a5, uint64_t a6);
    virtual bool* plain(Local* out, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6);
};

// The object carrying the interface, the limit and the selector byte.
// src: reasoned name
struct Object
{
    uint8_t  pad000[0x68];
    Impl*    impl;      // +0x68
    uint8_t  pad070[0x1c];
    uint32_t limit;     // +0x8c
    uint8_t  selector;  // +0x90
};

// Forwards the arguments to one of two interface methods.  src: reasoned name
bool hkaFootPlacementIkSolver_castRay(void* context, Object* object, uint64_t a3, uint64_t a4,
                   uint64_t a5, uint64_t a6)
{
    Local local;
    if (object->selector)
        return *object->impl->withLimit(&local, a3, a4, object->limit, a5, a6) != 0;
    return *object->impl->plain(&local, a3, a4, a5, a6) != 0;
}
}   // namespace f4m_141720310
