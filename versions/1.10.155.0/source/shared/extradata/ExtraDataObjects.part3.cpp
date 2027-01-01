#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include "BSExtraData.h"
#include "BSTArray.h"

// @f4 0x1400c16d0
// ExtraAttachedArrows3D::Update   extradataobjects.cpp:4135
namespace f4m_1400c16d0 {
typedef unsigned __int64 Tick;
extern "C" __declspec(dllimport) Tick __stdcall GetTickCount64();
extern float DAT_1436d2e88;
extern bool BSFadeNode_bFadeEnabled;

struct FadeNode {
  unsigned char sceneObject[0x108];
  Tick flags;
  unsigned char fadeParameters[0x90];
  float fade;
  bool flagged(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct SceneObject {
  void **vtable;
  unsigned char objectState[0x100];
  Tick flags;
  bool isNode() const { return ((flags >> 14) & 1) != 0; }
  FadeNode *asNode() {
    typedef FadeNode *(*GetNode)(SceneObject *);
    return reinterpret_cast<GetNode>(vtable[6])(this);
  }
};
struct FadeEntry {
  SceneObject *object;
  Tick queued;
  void *context;
  bool complete() const {
    if (!object || !object->isNode())
      return false;
    FadeNode *n = object->asNode();
    return n && ((!n->flagged(15) && BSFadeNode_bFadeEnabled && n->fade <= 0.0f) ||
                 (n->flagged(38) && n->fade == 1.0f));
  }
  bool transitioning() const {
    if (!object || !object->isNode())
      return false;
    FadeNode *n = object->asNode();
    return n && (n->flagged(38) || (n->fade > 0.0f && n->fade < 1.0f));
  }
  void beginFade() const {
    if (!object || !object->isNode())
      return;
    FadeNode *n = object->asNode();
    if (n) {
      n->flags &= ~(Tick(1) << 15);
      n->flags |= Tick(1) << 38;
    }
  }
};
extern void ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(FadeEntry *);
struct FadeQueue {
  unsigned char metadata[0x18];
  FadeEntry *entries;
  unsigned __int64 capacity;
  unsigned count;
  unsigned cursorState;
  unsigned short tail, head;
  bool expired(unsigned short i) const {
    FadeEntry *first = entries;
    Tick now = GetTickCount64();
    return float(now - first[i].queued) >= DAT_1436d2e88 * 1000.0f;
  }
};

void ExtraAttachedArrows3D_Update(FadeQueue *queue, bool checkFade) {
  unsigned short index = queue->head;
  const unsigned short start = index;
  while (queue->expired(index)) {
    if (!checkFade || queue->entries[index].complete()) {
      ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(&queue->entries[index]);
      if (++queue->head == queue->count)
        queue->head = 0;
    } else if (!queue->entries[index].transitioning()) {
      queue->entries[index].beginFade();
    }
    if (++index == queue->count)
      index = 0;
    if (index == start)
      break;
  }
}
}   // namespace f4m_1400c16d0

// @f4 0x1400c1c50
// ExtraAttachedArrows3D::DataItem::IsVisible   extradataobjects.cpp:4213
namespace f4m_1400c1c50 {
extern bool BSFadeNode_bFadeEnabled;
extern float DAT_142c48d60;

template <class T>
class NiPointer
{
public:
    T* pObject;

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

struct NiMatrix3
{
    float m00, m01, m02, pad0;
    float m10, m11, m12, pad1;
    float m20, m21, m22, pad2;
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

class BSFadeNode;

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual BSFadeNode* GetAsBSFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    void* m_spCollisionObject;
    unsigned long long m_uFlags;
    void* m_pUserData;
    float m_fFadeAmount;
    unsigned int m_uiFlagsEx;

    bool GetFlag(unsigned int bit) const
    {
        return ((m_uFlags >> bit) & 1) != 0;
    }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** m_ppkChildren;
    unsigned short m_usArraySize;
    unsigned short m_usAllocSize;
    unsigned short m_usGrowBy;
    unsigned short m_usNumValid;
    void* m_spEffectList;
    void* m_pNodeUserData;
};

class BSFadeNode : public NiNode
{
public:
    void* m_pGeomGroup0;
    void* m_pGeomGroup1;
    void* m_pGeomGroup2;
    void* m_pGeomGroup3;
    void* m_pGeomGroup4;
    void* m_pGeomGroup5;
    float m_fNearDistSqr;
    float m_fFarDistSqr;
    float m_fLastFade;
    float m_fCurrentFadeAlpha;
    float m_fBoundRadius;
    float m_fTimeSinceUpdate;
    unsigned int m_uiFrameCounter;
    float m_fFadeStart;
    float m_fFadeEnd;
    float m_fFadeMax;
    float m_fFadeScale;
    float m_fFadeTimer;
    float m_fCurrentFade;
};

class BGSProjectile;

namespace ExtraAttachedArrows3D
{
class DataItem
{
public:
    NiPointer<NiAVObject> spArrow3D;
    unsigned __int64 uiTimeStamp;
    BGSProjectile* pSource;

    bool IsVisible() const;
};
}

struct FadeCheckResult
{
    BSFadeNode* pFadeNode;
    bool bVisible;
};

static inline FadeCheckResult CheckArrowFade(NiAVObject* apArrow)
{
    FadeCheckResult res;
    if (apArrow && apArrow->GetFlag(14))
    {
        BSFadeNode* pNode = apArrow->GetAsBSFadeNode();
        res.pFadeNode = pNode;
        if (pNode && !pNode->GetFlag(15) && BSFadeNode_bFadeEnabled && pNode->m_fCurrentFade <= 0.0f)
        {
            res.bVisible = false;
            return res;
        }
    }
    else
    {
        res.pFadeNode = 0;
    }
    res.bVisible = true;
    return res;
}

// src: PC_PDB_2019 0x1400c1c50
bool ExtraAttachedArrows3D::DataItem::IsVisible() const
{
    FadeCheckResult res = CheckArrowFade(spArrow3D);
    if (!res.bVisible)
        return false;
    if (res.pFadeNode && res.pFadeNode->GetFlag(38) && res.pFadeNode->m_fCurrentFade == DAT_142c48d60)
        return false;
    return true;
}
}   // namespace f4m_1400c1c50

// @f4 0x1400c1ce0
// ExtraAttachedArrows3D::DataItem::IsFadingOut   extradataobjects.cpp:4227
namespace f4m_1400c1ce0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual __int64 s6();
};

extern unsigned char DAT_142c48d60[];

unsigned char ExtraAttachedArrows3D_DataItem_IsFadingOut(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1001;
    __int64 v1004;
    __int64 v1017;
    
    float v1019;
    float v1020;
    unsigned char v1021;
    unsigned char v1022;
    {
    unsigned char t2;
    unsigned char t6;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    if (v1002 != (__int64)0) {
        __int64 v1018;
          v1003 = (unsigned int)(*(unsigned int*)((char*)(v1002) + 264));
        v1001 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)14);
        t2 = (unsigned char)((unsigned char)(v1001) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            {
                  __int64& v1004_in1 = v1004;
                  __int64 v1002_in1 = v1002;
                  __int64& v1001_in1 = v1001;
                  v1004_in1 = (__int64)(*(__int64*)((char*)(v1002_in1)));
                  v1001_in1 = (__int64)((vc0*)(v1002_in1))->s6();
              }
            if (v1001 != (__int64)0) {
                v1017 = (__int64)(*(__int64*)((char*)(v1001) + 264));
                v1018 = (__int64)((unsigned __int64)(v1017) >> (unsigned char)38);
                t6 = (unsigned char)((unsigned char)(v1018) & (unsigned char)1);
                if (t6 == (unsigned char)0) {
                    v1019 = (float)(*(float*)((char*)(v1001) + 416));
                    v1020 = (float)((float)0);
                    if (v1019 <= v1020) goto L1400c1d35;
                    if (v1019 >= (float)(*(float*)DAT_142c48d60)) goto L1400c1d35;
                }
                v1021 = (unsigned char)((unsigned char)1);
                return (unsigned char)(v1021);
            }
        }
    }
    }
    L1400c1d35:;
    v1022 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1022);
}
}   // namespace f4m_1400c1ce0

// @f4 0x1400c2710
// ExtraRefrPath::SetupTranslation   extradataobjects.cpp:4907
namespace f4m_1400c2710 {
extern const float DAT_142c48d68;  // Largest finite float.

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator+=(const NiPoint3& delta)
    {
        x += delta.x;
        y += delta.y;
        z += delta.z;
        return *this;
    }
    void operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
extern NiPoint3 NiPoint3_ZERO;

class ExtraRefrPath {
public:
    uint8_t baseData[0x18];
    NiPoint3 startPosition, startTangent, startRotation;
    NiPoint3 endPosition, endTangent, endRotation;
    float speed, maxRotationSpeed;
    float distanceTraveled, elapsed;

    void SetTranslation(const NiPoint3& from, const NiPoint3& rotation,
                        const NiPoint3& to, const NiPoint3& targetRotation,
                        float linearSpeed, float angularSpeed);
};

static __forceinline void WrapAngle(float& angle)
{
    const float pi = 3.14159265358979323846f;
    if (angle > pi)
        angle = fmodf(angle - (-pi), 2 * pi) - pi;
    else if (angle < -pi)
        angle = fmodf(angle - (-pi), 2 * pi) + pi;
}

static __forceinline void WrapAngles(NiPoint3& angles)
{
    WrapAngle(angles.x);
    WrapAngle(angles.y);
    WrapAngle(angles.z);
}

// src: ExtraRefrPath RTTI and the moving-reference setup caller.
// The rotation difference is wrapped before adding it to the starting angles.
void ExtraRefrPath::SetTranslation(const NiPoint3& from, const NiPoint3& rotation,
                                   const NiPoint3& to, const NiPoint3& targetRotation,
                                   float linearSpeed, float angularSpeed)
{
    startPosition = from;
    startTangent = NiPoint3_ZERO;
    startRotation = rotation;
    endPosition = to;
    endTangent = NiPoint3_ZERO;

    NiPoint3 delta = {targetRotation.x - rotation.x, targetRotation.y - rotation.y,
                      targetRotation.z - rotation.z};
    WrapAngles(delta);
    endRotation = startRotation;
    endRotation += delta;
    WrapAngles(startRotation);
    WrapAngles(endRotation);
    speed = linearSpeed;
    maxRotationSpeed = angularSpeed == 0 ? DAT_142c48d68 : angularSpeed;
    distanceTraveled = 0;
    elapsed = 0;
}
}   // namespace f4m_1400c2710

// @f4 0x1400c2ac0
// ExtraRefrPath::SetupSpline   extradataobjects.cpp:4952
namespace f4m_1400c2ac0 {
extern "C" float fmodf(float value, float divisor);

struct PathPoint {
    float axis[3];
    void SetScaled(const float* direction, float scale) {
        axis[0] = direction[0] * scale;
        axis[1] = direction[1] * scale;
        axis[2] = direction[2] * scale;
    }
};

struct PathRotation {
    __declspec(align(16)) float rows[3][4];
};

extern void NiMatrix3_FromEulerAnglesXYZ(PathRotation* rotation, float x, float y, float z);

struct PathEndpoint {
    PathPoint position, tangent, angles;
};

struct PathSegment {
    PathPoint controlPoints[2];
    PathEndpoint start, end;
    float duration, limit, elapsed;
    unsigned int state;
};

void ExtraRefrPath_SetupSpline(PathSegment* segment, const PathPoint& startPosition,
                   const PathPoint& startAngles, const PathPoint& endPosition,
                   const PathPoint& endAngles, float scale, float duration, float limit) {
    segment->start.position = startPosition;
    segment->end.position = endPosition;
    segment->start.angles = startAngles;
    segment->end.angles = endAngles;

    const float pi = 3.14159265358979323846f;
    const float lower = -pi;
    float& startX = segment->start.angles.axis[0];
    if (startX > pi)
        startX = fmodf(startX - lower, 2.0f * pi) - pi;
    else if (startX < lower)
        startX = fmodf(startX - lower, 2.0f * pi) + pi;
    float& startY = segment->start.angles.axis[1];
    if (startY > pi)
        startY = fmodf(startY - lower, 2.0f * pi) - pi;
    else if (startY < lower)
        startY = fmodf(startY - lower, 2.0f * pi) + pi;
    float& startZ = segment->start.angles.axis[2];
    if (startZ > pi)
        startZ = fmodf(startZ - lower, 2.0f * pi) - pi;
    else if (startZ < lower)
        startZ = fmodf(startZ - lower, 2.0f * pi) + pi;
    float& endX = segment->end.angles.axis[0];
    if (endX > pi)
        endX = fmodf(endX - lower, 2.0f * pi) - pi;
    else if (endX < lower)
        endX = fmodf(endX - lower, 2.0f * pi) + pi;
    float& endY = segment->end.angles.axis[1];
    if (endY > pi)
        endY = fmodf(endY - lower, 2.0f * pi) - pi;
    else if (endY < lower)
        endY = fmodf(endY - lower, 2.0f * pi) + pi;
    float& endZ = segment->end.angles.axis[2];
    if (endZ > pi)
        endZ = fmodf(endZ - lower, 2.0f * pi) - pi;
    else if (endZ < lower)
        endZ = fmodf(endZ - lower, 2.0f * pi) + pi;

    PathRotation start, end;
    NiMatrix3_FromEulerAnglesXYZ(&start, segment->start.angles.axis[0], segment->start.angles.axis[1], segment->start.angles.axis[2]);
    segment->start.tangent.SetScaled(start.rows[1], scale);
    NiMatrix3_FromEulerAnglesXYZ(&end, segment->end.angles.axis[0], segment->end.angles.axis[1], segment->end.angles.axis[2]);
    segment->end.tangent.SetScaled(end.rows[1], scale);
    segment->duration = duration;
    segment->limit = limit == 0.0f ? FLT_MAX : limit;
    segment->elapsed = 0.0f;
    segment->state = 1;
}
}   // namespace f4m_1400c2ac0

// @f4 0x1400d8970
// BSWrap   bscoremath.inl:118
namespace f4m_1400d8970 {
// BSWrap_f: wraps *a_value into the range [a_min, a_max] using the floating-point
// remainder of its distance from a_min. Leaves it alone when the range is inverted.

float fmodf_f(float a_x, float a_y);

void BSWrap_f(float* a_value, float a_min, float a_max)
{
    if (a_min > a_max) {
        return;
    }
    float value = *a_value;
    if (value > a_max) {
        *a_value = fmodf_f(value - a_min, a_max - a_min) + a_min;
    } else if (value < a_min) {
        *a_value = fmodf_f(value - a_min, a_max - a_min) + a_max;
    }
}
}   // namespace f4m_1400d8970
