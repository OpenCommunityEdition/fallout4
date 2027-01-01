#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"

// @f4 0x1401fe300
// <lambda_2bee559721ad5bbc999a8fee8f7b092c>::operator()   workshop.cpp:836
namespace f4m_1401fe310 {
// addr: 0x1401fe310
// src: reasoned from the shipped code layout

// The low half of refAndLock is the reference count, the high half a lock count.
struct RefCountFields_1401fe310 {
    uint16_t refCount;
    uint16_t lockCount;
};

// A reference-counted engine object.  Slot 3 of its vtable destroys it.
class RefObject_1401fe310 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();

    union {
        long refAndLock;
        RefCountFields_1401fe310 counts;
    };
};

// One workshop entry: 128 bytes with a reference-counted object at 0x50.
struct WorkshopEntry_1401fe310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefObject_1401fe310* object;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct WorkshopEntryArray_1401fe310 {
    WorkshopEntry_1401fe310* data;
    int32_t count;
};

// Remove the entry at the given index, releasing its object and moving the last
// entry into the hole.  src: PC_PDB_2019 0x1401fe310
int lambda_2bee5597_op_call(WorkshopEntryArray_1401fe310** capture, int removeIndex)
{
    WorkshopEntryArray_1401fe310* array = *capture;
    int index = removeIndex;
    WorkshopEntry_1401fe310* entry = &array->data[index];
    RefObject_1401fe310* object = entry->object;
    if (object != 0 && object->counts.lockCount != 0) {
        for (;;) {
            uint32_t old = (uint32_t)object->refAndLock;
            uint32_t next = (old & 0xffff0000u) | ((old - 1) & 0xffffu);
            if (_InterlockedCompareExchange(&object->refAndLock, (long)next, (long)old) == (long)old) {
                if ((next & 0xffffu) == 0)
                    object->DeleteThis();
                break;
            }
        }
    }
    entry->object = 0;
    if (--array->count != index) {
        const uint64_t* src = reinterpret_cast<const uint64_t*>(&array->data[array->count]);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&array->data[index]);
        for (int n = 0; n < 16; ++n)
            dst[n] = src[n];
    }
    return 1;
}
}   // namespace f4m_1401fe310

// @f4 0x1401fe910
// `anonymous namespace'::ComputeBodyTransf   workshop.cpp:950
namespace f4m_1401fe920 {
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct PackedRotation
{
    __m128 row[3];

    __m128 rotate(__m128 v) const
    {
        // Q14: Broadcast the lanes and weight the basis in XYZ order.
        PackedRotation lanes;
        lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
        lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
        lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
        PackedRotation weighted;
        weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
        weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
        weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
        return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
    }
};

struct AffineMatrix
{
    PackedRotation rotation;
    __m128 origin;
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline __m128 InverseRotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    // Q14: Keep the Y product by reference so the inverse translation accumulates X first.
    const __m128 &y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs
{
    __m128 abLow;
    __m128 abHigh;
    __m128 cdLow;
    __m128 cdHigh;
    __m128 translation;
    static TransposePairs Load(const NiTransform &world)
    {
        TransposePairs pairs;
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
        __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
        __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
        pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
        pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
        pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
        pairs.translation = _mm_load_ps(&world.m_Translate.x);
        pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
        return pairs;
    }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs)
{
    NiMatrix3 &rotation = dest.m_Rotate;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
    __m128 offset = InverseRotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline PackedRotation loadRotation(const NiTransform &src)
{
    PackedRotation value;
    value.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    value.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    value.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src)
{
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static inline void Compose(NiTransform &result, const NiTransform &left, const NiTransform &right)
{
    AffineMatrix product;
    PackedRotation basis = loadRotation(left);
    PackedRotation input;
    input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
    input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
    product.rotation.row[0] = basis.rotate(input.row[0]);
    input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
    product.rotation.row[1] = basis.rotate(input.row[1]);
    product.rotation.row[2] = basis.rotate(input.row[2]);
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    __m128 position = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = Rotate(left.m_Rotate, position);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
    result.m_fScale = 1.0f;
    storeTransform(result, product);
}

extern const __m128 vHk2BSScaleSC, vBS2HkScaleSC;
class bhkNPCollisionObject
{
  public:
    bool GetTransform(hkTransformf &arTransf) const;
};
class NiAVObject
{
  public:
    char objectNet[0x28];
    NiAVObject *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

static inline void FromPhysics(NiTransform &dest, const hkTransformf &body)
{
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_and_ps(body.getColumn(0).m_quad, DirectX_g_XMMask3));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_and_ps(body.getColumn(1).m_quad, DirectX_g_XMMask3));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_and_ps(body.getColumn(2).m_quad, DirectX_g_XMMask3));
    __m128 scale = _mm_and_ps(_mm_load_ps(&dest.m_Translate.x), DirectX_g_XMMaskW);
    __m128 pos = _mm_mul_ps(body.getTranslation().m_quad, vHk2BSScaleSC);
    _mm_store_ps(&dest.m_Translate.x,
                 _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(pos))));
    dest.m_fScale = 1.f;
}

static inline void ToPhysics(hkTransformf &out, const NiTransform &src)
{
    out.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    out.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    out.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    __m128 scaled = _mm_mul_ps(_mm_load_ps(&src.m_Translate.x), vBS2HkScaleSC);
    out.getTranslation().m_quad = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(scaled), _mm_castps_si128(_mm_load_ps(DirectX_g_XMIdentityR3))));
}

// src: PC_PDB_2019 0x1401fe920
void ComputeBodyTransf(NiAVObject *ap3D, const NiTransform &arCurTransf, const bhkNPCollisionObject &arBody,
                       hkTransformf &arBodyTransfOUT)
{
    if (!ap3D)
        return;
    hkTransformf bodyTransf;
    arBody.GetTransform(bodyTransf);
    NiTransform worldTransformCol;
    worldTransformCol.m_fScale = 1.f;
    {
        NiTransform worldTransfInv;
        worldTransfInv.m_fScale = 1.f;
        FromPhysics(worldTransformCol, bodyTransf);
        InvertTransform(worldTransfInv, TransposePairs::Load(ap3D->m_kWorld));
        Compose(worldTransformCol, worldTransfInv, worldTransformCol);
    }
    {
        const NiTransform &collisionOffsetTransf = worldTransformCol;
        NiTransform curColTransf = arCurTransf * collisionOffsetTransf;
        ToPhysics(arBodyTransfOUT, curColTransf);
    }
}
}   // namespace f4m_1401fe920
