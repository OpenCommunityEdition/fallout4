#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7e9e0
// hclBonePlanesConstraintSet::getTransformSetUsage   hclboneplanesconstraintsetcpu.cpp:113
namespace f4m_141f7e9f0 {
struct hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSLATION = 0,
        COMPONENT_ROTATION = 1,
    };
};

class hclTransformSetUsageTracker {
public:
    void flagTransformRead(unsigned int setIdx, unsigned int transformIdx, hclTransformSetUsage::Component comp);
};

struct Entry32_f7e9f0 {
    char pad[0x12];
    hkUint16 m_idx;
    char pad2[0x20 - 0x14];
};

struct Obj_141f7e9f0 {
    char pad[0x20];
    hkArray<Entry32_f7e9f0> m_entries;
    unsigned int m_setIdx;

    void hclBonePlanesConstraintSet_getTransformSetUsage(hclTransformSetUsageTracker* tracker);
};

void Obj_141f7e9f0::hclBonePlanesConstraintSet_getTransformSetUsage(hclTransformSetUsageTracker* tracker) {
    const int n = m_entries.getSize();
    const Entry32_f7e9f0* entry = m_entries.begin();
    for (int i = 0; i < n; ++i, ++entry) {
        tracker->flagTransformRead(m_setIdx, entry->m_idx, hclTransformSetUsage::COMPONENT_ROTATION);
    }
}
}   // namespace f4m_141f7e9f0

// @f4 0x141f7ea50
// hclBonePlanesConstraintSet::apply   hclboneplanesconstraintsetcpu.cpp:47
namespace f4m_141f7ea60 {
// When a_amount is positive, forwards to hclBonePlanesConstraintSet_applyBonePlanes (a_alternate set) or hclBonePlanesConstraintSet_applyBonePlanes_2 with the same arguments.

void hclBonePlanesConstraintSet_applyBonePlanes(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount);
void hclBonePlanesConstraintSet_applyBonePlanes_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount);

void hclBonePlanesConstraintSet_apply(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount, bool a_alternate)
{
	if (a_amount > 0.0f) {
		if (a_alternate)
			hclBonePlanesConstraintSet_applyBonePlanes(a_arg1, a_arg2, a_arg3, a_arg4, a_amount);
		else
			hclBonePlanesConstraintSet_applyBonePlanes_2(a_arg1, a_arg2, a_arg3, a_arg4, a_amount);
	}
}
}   // namespace f4m_141f7ea60

// @f4 0x141f7eaa0
// hclBonePlanesConstraintSet::applyBonePlanes<hclConstraintSet::EmptyFunctor>   hclboneplanesconstraintsetcpu.cpp:62
namespace f4m_141f7eab0 {
extern __m128 DAT_143828470;
extern const __m128 DAT_142ea79a0;

struct Transform4 {
    __m128 column0;  // +0x00
    __m128 column1;  // +0x10
    __m128 column2;  // +0x20
    __m128 column3;  // +0x30
};

struct TransformSet {
    void* unk00;
    void* unk08;
    Transform4* transforms;  // +0x10
};

struct SimulationInput {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    TransformSet** transformSets;  // +0x40
};

struct ParticleState {
    void* unk00;
    void* unk08;
    void* unk10;
    __m128* positions;  // +0x18
};

struct PlaneConstraint {
    __m128 plane;              // +0x00: normal in xyz, offset in w
    uint16_t particleIndex;    // +0x10
    uint16_t transformIndex;   // +0x12
    float stiffness;           // +0x14
    uint64_t unk18;
};

inline __m128 RotateDirection(const Transform4& transform, const __m128& direction)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(direction, direction, 0x00), transform.column0),
                                 _mm_mul_ps(_mm_shuffle_ps(direction, direction, 0x55), transform.column1)),
                      _mm_mul_ps(_mm_shuffle_ps(direction, direction, 0xaa), transform.column2));
}

inline __m128 TransformPosition(const Transform4& transform, const __m128& point)
{
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x00), transform.column0), transform.column3),
                                 _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), transform.column1)),
                      _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), transform.column2));
}

inline __m128 Dot3(const __m128& a, const __m128& b)
{
    __m128 product = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x00), _mm_shuffle_ps(product, product, 0x55)),
                      _mm_shuffle_ps(product, product, 0xaa));
}

inline __m128 BroadcastW(const __m128& value)
{
    __m128 w = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&DAT_142ea79a0)), value);
    w = _mm_or_ps(_mm_shuffle_ps(w, w, 0x4e), w);
    return _mm_or_ps(_mm_shuffle_ps(w, w, 0xb1), w);
}

inline __m128 Select(const __m128& mask, const __m128& whenSet, const __m128& whenClear)
{
    return _mm_or_ps(_mm_and_ps(whenSet, mask), _mm_andnot_ps(mask, whenClear));
}

struct PlaneConstraintSet {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    PlaneConstraint* constraints;  // +0x20
    int32_t constraintCount;       // +0x28
    int32_t unk2C;
    int32_t transformSetIndex;     // +0x30

    void hclBonePlanesConstraintSet_applyBonePlanes_2(ParticleState* state, SimulationInput* input, void* context, float strength);
};

void PlaneConstraintSet::hclBonePlanesConstraintSet_applyBonePlanes_2(ParticleState* state, SimulationInput* input, void* context, float strength)
{
    int32_t count = constraintCount;
    const TransformSet* transformSet = input->transformSets[transformSetIndex];
    __m128* positions = state->positions;
    const PlaneConstraint* constraint = constraints;
    for (int32_t i = 0; i < count; ++i, ++constraint) {
        const __m128 zero = DAT_143828470;
        __m128& position = positions[constraint->particleIndex];
        const __m128 normal = RotateDirection(transformSet->transforms[constraint->transformIndex], constraint->plane);
        const __m128 origin = TransformPosition(transformSet->transforms[constraint->transformIndex], zero);
        const __m128 distance = _mm_add_ps(Dot3(_mm_sub_ps(position, origin), normal), BroadcastW(constraint->plane));
        const __m128 scale = _mm_set1_ps(strength * constraint->stiffness);
        const __m128 inside = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(distance), 31));
        position = Select(inside, _mm_add_ps(_mm_mul_ps(_mm_mul_ps(scale, _mm_sub_ps(_mm_setzero_ps(), distance)), normal), position), position);
    }
}
}   // namespace f4m_141f7eab0
