#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14128ba10
// Inventory3DManager::HandleEvent   inventory3dmanager.cpp:1088
namespace f4m_14128ba20 {
class NiPoint2 {
public:
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    bool operator==(const NiPoint2& rhs) const { return x == rhs.x && y == rhs.y; }
    bool operator!=(const NiPoint2& rhs) const { return !(*this == rhs); }
};

extern "C" const NiPoint2 NiPoint2_ZERO;
extern "C" const float DAT_143807d50;
extern "C" float DAT_145b5b6d4;
extern "C" bool DAT_14379a678;
extern "C" const float DAT_142c4b1f0;

class InputEvent {
    unsigned char eventState[0x24];
    enum Handling : unsigned { kHandled = 2 };
    mutable Handling handling;

public:
    void MarkHandled() const { handling = kHandled; }
};

class MouseMoveEvent : public InputEvent {
    unsigned char mouseState[0x10];

public:
    int mouseX;
    int mouseY;
};

class PlayerControls {
public:
    void ProcessLookInput(NiPoint2& look, NiPoint2* rawLook);
};

extern "C" PlayerControls* DAT_1459da218;

class Inventory3DManager {
public:
    virtual void HandleEvent(const MouseMoveEvent* event);
    void RotateModel(const NiPoint2& rotation);

private:
    enum Flags : unsigned char { kLookInputActive = 8 };
    unsigned char inputState[0x08];
    unsigned char flags;
    unsigned char modelState[0x8f];
    NiPoint2 previousLook;
    unsigned char rotationState[0x91];
    bool mouseRotationEnabled;
};

// src: PC_PDB_2019 0x14128ba20
void Inventory3DManager::HandleEvent(const MouseMoveEvent* event)
{
    NiPoint2 look(static_cast<float>(event->mouseX), static_cast<float>(event->mouseY));
    if (look != NiPoint2_ZERO && previousLook == NiPoint2_ZERO)
        flags |= kLookInputActive;
    if (previousLook != NiPoint2_ZERO && look == NiPoint2_ZERO)
        flags &= ~kLookInputActive;
    previousLook = look;

    if (mouseRotationEnabled) {
        look.x = -look.x;
        const float scale = DAT_145b5b6d4 * DAT_143807d50;
        look.x *= scale;
        look.y *= scale;
        DAT_1459da218->ProcessLookInput(look, nullptr);
        if (DAT_14379a678)
            look.y *= DAT_142c4b1f0;
        RotateModel(look);
        event->MarkHandled();
    }
}
}   // namespace f4m_14128ba20

// @f4 0x14128bf10
// Inventory3DManager::RotateStoredAmount   inventory3dmanager.cpp:1242
namespace f4m_14128bf20 {
extern "C" void Inventory3DManager_RotateModel(void* self, void* value);

struct FUN_14128bf20_Struct {
    uint8_t unk00[0x120];
    float unk120;
};

extern "C" void Inventory3DManager_RotateStoredAmount(FUN_14128bf20_Struct* self)
{
    float value = self->unk120;
    if (value != 0.0f) {
        struct { float f; uint32_t pad; } local;
        local.f = value;
        local.pad = 0;
        Inventory3DManager_RotateModel(self, &local);
    }
}
}   // namespace f4m_14128bf20

// @f4 0x14128cef0
// Inventory3DManager::UpdateModelTransform   inventory3dmanager.cpp:894
namespace f4m_14128cf00 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
extern NiPoint3 NiPoint3_ZERO;
class NiPoint2 {
public:
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
class NiMatrix3 {
public:
  float row[3][4];
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  void FromRotation(const NiMatrix3 &);
};
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class NiAVObject {
public:
  char sceneData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  void Update(NiUpdateData &);
};
class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadiusAsInt(0) {}
};
struct RotationPositionInfo {
  NiPoint3 position;
  NiQuaternion rotation;
};
struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  float PanMinima[2], PanMaxima[2];
  float fInitialDistance;
  char interpolationData[0x5c];
  NiAVObject *pLightOffsetNode;
};
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *, NiBound &);
}
namespace Interface3D {
class Renderer {
public:
  static Renderer *GetByName(const BSFixedString &);
  void GetWorldPointFromScreenPoint(NiPoint3 &, NiPoint2 &, float, bool);
};
} // namespace Interface3D
extern unsigned Interface3D_Renderer_Offscreen_GetRenderTargetHeight(Interface3D::Renderer *);
extern unsigned Interface3D_Renderer_Offscreen_GetRenderTargetWidth(Interface3D::Renderer *);
extern float DAT_143807bd0, DAT_143807bb8, DAT_143807ff0;
class Inventory3DManager {
  char baseData[0x10];
  bool bUseBoundForScale : 1, bStartedZoomThisFrame : 1,
      bUseStoredModelPosition : 1, bRotating : 1,
      bModelPositionInScreenCoords : 1;
  NiPoint3 ModelPosition;
  char modelData[0x34];
  NiPoint3 StoredPostion;
  NiMatrix3 InitialRotation;
  NiQuaternion StoredRotation;
  char inputData[0x20];
  BSFixedString str3DRendererName;

protected:
  void StartItemInterpolation(LoadedInventoryModel &, RotationPositionInfo,
                              RotationPositionInfo);
  void UpdateModelTransform(LoadedInventoryModel &, float);
};

// src: PC_PDB_2019 0x14128cf00
void Inventory3DManager::UpdateModelTransform(LoadedInventoryModel &arModel,
                                              float) {
  RotationPositionInfo start, finish;
  if (bUseStoredModelPosition) {
    start.position = StoredPostion;
    bUseStoredModelPosition = false;
    finish.position = start.position;
    start.rotation = StoredRotation;
    finish.rotation = start.rotation;
  } else {
    NiUpdateData updateData;
    arModel.spModel->Update(updateData);
    float distance = arModel.fInitialDistance;
    if (distance == FLT_MAX) {
      distance = arModel.spModel->translate.Length();
      arModel.fInitialDistance = distance;
    }
    NiBound bound;
    NiPoint3 offset = NiPoint3_ZERO;
    if (bUseBoundForScale) {
      nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
      offset = arModel.spModel->translate - bound.m_kCenter;
    }
    if (!bUseBoundForScale && !bModelPositionInScreenCoords) {
      NiPoint3 previous = arModel.spModel->translate;
      NiPoint3 offsetPosition(0, DAT_143807bb8, -DAT_143807bd0);
      NiPoint3 position = offsetPosition + ModelPosition;
      arModel.spModel->translate = position;
      arModel.pLightOffsetNode->translate = position;
      arModel.spModel->Update(updateData);
      finish.position = start.position = previous + ModelPosition;
    } else {
      Interface3D::Renderer *renderer =
          Interface3D::Renderer::GetByName(str3DRendererName);
      if (renderer) {
        NiPoint2 screenPoint(ModelPosition.x * Interface3D_Renderer_Offscreen_GetRenderTargetWidth(renderer),
                             ModelPosition.y * Interface3D_Renderer_Offscreen_GetRenderTargetHeight(renderer));
        NiPoint3 worldLoc;
        if (bUseBoundForScale) {
          renderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint,
              bound.m_fRadius * ModelPosition.z * DAT_143807ff0, false);
          finish.position = start.position = worldLoc + offset;
        } else {
          renderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint, distance * ModelPosition.z, false);
          nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
          worldLoc.x += arModel.spModel->translate.x;
          worldLoc.z += arModel.spModel->translate.z;
          finish.position = start.position = worldLoc;
        }
      }
    }
    finish.rotation.FromRotation(arModel.spModel->rotate);
    start.rotation = finish.rotation;
  }
  StartItemInterpolation(arModel, start, finish);
}
}   // namespace f4m_14128cf00

// @f4 0x14128d940
// Inventory3DManager::StartItemInterpolation   inventory3dmanager.cpp:1279
namespace f4m_14128d950 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion operator-() const;
  static float Dot(const NiQuaternion &p, const NiQuaternion &q) {
    return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
  }
};
struct RotationPositionInfo {
  NiPoint3 position;
  NiQuaternion rotation;
};
class EaseInEaseOutInterpolator;
class GetCurrentRotationPositionFunctor;
template <class T, class Interp, class Functor> class BSTInterpolator {
public:
  void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent);
};
struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  void *spModel;
  float PanMinima[2], PanMaxima[2];
  float fInitialDistance;
  char modelData[0x40 - 0x2c];
  BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> Interpolator;
};
extern float DAT_143807be8;

class Inventory3DManager {
  char baseData[0x10];

protected:
  void StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start,
                              RotationPositionInfo finish);
};

// src: PC_PDB_2019 0x14128d950
void Inventory3DManager::StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start,
                                                RotationPositionInfo finish) {
  if (start.position.y < 0.0f)
    start.position.y = -start.position.y;
  if (finish.position.y < 0.0f)
    finish.position.y = -finish.position.y;
  if (NiQuaternion::Dot(start.rotation, finish.rotation) < 0.0f)
    finish.rotation = -finish.rotation;
  arModel.Interpolator.StartInterpolation(start, finish, DAT_143807be8, 0.0f);
}
}   // namespace f4m_14128d950

// @f4 0x14128f1f0
// <lambda_cf5458241e0944715d5525956a776b14>::operator()   inventory3dmanager.cpp:629
namespace f4m_14128f200 {
class ScrapHeap {
public:
  void *ScrapHeap_Allocate(uint64_t aSize, uint64_t aAlignment);
  void ScrapHeap_Deallocate(void *apMem);
};
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}


class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
  static void NiMatrix3_TransformVertices(const NiMatrix3 &rot, const NiPoint3 &trn,
                            unsigned int uiVertexCount,
                            const NiPoint3 *pInVertex, NiPoint3 *pOutVertex);
};
class NiTransform {
public:
  NiMatrix3 rotate;
  union {
    float packed[4];
    struct {
      NiPoint3 translate;
      float scale;
    };
  };
  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }
};

namespace BSGraphics {
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char pad00[0x28];
  unsigned char *pVertexData;
};
class Renderer {
public:
  TriShapeDataAccess *BSGraphics_Renderer_GetTriShapeDataAccess(DynamicTriShape *apTriShape,
                                    bool abWaitUntilReady);
  void BSGraphics_Renderer_ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDynamicTriShape;

class BSGeometry {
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
  virtual BSDynamicTriShape *IsDynamicTriShape();
  char pad08[0x68];
  NiTransform kWorld;
};

class BSDynamicTriShape {
public:
  char pad00[0x148];
  BSGraphics::DynamicTriShape *pDynamicData;
  char pad150[0x14];
  unsigned short usVertexCount;
  uint64_t BSGeometry_GetVertexDesc() const;
};


static inline unsigned int HalfToFloatBits(unsigned short aValue) {
  unsigned int mantissa = aValue & 0x3ff;
  unsigned int exponent;
  if ((aValue & 0x7c00) != 0) {
    exponent = (aValue >> 10) & 0x1f;
  } else if (mantissa != 0) {
    exponent = 1;
    do {
      exponent--;
      mantissa <<= 1;
    } while ((mantissa & 0x400) == 0);
    mantissa &= 0x3ff;
  } else {
    exponent = static_cast<unsigned int>(-112);
  }
  return ((aValue & 0x8000) << 16) |
         ((exponent + 112) << 23) | (mantissa << 13);
}

__declspec(align(16)) union VectorU32 {
  unsigned int u[4];
  __m128 v;
};

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  VectorU32 r = {{HalfToFloatBits(p[0]), HalfToFloatBits(p[1]),
                  HalfToFloatBits(p[2]), HalfToFloatBits(p[3])}};
  return r.v;
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline void SetMin(float &r, float v) { r = r < v ? r : v; }
inline void SetMax(float &r, float v) { r = r > v ? r : v; }
struct Closure {
  float &maxRadSq;
  float &minZ;
  float &maxZ;
  int lambda_cf545824_op_call(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x14128f200
int Closure::lambda_cf545824_op_call(BSGeometry *apGeom) {
  BSDynamicTriShape *tri = apGeom->IsDynamicTriShape();
  BSGraphics::DynamicTriShape *dyn = tri ? tri->pDynamicData : 0;
  unsigned int j = 0;
  if (dyn) {
    NiTransform ktrans;
    ktrans.rotate = apGeom->kWorld.rotate;
    ktrans.scale = 1.0f;
    ktrans.setVector(apGeom->kWorld.vector());
    unsigned int count = tri->usVertexCount;

    NiPoint3 *verts = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(count * sizeof(NiPoint3), 8));
    NiPoint3 *world = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(count * sizeof(NiPoint3), 8));

    BSGraphics::TriShapeDataAccess *access =
        BSGraphics_gRenderer.BSGraphics_Renderer_GetTriShapeDataAccess(dyn, true);
    unsigned char *data = access->pVertexData;
    uint64_t desc = tri->BSGeometry_GetVertexDesc();
    unsigned int stride = (desc << 2) & 0x3c;
    for (unsigned int i = 0; i < count; ++i) {
      StoreFloat3(&verts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(data + i * stride)));
    }
    NiMatrix3::NiMatrix3_TransformVertices(ktrans.rotate, ktrans.translate, count, verts, world);
    for (; j < count; ++j) {
      float x = verts[j].x, y = verts[j].y;
      float radSq = x * x + y * y;
      if (radSq > maxRadSq)
        maxRadSq = radSq;
      SetMin(minZ, verts[j].z);
      SetMax(maxZ, verts[j].z);
    }
    BSGraphics_gRenderer.BSGraphics_Renderer_ReleaseTriShapeDataAccess(access);
    GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(verts);
    GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(world);
  }
  return 0;
}
}   // namespace f4m_14128f200

// @f4 0x141290780
// BinarySearch<<lambda_21a0c6838e0e40c15e760251a6dfcfec> >   globalfunc.h:138
namespace f4m_141290790 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct InventoryPreviewBounds {
    unsigned char boundsState[0x30];
    float offsetX;
};
extern float DAT_143807c00;
struct InventoryScreenX {
    const NiPoint3& origin;
    const InventoryPreviewBounds& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= DAT_143807c00 ? int(screenX > DAT_143807c00) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x141290790
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const InventoryScreenX& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_141290790

// @f4 0x141290ba0
// BinarySearch<<lambda_ef5de1e7dcdf39ad5aaead0c96530d85> >   globalfunc.h:138
namespace f4m_141290bb0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct InventoryPreviewVerticalBounds {
    unsigned char boundsState[0x34];
    float halfHeight, centerZ;
};
extern float DAT_143807c18;
struct InventoryScreenBottomEdge {
    const NiPoint3& origin;
    const InventoryPreviewVerticalBounds& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset - bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= DAT_143807c18 ? int(screenY > DAT_143807c18) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x141290bb0
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const InventoryScreenBottomEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_141290bb0
