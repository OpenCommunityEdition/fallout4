#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <DirectXMath.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include <new>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x14284d110
// <lambda_466e87fd4261223589a6a57988b0a9a1>::<lambda_466e87fd4261223589a6a57988b0a9a1>   bsmodeldb.h:365
namespace f4m_14284d120 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_466e87fd_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14284d120

// @f4 0x14284d130
// <lambda_466e87fd4261223589a6a57988b0a9a1>::operator()   bsmodeldb.h:365
namespace f4m_14284d140 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

extern "C" bool lambda_466e87fd_op_call(void** self, void** node)
{
    void* a = *self;
    void* fn = reinterpret_cast<void*>(&BSTSmartPointerPrivate_IfHelperDummy);
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace f4m_14284d140

// @f4 0x14284d170
// NVHBAO::QEnabled   drawworld.cpp:86
namespace f4m_14284d180 {
extern uint8_t DAT_14384f650;
extern void* NVHBAO_pAOContext;

bool NVHBAO_QEnabled()
{
    if (NVHBAO_pAOContext != 0) {
        if (DAT_14384f650 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14284d180

// @f4 0x14284d780
// DrawWorld::InitShadowSceneNode   drawworld.cpp:407
namespace f4m_14284d790 {
struct View_14284d790 {
    char pad00[0x558];
    void* target;  // 558
};
extern View_14284d790* DrawWorld_spDrawWorldAccum;
extern View_14284d790* DrawWorld_spDraw1stPersonAccum;
extern View_14284d790* DrawWorld_spScreenSplatterAccum;

// Points the three global views at the target.
void DrawWorld_InitShadowSceneNode(void* target)
{
    DrawWorld_spDrawWorldAccum->target = target;
    DrawWorld_spDraw1stPersonAccum->target = target;
    DrawWorld_spScreenSplatterAccum->target = target;
}
}   // namespace f4m_14284d790

// @f4 0x14284d7c0
// DrawWorld::Shutdown   drawworld.cpp:419
namespace f4m_14284d7d0 {
// src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// A render object the draw pass holds; the class is not identified yet.
class Unknown14284d7d0Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18(int value);
};

// A render object whose pointer at +0x150 the draw pass clears; the class is not identified yet.
class Unknown14284d7d0Object2 : public Unknown14284d7d0Object
{
public:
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
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    void* unk150;
};

// src: PC_PDB_2019 (class name)
class BSDecalStructuredBufferManager
{
public:
    // src: PC_PDB_2019 0x1428dd8a0
    void InvalidateBuffers();
};

extern NiPointer<NiRefObject> DrawWorld_spDrawWorldAccum;
extern NiPointer<NiRefObject> DrawWorld_spDraw1stPersonAccum;
extern NiPointer<NiRefObject> DrawWorld_spPathingDebugAccum;
extern NiPointer<NiRefObject> DrawWorld_spCombatDebugAccum;
extern NiPointer<NiRefObject> DrawWorld_spLookAtDebugAccum;
extern NiPointer<NiRefObject> DrawWorld_spScreenSplatterAccum;
extern Unknown14284d7d0Object* DrawWorld_pDrawWorldGeomListCullProc0;
extern Unknown14284d7d0Object2* DrawWorld_pDrawWorldGeomListCullProc1;
extern NiPointer<NiRefObject> DrawWorld_spUnitBox;
extern NiPointer<NiRefObject> DrawWorld_sp1stPersonCamera;
extern NiPointer<NiRefObject>* DrawWorld_spFocusLight;
extern uint32_t DrawWorld_uiMaxFocusLightCount;
extern BSDecalStructuredBufferManager DrawWorld_decalBufferManager;

// src: PC_PDB_2019 (namespace name)
namespace DrawWorld
{
    void Shutdown();
}

// src: PC_PDB_2019 0x14284d7d0
void DrawWorld::Shutdown()
{
    DrawWorld_spDrawWorldAccum = 0;
    DrawWorld_spDraw1stPersonAccum = 0;
    DrawWorld_spPathingDebugAccum = 0;
    DrawWorld_spCombatDebugAccum = 0;
    DrawWorld_spLookAtDebugAccum = 0;
    DrawWorld_spScreenSplatterAccum = 0;
    DrawWorld_pDrawWorldGeomListCullProc1->unk150 = 0;
    if (DrawWorld_pDrawWorldGeomListCullProc0)
        DrawWorld_pDrawWorldGeomListCullProc0->Unk18(1);
    if (DrawWorld_pDrawWorldGeomListCullProc1)
        DrawWorld_pDrawWorldGeomListCullProc1->Unk18(1);
    DrawWorld_sp1stPersonCamera = 0;
    DrawWorld_spUnitBox = 0;
    for (uint32_t i = 0; i < DrawWorld_uiMaxFocusLightCount; ++i)
        DrawWorld_spFocusLight[i] = 0;
    DrawWorld_spFocusLight = 0;
    DrawWorld_decalBufferManager.InvalidateBuffers();
}
}   // namespace f4m_14284d7d0

// @f4 0x14284d970
// DrawWorld::SetCameraFOV   drawworld.cpp:448
namespace f4m_14284d980 {
extern unsigned char DrawWorld_bUpdateFOV;
extern unsigned __int64 DrawWorld_pCamera;
extern float DrawWorld_fNearDistance;
extern float DrawWorld_fFarDistance;
void BSShaderUtil_SetCameraFOV(unsigned __int64, float, float, float);
void BSShaderManager_SetFOV(float);

void DrawWorld_SetCameraFOV(float afArg0)
{
	if (DrawWorld_bUpdateFOV)
	{
	BSShaderUtil_SetCameraFOV(DrawWorld_pCamera, afArg0, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
	BSShaderManager_SetFOV(afArg0);
	}
}
}   // namespace f4m_14284d980

// @f4 0x14284d9c0
// DrawWorld::Begin   drawworld.cpp:457
namespace f4m_14284d9d0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-() const {
    NiPoint3 r = {-x, -y, -z};
    return r;
  }
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
struct Viewport {
  float left, right, top, bottom;
};
class NiFrustum {
  float bounds[7];
};
class NiCamera {
public:
  char transforms[160];
  NiPoint3 worldTranslate;
  char worldAndProjection[180];
  NiFrustum m_kViewFrustum;
  float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
  Viewport m_kPort;
};
class BSShaderAccumulator {
public:
  char accumulationState[177];
  bool bZPrePass;
  void SetZPrePass(bool value) { bZPrePass = value; }
  void ClearDebugStats();
  char renderState[1214];
  NiPoint3 kEyePosition;
};
class ShadowSceneNode {
public:
  char sceneState[780];
  NiPoint3 kEyePosition;
};
class NiCullingProcess {
public:
  char visibleSet[24];
  NiCamera *m_pkCamera;
};
class NiAVObject {
public:
  char localRotation[96];
  NiPoint3 localTranslate;
};
class NiUpdateData {
public:
  float time;
  NiCamera *camera;
  unsigned long long flags;
  unsigned updateFlags;
  NiUpdateData(float t, NiCamera *c, unsigned long long f)
      : time(t), camera(c), flags(f), updateFlags(0) {}
};

extern char BSGraphics_gRenderTargetManager, BSGraphics_gRenderer, BSGraphics_gState;
extern void *DAT_1458d0aa8;
extern BSShaderAccumulator *DrawWorld_spDrawWorldAccum, *DrawWorld_spDraw1stPersonAccum, *DrawWorld_spScreenSplatterAccum;
extern SettingT<INISettingCollection> bZPrePass;
extern bool DrawWorld_bUpdateFOV, DrawWorld_bRenderingMenuBG, DrawWorld_b1stPersonInWorld;
extern NiCamera *DrawWorld_pCamera, *DrawWorld_pVisCamera, *ImageSpaceEffectRadialBlur_pWorldCamera;
extern NiCullingProcess *DrawWorld_pDrawWorldGeomListCullProc0, *DrawWorld_pDrawWorldGeomListCullProc1;
extern ShadowSceneNode *BSShaderManager_St, *DrawWorld_pShadowSceneNode;
extern NiAVObject *DrawWorld_pSkyRoot, *DrawWorld_pWeatherRoot;
extern float BSShaderManager_kBackgroundColor, DAT_146722014, DAT_146722018;
extern Viewport BSShaderManager_kFramebufferViewport;
extern float DrawWorld_fAdjustedWorldFOV, DrawWorld_fFarDistance, DrawWorld_fNearDistance, DrawWorld_fCellAppTime;
extern NiPoint3 NiPoint3_INFINITY_POINT3, ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin, ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax;
extern float DrawWorld_f1stPersonFar, DrawWorld_fFullNear;
extern void BSGraphics_RenderTargetManager_SetUseDynamicResolutionViewportAsDefaultViewport(void *self, bool aUseDynamicResolutionViewport);
extern bool BSPreCulledObjects_QEnabled();
extern void BSPreCulledObjects_BeginFrame();
extern void BSPrecomputedVisibility_MultiCellVisibilityData_Update(void *self, bool abImmediate);
extern void BSGraphics_Renderer_SetClearColor(void *self, float r, float g, float b, float a);
extern void NiCullingProcess_SetFrustum(NiCullingProcess *self,
                          class NiFrustum const &kFrustum);
extern void BSShaderManager_UpdateSLIMode();
extern void BSShaderUtil_SetCameraFOV(class NiCamera *apCamera, float afFOV, float afFar,
                          float afNear);
extern void BSShaderManager_SetFOV(float afFOV);
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData &arData);
extern void BSGraphics_State_UpdateTemporalData(void *self);

extern float powf_f(float, float);
namespace DrawWorld {
// src: PC_PDB_2019 0x14284d9d0
void Begin() {
  BSGraphics_RenderTargetManager_SetUseDynamicResolutionViewportAsDefaultViewport(&BSGraphics_gRenderTargetManager, true);
  if (BSPreCulledObjects_QEnabled())
    BSPreCulledObjects_BeginFrame();
  BSPrecomputedVisibility_MultiCellVisibilityData_Update(DAT_1458d0aa8, false);
  DrawWorld_spDrawWorldAccum->SetZPrePass(bZPrePass.uValue.b);
  DrawWorld_spDrawWorldAccum->ClearDebugStats();
  DrawWorld_spDraw1stPersonAccum->SetZPrePass(bZPrePass.uValue.b);
  DrawWorld_spDraw1stPersonAccum->ClearDebugStats();
  DrawWorld_spScreenSplatterAccum->ClearDebugStats();
  DrawWorld_pVisCamera = DrawWorld_pCamera;
  float red = powf_f(BSShaderManager_kBackgroundColor, 2.2f);
  float green = powf_f(DAT_146722014, 2.2f);
  float blue = powf_f(DAT_146722018, 2.2f);
  BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, red, green, blue, 1.0f);
  BSShaderManager_St->kEyePosition = DrawWorld_pVisCamera->worldTranslate;
  DrawWorld_spDrawWorldAccum->kEyePosition = DrawWorld_pVisCamera->worldTranslate;
  DrawWorld_pDrawWorldGeomListCullProc0->m_pkCamera = DrawWorld_pVisCamera;
  NiCullingProcess_SetFrustum(DrawWorld_pDrawWorldGeomListCullProc0, DrawWorld_pVisCamera->m_kViewFrustum);
  DrawWorld_pDrawWorldGeomListCullProc1->m_pkCamera = DrawWorld_pVisCamera;
  NiCullingProcess_SetFrustum(DrawWorld_pDrawWorldGeomListCullProc1, DrawWorld_pVisCamera->m_kViewFrustum);
  DrawWorld_pCamera->m_kPort = BSShaderManager_kFramebufferViewport;
  BSShaderManager_UpdateSLIMode();
  float fov = DrawWorld_fAdjustedWorldFOV;
  if (DrawWorld_bUpdateFOV) {
    BSShaderUtil_SetCameraFOV(DrawWorld_pCamera, fov, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
    BSShaderManager_SetFOV(fov);
  }
  if (DrawWorld_bRenderingMenuBG) {
    Viewport port = {0, 1, 1, 0};
    DrawWorld_pCamera->m_kPort = port;
  }
  DrawWorld_pSkyRoot->localTranslate = DrawWorld_pVisCamera->worldTranslate;
  NiUpdateData SkyUpdateData(0.0f, DrawWorld_pVisCamera, 0);
  NiAVObject_Update(DrawWorld_pSkyRoot, SkyUpdateData);
  DrawWorld_pWeatherRoot->localTranslate = DrawWorld_pVisCamera->worldTranslate;
  NiUpdateData WeatherUpdateData(DrawWorld_fCellAppTime, 0, 1);
  NiAVObject_Update(DrawWorld_pWeatherRoot, WeatherUpdateData);
  ImageSpaceEffectRadialBlur_pWorldCamera = DrawWorld_pVisCamera;
  ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin = NiPoint3_INFINITY_POINT3;
  ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax = -NiPoint3_INFINITY_POINT3;
  DrawWorld_pShadowSceneNode = BSShaderManager_St;
  if (DrawWorld_b1stPersonInWorld) {
    DrawWorld_f1stPersonFar = 1.0f;
    DrawWorld_fFullNear = 0.0f;
  } else {
    DrawWorld_f1stPersonFar = 0.01f;
    DrawWorld_fFullNear = 0.01f;
  }
  BSGraphics_State_UpdateTemporalData(&BSGraphics_gState);
}
} // namespace DrawWorld
}   // namespace f4m_14284d9d0

// @f4 0x14284ddc0
// DrawWorld::LightUpdate   drawworld.cpp:573
namespace f4m_14284ddd0 {
class NiAVObject;
class NiNode;
class BSCullingProcess;

struct NiAVObjectVTable {
    void* precedingSlots[45];
    void (*setAppCulled)(NiAVObject*, bool);
};

struct RotationAxis {
    NiPoint3 direction;
    float padding;
};

struct NiTransform {
    RotationAxis rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiAVObject {
public:
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }

    NiAVObjectVTable* methods;
    char pad08[0x20];
    NiNode* parent;
    NiTransform local;
    NiTransform world;
};

class NiNode : public NiAVObject {};
class NiCamera : public NiAVObject {};

class ShadowSceneNode {
public:
    static void ProcessAllQueuedLights(BSCullingProcess*);
    static bool UpdateQueuedObjectLightingStart(NiAVObject*, ShadowSceneNode*, bool, bool);
    void ComputeAverageLightPos(const NiPoint3&, const NiPoint3&);

    char pad000[0x300];
    NiPoint3 lightingOrigin;
};

extern "C" NiAVObject* DrawWorld_p1stPerson;
extern "C" BSCullingProcess* DrawWorld_pDrawWorldGeomListCullProc0;
extern "C" NiCamera* DrawWorld_pCamera;
extern "C" ShadowSceneNode* BSShaderManager_St[];
extern "C" bool DrawWorld_b1stPersonEnable;
extern "C" NiPoint3 NiPoint3_ZERO;

// Q14: the component-wise transfers preserve the load and store order.
static inline void CopyPoint(NiPoint3& dest, const NiPoint3& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x14284ddd0
void LightUpdate()
{
    NiAVObject*& firstPerson = DrawWorld_p1stPerson;
    ShadowSceneNode*& scene = BSShaderManager_St[0];
    NiCamera*& camera = DrawWorld_pCamera;

    firstPerson->SetAppCulled(false);
    ShadowSceneNode::ProcessAllQueuedLights(DrawWorld_pDrawWorldGeomListCullProc0);

    CopyPoint(scene->lightingOrigin, camera->parent->local.translate);
    ShadowSceneNode::UpdateQueuedObjectLightingStart(firstPerson, scene, true, true);
    CopyPoint(scene->lightingOrigin, NiPoint3_ZERO);

    {
        NiPoint3 direction;
        CopyPoint(direction, camera->world.rotate[0].direction);
        scene->ComputeAverageLightPos(camera->world.translate, direction);
    }
    firstPerson->SetAppCulled(!DrawWorld_b1stPersonEnable);
}
}
}   // namespace f4m_14284ddd0

// @f4 0x14284ded0
// DrawWorld::UpdateWater   drawworld.cpp:590
namespace f4m_14284dee0 {
extern bool DrawWorld_bWaterEnable;
extern void* BSShaderManager_St[];
extern void* DrawWorld_pDrawWorldGeomListCullProc0;
extern void (*DrawWorld_UpdateWaterFunc)(void* argument);

// When enabled at 0x1438c938b, runs the callback at 0x146723280 with the manager's +0x225 flag set.
void DrawWorld_UpdateWater()
{
    if (DrawWorld_bWaterEnable) {
        char* manager = static_cast<char*>(BSShaderManager_St[0]);
        char saved = manager[0x225];
        manager[0x225] = 1;
        DrawWorld_UpdateWaterFunc(DrawWorld_pDrawWorldGeomListCullProc0);
        manager[0x225] = saved;
    }
}
}   // namespace f4m_14284dee0

// @f4 0x14284eef0
// <lambda_231906def1e4d9367dfb37bb6681ff56>::operator()   drawworld.cpp:806
namespace f4m_14284ef00 {
extern "C" {
    void BSCullingGroup_Add(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9);
}

int32_t lambda_231906de_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_r8_adj = (void*)((uint8_t*)param_rdx + 0xb0);
    uint32_t param_r9_zero = 0;

    BSCullingGroup_Add(param_rcx_deref, param_rdx, param_r8_adj, param_r9_zero);

    return 1;
}
}   // namespace f4m_14284ef00

// @f4 0x14284ef30
// <lambda_e531183cf5a275a93cf716eba281f0df>::operator()   drawworld.cpp:898
namespace f4m_14284ef40 {
extern "C" {
    void BSCullingGroup_Add(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9);
}

int32_t lambda_e531183c_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_r8_adj = (void*)((uint8_t*)param_rdx + 0xb0);
    uint32_t param_r9_zero = 0;

    BSCullingGroup_Add(param_rcx_deref, param_rdx, param_r8_adj, param_r9_zero);

    return 1;
}
}   // namespace f4m_14284ef40

// @f4 0x14284ef60
// DrawWorld::Add1stPersonGeomToCuller   drawworld.cpp:1150
namespace f4m_14284ef70 {
class NiNode;
class BSGeometry;
class NiCamera;
class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
};
class NiAVObject : public NiObject {
public:
  char sceneTransforms[0xb0 - 0x10];
  NiBound m_kWorldBound;
  char previousTransformAndCollision[0x108 - 0xc0];
  uint64_t m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel,
      ucPreviousMeshLODLevel;
};
class BSGeometry : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *Get() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T &GetAt(unsigned i) const { return m_pBase[i]; }
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};
class BSCullingGroup {
public:
  void StartAdding(const NiCamera *);
  void Add(NiAVObject *, const NiBound &, unsigned);
  char cullingState[0x160];
  NiCamera *pCamera;
  bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct Iterator {
    T *entry;
    Iterator(T *first) : entry(first) {}
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      ++entry;
      return *this;
    }
    T &operator*() const { return *entry; }
  };
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = 0;
    return first;
  }
  Iterator end() const {
    T *last = 0;
    if (size)
      last = static_cast<T *>(data) + size;
    return last;
  }
  void clear() {
    T *items = static_cast<T *>(data);
    unsigned count = size;
    if (items) {
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      size = 0;
    }
  }
};
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
struct DrawWorldGeometryFunctor {

  BSVisitControl operator()(NiAVObject *object) const {
    object->m_uFlags |= 0x800;
    object->m_kWorldBound.m_fRadius = 1.f;
    return Continue;
  }
};
template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject *object,
                                            const Visitor &visitor) {
  BSVisitControl result = Continue;
  if (object) {
    if (BSGeometry *geometry = object->IsGeometry())
      result = visitor(geometry);
    else if (NiNode *node = object->IsNode()) {
      unsigned count = node->m_kChildren.m_usSize;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = TraverseScenegraphGeometries(node->m_kChildren.GetAt(i).Get(),
                                              visitor);
    }
  }
  return result;
}
} // namespace BSVisit
extern NiAVObject *DrawWorld_p1stPerson;
extern NiCamera *DrawWorld_sp1stPersonCamera;
extern BSCullingGroup DrawWorld_k1stPersonCullingGroup;
extern BSTArray<NiPointer<NiAVObject>> DrawWorld_Additional1stPersonGeom;
extern void (*DrawWorld_Additional1stPersonFunc)(BSTArray<NiPointer<NiAVObject>> &);
namespace DrawWorld {
void Add1stPersonGeomToCuller();
}
// src: PC_PDB_2019 0x14284ef70
void DrawWorld::Add1stPersonGeomToCuller() {
  NiNode *root = DrawWorld_p1stPerson->IsNode();
  if (root) {
    DrawWorld_k1stPersonCullingGroup.StartAdding(DrawWorld_sp1stPersonCamera);
    DrawWorld_k1stPersonCullingGroup.bCallFadeNodeOnVisible = true;
    unsigned count = root->m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
      NiAVObject *child = root->m_kChildren.GetAt(i).Get();
      if (child)
        DrawWorld_k1stPersonCullingGroup.Add(child, child->m_kWorldBound, 0);
    }
    DrawWorld_Additional1stPersonGeom.clear();
    if (DrawWorld_Additional1stPersonFunc)
      DrawWorld_Additional1stPersonFunc(DrawWorld_Additional1stPersonGeom);
    for (const auto &item : DrawWorld_Additional1stPersonGeom) {
      NiAVObject *object = item.Get();
      object->m_uFlags |= 0x800;
      NiAVObject *subtree = item.Get();
      object->m_kWorldBound.m_fRadius = 1.0f;
      BSVisit::DrawWorldGeometryFunctor visitor = {};
      BSVisit::TraverseScenegraphGeometries(subtree, visitor);
      DrawWorld_k1stPersonCullingGroup.Add(item.Get(), item.Get()->m_kWorldBound, 0);
    }
  }
}
}   // namespace f4m_14284ef70

// @f4 0x14284f1c0
// DrawWorld::DoUmbraQuery   drawworld.cpp:1182
namespace f4m_14284f1d0 {
class NiCamera
{
public:
    unsigned char cameraState[0x174];
    float farPlane;
};

class NiDirectionalLight
{
public:
    unsigned char lightState[0x170];
    NiPoint3 worldDirection;
};

class BSShadowDirectionalLight
{
public:
    unsigned char shadowLightState[0xb8];
    NiDirectionalLight* light;
};

class ShadowSceneNode
{
public:
    unsigned char sceneState[0x208];
    BSShadowDirectionalLight* sunLight;
};

template <class T, class Allocator> class BSTArray;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int BlockSize> class BSTObjectArena;

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> VisibilityIDs;

namespace BSPreCulledObjects
{
    struct ObjectRecord;
    typedef BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibilityObjects;

    bool QEnabled();
    VisibilityIDs& QPreCulledShadowIDs();
    VisibilityObjects* QPreCulledObjects();
    VisibilityIDs& QPreCulledRainIDs();
    VisibilityObjects* QPreCulledShadowObjects();
}

BSPreCulledObjects::VisibilityObjects* BSPreCulledObjects_QPreCulledRainObjects();
VisibilityIDs& BSPreCulledObjects_QPreCulledRainIDs();

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        bool DoQuery(NiCamera* camera, VisibilityIDs& ids, BSPreCulledObjects::VisibilityObjects* objects,
                     bool queryShadows, const NiPoint3& shadowPosition, float farPlane,
                     VisibilityIDs& rainIDs, BSPreCulledObjects::VisibilityObjects* shadowObjects,
                     bool queryRain, const NiPoint3& rainPosition, float rainDistance,
                     VisibilityIDs& thirdQueryIDs, BSPreCulledObjects::VisibilityObjects* thirdQueryObjects);
    };
}

extern NiCamera* DrawWorld_pVisCamera;
extern float BSShadowLight_fDirShadowDistance;
extern ShadowSceneNode* DrawWorld_pShadowSceneNode;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern bool DrawWorld_bShadows;
extern bool DrawWorld_bRainOcclusion;
extern NiPoint3 DrawWorld_kRainDirection;
extern float DrawWorld_fRainDistance;

namespace DrawWorld
{
    // src: PC_PDB_2019 0x14284f1d0
    void DoUmbraQuery()
    {
        if (!BSPreCulledObjects::QEnabled())
            return;

        float cameraDistance = DrawWorld_pVisCamera->farPlane;
        const float visibilityDistance = BSShadowLight_fDirShadowDistance;
        if (cameraDistance >= visibilityDistance)
            cameraDistance = visibilityDistance;
        float farPlane = 10000.0f;
        if (!(cameraDistance > farPlane))
            farPlane = cameraDistance;
        NiDirectionalLight* sun = DrawWorld_pShadowSceneNode->sunLight->light;
        BSPrecomputedVisibility::MultiCellVisibilityData* visibility = DAT_1458d0aa8;
        visibility->DoQuery(DrawWorld_pVisCamera, BSPreCulledObjects::QPreCulledShadowIDs(),
                            BSPreCulledObjects::QPreCulledObjects(), DrawWorld_bShadows,
                            sun->worldDirection, farPlane, BSPreCulledObjects::QPreCulledRainIDs(),
                            BSPreCulledObjects::QPreCulledShadowObjects(), DrawWorld_bRainOcclusion,
                            DrawWorld_kRainDirection, DrawWorld_fRainDistance, BSPreCulledObjects_QPreCulledRainIDs(), BSPreCulledObjects_QPreCulledRainObjects());
    }
}
}   // namespace f4m_14284f1d0

// @f4 0x14284fc40
// <lambda_3fba93386795f4158f72158e1554a1eb>::operator()   drawworld.cpp:1256
namespace f4m_14284fc50 {
struct ListNode
{
    uint8_t pad00[0xb0];
    uint8_t links;
    uint8_t padB1[0x108 - 0xb1];
    uint64_t flags;

    bool IsRemoved() const { return (flags & 1) != 0; }
    bool IsPrimary() const { return !((flags >> 40) & 1); }
};

struct NodeList;
extern NodeList DrawWorld_kCullingGroup;
extern NodeList DrawWorld_kNonShadowCullingGroup;

void BSCullingGroup_Add(NodeList* list, ListNode* node, void* links, int position);

struct NodeVisitor
{
    const bool* skipSecondary;

    int lambda_3fba9338_op_call(ListNode* node);
};

// Queue a live node on the primary list when flag bit 40 is clear, otherwise on the secondary list
// unless the visitor skips those.
int NodeVisitor::lambda_3fba9338_op_call(ListNode* node)
{
    if (node && !node->IsRemoved())
    {
        if (node->IsPrimary())
            BSCullingGroup_Add(&DrawWorld_kCullingGroup, node, &node->links, 0);
        else if (!*skipSecondary)
            BSCullingGroup_Add(&DrawWorld_kNonShadowCullingGroup, node, &node->links, 0);
    }
    return 1;
}
}   // namespace f4m_14284fc50

// @f4 0x14284fca0
// DrawWorld::Move1stPersonToOrigin   drawworld.cpp:1425
namespace f4m_14284fcb0 {
struct Point3 {
  float x, y, z;
};
struct Transform {
  __m128 rotation[3];
  Point3 position;
  float scale;
};
struct ViewFrustum {
  float left, right, top, bottom, nearPlane, farPlane;
  bool orthographic;
};
struct Viewport {
  float left, right, top, bottom;
};
struct Camera {
  void *vtable;
  unsigned refCount;
  const char *name;
  void *controllers;
  void *extraData;
  void *parent;
  Transform local, world;
  Point3 boundCenter;
  float boundRadius;
  Transform previous;
  void *collision;
  unsigned long long flags, userData;
  float fade;
  unsigned char lodState[4];
  float worldToCamera[4][4];
  ViewFrustum frustum;
  float minNear, maxRatio;
  Viewport port;
};
struct SceneObject;
struct VisitState {};
extern Camera *DrawWorld_pCamera;
extern Camera *DrawWorld_sp1stPersonCamera;
extern SceneObject *DrawWorld_p1stPerson;
struct ObjectList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  SceneObject **items() const {
    return static_cast<SceneObject **>(storage.data);
  }
  struct Iterator {
    SceneObject **entry;
    Iterator(SceneObject **first) : entry(first) {}
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      ++entry;
      return *this;
    }
    SceneObject *operator*() const { return *entry; }
  };
  Iterator begin() const {
    SceneObject **first = items();
    if (!this->count.size)
      first = 0;
    return first;
  }
  Iterator end() const {
    return this->count.size ? items() + this->count.size : 0;
  }
};
extern ObjectList DrawWorld_Additional1stPersonGeom;
struct RenderState {
  Point3 &viewPosition() {
    return *reinterpret_cast<Point3 *>(reinterpret_cast<char *>(this) + 0x30c);
  }
};
extern RenderState *BSShaderManager_St;
struct CameraState {
  Point3 &viewPosition() {
    return *reinterpret_cast<Point3 *>(reinterpret_cast<char *>(this) + 0x570);
  }
};
extern CameraState *DrawWorld_spDraw1stPersonAccum;
extern Point3 DrawWorld_k1stPersonCameraLocation;
extern float DAT_14384e960, DrawWorld_fAdjustedWorldFOV, DrawWorld_fAdjusted1stPersonFOV, DrawWorld_fNearDistance,
    DrawWorld_fFarDistance;
extern bool DrawWorld_bUpdateFOV;
extern void BSShaderUtil_SetCameraFOV(Camera *, float, float, float);
extern void BSShaderManager_SetFOV(float);
extern int BSVisit_TraverseScenegraphGeometries(SceneObject *, const VisitState &);
extern int BSVisit_TraverseScenegraphGeometries_2(SceneObject *, const VisitState &);
extern void NiCamera_SetViewFrustum(Camera *, const ViewFrustum &);

void DrawWorld_Move1stPersonToOrigin() {
  Camera *camera = DrawWorld_pCamera;
  float fov = DrawWorld_fAdjusted1stPersonFOV;
  if (DrawWorld_bUpdateFOV) {
    BSShaderUtil_SetCameraFOV(camera, fov, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
    BSShaderManager_SetFOV(fov);
  }
  BSVisit_TraverseScenegraphGeometries(DrawWorld_p1stPerson, VisitState());
  ViewFrustum frustum = camera->frustum;
  frustum.nearPlane = DAT_14384e960;
  DrawWorld_sp1stPersonCamera->maxRatio = frustum.farPlane / frustum.nearPlane;
  NiCamera_SetViewFrustum(DrawWorld_sp1stPersonCamera, frustum);
  DrawWorld_sp1stPersonCamera->port = camera->port;
  Transform world = camera->world;
  Point3 &position = DrawWorld_sp1stPersonCamera->world.position;
  position.x = DrawWorld_k1stPersonCameraLocation.x;
  position.y = DrawWorld_k1stPersonCameraLocation.y;
  position.z = DrawWorld_k1stPersonCameraLocation.z;
  Camera *target = DrawWorld_sp1stPersonCamera;
  for (unsigned row = 0; row < 3; ++row) {
    const __m128 &source = world.rotation[row];
    __m128 &dest = target->world.rotation[row];
    dest.m128_f32[0] = source.m128_f32[0];
    dest.m128_f32[1] = source.m128_f32[1];
    dest.m128_f32[2] = source.m128_f32[2];
    dest.m128_f32[3] = source.m128_f32[3];
  }
  fov = DrawWorld_fAdjustedWorldFOV;
  if (DrawWorld_bUpdateFOV) {
    BSShaderUtil_SetCameraFOV(DrawWorld_pCamera, fov, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
    BSShaderManager_SetFOV(fov);
  }
  {
    const Point3 &eye = DrawWorld_sp1stPersonCamera->world.position;
    Point3 &output = BSShaderManager_St->viewPosition();
    memcpy(&output, &eye, sizeof(output));
  }
  {
    const Point3 &eye = DrawWorld_sp1stPersonCamera->world.position;
    Point3 &output = DrawWorld_spDraw1stPersonAccum->viewPosition();
    memcpy(&output, &eye, sizeof(output));
  }
  for (auto obj : DrawWorld_Additional1stPersonGeom)
    BSVisit_TraverseScenegraphGeometries_2(obj, VisitState());
}
}   // namespace f4m_14284fcb0

// @f4 0x142850300
// DrawWorld::DoSunShadowLightAccumulate   drawworld.cpp:1491
namespace f4m_142850310 {
extern bool DrawWorld_bShadows;
bool CullingJob_QBatchEnabled();

// True only when the base check passes and the global switch is on.
bool DrawWorld_DoSunShadowLightAccumulate()
{
    return CullingJob_QBatchEnabled() && DrawWorld_bShadows;
}
}   // namespace f4m_142850310

// @f4 0x142850330
// DrawWorld::AccumulateSunShadowLightImpl   drawworld.cpp:1504
namespace f4m_142850340 {
extern bool DrawWorld_bShadows;
extern void* BSShaderManager_St[];
extern char DrawWorld_kCullingGroup[];
bool CullingJob_QBatchEnabled();
void BSShadowDirectionalLight_AccumulateFromLists(void* target, void* data);

// When CullingJob_QBatchEnabled holds and the flag at 0x1438c938c is set, runs BSShadowDirectionalLight_AccumulateFromLists on the manager's +0x208 member.
void DrawWorld_AccumulateSunShadowLightImpl()
{
    if (CullingJob_QBatchEnabled() && DrawWorld_bShadows) {
        BSShadowDirectionalLight_AccumulateFromLists(*reinterpret_cast<void**>(static_cast<char*>(BSShaderManager_St[0]) + 0x208), DrawWorld_kCullingGroup);
    }
}
}   // namespace f4m_142850340

// @f4 0x142850370
// DrawWorld::AccumulateSunShadowLight   drawworld.cpp:1523
namespace f4m_142850380 {
uint64_t CullingJob_QBatchEnabled();
uint64_t BSShadowDirectionalLight_AccumulateFromLists(uint64_t, uint64_t);
class DispatchInterface142850380_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint8_t DrawWorld_bShadows;
extern uint64_t BSShaderManager_St;
extern unsigned char DrawWorld_kCullingGroup[];
extern uint64_t DrawWorld_pVisCamera;

void DrawWorld_AccumulateSunShadowLight()
{
    const uint64_t callResult1 = CullingJob_QBatchEnabled();
    if (static_cast<uint8_t>(callResult1) == 0) {
        const uint64_t callResult2 = CullingJob_QBatchEnabled();
        if (static_cast<uint8_t>(callResult2) == 0) {
            return;
        }
        const uint8_t value3 = DrawWorld_bShadows;
        if (value3 == 0) {
            return;
        }
        const uint64_t value4 = BSShaderManager_St;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x208);
        BSShadowDirectionalLight_AccumulateFromLists(value5, reinterpret_cast<uintptr_t>(DrawWorld_kCullingGroup));
        return;
    }
    const uint8_t value2 = DrawWorld_bShadows;
    if (value2 == 0) {
        const uint64_t callResult2 = CullingJob_QBatchEnabled();
        if (static_cast<uint8_t>(callResult2) == 0) {
            return;
        }
        const uint8_t value4 = DrawWorld_bShadows;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = BSShaderManager_St;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x208);
        BSShadowDirectionalLight_AccumulateFromLists(value6, reinterpret_cast<uintptr_t>(DrawWorld_kCullingGroup));
        return;
    }
    const uint64_t value3 = BSShaderManager_St;
    const uint64_t value4 = DrawWorld_pVisCamera;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x208);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface142850380_2e*>(value5)->Invoke(value4);
    const uint64_t callResult3 = CullingJob_QBatchEnabled();
    if (static_cast<uint8_t>(callResult3) == 0) {
        return;
    }
    const uint8_t value9 = DrawWorld_bShadows;
    if (value9 == 0) {
        return;
    }
    const uint64_t value10 = BSShaderManager_St;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + 0x208);
    BSShadowDirectionalLight_AccumulateFromLists(value11, reinterpret_cast<uintptr_t>(DrawWorld_kCullingGroup));
    return;
}
}   // namespace f4m_142850380

// @f4 0x1428503e0
// DrawWorld::MainRenderSetup   drawworld.cpp:1535
namespace f4m_1428503f0 {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiFrustum;

// src: PC_PDB_2019 (class name)
struct NiRect {
    NiRect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}

    float left;
    float right;
    float top;
    float bottom;
};

// src: PC_PDB_2019 (class name)
class NiCamera {
public:
    void SetViewFrustum(const NiFrustum& frustum);

    uint8_t unk000[0x70];
    NiPoint3 kWorldRow0;          // m_kWorld.m_Rotate, first row
    uint8_t unk07C[0xa0 - 0x7c];
    NiPoint3 kWorldTranslate;     // m_kWorld.m_Translate
    uint8_t unk0AC[0x160 - 0xac];
    uint8_t kViewFrustum[0x184 - 0x160];
    NiRect kPort;
};

namespace BSGraphics {
    enum SetRenderTargetMode {
    };

    // src: PC_PDB_2019 (class name)
    class RenderTargetManager {
    public:
        void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
        void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
        void SetCurrentViewportDefault();
    };

    // src: PC_PDB_2019 (class name)
    class State {
    public:
        void CacheCameraData(const NiCamera* camera, bool current);
        void UpdateAllPreviousFrameCameraData();
        void SetCameraData(const NiCamera* camera, bool current, float a, float b);
    };

    // src: PC_PDB_2019 (class name)
    class Renderer {
    public:
        void Flush();
    };
}

class NiAccumulator;

// src: PC_PDB_2019 (class name)
class BSGeometryListCullingProcess {
public:
    void RegisterCollectedGeometry(NiAccumulator* accumulator) const;
};

// src: PC_PDB_2019 (class name)
class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int stage);
};

namespace DrawWorld {
    void Move1stPersonToOrigin();
    void AccumulateSunShadowLight();
    void MainRenderSetup();
}

// The accumulator's layout: only the fields this unit writes.  Reasoned layout.
class BSShaderAccumulator {
public:
    uint8_t unk000[0x10];
    void* pRenderPass;
    uint8_t unk018[0x560 - 0x18];
    int iRenderMode;
};

struct DrawWorldSettings {
    uint8_t unk000[0x227];
    bool bFlag227;
};

extern char BSGraphics_gRenderTargetManager[];     // BSGraphics::RenderTargetManager singleton storage
extern char BSGraphics_gState[];     // BSGraphics::State singleton storage
extern char BSGraphics_gRenderer[];     // BSGraphics::Renderer singleton storage
extern bool DAT_146721bc6;
extern bool DrawWorld_b1stPersonEnable;
extern unsigned int DrawWorld_ui1stPersonThreadStage;
extern bool DAT_146541f91;
extern NiCamera* DrawWorld_sp1stPersonCamera;
extern const float DAT_142c48d60;
extern DrawWorldSettings* DrawWorld_pShadowSceneNode;
extern BSShaderAccumulator* DrawWorld_spDrawWorldAccum;
extern BSShaderAccumulator* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_pVisCamera;
extern BSGeometryListCullingProcess* DrawWorld_pDrawWorldGeomListCullProc0;
extern BSGeometryListCullingProcess* DrawWorld_pDrawWorldGeomListCullProc1;
extern bool DrawWorld_b1stPersonInWorld;
extern NiCamera* DrawWorld_pCamera;
extern float DrawWorld_kCurrentWorldLoc;
extern float DAT_146723304;
extern float DAT_146723308;
extern float DrawWorld_kCurrentWorldDir;
extern float DAT_146723314;
extern float DAT_146723318;
extern float DrawWorld_kPreviousWorldLoc;
extern float DAT_146723324;
extern float DAT_146723328;
extern float DrawWorld_kPreviousWorldDir;
extern float DAT_146723334;
extern float DAT_146723338;
extern float DrawWorld_fFullNear;
extern float DrawWorld_fFullFar;
extern NiCamera* BSShaderManager_spCamera;

// src: PC_PDB_2019 0x1428503f0
void DrawWorld::MainRenderSetup()
{
    BSGraphics::RenderTargetManager* targets = reinterpret_cast<BSGraphics::RenderTargetManager*>(BSGraphics_gRenderTargetManager);
    targets->SetCurrentRenderTarget(0, 0x1a, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(1, 0x1b, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(2, 0x1d, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(3, 0x1e, static_cast<BSGraphics::SetRenderTargetMode>(0));
    if (DAT_146721bc6) {
        targets->SetCurrentRenderTarget(4, 0x1f, static_cast<BSGraphics::SetRenderTargetMode>(3));
    }
    targets->SetCurrentRenderTarget(5, 0x20, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentDepthStencilTarget(1, static_cast<BSGraphics::SetRenderTargetMode>(0), 0, true);
    targets->SetCurrentViewportDefault();
    if (DrawWorld_b1stPersonEnable) {
        Move1stPersonToOrigin();
    } else {
        BSThreadStagesManager::SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    }
    if (DAT_146541f91) {
        DrawWorld_sp1stPersonCamera->kPort = NiRect(0.0f, DAT_142c48d60, DAT_142c48d60, 0.0f);
    }
    if (DrawWorld_pShadowSceneNode->bFlag227) {
        DrawWorld_spDrawWorldAccum->iRenderMode = 13;
        DrawWorld_spDraw1stPersonAccum->iRenderMode = 13;
    }
    DrawWorld_spDrawWorldAccum->pRenderPass = DrawWorld_pVisCamera;
    DrawWorld_pDrawWorldGeomListCullProc0->RegisterCollectedGeometry(reinterpret_cast<NiAccumulator*>(DrawWorld_spDrawWorldAccum));
    DrawWorld_pDrawWorldGeomListCullProc1->RegisterCollectedGeometry(reinterpret_cast<NiAccumulator*>(DrawWorld_spDrawWorldAccum));
    AccumulateSunShadowLight();
    if (DrawWorld_b1stPersonInWorld) {
        DrawWorld_sp1stPersonCamera->SetViewFrustum(*reinterpret_cast<const NiFrustum*>(DrawWorld_pCamera->kViewFrustum));
    }
    BSGraphics::State* state = reinterpret_cast<BSGraphics::State*>(BSGraphics_gState);
    state->CacheCameraData(DrawWorld_sp1stPersonCamera, true);
    state->CacheCameraData(DrawWorld_pCamera, true);
    state->CacheCameraData(DrawWorld_pCamera, false);
    state->UpdateAllPreviousFrameCameraData();
    NiCamera* camera = DrawWorld_pCamera;
    DrawWorld_kPreviousWorldDir = DrawWorld_kCurrentWorldDir;
    DAT_146723334 = DAT_146723314;
    DAT_146723338 = DAT_146723318;
    DrawWorld_kPreviousWorldLoc = DrawWorld_kCurrentWorldLoc;
    DAT_146723324 = DAT_146723304;
    DAT_146723328 = DAT_146723308;
    NiPoint3 row = camera->kWorldRow0;
    DrawWorld_kCurrentWorldDir = row.x;
    DAT_146723314 = row.y;
    DAT_146723318 = row.z;
    DrawWorld_kCurrentWorldLoc = camera->kWorldTranslate.x;
    DAT_146723304 = camera->kWorldTranslate.y;
    DAT_146723308 = camera->kWorldTranslate.z;
    state->SetCameraData(camera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    reinterpret_cast<BSGraphics::Renderer*>(BSGraphics_gRenderer)->Flush();
}
}   // namespace f4m_1428503f0

// @f4 0x1428506f0
// DrawWorld::OpaqueWireframe   drawworld.cpp:1624
namespace f4m_142850700 {
// Renderer shadow state: the per-thread copy the draw code keeps of what is bound.
struct ShadowState
{
    uint32_t stateFlags;          // 000
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t textureFlags;        // 014
    uint8_t unk018[0xA8];
    uint32_t depthMode;           // 0C0
    uint8_t unk0C4[0x31C];
    void* textures[16];           // 3E0
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;            // 1B70
};

struct RenderSettings
{
    uint8_t unk000[0x227];
    uint8_t enabled;              // 227
};

struct RenderTarget
{
    uint8_t unk000[0x560];
    uint32_t format;              // 560
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern RenderSettings* DrawWorld_pShadowSceneNode;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern RenderTarget* DrawWorld_spDrawWorldAccum;
extern RenderTarget* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_sp1stPersonCamera;
extern void* DrawWorld_pCamera;
extern void* DrawWorld_pDrawWorldGeomListCullProc0;
extern void* DrawWorld_pDrawWorldGeomListCullProc1;
extern void* BSShaderManager_spCamera;
extern uint8_t DAT_146721bc6;
extern const float DrawWorld_f1stPersonFar;
extern const float DrawWorld_fFullFar;
extern uint8_t BSGraphics_gState;
extern uint8_t BSGraphics_gRenderTargetManager;
extern uint8_t DrawWorld_k1stPersonCullingGroup;

void BSShaderAccumulator_RenderOpaqueDecals(RenderTarget* target);
void BSShaderAccumulator_RenderBlendedDecals(RenderTarget* target);
void BSShaderAccumulator_ClearGroupPasses(RenderTarget* target, int index, int value);
void BSShaderAccumulator_RenderBatches(RenderTarget* target, int index, bool value, int mask);
void BSShaderAccumulator_ClearActivePasses(RenderTarget* target, bool value);
void BSShaderAccumulator_RenderGeometryGroup(RenderTarget* target, int index, int value);
void BSGraphics_State_SetCameraData(void* owner, void* camera, bool apply, float a, float b);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* owner, int slot, int mode, int extra);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* owner, int slot, int mode, int extra, bool flag);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* owner);
void BSGeometryListCullingProcess_RegisterCollectedGeometry(void* target, RenderTarget* source);
void BSCullingGroup_AccumulatePasses(void* owner, RenderTarget* target);

static inline ShadowState* GetState()
{
    RenderContext* rc = BSGraphics_pCurContext;
    return rc ? &rc->state : &BSGraphics_pDefaultContext->state;
}

static inline void SetDepthMode(uint32_t mode)
{
    ShadowState* s = GetState();
    if (s->depthMode != mode)
    {
        s->stateFlags |= 8;
        s->depthMode = mode;
    }
}

static inline void SetTexture(uint32_t slot, void* texture)
{
    ShadowState* s = GetState();
    if (s->textures[slot] != texture)
    {
        s->textures[slot] = texture;
        s->textureFlags |= 1 << slot;
    }
}

void DrawWorld_OpaqueWireframe()
{
    if (!DrawWorld_pShadowSceneNode->enabled)
        return;

    BSShaderAccumulator_RenderOpaqueDecals(DrawWorld_spDrawWorldAccum);
    SetDepthMode(6);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 4, false, -1);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 9, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 1, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 8, 0);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 7, true, -1);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0xE, 0);
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDrawWorldAccum, true);
    for (uint32_t i = 0; i < 16; ++i)
        SetTexture(i, 0);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    BSShaderManager_spCamera = DrawWorld_sp1stPersonCamera;

    BSShaderAccumulator_RenderOpaqueDecals(DrawWorld_spDraw1stPersonAccum);
    SetDepthMode(6);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 4, false, -1);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDraw1stPersonAccum, 9, 0);
    BSShaderAccumulator_RenderBlendedDecals(DrawWorld_spDraw1stPersonAccum);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 8, 0);
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDraw1stPersonAccum, true);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 6, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 5, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 6, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 5, 0);
    for (uint32_t i = 0; i < 16; ++i)
        SetTexture(i, 0);

    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0x1A, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 0x1B, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, 0x1D, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, 0x1E, 0);
    if (DAT_146721bc6)
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, 0x1F, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, 0x20, 0);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSShaderManager_spCamera = DrawWorld_pCamera;

    DrawWorld_spDrawWorldAccum->format = 0x18;
    BSGeometryListCullingProcess_RegisterCollectedGeometry(DrawWorld_pDrawWorldGeomListCullProc0, DrawWorld_spDrawWorldAccum);
    BSGeometryListCullingProcess_RegisterCollectedGeometry(DrawWorld_pDrawWorldGeomListCullProc1, DrawWorld_spDrawWorldAccum);
    DrawWorld_spDraw1stPersonAccum->format = 0x18;
    BSCullingGroup_AccumulatePasses(&DrawWorld_k1stPersonCullingGroup, DrawWorld_spDraw1stPersonAccum);
}
}   // namespace f4m_142850700

// @f4 0x142850c30
// DrawWorld::DeferredPrePassLODAndBlendedDecals   drawworld.cpp:1716
namespace f4m_142850c40 {
uint64_t BSShaderAccumulator_RenderOpaqueDecals(uint64_t);
uint64_t BSShaderAccumulator_RenderGeometryGroup(uint64_t, uint32_t, uint32_t);
uint64_t BSDistantObjectInstanceRenderer_QInstance();
uint64_t BSDistantObjectInstanceRenderer_Render(uint64_t);
uint64_t BSShaderAccumulator_RenderBlendedDecals(uint64_t);

extern uint64_t DrawWorld_pCamera;
extern uint64_t DrawWorld_spDrawWorldAccum;
extern uint64_t BSShaderManager_spCamera;

uint64_t DrawWorld_DeferredPrePassLODAndBlendedDecals()
{
    const uint64_t value1 = DrawWorld_pCamera;
    const uint64_t value2 = DrawWorld_spDrawWorldAccum;
    BSShaderManager_spCamera = value1;
    BSShaderAccumulator_RenderOpaqueDecals(value2);
    const uint64_t value5 = DrawWorld_spDrawWorldAccum;
    BSShaderAccumulator_RenderGeometryGroup(value5, 0, 0);
    const uint64_t callResult3 = BSDistantObjectInstanceRenderer_QInstance();
    BSDistantObjectInstanceRenderer_Render(callResult3);
    const uint64_t value9 = DrawWorld_spDrawWorldAccum;
    BSShaderAccumulator_RenderGeometryGroup(value9, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0);
    const uint64_t value11 = DrawWorld_spDrawWorldAccum;
    return BSShaderAccumulator_RenderBlendedDecals(value11);
}
}   // namespace f4m_142850c40

// @f4 0x142850ca0
// DrawWorld::DeferredPrePass   drawworld.cpp:1743
namespace f4m_142850cb0 {
class NiCamera;

class BSBatchRenderer
{
public:
    static void EndPass();
};

class BSShaderAccumulator
{
public:
    void ResetSunOcclusion();
    void RenderOpaqueDecals();
    void RenderBatches(int renderFlags, bool renderAlpha, int groupMask);
    void RenderBlendedDecals();
    void RenderGeometryGroup(unsigned int group, bool renderAlpha);
};

class BSDistantObjectInstanceRenderer
{
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    void Render();
};

namespace BSGraphics
{
class State
{
public:
    void SetCameraData(const NiCamera* camera, bool useWorldOffset, float widthScale, float heightScale);
};

class Renderer
{
public:
    void DoZPrePass(NiCamera* firstPersonCamera, NiCamera* worldCamera, float firstPersonWidthScale,
        float firstPersonHeightScale, float worldWidthScale, float worldHeightScale);
};

enum RasterStateFillMode
{
    kSolid,
    kWireframe
};

enum ColorWriteMode
{
    kColorWritesOff,
    kColorWritesOn
};

struct RendererShadowState
{
    enum DirtyFlag
    {
        kRasterState = 1 << 3,
        kBlendState = 1 << 4
    };

    unsigned int dirtyFlags;
    char unknownStates[0xb4];
    RasterStateFillMode fillMode;
    int cullMode;
    int depthBiasMode;
    char unknownBlendStates[0xc];
    ColorWriteMode colorWriteMode;
    char unknownCameraStates[0x68c];
    DirectX::XMMATRIX cameraMatrix;
    char otherCameraMatrices[0x100];
    DirectX::XMMATRIX inverseCameraMatrixTranspose;
};

struct RendererContext
{
    char contextData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

inline RendererShadowState& GetShadowState()
{
    if (BSGraphics_pCurContext)
        return BSGraphics_pCurContext->shadowState;
    return BSGraphics_pDefaultContext->shadowState;
}

inline void SetFillMode(RasterStateFillMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.fillMode != mode) {
        state.dirtyFlags |= RendererShadowState::kRasterState;
        state.fillMode = mode;
    }
}

inline void SetColorWriteMode(ColorWriteMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.colorWriteMode != mode) {
        state.dirtyFlags |= RendererShadowState::kBlendState;
        state.colorWriteMode = mode;
    }
}

inline void SetDepthBiasMode(int mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.depthBiasMode != mode) {
        state.dirtyFlags |= RendererShadowState::kRasterState;
        state.depthBiasMode = mode;
    }
}
}

namespace DrawWorld
{
struct RenderOptions
{
    char options[0x226];
    bool wireframe;
};

extern const float DrawWorld_f1stPersonFar;
extern const float DrawWorld_fFullFar;
struct RenderProfileMarker;

extern const RenderOptions* DrawWorld_pShadowSceneNode;
extern NiCamera* DrawWorld_sp1stPersonCamera;
extern NiCamera* DrawWorld_pCamera;
extern NiCamera* BSShaderManager_spCamera;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSShaderAccumulator* DrawWorld_spDrawWorldAccum;
extern BSShaderAccumulator* DrawWorld_spDraw1stPersonAccum;
extern const RenderProfileMarker BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_ResummarizeHTileDepthStencilTarget(const RenderProfileMarker* marker, unsigned int channel);
void BSGraphics_RenderTargetManager_DecompressDepthStencilTarget(const RenderProfileMarker* marker, unsigned int channel);

// src: Shared symbol map.
void DeferredPrePass()
{
    using namespace BSGraphics;

    const int prepassFlags = 4;
    const int allGroups = -1;
    const unsigned int profileChannel = 1;

    if (DrawWorld_pShadowSceneNode->wireframe)
        SetFillMode(kWireframe);
    SetColorWriteMode(kColorWritesOn);

    BSGraphics_gState.SetCameraData(DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    {
        DirectX::XMVECTOR determinant;
        GetShadowState().inverseCameraMatrixTranspose =
            DirectX::XMMatrixTranspose(DirectX::XMMatrixInverse(&determinant, GetShadowState().cameraMatrix));
    }
    BSBatchRenderer::EndPass();

    SetColorWriteMode(kColorWritesOff);
    BSGraphics_gRenderer.DoZPrePass(
        DrawWorld_sp1stPersonCamera, DrawWorld_pCamera, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar, DrawWorld_fFullNear, DrawWorld_fFullFar);
    SetColorWriteMode(kColorWritesOn);

    BSGraphics_RenderTargetManager_ResummarizeHTileDepthStencilTarget(&BSGraphics_gRenderTargetManager, profileChannel);
    DrawWorld_spDrawWorldAccum->ResetSunOcclusion();

    BSGraphics_gState.SetCameraData(DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    {
        DirectX::XMVECTOR determinant;
        GetShadowState().inverseCameraMatrixTranspose =
            DirectX::XMMatrixTranspose(DirectX::XMMatrixInverse(&determinant, GetShadowState().cameraMatrix));
    }
    DrawWorld_spDraw1stPersonAccum->RenderOpaqueDecals();
    DrawWorld_spDraw1stPersonAccum->RenderBatches(prepassFlags, false, allGroups);
    DrawWorld_spDraw1stPersonAccum->RenderBlendedDecals();

    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    DrawWorld_spDrawWorldAccum->RenderBatches(prepassFlags, false, allGroups);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    DrawWorld_spDrawWorldAccum->RenderOpaqueDecals();
    DrawWorld_spDrawWorldAccum->RenderGeometryGroup(0, false);
    BSDistantObjectInstanceRenderer::QInstance().Render();
    DrawWorld_spDrawWorldAccum->RenderGeometryGroup(1, false);
    DrawWorld_spDrawWorldAccum->RenderBlendedDecals();
    BSGraphics_RenderTargetManager_DecompressDepthStencilTarget(&BSGraphics_gRenderTargetManager, profileChannel);

    SetFillMode(kSolid);
    SetColorWriteMode(kColorWritesOn);
    SetDepthBiasMode(0);
    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
}
}
}   // namespace f4m_142850cb0

// @f4 0x142851170
// DrawWorld::ClearMotionBlur   drawworld.cpp:1839
namespace f4m_142851180 {
// mov byte ptr [rip -> DrawWorld_bClearMotionBlurTexture], 1. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bClearMotionBlurTexture; }
void DrawWorld_ClearMotionBlur(void* self, void* a2, void* a3, void* a4)
{
    DrawWorld_bClearMotionBlurTexture = 1;
}
}   // namespace f4m_142851180

// @f4 0x142851180
// DrawWorld::UpdateMotionBlur   drawworld.cpp:1846
namespace f4m_142851190 {
extern uint8_t DrawWorld_bClearMotionBlurTexture;
extern uint8_t BSGraphics_gRenderTargetManager;
extern uint8_t BSGraphics_gRenderer;
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void*,int,int,int);
void BSGraphics_Renderer_Flush(void* target);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* target);
void BSGraphics_Renderer_SetClearColor(void* target, float xmm1, float xmm2, float xmm3, float stack);
void BSGraphics_Renderer_ClearColor(void* target);

void DrawWorld_UpdateMotionBlur()
{
    if (DrawWorld_bClearMotionBlurTexture == 0)
        return;

    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0x20, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
    BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_Renderer_ClearColor(&BSGraphics_gRenderer);
    DrawWorld_bClearMotionBlurTexture = 0;
}
}   // namespace f4m_142851190

// @f4 0x142851210
// DrawWorld::NvidiaHBAO   drawworld.cpp:1864
namespace f4m_142851220 {
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(void* apMgr, int32_t aiIndex);
extern uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(void* apMgr, int32_t aiIndex);

struct Matrix4 {
    __m128 r0, r1, r2, r3;
};

struct RenderSubContext {
    uint8_t pad00[0x760];
    Matrix4 kProj; // 0x760
};

struct RenderContext {
    uint8_t pad00[0x1B70];
    RenderSubContext kSub; // 0x1B70
};

extern __declspec(thread) void* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

struct RenderTargetEntry {
    uint8_t pad00[0x10];
    void* pRTV;         // 0x10
    void* pSRV;         // 0x18
    uint8_t pad20[0x10];
};

struct RendererData {
    uint8_t pad00[0xA68];
    RenderTargetEntry kRenderTargets[100]; // 0xA68
    uint8_t pad1D28[0x1DE0 - (0xA68 + 100 * 0x30)];
    struct {
        void* pSRV;
        uint8_t pad08[0x90];
    } kDepthTargets[16]; // 0x1DE0
};

extern RendererData BSGraphics_gRenderer;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern uint8_t NVHBAO_Params[];

struct GFSDK_SSAO_Matrix {
    GFSDK_SSAO_Matrix() {
        memset(Data, 0, sizeof(Data));
    }
    float Data[16];
};

struct GFSDK_SSAO_InputViewport {
    GFSDK_SSAO_InputViewport()
        : Enable(0), TopLeftX(0), TopLeftY(0), Width(0), Height(0), MinDepth(0.0f), MaxDepth(1.0f) {}
    uint32_t Enable;
    uint32_t TopLeftX;
    uint32_t TopLeftY;
    uint32_t Width;
    uint32_t Height;
    float MinDepth;
    float MaxDepth;
};

struct GFSDK_SSAO_InputDepthData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11()
        : DepthTextureType(0)
        , ProjectionMatrixLayout(0)
        , MetersToViewSpaceUnits(1.0f)
        , pFullResDepthTextureSRV(0)
    {}
    uint32_t DepthTextureType;            // 0x00
    GFSDK_SSAO_Matrix ProjectionMatrix;   // 0x04
    uint32_t ProjectionMatrixLayout;      // 0x44
    float MetersToViewSpaceUnits;         // 0x48
    GFSDK_SSAO_InputViewport Viewport;    // 0x4C
    void* pFullResDepthTextureSRV;        // 0x68
};

struct GFSDK_SSAO_InputNormalData_D3D11 {
    GFSDK_SSAO_InputNormalData_D3D11()
        : Enable(0)
        , WorldToViewMatrixLayout(0)
        , DecodeScale(1.0f)
        , DecodeBias(0.0f)
        , pFullResNormalTextureSRV(0)
    {}
    uint32_t Enable;                      // 0x00
    GFSDK_SSAO_Matrix WorldToViewMatrix;  // 0x04
    uint32_t WorldToViewMatrixLayout;     // 0x44
    float DecodeScale;                    // 0x48
    float DecodeBias;                     // 0x4C
    void* pFullResNormalTextureSRV;       // 0x50
};

struct GFSDK_SSAO_InputData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11 DepthData;   // 0x00
    GFSDK_SSAO_InputNormalData_D3D11 NormalData; // 0x70
};

class GFSDK_SSAO_Context_D3D11 {
public:
    virtual ~GFSDK_SSAO_Context_D3D11();
    virtual int RenderAO(
        void* apDeviceContext,
        const GFSDK_SSAO_InputData_D3D11* apInputData,
        const void* apParameters,
        void* apOutputRTV,
        uint32_t auiRenderMask);
};

extern GFSDK_SSAO_Context_D3D11* NVHBAO_pAOContext;

class DrawWorld {
public:
    static void NvidiaHBAO();
};

void DrawWorld::NvidiaHBAO() {
    uint32_t uiAORT = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics_gRenderTargetManager, 0x25);
    uint32_t uiDepthRT = BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(BSGraphics_gRenderTargetManager, 1);
    uint32_t uiNormalRT = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics_gRenderTargetManager, 0x1B);

    RenderContext* pCtx = BSGraphics_pCurContext;
    RenderSubContext* pSub;
    if (pCtx) {
        pSub = &pCtx->kSub;
    } else {
        pSub = &BSGraphics_pDefaultContext->kSub;
    }
    Matrix4 kProj = pSub->kProj;

    GFSDK_SSAO_InputData_D3D11 kInput;
    kInput.NormalData.WorldToViewMatrixLayout = 0;
    kInput.DepthData.DepthTextureType = 0;
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[0], kProj.r0);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[4], kProj.r1);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[8], kProj.r2);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[12], kProj.r3);
    kInput.DepthData.ProjectionMatrixLayout = 0;
    kInput.DepthData.MetersToViewSpaceUnits = 69.99124908447266f;
    kInput.DepthData.pFullResDepthTextureSRV = BSGraphics_gRenderer.kDepthTargets[uiDepthRT].pSRV;

    Matrix4 kId;
    kId.r0 = _mm_set_ps(0.0f, 0.0f, 0.0f, 1.0f);
    kId.r1 = _mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f);
    kId.r2 = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);
    kId.r3 = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
    memcpy(kInput.NormalData.WorldToViewMatrix.Data, &kId, sizeof(Matrix4));
    kInput.NormalData.DecodeScale = 1.0f;
    kInput.NormalData.DecodeBias = 0.0f;
    kInput.NormalData.Enable = !ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
    kInput.NormalData.pFullResNormalTextureSRV = BSGraphics_gRenderer.kRenderTargets[uiNormalRT].pSRV;

    NVHBAO_pAOContext->RenderAO(
        BSGraphics_pContext,
        &kInput,
        NVHBAO_Params,
        BSGraphics_gRenderer.kRenderTargets[uiAORT].pRTV,
        3);
}
}   // namespace f4m_142851220

// @f4 0x142851420
// DrawWorld::ImagespaceAO   drawworld.cpp:1924
namespace f4m_142851430 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142851430;
struct Object2_142851430;
struct Object3_142851430;

struct Object_142851430
{
    uint8_t pad0[0x18];
    Object2_142851430* m18; // +0x18
};

struct Object2_142851430
{
    uint8_t pad0[0x228];
    Object3_142851430* m228; // +0x228
};

struct Object3_142851430
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8();
};

extern Object_142851430* ImageSpaceManager_pInstance;
extern unsigned char BSGraphics_gRenderTargetManager[];
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void*, int, int, int);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void*, int, int, int, unsigned char);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void*);
void ImageSpaceManager_RenderEffect(void*, int, int, int, __int64);

namespace DrawWorld
{
// src: PC_PDB_2019 0x142851430
void ImagespaceAO()
{
    if (ImageSpaceManager_pInstance->m18->m228->vf8() != 0)
    {
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 - 2, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 - 1, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 + 1, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 + 2, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics_gRenderTargetManager, 0, 0 + 3, 0, 0);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics_gRenderTargetManager);
        ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 0x25 + 0x20, 0, 0x25, 0);
    }
}
}
}   // namespace f4m_142851430

// @f4 0x142851530
// DrawWorld::ImagespaceSAO   drawworld.cpp:1943
namespace f4m_142851540 {
struct RenderPass;

struct RenderPassVtbl
{
	char unk00[0x40];
	bool (*IsEnabled)(RenderPass* self);
};

struct RenderPass
{
	RenderPassVtbl* vtbl;
};

struct RenderContext
{
	char unk000[0x230];
	RenderPass* pass230;
	RenderPass* pass238;
};

struct RenderManager
{
	char unk00[0x18];
	RenderContext* context;
};

extern RenderManager* ImageSpaceManager_pInstance;
extern char BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* state, int slot, int value, int mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* state, int a, int b, int c, bool d);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* state);
void ImageSpaceManager_RenderEffect(RenderManager* manager, int a, int b, int c, void* d);

void DrawWorld_ImagespaceSAO()
{
	RenderPass* pass = ImageSpaceManager_pInstance->context->pass230;
	if (pass->vtbl->IsEnabled(pass))
	{
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
		BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
		ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 0x46, 0, 0x25, 0);
	}
	pass = ImageSpaceManager_pInstance->context->pass238;
	if (pass->vtbl->IsEnabled(pass))
	{
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
		BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
		ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 0x47, 0, 0x25, 0);
	}
}
}   // namespace f4m_142851540

// @f4 0x142851750
// DrawWorld::DrawPointLight   drawworld.cpp:1984
namespace f4m_142851760 {
struct C { uint8_t unknown0[0x48]; uint32_t f48; };
void BSDFLightShader_SetupPointLightGeometryStencil(void* a, void* b);
void BSBatchRenderer_Draw(C* c);
void BSDFLightShader_SetupPointLightGeometry(void* a, void* b, uint32_t v, bool flag);
// Swaps the pair into the target, applies the update, and releases it.
void DrawWorld_DrawPointLight(void* a, void* b, C* c)
{
    BSDFLightShader_SetupPointLightGeometryStencil(b, a);
    BSBatchRenderer_Draw(c);
    BSDFLightShader_SetupPointLightGeometry(b, a, c->f48, true);
    BSBatchRenderer_Draw(c);
}
}   // namespace f4m_142851760

// @f4 0x1428517b0
// DrawWorld::DrawPointLightNoStencil   drawworld.cpp:2000
namespace f4m_1428517c0 {
struct Object_1428517c0 {
    char pad00[0x48];
    uint32_t id;  // 48
};
void BSDFLightShader_SetupPointLightGeometry(void* b, void* a, uint32_t id);
void BSBatchRenderer_Draw(Object_1428517c0* object);

// Runs BSDFLightShader_SetupPointLightGeometry with the object's id, then BSBatchRenderer_Draw on the object.
void DrawWorld_DrawPointLightNoStencil(void* a, void* b, Object_1428517c0* object)
{
    BSDFLightShader_SetupPointLightGeometry(b, a, object->id);
    BSBatchRenderer_Draw(object);
}
}   // namespace f4m_1428517c0

// @f4 0x1428517e0
// DrawWorld::DecalSortCompare   drawworld.cpp:2013
namespace f4m_1428517f0 {
namespace BSDeferredDecal
{
    class BSDFDecal
    {
    public:
        char pad00[0x10];
        uint64_t hTextureHandles[10];       // 0x10
        char pad60[0xc4 - 0x60];
        uint16_t uiStencilRef;              // 0xc4
        uint8_t ucSubTex;                   // 0xc6
        uint8_t maxParralaxOcclusionSteps;  // 0xc7
        bool bMultiplicative;               // 0xc8
        bool bUseGBufferNormals;            // 0xc9
        bool bIsFirstInstance;              // 0xca
        bool bIntersectFrustrum;            // 0xcb
    };
}

namespace DrawWorld
{
    int DecalSortCompare(BSDeferredDecal::BSDFDecal* arLeft, BSDeferredDecal::BSDFDecal* arRight);
}

// src: PC_PDB_2019 0x1428517f0
int DrawWorld::DecalSortCompare(BSDeferredDecal::BSDFDecal* arLeft, BSDeferredDecal::BSDFDecal* arRight)
{
    if (arRight->hTextureHandles[4] == 0)
    {
        if (arLeft->hTextureHandles[4] != 0)
            return 1;
    }
    else if (arLeft->hTextureHandles[4] == 0)
    {
        return -1;
    }

    for (uint32_t i = 0; i < 10; ++i)
    {
        if (arRight->hTextureHandles[i] != arLeft->hTextureHandles[i])
            return arRight->hTextureHandles[i] > arLeft->hTextureHandles[i] ? 1 : -1;
    }

    if (arRight->uiStencilRef != arLeft->uiStencilRef)
        return arLeft->uiStencilRef - arRight->uiStencilRef;

    if (arRight->bMultiplicative != arLeft->bMultiplicative)
        return arRight->bMultiplicative ? 1 : -1;
    if (arRight->bUseGBufferNormals != arLeft->bUseGBufferNormals)
        return arRight->bUseGBufferNormals ? 1 : -1;
    if (arRight->bIntersectFrustrum != arLeft->bIntersectFrustrum)
        return arRight->bIntersectFrustrum ? 1 : -1;
    return 0;
}
}   // namespace f4m_1428517f0

// @f4 0x142852510
// DrawWorld::DecalHasAllRequiredTextures   drawworld.cpp:2414
namespace f4m_142852520 {
void DrawWorld_DecalHasAllRequiredTextures(int64_t argument1)
{
  int64_t *value1;
  uint32_t value2;
  bool value3;
  uint32_t kind;
  uint32_t elementKind;

  value3 = false;
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    kind = *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0xc) & 0x70000000;
    value3 = (kind == 0x30000000) || (kind == 0x40000000);
  }
  value2 = 1;
  value1 = (int64_t *)(argument1 + 0x18);
  do {
    if (!value3) {
      return;
    }
    if ((*value1 == 0) ||
        (((elementKind = *(uint32_t *)(*value1 + 0xc) & 0x70000000),
          ((elementKind == 0x30000000) || (elementKind == 0x40000000))))) {
      value3 = true;
    }
    else {
      value3 = false;
    }
    value2 = value2 + 1;
    value1 = value1 + 1;
  } while (value2 < 10);
  return;
}
}   // namespace f4m_142852520

// @f4 0x1428527b0
// <lambda_013b46da927b473b7e31c8b1de839da0>::operator()   drawworld.cpp:2445
namespace f4m_1428527c0 {
class NiAVObject;
class NiCamera;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BSMultiBoundShape : public NiRefObject
{
public:
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual void vfb8();
    virtual void vfc0();
    virtual void vfc8();
    virtual void vfd0();
    virtual void vfd8();
    virtual void vfe0();
    virtual void vfe8();
    virtual void vff0();
    virtual void vff8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual bool IntersectsCamera(NiCamera* pCamera);

    enum BSMBCullResult
    {
        BSMB_CULL_UNKNOWN = 0,
        BSMB_CULL_VISIBLE = 1,
    };

    BSMBCullResult kCullResult;
};

class BSMultiBound : public NiRefObject
{
public:
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        unsigned char hTextureHandles[0x50];
        NiAVObject* spDynamicObject;
        BSMultiBound* pMultibound;
        NiMatrix3 kProjection;
        NiPoint3A kOrigin;
        float fDecalWidth;
        float fDecalHeight;
        float fDecalDepth;
        float fParallaxOcclusionScale;
        float fAlpha;
        unsigned short uiStencilRef;
        unsigned char ucSubTex;
        unsigned char maxParralaxOcclusionSteps;
        bool bMultiplicative;
        bool bUseGBufferNormals;
        bool bIsFirstInstance;
        bool bIntersectFrustrum;
        bool bParallaxOcclusionShadows;
    };
}

namespace DrawWorld
{
    int DecalSortCompare(BSDeferredDecal::BSDFDecal* apLeft, BSDeferredDecal::BSDFDecal* apRight);
}

bool DrawWorld_DecalHasAllRequiredTextures(BSDeferredDecal::BSDFDecal* apDecal);   // DrawWorld::DecalHasAllRequiredTextures

template <class T, class Compare, class Allocator, class Key>
uint32_t FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& kArray, const Key& kKey, Compare& kCompare);

template <class T, class Allocator, class Compare>
__forceinline uint32_t InsertSorted(BSTArray<T, Allocator>& kArray, const T& kKey, T kItem, Compare& kCompare)
{
    uint32_t uiIndex = FindFirstGreaterThanSorted(kArray, kKey, kCompare);
    if (uiIndex == 0xFFFFFFFF)
    {
        uiIndex = kArray.AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(&kArray), kArray.QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(kArray.QBuffer()) + uiIndex) T(kItem);
    }
    else if (kArray.InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(&kArray), kArray.QBuffer(), kArray.QAllocSize(), uiIndex, sizeof(T)))
    {
        new (static_cast<T*>(kArray.QBuffer()) + uiIndex) T(kItem);
    }
    return uiIndex;
}

struct VisibleGeometryTraverser
{
    bool* pVisible;
};

void BSVisit_TraverseScenegraphGeometries_3(NiAVObject* apRoot, VisibleGeometryTraverser& kTraverser);   // BSVisit::TraverseScenegraphGeometries<lambda>

struct DecalVisibilityClosure
{
    NiCamera* pCamera;
    BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>* pDecals;
    uint32_t* pVisibleCount;
};

// <lambda_013b46da927b473b7e31c8b1de839da0>::operator() in DrawWorld.cpp
BSContainer::ForEachResult lambda_013b46da_op_call(DecalVisibilityClosure* apClosure, BSDeferredDecal::BSDFDecal* apDecal)
{
    BSDeferredDecal::BSDFDecal* pDecal = apDecal;
    bool bvisible;
    if (DrawWorld_DecalHasAllRequiredTextures(pDecal))
    {
        bvisible = false;
        if (pDecal->pMultibound)
        {
            bvisible = pDecal->pMultibound->spShape->kCullResult == BSMultiBoundShape::BSMB_CULL_VISIBLE;
        }
        else if (pDecal->spDynamicObject)
        {
            VisibleGeometryTraverser traverser = { &bvisible };
            BSVisit_TraverseScenegraphGeometries_3(pDecal->spDynamicObject, traverser);
        }

        if (bvisible)
        {
            if (pDecal->pMultibound)
                pDecal->bIntersectFrustrum = pDecal->pMultibound->spShape->IntersectsCamera(apClosure->pCamera);

            uint32_t uiIndex = InsertSorted(*apClosure->pDecals, apDecal, pDecal, DrawWorld::DecalSortCompare);

            BSDeferredDecal::BSDFDecal* pPrev;
            if (uiIndex == 0 || (pPrev = static_cast<BSDeferredDecal::BSDFDecal**>(apClosure->pDecals->QBuffer())[uiIndex - 1], DrawWorld::DecalSortCompare(pPrev, pDecal)))
            {
                pDecal->bIsFirstInstance = true;
                ++*apClosure->pVisibleCount;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1428527c0

// @f4 0x1428568a0
// DrawWorld::ForwardAlphaImpl   drawworld.cpp:4039
namespace f4m_1428568b0 {
struct Point3 {
    float x, y, z;

    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct CameraParent {
    uint8_t unknown00[0x60];
    Point3 position;
};

struct Camera {
    uint8_t unknown00[0x28];
    CameraParent* parent;
};

struct RenderPass {
    uint8_t unknown00[0x10];
    Camera* camera;
};

struct RenderTargets;
struct Renderer;
extern RenderTargets BSGraphics_gRenderTargetManager;
extern Renderer BSGraphics_gState;
extern Camera* BSShaderManager_spCamera;
extern Camera* DrawWorld_pCamera;
extern Camera* DrawWorld_sp1stPersonCamera;
extern RenderPass* DrawWorld_spDrawWorldAccum;
extern RenderPass* DrawWorld_spDraw1stPersonAccum;
extern uint32_t DAT_146721ccc;
extern Point3 DAT_146721d00;
extern const Point3 NiPoint3_ZERO;
extern float DrawWorld_f1stPersonFar, DrawWorld_fFullFar;
extern float DrawWorld_f1stPersonNear, DrawWorld_fFullNear;

void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargets*, uint32_t slot, int target, uint32_t mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargets*, uint32_t buffer, uint32_t mode, uint32_t slice, bool readOnly);
void BSShaderAccumulator_SortAlphaPasses(RenderPass*);
void BSShaderAccumulator_RenderAlphaGeometry(RenderPass*);
void BSGraphics_State_SetCameraData(Renderer*, Camera*, bool useCamera, float horizontalScale, float verticalScale);
void BSShaderAccumulator_RenderGeometryGroup(RenderPass*, uint32_t group, bool enabled);
void BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(RenderPass*);

// src: the renderer binds six color slots, selects a depth buffer, and switches between two pass cameras.
void ConfigureRenderPassCameras()
{
    BSShaderManager_spCamera = DrawWorld_pCamera;
    // Keep target 1 in the first slot and unbind the other five.
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSShaderAccumulator_SortAlphaPasses(DrawWorld_spDrawWorldAccum);
    DrawWorld_spDraw1stPersonAccum->camera = DrawWorld_sp1stPersonCamera;

    if (DAT_146721ccc == 3) {
        BSShaderAccumulator_RenderAlphaGeometry(DrawWorld_spDrawWorldAccum);
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
        DAT_146721d00 = DrawWorld_pCamera->parent->position;
        BSShaderAccumulator_RenderAlphaGeometry(DrawWorld_spDraw1stPersonAccum);
        DAT_146721d00 = NiPoint3_ZERO;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 8, false);
    BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(DrawWorld_spDrawWorldAccum);
    if (DAT_146721ccc != 3) {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
        DAT_146721d00 = DrawWorld_pCamera->parent->position;
        BSShaderAccumulator_RenderAlphaGeometry(DrawWorld_spDraw1stPersonAccum);
        DAT_146721d00 = NiPoint3_ZERO;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }
}
}   // namespace f4m_1428568b0

// @f4 0x142856b60
// DrawWorld::Forward   drawworld.cpp:4104
namespace f4m_142856b70 {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState_142856b70
{
    uint32_t dirtyFlags;           // 0x00
    uint32_t unk04[4];                   // 0x04
    uint32_t textureChangedMask;      // 0x14
    uint8_t unk18[0xb8 - 0x18];
    uint32_t unkb8;                      // 0xb8, depth-stencil group (flag 8)
    uint32_t unkbc;                      // 0xbc
    uint32_t unkc0;                      // 0xc0, depth-stencil group (flag 8)
    uint8_t unkc4[0xd0 - 0xc4];
    uint32_t unkd0;                      // 0xd0, rasterizer group (flag 0x10)
    uint8_t unkd4[0x3e0 - 0xd4];
    void* textures[16];             // 0x3e0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext_142856b70
{
    uint8_t unk0000[0x1b70];
    ShadowState_142856b70 stateBlock;     // 0x1b70
};

// The layer count of a render target's surface.
struct RenderTargetSurface
{
    uint8_t unk00[0x1c];
    int32_t unk1c;                       // 0x1c
};

// The camera a pass renders from; its position sits in the node at 0x28.
struct RenderCameraNode
{
    uint8_t unk00[0x60];
    float x;                             // 0x60
    float y;                             // 0x64
    float z;                             // 0x68
};

struct RenderCamera
{
    uint8_t unk00[0x28];
    RenderCameraNode* node;              // 0x28
};

// A render target the pass draws into.
struct Target_142856b70
{
    uint8_t unk000[0x498];
    RenderTargetSurface* surface;        // 0x498
    uint8_t unk4a0[0x560 - 0x4a0];
    uint32_t unk560;                     // 0x560
};

// Renderer settings: whether the pass runs.
struct RenderPassSettings
{
    uint8_t unk000[0x226];
    bool unk226;                         // 0x226
    bool enabled;                        // 0x227
};

extern __declspec(thread) RenderContext_142856b70* BSGraphics_pCurContext;
extern RenderContext_142856b70* BSGraphics_pDefaultContext;

extern RenderPassSettings* DrawWorld_pShadowSceneNode;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern const float DrawWorld_f1stPersonFar;
extern const float DrawWorld_fFullFar;
extern Target_142856b70* DrawWorld_spDrawWorldAccum;
extern Target_142856b70* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_sp1stPersonCamera;
extern RenderCamera* DrawWorld_pCamera;
extern void* BSShaderManager_spCamera;
extern void* DrawWorld_pDrawWorldGeomListCullProc0;
extern void* DrawWorld_pDrawWorldGeomListCullProc1;
extern bool DAT_146721bc6;
extern uint8_t BSGraphics_gState;
extern uint8_t BSGraphics_gRenderTargetManager;
extern uint8_t DrawWorld_k1stPersonCullingGroup;
extern RenderPassSettings* BSShaderManager_St;
extern float DAT_146721d00;
extern float DAT_146721d04;
extern float DAT_146721d08;
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern void* ImageSpaceManager_pInstance;
extern void (*DrawWorld_LensFlareRenderFn)(RenderCamera* camera);

void BSShaderAccumulator_RenderOpaqueDecals(Target_142856b70* target);
void BSShaderAccumulator_RenderBlendedDecals(Target_142856b70* target);
void BSShaderAccumulator_RenderBatches(Target_142856b70* target, int mode, bool enable, int reference);
void BSShaderAccumulator_RenderGeometryGroup(Target_142856b70* target, int mode, int value);
void BSShaderAccumulator_ClearGroupPasses(Target_142856b70* target, int slot, int value);
void BSShaderAccumulator_ClearActivePasses(Target_142856b70* target, bool enable);
void BSGraphics_State_SetCameraData(void* camera, void* source, bool apply, float near, float far);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* bindings, int index, int slot, int flags);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* bindings, int index, int slot, int flags, bool apply);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* bindings);
void BSGeometryListCullingProcess_RegisterCollectedGeometry(void* pass, Target_142856b70* target);
void BSCullingGroup_AccumulatePasses(void* accumulator, Target_142856b70* target);
bool BSShaderAccumulator_QPassesWithinRange(Target_142856b70* target, int mode, bool enable, int reference);
void BSShaderAccumulator_RenderBatchesInOrder(Target_142856b70* target, int mode, bool enable);
void DrawWorld_ForwardAlphaImpl();
void ImageSpaceManager_RenderEffect(void* pool, int size, int count, int flags, void* owner);

static inline ShadowState_142856b70* GetShadowState()
{
    RenderContext_142856b70* context = BSGraphics_pCurContext;
    return context != NULL ? &context->stateBlock : &BSGraphics_pDefaultContext->stateBlock;
}

static inline void SetShadowStateC0(uint32_t mode)
{
    ShadowState_142856b70* state = GetShadowState();
    if (state->unkc0 != mode)
    {
        state->dirtyFlags |= 8;
        state->unkc0 = mode;
    }
}

static inline void SetShadowStateB8(uint32_t mode)
{
    ShadowState_142856b70* state = GetShadowState();
    if (state->unkb8 != mode)
    {
        state->dirtyFlags |= 8;
        state->unkb8 = mode;
    }
}

static inline void SetShadowStateD0(uint32_t mode)
{
    ShadowState_142856b70* state = GetShadowState();
    if (state->unkd0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unkd0 = mode;
    }
}

// Renders the pass for both targets from the scene camera, then restores
// the shader bindings and the cached depth and rasterizer state.
void DrawWorld_Forward()
{
    SetShadowStateD0(1);
    if (BSShaderManager_St->unk226)
        SetShadowStateB8(1);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);

    if (BSShaderAccumulator_QPassesWithinRange(DrawWorld_spDrawWorldAccum, 0, false, -1) || BSShaderAccumulator_QPassesWithinRange(DrawWorld_spDraw1stPersonAccum, 0, false, -1))
    {
        BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 0, false, -1);
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
        RenderCameraNode* node = DrawWorld_pCamera->node;
        DAT_146721d00 = node->x;
        DAT_146721d04 = node->y;
        DAT_146721d08 = node->z;
        BSShaderAccumulator_RenderBatches(DrawWorld_spDraw1stPersonAccum, 0, false, -1);
        DAT_146721d00 = NiPoint3_ZERO;
        DAT_146721d04 = DAT_145c08da4;
        DAT_146721d08 = DAT_145c08da8;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }

    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 8, 0);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 8, false, -1);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDraw1stPersonAccum, 8, 0);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDraw1stPersonAccum, 8, false, -1);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);

    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 32, 3);
    BSShaderAccumulator_RenderBatchesInOrder(DrawWorld_spDrawWorldAccum, 7, true);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 14, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
    DrawWorld_ForwardAlphaImpl();
    DrawWorld_LensFlareRenderFn(DrawWorld_pCamera);

    SetShadowStateB8(0);
    SetShadowStateD0(1);
    SetShadowStateC0(0);

    if (DrawWorld_spDrawWorldAccum->surface->unk1c > 0)
    {
        ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 0x48, 1, 2, NULL);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 15, 0);
    }
}
}   // namespace f4m_142856b70

// @f4 0x142856f90
// DrawWorld::Refraction   drawworld.cpp:4306
namespace f4m_142856fa0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(unsigned char);
};

extern Object* DrawWorld_pSunQueryGeom;
extern float DrawWorld_f1stPersonFar;
extern float DrawWorld_fFullFar;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern void* DrawWorld_pCamera;
extern void* DrawWorld_sp1stPersonCamera;
extern void* DrawWorld_spDrawWorldAccum;
extern void* DrawWorld_spDraw1stPersonAccum;
int BSShaderAccumulator_GetRefractivePassCount(void*);
void BSShaderAccumulator_RenderNormals(void*, void*, float, float, float, float);
void BSShaderAccumulator_ClearGroupPasses(void*, int, int);
void BSShaderAccumulator_DoSunOcclusionQueury(void*, void*, int, void*);

void DrawWorld_Refraction()
{
    if (BSShaderAccumulator_GetRefractivePassCount(DrawWorld_spDrawWorldAccum) != 0)
    {
        BSShaderAccumulator_RenderNormals(DrawWorld_spDrawWorldAccum, DrawWorld_sp1stPersonCamera, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }
    else
    {
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0 + 6, 0);
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0 + 5, 0);
    }
    if (BSShaderAccumulator_GetRefractivePassCount(DrawWorld_spDraw1stPersonAccum) != 0)
    {
        BSShaderAccumulator_RenderNormals(DrawWorld_spDraw1stPersonAccum, DrawWorld_sp1stPersonCamera, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    }
    else
    {
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 0 + 6, 0);
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 0 + 5, 0);
    }
    if (DrawWorld_pSunQueryGeom != 0)
    {
        DrawWorld_pSunQueryGeom->vf45(0);
        BSShaderAccumulator_DoSunOcclusionQueury(DrawWorld_spDrawWorldAccum, DrawWorld_pSunQueryGeom, 1, DrawWorld_pCamera);
        DrawWorld_pSunQueryGeom->vf45(1);
        return;
    }
}
}   // namespace f4m_142856fa0

// @f4 0x1428570c0
// DrawWorld::NotifyDoneRendering   drawworld.cpp:4339
namespace f4m_1428570d0 {
extern uint8_t DrawWorld_b1stPersonEnable;
extern uint32_t DrawWorld_ui1stPersonThreadStage;
extern uint32_t DrawWorld_uiScenegraphThreadStage;
extern uint32_t DrawWorld_CompositeThreadStage;

void BSThreadStagesManager_SetThreadStage(uint32_t);

void DrawWorld_NotifyDoneRendering()
{
    BSThreadStagesManager_SetThreadStage(DrawWorld_CompositeThreadStage);
    BSThreadStagesManager_SetThreadStage(DrawWorld_uiScenegraphThreadStage);
    if (DrawWorld_b1stPersonEnable == 0) {
        BSThreadStagesManager_SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    }
}
}   // namespace f4m_1428570d0

// @f4 0x1428572f0
// DrawWorld::InvalidatePreviousFrameCameraData   drawworld.cpp:4572
namespace f4m_142857300 {
// src: PC_PDB_2019 0x142857300
// void DrawWorld::InvalidatePreviousFrameCameraData() (BSShader/DrawWorld.cpp): resets the renderer's previous-frame
// camera data, then makes the previous camera direction and position the current ones and reads the current ones
// from the camera's world transform.

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

// src: modding community (NiMatrix3: three rows padded to 16 bytes)
struct NiMatrix3
{
    float entry[3][4];
};

// src: modding community (NiTransform)
struct NiTransform
{
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: modding community (NiCamera, reduced to its world transform)
class NiCamera
{
public:
    char unk00[0x70];
    NiTransform m_kWorld;   // 70
};

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::State)
class State
{
public:
    void UpdateAllPreviousFrameCameraData();
};
}

extern BSGraphics::State BSGraphics_gState;   // the renderer state
extern NiCamera* DrawWorld_pCamera;           // DrawWorld's camera
extern NiPoint3 DrawWorld_kCurrentWorldLoc;            // current camera position
extern NiPoint3 DrawWorld_kCurrentWorldDir;            // current camera direction
extern NiPoint3 DrawWorld_kPreviousWorldLoc;            // previous camera position
extern NiPoint3 DrawWorld_kPreviousWorldDir;            // previous camera direction

// src: PC_PDB_2019 (DrawWorld)
class DrawWorld
{
public:
    static void InvalidatePreviousFrameCameraData();
};

void DrawWorld::InvalidatePreviousFrameCameraData()
{
    BSGraphics_gState.UpdateAllPreviousFrameCameraData();
    if (DrawWorld_pCamera)
    {
        DrawWorld_kPreviousWorldDir = DrawWorld_kCurrentWorldDir;
        DrawWorld_kPreviousWorldLoc = DrawWorld_kCurrentWorldLoc;
        const NiTransform& rWorld = DrawWorld_pCamera->m_kWorld;
        DrawWorld_kCurrentWorldDir = NiPoint3(rWorld.m_Rotate.entry[0][0], rWorld.m_Rotate.entry[0][1], rWorld.m_Rotate.entry[0][2]);
        DrawWorld_kCurrentWorldLoc = rWorld.m_Translate;
    }
}
}   // namespace f4m_142857300

// @f4 0x1428573e0
// DrawWorld::End   drawworld.cpp:4586
namespace f4m_1428573f0 {
extern bool BSFadeNode_bFadeEnabled;
extern bool BSFadeNode_bDrawFadingEnabled;
extern int32_t BSFadeNode_iFadeEnableCounter;
extern uint8_t BSShaderManager_bSLIMode;
extern void* DrawWorld_spDrawWorldAccum;
extern void* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_spScreenSplatterAccum;

void BSPreCulledObjects_EndFrame();
void BSShaderAccumulator_ClearBloodSplatter(void*);
void BSShaderAccumulator_ClearActivePasses(void*, int);
void ImageSpaceEffectHDR_ClearAdaptedLight();
void BSBatchRenderer_EndPass();

void DrawWorld_End()
{
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDrawWorldAccum, 0);
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDraw1stPersonAccum, 0);
    BSShaderAccumulator_ClearBloodSplatter(DrawWorld_spScreenSplatterAccum);
    if (BSShaderManager_bSLIMode != 0) {
        ImageSpaceEffectHDR_ClearAdaptedLight();
    }
    BSBatchRenderer_EndPass();
    if (!BSFadeNode_bFadeEnabled) {
        BSFadeNode_iFadeEnableCounter++;
        if (BSFadeNode_iFadeEnableCounter > 20) {
            BSFadeNode_bFadeEnabled = true;
            BSFadeNode_bDrawFadingEnabled = true;
            BSFadeNode_iFadeEnableCounter = 0;
        }
    }
    BSPreCulledObjects_EndFrame();
}
}   // namespace f4m_1428573f0

// @f4 0x1428576f0
// DrawWorld::Render_UI   drawworld.cpp:4764
namespace f4m_142857700 {
void DrawWorld_Imagespace();

void DrawWorld_Render_UI(void)
{
    DrawWorld_Imagespace();
    return;
}
}   // namespace f4m_142857700

// @f4 0x142857700
// DrawWorld::Render_PostUI   drawworld.cpp:4770
namespace f4m_142857710 {
void DrawWorld_End();

void DrawWorld_Render_PostUI(void)
{
    DrawWorld_End();
    return;
}
}   // namespace f4m_142857710

// @f4 0x142857710
// DrawWorld::QWorldAccum   drawworld.cpp:4777
namespace f4m_142857720 {
// A global singleton pointer.
extern void* DrawWorld_spDrawWorldAccum;

// Returns the singleton stored at DrawWorld_spDrawWorldAccum.
void* DrawWorld_QWorldAccum()
{
    return DrawWorld_spDrawWorldAccum;
}
}   // namespace f4m_142857720

// @f4 0x142857720
// DrawWorld::Q1stPersonAccum   drawworld.cpp:4781
namespace f4m_142857730 {
extern void* DrawWorld_spDraw1stPersonAccum;

void* DrawWorld_Q1stPersonAccum()
{
    return DrawWorld_spDraw1stPersonAccum;
}
}   // namespace f4m_142857730

// @f4 0x142857730
// DrawWorld::QGeometryListCullingProcess   drawworld.cpp:4785
namespace f4m_142857740 {
extern void* DrawWorld_pDrawWorldGeomListCullProc0;

void* DrawWorld_QGeometryListCullingProcess()
{
    return DrawWorld_pDrawWorldGeomListCullProc0;
}
}   // namespace f4m_142857740

// @f4 0x142857740
// DrawWorld::Q1stPersonCamera   drawworld.cpp:4789
namespace f4m_142857750 {
extern void* DrawWorld_sp1stPersonCamera;

void* DrawWorld_Q1stPersonCamera()
{
    return DrawWorld_sp1stPersonCamera;
}
}   // namespace f4m_142857750

// @f4 0x142857750
// DrawWorld::Set1stPersonCameraLocation   drawworld.cpp:4793
namespace f4m_142857760 {
extern float DrawWorld_k1stPersonCameraLocation;
extern float DAT_1467232e4;
extern float DAT_1467232e8;

// Stores the three floats into the globals at 0x1467232e0.
void DrawWorld_Set1stPersonCameraLocation(const float* value)
{
    DrawWorld_k1stPersonCameraLocation = value[0];
    DAT_1467232e4 = value[1];
    DAT_1467232e8 = value[2];
}
}   // namespace f4m_142857760

// @f4 0x142857780
// DrawWorld::SetSkyRoot   drawworld.cpp:4797
namespace f4m_142857790 {
extern void* DrawWorld_pSkyRoot;

void DrawWorld_SetSkyRoot(void* rcx)
{
    DrawWorld_pSkyRoot = rcx;
}
}   // namespace f4m_142857790

// @f4 0x142857790
// DrawWorld::SetWeatherRoot   drawworld.cpp:4801
namespace f4m_1428577a0 {
extern void* DrawWorld_pWeatherRoot;

void DrawWorld_SetWeatherRoot(void* rcx)
{
    DrawWorld_pWeatherRoot = rcx;
}
}   // namespace f4m_1428577a0

// @f4 0x1428577a0
// DrawWorld::SetSunQueryGeom   drawworld.cpp:4805
namespace f4m_1428577b0 {
extern void* DrawWorld_pSunQueryGeom;

void DrawWorld_SetSunQueryGeom(void* rcx)
{
    DrawWorld_pSunQueryGeom = rcx;
}
}   // namespace f4m_1428577b0

// @f4 0x1428577b0
// DrawWorld::SetPathingDebugRoot   drawworld.cpp:4809
namespace f4m_1428577c0 {
extern void* DrawWorld_pPathingDebugRoot;

void DrawWorld_SetPathingDebugRoot(void* rcx)
{
    DrawWorld_pPathingDebugRoot = rcx;
}
}   // namespace f4m_1428577c0

// @f4 0x1428577c0
// DrawWorld::SetPathingDebugZBiasRoot   drawworld.cpp:4813
namespace f4m_1428577d0 {
extern void* DrawWorld_pPathingDebugZBiasRoot;

void DrawWorld_SetPathingDebugZBiasRoot(void* rcx)
{
    DrawWorld_pPathingDebugZBiasRoot = rcx;
}
}   // namespace f4m_1428577d0

// @f4 0x1428577d0
// DrawWorld::Set1stPerson   drawworld.cpp:4817
namespace f4m_1428577e0 {
extern void* DrawWorld_p1stPerson;

void DrawWorld_Set1stPerson(void* rcx)
{
    DrawWorld_p1stPerson = rcx;
}
}   // namespace f4m_1428577e0

// @f4 0x1428577e0
// DrawWorld::SetInterior   drawworld.cpp:4821
namespace f4m_1428577f0 {
extern void* DrawWorld_pInterior;

void DrawWorld_SetInterior(void* rcx)
{
    DrawWorld_pInterior = rcx;
}
}   // namespace f4m_1428577f0

// @f4 0x1428577f0
// DrawWorld::SetWaterRoot   drawworld.cpp:4825
namespace f4m_142857800 {
extern void* DrawWorld_pWaterRoot;

void DrawWorld_SetWaterRoot(void* rcx)
{
    DrawWorld_pWaterRoot = rcx;
}
}   // namespace f4m_142857800

// @f4 0x142857800
// DrawWorld::SetCombatDebugRoot   drawworld.cpp:4829
namespace f4m_142857810 {
extern void* DrawWorld_pCombatDebugRoot;

void DrawWorld_SetCombatDebugRoot(void* rcx)
{
    DrawWorld_pCombatDebugRoot = rcx;
}
}   // namespace f4m_142857810

// @f4 0x142857810
// DrawWorld::SetLookAtDebugRoot   drawworld.cpp:4833
namespace f4m_142857820 {
extern void* DrawWorld_pLookAtDebugRoot;

void DrawWorld_SetLookAtDebugRoot(void* rcx)
{
    DrawWorld_pLookAtDebugRoot = rcx;
}
}   // namespace f4m_142857820

// @f4 0x142857820
// DrawWorld::SetTempNodeManager   drawworld.cpp:4837
namespace f4m_142857830 {
extern void* DrawWorld_pTempNodeManager;

void DrawWorld_SetTempNodeManager(void* rcx)
{
    DrawWorld_pTempNodeManager = rcx;
}
}   // namespace f4m_142857830

// @f4 0x142857830
// DrawWorld::SetScreenSplatterRoot   drawworld.cpp:4841
namespace f4m_142857840 {
extern void* DrawWorld_pScreenSplatterRoot;

void DrawWorld_SetScreenSplatterRoot(void* rcx)
{
    DrawWorld_pScreenSplatterRoot = rcx;
}
}   // namespace f4m_142857840

// @f4 0x142857840
// DrawWorld::SetCamera   drawworld.cpp:4845
namespace f4m_142857850 {
extern void* DrawWorld_pCamera;

void DrawWorld_SetCamera(void* rcx)
{
    DrawWorld_pCamera = rcx;
}
}   // namespace f4m_142857850

// @f4 0x142857850
// DrawWorld::SetScreenSplatterCamera   drawworld.cpp:4849
namespace f4m_142857860 {
extern void* DrawWorld_pScreenSplatterCamera;

void DrawWorld_SetScreenSplatterCamera(void* rcx)
{
    DrawWorld_pScreenSplatterCamera = rcx;
}
}   // namespace f4m_142857860

// @f4 0x142857860
// DrawWorld::SetCullingProcess   drawworld.cpp:4853
namespace f4m_142857870 {
extern void* DrawWorld_pCullingProcess;

void DrawWorld_SetCullingProcess(void* rcx)
{
    DrawWorld_pCullingProcess = rcx;
}
}   // namespace f4m_142857870

// @f4 0x142857870
// DrawWorld::SetAdjustedWorldFOV   drawworld.cpp:4857
namespace f4m_142857880 {
extern float DrawWorld_fAdjustedWorldFOV;

void DrawWorld_SetAdjustedWorldFOV(float value)
{
    DrawWorld_fAdjustedWorldFOV = value;
}
}   // namespace f4m_142857880

// @f4 0x142857880
// DrawWorld::SetAdjusted1stPersonFOV   drawworld.cpp:4861
namespace f4m_142857890 {
extern float DrawWorld_fAdjusted1stPersonFOV;

void DrawWorld_SetAdjusted1stPersonFOV(float value)
{
    DrawWorld_fAdjusted1stPersonFOV = value;
}
}   // namespace f4m_142857890

// @f4 0x142857890
// DrawWorld::SetCellAppTime   drawworld.cpp:4865
namespace f4m_1428578a0 {
extern float DrawWorld_fCellAppTime;

void DrawWorld_SetCellAppTime(float value)
{
    DrawWorld_fCellAppTime = value;
}
}   // namespace f4m_1428578a0

// @f4 0x1428578a0
// DrawWorld::SetFarDistance   drawworld.cpp:4869
namespace f4m_1428578b0 {
extern float DrawWorld_fFarDistance;

void DrawWorld_SetFarDistance(float value)
{
    DrawWorld_fFarDistance = value;
}
}   // namespace f4m_1428578b0

// @f4 0x1428578b0
// DrawWorld::SetPathingDebugZBias   drawworld.cpp:4873
namespace f4m_1428578c0 {
extern float DrawWorld_fPathingDebugZBias;

void DrawWorld_SetPathingDebugZBias(float value)
{
    DrawWorld_fPathingDebugZBias = value;
}
}   // namespace f4m_1428578c0

// @f4 0x1428578c0
// DrawWorld::SetNearDistance   drawworld.cpp:4877
namespace f4m_1428578d0 {
extern float DrawWorld_fNearDistance;

void DrawWorld_SetNearDistance(float value)
{
    DrawWorld_fNearDistance = value;
}
}   // namespace f4m_1428578d0

// @f4 0x1428578d0
// DrawWorld::SetDestination   drawworld.cpp:4881
namespace f4m_1428578e0 {
// DrawWorld_SetDestination: stores the given 32-bit value in the global DrawWorld_iDestination.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_iDestination;

void DrawWorld_SetDestination(uint32_t a_value)
{
    DrawWorld_iDestination = a_value;
}
}   // namespace f4m_1428578e0

// @f4 0x1428578e0
// DrawWorld::Set1stPersonThreadStage   drawworld.cpp:4885
namespace f4m_1428578f0 {
// DrawWorld_Set1stPersonThreadStage: stores the given 32-bit value in the global DrawWorld_ui1stPersonThreadStage.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_ui1stPersonThreadStage;

void DrawWorld_Set1stPersonThreadStage(uint32_t a_value)
{
    DrawWorld_ui1stPersonThreadStage = a_value;
}
}   // namespace f4m_1428578f0

// @f4 0x1428578f0
// DrawWorld::SetScenegraphThreadStage   drawworld.cpp:4889
namespace f4m_142857900 {
// DrawWorld_SetScenegraphThreadStage: stores the given 32-bit value in the global DrawWorld_uiScenegraphThreadStage.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_uiScenegraphThreadStage;

void DrawWorld_SetScenegraphThreadStage(uint32_t a_value)
{
    DrawWorld_uiScenegraphThreadStage = a_value;
}
}   // namespace f4m_142857900

// @f4 0x142857900
// DrawWorld::SetCompositeThreadStage   drawworld.cpp:4893
namespace f4m_142857910 {
// DrawWorld_SetCompositeThreadStage: stores the given 32-bit value in the global DrawWorld_CompositeThreadStage.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_CompositeThreadStage;

void DrawWorld_SetCompositeThreadStage(uint32_t a_value)
{
    DrawWorld_CompositeThreadStage = a_value;
}
}   // namespace f4m_142857910

// @f4 0x142857910
// DrawWorld::Set1stPersonEnable   drawworld.cpp:4897
namespace f4m_142857920 {
extern bool DrawWorld_b1stPersonEnable;

void DrawWorld_Set1stPersonEnable(bool value)
{
    DrawWorld_b1stPersonEnable = value;
}
}   // namespace f4m_142857920

// @f4 0x142857920
// DrawWorld::Set1stPersonInWorld   drawworld.cpp:4901
namespace f4m_142857930 {
// mov byte ptr [rip -> DrawWorld_b1stPersonInWorld], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_b1stPersonInWorld; }

void DrawWorld_Set1stPersonInWorld(char v)
{
    DrawWorld_b1stPersonInWorld = v;
}
}   // namespace f4m_142857930

// @f4 0x142857930
// DrawWorld::SetUpdateCameraFOV   drawworld.cpp:4905
namespace f4m_142857940 {
// mov byte ptr [rip -> DrawWorld_bUpdateFOV], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bUpdateFOV; }

void DrawWorld_SetUpdateCameraFOV(char v)
{
    DrawWorld_bUpdateFOV = v;
}
}   // namespace f4m_142857940

// @f4 0x142857940
// DrawWorld::SetRenderingMenuBG   drawworld.cpp:4909
namespace f4m_142857950 {
// mov byte ptr [rip -> DrawWorld_bRenderingMenuBG], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bRenderingMenuBG; }

void DrawWorld_SetRenderingMenuBG(char v)
{
    DrawWorld_bRenderingMenuBG = v;
}
}   // namespace f4m_142857950

// @f4 0x142857950
// DrawWorld::SetWaterEnable   drawworld.cpp:4913
namespace f4m_142857960 {
// mov byte ptr [rip -> DrawWorld_bWaterEnable], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bWaterEnable; }

void DrawWorld_SetWaterEnable(char v)
{
    DrawWorld_bWaterEnable = v;
}
}   // namespace f4m_142857960

// @f4 0x142857960
// DrawWorld::SetFixedWorld   drawworld.cpp:4917
namespace f4m_142857970 {
// mov byte ptr [rip -> DrawWorld_bFixedWorld], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bFixedWorld; }

void DrawWorld_SetFixedWorld(char v)
{
    DrawWorld_bFixedWorld = v;
}
}   // namespace f4m_142857970

// @f4 0x142857970
// DrawWorld::SetShadows   drawworld.cpp:4921
namespace f4m_142857980 {
// mov byte ptr [rip -> DrawWorld_bShadows], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bShadows; }

void DrawWorld_SetShadows(char v)
{
    DrawWorld_bShadows = v;
}
}   // namespace f4m_142857980

// @f4 0x142857980
// DrawWorld::SetScreenSplatter   drawworld.cpp:4925
namespace f4m_142857990 {
// mov byte ptr [rip -> DrawWorld_bScreenSplatter], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bScreenSplatter; }

void DrawWorld_SetScreenSplatter(char v)
{
    DrawWorld_bScreenSplatter = v;
}
}   // namespace f4m_142857990

// @f4 0x142857990
// DrawWorld::SetUpdateWaterFunc   drawworld.cpp:4929
namespace f4m_1428579a0 {
extern void* DrawWorld_UpdateWaterFunc;

void DrawWorld_SetUpdateWaterFunc(void* rcx)
{
    DrawWorld_UpdateWaterFunc = rcx;
}
}   // namespace f4m_1428579a0

// @f4 0x1428579a0
// DrawWorld::SetLandscapeCullFunc   drawworld.cpp:4933
namespace f4m_1428579b0 {
extern void* DrawWorld_LandscapeCullFunc;

void DrawWorld_SetLandscapeCullFunc(void* rcx)
{
    DrawWorld_LandscapeCullFunc = rcx;
}
}   // namespace f4m_1428579b0

// @f4 0x1428579b0
// DrawWorld::SetVATSEffectRenderFunc   drawworld.cpp:4937
namespace f4m_1428579c0 {
extern void* DrawWorld_VATSEffectRenderFunc;

void DrawWorld_SetVATSEffectRenderFunc(void* rcx)
{
    DrawWorld_VATSEffectRenderFunc = rcx;
}
}   // namespace f4m_1428579c0

// @f4 0x1428579c0
// DrawWorld::SetInterface3DRenderFunc   drawworld.cpp:4941
namespace f4m_1428579d0 {
extern void* DrawWorld_Interface3DRenderFn;

void DrawWorld_SetInterface3DRenderFunc(void* rcx)
{
    DrawWorld_Interface3DRenderFn = rcx;
}
}   // namespace f4m_1428579d0

// @f4 0x1428579d0
// DrawWorld::SetInterface3DPostAARenderFunc   drawworld.cpp:4945
namespace f4m_1428579e0 {
extern void* DrawWorld_Interface3DPostAARenderFn;

void DrawWorld_SetInterface3DPostAARenderFunc(void* rcx)
{
    DrawWorld_Interface3DPostAARenderFn = rcx;
}
}   // namespace f4m_1428579e0

// @f4 0x1428579e0
// DrawWorld::SetCompanionLocalMapRenderFunc   drawworld.cpp:4949
namespace f4m_1428579f0 {
extern void* DrawWorld_CompanionLocalMapRenderFn;

void DrawWorld_SetCompanionLocalMapRenderFunc(void* rcx)
{
    DrawWorld_CompanionLocalMapRenderFn = rcx;
}
}   // namespace f4m_1428579f0

// @f4 0x1428579f0
// DrawWorld::SetAdditional1stPersonFunc   drawworld.cpp:4953
namespace f4m_142857a00 {
extern void* DrawWorld_Additional1stPersonFunc;

void DrawWorld_SetAdditional1stPersonFunc(void* rcx)
{
    DrawWorld_Additional1stPersonFunc = rcx;
}
}   // namespace f4m_142857a00

// @f4 0x142857a00
// DrawWorld::SetLensFlareRenderFunc   drawworld.cpp:4959
namespace f4m_142857a10 {
extern void* DrawWorld_LensFlareRenderFn;

void DrawWorld_SetLensFlareRenderFunc(void* rcx)
{
    DrawWorld_LensFlareRenderFn = rcx;
}
}   // namespace f4m_142857a10

// @f4 0x142857a10
// DrawWorld::SetOcclusionMapRenderFunc   drawworld.cpp:4966
namespace f4m_142857a20 {
extern void* DrawWorld_OcclusionMapRenderFn;

void DrawWorld_SetOcclusionMapRenderFunc(void* rcx)
{
    DrawWorld_OcclusionMapRenderFn = rcx;
}
}   // namespace f4m_142857a20

// @f4 0x142857a20
// DrawWorld::SetRainOcclusion   drawworld.cpp:4971
namespace f4m_142857a30 {
// mov byte ptr [rip -> DrawWorld_bRainOcclusion], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bRainOcclusion; }

void DrawWorld_SetRainOcclusion(char v)
{
    DrawWorld_bRainOcclusion = v;
}
}   // namespace f4m_142857a30

// @f4 0x142857a30
// DrawWorld::SetRainDirection   drawworld.cpp:4975
namespace f4m_142857a40 {
extern float DrawWorld_kRainDirection;
extern float DAT_146723344;
extern float DAT_146723348;

// Stores the three floats into the globals at 0x146723340.
void DrawWorld_SetRainDirection(const float* value)
{
    DrawWorld_kRainDirection = value[0];
    DAT_146723344 = value[1];
    DAT_146723348 = value[2];
}
}   // namespace f4m_142857a40

// @f4 0x142857a60
// DrawWorld::SetRainDistance   drawworld.cpp:4979
namespace f4m_142857a70 {
extern float DrawWorld_fRainDistance;

// Stores the float in the global at 0x1467231d4.
void DrawWorld_SetRainDistance(const float* value)
{
    DrawWorld_fRainDistance = *value;
}
}   // namespace f4m_142857a70

// @f4 0x142857a80
// DrawWorld::SetGodraySettings   drawworld.cpp:4986
namespace f4m_142857a90 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void* DrawWorld_kGodrayMediumSettings;
extern "C" void* DrawWorld_kGodrayPostSettings;

extern "C" int DrawWorld_SetGodraySettings(void* src, void* src2)
{
    memcpy_s(&DrawWorld_kGodrayMediumSettings, 0x2C, src, 0x2C);
    return memcpy_s(&DrawWorld_kGodrayPostSettings, 4, src2, 4);
}
}   // namespace f4m_142857a90

// @f4 0x142857ad0
// DrawWorld::SetSunShadowFocusTarget   drawworld.cpp:4995
namespace f4m_142857ae0 {
struct Tex { char pad[0x108]; unsigned long long flags; };
struct Slot { char pad[0x208]; Tex* bound; };
extern Slot** DrawWorld_spFocusLight;
extern unsigned int DrawWorld_uiMaxFocusLightCount;
extern unsigned int DrawWorld_uiMaxFocusLightCountDialogue;
extern unsigned int DrawWorld_uiCurrentFocusLightCount;
bool DrawWorld_SetSunShadowFocusTarget(Tex* tex, bool alt) {
    if (DrawWorld_uiCurrentFocusLightCount < (alt ? DrawWorld_uiMaxFocusLightCountDialogue : DrawWorld_uiMaxFocusLightCount)) {
        Slot** slots = DrawWorld_spFocusLight;
        unsigned int i;
        for (i = 0; i < DrawWorld_uiCurrentFocusLightCount; ++i) {
            if (slots[i]->bound == tex) goto done;
        }
        {
            unsigned int idx = DrawWorld_uiCurrentFocusLightCount++;
            Slot* s = slots[idx];
            Tex* old = s->bound;
            if (old && old != tex) old->flags &= 0xfffffeffffffffffULL;
            s->bound = tex;
            if (tex) tex->flags |= 0x10000000000ULL;
        }
    }
done:
    return DrawWorld_uiCurrentFocusLightCount < (alt ? DrawWorld_uiMaxFocusLightCountDialogue : DrawWorld_uiMaxFocusLightCount);
}
}   // namespace f4m_142857ae0

// @f4 0x142857bb0
// DrawWorld::ClearSunShadowFocusTargets   drawworld.cpp:5014
namespace f4m_142857bc0 {
extern void** DrawWorld_spFocusLight;
extern uint32_t DrawWorld_uiCurrentFocusLightCount;

struct Object_142857bc0
{
    uint8_t unk000[0x108];
    uint64_t flags;              
    uint8_t unk110[0x208 - 0x110];
    void* linked;                
};

void DrawWorld_ClearSunShadowFocusTargets()
{
    for (uint32_t i = 0; i < DrawWorld_uiCurrentFocusLightCount; ++i)
    {
        Object_142857bc0* object = (Object_142857bc0*)DrawWorld_spFocusLight[i];
        void* linked = object->linked;
        if (linked != 0)
            *(uint64_t*)((uint8_t*)linked + 0x108) &= 0xfffffeffffffffffULL;
        object->linked = 0;
    }
    DrawWorld_uiCurrentFocusLightCount = 0;
}
}   // namespace f4m_142857bc0

// @f4 0x142857c10
// DrawWorld::SetDoTiledLighting   drawworld.cpp:5022
namespace f4m_142857c20 {
// mov byte ptr [rip -> DrawWorld_bTiledLighting], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bTiledLighting; }

void DrawWorld_SetDoTiledLighting(char v)
{
    DrawWorld_bTiledLighting = v;
}
}   // namespace f4m_142857c20

// @f4 0x142857c20
// DrawWorld::QTiledLighting   drawworld.cpp:5026
namespace f4m_142857c30 {
extern uint8_t DrawWorld_bTiledLighting;

uint32_t DrawWorld_QTiledLighting()
{
    return DrawWorld_bTiledLighting;
}
}   // namespace f4m_142857c30

// @f4 0x142857c30
// DrawWorld::SetAnyActorsVisible   drawworld.cpp:5030
namespace f4m_142857c40 {
// mov byte ptr [rip -> DrawWorld_AnyActorsVisible], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_AnyActorsVisible; }

void DrawWorld_SetAnyActorsVisible(char v)
{
    DrawWorld_AnyActorsVisible = v;
}
}   // namespace f4m_142857c40

// @f4 0x142857c40
// <lambda_50bb07ff2cd7c8407c7fae90479f3fa9>::<lambda_50bb07ff2cd7c8407c7fae90479f3fa9>   bsqueuedresourcecollection.h:216
namespace f4m_142857c50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_50bb07ff_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142857c50

// @f4 0x142857c50
// <lambda_50bb07ff2cd7c8407c7fae90479f3fa9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142857c60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_50bb07ff_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142857c60

// @f4 0x142857cd0
// <lambda_e293999b4f865c40f61b27ebc0ab624d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142857ce0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e293999b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142857ce0

// @f4 0x142857d60
// <lambda_dfbd2151f6126094c5d77d44321a5299>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142857d70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dfbd2151_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142857d70

// @f4 0x142857d80
// <lambda_dfbd2151f6126094c5d77d44321a5299>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142857d90 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_dfbd2151(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142857d90

// @f4 0x142857dd0
// <lambda_7404c88be16f21bab3585c75ce667020>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142857de0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry142857de0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager142857de0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager142857de0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry142857de0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7404c88b_op_call(void* context, Entry142857de0** item)
{
    EntryManager142857de0* manager = DAT_1458cd0a0;
    Entry142857de0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_142857de0

// @f4 0x142857e20
// <lambda_7404c88be16f21bab3585c75ce667020>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142857e30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7404c88b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_142857e30

// @f4 0x142857eb0
// FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal *,int __cdecl(BSDeferredDecal::BSDFDecal *,BSDeferredDecal::BSDFDecal *),BSScrapArrayAllocator,BSDeferredDecal::BSDFDecal *>   bstarrayalg.inl:286
namespace f4m_142857ec0 {
class BSDeferredDecal { public: class BSDFDecal; };
class BSScrapArrayAllocator
{
public:
    void* m_scrapHeap;
    void* data;
    unsigned int capacity;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};
template<class T, class Compare, class Allocator, class Value>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>&, const Value&, Compare&);
// src: PC_PDB_2019 0x142857ec0
template<>
unsigned int FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal*, int(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*), BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal*>(const BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>& arArray, BSDeferredDecal::BSDFDecal* const& arValue, int(&arFunctor)(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*))
{
    unsigned int end = arArray.size;
    if (end)
    {
        unsigned int start = 0;
        --end;
        while (start != end)
        {
            unsigned int middle = start + ((end - start) >> 1);
            if (arFunctor(arValue, arArray[middle]) < 0)
            {
                if (middle <= start)
                    break;
                end = middle - 1;
            }
            else
                start = middle + 1;
        }
        if (arFunctor(arValue, arArray[start]) < 0)
            return start;
        if (start == arArray.size - 1)
            return ~0u;
        return start + 1;
}
    return ~0u;
}
}   // namespace f4m_142857ec0

// @f4 0x142857f60
// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>,BSTArrayHeapAllocator>::ForEach<<lambda_013b46da927b473b7e31c8b1de839da0> >   bstarray.h:700
namespace f4m_142857f70 {
struct Item;
struct Context;

uint32_t lambda_013b46da_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_013b46da_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_142857f70

// @f4 0x142857fd0
// NiNode::ForEachChild<<lambda_231906def1e4d9367dfb37bb6681ff56> >   ninode.inl:64
namespace f4m_142857fe0 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (NiBound)
class NiBound
{
public:
    float fCenter[3];
    float fRadius;
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    const NiBound& GetWorldBound() const { return kWorldBound; }

    char cUnknown000[0xb0];
    NiBound kWorldBound;    // b0
};

// src: PC_PDB_2019 (BSCullingGroup, reduced)
class BSCullingGroup
{
public:
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<T>, reduced)
template <class T>
class NiTObjectArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* __vftable;            // 00
    T* m_pBase;                 // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
    unsigned short m_usESize;   // 14
    unsigned short m_usGrowBy;  // 16
};

// The DrawWorld lambda: adds each child with its world bound to the captured culling group.
struct AddChildToCullingGroup
{
    BSCullingGroup* pCullingGroup;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        pCullingGroup->Add(apChild, apChild->GetWorldBound(), 0);
        return BSContainer::FER_CONTINUE;
    }
};

// src: PC_PDB_2019 (NiNode, reduced)
class NiNode : public NiAVObject
{
public:
    BSContainer::ForEachResult NiNode_ForEachChild(const AddChildToCullingGroup& aFunctor) const;

    char cUnknown0c0[0x120 - 0xc0];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: PC_PDB_2019 0x142857fe0
// NiNode::ForEachChild<lambda> (BSShader/DrawWorld.cpp), instantiated for the culling-group lambda.
BSContainer::ForEachResult NiNode::NiNode_ForEachChild(const AddChildToCullingGroup& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace f4m_142857fe0

// @f4 0x142858040
// NiNode::ForEachChild<<lambda_3fba93386795f4158f72158e1554a1eb> >   ninode.inl:64
namespace f4m_142858050 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1,
    kStop = 0
};
}

class NiBound
{
public:
    float Center[3];
    float fRadius;
};

class NiAVObject
{
public:
    uint64_t BaseObjectData[22];
    NiBound WorldBound;
    uint64_t TransformAndParentData[9];
    union
    {
        uint8_t ucFlagsLow;
        uint64_t uiFlags;
    };
};

class BSCullingGroup
{
public:
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
};

extern BSCullingGroup DrawWorld_kCullingGroup;
extern BSCullingGroup DrawWorld_kNonShadowCullingGroup;

class NiNodeChildArray
{
public:
    void* pVtable;
    NiAVObject** pBase;
    unsigned short usAllocSize;
    unsigned short usSize;
    unsigned short usFilledSize;
    unsigned short usGrowBy;
};

struct DrawWorldFilterFunctor
{
    const bool* pSkipSecondGroup;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if ((apChild->ucFlagsLow & 1) == 0)
        {
            unsigned char ucFlag = static_cast<unsigned char>(~(apChild->uiFlags >> 40));
            if (ucFlag & 1)
                DrawWorld_kCullingGroup.Add(apChild, apChild->WorldBound, 0);
            else if (!*pSkipSecondGroup)
                DrawWorld_kNonShadowCullingGroup.Add(apChild, apChild->WorldBound, 0);
        }
        return BSContainer::kContinue;
    }
};

class NiNode
{
public:
    uint64_t BaseAVObjectData[36];
    NiNodeChildArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;

    BSContainer::ForEachResult NiNode_ForEachChild_2(const DrawWorldFilterFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x142858050
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_2(const DrawWorldFilterFunctor& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < m_kChildren.usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.pBase[i];
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace f4m_142858050

// @f4 0x1428580e0
// NiNode::ForEachChild<<lambda_e531183cf5a275a93cf716eba281f0df> >   ninode.inl:64
namespace f4m_1428580f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_e531183cf5a275a93cf716eba281f0df_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_3(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// src: RTTI
class BSCullingGroup {
public:
    // BSCullingGroup::Add  // src: modding community (Buffout 4 PDB)
    void BSCullingGroup_Add(NiAVObject* object, NiBound& bound, uint32_t flags);
};

// _lambda_e531183cf5a275a93cf716eba281f0df_: adds each child to a culling group (its type has no name in C++).
struct AddToGroupE531183c {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        group->BSCullingGroup_Add(child, child->worldBound, 0);
        return BSContainer::kContinue;
    }

    BSCullingGroup* group;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_3<AddToGroupE531183c>(AddToGroupE531183c& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_1428580f0

// @f4 0x142858150
// ShadowSceneNode::ForEachDecal<<lambda_013b46da927b473b7e31c8b1de839da0> >   shadowscenenode.h:244
namespace f4m_142858160 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void BSTArray_ForEach(void* a, void* b);

class Manager {
public:
    uint8_t pad0[0x1d8];
    uint8_t data;
    uint8_t pad1d9[0x17];
    long lockWord;

    void ShadowSceneNode_ForEachDecal(void* value);
};

void Manager::ShadowSceneNode_ForEachDecal(void* value)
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
    BSTArray_ForEach(&data, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_142858160

// @f4 0x1428581e0
// SortedInsertLast<BSDeferredDecal::BSDFDecal *,int __cdecl(BSDeferredDecal::BSDFDecal *,BSDeferredDecal::BSDFDecal *),BSScrapArrayAllocator>   bstarrayalg.inl:355
namespace f4m_1428581f0 {
namespace BSDeferredDecal
{
    class BSDFDecal;
}

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue)
    {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }
    bool Insert(unsigned int auiIndex, const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, Functor& arFunctor);

template <class T, class Functor, class Allocator>
unsigned int SortedInsertLast(BSTArray<T, Allocator>& arArray, const T& arValue, Functor& arFunctor);

typedef int DecalCompare(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*);

// src: PC_PDB_2019 0x1428581f0
template <>
unsigned int SortedInsertLast<BSDeferredDecal::BSDFDecal*, DecalCompare, BSScrapArrayAllocator>(
    BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>& arArray, BSDeferredDecal::BSDFDecal* const& aValue,
    DecalCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal*, DecalCompare, BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal*>(arArray, aValue, arFunctor);
    if (uiIndex == (unsigned int)-1) {
        return arArray.Add(aValue);
    }
    arArray.Insert(uiIndex, aValue);
    return uiIndex;
}
}   // namespace f4m_1428581f0

// @f4 0x142858280
// BSVisit::TraverseScenegraphGeometries<<lambda_0c5e14d161c3425ef3ae8145bcc7f14c> >   bsnodevisitation.h:165
namespace f4m_142858290 {
// src: PC_PDB_2019 0x142858290
// BSVisit::TraverseScenegraphGeometries<lambda> (BSShader/DrawWorld.cpp): depth-first walk over a scene graph, calling
// the visitor on each geometry until it asks to stop.

class NiNode;
class BSGeometry;

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject) (slot 4 IsNode and slot 8 IsGeometry return this in NiNode and BSGeometry)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();

    char pad08[0xbc - 0x08];         // NiObjectNET data, transforms, bound centre: not used here
    float m_kWorldBoundRadius;       // bc NiBound m_kWorldBound.m_fRadius
    char padc0[0x108 - 0xc0];
    uint64_t m_uFlags;               // 108 NiTFlags<unsigned __int64, NiAVObject>
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    char pad120[0x120 - sizeof(NiAVObject)];   // NiNode data before the children, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The DrawWorld.cpp lambda this traversal was instantiated with: flags every geometry (bit 11) and gives it a
    // unit world-bound radius.
    struct DrawWorldGeometryFunctor
    {
        BSVisitControl operator()(BSGeometry* geometry) const
        {
            geometry->m_uFlags |= 0x800;
            geometry->m_kWorldBoundRadius = 1.0f;
            return kContinue;
        }
    };

    // src: modding community (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the functor on each geometry)
    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* object, const Functor& visitor)
    {
        BSVisitControl result = kContinue;
        if (object) {
            BSGeometry* geometry = object->IsGeometry();
            if (geometry) {
                result = visitor(geometry);
            } else {
                NiNode* node = object->IsNode();
                if (node) {
                    uint32_t count = node->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->children[i];
                        result = TraverseScenegraphGeometries(child, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<DrawWorldGeometryFunctor>(NiAVObject* object, const DrawWorldGeometryFunctor& visitor);
}
}   // namespace f4m_142858290

// @f4 0x142858430
// BSVisit::TraverseScenegraphGeometries<<lambda_a13b353f7d9ceb866cfdb1a8ac317256> >   bsnodevisitation.h:165
namespace f4m_142858440 {
extern float NiTransform_PlayerAdjust;
extern float DAT_145c08e34;
extern float DAT_145c08e38;

// The scene-graph objects this traversal walks.  The vtable slots used here are the
// geometry lookup (slot 8) and the node lookup (slot 4); the remaining slots keep
// their ordering so the lookups land on the same entries.
struct NiAVObject {
    virtual NiAVObject* CloneNode() = 0;
    virtual void UnusedVf1() = 0;
    virtual void UnusedVf2() = 0;
    virtual void UnusedVf3() = 0;
    virtual NiAVObject* GetNode() = 0;
    virtual void UnusedVf5() = 0;
    virtual void UnusedVf6() = 0;
    virtual void UnusedVf7() = 0;
    virtual NiAVObject* GetGeometry() = 0;

    char reserved0[0xa0 - 8];
    float worldTranslateX;
    float worldTranslateY;
    float worldTranslateZ;
    char reserved1[0x108 - 0xac];
    uint64_t flags;
    char reserved2[0x128 - 0x110];
    NiAVObject** children;
    char reserved3[0x132 - 0x130];
    uint16_t childCount;
};

namespace BSVisit {

enum BSVisitControl {
    VisitContinue = 0,
    VisitStop = 1
};

struct lambda_a13b353f7d9ceb866cfdb1a8ac317256 {
};

// src: PC_PDB_2019 0x142858440
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject,
                                            const lambda_a13b353f7d9ceb866cfdb1a8ac317256& visitor)
{
    BSVisitControl result = VisitContinue;
    if (apAVObject) {
        NiAVObject* geometry = apAVObject->GetGeometry();
        if (geometry) {
            // Clear the geometry's fade flag and nudge its world translation.
            geometry->flags &= 0xfffffffffffff7ffULL;
            float newZ = DAT_145c08e38 + geometry->worldTranslateZ;
            float newX = NiTransform_PlayerAdjust + geometry->worldTranslateX;
            float newY = DAT_145c08e34 + geometry->worldTranslateY;
            geometry->worldTranslateZ = newZ;
            geometry->worldTranslateX = newX;
            geometry->worldTranslateY = newY;
        } else {
            NiAVObject* node = apAVObject->GetNode();
            if (node) {
                uint32_t i = 0;
                uint32_t count = node->childCount;
                for (; i < count; ++i) {
                    if (result == VisitStop)
                        break;
                    NiAVObject** slot = node->children + i;
                    NiAVObject* child = *slot;
                    result = TraverseScenegraphGeometries(child, visitor);
                }
            }
        }
    }
    return result;
}

} // namespace BSVisit
}   // namespace f4m_142858440

// @f4 0x142858540
// BSVisit::TraverseScenegraphGeometries<<lambda_e46435fb520d3c865389dd4f908766f6> >   bsnodevisitation.h:165
namespace f4m_142858550 {
struct Point3_142858550 {
    float x, y, z;
    Point3_142858550 operator-(const Point3_142858550& p) const {
        Point3_142858550 r;
        r.x = x - p.x;
        r.y = y - p.y;
        r.z = z - p.z;
        return r;
    }
    Point3_142858550& operator-=(const Point3_142858550& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
};

extern Point3_142858550 NiTransform_PlayerAdjust;

struct Node_142858550;
struct Leaf_142858550;

class Object_142858550 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142858550* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142858550* AsLeaf();
};

struct Node_142858550 {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120;
    Object_142858550** children;
    uint16_t capacity;
    uint16_t count;
};

struct Leaf_142858550 {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098;
    Point3_142858550 translate;
};

int BSVisit_TraverseScenegraphGeometries_2(Object_142858550* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142858550* leaf = object->AsLeaf()) {
            leaf->translate = leaf->translate - NiTransform_PlayerAdjust;
        } else if (Node_142858550* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142858550* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142858550

// @f4 0x142858640
// BSVisit::TraverseScenegraphGeometries<<lambda_f68f0bc275c1b350f78baf816925f043> >   bsnodevisitation.h:165
namespace f4m_142858650 {
// BSVisit::TraverseScenegraphGeometries<<lambda_f68f0bc275c1b350f78baf816925f043> >
// src: PC_PDB_2019 0x142858650
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0xbc - 0x8];
    float fAlpha;              // +0xbc
    char pad0c0[0x108 - 0xc0];
    unsigned __int64 uiFlags;  // +0x108
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};


namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

struct Lambda_142858650
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        apGeometry->uiFlags |= 0x800;
        apGeometry->fAlpha = 1.0f;
        return BSVisit::kContinue;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<Lambda_142858650>(NiAVObject*, Lambda_142858650&);
}   // namespace f4m_142858650

// @f4 0x142858710
// BSScrapArray<BSDeferredDecal::BSDFDecal *>::BSScrapArray<BSDeferredDecal::BSDFDecal *>   bsscraparray.inl:35
namespace f4m_142858720 {
class BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSDeferredDecal::BSDFDecal*>: a BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>.
class BSDeferredDecal_BSDFDecalPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSDeferredDecal_BSDFDecalPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSDeferredDecal_BSDFDecalPtrScrapArray* BSDeferredDecal_BSDFDecalPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSDeferredDecal_BSDFDecal*));
    return this;
}
}   // namespace f4m_142858720

// @f4 0x142858780
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_142858790 {
class BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>
class BSDeferredDecal_BSDFDecalPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSDeferredDecal_BSDFDecalPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSDeferredDecal_BSDFDecalPtrScrapBSTArray* BSDeferredDecal_BSDFDecalPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSDeferredDecal_BSDFDecal*));
    return this;
}
}   // namespace f4m_142858790

// @f4 0x1428587f0
// BSTArray<NiBound const *,BSTArrayHeapAllocator>::BSTArray<NiBound const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142858800 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142858800

// @f4 0x142858810
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_142858820 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142858820

// @f4 0x142858860
// BSGeometryListCullingProcess::BSGeometryListCullingProcess   bsgeometrylistcullingprocess.h:55
namespace f4m_142858870 {
// src: PC_PDB_2019 0x142858870 (BSShader/DrawWorld.cpp)
// BSGeometryListCullingProcess::BSGeometryListCullingProcess: culling process that collects the visible geometry into
// a flat list with alpha groups.

class NiVisibleArray;
class NiAVObject;
class NiBound;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase) throw();                 // BSTArrayBase::BSTArrayBase

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray142858870
{
    HeapArray142858870()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BSCullingProcess, reduced)
class BSCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray* apVisibleSet) throw();
    virtual ~BSCullingProcess();

    char unk008[0x1A0 - 0x08];
};

// src: PC_PDB_2019 (BSGeometryListCullingProcess)
class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet);
    virtual ~BSGeometryListCullingProcess();

    void ClearCollectedGeometry() throw();

    HeapArray142858870<NiAVObject*> pObjectA;                 // +0x1A0
    HeapArray142858870<unsigned int> AlphaGroupStartIndexA;   // +0x1B8
    HeapArray142858870<unsigned int> AlphaGroupStopIndexA;    // +0x1D0
    HeapArray142858870<const NiBound*> AlphaGroupBoundA;      // +0x1E8
    HeapArray142858870<bool> AlphaGroupZPrePassA;             // +0x200
    const NiBound* pAlphaGroupBound;                          // +0x218
    int uiAlphaGroupIndex;                                    // +0x220
    bool bAlphaGroupZPrePass;                                 // +0x224
    bool bGroupingAlphas;                                     // +0x225
};

BSGeometryListCullingProcess::BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet)
    : BSCullingProcess(apVisibleSet),
      pAlphaGroupBound(0),
      uiAlphaGroupIndex(0),
      bAlphaGroupZPrePass(true),
      bGroupingAlphas(false)
{
    ClearCollectedGeometry();
}
}   // namespace f4m_142858870

// @f4 0x142858bb0
// BSScrapArray<BSDeferredDecal::BSDFDecal *>::~BSScrapArray<BSDeferredDecal::BSDFDecal *>
namespace f4m_142858bc0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142858bc0

// @f4 0x142858be0
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::~BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142858bf0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142858bf0

// @f4 0x142858c10
// BSTArray<NiBound const *,BSTArrayHeapAllocator>::~BSTArray<NiBound const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142858c20 {
struct NiBound;  // NiBound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiBoundPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142858c20

// @f4 0x142858c50
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_142858c60 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_3(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_142858c60

// @f4 0x142858ce0
// BSCullingGroup::operator delete   bscullingprocess.h:192
namespace f4m_142858cf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSCullingGroup_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_142858cf0

// @f4 0x142858d20
// NiPointer<BSShadowFrustumLight>::operator=   nismartpointer.h:155
namespace f4m_142858d30 {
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
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_142858d30

// @f4 0x142858da0
// BSTArray<BSShadowLight::ShadowMapData,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_142858db0 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideF0(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xf0;
}
}   // namespace f4m_142858db0

// @f4 0x142858db0
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[]   bstarray.inl:462
namespace f4m_142858dc0 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0Stride170(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0x170;
}
}   // namespace f4m_142858dc0

// @f4 0x142858dc0
// NiPointer<BSShadowFrustumLight>::operator BSShadowFrustumLight *   nismartpointer.h:125
namespace f4m_142858dd0 {
struct UnkObject {
    void* unk00;
};

void* NiPointer_op_convert(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858dd0

// @f4 0x142858dd0
// NiPointer<BSShadowFrustumLight>::operator->   nismartpointer.h:137
namespace f4m_142858de0 {
struct UnkObject {
    void* unk00;
};

void* NiPointer_op_arrow(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858de0

// @f4 0x142858de0
// BSTArrayConstIterator<NiPointer<NiAVObject> >::operator*   bstarray.inl:1602
namespace f4m_142858df0 {
struct UnkObject {
    void* unk00;
};

void* BSTArrayConstIterator_op_times(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858df0

// @f4 0x142858df0
// BSTArrayIterator<BSCullingGroup>::operator*   bstarray.inl:1707
namespace f4m_142858e00 {
struct UnkObject {
    void* unk00;
};

void* BSTArrayIterator_op_times(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858e00

// @f4 0x142858e00
// BSTArrayConstIterator<NiPointer<NiAVObject> >::operator++   bstarray.inl:1627
namespace f4m_142858e10 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_142858e10

// @f4 0x142858e10
// BSTArrayIterator<BSCullingGroup>::operator++   bstarray.inl:1729
namespace f4m_142858e20 {
struct Object_142858e20
{
    Object_142858e20& BSTArrayIterator_op_increment();

    uint64_t value; // 0x00
};

// Advances the value by 0x170 and returns the object.
Object_142858e20& Object_142858e20::BSTArrayIterator_op_increment()
{
    value += 0x170;
    return *this;
}
}   // namespace f4m_142858e20

// @f4 0x142858e20
// NiPointer<BSShadowFrustumLight>::`vector deleting destructor'
namespace f4m_142858e30 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_vector_deleting_destructor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_142858e30

// @f4 0x142858fa0
// BSGeometryListCullingProcess::`scalar deleting destructor'
namespace f4m_142858fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGeometryListCullingProcess_dtor(void*, int);

void* BSGeometryListCullingProcess_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSGeometryListCullingProcess_dtor(apArg1, apArg2);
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
}   // namespace f4m_142858fb0

// @f4 0x142859000
// BSImagespaceShaderCopyParam::`scalar deleting destructor'
namespace f4m_142859010 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ImageSpaceEffectParam, vtable slot 0 is its scalar deleting destructor)
class ImageSpaceEffectParam
{
public:
	virtual ~ImageSpaceEffectParam() {}

	void* BSImagespaceShaderCopyParam_scalar_deleting_destructor(unsigned int flags);
};

void* ImageSpaceEffectParam::BSImagespaceShaderCopyParam_scalar_deleting_destructor(unsigned int flags)
{
	this->ImageSpaceEffectParam::~ImageSpaceEffectParam();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142859010

// @f4 0x142859060
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_142859070 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_142859070

// @f4 0x1428590c0
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:616
namespace f4m_1428590d0 {
extern const void* const DAT_142c6b140[];
extern void BSTArray_ConstructDefaultItems(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultAlignedEntryOfSize170(uint8_t* fields) {
    const void* callback[] = {DAT_142c6b140, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x170);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_1428590d0

// @f4 0x142859120
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142859130 {
struct BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>
struct BSDeferredDecal_BSDFDecalPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDeferredDecal_BSDFDecalPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSDeferredDecal_BSDFDecal*));
}
}   // namespace f4m_142859130

// @f4 0x142859160
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142859170 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize170(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x170);
}
}   // namespace f4m_142859170

// @f4 0x1428591f0
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142859200 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142859200

// @f4 0x142859220
// BSTArray<NiBound const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142859230 {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiBoundPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142859230

// @f4 0x142859250
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_142859260 {
struct BigElement;
void BSCullingGroup_Cleanup(BigElement* element, bool first, bool second);
void BSTObjectArena_dtor(void* member);
void BSTObjectArena_dtor_2(void* member);

struct BigElementArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BigElementArray* array);

// Destroys one 0x170-byte element: its own cleanup, then its members from last to first.
inline void DestroyElement(char* element) {
    BSCullingGroup_Cleanup(reinterpret_cast<BigElement*>(element), true, true);
    BSTObjectArena_dtor(element + 0x118);
    BSTObjectArena_dtor(element + 0xD8);
    BSTObjectArena_dtor(element + 0x98);
    BSTObjectArena_dtor_2(element + 0x60);
}

// Destroys every element; frees the block too when release is set.
void BSTArray_Clear(BigElementArray* array, bool release) {
    char* element = static_cast<char*>(array->data);
    if (element) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i) {
            DestroyElement(element);
            element += 0x170;
        }
        if (release) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_142859260

// @f4 0x142859310
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142859320 {
struct Sub_142859320 {
    uint64_t f00;
    uint64_t* f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    uint32_t unk34;

    Sub_142859320() : f00(0), f08(&f00), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};

struct Elem_142859320 {
    uint64_t unk00[12];
    Sub_142859320 s0;
    Sub_142859320 s1;
    uint64_t fd0;
    Sub_142859320 s2;
    uint64_t f110;
    Sub_142859320 s3;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint16_t f168;
    uint8_t f16a;
    uint8_t unk16b[5];

    Elem_142859320() : fd0(0), f110(0), f150(0), f158(0), f160(0), f168(0), f16a(0) {}
};

struct Arr_142859320 {
    Elem_142859320* data;
};

void BSTArray_ConstructDefaultItems(Arr_142859320* arr, uint32_t start, uint32_t count) {
    Elem_142859320* p = arr->data + start;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            new (p) Elem_142859320();
        }
    }
}
}   // namespace f4m_142859320

// @f4 0x142859420
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142859430 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_142859430

// @f4 0x142859430
// BSTArray<NiBound const *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142859440 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_142859440

// @f4 0x142859440
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_142859450 {
template<unsigned Alignment>
struct BSTAlignedHeapArrayAllocator {
    struct Allocator {
        void* data;
        unsigned capacity;
    };
};

struct CullingQueueState {
    void* firstBlock;
    void** nextBlockLink;
    void* lastBlock;
    void* writeCursor;
    void* writeEnd;
    void* readCursor;
    unsigned count;
};

struct SmallRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor_2() throw();
    ~SmallRecordQueue() { BSTObjectArena_dtor_2(); }
};

struct LargeRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor() throw();
    ~LargeRecordQueue() { BSTObjectArena_dtor(); }
};

struct CullingBatch {
    LargeRecordQueue queue;
    void* current;
};

class BSCullingGroup {
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    void* firstPending;
    void* lastPending;
    unsigned short state;
    bool active;
    void BSCullingGroup_Cleanup(bool clearPrimary, bool clearSecondary) throw();
public:
    ~BSCullingGroup() { BSCullingGroup_Cleanup(true, true); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142859450
void BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSCullingGroup* next = static_cast<BSCullingGroup*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSCullingGroup();
}
}   // namespace f4m_142859450

// @f4 0x142859500
// BSGeometryListCullingProcess::GetRTTI   bsgeometrylistcullingprocess.h:48
namespace f4m_142859510 {
extern char BSGeometryListCullingProcess_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSGeometryListCullingProcess_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSGeometryListCullingProcess_GetRTTI() const
{
    return &BSGeometryListCullingProcess_ms_RTTI;
}
}   // namespace f4m_142859510

// @f4 0x142859510
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142859520 {
class PointerScrapArray_142859520 : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count pointers.
void PointerScrapArray_142859520::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, sizeof(void*));
}
}   // namespace f4m_142859520

// @f4 0x142859550
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_142859560 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_142859560

// @f4 0x1428595d0
// BSTArray<BSDeferredDecal::BSDFDecal *,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1428595e0 {
struct Array_1428595e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

uint32_t BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Adds count uninitialized 8-byte items to the scrap-heap array (BSTArrayBase_InsertUninitialized).
uint32_t BSTArray_InsertUninitialized(Array_1428595e0* array, uint32_t count)
{
    uint32_t capacity = array->allocator.capacity;
    void* data = array->allocator.data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    return BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, count, 8);
}
}   // namespace f4m_1428595e0

// @f4 0x142859780
// BSImagespaceShaderLensFlare::QueueLight   bsimagespaceshaderlensflare.h:195
namespace f4m_142859790 {
// When the global switch (DAT_1438c7b28) is on, appends the object to the global NiPointer array (taking a
// reference). Real name unknown.

class NiRefObject142859790
{
public:
    virtual ~NiRefObject142859790();

    volatile long m_uiRefCount;   // 08
};

template <class T>
struct NiPointer142859790
{
    NiPointer142859790(T* object) : m_pObject(object)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

typedef NiPointer142859790<NiRefObject142859790> ObjectPtr142859790;

struct ObjectPtrArray142859790 : BSTArrayHeapAllocator, BSTArrayBase
{
    void push_back(NiRefObject142859790* object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(ObjectPtr142859790));
        if (index != 0xffffffff)
            ::new ((void*)&((ObjectPtr142859790*)data)[index]) ObjectPtr142859790(object);
    }
};

extern bool DAT_1438c7b28;                       // switch
extern ObjectPtrArray142859790 BSImagespaceShaderLensFlare_SceneLights;    // registered objects

void BSImagespaceShaderLensFlare_QueueLight(NiRefObject142859790* object)
{
    if (DAT_1438c7b28)
        BSImagespaceShaderLensFlare_SceneLights.push_back(object);
}
}   // namespace f4m_142859790

// @f4 0x142859890
// DrawWorld::ComputeShaderDecalsInput::Set   drawworld.cpp:2155
namespace f4m_1428598a0 {
// src: PC_PDB_2019 0x1428598a0

struct NiPoint3 {
	float x;
	float y;
	float z;

	NiPoint3& operator=(const NiPoint3& o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
};

struct NiPoint3A : NiPoint3 {
	float pad;
};

struct NiPoint4 {
	float x;
	float y;
	float z;
	float w;

	NiPoint4& operator=(const NiPoint4& o)
	{
		float l_x = o.x;
		float l_w = o.w;
		float l_z = o.z;
		float l_y = o.y;
		x = l_x;
		y = l_y;
		z = l_z;
		w = l_w;
		return *this;
	}
};

struct NiMatrix3 {
	NiPoint4 m_pEntry[3];

};

struct NiTransform {
	NiMatrix3 m_Rotate;
	NiPoint3 m_Translate;
	float m_fScale;

};

struct NiRefObject {
	const void* vfptr;
	unsigned int m_uiRefCount;
	unsigned int unk0c;
};

struct NiObjectNET : NiRefObject {
	const void* m_kName;
	void* m_spControllers;
	void* pExtra;
};

struct NiAVObject : NiObjectNET {
	void* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
};

struct ResourceEntry {
	unsigned int NameID0;
	unsigned int NameID1;
	unsigned int NameID2;
	unsigned int Ctrl;
};

struct TextureHandle {
	ResourceEntry* pEntry;
};

namespace BSDeferredDecal {

struct BSDFDecal : NiRefObject {
	TextureHandle hTextureHandles[10];
	NiAVObject* spDynamicObject;
	void* pMultibound;
	NiMatrix3 kProjection;
	NiPoint3A kOrigin;
	float fDecalWidth;
	float fDecalHeight;
	float fDecalDepth;
	float fParallaxOcclusionScale;
	float fAlpha;
	unsigned short uiStencilRef;
	unsigned char ucSubTex;
	unsigned char maxParralaxOcclusionSteps;
	bool bMultiplicative;
	bool bUseGBufferNormals;
	bool bIsFirstInstance;
	bool bIntersectFrustrum;
	bool bParallaxOcclusionShadows;
};

}

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern NiTransform NiTransform_IDENTITY;
extern NiPoint3 DrawWorld_GetWorldLightDirForDecal(const BSDeferredDecal::BSDFDecal* decal);

namespace DrawWorld {

struct ComputeShaderDecalsInput {
	NiTransform kObjXform;
	NiMatrix3 kProjection;
	NiPoint3 kOrigin;
	float fDecalWidth;
	float fDecalHeight;
	float fDecalDepth;
	float fAlpha;
	unsigned int uiStencilRef;
	unsigned int uiSubTex;
	NiPoint3 kWorldLightDir;

	void Set(const BSDeferredDecal::BSDFDecal* __restrict apDecalToCopy, bool aFindLightDir);
};

void ComputeShaderDecalsInput::Set(const BSDeferredDecal::BSDFDecal* __restrict apDecalToCopy, bool aFindLightDir)
{
	unsigned short stencil = apDecalToCopy->uiStencilRef;
	const NiTransform* world = stencil ? &apDecalToCopy->spDynamicObject->m_kWorld : &NiTransform_IDENTITY;
	kObjXform = *world;
	kProjection = apDecalToCopy->kProjection;
	kOrigin = apDecalToCopy->kOrigin;
	fDecalWidth = apDecalToCopy->fDecalWidth;
	fDecalHeight = apDecalToCopy->fDecalHeight;
	fDecalDepth = apDecalToCopy->fDecalDepth;
	fAlpha = apDecalToCopy->fAlpha;
	uiStencilRef = stencil;
	uiSubTex = apDecalToCopy->ucSubTex;

	const ResourceEntry* entry = apDecalToCopy->hTextureHandles[3].pEntry;
	if (entry) {
		unsigned int state = entry->Ctrl & 0x70000000;
		if ((state == 0x30000000 || state == 0x40000000) && apDecalToCopy->bParallaxOcclusionShadows && aFindLightDir) {
			kWorldLightDir = DrawWorld_GetWorldLightDirForDecal(apDecalToCopy);
			return;
		}
	}
	kWorldLightDir.x = NiPoint3_ZERO;
	kWorldLightDir.y = DAT_145c08da4;
	kWorldLightDir.z = DAT_145c08da8;
}

}
}   // namespace f4m_1428598a0

// @f4 0x142859a90
// BSTArray<BSCullingGroup,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142859aa0 {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6b140[];

uint64_t BSTArray_SetAllocSize(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6b140);
    const uint64_t callResult1 = BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, static_cast<uint32_t>(arg2), 0x170);
    return callResult1;
}
}   // namespace f4m_142859aa0

// @f4 0x142859ad0
// BSGraphics::Renderer::SetCSTexture   bsgraphicsrenderer.inl:1049
namespace f4m_142859ae0 {
// A texture: the GPU resource first, its address mode byte at +0x3c.  src: reasoned name
struct Texture {
    void* resource;
    char unknown008[0x34];
    uint8_t addressMode;
};

// The renderer's cached pipeline state (the part for one shader stage).  src: reasoned name
struct RendererState {
    char unknown000[0x1c];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown024[0x4fc];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

// src: reasoned name
struct Renderer142859ae0 {
    void BSGraphics_Renderer_SetCSTexture(uint32_t slot, Texture* texture);
};

// Binds a texture to a slot, marking the slot dirty when the resource or address mode changes.
void Renderer142859ae0::BSGraphics_Renderer_SetCSTexture(uint32_t slot, Texture* texture)
{
    void* resource = texture ? texture->resource : nullptr;
    RendererContext* context = BSGraphics_pCurContext;
    RendererState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->textures[slot] != resource) {
        state->textures[slot] = resource;
        uint32_t bit = 1 << slot;
        state->dirtyTextures |= bit;
        if (texture) {
            uint32_t mode = texture->addressMode;
            if (state->addressModes[slot] != mode) {
                state->addressModes[slot] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace f4m_142859ae0

// @f4 0x142859b50
// BSCullingGroup::SetCompoundFrustum   bscullingprocess.h:220
namespace f4m_142859b60 {
struct CullingContext;
struct CullingWork {
    unsigned char frustumAndVisibility[0x3a60];
    CullingContext* context;
    unsigned count;
    unsigned workFlags;
};

template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    struct Iterator {
        T* item;
        Block* block;
        Iterator(const Iterator& source) : item(source.item), block(source.block) {}
        Iterator(T* value, Block* owner) : item(value), block(owner) {}
        Iterator& operator++() {
            ++item;
            if (item >= block->items + Capacity) {
                block = block->next;
                if (block)
                    item = block->items;
            }
            return *this;
        }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }
    };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    Iterator end() const {
        T* value = write;
        if (last && value >= last->items + Capacity && last->next)
            value = last->next->items;
        return Iterator(value, 0);
    }
    Iterator begin() const {
        return read == write ? end() : Iterator(first ? read : 0, first);
    }
};

struct WorkList {
    BlockQueue<CullingWork, 1> work;
    unsigned __int64 total;
};
struct CullingQueues {
    unsigned char state[0x60];
    BlockQueue<WorkList, 16> batches;
    WorkList lists[3];
    CullingContext* context;

    void BSCullingGroup_SetCompoundFrustum(CullingContext* newContext);
};
void CullingQueues::BSCullingGroup_SetCompoundFrustum(CullingContext* newContext) {
    context = newContext;
    for (CullingWork& item : lists[0].work)
        item.context = context;
    for (CullingWork& item : lists[1].work)
        item.context = context;
    for (WorkList& batch : batches)
        for (CullingWork& item : batch.work)
            item.context = context;
    for (CullingWork& item : lists[2].work)
        item.context = context;
}
}   // namespace f4m_142859b60

// @f4 0x142b4bfc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142b4bfd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bfd0

// @f4 0x142b4bfd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bfe0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b4bfe0

// @f4 0x142b4bfe0
// DrawWorld::`dynamic initializer for 'Additional1stPersonGeom''   drawworld.cpp:322
namespace f4m_142b4bff0 {
extern unsigned char DrawWorld_Additional1stPersonGeom[];
extern unsigned char DAT_1467239d8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void DrawWorld_destroy_Additional1stPersonGeom();

void DrawWorld_init_Additional1stPersonGeom()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_Additional1stPersonGeom);
    BSTArrayBase_ctor(DAT_1467239d8);
    atexit_f(DrawWorld_destroy_Additional1stPersonGeom);
}
}   // namespace f4m_142b4bff0

// @f4 0x142b4c250
// DrawWorld::`dynamic initializer for 'decalBufferManager''   drawworld.cpp:310
namespace f4m_142b4c260 {
struct GlobalObject;
extern GlobalObject DrawWorld_decalBufferManager;
void BSDecalStructuredBufferManager_ctor(GlobalObject* object);
void DrawWorld_destroy_decalBufferManager();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int DrawWorld_init_decalBufferManager()
{
    BSDecalStructuredBufferManager_ctor(&DrawWorld_decalBufferManager);
    return atexit_f(DrawWorld_destroy_decalBufferManager);
}
}   // namespace f4m_142b4c260

// @f4 0x142b4c400
// DrawWorld::`dynamic initializer for 'k1stPersonCameraLocation''   drawworld.cpp:219
namespace f4m_142b4c410 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DrawWorld_k1stPersonCameraLocation;
extern float DAT_1467232e4;
extern float DAT_1467232e8;

void DrawWorld_init_k1stPersonCameraLocation()
{
    DrawWorld_k1stPersonCameraLocation = NiPoint3_ZERO;
    DAT_1467232e4 = DAT_145c08da4;
    DAT_1467232e8 = DAT_145c08da8;
}
}   // namespace f4m_142b4c410

// @f4 0x142b4c440
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''   drawworld.cpp:314
namespace f4m_142b4c450 {
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c450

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

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_k1stPersonCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_f(void(__cdecl* pfn)(void));    // atexit
extern "C" void DrawWorld_destroy_k1stPersonCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void InitializerForK1stPersonCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_k1stPersonCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_f(DrawWorld_destroy_k1stPersonCullingGroup);
    }
}
}   // namespace f4m_142b4c450

// @f4 0x142b4c560
// DrawWorld::`dynamic initializer for 'kAccumNonShadowA''   drawworld.cpp:320
namespace f4m_142b4c570 {
extern unsigned char DrawWorld_kAccumNonShadowA[];
extern unsigned char DAT_1467239c0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void DrawWorld_destroy_kAccumNonShadowA();

void DrawWorld_init_kAccumNonShadowA()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_kAccumNonShadowA);
    BSTArrayBase_ctor(DAT_1467239c0);
    atexit_f(DrawWorld_destroy_kAccumNonShadowA);
}
}   // namespace f4m_142b4c570

// @f4 0x142b4c590
// DrawWorld::`dynamic initializer for 'kAccumOneA''   drawworld.cpp:318
namespace f4m_142b4c5a0 {
extern unsigned char DrawWorld_kAccumOneA[];
extern unsigned char DAT_146723990[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void DrawWorld_destroy_kAccumOneA();

void DrawWorld_init_kAccumOneA()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_kAccumOneA);
    BSTArrayBase_ctor(DAT_146723990);
    atexit_f(DrawWorld_destroy_kAccumOneA);
}
}   // namespace f4m_142b4c5a0

// @f4 0x142b4c5c0
// DrawWorld::`dynamic initializer for 'kAccumTwoA''   drawworld.cpp:319
namespace f4m_142b4c5d0 {
extern unsigned char DrawWorld_kAccumTwoA[];
extern unsigned char DAT_1467239a8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void DrawWorld_destroy_kAccumTwoA();

void DrawWorld_init_kAccumTwoA()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_kAccumTwoA);
    BSTArrayBase_ctor(DAT_1467239a8);
    atexit_f(DrawWorld_destroy_kAccumTwoA);
}
}   // namespace f4m_142b4c5d0

// @f4 0x142b4c5f0
// DrawWorld::`dynamic initializer for 'kCullingGroup''   drawworld.cpp:312
namespace f4m_142b4c600 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c600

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

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_kCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_f(void(__cdecl* pfn)(void));    // atexit
extern "C" void DrawWorld_destroy_kCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void DrawWorld_init_kCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_kCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_f(DrawWorld_destroy_kCullingGroup);
    }
}
}   // namespace f4m_142b4c600

// @f4 0x142b4c710
// DrawWorld::`dynamic initializer for 'kNonShadowCullingGroup''   drawworld.cpp:313
namespace f4m_142b4c720 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c720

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

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_kNonShadowCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_f(void(__cdecl* pfn)(void));    // atexit
extern "C" void DrawWorld_destroy_kNonShadowCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void DrawWorld_init_kNonShadowCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_kNonShadowCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_f(DrawWorld_destroy_kNonShadowCullingGroup);
    }
}
}   // namespace f4m_142b4c720

// @f4 0x142b4c830
// DrawWorld::`dynamic initializer for 'kRoomAndPortalGroups''   drawworld.cpp:316
namespace f4m_142b4c840 {
extern unsigned char DrawWorld_kRoomAndPortalGroups[];
extern unsigned char DAT_1467233b8[];
void BSTArrayBase_ctor(void*);
void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
void atexit_f(void (*)());
void DrawWorld_destroy_kRoomAndPortalGroups();

void DrawWorld_init_kRoomAndPortalGroups()
{
    BSTAlignedHeapArrayAllocatorBase_ctor(DrawWorld_kRoomAndPortalGroups);
    BSTArrayBase_ctor(DAT_1467233b8);
    atexit_f(DrawWorld_destroy_kRoomAndPortalGroups);
}
}   // namespace f4m_142b4c840

// @f4 0x142b4c860
// DrawWorld::`dynamic initializer for 'kUmbraCullingGroup''   drawworld.cpp:315
namespace f4m_142b4c870 {
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c450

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

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DrawWorld_kUmbraCullingGroup;

extern "C" void DirectX_XMFLOAT4A_ctor(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void atexit_f(void(__cdecl* pfn)(void));    // atexit
extern "C" void DrawWorld_destroy_kUmbraCullingGroup();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void DrawWorld_init_kUmbraCullingGroup()
    {
        BSCullingGroup& group = DrawWorld_kUmbraCullingGroup;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; 0 <= remaining; --remaining)
        {
            DirectX_XMFLOAT4A_ctor(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        (&group.kP2GeomCuller.ppTail)[0] = &group.kP2GeomCuller.pHead;
        (&group.kP2GeomCuller.pCurr)[0] = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        atexit_f(DrawWorld_destroy_kUmbraCullingGroup);
    }
}
}   // namespace f4m_142b4c870

// @f4 0x142b4c980
// DrawWorld::`dynamic initializer for 'sp1stPersonCamera''   drawworld.cpp:235
namespace f4m_142b4c990 {
void atexit_f(void (*)());
void DrawWorld_destroy_sp1stPersonCamera();

void DrawWorld_init_sp1stPersonCamera()
{
    atexit_f(DrawWorld_destroy_sp1stPersonCamera);
}
}   // namespace f4m_142b4c990

// @f4 0x142b4c990
// DrawWorld::`dynamic initializer for 'spCombatDebugAccum''   drawworld.cpp:304
namespace f4m_142b4c9a0 {
void atexit_f(void (*)());
void DrawWorld_destroy_spCombatDebugAccum();

void DrawWorld_init_spCombatDebugAccum()
{
    atexit_f(DrawWorld_destroy_spCombatDebugAccum);
}
}   // namespace f4m_142b4c9a0

// @f4 0x142b4c9a0
// DrawWorld::`dynamic initializer for 'spDraw1stPersonAccum''   drawworld.cpp:302
namespace f4m_142b4c9b0 {
void atexit_f(void (*)());
void DrawWorld_destroy_spDraw1stPersonAccum();

void DrawWorld_init_spDraw1stPersonAccum()
{
    atexit_f(DrawWorld_destroy_spDraw1stPersonAccum);
}
}   // namespace f4m_142b4c9b0

// @f4 0x142b4c9b0
// DrawWorld::`dynamic initializer for 'spDrawWorldAccum''   drawworld.cpp:301
namespace f4m_142b4c9c0 {
void atexit_f(void (*)());
void DrawWorld_destroy_spDrawWorldAccum();

void DrawWorld_init_spDrawWorldAccum()
{
    atexit_f(DrawWorld_destroy_spDrawWorldAccum);
}
}   // namespace f4m_142b4c9c0

// @f4 0x142b4c9c0
// DrawWorld::`dynamic initializer for 'spLookAtDebugAccum''   drawworld.cpp:305
namespace f4m_142b4c9d0 {
void atexit_f(void (*)());
void DrawWorld_destroy_spLookAtDebugAccum();

void DrawWorld_init_spLookAtDebugAccum()
{
    atexit_f(DrawWorld_destroy_spLookAtDebugAccum);
}
}   // namespace f4m_142b4c9d0

// @f4 0x142b4c9d0
// DrawWorld::`dynamic initializer for 'spPathingDebugAccum''   drawworld.cpp:303
namespace f4m_142b4c9e0 {
void atexit_f(void (*)());
void DrawWorld_destroy_spPathingDebugAccum();

void DrawWorld_init_spPathingDebugAccum()
{
    atexit_f(DrawWorld_destroy_spPathingDebugAccum);
}
}   // namespace f4m_142b4c9e0

// @f4 0x142b4c9e0
// DrawWorld::`dynamic initializer for 'spScreenSplatterAccum''   drawworld.cpp:306
namespace f4m_142b4c9f0 {
void atexit_f(void (*)());
void DrawWorld_destroy_spScreenSplatterAccum();

void DrawWorld_init_spScreenSplatterAccum()
{
    atexit_f(DrawWorld_destroy_spScreenSplatterAccum);
}
}   // namespace f4m_142b4c9f0

// @f4 0x142b4c9f0
// DrawWorld::`dynamic initializer for 'spUnitBox''   drawworld.cpp:232
namespace f4m_142b4ca00 {
void atexit_f(void (*)());
void DrawWorld_destroy_spUnitBox();

void DrawWorld_init_spUnitBox()
{
    atexit_f(DrawWorld_destroy_spUnitBox);
}
}   // namespace f4m_142b4ca00

// @f4 0x142c09590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142c095a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c095a0

// @f4 0x142c095a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c095b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c095b0

// @f4 0x142c095b0
// DrawWorld::`dynamic atexit destructor for 'Additional1stPersonGeom''
namespace f4m_142c095c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1467239d8;
extern void* DrawWorld_Additional1stPersonGeom;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void DrawWorld_destroy_Additional1stPersonGeom()
{
    Object* value7 = (Object*)DrawWorld_Additional1stPersonGeom;
    if (DrawWorld_Additional1stPersonGeom != 0)
    {
        Object* value6 = (Object*)DrawWorld_Additional1stPersonGeom;
        if (DAT_1467239d8 != 0)
        {
            void* value = DrawWorld_Additional1stPersonGeom;
            int value2 = DAT_1467239d8;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_Additional1stPersonGeom);
        DAT_1467239d8 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_1467239d8);
    BSTArrayHeapAllocator_dtor(&DrawWorld_Additional1stPersonGeom);
}
}   // namespace f4m_142c095c0

// @f4 0x142c097b0
// DrawWorld::`dynamic atexit destructor for 'decalBufferManager''
namespace f4m_142c097c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DrawWorld_decalBufferManager;
void BSDecalStructuredBufferManager_dtor(void *object);

void DrawWorld_destroy_decalBufferManager() { BSDecalStructuredBufferManager_dtor(&DrawWorld_decalBufferManager); }
}   // namespace f4m_142c097c0

// @f4 0x142c098c0
// DrawWorld::`dynamic atexit destructor for 'k1stPersonCullingGroup''
namespace f4m_142c098d0 {
extern unsigned char DrawWorld_k1stPersonCullingGroup[];
extern unsigned char DAT_146723700[];
extern unsigned char DAT_146723738[];
extern unsigned char DAT_146723778[];
extern unsigned char DAT_1467237b8[];

void BSTObjectArena_dtor_2(void*);
void BSTObjectArena_dtor(void*);
void BSCullingGroup_Cleanup(void*, bool, bool);

void DrawWorld_destroy_k1stPersonCullingGroup()
{
    BSCullingGroup_Cleanup(DrawWorld_k1stPersonCullingGroup, true, true);
    BSTObjectArena_dtor(DAT_1467237b8);
    BSTObjectArena_dtor(DAT_146723778);
    BSTObjectArena_dtor(DAT_146723738);
    BSTObjectArena_dtor_2(DAT_146723700);
}
}   // namespace f4m_142c098d0

// @f4 0x142c09910
// DrawWorld::`dynamic atexit destructor for 'kAccumNonShadowA''
namespace f4m_142c09920 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1467239c0;
extern void* DrawWorld_kAccumNonShadowA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void DrawWorld_destroy_kAccumNonShadowA()
{
    Object* value7 = (Object*)DrawWorld_kAccumNonShadowA;
    if (DrawWorld_kAccumNonShadowA != 0)
    {
        Object* value6 = (Object*)DrawWorld_kAccumNonShadowA;
        if (DAT_1467239c0 != 0)
        {
            void* value = DrawWorld_kAccumNonShadowA;
            int value2 = DAT_1467239c0;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_kAccumNonShadowA);
        DAT_1467239c0 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_1467239c0);
    BSTArrayHeapAllocator_dtor(&DrawWorld_kAccumNonShadowA);
}
}   // namespace f4m_142c09920

// @f4 0x142c09990
// DrawWorld::`dynamic atexit destructor for 'kAccumOneA''
namespace f4m_142c099a0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_146723990;
extern void* DrawWorld_kAccumOneA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void DrawWorld_destroy_kAccumOneA()
{
    Object* value7 = (Object*)DrawWorld_kAccumOneA;
    if (DrawWorld_kAccumOneA != 0)
    {
        Object* value6 = (Object*)DrawWorld_kAccumOneA;
        if (DAT_146723990 != 0)
        {
            void* value = DrawWorld_kAccumOneA;
            int value2 = DAT_146723990;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_kAccumOneA);
        DAT_146723990 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_146723990);
    BSTArrayHeapAllocator_dtor(&DrawWorld_kAccumOneA);
}
}   // namespace f4m_142c099a0

// @f4 0x142c09a10
// DrawWorld::`dynamic atexit destructor for 'kAccumTwoA''
namespace f4m_142c09a20 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1467239a8;
extern void* DrawWorld_kAccumTwoA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void DrawWorld_destroy_kAccumTwoA()
{
    Object* value7 = (Object*)DrawWorld_kAccumTwoA;
    if (DrawWorld_kAccumTwoA != 0)
    {
        Object* value6 = (Object*)DrawWorld_kAccumTwoA;
        if (DAT_1467239a8 != 0)
        {
            void* value = DrawWorld_kAccumTwoA;
            int value2 = DAT_1467239a8;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_kAccumTwoA);
        DAT_1467239a8 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_1467239a8);
    BSTArrayHeapAllocator_dtor(&DrawWorld_kAccumTwoA);
}
}   // namespace f4m_142c09a20

// @f4 0x142c09a90
// DrawWorld::`dynamic atexit destructor for 'kCullingGroup''
namespace f4m_142c09aa0 {
extern unsigned char DrawWorld_kCullingGroup[];
extern unsigned char DAT_146723420[];
extern unsigned char DAT_146723458[];
extern unsigned char DAT_146723498[];
extern unsigned char DAT_1467234d8[];

void BSTObjectArena_dtor_2(void*);
void BSTObjectArena_dtor(void*);
void BSCullingGroup_Cleanup(void*, bool, bool);

void DrawWorld_destroy_kCullingGroup()
{
    BSCullingGroup_Cleanup(DrawWorld_kCullingGroup, true, true);
    BSTObjectArena_dtor(DAT_1467234d8);
    BSTObjectArena_dtor(DAT_146723498);
    BSTObjectArena_dtor(DAT_146723458);
    BSTObjectArena_dtor_2(DAT_146723420);
}
}   // namespace f4m_142c09aa0

// @f4 0x142c09ae0
// DrawWorld::`dynamic atexit destructor for 'kNonShadowCullingGroup''
namespace f4m_142c09af0 {
extern unsigned char DrawWorld_kNonShadowCullingGroup[];
extern unsigned char DAT_146723590[];
extern unsigned char DAT_1467235c8[];
extern unsigned char DAT_146723608[];
extern unsigned char DAT_146723648[];

void BSTObjectArena_dtor_2(void*);
void BSTObjectArena_dtor(void*);
void BSCullingGroup_Cleanup(void*, bool, bool);

void DrawWorld_destroy_kNonShadowCullingGroup()
{
    BSCullingGroup_Cleanup(DrawWorld_kNonShadowCullingGroup, true, true);
    BSTObjectArena_dtor(DAT_146723648);
    BSTObjectArena_dtor(DAT_146723608);
    BSTObjectArena_dtor(DAT_1467235c8);
    BSTObjectArena_dtor_2(DAT_146723590);
}
}   // namespace f4m_142c09af0

// @f4 0x142c09b30
// DrawWorld::`dynamic atexit destructor for 'kRoomAndPortalGroups''
namespace f4m_142c09b40 {
struct BaseRecordList
{
    uint8_t listState[0x38];
};

struct RecordList
{
    BaseRecordList base;
    uint64_t listFlags;
};

struct Record
{
    uint8_t recordState[0x60];
    BaseRecordList baseList;
    RecordList additionalLists[3];
    uint64_t recordTail[3];
};

struct RecordArray
{
    Record* entries;
    size_t capacity;
    uint32_t count;
};

extern RecordArray DrawWorld_kRoomAndPortalGroups;

void BSCullingGroup_Cleanup(Record* record, bool releaseChildren, bool resetFields);
void BSTObjectArena_dtor_2(BaseRecordList* list);
void BSTObjectArena_dtor(RecordList* list);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(RecordArray* array);
void BSTArrayBase_dtor(uint32_t* count);
void BSTAlignedHeapArrayAllocatorBase_dtor(RecordArray* array);

void DrawWorld_destroy_kRoomAndPortalGroups()
{
    Record* record = DrawWorld_kRoomAndPortalGroups.entries;
    if (record)
    {
        const uint32_t count = DrawWorld_kRoomAndPortalGroups.count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSCullingGroup_Cleanup(record, true, true);
                BSTObjectArena_dtor(&record->additionalLists[2]);
                BSTObjectArena_dtor(&record->additionalLists[1]);
                BSTObjectArena_dtor(&record->additionalLists[0]);
                BSTObjectArena_dtor_2(&record->baseList);
                ++record;
            }
            while (--remaining);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&DrawWorld_kRoomAndPortalGroups);
        DrawWorld_kRoomAndPortalGroups.count = 0;
    }
    BSTArrayBase_dtor(&DrawWorld_kRoomAndPortalGroups.count);
    BSTAlignedHeapArrayAllocatorBase_dtor(&DrawWorld_kRoomAndPortalGroups);
}
}   // namespace f4m_142c09b40

// @f4 0x142c09be0
// DrawWorld::`dynamic atexit destructor for 'kUmbraCullingGroup''
namespace f4m_142c09bf0 {
extern char DrawWorld_kUmbraCullingGroup[];
extern char DAT_146723870[];
extern char DAT_1467238a8[];
extern char DAT_1467238e8[];
extern char DAT_146723928[];
extern void BSCullingGroup_Cleanup(void* object, bool releaseA, bool releaseB);
extern void BSTObjectArena_dtor(void* member);
extern void BSTObjectArena_dtor_2(void* member);

// src: reasoned name (exit-time destructor of the global at 0x146723810: clears it, then its members in reverse)
void DestroyGlobal146723810()
{
    BSCullingGroup_Cleanup(DrawWorld_kUmbraCullingGroup, true, true);
    BSTObjectArena_dtor(DAT_146723928);
    BSTObjectArena_dtor(DAT_1467238e8);
    BSTObjectArena_dtor(DAT_1467238a8);
    BSTObjectArena_dtor_2(DAT_146723870);
}
}   // namespace f4m_142c09bf0

// @f4 0x142c09c30
// DrawWorld::`dynamic atexit destructor for 'sp1stPersonCamera''
namespace f4m_142c09c40 {
struct RefObject_142c09c40
{
    virtual ~RefObject_142c09c40();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09c40* DrawWorld_sp1stPersonCamera;

void DrawWorld_destroy_sp1stPersonCamera()
{
    RefObject_142c09c40* object = DrawWorld_sp1stPersonCamera;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09c40

// @f4 0x142c09c50
// DrawWorld::`dynamic atexit destructor for 'spCombatDebugAccum''
namespace f4m_142c09c60 {
struct RefObject_142c09c60
{
    virtual ~RefObject_142c09c60();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09c60* DrawWorld_spCombatDebugAccum;

void DrawWorld_destroy_spCombatDebugAccum()
{
    RefObject_142c09c60* object = DrawWorld_spCombatDebugAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09c60

// @f4 0x142c09c70
// DrawWorld::`dynamic atexit destructor for 'spDraw1stPersonAccum''
namespace f4m_142c09c80 {
struct RefObject_142c09c80
{
    virtual ~RefObject_142c09c80();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09c80* DrawWorld_spDraw1stPersonAccum;

void DrawWorld_destroy_spDraw1stPersonAccum()
{
    RefObject_142c09c80* object = DrawWorld_spDraw1stPersonAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09c80

// @f4 0x142c09c90
// DrawWorld::`dynamic atexit destructor for 'spDrawWorldAccum''
namespace f4m_142c09ca0 {
struct RefObject_142c09ca0
{
    virtual ~RefObject_142c09ca0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09ca0* DrawWorld_spDrawWorldAccum;

void DrawWorld_destroy_spDrawWorldAccum()
{
    RefObject_142c09ca0* object = DrawWorld_spDrawWorldAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09ca0

// @f4 0x142c09cb0
// DrawWorld::`dynamic atexit destructor for 'spLookAtDebugAccum''
namespace f4m_142c09cc0 {
struct RefObject_142c09cc0
{
    virtual ~RefObject_142c09cc0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09cc0* DrawWorld_spLookAtDebugAccum;

void DrawWorld_destroy_spLookAtDebugAccum()
{
    RefObject_142c09cc0* object = DrawWorld_spLookAtDebugAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09cc0

// @f4 0x142c09cd0
// DrawWorld::`dynamic atexit destructor for 'spPathingDebugAccum''
namespace f4m_142c09ce0 {
struct RefObject_142c09ce0
{
    virtual ~RefObject_142c09ce0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09ce0* DrawWorld_spPathingDebugAccum;

void DrawWorld_destroy_spPathingDebugAccum()
{
    RefObject_142c09ce0* object = DrawWorld_spPathingDebugAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09ce0

// @f4 0x142c09cf0
// DrawWorld::`dynamic atexit destructor for 'spScreenSplatterAccum''
namespace f4m_142c09d00 {
struct RefObject_142c09d00
{
    virtual ~RefObject_142c09d00();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09d00* DrawWorld_spScreenSplatterAccum;

void DrawWorld_destroy_spScreenSplatterAccum()
{
    RefObject_142c09d00* object = DrawWorld_spScreenSplatterAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09d00

// @f4 0x142c09d10
// DrawWorld::`dynamic atexit destructor for 'spUnitBox''
namespace f4m_142c09d20 {
struct RefObject_142c09d20
{
    virtual ~RefObject_142c09d20();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09d20* DrawWorld_spUnitBox;

void DrawWorld_destroy_spUnitBox()
{
    RefObject_142c09d20* object = DrawWorld_spUnitBox;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09d20
