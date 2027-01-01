#include "f4_common.h"
#include <math.h>
#include "NiTransform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141297930
// LoadingMenu::HandleEvent   loadingmenu.cpp:833
namespace f4m_141297940 {
class NiPoint2 {
public:
  float x, y;
};

class ThumbstickEvent {
public:
  virtual ~ThumbstickEvent();
  char inputData[0x1c];
  int handled;
  char userEvent[8];
  int idCode;
  bool disabled;
  float xValue;
  float yValue;
};

extern float DAT_143808390;
extern float DAT_1438082b8;
extern float DAT_1438082e8;

class IMenu {
public:
  virtual ~IMenu();
  void *menuData;
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void HandleEvent(const ThumbstickEvent *apEvent);
  bool inputEventHandlingEnabled;
};

class LoadingMenu : public IMenu, public BSInputEventUser {
public:
  char menuState[0x1a8 - 0x20];
  float fFrameTimeDelta;
  char viewState[0x210 - 0x1ac];
  unsigned __int64 LastAdvanceMovieTime;
  unsigned __int64 LastUserInteractTime;
  char modelState[0x274 - 0x220];
  bool AllowRotation;
  bool AutoRotate;
  bool AutoRotateInvert;
  bool HoloMode;
  bool bLoadScreenShown;
  bool LeftStickReady;
  bool RightStickReady;
  bool LeftStickWasPreviouslyActive;
  bool RightStickWasPreviouslyActive;

  virtual void HandleEvent(const ThumbstickEvent *apEvent);

protected:
  void RotateModel(float afDelta);
  void AdjustPan(const NiPoint2 &arDelta);
};

// src: PC_PDB_2019 0x141297940
void LoadingMenu::HandleEvent(const ThumbstickEvent *apEvent) {
  if (apEvent->idCode == 12 && AllowRotation) {
    if (!RightStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        RightStickReady = true;
      else
        RightStickWasPreviouslyActive = true;
      return;
    }
    float fX = apEvent->xValue;
    if (fabsf(fX) <= DAT_143808390)
      return;
    float fDelta = fX * fFrameTimeDelta * DAT_1438082b8;
    LastUserInteractTime = LastAdvanceMovieTime;
    RotateModel(-fDelta);
  } else if (apEvent->idCode == 11) {
    if (!LeftStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        LeftStickReady = true;
      else
        LeftStickWasPreviouslyActive = true;
      return;
    }
    float fX = fabsf(apEvent->xValue) >= DAT_143808390 ? apEvent->xValue : 0.0f;
    float fY = fabsf(apEvent->yValue) < DAT_143808390 ? 0.0f : apEvent->yValue;
    NiPoint2 delta;
    delta.x = fFrameTimeDelta * fX * DAT_1438082e8;
    delta.y = fFrameTimeDelta * fY * DAT_1438082e8;
    AdjustPan(delta);
    LastUserInteractTime = LastAdvanceMovieTime;
  } else {
    return;
  }
  const_cast<ThumbstickEvent *>(apEvent)->handled = 2;
  AutoRotate = false;
}
}   // namespace f4m_141297940

// @f4 0x141298c40
// LoadingMenu::RotateModel   loadingmenu.cpp:745
namespace f4m_141298c50 {
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
struct XMMATRIX {
  __m128 r[4];
};
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
  float fSinAngle, fCosAngle;
  DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  XMMATRIX M;
  __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
  M.r[0] = vTemp;
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
  M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
  M.r[2] = DirectX_g_XMIdentityR2;
  M.r[3] = _mm_setr_ps(0, 0, 0, 1);
  return M;
}
struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  PackedRow &operator+=(PackedRow v) {
    lanes = _mm_add_ps(lanes, v.lanes);
    return *this;
  }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct BasisMatrix {
  PackedRow x, y, z;
  void set(const XMMATRIX &basis) {
    x = basis.r[0];
    y = basis.r[1];
    z = basis.r[2];
  }
  BasisMatrix operator*(const BasisMatrix &other) const {
    BasisMatrix rhs = other;
    BasisMatrix result;
    PackedRow xContribution = rhs.x * x.splat<0>();
    result.x = rhs.y * x.splat<1>();
    result.x += xContribution;
    result.x += rhs.z * x.splat<2>();
    PackedRow yContribution = rhs.x * y.splat<0>();
    result.y = rhs.y * y.splat<1>();
    result.y += yContribution;
    result.y += rhs.z * y.splat<2>();
    result.z = rhs.transform(z);
    return result;
  }
  PackedRow transform(PackedRow v) const {
    PackedRow sum = x * v.splat<0>();
    sum += y * v.splat<1>();
    sum += z * v.splat<2>();
    return sum;
  }
};

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  static void setRow(NiPoint4 &dest, float x, float y, float z, float w) {
    dest.v.x = x;
    dest.v.y = y;
    dest.v.z = z;
    dest.v.w = w;
  }
  static void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
    setRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
  }
  void setRotation(const BasisMatrix &rotation) {
    NiMatrix3 result;
    _mm_store_ps(&result.m_pEntry[0].v.x, rotation.x.lanes);
    _mm_store_ps(&result.m_pEntry[1].v.x, rotation.y.lanes);
    _mm_store_ps(&result.m_pEntry[2].v.x, rotation.z.lanes);
    for (int i = 0; i < 3; ++i)
      copyRow(m_kLocal.m_Rotate.m_pEntry[i], result.m_pEntry[i]);
  }
};

struct ModelEntry {
  char header[0xc];
  volatile unsigned flags;
  char modelState[0x10];
  NiAVObject *model;
  bool isReady() const {
    unsigned state = flags & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};

class LoadingMenu {
protected:
  void RotateModel(float afDelta);

public:
  char uiState[0x118];
  ModelEntry *entry;
  char entryState[0x7c];
  float angle, fModelMinAggregateRotation, fModelMaxAggregateRotation;
  char transformState[0x28];
  BasisMatrix basis;
  char updateState[0x10];
  unsigned long long LastAdvanceMovieTime;
  char timeState[0x10];
  unsigned long long lastRotationTime;
  char animationState[0x46];
  bool AutoRotateInvert;
};
extern const float DAT_142d4bc40, DAT_142c54434;
extern const double DAT_142c89530;
extern float RAD_TO_DEG, DEG_TO_RAD;

class bhkNPCollisionObject {
public:
  static void ResetSim(NiAVObject *apObject, bool);
};

// src: PC_PDB_2019 0x141298c50
void LoadingMenu::RotateModel(float afDelta) {
  if (!entry || !entry->isReady())
    return;
  ModelEntry *current = entry;
  if (!current->model)
    return;
  float degrees = (angle + afDelta) * RAD_TO_DEG;
  if (afDelta < 0 && fModelMinAggregateRotation > DAT_142d4bc40) {
    if (degrees < fModelMinAggregateRotation)
      afDelta = fModelMinAggregateRotation * DEG_TO_RAD - angle;
  } else if (afDelta > 0 && fModelMaxAggregateRotation < DAT_142c54434 &&
             degrees > fModelMaxAggregateRotation) {
    afDelta = fModelMaxAggregateRotation * DEG_TO_RAD - angle;
  }
  if (fabsf(afDelta) > DAT_142c89530) {
    angle += afDelta;
    BasisMatrix rotation;
    rotation.set(XMMatrixRotationZ(-angle));
    current->model->setRotation(rotation * basis);
    bhkNPCollisionObject::ResetSim(this->entry->model, true);
    lastRotationTime = LastAdvanceMovieTime;
  } else
    AutoRotateInvert = !AutoRotateInvert;
}
}   // namespace f4m_141298c50

// @f4 0x1412990e0
// LoadingMenu::AdjustZoom   loadingmenu.cpp:1088
namespace f4m_1412990f0 {
struct ZoomPoint {
  float x, y, z;
  ZoomPoint minus(const ZoomPoint &rhs) const {
    ZoomPoint result = {x - rhs.x, y - rhs.y, z - rhs.z};
    return result;
  }
  float squaredLength() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sum;
  }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 1.0e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
  }
};
struct __declspec(align(16)) SceneTransform {
  float rotation[3][4];
  ZoomPoint translation;
  float scale;
};
struct SceneBound {
  ZoomPoint center;
  float radius;
};
struct LoadingSceneNode {
  virtual ~LoadingSceneNode();
  virtual void DeleteThis();
  long references;
  char objectData[0x24];
  SceneTransform local, world;
  SceneBound bound;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    if (!_InterlockedDecrement(&references))
      DeleteThis();
  }
};
struct LoadingNodePtr {
  LoadingSceneNode *node;
  LoadingNodePtr(LoadingSceneNode *value = 0) : node(value) {
    if (node)
      node->retain();
  }
  LoadingNodePtr(const LoadingNodePtr &value) {
    LoadingSceneNode *ptr = value.node;
    if (ptr)
      ptr->retain();
    node = ptr;
  }
  ~LoadingNodePtr() {
    if (node)
      node->release();
  }
};
struct LoadingModelEntry {
  char resourceKey[12];
  volatile unsigned int state;
  char resourceLinks[16];
  LoadingNodePtr model;
  bool ready() const {
    unsigned int stage = state & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};
struct LoadingModelView {
  char menuData[0x118];
  LoadingModelEntry *resource;
  LoadingSceneNode *camera;
  char inputData[0x84];
  float zoom, minimumZoom, maximumZoom;
  char modelData[0x48];
  float maximumX, maximumZ, minimumX, minimumZ;
  unsigned __int64 currentState;
  char transitionData[0x18];
  unsigned __int64 previousState;
};
struct LoadingSceneManager;
extern LoadingSceneManager *DAT_145a5f890;
extern void *BackgroundScreenModel_GetRenderer(LoadingSceneManager *manager);

inline float ClampZoom(float value, float low, float high) {
  if (value > high)
    value = high;
  else if (value < low)
    value = low;
  return value;
}

void LoadingMenu_AdjustZoom(LoadingModelView *view, float step) throw() {
  float next =
      ClampZoom(view->zoom + step, view->minimumZoom, view->maximumZoom);
  float change = next - view->zoom;
  if (fabsf(change) > 0.0f) {
    view->zoom = next;
    LoadingNodePtr model = view->resource && view->resource->ready()
                               ? LoadingNodePtr(view->resource->model)
                               : LoadingNodePtr();
    void *scene = BackgroundScreenModel_GetRenderer(DAT_145a5f890);
    if (model.node && scene) {
      ZoomPoint direction = {0.0f, 1.0f, 0.0f};
      if (view->camera) {
        direction = view->camera->world.translation;
        direction.normalize();
      }
      float distance = change * model.node->bound.radius;
      direction.x *= distance;
      direction.y *= distance;
      direction.z *= distance;
      ZoomPoint position = model.node->local.translation.minus(direction);
      if (view->minimumX > position.x)
        position.x = view->minimumX;
      if (view->maximumX < position.x)
        position.x = view->maximumX;
      if (view->minimumZ > position.z)
        position.z = view->minimumZ;
      if (view->maximumZ < position.z)
        position.z = view->maximumZ;
      model.node->local.translation = position;
    }
    view->previousState = view->currentState;
  }
}
}   // namespace f4m_1412990f0

// @f4 0x141299b20
// <lambda_b09249c7945b48cf74419cd051b556d6>::operator()   loadingmenu.cpp:1203
namespace f4m_141299b30 {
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

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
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
  uint64_t vertexDesc;
  char pad158[0xc];
  unsigned short usVertexCount;
  uint64_t BSGeometry_GetVertexDesc() const;
};


extern float DirectX_PackedVector_XMConvertHalfToFloat(unsigned short Value);

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  __declspec(align(16)) float t[4];
  t[0] = DirectX_PackedVector_XMConvertHalfToFloat(p[0]);
  t[1] = DirectX_PackedVector_XMConvertHalfToFloat(p[1]);
  t[2] = DirectX_PackedVector_XMConvertHalfToFloat(p[2]);
  t[3] = DirectX_PackedVector_XMConvertHalfToFloat(p[3]);
  return _mm_load_ps(t);
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }
struct Closure {
  float &maxX;
  float &maxY;
  float &minZ;
  float &maxZ;
  int lambda_b09249c7_op_call(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x141299b30
int Closure::lambda_b09249c7_op_call(BSGeometry *apGeom) {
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
    unsigned int stride = (tri->vertexDesc << 2) & 0x3c;
    uint64_t desc = tri->BSGeometry_GetVertexDesc();
    uint64_t flags = desc & 0x40100000000000ULL;
    int r = (flags == 0x40100000000000ULL || flags == 0) ? 1 : 0;
    bool full = r == 1;
    for (unsigned int i = 0; i < count; ++i) {
      if (full)
        verts[i] = *reinterpret_cast<const NiPoint3 *>(data + i * stride);
      else
        StoreFloat3(&verts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(data + i * stride)));
    }
    NiMatrix3::NiMatrix3_TransformVertices(ktrans.rotate, ktrans.translate, count, verts, world);
    for (; j < count; ++j) {
      if (world[j].x > maxX)
        maxX = world[j].x;
      if (world[j].y > maxY)
        maxY = world[j].y;
      minZ = Min(world[j].z, minZ);
      maxZ = Max(world[j].z, maxZ);
    }
    BSGraphics_gRenderer.BSGraphics_Renderer_ReleaseTriShapeDataAccess(access);
    GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(verts);
    GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(world);
  }
  return 0;
}
}   // namespace f4m_141299b30

// @f4 0x14129ac10
// BinarySearch<<lambda_2158f98522195a78093055753fdaa4d3> >   globalfunc.h:138
namespace f4m_14129ac20 {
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
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
struct LoadingPreviewVerticalBounds {
    unsigned char previewState[0x1bc];
    float halfHeight, centerZ;
};
extern float DAT_1438083f0;
struct LoadingScreenTopEdge {
    const NiPoint3& origin;
    const LoadingPreviewVerticalBounds& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset + bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= DAT_1438083f0 ? int(screenY > DAT_1438083f0) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ac20
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenTopEdge& arEval)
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
}   // namespace f4m_14129ac20

// @f4 0x14129ad80
// BinarySearch<<lambda_73a52c3e8f21fd9aeea3775d1f6c7a50> >   globalfunc.h:138
namespace f4m_14129ad90 {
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
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float DAT_1438083d8;
struct LoadingScreenLeftEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset - bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= DAT_1438083d8 ? int(screenX > DAT_1438083d8) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ad90
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenLeftEdge& arEval)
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
}   // namespace f4m_14129ad90

// @f4 0x14129aee0
// BinarySearch<<lambda_b87e443018a50cd4231d8e03be5273d7> >   globalfunc.h:138
namespace f4m_14129aef0 {
extern float DAT_143808408;

class NiCamera
{
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& arWorldPt, float& arOutX, float& arOutY, float afZeroTolerance = 1e-5f) const;
};

struct CameraData
{
    uint8_t unk00[0x1bc];
    float fOffset1BC;
    float fOffset1C0;
};

struct SceneNode
{
    uint8_t unk00[0x1b0];
    const NiCamera* pCamera;
};

struct SceneHolder
{
    const SceneNode* pNode;
};

struct LoadingEvalLambda
{
    const NiPoint3& rPosition;
    const CameraData& rCameraData;
    const SceneHolder& rScene;

    int operator()(float afValue) const
    {
        NiPoint3 kOffset = { 0.0f, 0.0f, (afValue - rCameraData.fOffset1BC) + rCameraData.fOffset1C0 };
        float fPz = kOffset.z + rPosition.z;
        float fPy = kOffset.y + rPosition.y;
        float fPx = kOffset.x + rPosition.x;
        float fX = 0.0f;
        float fY = 0.0f;
        NiPoint3 kPt;
        kPt.z = fPz;
        kPt.x = fPx;
        kPt.y = fPy;
        rScene.pNode->pCamera->WorldPtToScreenPtNoClip(kPt, fX, fY, 1e-5f);

        if (fY >= DAT_143808408)
            return (fY > DAT_143808408) ? 1 : 0;
        return -1;
    }
};

// src: PC_PDB_2019 0x14129aef0
float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingEvalLambda& arEval)
{
    while (aMax - aMin > aGranularity)
    {
        float fMid = (aMin + aMax) * 0.5f;
        int iCmp = arEval(fMid);
        if (iCmp < 0)
        {
            aMin = fMid;
        }
        else if (iCmp > 0)
        {
            aMax = fMid;
        }
        else
        {
            aMax = fMid;
            aMin = fMid;
        }
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_14129aef0
