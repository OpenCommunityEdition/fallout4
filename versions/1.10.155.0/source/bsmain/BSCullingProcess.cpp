#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include "Setting.h"

// @f4 0x141ccb840
// CullingJob::QBatchEnabled   bscullingprocess.cpp:1119
namespace f4m_141ccb850 {
extern uint8_t DAT_14384e778;

uint32_t CullingJob_QBatchEnabled()
{
    return DAT_14384e778;
}
}   // namespace f4m_141ccb850

// @f4 0x141ccb850
// CullingJob::BeginBatch   bscullingprocess.cpp:1123
namespace f4m_141ccb860 {
struct Manager_141ccb860 { char pad[0x40]; char sub[8]; };

extern Manager_141ccb860* DAT_146098e30;

void BSJobs_JobList_Wait(void* sub);

void CullingJob_BeginBatch()
{
    BSJobs_JobList_Wait(DAT_146098e30->sub);
}
}   // namespace f4m_141ccb860

// @f4 0x141ccb870
// CullingJob::EndBatch   bscullingprocess.cpp:1134
namespace f4m_141ccb880 {
extern void* DAT_146098e30;
void CullingJob_BatchCull_EndBatch(void*);

void CullingJob_EndBatch()
{
    CullingJob_BatchCull_EndBatch(DAT_146098e30);
}
}   // namespace f4m_141ccb880

// @f4 0x141ccb890
// CullingJob::WaitBatch   bscullingprocess.cpp:1138
namespace f4m_141ccb8a0 {
extern void* DAT_146098e30;
void CullingJob_BatchCull_WaitBatch(void*);

void CullingJob_WaitBatch()
{
    CullingJob_BatchCull_WaitBatch(DAT_146098e30);
}
}   // namespace f4m_141ccb8a0

// @f4 0x141ccb8b0
// CullingJob::AddGroupToBatch   bscullingprocess.cpp:1130
namespace f4m_141ccb8c0 {
extern "C" void* DAT_146098e30;
extern "C" void CullingJob_BatchCull_AddGroupToBatch(void* self, void* a2, uint8_t a3, uint8_t a4, void* a5, void* a6, void* a7);

extern "C" void CullingJob_AddGroupToBatch(void* a1, uint8_t a2, uint8_t a3, void* a4, void* a5, void* a6)
{
    CullingJob_BatchCull_AddGroupToBatch(DAT_146098e30, a1, a2, a3, a4, a5, a6);
}
}   // namespace f4m_141ccb8c0

// @f4 0x141ccb8f0
// BSCuller::~BSCuller   bscullingprocess.cpp:114
namespace f4m_141ccb900 {
// Does nothing (an empty override or callback).
void BSCuller_dtor()
{
}
}   // namespace f4m_141ccb900

// @f4 0x141ccb900
// BSCuller::SetClipPlanes   bscullingprocess.cpp:132
namespace f4m_141ccb910 {
// BSCuller_SetClipPlanes copies a fixed 96-byte block as six 16-byte chunks.
// Source may be unaligned; the destination is 16-byte aligned.
void BSCuller_SetClipPlanes(__m128* dst, const __m128* src) {
    // Byte distance from the advancing source pointer to the destination block.
    ptrdiff_t dstOffset = (char*)dst - (const char*)src;
    size_t remaining = 6;

    while (remaining--) {
        __m128 chunk = _mm_loadu_ps((const float*)src);
        ++src;
        *(__m128*)((char*)src + dstOffset - 16) = chunk;
    }
}
}   // namespace f4m_141ccb910

// @f4 0x141ccb930
// BSCuller::Add   bscullingprocess.cpp:145
namespace f4m_141ccb940 {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
  bool flagged() const { return ((flags >> 11) & 1) != 0; }
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x158 - 0x110];
  unsigned char type;
};
struct BoundInstance {
  unsigned char transforms[0xc0];
  NiBound bound;
  unsigned char instanceState[0x20];
};
struct InstancedGeometry : BSGeometry {
  unsigned char instanceState[0x1c0 - 0x160];
  BoundInstance *instances;
  unsigned char storage[8];
  unsigned instanceCount;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct CullingWork {
  unsigned char state[0x60];
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  unsigned char batchState[8];
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void putBound(const NiBound &bound) {
    unsigned group = count / 4;
    unsigned lane = count - group * 4;
    float *row = bounds + static_cast<size_t>(group * 4) * 4 + lane;
    row[0] = bound.x;
    row[4] = bound.y;
    row[8] = bound.z;
    row[12] = bound.radius;
  }
  void finish(unsigned flagged) {
    entries[count].flagged = static_cast<unsigned char>(flagged);
    entries[count].first = first;
    entries[count].second = second;
    entries[count].third = third;
    ++count;
    first = 0;
    second = 0;
    third = 0;
  }
};
bool BSPreCulledObjects_QEnabled();
int BSCuller_Add(CullingWork *work, NiAVObject *object, const NiBound &bound,
                  int start) {
  int next = -1;
  bool skip = BSPreCulledObjects_QEnabled() && !work->skipOverride;
  if (start < 0) {
    work->objects[work->count] = object;
    work->putBound(bound);
    work->finish(object->flagged() || skip);
  }
  if (!skip && object->IsGeometry() && object->IsGeometry()->type == 15) {
    InstancedGeometry *geometry = static_cast<InstancedGeometry *>(object);
    unsigned i = start > 0 ? start : 0;
    for (; i < geometry->instanceCount; ++i) {
      if (work->count >= 512)
        break;
      const NiBound &instance = geometry->instances[i].bound;
      work->objects[work->count] = 0;
      work->putBound(instance);
      work->finish(object->flagged());
    }
    if (i < geometry->instanceCount)
      next = i;
  }
  return next;
}
}   // namespace f4m_141ccb940

// @f4 0x141ccbbe0
// BSCuller::Process   bscullingprocess.cpp:248
namespace f4m_141ccbbf0 {
struct Object;
struct Type1_3a60;

struct Object
{
	char pad00[0x3a60];
	Type1_3a60* p3a60;
	unsigned int u3a68;
	char pad3a6c[0x3];
	unsigned char u3a6f;
};

struct Type1_3a60
{
	char pad00[0xc4];
	unsigned int uc4;
};

unsigned char BSPreCulledObjects_QEnabled();
void BSCuller_ProcessCompoundFrustum(Object*, unsigned int);
void BSCuller_ProcessVectorFrustum(Object*, unsigned int);

void BSCuller_Process(Object* apThis, unsigned char auiArg1)
{
	if (apThis->u3a68 > 0)
	{
	unsigned char r0 = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)r0 || apThis->u3a6f)
	{
	Type1_3a60* v0 = apThis->p3a60;
	if (v0)
	{
	if (v0->uc4)
	{
	BSCuller_ProcessCompoundFrustum(apThis, (unsigned char)((unsigned char)auiArg1));
	return;
	}
	}
	BSCuller_ProcessVectorFrustum(apThis, (unsigned char)((unsigned char)auiArg1));
	}
	}
}
}   // namespace f4m_141ccbbf0

// @f4 0x141ccbc60
// BSCuller::TestSingle   bscullingprocess.cpp:267
namespace f4m_141ccbc70 {
// src: PC_PDB_2019 0x141ccbc70
// BSCuller::TestSingle (BSMain/BSCullingProcess.cpp): tests one object's world bound against the culler's six frustum
// planes, then against the compound frustum when one is set.

// src: PC_PDB_2019 (NiBound: center and radius)
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 00
    float m_fRadius;      // 0c
};

// src: PC_PDB_2019 (DirectX::XMFLOAT4A)
namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};
}

// src: PC_PDB_2019 (NiAVObject, the world bound only)
class NiAVObject
{
public:
    char objectBase[0xb0];    // 00 NiObjectNET, parent, local and world transforms
    NiBound m_kWorldBound;    // b0
};

// src: PC_PDB_2019 (BSCompoundFrustum, the fields this function reads; reasoned field names)
class BSCompoundFrustum
{
public:
    bool Process(NiAVObject* apObject);

    char frustumData[0xc4];   // 00
    unsigned int uiNumOps;    // c4
    char pad[0xcc - 0xc8];    // c8
    bool bSkipViewFrustum;    // cc
};

// src: PC_PDB_2019 (BSCuller, the fields this function uses)
class BSCuller
{
public:
    bool TestSingle(NiAVObject& aObject);

    bool TestSphere(const DirectX::XMFLOAT4A& arSphere) const
    {
        bool bInside = true;
        for (unsigned int i = 0; i < 6 && bInside; ++i)
        {
            const DirectX::XMFLOAT4A& kPlane = kPlanes[i];
            bInside = kPlane.x * arSphere.x + kPlane.y * arSphere.y + kPlane.z * arSphere.z - kPlane.w + arSphere.w > 0.0f;
        }
        return bInside;
    }

    DirectX::XMFLOAT4A kPlanes[6];          // 0000
    char cullData[0x3a60 - 0x60];           // 0060 sphere bounds, objects, flags
    BSCompoundFrustum* pCompoundFrustum;    // 3a60
};

// src: PC_PDB_2019 0x141ccbc70
bool BSCuller::TestSingle(NiAVObject& aObject)
{
    DirectX::XMFLOAT4A kBound = reinterpret_cast<const DirectX::XMFLOAT4A&>(aObject.m_kWorldBound);
    if (pCompoundFrustum && pCompoundFrustum->uiNumOps)
    {
        if ((pCompoundFrustum->bSkipViewFrustum || TestSphere(kBound)) && pCompoundFrustum->Process(&aObject))
            return true;
        return false;
    }
    return TestSphere(kBound);
}
}   // namespace f4m_141ccbc70

// @f4 0x141ccbdc0
// BSCuller::ProcessVectorFrustum   bscullingprocess.cpp:284
namespace f4m_141ccbdd0 {
#define NDEBUG

using namespace DirectX;
using namespace DirectX::PackedVector;

class NiAVObject;
class BSCompoundFrustum;

extern const __m128 DirectX_g_XMZero;
extern const __m128 DirectX_g_XMOne; // DirectX::g_XMOne
extern const __m128 DAT_142e31130;
extern const __m128i DAT_142e31140;

// src: PC_PDB_2019 0x141ccbdd0
class BSCuller
{
public:
    struct GeometryFlags
    {
        bool bCullResults;
        bool bAlwaysRender;
        bool bBeginGroupingAlphas;
        bool bEndGroupingAlphas;
        bool bNoSortGroupedAlphas;
    };

    XMFLOAT4A kPlanes[6];
    XMFLOAT4A fpSphereBounds[512];
    NiAVObject* pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned int uiSize;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
    bool bIgnorePrecull;

private:
    void ProcessVectorFrustum(bool abUsePreviousResults);
};

// src: PC_PDB_2019 0x141ccbdd0
void BSCuller::ProcessVectorFrustum(bool abUsePreviousResults)
{
    __m128 planes[6];
    __m128 wideplanes[6][4];
    bool btempresult[4];
    const __m128 vZero = DirectX_g_XMZero;
    const __m128 vOne = DirectX_g_XMOne;

    planes[0] = XMLoadFloat4A(&kPlanes[0]);
    planes[1] = XMLoadFloat4A(&kPlanes[1]);
    planes[2] = XMLoadFloat4A(&kPlanes[2]);
    planes[3] = XMLoadFloat4A(&kPlanes[3]);
    planes[4] = XMLoadFloat4A(&kPlanes[4]);
    planes[5] = XMLoadFloat4A(&kPlanes[5]);

    for (int i = 0; i < 6; ++i)
    {
        wideplanes[i][0] = _mm_shuffle_ps(planes[i], planes[i], 0);
        wideplanes[i][1] = _mm_shuffle_ps(planes[i], planes[i], 0x55);
        wideplanes[i][2] = _mm_shuffle_ps(planes[i], planes[i], 0xaa);
        wideplanes[i][3] = _mm_shuffle_ps(planes[i], planes[i], 0xff);
    }

    bool& rUsePrevious = abUsePreviousResults; // Q14: alias for the flag, kept for the bytes (the PDB lists no such local)
    bool usePreviousResults = rUsePrevious; // Q14: snapshot of the flag at entry, kept for the bytes (the PDB lists no such local); without the snapshot and alias the text is still 946 B but the final test combines in the wrong register

    for (unsigned int i = 0; i < uiSize; i += 4)
    {
        rUsePrevious = !usePreviousResults;
        bool bTest = false;
        for (int j = 0; j < 4; ++j)
            bTest |= !(pFlags[i + j].bCullResults | pFlags[i + j].bAlwaysRender);
        bTest |= rUsePrevious;
        if (bTest)
        {
            // Q14: keep four bounds together for the bytes. Separate locals give 945 vs 946 bytes and change the first multiply.
            __m128 bounds[4];
            bounds[0] = XMLoadFloat4A(&fpSphereBounds[i]);
            bounds[1] = XMLoadFloat4A(&fpSphereBounds[i + 1]);
            bounds[2] = XMLoadFloat4A(&fpSphereBounds[i + 2]);
            bounds[3] = XMLoadFloat4A(&fpSphereBounds[i + 3]);
            __m128 result = vOne;
            for (int j = 0; j < 6; ++j)
            {
                __m128 dist = _mm_add_ps(_mm_mul_ps(bounds[0], wideplanes[j][0]),
                                         _mm_mul_ps(wideplanes[j][1], bounds[1]));
                dist = _mm_add_ps(dist, _mm_mul_ps(wideplanes[j][2], bounds[2]));
                dist = _mm_sub_ps(dist, wideplanes[j][3]);
                dist = _mm_add_ps(dist, bounds[3]);

                __m128 inside = _mm_cmple_ps(vZero, dist);
                result = _mm_mul_ps(result, _mm_or_ps(_mm_andnot_ps(inside, vZero),
                                                      _mm_and_ps(inside, vOne)));
            }

            __m128 clamped = _mm_max_ps(result, DirectX_g_XMZero);
            clamped = _mm_min_ps(clamped, DirectX_g_XMOne);
            clamped = _mm_mul_ps(clamped, DAT_142e31130);
            __m128i packed = _mm_cvttps_epi32(clamped);
            packed = _mm_and_si128(packed, DAT_142e31140);
            __m128i halves = _mm_shuffle_epi32(packed, 0xEE);
            packed = _mm_or_si128(packed, halves);
            halves = _mm_shuffle_epi32(packed, 0x55);
            halves = _mm_add_epi32(halves, halves);
            packed = _mm_or_si128(packed, halves);
            _mm_store_ss((float*)btempresult, _mm_castsi128_ps(packed));

            pFlags[i].bCullResults = pFlags[i].bAlwaysRender | btempresult[0];
            pFlags[i + 1].bCullResults = pFlags[i + 1].bAlwaysRender | btempresult[1];
            pFlags[i + 2].bCullResults = pFlags[i + 2].bAlwaysRender | btempresult[2];
            pFlags[i + 3].bCullResults = btempresult[3] | pFlags[i + 3].bAlwaysRender;
        }
    }
}
}   // namespace f4m_141ccbdd0

// @f4 0x141ccc180
// BSCuller::ProcessCompoundFrustum   bscullingprocess.cpp:356
namespace f4m_141ccc190 {
class NiBound {
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class BSCompoundFrustum {
  public:
    char frustumData[0xcc];
    bool bSkipViewFrustum;
    bool Process(const NiBound &);
};
class NiAVObject;
extern const __m128 DirectX_g_XMZero, DirectX_g_XMOne, DAT_142e31130;
extern const __m128i DAT_142e31140;
struct WidePlane {
    __m128 x, y, z, w;
};
struct Bounds4 {
    __m128 x, y, z, radius;

    explicit Bounds4(const __m128 *rows)
        : x(rows[0]), y(rows[1]), z(rows[2]), radius(rows[3]) {}
    Bounds4(__m128 a, __m128 b, __m128 c, __m128 d) : x(a), y(b), z(c), radius(d) {}
    void UnpackTo(NiBound (&bounds)[4]) const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        _mm_store_ps(&bounds[0].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0x88));
        _mm_store_ps(&bounds[1].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
        _mm_store_ps(&bounds[2].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
        _mm_store_ps(&bounds[3].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0xdd));
    }
    void Store(NiBound (&out)[4]) const {
        _mm_store_ps(&out[0].m_kCenter.x, x);
        _mm_store_ps(&out[1].m_kCenter.x, y);
        _mm_store_ps(&out[2].m_kCenter.x, z);
        _mm_store_ps(&out[3].m_kCenter.x, radius);
    }
    Bounds4 Unpack() const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        __m128 first = _mm_shuffle_ps(xyLow, zwLow, 0x88);
        __m128 second = _mm_shuffle_ps(xyLow, zwLow, 0xdd);
        __m128 third = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 fourth = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return Bounds4(first, second, third, fourth);
    }
};
struct Visibility4 {
    union {
        float packedVisibility;
        unsigned char lane[4];
    };
    void Store(__m128 v) {
        v = _mm_min_ps(_mm_max_ps(v, DirectX_g_XMZero), DirectX_g_XMOne);
        __m128i bits =
            _mm_and_si128(_mm_cvttps_epi32(_mm_mul_ps(v, DAT_142e31130)), DAT_142e31140);
        __m128i pairs = _mm_or_si128(_mm_shuffle_epi32(bits, 0xee), bits);
        __m128i odds = _mm_shuffle_epi32(pairs, 0x55);
        __m128i packed = _mm_or_si128(_mm_add_epi32(odds, odds), pairs);
        _mm_store_ss(&packedVisibility, _mm_castsi128_ps(packed));
    }
};
class BSCuller {
    struct GeometryFlags {
        // Keep the full packed visibility byte when merging the previous result.
        unsigned char bCullResults;
        bool bAlwaysRender, bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas;
    };
    // Each aligned plane or sphere row contains four floats loaded together.
    __m128 kPlanes[6], fpSphereBounds[512];
    NiAVObject *pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum *pCompoundFrustum;
    unsigned uiSize;
    bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas, bIgnorePrecull;

    unsigned NeedsTest(unsigned i) const {
        return !(pFlags[i].bCullResults | static_cast<unsigned char>(pFlags[i].bAlwaysRender));
    }
    // The low bit forces evaluation. The next four bits select individual bounds.
    __forceinline unsigned BatchMask(unsigned i, bool usePrevious) const {
        unsigned mask = NeedsTest(i + 3);
        mask = (mask << 1) | NeedsTest(i + 2);
        mask = (mask << 1) | NeedsTest(i + 1);
        mask = (mask << 1) | NeedsTest(i);
        return (mask << 1) | !usePrevious;
    }
    void ProcessCompoundFrustum(bool abUsePreviousResults);
};

// src: PC_PDB_2019 0x141ccc190
void BSCuller::ProcessCompoundFrustum(bool abUsePreviousResults) {
    if (pCompoundFrustum->bSkipViewFrustum) {
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                __declspec(align(16)) NiBound kbounds[4];
                Bounds4(fpSphereBounds + i).UnpackTo(kbounds);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if (mask & 1)
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults |=
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    } else {
        const __m128 zero = DirectX_g_XMZero, one = DirectX_g_XMOne;
        __m128 planes[6];
        for (unsigned p = 0; p < 6; ++p)
            planes[p] = kPlanes[p];
        WidePlane wideplanes[6];
        for (unsigned p = 0; p < 6; ++p) {
            __m128 plane = planes[p];
            wideplanes[p].x = _mm_shuffle_ps(plane, plane, 0x00);
            wideplanes[p].y = _mm_shuffle_ps(plane, plane, 0x55);
            wideplanes[p].z = _mm_shuffle_ps(plane, plane, 0xaa);
            wideplanes[p].w = _mm_shuffle_ps(plane, plane, 0xff);
        }
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                const Bounds4 group(fpSphereBounds + i);
                __m128 visible = one;
                for (unsigned p = 0; p < 6; ++p) {
                    __m128 x = wideplanes[p].x;
                    __m128 y = wideplanes[p].y;
                    __m128 z = wideplanes[p].z;
                    __m128 dist = _mm_mul_ps(group.y, y);
                    dist = _mm_add_ps(_mm_mul_ps(group.x, x), dist);
                    dist = _mm_add_ps(_mm_mul_ps(group.z, z), dist);
                    dist = _mm_add_ps(_mm_sub_ps(dist, wideplanes[p].w), group.radius);
                    __m128 inside = _mm_cmpge_ps(dist, zero);
                    visible = _mm_mul_ps(visible, _mm_or_ps(_mm_and_ps(inside, one),
                                                            _mm_andnot_ps(inside, zero)));
                }
                __declspec(align(16)) NiBound kbounds[4];
                group.Unpack().Store(kbounds);
                Visibility4 btempresult;
                btempresult.Store(visible);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if ((mask & 1) && btempresult.lane[j])
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults =
                            btempresult.lane[j] |
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    }
}
}   // namespace f4m_141ccc190

// @f4 0x141ccc7c0
// CullingJob::SubGroup::~SubGroup   bscullingprocess.cpp:1095
namespace f4m_141ccc7d0 {
void BSTObjectArena_Clear(void*, unsigned char);

void CullingJob_SubGroup_dtor(void* first)
{
    BSTObjectArena_Clear(first, 1);
}
}   // namespace f4m_141ccc7d0

// @f4 0x141ccc7d0
// BSCullingGroup::SetClipPlanes   bscullingprocess.cpp:487
namespace f4m_141ccc7e0 {
struct FrustumPlanesRaw {
    float planes[6][4];
};

struct FrustumPlanes {
    __m128 planes[6];
};

__declspec(align(16)) struct RenderBatch {
    FrustumPlanes frustum;
    uint8_t batchData[0x3a70 - sizeof(FrustumPlanes)];
};

template <class T, size_t ChunkCapacity>
struct ChunkedList {
    struct Chunk {
        T items[ChunkCapacity];
        Chunk* next;
    };

    struct Iterator {
        T* cur;
        Chunk* chunk;

        Iterator() : cur(0), chunk(0) {}
        Iterator(Chunk* c, T* p) : cur(c ? p : 0), chunk(c) {}

        T* operator->() const { return cur; }

        Iterator& operator++() {
            ++cur;
            if (cur >= chunk->items + ChunkCapacity) {
                chunk = chunk->next;
                if (chunk) {
                    cur = chunk->items;
                }
            }
            return *this;
        }

        bool operator!=(const Iterator& rhs) const {
            return cur != rhs.cur;
        }
    };

    Chunk* firstChunk;
    uint64_t chunkCount;
    Chunk* lastChunk;
    uint64_t capacity;
    T* endPtr;
    T* beginPtr;
    uint64_t count;

    Iterator End() const {
        T* p = endPtr;
        if (lastChunk && p >= lastChunk->items + ChunkCapacity) {
            Chunk* next = lastChunk->next;
            if (next) {
                p = next->items;
            }
        }
        Iterator it;
        it.cur = p;
        it.chunk = 0;
        return it;
    }

    Iterator Begin() const {
        return (beginPtr == endPtr) ? End() : Iterator(firstChunk, beginPtr);
    }
};

struct BatchGroup {
    ChunkedList<RenderBatch, 1> batches;
    uint64_t userData;
};

struct FrustumBatchSet {
    FrustumPlanes frustum;
    ChunkedList<BatchGroup, 16> groups;
    BatchGroup primaryBatches;
    BatchGroup secondaryBatches;
    ChunkedList<RenderBatch, 1> tertiaryBatches;

    void BSCullingGroup_SetClipPlanes(const FrustumPlanesRaw* src);
};

void FrustumBatchSet::BSCullingGroup_SetClipPlanes(const FrustumPlanesRaw* src) {
    const float (*s)[4] = src->planes;
    __m128* d = frustum.planes;
    size_t n = 6;
    do {
        *d = _mm_loadu_ps(*s);
        ++s;
        ++d;
    } while (--n != 0);

    for (ChunkedList<RenderBatch, 1>::Iterator it = primaryBatches.batches.Begin(), end = primaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = secondaryBatches.batches.Begin(), end = secondaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<BatchGroup, 16>::Iterator group = groups.Begin(), groupEnd = groups.End();
         group != groupEnd; ++group) {
        for (ChunkedList<RenderBatch, 1>::Iterator it = group->batches.Begin(), end = group->batches.End();
             it != end; ++it) {
            const __m128* ps = frustum.planes;
            __m128* pd = it->frustum.planes;
            size_t count = 6;
            do {
                *pd = *ps;
                ++ps;
                ++pd;
            } while (--count != 0);
        }
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = tertiaryBatches.Begin(), end = tertiaryBatches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }
}
}   // namespace f4m_141ccc7e0

// @f4 0x141cccc20
// BSCullingGroup::Add   bscullingprocess.cpp:565
namespace f4m_141cccc30 {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x138 - 0x110];
  void *geometry;
  unsigned char renderState[0x18];
  unsigned char type;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct __declspec(align(16)) Plane {
  float cells[4];
  Plane &operator=(const Plane &p) {
    _mm_store_ps(cells, _mm_load_ps(p.cells));
    return *this;
  }
};
struct PlaneSet {
  Plane data[6];
};
struct CullingWork {
  PlaneSet planes;
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  void *context;
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void beginGroup(bool marked) {
    first = 1;
    third = marked;
  }
};

extern int BSCuller_Add(CullingWork *, NiAVObject *, const NiBound &, int);
struct BatchPool {
  char state[0x38];
};
extern CullingWork *BSTObjectArena_Allocate(BatchPool *);
struct WorkQueue {
  BatchPool pool;
  CullingWork *current;
};
struct CullManager {
  PlaneSet planes;
  unsigned char state[0x38];
  WorkQueue objects;
  unsigned char queueState[0x40];
  WorkQueue geometry;
  void *context;
  unsigned char options[10];
  bool skipOverride;
};

void BSCullingGroup_Add(CullManager *manager, NiAVObject *object,
                   const NiBound &bound, unsigned flags) {
  BSGeometry *geometry = object->IsGeometry();
  if (geometry) {
    bool start = (flags & 4) != 0;
    bool end = (flags & 8) != 0;
    bool marked = (flags & 16) != 0;
    if (!(flags & 1) && geometry->geometry) {
      if (manager->geometry.current->count >= 512) {
        manager->geometry.current = BSTObjectArena_Allocate(&manager->geometry.pool);
        manager->geometry.current->skipOverride = manager->skipOverride;
        manager->geometry.current->planes = manager->planes;
        manager->geometry.current->context = manager->context;
      }
      if (start) {
        manager->geometry.current->beginGroup(marked);
      }
      BSCuller_Add(manager->geometry.current, object, bound, -1);
    } else if (start) {
      manager->geometry.current->beginGroup(marked);
    }
    if (end) {
      CullingWork *work = manager->geometry.current;
      if (work->first) {
        work->first = 0;
        work->third = 0;
      } else {
        work->second = 1;
      }
    }
  } else {
    if (manager->objects.current->count >= 512) {
      manager->objects.current = BSTObjectArena_Allocate(&manager->objects.pool);
      manager->objects.current->skipOverride = manager->skipOverride;
      manager->objects.current->planes = manager->planes;
      manager->objects.current->context = manager->context;
    }
    BSCuller_Add(manager->objects.current, object, bound, -1);
  }
}
}   // namespace f4m_141cccc30

// @f4 0x141ccce60
// BSCullingGroup::Process   bscullingprocess.cpp:1262
namespace f4m_141ccce70 {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};
class BSCompoundFrustum {
public:
  char pad[0xc4];
  uint32_t uiPlaneCount;
};
class BSCuller {
public:
  CullingPlanes kPlanes;
  char pad[0x3a60 - sizeof(CullingPlanes)];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  char pad2[3];
  bool bIgnorePrecull;
};
class BSCullingGroup;

struct CullerArenaAlloc {};
struct SubGroupAlloc {};

extern void BSTObjectArena_Clear(void *self, bool abFreeMemory);
inline void Destroy(BSCuller *) {}
struct SubGroup;
inline void Destroy(SubGroup *);

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->items + N) {
        page = page->next;
        if (page)
          cur = page->items;
      }
    }
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;

  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else {
      pBegin = n->items;
    }
    head->next = freePages;
    freePages = head;
    head = n;
  }
  T *EndCursor() {
    T *e = pEnd;
    if (tail && e >= tail->items + N) {
      Page *n = tail->next;
      if (n)
        e = n->items;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head);
  }
  __forceinline void Clear() {
    for (; size; --size) {
      Destroy(pBegin);
      ++pBegin;
      if (pBegin >= head->items + N)
        PopPage();
    }
    while (head)
      PopPage();
    next = &head;
    tail = 0;
    pEnd = 0;
    pBegin = 0;
  }
};

struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  char pad[8];
};

inline void Destroy(SubGroup *g) { BSTObjectArena_Clear(&g->kCullers, true); }
extern BSCuller *BSTObjectArena_Allocate(void *self);
extern bool BSPreCulledObjects_QEnabled();
extern void BSCuller_ProcessCompoundFrustum(BSCuller *self, bool abUsePreviousResults);
extern void BSCuller_ProcessVectorFrustum(BSCuller *self, bool abUsePreviousResults);
extern void BSCullingGroup_ProcessNodeCuller(BSCullingGroup *self, BSCuller &arNodeCuller,
                          void *apSubGroup);

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const void *pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void Process(bool abFirstStageOnly);
};

inline void ProcessCuller(BSCuller &c) {
  if (c.uiCount > 0) {
    if (!BSPreCulledObjects_QEnabled() || c.bIgnorePrecull) {
      if (c.pCompoundFrustum && c.pCompoundFrustum->uiPlaneCount)
        BSCuller_ProcessCompoundFrustum(&c, false);
      else
        BSCuller_ProcessVectorFrustum(&c, false);
    }
  }
}

// src: PC_PDB_2019 0x141ccce70
void BSCullingGroup::Process(bool abFirstStageOnly) {
  if (!bUseExistingVis) {
    if (kP1GeomCuller.size) {
      kP1GeomCuller.Clear();
      pCurP1 = BSTObjectArena_Allocate(&kP1GeomCuller);
      pCurP1->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCurP1->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCurP1->pCompoundFrustum = pCompoundFrustum;
    }
    kP1SubGroupA.Clear();
    for (BSCuller &c : kNodeCuller) {
      ProcessCuller(c);
      BSCullingGroup_ProcessNodeCuller(this, c, 0);
    }
  }
  if (!abFirstStageOnly) {
    for (BSCuller &c : kP2GeomCuller)
      ProcessCuller(c);
    for (BSCuller &c : kP1GeomCuller)
      ProcessCuller(c);
    for (SubGroup &g : kP1SubGroupA)
      for (BSCuller &c : g.kCullers)
        ProcessCuller(c);
  }
}
}   // namespace f4m_141ccce70

// @f4 0x141ccd510
// BSCullingGroup::AccumulatePasses   bscullingprocess.cpp:1565
namespace f4m_141ccd520 {
class Unknown141ccd520Context {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
};

bool BSMTAManager_QEnabled();
void BSMTAManager_BeginAccumulation(Unknown141ccd520Context* context);
void BSMTAManager_EndAccumulation();
void BSRenderPass_EnableBatchAllocMode(bool enable);
bool BSShaderAccumulator_IsGroupingAlphas(Unknown141ccd520Context* context);

// One 0x40-byte entry of the block list.
class Unknown141ccd520Item {
public:
    void AccumulatePassesFromArena_f(Unknown141ccd520Context* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Sixteen entries followed by the link to the next block.
struct Unknown141ccd520Block {
    Unknown141ccd520Item items[16];
    Unknown141ccd520Block* next;
};

struct Unknown141ccd520Iterator {
    Unknown141ccd520Iterator(Unknown141ccd520Item* item, Unknown141ccd520Block* block) : item(item), block(block) {}
    Unknown141ccd520Iterator(const Unknown141ccd520Iterator& other) : item(other.item), block(other.block) {}

    Unknown141ccd520Iterator& operator++()
    {
        ++item;
        if (item >= block->items + 16) {
            block = block->next;
            if (block) {
                item = block->items;
            }
        }
        return *this;
    }

    Unknown141ccd520Item* item;
    Unknown141ccd520Block* block;
};

// A queue of entries kept in linked blocks.
struct Unknown141ccd520Queue {
    Unknown141ccd520Iterator begin() const
    {
        return head == tail ? end() : Unknown141ccd520Iterator(firstBlock ? head : nullptr, firstBlock);
    }

    Unknown141ccd520Iterator end() const
    {
        Unknown141ccd520Item* item = tail;
        if (lastBlock && item >= lastBlock->items + 16 && lastBlock->next) {
            item = lastBlock->next->items;
        }
        return Unknown141ccd520Iterator(item, nullptr);
    }

    Unknown141ccd520Block* firstBlock;
    uint64_t unk08;
    Unknown141ccd520Block* lastBlock;
    uint64_t unk18;
    Unknown141ccd520Item* tail;
    Unknown141ccd520Item* head;
};

class Unknown141ccd520List {
public:
    void AccumulatePassesFromArena_2(Unknown141ccd520Context* context);

    uint64_t unk00;
};

class Unknown141ccd520 {
public:
    void BSCullingGroup_AccumulatePasses(Unknown141ccd520Context* context);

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
    uint64_t unk50;
    uint64_t unk58;
    Unknown141ccd520Queue unk60;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    Unknown141ccd520List unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    Unknown141ccd520List unk118;
};

static inline void Flush(Unknown141ccd520Context* context)
{
    if (BSShaderAccumulator_IsGroupingAlphas(context)) {
        context->Unk160();
    }
}

void Unknown141ccd520::BSCullingGroup_AccumulatePasses(Unknown141ccd520Context* context)
{
    if (BSMTAManager_QEnabled()) {
        BSMTAManager_BeginAccumulation(context);
    }
    BSRenderPass_EnableBatchAllocMode(true);
    unk118.AccumulatePassesFromArena_2(context);
    Flush(context);
    unkD8.AccumulatePassesFromArena_2(context);
    Flush(context);
    Unknown141ccd520Iterator it = unk60.begin();
    Unknown141ccd520Iterator last = unk60.end();
    for (; it.item != last.item; ++it) {
        it.item->AccumulatePassesFromArena_f(context);
    }
    Flush(context);
    BSRenderPass_EnableBatchAllocMode(false);
    if (BSMTAManager_QEnabled()) {
        BSMTAManager_EndAccumulation();
    }
}
}   // namespace f4m_141ccd520

// @f4 0x141ccd6a0
// BSCullingGroup::Cleanup   bscullingprocess.cpp:1607
namespace f4m_141ccd6b0 {
struct Object;

struct Member60_Object
{
	char data[0x38];
};

struct Member98_Object
{
	char data[0x38];
};

struct Memberd8_Object
{
	char data[0x38];
};

struct Member118_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0x60];
	Member60_Object k60;
	Member98_Object k98;
	unsigned __int64 ud0;
	Memberd8_Object kd8;
	unsigned __int64 u110;
	Member118_Object k118;
	unsigned __int64 u150;
};

void BSTObjectArena_Clear_2(void*, unsigned char);
void BSTObjectArena_Clear_3(void*, unsigned char);

void BSCullingGroup_Cleanup(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg1)
	{
	BSTObjectArena_Clear_2(&apThis->k98, 1);
	BSTObjectArena_Clear_2(&apThis->kd8, 1);
	apThis->u110 = 0;
	apThis->ud0 = 0;
	BSTObjectArena_Clear_3(&apThis->k60, 1);
	}
	if ((unsigned char)((unsigned char)auiArg2))
	{
	BSTObjectArena_Clear_2(&apThis->k118, 1);
	apThis->u150 = 0;
	}
}
}   // namespace f4m_141ccd6b0

// @f4 0x141ccd730
// BSCullingGroup::Reset   bscullingprocess.cpp:1623
namespace f4m_141ccd740 {
struct CullingWork {
    unsigned char data[0x3a70];
};
struct CullingBatch {
    unsigned char data[0x40];
    void BSTObjectArena_Clear(bool);
    ~CullingBatch() { BSTObjectArena_Clear(true); }
};
template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    void recycle() {
        Block* next = first->next;
        if (first == last) {
            write = 0;
            read = 0;
            appendLink = &first;
            last = 0;
        } else {
            read = reinterpret_cast<T*>(next);
        }
        first->next = freeBlocks;
        freeBlocks = first;
        first = next;
    }

    void pop() {
        read->~T();
        if (++read >= first->items + Capacity)
            recycle();
        --count;
    }

    void reset() {
        appendLink = &first;
        last = 0;
        write = 0;
        read = 0;
    }

};

struct WorkList {
    BlockQueue<CullingWork, 1> blocks;
    unsigned __int64 total;
};
struct CullingQueues {
    unsigned char state[0x60];
    BlockQueue<CullingBatch, 16> batches;
    WorkList lists[3];
};

void BSCullingGroup_Reset(CullingQueues* queues) {
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[0].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[1].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[2].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingBatch, 16>& queue = queues->batches;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    queues->lists[0].total = 0;
    queues->lists[1].total = 0;
    queues->lists[2].total = 0;
}
}   // namespace f4m_141ccd740

// @f4 0x141ccda50
// BSCullingGroup::InitSDM   bscullingprocess.cpp:1634
namespace f4m_141ccda60 {
void CullingJob_InitSDM();

void BSCullingGroup_InitSDM(void)
{
    CullingJob_InitSDM();
    return;
}
}   // namespace f4m_141ccda60

// @f4 0x141ccda60
// BSCullingGroup::KillSDM   bscullingprocess.cpp:1644
namespace f4m_141ccda70 {
void CullingJob_KillSDM();

void BSCullingGroup_KillSDM(void)
{
    CullingJob_KillSDM();
    return;
}
}   // namespace f4m_141ccda70

// @f4 0x141ccda70
// BSCullingGroup::CullerArenaAlloc::Allocate   bscullingprocess.cpp:1656
namespace f4m_141ccda80 {
extern void* DAT_146098e28;
void CullerArenaScrapHeap_Allocate(void*, int);

void BSCullingGroup_CullerArenaAlloc_Allocate(int apArg1)
{
    CullerArenaScrapHeap_Allocate(DAT_146098e28, apArg1);
}
}   // namespace f4m_141ccda80

// @f4 0x141ccda90
// BSCullingGroup::CullerArenaAlloc::Deallocate   bscullingprocess.cpp:1665
namespace f4m_141ccdaa0 {
extern void* DAT_146098e28;
void CullerArenaScrapHeap_Deallocate(void*, void*);

void BSCullingGroup_CullerArenaAlloc_Deallocate(void* apArg1)
{
    CullerArenaScrapHeap_Deallocate(DAT_146098e28, apArg1);
}
}   // namespace f4m_141ccdaa0

// @f4 0x141ccdcb0
// BSCullingGroup::AddP1   bscullingprocess.cpp:521
namespace f4m_141ccdcc0 {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};

class BSCompoundFrustum;
class BSGeometry;
class NiBound;
class NiAVObject;

struct CullState {
  bool planes[5];

  CullState() {
    planes[0] = false;
    planes[1] = false;
    planes[2] = false;
    planes[3] = false;
    planes[4] = false;
  }
};

class BSCuller {
public:
  CullingPlanes kPlanes;
  unsigned char frustumState[0x3060 - sizeof(CullingPlanes)];
  CullState states[512];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  bool bAlphaStarted;
  bool bAlphaStopped;
  bool bNoSortAlpha;
  bool bIgnorePrecull;

  BSCuller()
      : pCompoundFrustum(0), uiCount(0), bAlphaStarted(false),
        bAlphaStopped(false), bNoSortAlpha(false), bIgnorePrecull(false) {}
};

extern int BSCuller_Add(BSCuller *self, NiAVObject *apObj, NiBound const &aBound, int aiCombinedStart);
extern void *BSTObjectArena_Reserve(void *self);
extern void *BSTObjectArena_Reserve_2(void *self);

struct CullerArenaAlloc {};

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  void *head;
  void *next;
  void *tail;
  void *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;
};

class CullingJob {
public:
  struct SubGroupAlloc {};
  struct SubGroup {
    BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
    BSCuller *pCurrent;
  };
};

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const void *pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
             bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup);
};

__forceinline BSCuller *AllocateCuller(void *apStorage) {
  return apStorage ? new (apStorage) BSCuller : nullptr;
}

// src: PC_PDB_2019 0x141ccdcc0
void BSCullingGroup::AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
                           bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup) {
  int iStart = -1;
  BSCuller *pCuller = apSubGroup ? apSubGroup->pCurrent : pCurP1;
  do {
    if (pCuller->uiCount >= 512) {
      if (apSubGroup) {
        pCuller = AllocateCuller(BSTObjectArena_Reserve(&apSubGroup->kCullers));
        apSubGroup->pCurrent = pCuller;
      } else {
        pCuller = AllocateCuller(BSTObjectArena_Reserve_2(&kP1GeomCuller));
        pCurP1 = pCuller;
      }
      pCuller->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCuller->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCuller->pCompoundFrustum = pCompoundFrustum;
    }
    if (abStartAlpha) {
      pCuller->bAlphaStarted = true;
      pCuller->bNoSortAlpha = abNoSortAlpha;
    }
    iStart = BSCuller_Add(pCuller, (NiAVObject *)apGeom, aBound, iStart);
    if (abStopAlpha) {
      if (pCuller->bAlphaStarted) {
        pCuller->bAlphaStarted = false;
        pCuller->bNoSortAlpha = false;
      } else {
        pCuller->bAlphaStopped = true;
      }
    }
  } while (iStart >= 0);
}
}   // namespace f4m_141ccdcc0

// @f4 0x141ccde80
// BSCullingProcess::BSCullingProcess   bscullingprocess.cpp:1674
namespace f4m_141ccde90 {
// src: PC_PDB_2019 0x141ccde90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSCompoundFrustum;
class BSPortalGraphEntry;
class NiVisibleArray;

extern char DAT_14384e788[];

class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();
    uint8_t pad08[0x118];
};

struct BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41
{
    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct BSCullingProcess_BSCPCullingType
{
    BSCullingProcess_BSCPCullingType() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAccumulator
{
    NiPointer_NiAccumulator() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSCullingProcess : public NiCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray*);

    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41 kRoomSharedMap;   // 120 BSTHashMap<NiAVObject *,bool,BSTDefaultScatterTable>
    BSPortalGraphEntry* pPortalGraphEntry;   // 150
    BSCullingProcess_BSCPCullingType kCullMode;   // 158 BSCullingProcess::BSCPCullingType
    uint8_t eTypeStackA[0x28];   // 15C BSCullingProcess::BSCPCullingType[40B]
    unsigned int iCTStackIndex;   // 184
    BSCompoundFrustum* pCompoundFrustum;   // 188
    NiPointer_NiAccumulator spAccumulator;   // 190 NiPointer<NiAccumulator>
    bool bRecurseToGeometry;   // 198
};

BSCullingProcess::BSCullingProcess(NiVisibleArray* apVisibleSet)
    : NiCullingProcess(apVisibleSet), kRoomSharedMap((void*)DAT_14384e788), pPortalGraphEntry(0), kCullMode(), iCTStackIndex(0), pCompoundFrustum(0), spAccumulator(), bRecurseToGeometry(true)
{
}
}   // namespace f4m_141ccde90

// @f4 0x141ccdf00
// BSCullingProcess::~BSCullingProcess   bscullingprocess.cpp:1680
namespace f4m_141ccdf10 {
// A polymorphic object owned by the culling process: the first virtual slot
// destroys it, the second releases the last reference.  src: reasoned name
class RefCountedObject {
public:
    virtual void DeleteThis(int flag);      // vtable +0x00
    virtual void Release();                 // vtable +0x08
    volatile long m_lRefCount;              // +0x08
};

// BSCullingProcess: the tracked frame is destroyed ahead of the base class.
// src: RTTI (??_7BSCullingProcess@@6B@)
struct BSCullingProcess {
    void* m_pVtable;            // 0x000
    uint8_t pad008[0x120];      // 0x008
    uint8_t m_member128[0x28];  // 0x128
    RefCountedObject* m_p150;   // 0x150
    uint8_t pad158[0x38];       // 0x158
    RefCountedObject* m_p190;   // 0x190
};

// Vtable of the class.  src: RTTI
extern "C" char DAT_142e31158[];

// Culling-process frame destructor and base-class destructor.  src: reasoned name
extern "C" void BSTScatterTableBase_dtor(void* frame);
extern "C" void NiCullingProcess_dtor(void* self);

// Destroys the culling process: releases the tracked frame, both owned
// objects, then runs the base destructor.  src: RTTI
void BSCullingProcess_dtor(BSCullingProcess* self)
{
    self->m_pVtable = DAT_142e31158;

    RefCountedObject* tracked = self->m_p150;
    if (tracked)
        tracked->DeleteThis(1);

    RefCountedObject* shared = self->m_p190;
    if (shared && _InterlockedDecrement(&shared->m_lRefCount) == 0)
        shared->Release();

    BSTScatterTableBase_dtor(self->m_member128);
    return NiCullingProcess_dtor(self);
}
}   // namespace f4m_141ccdf10

// @f4 0x141ccdf60
// BSCullingProcess::SetAccumulator   bscullingprocess.cpp:1686
namespace f4m_141ccdf70 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x190.  src: reasoned name
struct Holder {
    char unknown000[0x190];
    RefObject* object;

    void BSCullingProcess_SetAccumulator(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSCullingProcess_SetAccumulator(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141ccdf70

// @f4 0x141ccdfa0
// BSCullingProcess::Process   bscullingprocess.cpp:1693
namespace f4m_141ccdfb0 {
struct NiBound {
  float center[3];
  union {
    float radius;
    unsigned radiusBits;
  };
};
class BSCullingProcess;
class NiAVObject {
public:
  struct Methods {
    void *baseMethods[57];
    void (*OnVisible)(NiAVObject *, BSCullingProcess *);
  } *methods;
  char objectAndTransforms[168];
  NiBound m_kWorldBound;
  char m_kPreviousWorld[64];
  void *m_spCollisionObject;
  uint64_t m_uFlags;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void accumulated(bool value) {
    if (value)
      m_uFlags |= uint64_t(1) << 42;
    else
      m_uFlags &= ~(uint64_t(1) << 42);
  }
};
struct NiFrustumPlanes {
  float m_akCullingPlanes[6][4];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};
class NiCullingProcess {
public:
  struct Methods {
    void *baseMethods[31];
    bool (*TestBaseVisibility)(NiCullingProcess *, const NiBound &);
  };
  virtual void Process(NiAVObject *);
  const Methods *dispatchTable() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool m_bUseVirtualAppend;
  void *m_pkVisibleSet;
  const void *m_pkCamera;
  float m_kFrustum[7];
  NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess,
      bCustomCullPlanes;

protected:
  void DoCulling(NiAVObject *);
};
struct BSCompoundFrustum {
  char kPlanes[24], kFunctionOperators[24];
  NiFrustumPlanes kViewFrustum;
  float kViewPosition[3];
  void *pCamera;
  void *pCPUFeatures;
  int iFreePlane, iFreeOp, iFirstOp;
  bool bSkipViewFrustum;
};
extern void BSCompoundFrustum_GetActivePlaneState(BSCompoundFrustum *, int *__restrict, unsigned);
extern bool BSCompoundFrustum_Process(BSCompoundFrustum *, NiAVObject *);
extern void BSCompoundFrustum_SetActivePlaneState(BSCompoundFrustum *, int *, unsigned);
class BSCullingProcess : public NiCullingProcess {
  char kRoomSharedMap[48];
  void *pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;

public:
  virtual void Process(NiAVObject *);
};

// src: PC_PDB_2019 0x141ccdfb0
void BSCullingProcess::Process(NiAVObject *apObject) {
  if (!apObject->m_kWorldBound.radiusBits && !apObject->flag(11))
    return;
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess && kCullMode != 4) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      BSCompoundFrustum_GetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      unsigned active = m_kPlanes.m_uiActivePlanes;
      if ((pCompoundFrustum->bSkipViewFrustum ||
           dispatchTable()->TestBaseVisibility(this,
                                               apObject->m_kWorldBound)) &&
          BSCompoundFrustum_Process(pCompoundFrustum, apObject)) {
        apObject->methods->OnVisible(apObject, this);
        if (bUpdateAccumulateFlag)
          apObject->accumulated(true);
      } else if (bUpdateAccumulateFlag) {
        apObject->accumulated(false);
      }
      BSCompoundFrustum_SetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      m_kPlanes.m_uiActivePlanes = active;
    } else {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    }
  } else if (apObject->flag(11) || !m_kPlanes.m_uiActivePlanes) {
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag)
      apObject->accumulated(true);
  } else {
    DoCulling(apObject);
  }
}
}   // namespace f4m_141ccdfb0

// @f4 0x141cce2d0
// BSCullingProcess::ProcessNonRecurse   bscullingprocess.cpp:1850
namespace f4m_141cce2e0 {
struct Event_141cce2e0
{
    char pad000[0xb0];
    char key[0x0c];             // 0xb0
    uint32_t pending;           // 0xbc
    char pad0c0[0x108 - 0xc0];
    uint64_t flags;             // 0x108

    bool IsForced() const { return (flags >> 11) & 1; }
    bool IsPriority() const { return (flags >> 26) & 1; }
    bool IsSuppressed() const { return (flags >> 39) & 1; }
};

struct Filter_141cce2e0
{
    char pad000[0xc4];
    uint32_t active;            // 0xc4
    char pad0c8[0xcc - 0xc8];
    uint8_t passAll;            // 0xcc
};

bool BSCompoundFrustum_Process(Filter_141cce2e0* filter, Event_141cce2e0* evt);
void BSCompoundFrustum_GetActivePlaneState(Filter_141cce2e0* filter, uint32_t* state, uint32_t count);
void BSCompoundFrustum_SetActivePlaneState(Filter_141cce2e0* filter, uint32_t* state, uint32_t count);

class Handler_141cce2e0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void Dispatch(Event_141cce2e0* evt);    // 0xe0
    virtual void v29();
    virtual void v30();
    virtual bool Accepts(char* key);                // 0xf8

    void BSCullingProcess_ProcessNonRecurse(Event_141cce2e0* evt);

    char pad008[0x9c - 0x08];
    uint32_t mode;              // 0x9c
    char pad0a0[0x11e - 0xa0];
    uint8_t locked;             // 0x11e
    char pad11f[0x158 - 0x11f];
    uint32_t state;             // 0x158
    char pad15c[0x188 - 0x15c];
    Filter_141cce2e0* filter;   // 0x188
};

void Handler_141cce2e0::BSCullingProcess_ProcessNonRecurse(Event_141cce2e0* evt)
{
    if (evt->pending == 0 && !evt->IsForced())
        return;
    uint32_t current = state;
    if (current - 1 > 1)
    {
        if (evt->IsPriority() && !locked && current != 4)
        {
            if (!evt->IsSuppressed())
                Dispatch(evt);
        }
        else if (filter && filter->active && current != 3)
        {
            if (evt->IsForced())
            {
                Dispatch(evt);
                return;
            }
            uint32_t saved[0x100];
            BSCompoundFrustum_GetActivePlaneState(filter, saved, 0x100);
            uint32_t savedMode = mode;
            if ((filter->passAll || Accepts(evt->key)) && BSCompoundFrustum_Process(filter, evt))
                Dispatch(evt);
            BSCompoundFrustum_SetActivePlaneState(filter, saved, 0x100);
            mode = savedMode;
        }
        else if (evt->IsForced() || mode == 0 || Accepts(evt->key))
        {
            Dispatch(evt);
        }
    }
    else if (current == 1)
    {
        Dispatch(evt);
    }
}
}   // namespace f4m_141cce2e0

// @f4 0x141cce480
// BSCullingProcess::ProcessNonRecurse   bscullingprocess.cpp:1932
namespace f4m_141cce490 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiCamera_141cce490 {
    unsigned char pad[0x160];
    unsigned char bounds[0x20];     // 0x160
};

class Accumulator_141cce490 {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void slot40(NiCamera_141cce490* node);
};

void NiCullingProcess_SetFrustum(void* self, void* bounds);
void NiFrustumPlanes_op_assign(void* dest, void* src);
class NiAVObject;

class BSCullingProcess {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    void ProcessNonRecurse(const NiCamera_141cce490* apCamera, NiAVObject* apScene);
    void ProcessNonRecurse(NiAVObject* apScene);

    unsigned char pad08[8];
    void* current;                  // 0x10
    NiCamera_141cce490* node;       // 0x18
    unsigned char pad20[0x3c - 0x20];
    unsigned char block3c[0x70];    // 0x3c
    unsigned char blockac[0x11f - 0xac];
    unsigned char flag11f;          // 0x11f
    unsigned char pad120[0x190 - 0x120];
    Accumulator_141cce490* notified;   // 0x190
};

// src: PC_PDB_2019 0x141cce490
void BSCullingProcess::ProcessNonRecurse(const NiCamera_141cce490* apCamera, NiAVObject* apScene)
{
    if (apCamera && apScene) {
        node = const_cast<NiCamera_141cce490*>(apCamera);
        NiCullingProcess_SetFrustum(this, const_cast<unsigned char*>(apCamera->bounds));
        if (flag11f)
            NiFrustumPlanes_op_assign(block3c, blockac);
        Accumulator_141cce490* ref = notified;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
            ref->slot40(const_cast<NiCamera_141cce490*>(apCamera));
        }
        ProcessNonRecurse(apScene);
        if (ref && AtomicDecrement(&ref->refCount) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_141cce490

// @f4 0x141cce530
// BSCullingProcess::AppendVirtual   bscullingprocess.cpp:1965
namespace f4m_141cce540 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x168
};

// An object with an optional part at +0x190.  src: reasoned name
struct Owner {
    char unknown000[0x190];
    Part* part;

    void BSCullingProcess_AppendVirtual(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSCullingProcess_AppendVirtual(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141cce540

// @f4 0x141cce550
// BSCullingProcess::AppendNonAccum   bscullingprocess.cpp:1983
namespace f4m_141cce560 {
class BSCullingProcess;

void BSCullingProcess_AppendNonAccum(BSCullingProcess*)
{
}
}   // namespace f4m_141cce560

// @f4 0x141cce560
// BSCullingProcess::PushCullMode   bscullingprocess.cpp:1992
namespace f4m_141cce570 {
uint32_t BSCullingProcess_PushCullMode(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x184);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x158);
    *reinterpret_cast<uint32_t*>(arg1 + (static_cast<uint64_t>(value1) * 4) + 0x15c) = value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x184) + 1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x158) = static_cast<uint32_t>(arg2);
    return value2;
}
}   // namespace f4m_141cce570

// @f4 0x141cce590
// BSCullingProcess::PopCullMode   bscullingprocess.cpp:2006
namespace f4m_141cce5a0 {
struct Stack_141cce5a0 {
    char unk000[0x158];
    unsigned int current;     // 158
    unsigned int saved[10];   // 15c
    unsigned int depth;       // 184
};

// src: reasoned; pops one level and restores the saved value of the level below. Name unknown.
void BSCullingProcess_PopCullMode(Stack_141cce5a0* stack)
{
    --stack->depth;
    stack->current = stack->saved[stack->depth];
}
}   // namespace f4m_141cce5a0

// @f4 0x141cce700
// BSCullingProcess::ClearSharedMap   bscullingprocess.cpp:2038
namespace f4m_141cce710 {
struct ClearEntry_141cce710 {
    void* key;       
    void* value;     
    void* next;      
};

struct ClearableTable_141cce710 {
    uint8_t unk000[0x12c];
    uint32_t count;         
    uint32_t unk130;        
    uint32_t unk134;        
    uint8_t unk138[0x10];   
    ClearEntry_141cce710* buckets; 
};

void BSTScatterTableKernel_NoOpFunctor(ClearEntry_141cce710* entry, void** value);

void BSCullingProcess_ClearSharedMap(ClearableTable_141cce710* table)
{
    ClearEntry_141cce710* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk130 = table->count;
    table->unk134 = table->count;
}
}   // namespace f4m_141cce710

// @f4 0x141cce840
// BSCullingProcess::TestBaseVisibility   bscullingprocess.cpp:2136
namespace f4m_141cce850 {
struct Object;

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x1c];
	Member3c_Object k3c;
};

void BSOcclusionPlane_WithinFrustumDistFirst(unsigned __int64, void*, unsigned __int64);

void BSCullingProcess_TestBaseVisibility(Object* apThis, unsigned __int64 auiArg1)
{
	BSOcclusionPlane_WithinFrustumDistFirst(auiArg1, &apThis->k3c, apThis->u18 + 0xa0);
}
}   // namespace f4m_141cce850

// @f4 0x141cce860
// BSCullingProcess::TestBaseVisibility   bscullingprocess.cpp:2147
namespace f4m_141cce870 {
struct Arg1;
class Type1_18;
struct Object;

struct Arg1
{
	char pad00[0x18];
	Type1_18* p18;
};

class Type1_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44(void*, Object*);
};

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x3c];
	Member3c_Object k3c;
};



void BSCullingProcess_TestBaseVisibility_2(Object* apThis, Arg1* apArg1)
{
	apArg1->p18->V44(&apThis->k3c, apThis);
}
}   // namespace f4m_141cce870

// @f4 0x141cce880
// BSCullingProcess::TestBaseVisibility   bscullingprocess.cpp:2157
namespace f4m_141cce890 {
struct Object_141cce890 {
    char unk00[0x3c];
    char part[4];  // 3c
};

class Target_141cce890 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void* Slot44(void* part);
};

// src: reasoned; slot 44 of the target with this object +0x3c part. Name unknown.
void* BSCullingProcess_TestBaseVisibility_3(Object_141cce890* object, Target_141cce890* target)
{
    return target->Slot44(object->part);
}
}   // namespace f4m_141cce890

// @f4 0x141cce8a0
// <lambda_b7c0f22df79f2318d68299ee1cf6aa3d>::<lambda_b7c0f22df79f2318d68299ee1cf6aa3d>   bscullingprocess.cpp:659
namespace f4m_141cce8b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_b7c0f22d_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141cce8b0

// @f4 0x141cce8c0
// <lambda_b7c0f22df79f2318d68299ee1cf6aa3d>::operator()   bscullingprocess.cpp:631
namespace f4m_141cce8d0 {
uint64_t BSCullingGroup_AddP1(uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint8_t, uint64_t);

uint8_t lambda_b7c0f22d_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    if (!((value1 & 1) != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        BSCullingGroup_AddP1(value4, value6, arg2, (static_cast<uint8_t>((value2 >> 2)) & 1), (static_cast<uint8_t>((value2 >> 4)) & 1), (static_cast<uint8_t>((value2 >> 3)) & 1), value5);
        return 1;
    }
    return 1;
}
}   // namespace f4m_141cce8d0

// @f4 0x141cce920
// CullingJob::InitSDM   bscullingprocess.cpp:1100
namespace f4m_141cce930 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

extern void* DAT_146098e30;
extern void* DAT_146098e38;
extern void* DAT_146098e28;
extern char DAT_146098ee0;
extern char DAT_146098f30;
extern char DAT_146098f38;
extern uint32_t DAT_146098fc8;
extern char DAT_146098e40;
extern char DAT_146098e48;
extern uint32_t DAT_146098ed8;

void* CullingJob_BatchCull_ctor(void* arg) throw();
uint32_t ScrapHeap_QMaxMemory() throw();
void ScrapHeap_ctor(void* self, uint32_t a, uint32_t b) throw();

struct Scoped_141cce930
{
    explicit Scoped_141cce930(uint32_t c) throw() : saved(etMemContextS) { etMemContextS = c; }
    ~Scoped_141cce930() throw() { etMemContextS = saved; }
    uint32_t saved;
};

void CullingJob_InitSDM()
{
    Scoped_141cce930 scope(0x18);
    if (!DAT_146098e30)
        DAT_146098e30 = CullingJob_BatchCull_ctor(&DAT_146098ee0);
    if (!DAT_146098e38)
    {
        DAT_146098e38 = &DAT_146098f30;
        ScrapHeap_ctor(&DAT_146098f38, ScrapHeap_QMaxMemory(), 0x10000);
        DAT_146098fc8 = 0;
        DAT_146098e38 = &DAT_146098f30;
    }
    if (!DAT_146098e28)
    {
        DAT_146098e28 = &DAT_146098e40;
        ScrapHeap_ctor(&DAT_146098e48, ScrapHeap_QMaxMemory(), 0x40000);
        DAT_146098ed8 = 0;
        DAT_146098e28 = &DAT_146098e40;
    }
}
}   // namespace f4m_141cce930

// @f4 0x141ccea10
// CullingJob::KillSDM   bscullingprocess.cpp:1111
namespace f4m_141ccea20 {
uint64_t ScrapHeap_dtor(uint64_t);
uint64_t CullingJob_BatchCull_dtor(uint64_t);

extern uint64_t DAT_146098e30;
extern uint64_t DAT_146098e38;
extern uint64_t DAT_146098e28;

void CullingJob_KillSDM()
{
    const uint64_t value41 = DAT_146098e30;
    if (!(value41 == 0)) {
        CullingJob_BatchCull_dtor(value41);
        DAT_146098e30 = 0;
    }
    const uint64_t value321 = DAT_146098e38;
    if (!(value321 == 0)) {
        ScrapHeap_dtor((value321 + 8));
        DAT_146098e38 = 0;
    }
    const uint64_t value641 = DAT_146098e28;
    if (!(value641 == 0)) {
        ScrapHeap_dtor((value641 + 8));
        DAT_146098e28 = 0;
    }
}
}   // namespace f4m_141ccea20

// @f4 0x141ccebe0
// `anonymous namespace'::AccumulatePassesFromArena<BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1> >   bscullingprocess.cpp:1310
namespace f4m_141ccebf0 {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool BSShaderAccumulator_IsGroupingAlphas(CullingProcess *);
extern bool BSPreCulledObjects_QEnabled();
extern int DAT_14384e78c;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern bool BSMultiStreamInstanceTriShape_CullGroups(RenderObject *, CullingWork *, void *);
extern bool NVFlex_DebrisInstanceGroup_CullInstances(RenderObject *, CullingWork *);
extern bool BSInstanceGroup_CullInstances(RenderObject *, CullingWork *);

void AccumulatePassesFromArena_2(WorkQueue *queue, CullingProcess *process) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *queue) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        process->methods->resetBound(process);
      if (work->visible[i].start) {
        if (BSShaderAccumulator_IsGroupingAlphas(process))
          process->methods->resetBound(process);
        if (object->parent)
          process->methods->setBound(process, &object->parent->worldBound,
                                     false);
      }
      if ((!BSPreCulledObjects_QEnabled() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            process->methods->append(process, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (DAT_14384e78c && object->kind == 10) {
          if (!process->test || BSMultiStreamInstanceTriShape_CullGroups(object, work, process->test)) {
            process->methods->append(process, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
            if (NVFlex_DebrisInstanceGroup_CullInstances(object, work)) {
              process->methods->append(process, object);
            }
          } else if (object->kind == 14) {
            if (BSInstanceGroup_CullInstances(object, work)) {
              process->methods->append(process, object);
            }
          } else {
            process->methods->append(process, object);
          }
        } else {
          process->methods->append(process, object);
        }
      }
    }
  }
}
}   // namespace f4m_141ccebf0

// @f4 0x141ccefa0
// `anonymous namespace'::AccumulatePassesFromArena<BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1> >   bscullingprocess.cpp:1310
namespace f4m_141ccefb0 {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool BSShaderAccumulator_IsGroupingAlphas(CullingProcess *);
extern bool BSPreCulledObjects_QEnabled();
extern int DAT_14384e790;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern bool BSMultiStreamInstanceTriShape_CullGroups(RenderObject *, CullingWork *, void *);
extern bool NVFlex_DebrisInstanceGroup_CullInstances(RenderObject *, CullingWork *);
extern bool BSInstanceGroup_CullInstances(RenderObject *, CullingWork *);

void AccumulatePassesFromArena_f(WorkQueue *queue, CullingProcess *process) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *queue) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        process->methods->resetBound(process);
      if (work->visible[i].start) {
        if (BSShaderAccumulator_IsGroupingAlphas(process))
          process->methods->resetBound(process);
        if (object->parent)
          process->methods->setBound(process, &object->parent->worldBound,
                                     false);
      }
      if ((!BSPreCulledObjects_QEnabled() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            process->methods->append(process, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (DAT_14384e790 && object->kind == 10) {
          if (!process->test || BSMultiStreamInstanceTriShape_CullGroups(object, work, process->test)) {
            process->methods->append(process, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
            if (NVFlex_DebrisInstanceGroup_CullInstances(object, work)) {
              process->methods->append(process, object);
            }
          } else if (object->kind == 14) {
            if (BSInstanceGroup_CullInstances(object, work)) {
              process->methods->append(process, object);
            }
          } else {
            process->methods->append(process, object);
          }
        } else {
          process->methods->append(process, object);
        }
      }
    }
  }
}
}   // namespace f4m_141ccefb0

// @f4 0x141ccf500
// BSFadeNode::ForEachGeomArrayItem<<lambda_b7c0f22df79f2318d68299ee1cf6aa3d> >   bsfadenode.h:327
namespace f4m_141ccf510 {
struct Entry_141ccf510
{
    char data[0x10];        // 0x00
    void* value;            // 0x10
    uint32_t flags;         // 0x18
    char pad1c[4];

    bool IsSkipped() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct Owner_141ccf510
{
    char pad[0x168];
    Entry_141ccf510* entries;   // 0x168
    char pad170[8];
    uint32_t count;             // 0x178

    Entry_141ccf510* begin() { return count == 0 ? 0 : entries; }
    Entry_141ccf510* end() { return count == 0 ? 0 : entries + count; }
};

struct Context_141ccf510
{
    void* first;
    void** second;
};

void BSCullingGroup_AddP1(void* first, void* value, Entry_141ccf510* entry, bool bit2, bool bit4, bool bit3, void* extra);

void BSFadeNode_ForEachGeomArrayItem(Owner_141ccf510* owner, Context_141ccf510* ctx)
{
    Entry_141ccf510* it = owner->begin();
    Entry_141ccf510* last = owner->end();
    for (; it != last; ++it)
    {
        if (!it->IsSkipped())
            BSCullingGroup_AddP1(ctx->first, it->value, it, it->Bit2(), it->Bit4(), it->Bit3(), *ctx->second);
    }
}
}   // namespace f4m_141ccf510

// @f4 0x141ccf5b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:342
namespace f4m_141ccf5c0 {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.

struct ScatterEntry
{
    unsigned long long key;
    unsigned char value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt(ScatterTable* table, ScatterEntry* entries, unsigned int hash, const unsigned long long* key, unsigned char* out)
{
    ScatterEntry* entry = table->FindEntry(entries, hash, *key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_141ccf5c0

// @f4 0x141ccf620
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:962
namespace f4m_141ccf630 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

// One 0x18-byte entry in the owner's array.
struct Entry {
    uint64_t unk00;
    void* unk08;
    void* handle;   // +0x10
};

// The owning container.
struct Owner {
    uint32_t unk00;
    int count;      // +4
    int lastA;      // +8
    int lastB;      // +0xc
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries; // +0x20
};

typedef void (*EntryCallback)(Entry*, void*);

void BSTScatterTableBase_KillTable(Owner* self, EntryCallback cb, bool flag)
{
    Entry* e = self->entries;
    if (e)
    {
        int n = self->count;
        while (n--)
        {
            if (e->handle)
            {
                cb(e, &e->unk08);
                e->handle = 0;
            }
            ++e;
        }
        if (flag)
        {
            Entry* pending = self->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, pending, 0);
            self->count = 0;
            self->entries = 0;
        }
    }
    else
    {
        self->count = 0;
    }
    int v = self->count;
    self->lastA = v;
    self->lastB = v;
}
}   // namespace f4m_141ccf630

// @f4 0x141ccf6e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:438
namespace f4m_141ccf6f0 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ccf6f0

// @f4 0x141ccf850
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1058
namespace f4m_141ccf860 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141ccf860

// @f4 0x141ccf8e0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141ccf8f0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor68ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x68);
    return fields;
}
}   // namespace f4m_141ccf8f0

// @f4 0x141ccf940
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141ccf950 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor28ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x28);
    return fields;
}
}   // namespace f4m_141ccf950

// @f4 0x141ccfbd0
// CullingJob::BatchCull::BatchCull   bscullingprocess.cpp:864
namespace f4m_141ccfbe0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    int m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

struct StackObj50
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern void* DAT_146098e30;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_InitialReserve(void*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
void* BSJobs_JobList_ctor(void*, void*, int, int, int, int, unsigned char, Object4*, unsigned char);

Object* CullingJob_BatchCull_ctor(Object* apArg1)
{
    StackObj50 tmp;
    __int64 tmp2;
    DAT_146098e30 = apArg1;
    BSTArrayHeapAllocator_ctor(&apArg1->m8);
    Object2* sub = (Object2*)&apArg1->m8;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 0x100, 0x68);
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object3* sub2 = (Object3*)&apArg1->m20;
    BSTArrayBase_ctor(&sub2->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub2;
    BSTArrayBase_InitialReserve(&sub2->m10, &tmp, 0x100, 0x28);
    void* result7 = CreateEventA(0, 0 + 1, 0, 0);
    Object4* sub3 = (Object4*)&apArg1->m38;
    sub3->m0 = result7;
    void* result8 = BSFixedString_ctor(&tmp2, "BatchCull");
    BSJobs_JobList_ctor(&apArg1->m40, result8, 0, 4, 0x4000, 0x800, 0, sub3, 1);
    BSFixedString_dtor(&tmp2);
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_141ccfbe0

// @f4 0x141ccfd30
// `anonymous namespace'::CullerArenaScrapHeap::CullerArenaScrapHeap   bscullingprocess.cpp:84
namespace f4m_141ccfd40 {
extern "C" void* DAT_146098e28;
extern "C" uint32_t ScrapHeap_QMaxMemory(void);
extern "C" void ScrapHeap_ctor(void* self, uint32_t count, uint32_t size);

struct Obj_141ccfd40 {
    uint64_t unk00;
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" Obj_141ccfd40* CullerArenaScrapHeap_ctor(Obj_141ccfd40* self)
{
    DAT_146098e28 = self;
    uint32_t count = ScrapHeap_QMaxMemory();
    ScrapHeap_ctor(reinterpret_cast<uint8_t*>(self) + 8, count, 0x40000);
    self->unk98 = 0;
    return self;
}
}   // namespace f4m_141ccfd40

// @f4 0x141ccfe60
// CullingJob::SubGroupScrapHeap::SubGroupScrapHeap   bscullingprocess.cpp:1052
namespace f4m_141ccfe70 {
extern "C" void* DAT_146098e38;
extern "C" uint32_t ScrapHeap_QMaxMemory(void* self);
extern "C" void ScrapHeap_ctor(void* self, uint32_t count, uint32_t itemSize);

struct Cls_141ccfe70 {
    uint8_t unk00[8];
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" Cls_141ccfe70* CullingJob_SubGroupScrapHeap_ctor(Cls_141ccfe70* self)
{
    DAT_146098e38 = self;
    uint32_t count = ScrapHeap_QMaxMemory(self);
    ScrapHeap_ctor(&self->unk08, count, 0x10000);
    self->unk98 = 0;
    return self;
}
}   // namespace f4m_141ccfe70

// @f4 0x141ccfea0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::~BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ccfeb0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x141ccfeb0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_141ccfeb0

// @f4 0x141ccff20
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::~BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ccff30 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CullingJob_BatchCull_CullParamArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ccff30

// @f4 0x141ccffd0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1024
namespace f4m_141ccffe0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141ccffe0

// @f4 0x141cd0170
// CullingJob::BatchCull::~BatchCull   bscullingprocess.cpp:873
namespace f4m_141cd0180 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern void* DAT_146098e30;   // singleton instance

void BSJobs_JobList_dtor(void* worker);
void BSTArray_dtor_2(void* member);
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct Array_141cd0180
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Service_141cd0180
{
public:
    ~Service_141cd0180();

    void* vtable00;                    // 0x00
    char member08[0x18];               // 0x08
    Array_141cd0180 items;             // 0x20
    void* handle;                      // 0x38
    char worker40[0x8];                // 0x40
};

// Stops the worker, closes the handle, tears down the item array and the member at 0x08, and clears the singleton.
Service_141cd0180::~Service_141cd0180()
{
    BSJobs_JobList_dtor(worker40);
    CloseHandle(handle);
    Array_141cd0180* array = &items;
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    BSTArray_dtor_2(member08);
    DAT_146098e30 = 0;
}
}   // namespace f4m_141cd0180

// @f4 0x141cd0200
// `anonymous namespace'::CullerArenaScrapHeap::~CullerArenaScrapHeap
namespace f4m_141cd0210 {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e28;
}

extern "C" void CullerArenaScrapHeap_dtor(void* self)
{
    
    
    
    
    
    ScrapHeap_dtor((uint8_t*)self + 8);
    DAT_146098e28 = 0;
}
}   // namespace f4m_141cd0210

// @f4 0x141cd0220
// CullingJob::SubGroupScrapHeap::~SubGroupScrapHeap   bscullingprocess.cpp:1054
namespace f4m_141cd0230 {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e38;
}

extern "C" void CullingJob_SubGroupScrapHeap_dtor(void* self)
{
    
    
    
    
    
    ScrapHeap_dtor((uint8_t*)self + 8);
    DAT_146098e38 = 0;
}
}   // namespace f4m_141cd0230

// @f4 0x141cd0240
// NiPointer<NiAccumulator>::operator=   nismartpointer.h:143
namespace f4m_141cd0250 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141cd0250

// @f4 0x141cd0280
// NiPointer<NiAccumulator>::operator=   nismartpointer.h:155
namespace f4m_141cd0290 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141cd0290

// @f4 0x141cd04f0
// BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141cd0500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cd0500

// @f4 0x141cd0540
// BSCullingProcess::`scalar deleting destructor'
namespace f4m_141cd0550 {
// The culling process's virtual table.
extern const void* const DAT_142e31158[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct CullingSubobject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct DeletingMember
{
    virtual ~DeletingMember();
};

struct RefCountedHandle;

// A culling process: holds the scene culler state and releases it when destroyed.
struct BSCullingProcess
{
    const void* const* vtable; // 0x000
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CullingSubobject unk128;   // 0x128
    DeletingMember* unk150;    // 0x150
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    RefCountedHandle* unk190;  // 0x190
};

struct RefCountedHandle
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;             // 0x08
};

void BSTScatterTableBase_dtor(CullingSubobject* subobject);
void NiCullingProcess_dtor(BSCullingProcess* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, BSCullingProcess* object, int mode);

void* BSCullingProcess_scalar_deleting_destructor(BSCullingProcess* object, uint32_t flags)
{
    object->vtable = DAT_142e31158;

    if (object->unk150)
        delete object->unk150;

    RefCountedHandle* handle = object->unk190;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->DeleteThis();

    BSTScatterTableBase_dtor(&object->unk128);
    NiCullingProcess_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141cd0550

// @f4 0x141cd05e0
// CullingJob::BatchCull::`scalar deleting destructor'
namespace f4m_141cd05f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CullingJob_BatchCull_dtor(void*, int);

void* CullingJob_BatchCull_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CullingJob_BatchCull_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cd05f0

// @f4 0x141cd0640
// CullingJob::BatchCull::BatchParam::`scalar deleting destructor'
namespace f4m_141cd0650 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};


Object* BatchCull_BatchParam_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141cd0650

// @f4 0x141cd06b0
// `anonymous namespace'::CullerArenaScrapHeap::`scalar deleting destructor'
namespace f4m_141cd06c0 {
// Deleting destructor of a singleton: destroys the member at +0x08, clears the singleton pointer and, when bit 0 of
// the flags is set, frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Member08
{
	void ScrapHeap_dtor();
};

struct Singleton141cd06c0
{
	Singleton141cd06c0* CullerArenaScrapHeap_scalar_deleting_destructor(uint32_t a_flags);

	uint64_t unk00;   // 00
	Member08 unk08;   // 08
};

extern Singleton141cd06c0* DAT_146098e28;

Singleton141cd06c0* Singleton141cd06c0::CullerArenaScrapHeap_scalar_deleting_destructor(uint32_t a_flags)
{
	unk08.ScrapHeap_dtor();
	DAT_146098e28 = 0;
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_141cd06c0

// @f4 0x141cd0720
// CullingJob::SubGroupScrapHeap::`scalar deleting destructor'
namespace f4m_141cd0730 {
extern "C" void ScrapHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_146098e38;

extern "C" void* CullingJob_SubGroupScrapHeap_scalar_deleting_destructor(void* self, uint32_t flags)
{
    ScrapHeap_dtor(static_cast<uint8_t*>(self) + 8);
    DAT_146098e38 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141cd0730

// @f4 0x141cd07a0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141cd07b0 {
// Two flags that start as set and clear.  src: reasoned (stored as one 16-bit 1)
struct BatchFlags {
    BatchFlags() : enabled(true), flag2(false) {}

    bool enabled;
    bool flag2;
};

// CullingJob::BatchCull::BatchParam  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BatchParam {
    BatchParam() : object0(0), object1(0), object2(0), object3(0), object4(0), object5(0), object6(0), object7(0), object8(0), object9(0), object10(0), object11(0),
        count(0) {}

    void* object0;  // src: reasoned (cleared)
    void* object1;  // src: reasoned (cleared)
    void* object2;  // src: reasoned (cleared)
    void* object3;  // src: reasoned (cleared)
    void* object4;  // src: reasoned (cleared)
    void* object5;  // src: reasoned (cleared)
    void* object6;  // src: reasoned (cleared)
    void* object7;  // src: reasoned (cleared)
    void* object8;  // src: reasoned (cleared)
    void* object9;  // src: reasoned (cleared)
    void* object10;  // src: reasoned (cleared)
    void* object11;  // src: reasoned (cleared)
    uint32_t count;  // src: reasoned (0)
    BatchFlags flags;  // src: reasoned
};

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BatchParamArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BatchParam));
    if (index != (uint32_t)-1) {
        new (&static_cast<BatchParam*>(data)[index]) BatchParam;
    }
    return index;
}
}   // namespace f4m_141cd07b0

// @f4 0x141cd0830
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141cd0840 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace f4m_141cd0840

// @f4 0x141cd0870
// CullingJob::BatchCull::AddGroupToBatch   bscullingprocess.cpp:883
namespace f4m_141cd0880 {
typedef uint64_t code_t(...);

extern "C" uint64_t BSTArray_Add_2(int64_t *a1);

void CullingJob_BatchCull_AddGroupToBatch(int64_t a1, uint64_t a2, uint8_t a3, uint8_t a4,
                   int64_t *a5, uint64_t a6, uint64_t a7)
{
    uint32_t u3;
    uint64_t *pu4;
    int64_t *pl2;

    if (*(uint32_t *)(a1 + 0x18) < *(uint32_t *)(a1 + 0x10)) {
        u3 = (uint32_t)BSTArray_Add_2((int64_t *)(a1 + 8));
        pu4 = (uint64_t *)((uint64_t)u3 * 0x68 + *(int64_t *)(a1 + 8));
        *(pu4 + 1) = a6;
        *pu4 = a2;
        *(pu4 + 2) = a7;
        pl2 = (int64_t *)pu4[3];
        if (pl2 != a5) {
            if (a5 != (int64_t *)0) {
                _InterlockedIncrement((long *)((uint8_t *)a5 + 8));
            }
            pu4[3] = (uint64_t)a5;
            if (pl2 != (int64_t *)0) {
                long refCount = _InterlockedDecrement((long *)((uint8_t *)pl2 + 8));
                if (refCount == 0) {
                    (**(code_t **)(*pl2 + 8))();
                }
            }
        }
        *(uint8_t *)((uint8_t *)pu4 + 0x65) = a3;
        *(uint8_t *)((uint8_t *)pu4 + 0x64) = a4;
    }
}
}   // namespace f4m_141cd0880

// @f4 0x141cd0910
// BSCullingGroup::AddP1FadeNode   bscullingprocess.cpp:624
namespace f4m_141cd0920 {
struct Entry_141cd0920
{
    char pad00[0x10];
    void* target;               // 0x10
    uint32_t flags;             // 0x18
    uint32_t pad1c;

    bool Skip() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct Source_141cd0920
{
    char pad00[0x168];
    Entry_141cd0920* entries;   // 0x168
    uint32_t pad170[2];
    uint32_t count;             // 0x178

    Entry_141cd0920* begin() { return count == 0 ? 0 : entries; }
    Entry_141cd0920* end() { return count == 0 ? 0 : entries + count; }
};

void BSFadeNode_AtomicUpdateGeomArray(Source_141cd0920* source, bool flag) throw();

struct Owner_141cd0920
{
    void BSCullingGroup_AddP1FadeNode(Source_141cd0920* source, void* extra);
    void BSCullingGroup_AddP1(void* target, Entry_141cd0920* entry, bool a, bool b, bool c, void* extra);
};

void Owner_141cd0920::BSCullingGroup_AddP1FadeNode(Source_141cd0920* source, void* extra)
{
    BSFadeNode_AtomicUpdateGeomArray(source, true);
    Entry_141cd0920* it = source->begin();
    Entry_141cd0920* last = source->end();
    for (; it != last; ++it)
    {
        if (!it->Skip())
            BSCullingGroup_AddP1(it->target, it, it->Bit2(), it->Bit4(), it->Bit3(), extra);
    }
}
}   // namespace f4m_141cd0920

// @f4 0x141cd09d0
// BSCullingGroup::AddP1Node   bscullingprocess.cpp:1147
namespace f4m_141cd09e0 {
extern "C" void NiNode_ForEachChild(void* arg2, void* context, void* arg3);

// src: reasoned name
struct Context
{
    void* m_pSelf;  // 0x00
    void* m_pArgs;  // 0x08
};

// src: reasoned name
void BSCullingGroup_AddP1Node(void* self, void* arg2, void* arg3)
{
    Context context;
    context.m_pSelf = self;
    context.m_pArgs = &arg3;
    NiNode_ForEachChild(arg2, &context, arg3);
}
}   // namespace f4m_141cd09e0

// @f4 0x141cd0a00
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cd0a10 {
struct CullingJob_BatchCull_BatchParam;  // CullingJob::BatchCull::BatchParam

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_BatchParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CullingJob::BatchCull::BatchParam) */);
}
}   // namespace f4m_141cd0a10

// @f4 0x141cd0a40
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cd0a50 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_CullParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CullingJob::BatchCull::CullParam) */);
}
}   // namespace f4m_141cd0a50

// @f4 0x141cd0a80
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Allocate   bstobjectarena.h:160
namespace f4m_141cd0a90 {
extern "C" void* BSTObjectArena_Reserve_3();

struct Node_141cd0a90 {
    uint64_t unk00;
    Node_141cd0a90* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t pad34;
    uint64_t unk38;
};

extern "C" Node_141cd0a90* BSTObjectArena_Allocate_2()
{
    Node_141cd0a90* node = static_cast<Node_141cd0a90*>(BSTObjectArena_Reserve_3());
    uint64_t zero = 0;
    if (node != nullptr) {
        node->unk00 = zero;
        node->unk08 = node;
        node->unk10 = zero;
        node->unk18 = zero;
        node->unk20 = zero;
        node->unk28 = zero;
        node->unk30 = static_cast<uint32_t>(zero);
        node->unk38 = zero;
    } else {
        node = nullptr;
    }
    return node;
}
}   // namespace f4m_141cd0a90

// @f4 0x141cd0ac0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Allocate   bstobjectarena.h:160
namespace f4m_141cd0ad0 {
class CullingJob {
public:
    struct SubGroupAlloc;
};

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    void* visibleSet;
    void* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x141cd0ad0
template <> BSCuller* BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace f4m_141cd0ad0

// @f4 0x141cd0b20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141cd0b30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141cd0b30

// @f4 0x141cd0b70
// `anonymous namespace'::CullerArenaScrapHeap::Allocate   bscullingprocess.cpp:92
namespace f4m_141cd0b80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Allocate(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t items;
    uint8_t pad9[0x8f];
    long lock;

    void Process(uint32_t value);
};

void Container::Process(uint32_t value)
{
    long* lockPtr = &lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Allocate(&items, (uint64_t)value, 0x10);
    if (lockPtr) {
        _mm_mfence();
        _InterlockedExchange(lockPtr, 0);
    }
}
}   // namespace f4m_141cd0b80

// @f4 0x141cd0c00
// CullingJob::SubGroupScrapHeap::Allocate   bscullingprocess.cpp:1059
namespace f4m_141cd0c10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Allocate(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t body;
    uint8_t pad9[0x8f];
    long lockWord;

    void Run(uint32_t value);
};

void Container::Run(uint32_t value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Allocate(&body, (uint64_t)value, 0x10);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_141cd0c10

// @f4 0x141cd0c90
// CullingJob::BatchCull::BatchAccum   bscullingprocess.cpp:849
namespace f4m_141cd0ca0 {
extern "C" void BSCullingGroup_AccumulatePasses(void* a, void* b);

struct RefCounted_141cd0ca0 {
    void* vtable;
    volatile long refCount;
};

struct Obj_141cd0ca0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_141cd0ca0* unk18;
};

extern "C" void CullingJob_BatchCull_BatchAccum(Obj_141cd0ca0* self)
{
    BSCullingGroup_AccumulatePasses(self->unk00, self->unk18);
    RefCounted_141cd0ca0* p = self->unk18;
    if (p != nullptr) {
        self->unk18 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(RefCounted_141cd0ca0*)>(vt[1])(p);
        }
    }
}
}   // namespace f4m_141cd0ca0

// @f4 0x141cd0cd0
// CullingJob::BatchCull::BatchCullP1Arena   bscullingprocess.cpp:774
#pragma push_macro("NDEBUG")
namespace f4m_141cd0ce0 {
#ifndef NDEBUG
#define NDEBUG
#endif

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
    void Set(const NiFrustum& akFrustum, const NiTransform& akTransform);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// Partial layout: the world transform and the view frustum.
class NiCamera
{
public:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
    uint8_t unknown0B0[0xB0];
    NiFrustum m_kViewFrustum;
};

namespace BSPreCulledObjects
{
    bool QEnabled();
}

struct BSCompoundFrustum;

class CullingJob
{
public:
    class BatchCull
    {
    public:
        static void BatchCullP1Arena(void* apData);
    };
};

class BSCuller
{
    friend class CullingJob::BatchCull;

private:
    void ProcessCompoundFrustum(bool abFlag);
    void ProcessVectorFrustum(bool abFlag);

public:
    DirectX::XMFLOAT4A kPlanes[6];
    uint8_t unknown060[0x3A00];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned int uiSize;
    uint8_t unknown3A6C[3];
    bool bIgnorePrecull;
};

struct BSCompoundFrustum
{
    uint8_t unknown000[0xC4];
    unsigned int uiNumOps;
};

struct SubGroupAlloc {};

template <class T, class Alloc, unsigned N>
struct BSTObjectArena : Alloc
{
    struct Page
    {
        T items[N];
        Page* next;
    };

    struct Iterator
    {
        Iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        Iterator(const Iterator& aRhs) : pPos(aRhs.pPos), pPage(aRhs.pPage) {}
        Iterator& operator=(const Iterator& aRhs)
        {
            pPos = aRhs.pPos;
            pPage = aRhs.pPage;
            return *this;
        }

        T* pPos;
        Page* pPage;

        bool operator==(const Iterator& aRhs) const { return pPos == aRhs.pPos; }
        bool operator!=(const Iterator& aRhs) const { return pPos != aRhs.pPos; }

        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->items + N) {
                pPage = pPage->next;
                if (pPage)
                    pPos = pPage->items;
            }
            return *this;
        }
    };

    Iterator End() const
    {
        T* pos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pos >= pCurr->items + N && pCurr->next)
            pos = pCurr->next->items;
        return Iterator(pos, 0);
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSCuller, SubGroupAlloc, 1> SubGroupArena;

// Partial layout: one sub group's cullers.
struct SubGroup
{
    SubGroupArena kCullers;
    uint8_t unknown038[8];
};

typedef BSTObjectArena<SubGroup, SubGroupAlloc, 16> GroupArena;

// Partial layout.
struct ArenaOwner
{
    uint8_t unknown000[0x60];
    GroupArena kArena;
};

// Partial layout: the job data shared by the arena cull jobs.
struct ArenaCullData
{
    ArenaOwner* pOwner;
    const NiCamera* pCamera;
    const NiPlane* pPlanes;
    void* unknown018;
    GroupArena::Iterator kGroupIter;
    GroupArena::Iterator kGroupEnd;
    SubGroupArena::Iterator kCullerIter;
    SubGroupArena::Iterator kCullerEnd;
    long lLock;
};

// src: PC_PDB_2019 0x141cd0ce0
void CullingJob::BatchCull::BatchCullP1Arena(void* apData)
{
    ArenaCullData* pData = static_cast<ArenaCullData*>(apData);
    DirectX::XMFLOAT4A f4planes[6];
    bool bPlanes = false;

    if (pData->pCamera) {
        NiFrustumPlanes kcamplanes;
        kcamplanes.Set(pData->pCamera->m_kViewFrustum, pData->pCamera->m_kWorld);
        bPlanes = true;
        for (int i = 0; i < 6; ++i)
            f4planes[i] = reinterpret_cast<const DirectX::XMFLOAT4A&>(kcamplanes.m_akCullingPlanes[i]);
    }

    if (pData->pPlanes) {
        for (int i = 0; i < 6; ++i)
            _mm_store_ps(&f4planes[i].x, _mm_loadu_ps(&pData->pPlanes[i].m_kNormal.x));
        bPlanes = true;
    }

    for (;;) {
        if (_InterlockedIncrement(&pData->lLock) == 1) {

        if (!pData->kGroupIter.pPos) {
            pData->kGroupIter = pData->pOwner->kArena.Begin();
            pData->kGroupEnd = pData->pOwner->kArena.End();
            pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
            pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
        } else if (pData->kCullerIter == pData->kCullerEnd && pData->kGroupIter != pData->kGroupEnd) {
            if (++pData->kGroupIter != pData->kGroupEnd) {
                pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
                pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
            }
        }

        BSCuller* pCuller = pData->kCullerIter.pPos;
        if (pCuller == pData->kCullerEnd.pPos) {
            _InterlockedDecrement(&pData->lLock);
            return;
        }
        ++pData->kCullerIter;
        _InterlockedDecrement(&pData->lLock);

        if (bPlanes) {
            for (int i = 0; i < 6; ++i)
                _mm_store_ps(&pCuller->kPlanes[i].x, _mm_load_ps(&f4planes[i].x));
        }

        if (pCuller->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || pCuller->bIgnorePrecull)) {
            if (pCuller->pCompoundFrustum && pCuller->pCompoundFrustum->uiNumOps != 0)
                pCuller->ProcessCompoundFrustum(false);
            else
                pCuller->ProcessVectorFrustum(false);
        }
        } else {
            _InterlockedDecrement(&pData->lLock);
        }
    }
}
}   // namespace f4m_141cd0ce0
#pragma pop_macro("NDEBUG")

// @f4 0x141cd10b0
// CullingJob::BatchCull::BatchProcessCuller   bscullingprocess.cpp:721
namespace f4m_141cd10c0 {
// src: PC_PDB_2019 0x141cd10c0
//
// CullingJob::BatchCull::BatchProcessCuller
//
// Rebuilds the batch's camera frustum planes from the job context, copies them
// into the culler's plane array, optionally overwrites them from the batch's
// own frustum, then runs the culler over the batch.

class NiPlane {
public:
    NiPlane();
    float a, b, c, d;
};

class NiFrustum {
public:
    NiPlane planes[6];
};

class NiTransform {
public:
    uint8_t pad[0x70];
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& transform);
    NiPlane planes[6];       // 0x00
    uint32_t active;         // 0x60
    uint32_t active2;        // 0x64
};

class BSPreCulledObjects {
public:
    uint8_t pad[0xc4];
    uint32_t enabled;        // 0xc4
};

extern "C" bool BSPreCulledObjects_QEnabled();                        // BSPreCulledObjects::QEnabled
extern "C" void BSCuller_ProcessVectorFrustum(void* culler, bool full);  // BSCuller::ProcessVectorFrustum
extern "C" void BSCuller_ProcessCompoundFrustum(void* culler, bool full);  // BSCuller::ProcessCompoundFrustum

class BSCuller {
public:
    NiPlane planes[6];                    // 0x00
    uint8_t pad60[0x3a00];
    BSPreCulledObjects* preCulledObjects; // 0x3a60
    uint32_t count;                       // 0x3a68
    uint8_t pad3a6c[3];
    uint8_t flag;                         // 0x3a6f
};

class CullingJob {
public:
    class BatchCull {
    public:
        static void BatchProcessCuller(void* apData);
    };
};

// The job context the batch reads its camera transform and frustum from.
struct CullerContext {
    uint8_t pad000[0x70];
    NiTransform transform;   // 0x70
    uint8_t pad0e0[0x160 - 0x70 - 0x70];
    NiFrustum frustum;       // 0x160
};

// The per-batch argument block handed to the job function.
struct BatchArg {
    uint8_t pad00[0x8];
    BSCuller* culler;        // 0x08
    uint8_t pad10[0x8];
    CullerContext* context;  // 0x18
    NiFrustum* frustums;     // 0x20
};

void CullingJob::BatchCull::BatchProcessCuller(void* apData)
{
    BatchArg* self = (BatchArg*)apData;
    const size_t count = 6;

    if (self->context)
    {
        NiFrustumPlanes kcamplanes;
        kcamplanes.active = 0x3f;
        kcamplanes.active2 = 0x3f;
        kcamplanes.Set(self->context->frustum, self->context->transform);

        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)kcamplanes.planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    if (self->frustums)
    {
        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)self->frustums->planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    BSCuller* culler = self->culler;
    if (culler->count > 0)
    {
        if (BSPreCulledObjects_QEnabled() && culler->flag == 0)
            return;

        if (culler->preCulledObjects && culler->preCulledObjects->enabled)
            return BSCuller_ProcessCompoundFrustum(culler, false);

        BSCuller_ProcessVectorFrustum(culler, false);
    }
}
}   // namespace f4m_141cd10c0

// @f4 0x141cd11e0
// CullingJob::BatchCull::BatchProcessNodeCuller   bscullingprocess.cpp:739
namespace f4m_141cd11f0 {
class NiPlane {
public:
  NiPlane();
  float normal[3], constant;
};
class NiFrustum {
public:
  float left, right, top, bottom, nearPlane, farPlane;
  bool ortho;
};
class __declspec(align(16)) NiTransform {
public:
  float rotate[3][4], translate[3], scale;
};
class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
  void Set(const NiFrustum &, const NiTransform &);
};
class NiCamera {
public:
  char localAndParent[0x70];
  NiTransform worldTransform;
  char cameraData[0xb0];
  NiFrustum frustum;
};
class BSCompoundFrustum {
public:
  char frustumData[0xc4];
  unsigned planeCount;
};
struct GeometryFlags {
  unsigned char flags[4], state;
  GeometryFlags() {
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    state = 0;
  }
};
struct __declspec(align(16)) PlaneVector {
  float a[4];
};
class BSCuller {
public:
  PlaneVector kPlanes[6];
  __m128 fpSphereBounds[512];
  void *pObject[512];
  GeometryFlags pFlags[512];
  BSCompoundFrustum *pCompoundFrustum;
  unsigned uiSize;
  bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas,
      bIgnorePrecull;
  BSCuller()
      : pCompoundFrustum(0), uiSize(0), bBeginGroupingAlphas(false),
        bEndGroupingAlphas(false), bNoSortGroupedAlphas(false),
        bIgnorePrecull(false) {}
  void SetPlanes(const NiPlane *planes) {
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(kPlanes[i].a, _mm_loadu_ps(planes[i].normal));
  }
  void BSCuller_ProcessCompoundFrustum(bool);
  void BSCuller_ProcessVectorFrustum(bool);
};
namespace BSPreCulledObjects {
bool QEnabled();
}
namespace CullingJob {
class BatchCull;
struct SubGroupAlloc {};
struct SubGroup;
} // namespace CullingJob
template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  Page *head, **next, *tail, *freePages;
  T *pEnd, *pBegin;
  unsigned size;
  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else
      pBegin = n->items;
    head->next = freePages;
    freePages = head;
    head = n;
  }
  void *BSTObjectArena_Reserve();
};
namespace CullingJob {
struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  BSCuller *pCurrent;
};
} // namespace CullingJob
class BSCullingGroup {
public:
  PlaneVector pCullingPlanes[6];
  char cullingArenas[0xf8];
  BSCompoundFrustum *pCompoundFrustum;

protected:
  friend class CullingJob::BatchCull;
  void ProcessNodeCuller(BSCuller &, CullingJob::SubGroup *);
};
namespace CullingJob {
class BatchCull {
  struct BatchParam {
    SubGroup *pSubGroup;
    BSCuller *pCuller;
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
  };
  static void BatchProcessNodeCuller(void *);
};

// src: PC_PDB_2019 0x141cd11f0
void BatchCull::BatchProcessNodeCuller(void *apData) {
  BatchParam *batch = static_cast<BatchParam *>(apData);
  if (batch->pCamera) {
    NiFrustumPlanes kcamplanes;
    kcamplanes.Set(batch->pCamera->frustum, batch->pCamera->worldTransform);
    batch->pCuller->SetPlanes(kcamplanes.m_akCullingPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  if (batch->pPlanes) {
    batch->pCuller->SetPlanes(batch->pPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  BSCuller *c = batch->pCuller;
  if (c->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || c->bIgnorePrecull)) {
    if (c->pCompoundFrustum && c->pCompoundFrustum->planeCount)
      c->BSCuller_ProcessCompoundFrustum(false);
    else
      c->BSCuller_ProcessVectorFrustum(false);
  }
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> &arena =
      batch->pSubGroup->kCullers;
  for (; arena.size; --arena.size) {

    if (++arena.pBegin >= arena.head->items + 1)
      arena.PopPage();
  }
  while (arena.head)
    arena.PopPage();
  arena.next = &arena.head;
  arena.tail = 0;
  arena.pEnd = 0;
  arena.pBegin = 0;

  batch->pSubGroup->pCurrent =
      new (batch->pSubGroup->kCullers.BSTObjectArena_Reserve()) BSCuller;
  BSCullingGroup *group = batch->pGroup;
  BSCuller *cur = batch->pSubGroup->pCurrent;
  for (int i = 0; i < 6; ++i)
    _mm_store_ps(cur->kPlanes[i].a, _mm_load_ps(group->pCullingPlanes[i].a));
  batch->pSubGroup->pCurrent->pCompoundFrustum =
      batch->pGroup->pCompoundFrustum;
  batch->pGroup->ProcessNodeCuller(*batch->pCuller, batch->pSubGroup);
}
} // namespace CullingJob
}   // namespace f4m_141cd11f0

// @f4 0x141cd14d0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Begin   bstobjectarena.h:554
namespace f4m_141cd14e0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd14e0

// @f4 0x141cd1540
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::Begin   bstobjectarena.h:554
namespace f4m_141cd1550 {
// A position in a block chain: the current pointer and the block it is in.
struct ChainPosition
{
    ChainPosition(char* current, void* block) : current(current), block(block) {}

    char* current;
    void* block;
};

// Owner of the chain: link to the next chain at 0x3a70.
struct ChainOwner
{
    uint8_t unk0000[0x3a70];
    char* next;  // 0x3a70
};

// Reader over a block chain.
struct ChainReader
{
    void* block;
    void* unk08;
    ChainOwner* owner;  // 0x10
    void* unk18;
    char* start;        // 0x20
    char* end;          // 0x28

    // The start pointer, moved on to the next chain when it has run past this one.
    char* ResolvedStart() const
    {
        char* current = start;
        if (owner && current >= reinterpret_cast<char*>(&owner->next) && owner->next)
            current = owner->next;
        return current;
    }

    ChainPosition BSTObjectArena_Begin_2() const;
};

// Returns the reader's current position.
ChainPosition ChainReader::BSTObjectArena_Begin_2() const
{
    return end == start ? ChainPosition(ResolvedStart(), 0) : ChainPosition(block ? end : 0, block);
}
}   // namespace f4m_141cd1550

// @f4 0x141cd15b0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Begin   bstobjectarena.h:554
namespace f4m_141cd15c0 {
struct Entry;
struct EntryBlock;

struct EntryCursor
{
    Entry* entry;
    EntryBlock* block;
    EntryCursor(Entry* position, EntryBlock* owner) : entry(position), block(owner) {}
};

struct EntryRange
{
    EntryBlock* block;
    EntryBlock* lastBlock;
    const unsigned char* storage;
    const unsigned char* storageEnd;
    Entry* first;
    Entry* last;

    Entry* EmptyPosition() const
    {
        Entry* position = first;
        if (storage)
        {
            Entry* const* next = reinterpret_cast<Entry* const*>(storage + 0x3a70);
            if (reinterpret_cast<uintptr_t>(position) >= reinterpret_cast<uintptr_t>(next))
            {
                Entry* successor = *next;
                if (successor)
                    position = successor;
            }
        }
        return position;
    }

    EntryCursor BSTObjectArena_Begin_3() const;
};

EntryCursor EntryRange::BSTObjectArena_Begin_3() const
{
    return last == first
        ? EntryCursor(EmptyPosition(), 0)
        : EntryCursor(block ? last : 0, block);
}
}   // namespace f4m_141cd15c0

// @f4 0x141cd1630
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cd1640 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141cd1640
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_141cd1640

// @f4 0x141cd16b0
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cd16c0 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CullingJob_BatchCull_CullParamArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cd16c0

// @f4 0x141cd1700
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Clear   bstobjectarena.h:367
namespace f4m_141cd1710 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class ScrapHeap
{
public:
    unsigned char state[0x90];
    void Deallocate(void* apMem);
};

struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

template <class T>
struct BSAutoLock
{
    T* pLock;
    BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    void Release()
    {
        if (pLock)
            pLock->Unlock();
    }
};

class BSCuller
{
public:
    unsigned char data[0x3a70];
};

namespace CullingJob
{
    class SubGroupScrapHeap
    {
    public:
        virtual ~SubGroupScrapHeap();

        ScrapHeap kHeap;               // 08
        BSNonReentrantSpinLock kLock;  // 98 (shared between culling threads)

        void Deallocate(void* apMem)
        {
            BSAutoLock<BSNonReentrantSpinLock> lock(kLock);
            kHeap.Deallocate(apMem);
            lock.Release();
        }
    };

    // Allocator policy of the culling arenas: pages come from the SubGroupScrapHeap singleton.
    struct SubGroupAlloc
    {
    };
}

extern CullingJob::SubGroupScrapHeap* DAT_146098e38;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T items[N];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void FreeHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(pNext);
        }
        if (abFreeMemory) {
            DAT_146098e38->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void PopFront(bool abFreeMemory)
    {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= reinterpret_cast<char*>(pHead->items + N))
            FreeHeadPage(abFreeMemory);
        --Size;
    }

    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x141cd1710
template <>
void BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Clear(bool abFreeMemory)
{
    while (Size)
        PopFront(abFreeMemory);
    while (pHead)
        FreeHeadPage(abFreeMemory);
    ppTail = &pHead;
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    if (abFreeMemory) {
        while (pAvail) {
            Page* pNext = pAvail->pNext;
            DAT_146098e38->Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace f4m_141cd1710

// @f4 0x141cd1910
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::ClearFront   bstobjectarena.h:346
namespace f4m_141cd1920 {
extern "C" void BSTObjectArena_RemoveHeadPage(void* self);

// A 0x3a70-byte block header; the fields below are the ones this unit touches.
struct Block {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void BSTObjectArena_ClearFront(Block* self) {
    uint64_t base = self->unk00;
    self->unk28 += 0x3a70;
    uint64_t limit = base + 0x3a70;
    if (self->unk28 >= limit) {
        BSTObjectArena_RemoveHeadPage(self);
    }
    --self->unk30;
}
}   // namespace f4m_141cd1920

// @f4 0x141cd1a10
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap>::Create   bstsingleton.h:217
namespace f4m_141cd1a20 {
extern void* DAT_146098e28;
extern unsigned char DAT_146098e40[];
extern unsigned char DAT_146098e48[];
extern uint32_t DAT_146098ed8;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void* BSTSingletonSDMOpStaticBuffer_Create()
{
    DAT_146098e28 = DAT_146098e40;
    ScrapHeap_ctor(DAT_146098e48, ScrapHeap_QMaxMemory(), 0x40000);
    DAT_146098ed8 = 0;
    return DAT_146098e40;
}
}   // namespace f4m_141cd1a20

// @f4 0x141cd1a50
// BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::Create   bstsingleton.h:217
namespace f4m_141cd1a60 {
extern void* DAT_146098e38;
extern unsigned char DAT_146098f30[];
extern unsigned char DAT_146098f38[];
extern uint32_t DAT_146098fc8;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void* BSTSingletonSDMOpStaticBuffer_Create_2()
{
    DAT_146098e38 = DAT_146098f30;
    ScrapHeap_ctor(DAT_146098f38, ScrapHeap_QMaxMemory(), 0x10000);
    DAT_146098fc8 = 0;
    return DAT_146098f30;
}
}   // namespace f4m_141cd1a60

// @f4 0x141cd1a90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141cd1aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141cd1aa0

// @f4 0x141cd1ad0
// `anonymous namespace'::CullerArenaScrapHeap::Deallocate   bscullingprocess.cpp:102
namespace f4m_141cd1ae0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Deallocate(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void Execute(void* value);
};

void Processor::Execute(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Deallocate(&state, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_141cd1ae0

// @f4 0x141cd1b60
// CullingJob::SubGroupScrapHeap::Deallocate   bscullingprocess.cpp:1066
namespace f4m_141cd1b70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Deallocate(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void CullingJob_SubGroupScrapHeap_Deallocate(void* value);
};

void Processor::CullingJob_SubGroupScrapHeap_Deallocate(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Deallocate(&state, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_141cd1b70

// @f4 0x141cd1c00
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap>::Destroy   bstsingleton.h:225
namespace f4m_141cd1c10 {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e28;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy(void* self)
{
    
    
    
    
    
    ScrapHeap_dtor((uint8_t*)self + 8);
    DAT_146098e28 = 0;
}
}   // namespace f4m_141cd1c10

// @f4 0x141cd1c20
// BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::Destroy   bstsingleton.h:225
namespace f4m_141cd1c30 {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e38;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy_2(void* self)
{
    
    
    
    
    
    ScrapHeap_dtor((uint8_t*)self + 8);
    DAT_146098e38 = 0;
}
}   // namespace f4m_141cd1c30

// @f4 0x141cd1c50
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cd1c60 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A 104-byte element that holds one counted object.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<NiRefObject> object;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// The storage of an array of the elements.
struct ItemArray {
    void BSTArray_DestructItems(uint32_t index, uint32_t count);

    Item* data;
};

// Ends count elements starting at an index, dropping the objects they hold.
void ItemArray::BSTArray_DestructItems(uint32_t index, uint32_t count)
{
    Item* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~Item();
        ++item;
    }
}
}   // namespace f4m_141cd1c60

// @f4 0x141cd2530
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:301
namespace f4m_141cd2540 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141cd2540

// @f4 0x141cd2590
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1133
namespace f4m_141cd25a0 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141cd25a0

// @f4 0x141cd2650
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:236
namespace f4m_141cd2660 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141cd2660

// @f4 0x141cd26b0
// BSCullingProcess::GetRTTI   bscullingprocess.h:381
namespace f4m_141cd26c0 {
extern char BSCullingProcess_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSCullingProcess_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSCullingProcess_GetRTTI() const
{
    return &BSCullingProcess_ms_RTTI;
}
}   // namespace f4m_141cd26c0

// @f4 0x141cd26c0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:217
namespace f4m_141cd26d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141cd26d0

// @f4 0x141cd26e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:215
namespace f4m_141cd26f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141cd26f0

// @f4 0x141cd2700
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:213
namespace f4m_141cd2710 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141cd2710

// @f4 0x141cd2710
// BSTSingletonSDM<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cd2720 {
extern unsigned char DAT_146098ee0[];
extern void* DAT_146098e30;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_146098e30 == 0)
    {
        DAT_146098e30 = CullingJob_BatchCull_ctor(DAT_146098ee0);
    }
}
}   // namespace f4m_141cd2720

// @f4 0x141cd2740
// BSTSingletonSDM<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cd2750 {
extern void* DAT_146098e28;
extern unsigned char DAT_146098e40[];
extern unsigned char DAT_146098e48[];
extern uint32_t DAT_146098ed8;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDM_InitSDM_2()
{
    if (DAT_146098e28 == 0) {
        DAT_146098e28 = DAT_146098e40;
        ScrapHeap_ctor(DAT_146098e48, ScrapHeap_QMaxMemory(), 0x40000);
        DAT_146098e28 = DAT_146098e40;
        DAT_146098ed8 = 0;
    }
}
}   // namespace f4m_141cd2750

// @f4 0x141cd27a0
// BSTSingletonSDM<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cd27b0 {
extern void* DAT_146098e38;
extern unsigned char DAT_146098f30[];
extern unsigned char DAT_146098f38[];
extern uint32_t DAT_146098fc8;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDM_InitSDM_3()
{
    if (DAT_146098e38 == 0) {
        DAT_146098e38 = DAT_146098f30;
        ScrapHeap_ctor(DAT_146098f38, ScrapHeap_QMaxMemory(), 0x10000);
        DAT_146098e38 = DAT_146098f30;
        DAT_146098fc8 = 0;
    }
}
}   // namespace f4m_141cd27b0

// @f4 0x141cd2800
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cd2810 {
extern unsigned char DAT_146098ee0[];
extern void* DAT_146098e30;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_146098e30 == 0)
    {
        DAT_146098e30 = CullingJob_BatchCull_ctor(DAT_146098ee0);
    }
}
}   // namespace f4m_141cd2810

// @f4 0x141cd2830
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cd2840 {
extern void* DAT_146098e28;
extern unsigned char DAT_146098e40[];
extern unsigned char DAT_146098e48[];
extern uint32_t DAT_146098ed8;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_146098e28 == 0) {
        DAT_146098e28 = DAT_146098e40;
        ScrapHeap_ctor(DAT_146098e48, ScrapHeap_QMaxMemory(), 0x40000);
        DAT_146098e28 = DAT_146098e40;
        DAT_146098ed8 = 0;
    }
}
}   // namespace f4m_141cd2840

// @f4 0x141cd2890
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cd28a0 {
extern void* DAT_146098e38;
extern unsigned char DAT_146098f30[];
extern unsigned char DAT_146098f38[];
extern uint32_t DAT_146098fc8;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDMBase_InitSDM_3()
{
    if (DAT_146098e38 == 0) {
        DAT_146098e38 = DAT_146098f30;
        ScrapHeap_ctor(DAT_146098f38, ScrapHeap_QMaxMemory(), 0x10000);
        DAT_146098e38 = DAT_146098f30;
        DAT_146098fc8 = 0;
    }
}
}   // namespace f4m_141cd28a0

// @f4 0x141cd28f0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141cd2900 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 104);
}
}   // namespace f4m_141cd2900

// @f4 0x141cd2930
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141cd2940 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace f4m_141cd2940

// @f4 0x141cd29c0
// BSTSingletonSDM<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cd29d0 {
extern void* DAT_146098e30;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_146098e30 != 0)
    {
        CullingJob_BatchCull_dtor(DAT_146098e30);
        DAT_146098e30 = 0;
    }
}
}   // namespace f4m_141cd29d0

// @f4 0x141cd29f0
// BSTSingletonSDM<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cd2a00 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e28;
}

void BSTSingletonSDM_KillSDM_2()
{
    uint64_t val = DAT_146098e28;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        DAT_146098e28 = 0;
    }
}
}   // namespace f4m_141cd2a00

// @f4 0x141cd2a20
// BSTSingletonSDM<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cd2a30 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e38;
}

void BSTSingletonSDM_KillSDM_3()
{
    uint64_t val = DAT_146098e38;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        DAT_146098e38 = 0;
    }
}
}   // namespace f4m_141cd2a30

// @f4 0x141cd2a50
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cd2a60 {
extern void* DAT_146098e30;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_146098e30 != 0)
    {
        CullingJob_BatchCull_dtor(DAT_146098e30);
        DAT_146098e30 = 0;
    }
}
}   // namespace f4m_141cd2a60

// @f4 0x141cd2a80
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cd2a90 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e28;
}

void BSTSingletonSDMBase_KillSDM_2()
{
    uint64_t val = DAT_146098e28;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        DAT_146098e28 = 0;
    }
}
}   // namespace f4m_141cd2a90

// @f4 0x141cd2ab0
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cd2ac0 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t DAT_146098e38;
}

void BSTSingletonSDMBase_KillSDM_3()
{
    uint64_t val = DAT_146098e38;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        DAT_146098e38 = 0;
    }
}
}   // namespace f4m_141cd2ac0

// @f4 0x141cd2ae0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:148
namespace f4m_141cd2af0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141cd2af0

// @f4 0x141cd2af0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::PageEnd   bstobjectarena.h:66
namespace f4m_141cd2b00 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141cd2b00

// @f4 0x141cd2b00
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::PageEnd   bstobjectarena.h:66
namespace f4m_141cd2b10 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_2(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b10

// @f4 0x141cd2b10
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_141cd2b20 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141cd2b20

// @f4 0x141cd2b20
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::PageEndT   bstobjectarena.h:68
namespace f4m_141cd2b30 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_2(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b30

// @f4 0x141cd2b30
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::PageEndT   bstobjectarena.h:68
namespace f4m_141cd2b40 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_3(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b40

// @f4 0x141cd2b40
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141cd2b50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cd2b50

// @f4 0x141cd2b50
// BSCuller::QBeginGroupingAlphas   bscullingprocess.h:118
namespace f4m_141cd2b60 {
// src: reasoned; a 5-byte entry
struct Entry_141cd2b60 {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct Table_141cd2b60 {
    char unk0000[0x3062];
    Entry_141cd2b60 entries[1];  // 3062
};

// src: reasoned; the first byte of entry i. Name unknown.
unsigned char BSCuller_QBeginGroupingAlphas(const Table_141cd2b60* table, unsigned int i)
{
    return table->entries[i].a;
}
}   // namespace f4m_141cd2b60

// @f4 0x141cd2b60
// BSFadeNode::FlattenedGeometryData::QBound   bsfadenode.h:109
namespace f4m_141cd2b70 {
// Returns the pointer it was given unchanged.
void* BSFadeNode_FlattenedGeometryData_QBound(void* p)
{
    return p;
}
}   // namespace f4m_141cd2b70

// @f4 0x141cd2b70
// BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::QBuffer   bstsingleton.h:212
namespace f4m_141cd2b80 {
extern char DAT_146098ee0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_146098ee0;
}
}   // namespace f4m_141cd2b80

// @f4 0x141cd2b80
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap>::QBuffer   bstsingleton.h:212
namespace f4m_141cd2b90 {
extern char DAT_146098e40;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_2() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_2() const
{
    return &DAT_146098e40;
}
}   // namespace f4m_141cd2b90

// @f4 0x141cd2b90
// BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::QBuffer   bstsingleton.h:212
namespace f4m_141cd2ba0 {
extern char DAT_146098f30;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_3() const
{
    return &DAT_146098f30;
}
}   // namespace f4m_141cd2ba0

// @f4 0x141cd2ba0
// BSCullingGroup::QCallFadeNodeOnVisible   bscullingprocess.h:308
namespace f4m_141cd2bb0 {
// movzx eax, byte ptr [rcx + 0x169]. // src: reasoned name

unsigned char BSCullingGroup_QCallFadeNodeOnVisible(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x169);
}
}   // namespace f4m_141cd2bb0

// @f4 0x141cd2bb0
// BSCullingGroup::QCamera   bscullingprocess.h:311
namespace f4m_141cd2bc0 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* BSCullingGroup_QCamera(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd2bc0

// @f4 0x141cd2bc0
// NiCullingProcess::QCustomCullPlanes   nicullingprocess.h:143
namespace f4m_141cd2bd0 {
struct Obj { char m_pad[1]; };
Obj* NiCullingProcess_QCustomCullPlanes(Obj* self) { return (Obj*)((char*)self + 0xac); }
}   // namespace f4m_141cd2bd0

// @f4 0x141cd2bd0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::QEmpty   bstobjectarena.h:157
namespace f4m_141cd2be0 {
struct Object_141cd2be0
{
    bool BSTObjectArena_QEmpty() const;

    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Compares the field with zero.
bool Object_141cd2be0::BSTObjectArena_QEmpty() const
{
    return value == 0;
}
}   // namespace f4m_141cd2be0

// @f4 0x141cd2be0
// BSCompoundFrustum::QEmpty   bscompoundfrustum.h:125
namespace f4m_141cd2bf0 {
// BSCompoundFrustum_QEmpty: whether the 32-bit value at +0xC4 is zero.
// src: reasoned (name unknown)
struct Object_141cd2bf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t value;  // C4

    bool BSCompoundFrustum_QEmpty();
};

bool Object_141cd2bf0::BSCompoundFrustum_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_141cd2bf0

// @f4 0x141cd2bf0
// BSCuller::QEndGroupingAlphas   bscullingprocess.h:120
namespace f4m_141cd2c00 {
// The table indexed here has five bytes per element.  src: reasoned name
struct FiveByteEntry {
    uint8_t bytes[5];
};

// The object holding the table at +0x3063.  src: reasoned name
struct TableOwner {
    char pad00[0x3063];
    FiveByteEntry entries[1];  // +0x3063
};

// Returns the first byte of the indexed table entry.  src: reasoned name
uint8_t BSCuller_QEndGroupingAlphas(TableOwner* self, uint32_t index)
{
    return (&self->entries[0])[index].bytes[0];
}
}   // namespace f4m_141cd2c00

// @f4 0x141cd2c00
// BSCuller::QIgnorePrecull   bscullingprocess.h:129
namespace f4m_141cd2c10 {
// src: reasoned name; reads the object's byte-valued state flag.
unsigned int GetObjectByteStateFlag(void* object)
{
    return *(static_cast<unsigned char*>(object) + 0x3a6f);
}
}   // namespace f4m_141cd2c10

// @f4 0x141cd2c10
// BSTSingletonSDM<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141cd2c20 {
extern void* DAT_146098e30;

void* BSTSingletonSDM_QInstance()
{
    return DAT_146098e30;
}
}   // namespace f4m_141cd2c20

// @f4 0x141cd2c20
// BSTSingletonSDM<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141cd2c30 {
extern void* DAT_146098e28;

void* BSTSingletonSDM_QInstance_2()
{
    return DAT_146098e28;
}
}   // namespace f4m_141cd2c30

// @f4 0x141cd2c30
// BSTSingletonSDM<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141cd2c40 {
extern void* DAT_146098e38;

void* BSTSingletonSDM_QInstance_3()
{
    return DAT_146098e38;
}
}   // namespace f4m_141cd2c40

// @f4 0x141cd2c40
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::QInstance   bstsingleton.h:138
namespace f4m_141cd2c50 {
extern void* DAT_146098e30;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_146098e30;
}
}   // namespace f4m_141cd2c50

// @f4 0x141cd2c50
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap> > >::QInstance   bstsingleton.h:138
namespace f4m_141cd2c60 {
extern void* DAT_146098e28;

void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_146098e28;
}
}   // namespace f4m_141cd2c60

// @f4 0x141cd2c60
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap> > >::QInstance   bstsingleton.h:138
namespace f4m_141cd2c70 {
extern void* DAT_146098e38;

void* BSTSingletonSDMBase_QInstance_3()
{
    return DAT_146098e38;
}
}   // namespace f4m_141cd2c70

// @f4 0x141cd2c70
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141cd2c80 {
extern char DAT_146098e30;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_146098e30;
}
}   // namespace f4m_141cd2c80

// @f4 0x141cd2c80
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::CullerArenaScrapHeap,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::CullerArenaScrapHeap> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141cd2c90 {
extern char DAT_146098e28;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_2() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_2() const
{
    return &DAT_146098e28;
}
}   // namespace f4m_141cd2c90

// @f4 0x141cd2c90
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141cd2ca0 {
extern char DAT_146098e38;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_3() const
{
    return &DAT_146098e38;
}
}   // namespace f4m_141cd2ca0

// @f4 0x141cd2ca0
// BSTScatterTableDefaultKVStorage<NiAVObject *,bool>::QKey   bstscattertable.h:1615
namespace f4m_141cd2cb0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141cd2cb0

// @f4 0x141cd2cb0
// BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141cd2cc0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141cd2cc0

// @f4 0x141cd2cc0
// BSCuller::QObj   bscullingprocess.h:125
namespace f4m_141cd2cd0 {
struct Object_141cd2cd0
{
    void* BSCuller_QObj(uint32_t index) const;

    uint8_t unk00[0x2060];
    void* items[1]; // 0x2060
};

// Returns the item at the index.
void* Object_141cd2cd0::BSCuller_QObj(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_141cd2cd0

// @f4 0x141cd2cd0
// BSCuller::QPlanes   bscullingprocess.h:94
namespace f4m_141cd2ce0 {
// Returns its argument unchanged.
void* BSCuller_QPlanes(void* object)
{
    return object;
}
}   // namespace f4m_141cd2ce0

// @f4 0x141cd2ce0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::QSize   bstobjectarena.h:154
namespace f4m_141cd2cf0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_QSize(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141cd2cf0

// @f4 0x141cd2cf0
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::QSize   bstobjectarena.h:154
namespace f4m_141cd2d00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_QSize_2(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141cd2d00

// @f4 0x141cd2d00
// BSCuller::QSize   bscullingprocess.h:127
namespace f4m_141cd2d10 {
struct Obj {
    char m_pad[0x3a68];
    int m_value;
};

int BSCuller_QSize(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd2d10

// @f4 0x141cd2d10
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:163
namespace f4m_141cd2d20 {
extern char DAT_14384e788;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14384e788;
}
}   // namespace f4m_141cd2d20

// @f4 0x141cd2d20
// NiCullingProcess::QUseCustomCullPlanes   nicullingprocess.h:134
namespace f4m_141cd2d30 {
// movzx eax, byte ptr [rcx + 0x11f]. // src: reasoned name

unsigned char NiCullingProcess_QUseCustomCullPlanes(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x11f);
}
}   // namespace f4m_141cd2d30

// @f4 0x141cd2d30
// BSTScatterTableDefaultKVStorage<NiAVObject *,bool>::QValue   bstscattertable.h:1616
namespace f4m_141cd2d40 {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_QValue(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cd2d40

// @f4 0x141cd2d40
// BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141cd2d50 {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cd2d50

// @f4 0x141cd2d50
// BSCuller::QVis   bscullingprocess.h:116
namespace f4m_141cd2d60 {
struct FlagBits
{
    uint8_t low;
    uint8_t high;
    uint8_t unknown002[3];
};

struct FlagTable
{
    uint8_t unknown000[0x3060];
    FlagBits entries[1];
};

uint8_t BSCuller_QVis(FlagTable* object, uint32_t index)
{
    return object->entries[index].high | object->entries[index].low;
}
}   // namespace f4m_141cd2d60

// @f4 0x141cd2d70
// BSCombinedTriShape::QWorldDatas   bscombinedtrishape.h:110
namespace f4m_141cd2d80 {
struct Obj { char m_pad[1]; };
Obj* BSCombinedTriShape_QWorldDatas(Obj* self) { return (Obj*)((char*)self + 0x1c0); }
}   // namespace f4m_141cd2d80

// @f4 0x141cd2d80
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:916
namespace f4m_141cd2d90 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141cd2d90

// @f4 0x141cd2eb0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141cd2ec0 {
uint64_t CullingJob_SubGroupScrapHeap_Deallocate(uint64_t, uint64_t);

extern uint64_t DAT_146098e38;

uint64_t BSTObjectArena_RemoveHeadPage(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t value601 = DAT_146098e38;
        const uint64_t callResult671 = CullingJob_SubGroupScrapHeap_Deallocate(value601, value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult671;
    } else {
        const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value861;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value971;
        result = value971;
    }
    return result;
}
}   // namespace f4m_141cd2ec0

// @f4 0x141cd2f30
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Reserve   bstobjectarena.h:72
namespace f4m_141cd2f40 {
extern "C" unsigned __int64 DAT_146098e28;
extern "C" void* CullerArenaScrapHeap_Allocate(unsigned __int64 a1, int a2);

// Page of a subgroup arena; its allocation holds 0x400 bytes of objects.
struct SubGroupPage // src: PDB 1.10.155
{
    char objects[0x400];
    SubGroupPage* pNext;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>
struct SubGroupArena // src: PDB 1.10.155
{
    char pad0[8];
    SubGroupPage** ppTail;
    SubGroupPage* pCurr;
    SubGroupPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    int Size;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Reserve // src: PDB 1.10.155
char* BSTObjectArena_Reserve_3(SubGroupArena* arena)
{
    SubGroupPage* pCurr = arena->pCurr;
    if (pCurr == nullptr || (SubGroupPage**)arena->pCurrAddPos == &pCurr->pNext)
    {
        SubGroupPage* pAvail = arena->pAvail;
        if (pAvail != nullptr)
        {
            arena->pAvail = pAvail->pNext;
        }
        else
        {
            pAvail = (SubGroupPage*)CullerArenaScrapHeap_Allocate(DAT_146098e28, 0x408);
        }
        if (pAvail != nullptr)
        {
            pAvail->pNext = nullptr;
            *arena->ppTail = pAvail;
            arena->ppTail = &pAvail->pNext;
        }
        bool wasEmpty = arena->pCurrHeadPos == nullptr;
        arena->pCurr = pAvail;
        arena->pCurrAddPos = (char*)pAvail;
        if (wasEmpty)
        {
            arena->pCurrHeadPos = (char*)pAvail;
        }
    }
    char* result = arena->pCurrAddPos;
    ++arena->Size;
    arena->pCurrAddPos = result + 0x40;
    return result;
}
}   // namespace f4m_141cd2f40

// @f4 0x141cd2fc0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Reserve   bstobjectarena.h:72
namespace f4m_141cd2fd0 {
// src: PC_PDB_2019 0x141cd2fd0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Reserve

extern "C" void* CullingJob_SubGroupScrapHeap_Allocate(void* container, unsigned int size);
extern "C" void* DAT_146098e38;

struct Page
{
    char  data[0x3a70];
    void* next;   // +0x3a70
};

struct Arena
{
    void*          pHead;     // +0x00
    void**         ppTail;    // +0x08
    Page*          pCurr;     // +0x10
    Page*          pAvail;    // +0x18
    Page*          field20;   // +0x20
    Page*          field28;   // +0x28
    unsigned int   Size;      // +0x30
    char           pad[20];   // +0x34
};

void* BSTObjectArena_Reserve(Arena* self)
{
    Page* curr = self->pCurr;

    if (!curr || (char*)self->field20 == (char*)curr + 0x3a70)
    {
        Page* avail = self->pAvail;

        if (avail)
            self->pAvail = (Page*)avail->next;
        else
            avail = (Page*)CullingJob_SubGroupScrapHeap_Allocate((void*)DAT_146098e38, 0x3a78);

        if (avail)
        {
            avail->next = 0;
            *self->ppTail = avail;
            self->ppTail = &avail->next;
        }

        self->pCurr = avail;
        self->field20 = avail;
        if (!self->field28)
            self->field28 = avail;
    }

    Page* result = self->field20;
    ++self->Size;
    self->field20 = (Page*)((char*)result + 0x3a70);
    return result;
}
}   // namespace f4m_141cd2fd0

// @f4 0x141cd3070
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:370
namespace f4m_141cd3080 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141cd3080

// @f4 0x141cd31c0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1077
namespace f4m_141cd31d0 {
struct HashMap_141cd31d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141cd31d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141cd31d0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141cd31d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141cd31d0

// @f4 0x141cd32f0
// CullingJob::BatchCull::WaitBatch   bscullingprocess.cpp:1022
namespace f4m_141cd3300 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
struct QueueObject { virtual void unused0(); virtual void Release(); uint32_t refCount; uint32_t pad0; };
struct QueueEntry { QueueObject* object; char payload[0x60]; };
struct QueueBlock { char header[0x18]; QueueEntry entries[1]; };
struct QueueOwner {
    char pad0[0x08];
    QueueBlock* block;
    char pad1[0x08];
    uint32_t count;
    uint32_t pad2;
    void* workerState;
    char pad3[0x08];
    uint32_t pendingCount;
    uint32_t pad4;
    void* doneEvent;
};
void CullingJob_BatchCull_WaitBatch(QueueOwner* owner)
{
    if (owner->count != 0) {
        WaitForSingleObjectEx(owner->doneEvent, 0xFFFFFFFF, 0);
        QueueBlock* block = owner->block;
        if (block) {
            uint32_t n = owner->count;
            if (n != 0) {
                uint64_t remaining = n;
                QueueEntry* entry = &block->entries[0];
                do {
                    QueueObject* object = entry->object;
                    if (object) {
                        long left = _InterlockedDecrement((long*)&object->refCount);
                        if (left == 0)
                            object->Release();
                    }
                    entry = (QueueEntry*)((char*)entry + 0x68);
                } while (--remaining);
            }
            owner->count = 0;
        }
        if (owner->workerState)
            owner->pendingCount = 0;
    }
}
}   // namespace f4m_141cd3300

// @f4 0x141cd3410
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::begin   bstobjectarena.h:555
namespace f4m_141cd3420 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3420

// @f4 0x141cd3480
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::begin   bstobjectarena.h:555
namespace f4m_141cd3490 {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_2() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_2() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3490

// @f4 0x141cd34f0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::begin   bstobjectarena.h:555
namespace f4m_141cd3500 {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_3() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_3() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3500

// @f4 0x142af4c50
// `dynamic initializer for 'BSCullingProcess::ms_RTTI''   bscullingprocess.cpp:1669
namespace f4m_142af4c60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCullingProcess_ms_RTTI;
extern TypeInfo NiCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCullingProcess type by name.  src: STRING "BSCullingProcess"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSCullingProcess_ms_RTTI, "BSCullingProcess", &NiCullingProcess_ms_RTTI);
}
}   // namespace f4m_142af4c60

// @f4 0x142af4c70
// CullingJob::INI::`dynamic initializer for 'bBatchEnabled''   bscullingprocess.cpp:1042
namespace f4m_142af4c80 {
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
extern Setting CullingJob_INI_bBatchEnabled;   // INISetting "bCullingBatch:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void CullingJob_INI_destroy_bBatchEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCullingBatch:General": registers it with the INISettingCollection.
// src: STRING "bCullingBatch:General" (the key of the setting at CullingJob_INI_bBatchEnabled)
void InitINISetting_bCullingBatch_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&CullingJob_INI_bBatchEnabled);
    etMemContextS = uiSaved;
    atexit_f(CullingJob_INI_destroy_bBatchEnabled);
}
}   // namespace f4m_142af4c80

// @f4 0x142bfe6a0
// CullingJob::INI::`dynamic atexit destructor for 'bBatchEnabled''
namespace f4m_142bfe6b0 {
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
extern void* CullingJob_INI_bBatchEnabled;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bCullingBatch:General" (the key of the setting at CullingJob_INI_bBatchEnabled)
void DestroyINISetting_bCullingBatch_General()
{
	CullingJob_INI_bBatchEnabled = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&CullingJob_INI_bBatchEnabled));
	Setting_dtor(&CullingJob_INI_bBatchEnabled);
}
}   // namespace f4m_142bfe6b0
