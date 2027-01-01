#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1429771b0
// BSParabolicCullingProcess::BSParabolicCullingProcess   bsparaboliccullingprocess.cpp:39
namespace f4m_1429771c0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class CullingProcessBase_FUN_141ccde90 {
public:
    CullingProcessBase_FUN_141ccde90();
    virtual void Slot0();
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
};

struct CullingBounds_FUN_141baac60 {
    CullingBounds_FUN_141baac60();
    uint64_t data[2];
};

struct ScaleSet {
    ScaleSet() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x;
    float y;
    float z;
};

struct ZeroPtr {
    ZeroPtr() : value(0) {}
    void* value;
};

struct ZeroPair {
    ZeroPair() : a(0), b(0) {}
    uint32_t a;
    uint32_t b;
};

class BSParabolicCullingProcess : public CullingProcessBase_FUN_141ccde90 {
public:
    BSParabolicCullingProcess();
    virtual void Slot0();
    ZeroPtr field1a8;
    CullingBounds_FUN_141baac60 bounds;
    ScaleSet scale;
    ZeroPair zeroA;
    uint32_t field1d4;
    ZeroPair zeroB;
};

// src: BSParabolicCullingProcess, named by its vtable symbol
BSParabolicCullingProcess::BSParabolicCullingProcess()
{
}
}   // namespace f4m_1429771c0

// @f4 0x1429772a0
// BSParabolicCullingProcess::Process   bsparaboliccullingprocess.cpp:89
namespace f4m_1429772b0 {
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
protected:
  char kRoomSharedMap[48];
  void *pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;
  void *spAccumulator;
  bool bRecurseToGeometry;

public:
  virtual void Process(NiAVObject *);
};


class BSParabolicCullingProcess : public BSCullingProcess {
  float fCameraRadius;
  void *spBackAccumulator;
  float kCameraPlane[4];
  NiBound kCameraBound;
  unsigned uiAppendState;

public:
  virtual void Process(NiAVObject *);
};
extern unsigned BSParabolicCullingProcess_TestParabolicCulling(BSParabolicCullingProcess *, const NiBound &);
extern void BSParabolicCullingProcess_DoParabolicCulling(BSParabolicCullingProcess *, NiAVObject *);

// src: PC_PDB_2019 0x1429772b0
void BSParabolicCullingProcess::Process(NiAVObject *apObject) {
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      BSCompoundFrustum_GetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      BSCompoundFrustum *frustum = pCompoundFrustum;
      if (frustum->bSkipViewFrustum) {
        if (BSCompoundFrustum_Process(frustum, apObject)) BSParabolicCullingProcess_DoParabolicCulling(this, apObject);
      } else {
        unsigned state = BSParabolicCullingProcess_TestParabolicCulling(this, apObject->m_kWorldBound);
        if (state && BSCompoundFrustum_Process(frustum, apObject)) {
          uiAppendState = state;
          apObject->methods->OnVisible(apObject, this);
          if (bUpdateAccumulateFlag) apObject->accumulated(true);
        } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
      }
      BSCompoundFrustum_SetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
    } else {
      uiAppendState = 3;
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    }
  } else if (apObject->flag(11)) {
    uiAppendState = 3;
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag) apObject->accumulated(true);
  } else BSParabolicCullingProcess_DoParabolicCulling(this, apObject);
}
}   // namespace f4m_1429772b0

// @f4 0x1429775b0
// BSParabolicCullingProcess::SetCamera   bsparaboliccullingprocess.cpp:233
namespace f4m_1429775c0 {
// src: PC_PDB_2019 0x1429775c0

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

class NiMatrix3
{
public:
    float m_pfEntries[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_kRotate;
    NiPoint3 m_kTranslate;
    float m_fScale;
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& akNormal, const NiPoint3& akPoint);

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiRefObject
{
public:
    virtual void Unused();

    long m_uiRefCount;
};

class NiObjectNET : public NiRefObject
{
public:
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
        }
        return *this;
    }

    T* m_pObject;
};

class BSParabolicCullingProcess
{
public:
    void SetCamera(NiCamera* apCamera, float afRadius, bool abOwnCamera);

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    NiCamera* spCamera;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned long long unkC8;
    unsigned long long unkD0;
    unsigned long long unkD8;
    unsigned long long unkE0;
    unsigned long long unkE8;
    unsigned long long unkF0;
    unsigned long long unkF8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    float fCameraRadius;
    unsigned long long spBackAccumulator;
    NiPlane kCameraPlane;
    NiBound kCameraBound;
    unsigned int uiAppendState;
    unsigned int unk1d4;
    NiPointer<NiCamera> spOwnedCamera;
};

void BSParabolicCullingProcess::SetCamera(NiCamera* apCamera, float afRadius, bool abOwnCamera)
{
    spCamera = apCamera;

    if (abOwnCamera && spOwnedCamera.m_pObject == 0)
        spOwnedCamera = apCamera;

    kCameraPlane = NiPlane(NiPoint3(apCamera->m_kWorld.m_kRotate.m_pfEntries[0][0],
                                    apCamera->m_kWorld.m_kRotate.m_pfEntries[0][1],
                                    apCamera->m_kWorld.m_kRotate.m_pfEntries[0][2]),
                           apCamera->m_kWorld.m_kTranslate);
    kCameraBound.m_kCenter = apCamera->m_kWorld.m_kTranslate;
    (&kCameraBound.m_fRadius)[0] = afRadius;
    fCameraRadius = afRadius;
    unk9c = 0;
    (void)apCamera->m_kWorld.m_kRotate.m_pfEntries[0][3];
}
}   // namespace f4m_1429775c0

// @f4 0x142977740
// BSParabolicCullingProcess::DoParabolicCulling   bsparaboliccullingprocess.cpp:289
namespace f4m_142977750 {
extern "C" int BSParabolicCullingProcess_TestParabolicCulling(void* self, void* arg);

struct Cls_142977750 {
    uint8_t unk00[0x11d];
    uint8_t f11d;
    uint8_t unk11e[0xb2];
    int f1d0;
};

struct Cls_142977750_arg {
    uint8_t unk00[0x108];
    uint64_t f108;
};

extern "C" void BSParabolicCullingProcess_DoParabolicCulling(Cls_142977750* self, Cls_142977750_arg* arg)
{
    int result = BSParabolicCullingProcess_TestParabolicCulling(self, reinterpret_cast<uint8_t*>(arg) + 0xb0);
    self->f1d0 = result;
    if (result != 0) {
        void** vtable = *reinterpret_cast<void***>(arg);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[0x1c8 / 8]);
        fn(arg, self);
        if (self->f11d != 0) {
            arg->f108 |= 0x40000000000ULL;
        }
    }
}
}   // namespace f4m_142977750

// @f4 0x142977860
// BSParabolicCullingProcess::TestBaseVisibility   bsparaboliccullingprocess.cpp:343
namespace f4m_142977870 {
// The two-float extent pair stored at offset 0x60 of the input record.
struct Extents { float first, second; };

// Input record, reconstructed from the field offsets this function reads.
struct CullInput {
    char reserved0[0x10];
    float position[3];       // 0x10
    char reserved1[0x44];    // up to 0x60
    Extents extents;         // 0x60
};

// The bounding sphere handed to the next culling stage.
struct CullSphere {
    float x, y, z;
    float radius;
};

struct CullVtable {
    void* slots[31];
    void (*accept)(void*, const CullSphere&);
};

// BSParabolicCullingProcess.  src: RTTI (class key ??_R0?AVBSParabolicCullingProcess@@@8,
// vtable ??_7BSParabolicCullingProcess@@6B@); this is virtual slot 30.
struct BSParabolicCullingProcess {
    CullVtable* vtable;

    void Process(const CullInput* input);
};

// Take the larger of the two extents as the sphere radius.
static inline float largerExtent(Extents e) {
    return e.first > e.second ? e.first : e.second;
}

void BSParabolicCullingProcess::Process(const CullInput* input) {
    float radius = largerExtent(input->extents);

    CullSphere sphere;
    sphere.x = input->position[0];
    sphere.y = input->position[1];
    sphere.z = input->position[2];
    sphere.radius = radius;

    vtable->accept(this, sphere);
}
}   // namespace f4m_142977870

// @f4 0x142977ad0
// BSParabolicCullingProcess::GetRTTI   bsparaboliccullingprocess.h:44
namespace f4m_142977ae0 {
extern char BSParabolicCullingProcess_ms_RTTI;

char *BSParabolicCullingProcess_GetRTTI() { return &BSParabolicCullingProcess_ms_RTTI; }
}   // namespace f4m_142977ae0

// @f4 0x142b51540
// `dynamic initializer for 'BSParabolicCullingProcess::ms_RTTI''   bsparaboliccullingprocess.cpp:34
namespace f4m_142b51550 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSParabolicCullingProcess_ms_RTTI;
extern TypeInfo BSCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParabolicCullingProcess type by name.  src: STRING "BSParabolicCullingProcess"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSParabolicCullingProcess_ms_RTTI, "BSParabolicCullingProcess", &BSCullingProcess_ms_RTTI);
}
}   // namespace f4m_142b51550
