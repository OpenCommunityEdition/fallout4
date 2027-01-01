#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x141e168b0
// bhkQuadOrientationController::SetSizeImpl   bhkquadorientationcontroller.cpp:633
namespace f4m_141e168c0 {
class bhkQuadOrientationController;

// src: RTTI (slot 1 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_SetSizeImpl(bhkQuadOrientationController* object)
{
}
}   // namespace f4m_141e168c0

// @f4 0x141e168c0
// bhkQuadOrientationController::UpdateSupportQueryLocationsImpl   bhkquadorientationcontroller.cpp:170
namespace f4m_141e168d0 {
// A 4x4 float matrix.  src: reasoned name
struct Matrix {
    float m[16];  // 0x00
};

// Four floats in one 16-byte record.  src: reasoned name
struct Vec4 {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
    float w;  // 0x0c
};

// The block of vectors being updated: four results, then four offsets.
// src: reasoned name
struct UpdateTarget {
    unsigned char unknown00[0x10];  // 0x00
    Vec4 results[4];                // 0x10
    Vec4 offsets[4];                // 0x50
};

// The object the transform is taken from.  src: reasoned name
struct GameObject {
    void** vtbl;                 // 0x000
    unsigned char unknown08[0x41c];
    float field424;              // 0x424
};

extern "C" void* bhkCharacterController_GetShape(GameObject* obj);
extern "C" void hkVector4f_setTransformedPos(float* out, float* matrix, float* vector);

typedef void (*TransformFn)(GameObject*, Matrix*);

// Transforms the four offset vectors by the object's current transform and shifts
// their third component by the object's scale.  src: reasoned name
void UpdateVectors(UpdateTarget* target, GameObject* obj)
{
    if (!bhkCharacterController_GetShape(obj))
        return;
    Matrix matrix;
    ((TransformFn)obj->vtbl[0x1b8 / sizeof(void*)])(obj, &matrix);
    for (int i = 0; i < 4; ++i) {
        __m128 v = _mm_set_ps(0.0f, obj->field424, 0.0f, 0.0f);
        v = _mm_add_ps(v, *(const __m128*)&target->offsets[i]);
        hkVector4f_setTransformedPos((float*)&target->results[i], (float*)&matrix, (float*)&v);
        target->results[i].z += obj->field424;
    }
}
}   // namespace f4m_141e168d0

// @f4 0x141e16a40
// bhkQuadOrientationController::AdjustCastBasedOnSupportImpl   bhkquadorientationcontroller.cpp:242
namespace f4m_141e16a50 {
class bhkCharacterController {
public:
    void GetTransform(hkTransformf& transform) const { m_virtuals->GetTransformImpl(this, transform); }
    float GetStepHeight() const { return fStepHeight; }

private:
    struct Virtuals {
        void (*priorMethods[55])();
        void (*GetTransformImpl)(const bhkCharacterController*, hkTransformf&);
    };

    const Virtuals* m_virtuals;
    unsigned char controllerState[0x424 - sizeof(const Virtuals*)];
    float fStepHeight;
};

class bhkICharOrientationController {
public:
    virtual ~bhkICharOrientationController();

protected:
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController& controller, const hkVector4f& position,
                                            hkVector4f& castPosition) = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController {
private:
    int AdjustCastBasedOnSupportImpl(bhkCharacterController& controller, const hkVector4f& position,
                                    hkVector4f& castPosition) override;
    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f SupportQueryPosA_WS[NUM_SUPPORT_POINTS];
    hkVector4f SupportQueryPosA_BS[NUM_SUPPORT_POINTS];
    hkVector4f SupportHeight[NUM_SUPPORT_POINTS];
    unsigned int SupportHeightCount[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e16a50
int bhkQuadOrientationController::AdjustCastBasedOnSupportImpl(bhkCharacterController& controller,
                                                               const hkVector4f& position, hkVector4f& castPosition)
{
    hkTransformf transform;
    controller.GetTransform(transform);
    SupportQueryPosA_WS[0].setTransformedPos(transform, SupportQueryPosA_BS[0]);
    SupportQueryPosA_WS[0](2) += controller.GetStepHeight();
    SupportQueryPosA_WS[1].setTransformedPos(transform, SupportQueryPosA_BS[1]);
    SupportQueryPosA_WS[1](2) += controller.GetStepHeight();

    const hkSimdFloat32 firstDistance = position.distanceToSquared(SupportQueryPosA_WS[0]);
    const hkSimdFloat32 secondDistance = position.distanceToSquared(SupportQueryPosA_WS[1]);
    const bool useSecondPoint = firstDistance.isGreaterEqual(secondDistance) != 0;
    const int index = useSecondPoint;
    castPosition = SupportQueryPosA_WS[index];
    return index;
}
}   // namespace f4m_141e16a50

// @f4 0x141e16b50
// bhkQuadOrientationController::AdjustMovingBumpedObjectImpl   bhkquadorientationcontroller.cpp:642
namespace f4m_141e16b60 {
class bhkQuadOrientationController;

// src: RTTI (slot 5 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_AdjustMovingBumpedObjectImpl(bhkQuadOrientationController* object)
{
}
}   // namespace f4m_141e16b60

// @f4 0x141e16e60
// bhkQuadOrientationController::IsContactPointTooHighImpl   bhkquadorientationcontroller.cpp:328
namespace f4m_141e16e70 {
struct ObjectElement
{
    float unknown000;
    uint8_t unknown004[0xc];
};

struct Object
{
    uint8_t unknown000[0x18];
    ObjectElement unknown018[1];
};

struct Other
{
    uint8_t unknown000[0x424];
    float unknown424;
};

bool bhkQuadOrientationController_IsContactPointTooHighImpl(Object* object, Other* other, float limit, float value, int32_t index, bool* flag)
{
    float adjusted = value - object->unknown018[index].unknown000 + other->unknown424;
    bool result = false;
    if (adjusted > 0.0f)
    {
        if (adjusted > limit)
            result = true;
        else
            *flag = true;
    }
    return result;
}
}   // namespace f4m_141e16e70

// @f4 0x141e16fe0
// bhkQuadOrientationController::ResetSupportImpl   bhkquadorientationcontroller.cpp:366
namespace f4m_141e16ff0 {
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();

private:
    virtual void ResetSupportImpl() = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
    void ResetSupportImpl() override;

    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f m_supportSearchPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_localSupportPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_supportPointSums[NUM_SUPPORT_POINTS];
    unsigned int m_supportPointCounts[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e16ff0
void bhkQuadOrientationController::ResetSupportImpl()
{
    for (int i = 0; i < NUM_SUPPORT_POINTS; ++i)
    {
        m_supportPointSums[i].setAll(FLT_MIN);
        m_supportPointCounts[i] = 0;
    }
}
}   // namespace f4m_141e16ff0

// @f4 0x141e17020
// bhkQuadOrientationController::IsReleasableImpl   bhkquadorientationcontroller.cpp:626
namespace f4m_141e17030 {
class bhkQuadOrientationController;

bool bhkQuadOrientationController_IsReleasableImpl(const bhkQuadOrientationController*)
{
    return true;
}
}   // namespace f4m_141e17030

// @f4 0x141e17030
// bhkQuadOrientationController::ClearSupportHeight   bhkquadorientationcontroller.cpp:372
namespace f4m_141e17040 {
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();

private:
    virtual void ResetSupportImpl() = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
    void ResetSupportImpl() override;
    void ClearSupportHeight();

    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f m_supportSearchPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_localSupportPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_supportPointSums[NUM_SUPPORT_POINTS];
    unsigned int m_supportPointCounts[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e17040
void bhkQuadOrientationController::ClearSupportHeight()
{
    for (int i = 0; i < NUM_SUPPORT_POINTS; ++i)
    {
        m_supportPointSums[i].setAll(FLT_MIN);
        m_supportPointCounts[i] = 0;
    }
}
}   // namespace f4m_141e17040

// @f4 0x141e170c0
// bhkQuadOrientationController::GetCachedSupportPointAvg   bhkquadorientationcontroller.cpp:406
namespace f4m_141e170d0 {
extern "C" float DAT_142c48d60;

extern "C" bool bhkQuadOrientationController_GetCachedSupportPointAvg(void* self, uint32_t index, __m128* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint64_t offset = (static_cast<uint64_t>(index) + 9) * 2;
    __m128 value = *reinterpret_cast<__m128*>(base + offset * 8);
    *out = value;

    uint32_t count = *reinterpret_cast<uint32_t*>(base + static_cast<uint64_t>(index) * 4 + 0xD0);
    if (count > 1) {
        __m128 scale = _mm_set1_ps(DAT_142c48d60 / static_cast<float>(count));
        *out = _mm_mul_ps(scale, value);
    }
    return count != 0;
}
}   // namespace f4m_141e170d0

// @f4 0x141e17af0
// <lambda_39e3075390aa3a95e547f87d3239eff7>::operator()   bhkquadorientationcontroller.cpp:70
namespace f4m_141e17b00 {
// Four-float SIMD vector.
struct hkVector4
{
	__m128 m_quad;
};

// BSFixedString::QLength
unsigned int BSFixedString_QLength(const BSFixedString* str);

// Scene graph object: only the name and local translation are read here.
struct NiAVObject
{
	char pad00[0x10];
	BSFixedString name;		// 10
	char pad18[0x10];
	float translate[3];		// 28
};

// Receives the four stability points, already in Havok units.
struct StabilityPoints
{
	char pad00[0x50];
	hkVector4 front;	// 50
	hkVector4 back;		// 60
	hkVector4 left;		// 70
	hkVector4 right;	// 80
};

// The lambda's captures.
struct StabilityPointVisitor
{
	StabilityPoints* points;
};

extern const float fBS2HkScaleSC_f;			// fBS2HkScaleSC
extern BSFixedString StabilityFrontC_f;			// StabilityFrontC
extern BSFixedString StabilityBackC_f;			// StabilityBackC
extern BSFixedString StabilityLeftC_f;			// StabilityLeftC
extern BSFixedString StabilityRightC_f;			// StabilityRightC

// Scene visitor: when the object is one of the named stability nodes, stores its translation
// scaled to Havok units in the matching slot. Always continues the visit.
// src: PC_PDB_2019 0x141e17b00
int lambda_39e30753_op_call(StabilityPointVisitor* self, NiAVObject* const& object)
{
	if (object && BSFixedString_QLength(&object->name))
	{
		hkVector4 pos;
		pos.m_quad.m128_f32[0] = object->translate[0] * fBS2HkScaleSC_f;
		pos.m_quad.m128_f32[1] = object->translate[1] * fBS2HkScaleSC_f;
		pos.m_quad.m128_f32[2] = object->translate[2] * fBS2HkScaleSC_f;
		pos.m_quad.m128_f32[3] = 0.0f;
		if (object->name.pData == StabilityFrontC_f.pData)
		{
			self->points->front.m_quad = pos.m_quad;
		}
		else if (object->name.pData == StabilityBackC_f.pData)
		{
			self->points->back.m_quad = pos.m_quad;
		}
		else if (object->name.pData == StabilityLeftC_f.pData)
		{
			self->points->left.m_quad = pos.m_quad;
		}
		else if (object->name.pData == StabilityRightC_f.pData)
		{
			self->points->right.m_quad = pos.m_quad;
		}
	}
	return 1;
}
}   // namespace f4m_141e17b00

// @f4 0x141e17c00
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_39e3075390aa3a95e547f87d3239eff7> >   bstarray.h:712
namespace f4m_141e17c10 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_39e30753_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_39e30753_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141e17c10

// @f4 0x141e17d20
// `anonymous namespace'::hknpBSQuadOrientationCollector::hknpBSQuadOrientationCollector   bhkquadorientationcontroller.cpp:493
namespace f4m_141e17d30 {
struct hknpBSWorld;

struct Collector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    float m98;
};

extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142e9a9c8[];

Collector* hknpBSQuadOrientationCollector_ctor(Collector* apThis, void* arWorld, float aMoveMassLimit)
{
    apThis->m0 = DAT_142c4a7d8;
    apThis->m8 = 0;
    apThis->m10 = DAT_143828670;
    apThis->m0 = DAT_142c4a818;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = DAT_143828670;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m98)[0] = aMoveMassLimit;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = DAT_142e9a9c8;
    return apThis;
}
}   // namespace f4m_141e17d30

// @f4 0x141e17e10
// `anonymous namespace'::hknpBSQuadOrientationCollector::~hknpBSQuadOrientationCollector
namespace f4m_141e17e20 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void hknpBSQuadOrientationCollector_dtor(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141e17e20

// @f4 0x141e17e20
// bhkQuadOrientationController::operator delete   bhkquadorientationcontroller.h:26
namespace f4m_141e17e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkQuadOrientationController_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141e17e30

// @f4 0x141e17e60
// bhkQuadOrientationController::`scalar deleting destructor'
namespace f4m_141e17e70 {
extern const void* const DAT_142e9a8c8[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkQuadOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkQuadOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e9a8c8;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141e17e70

// @f4 0x141e17ec0
// `anonymous namespace'::hknpBSQuadOrientationCollector::`scalar deleting destructor'
namespace f4m_141e17ed0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSQuadOrientationCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_141e17ed0

// @f4 0x141e17f20
// `anonymous namespace'::hknpBSQuadOrientationCollector::addHit   bhkquadorientationcontroller.cpp:494
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141e17f30 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo


// src: PC_PDB_2019 collision result layout and member names.
struct hknpBodyId
{
    int m_value;
};

class hknpCollisionQueryType
{
public:
    enum Enum
    {
        UNDEFINED
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkUint32 m_materialId;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: RTTI collector type and PC_PDB_2019 callee signature.
class hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    std::aligned_storage<0x28, 8>::type m_queryCollectorState;
    hknpCollisionResult m_hit;
};

// src: PC_PDB_2019 callee names.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned names from the physics body and motion lookups.
struct hknpBody
{
    enum Flags
    {
        NON_DYNAMIC = 0x05,
        TRIGGER_VOLUME = 0x10
    };

    hkTransformf m_transform;
    hkFlags<Flags, hkUint32> m_flags;

    hkBool32 isTriggerVolume() const { return m_flags.anyIsSet(TRIGGER_VOLUME); }
    hkBool32 isStaticOrKeyframed() const { return m_flags.anyIsSet(NON_DYNAMIC); }
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_broadPhaseId;
    hkUint32 m_materialInfo;
    hkPadSpu<int> m_motionId;
    std::aligned_storage<0x24, 4>::type m_bodyState;
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    std::aligned_storage<0x58, 8>::type m_motionState;
};

// src: reasoned name for scoped access to the world buffers.
class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId)
    {
        hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.m_value];
    }

    __forceinline const hknpMotion& getMotion(hkPadSpu<int> motionId)
    {
        hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motions[motionId.val()];
    }

private:
    std::aligned_storage<0x20, 8>::type m_worldState;
    hknpBody* m_bodies;
    std::aligned_storage<0xB8, 8>::type m_bodyManagerState;
    hknpMotion* m_motions;
    std::aligned_storage<0x5A8, 8>::type m_simulationState;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkWorld
{
public:
    hknpWorld* getWorld() const { return m_world; }

private:
    std::aligned_storage<0x60, 8>::type m_wrapperState;
    hknpWorld* m_world;
};

namespace
{
// src: reasoned names for the collision layers filtered by this collector.
enum CollisionLayer
{
    LAYER_MASK = 0x7F,
    CLUTTER = 4,
    WEAPON = 5,
    PROJECTILE = 6,
    LARGE_CLUTTER = 0x1D,
    CHARACTER_CONTROLLER = 0x1E,
    BIPED_NO_CONTROLLER = 0x21
};

class hknpBSQuadOrientationCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    const bhkWorld* m_world;
    float m_minimumSupportMass;
};

// src: PC_PDB_2019 0x141e17f30
void hknpBSQuadOrientationCollector::addHit(const hknpCollisionResult& arHit)
{
    const hkPadSpu<hkUint32> filterInfo = arHit.m_hitBodyInfo.m_collisionFilterInfo;
    const hknpBody& body = m_world->getWorld()->getBody(arHit.m_hitBodyInfo.m_bodyId);
    if (body.isTriggerVolume())
        return;

    switch (static_cast<CollisionLayer>(filterInfo.val() & LAYER_MASK))
    {
    case CLUTTER:
    case WEAPON:
    case PROJECTILE:
    case LARGE_CLUTTER:
    {
        const hknpMotion& motion = m_world->getWorld()->getMotion(body.m_motionId);
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4>(motion.m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverseInertiaAndMass.getComponent<3>());
        const float supportMass = mass.getReal();
        if (body.isStaticOrKeyframed() || supportMass > m_minimumSupportMass)
            hknpClosestHitCollector::addHit(arHit);
        return;
    }
    case CHARACTER_CONTROLLER:
    case BIPED_NO_CONTROLLER:
        return;
    default:
        hknpClosestHitCollector::addHit(arHit);
        return;
    }
}
}
}   // namespace f4m_141e17f30
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142b149d0
// `anonymous namespace'::`dynamic initializer for 'StabilityBackC''   bhkquadorientationcontroller.cpp:42
namespace f4m_142b149e0 {
class BSFixedString;

extern BSFixedString StabilityBackC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StabilityBackC();
extern int atexit_f(void (*cleanup)());

void init_StabilityBackC()
{
    BSFixedString_ctor(&StabilityBackC_f, "P-CCStabilityBack");
    atexit_f(destroy_StabilityBackC);
}
}   // namespace f4m_142b149e0

// @f4 0x142b14a00
// `anonymous namespace'::`dynamic initializer for 'StabilityFrontC''   bhkquadorientationcontroller.cpp:41
namespace f4m_142b14a10 {
class BSFixedString;

extern BSFixedString StabilityFrontC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StabilityFrontC();
extern int atexit_f(void (*cleanup)());

void init_StabilityFrontC()
{
    BSFixedString_ctor(&StabilityFrontC_f, "P-CCStabilityFront");
    atexit_f(destroy_StabilityFrontC);
}
}   // namespace f4m_142b14a10

// @f4 0x142b14a30
// `anonymous namespace'::`dynamic initializer for 'StabilityLeftC''   bhkquadorientationcontroller.cpp:43
namespace f4m_142b14a40 {
class BSFixedString;

extern BSFixedString StabilityLeftC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StabilityLeftC();
extern int atexit_f(void (*cleanup)());

void init_StabilityLeftC()
{
    BSFixedString_ctor(&StabilityLeftC_f, "P-CCStabilityLeft");
    atexit_f(destroy_StabilityLeftC);
}
}   // namespace f4m_142b14a40

// @f4 0x142b14a60
// `anonymous namespace'::`dynamic initializer for 'StabilityRightC''   bhkquadorientationcontroller.cpp:44
namespace f4m_142b14a70 {
class BSFixedString;

extern BSFixedString StabilityRightC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StabilityRightC();
extern int atexit_f(void (*cleanup)());

void init_StabilityRightC()
{
    BSFixedString_ctor(&StabilityRightC_f, "P-CCStabilityRight");
    atexit_f(destroy_StabilityRightC);
}
}   // namespace f4m_142b14a70

// @f4 0x142b14a90
// `anonymous namespace'::`dynamic initializer for 'bUseCastFromOffset''   bhkquadorientationcontroller.cpp:39
namespace f4m_142b14aa0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438637d8;   // INISetting "bUseCastFromOffset:Havok"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseCastFromOffset();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCastFromOffset:Havok": registers it with the INISettingCollection.
// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at DAT_1438637d8)
void InitINISetting_bUseCastFromOffset_Havok()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438637d8);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseCastFromOffset);
}
}   // namespace f4m_142b14aa0

// @f4 0x142b14af0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b14b00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b14b00

// @f4 0x142b14b10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b14b20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465772e4;
extern float DAT_1465772e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465772e4 = fBS2HkScaleSC_f;
	DAT_1465772e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b14b20

// @f4 0x142c00a10
// `anonymous namespace'::`dynamic atexit destructor for 'StabilityBackC''
namespace f4m_142c00a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityBackC_f;
void BSFixedString_dtor(void *object);

void destroy_StabilityBackC() { BSFixedString_dtor(&StabilityBackC_f); }
}   // namespace f4m_142c00a20

// @f4 0x142c00a20
// `anonymous namespace'::`dynamic atexit destructor for 'StabilityFrontC''
namespace f4m_142c00a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityFrontC_f;
void BSFixedString_dtor(void *object);

void destroy_StabilityFrontC() { BSFixedString_dtor(&StabilityFrontC_f); }
}   // namespace f4m_142c00a30

// @f4 0x142c00a30
// `anonymous namespace'::`dynamic atexit destructor for 'StabilityLeftC''
namespace f4m_142c00a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityLeftC_f;
void BSFixedString_dtor(void *object);

void destroy_StabilityLeftC() { BSFixedString_dtor(&StabilityLeftC_f); }
}   // namespace f4m_142c00a40

// @f4 0x142c00a40
// `anonymous namespace'::`dynamic atexit destructor for 'StabilityRightC''
namespace f4m_142c00a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityRightC_f;
void BSFixedString_dtor(void *object);

void destroy_StabilityRightC() { BSFixedString_dtor(&StabilityRightC_f); }
}   // namespace f4m_142c00a50

// @f4 0x142c00a50
// `anonymous namespace'::`dynamic atexit destructor for 'bUseCastFromOffset''
namespace f4m_142c00a60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438637d8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at DAT_1438637d8)
void DestroyINISetting_bUseCastFromOffset_Havok()
{
	DAT_1438637d8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438637d8));
	Setting_dtor(&DAT_1438637d8);
}
}   // namespace f4m_142c00a60
