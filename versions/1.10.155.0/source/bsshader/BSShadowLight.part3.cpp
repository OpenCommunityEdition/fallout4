#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428c92d0
// BSShadowLight::~BSShadowLight   bsshadowlight.cpp:84
namespace f4m_1428c92e0 {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// An object shared through a reference count; the second virtual function destroys it.
class CountedObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object.
struct CountedPointer {
    ~CountedPointer() throw()
    {
        if (object) {
            object->DecRef();
        }
    }

    CountedObject* object;
};

struct HeapBlock : BSTArrayHeapAllocator {
    ~HeapBlock() throw() { BSTArrayHeapAllocator_dtor(this); }
};

struct ElementCount : BSTArrayBase {
    ~ElementCount() throw() { BSTArrayBase_dtor(this); }
};

// An array of counted pointers that lets go of them when it is destroyed.
struct CountedPointerArray : HeapBlock, ElementCount {
    __forceinline ~CountedPointerArray() throw()
    {
        if (data) {
            CountedPointer* items = static_cast<CountedPointer*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~CountedPointer();
            }
            Deallocate();
            size = 0;
        }
    }
};

struct ShadowData;
void BSTArray_dtor(ShadowData* data) throw();

// Shadow bookkeeping that is torn down by the engine's own code.
struct ShadowData {
    ~ShadowData() throw() { BSTArray_dtor(this); }

    uint64_t storage[4];
};

class BSLight;
void BSLight_dtor(BSLight* light) throw();

// src: RTTI
class __declspec(novtable) BSLight {
public:
    virtual ~BSLight() throw() { BSLight_dtor(this); }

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
};

// src: RTTI
class BSShadowLight : public BSLight {
public:
    virtual ~BSShadowLight() throw();

    ShadowData shadowData;
    CountedPointerArray shadowMaps;
};

BSShadowLight::~BSShadowLight() throw()
{
}
}   // namespace f4m_1428c92e0

// @f4 0x1428c97f0
// BSShadowLight::RenderShadowMap   bsshadowlight.cpp:176
namespace f4m_1428c9800 {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A {
  float m[4][4];
};
} // namespace DirectX
class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};
class NiCamera {
public:
  char cameraAndTransform[0x160];
  NiFrustum m_kViewFrustum;
};
class NiAVObject : public NiRefObject {};
class NiAccumulator;
class NiLight;
class BSLight : public NiRefObject {
public:
  virtual void SetLight(NiLight *);
  virtual unsigned GetPassExtraParam(unsigned) const;
  virtual void GetProjection(unsigned, DirectX::XMFLOAT4X4A &) const;
  void ComputeProjection(DirectX::XMFLOAT4X4A &, const NiCamera *,
                         const NiFrustum &, bool) const;

private:
  char lightState[0x190 - sizeof(NiRefObject)];
};
class NiAccumulator {};
class BSShaderAccumulator : public NiAccumulator {
public:
  void SetShadowLight(BSLight *);
};
class BSCullingProcess {
public:
  void SetAccumulator(NiAccumulator *);
};
class BSShaderUtil {
public:
  static void RenderScene(NiCamera *, BSShaderAccumulator *, bool);
};
namespace BSGraphics {
enum SetRenderTargetMode { Clear = 0, Restore = 3 };
class Renderer {
public:
  void SetClearColor(float, float, float, float);
  void Flush();
  void RestorePreviousClearColor();
};
class State {
public:
  void SetCameraData(const NiCamera *, bool, float, float);
};
struct DepthStencilTargetProperties {
  unsigned uiWidth, uiHeight;
  char depthProperties[16];
};
struct RenderTargetProperties {
  char state[0x20];
};
class RenderTargetManager {
public:
  RenderTargetProperties pRenderTargetDataA[100];
  DepthStencilTargetProperties pDepthStencilTargetDataA[12];
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
  void SetCurrentViewportForceToRenderTargetDimensions();
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
template <class T> struct NiRect {
  T m_left, m_right, m_top, m_bottom;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() {
    T *entry = static_cast<T *>(data);
    if (entry) {
      unsigned n = size;
      if (n) {
        size_t count = n;
        do {
          entry->~T();
          ++entry;
        } while (--count);
      }
      size = 0;
    }
  }
};
class BSShadowLight : public BSLight {
public:
  virtual bool GetIsShadowLight() const;
  virtual bool GetIsFrustumLight() const;
  virtual bool GetIsParabolicLight() const;
  struct ShadowMapData {
    DirectX::XMFLOAT4X4A kProjection;
    NiCamera *spCamera;
    BSShaderAccumulator *spAccumulator;
    int iShadowMap, iShadowMapIndex;
    char kClipPlanes[0x70];
    float fUnitsPerTexel;
    int iUnitsPerTexel;
    NiRect<unsigned> kShadowMapRect;
    BSCullingProcess *pCullingProcess;
  };
  unsigned uiShadowMapCount;
  BSTArray<ShadowMapData> lShadowMapData;
  unsigned uiMaskIndex;
  unsigned uiAccumulationIndex;
  BSTArray<NiPointer<NiAVObject>> kSceneAccumA;
  void RenderShadowMap(ShadowMapData &aData);
};
// src: PC_PDB_2019 0x1428c9800
void BSShadowLight::RenderShadowMap(ShadowMapData &aData) {
  kSceneAccumA.Clear();
  BSGraphics_gRenderer.SetClearColor(1, 1, 1, 1);
  BSGraphics_gState.SetCameraData(aData.spCamera, false, 0, 1);
  BSGraphics::RenderTargetManager &targets = BSGraphics_gRenderTargetManager;
  targets.SetCurrentRenderTarget(0, -1, BSGraphics::Restore);
  targets.SetCurrentDepthStencilTarget(aData.iShadowMap, BSGraphics::Clear,
                                       aData.iShadowMapIndex, false);
  targets.SetCurrentViewportForceToRenderTargetDimensions();
  BSGraphics_gRenderer.Flush();
  aData.pCullingProcess->SetAccumulator(aData.spAccumulator);
  BSShaderUtil::RenderScene(aData.spCamera, aData.spAccumulator, false);
  aData.spAccumulator->SetShadowLight(0);
  aData.pCullingProcess->SetAccumulator(0);
  BSGraphics_gRenderer.RestorePreviousClearColor();
  NiCamera *camera = aData.spCamera;
  NiFrustum kfrustum = camera->m_kViewFrustum;
  if (!GetIsParabolicLight()) {
    const BSGraphics::DepthStencilTargetProperties &props =
        targets.pDepthStencilTargetDataA[aData.iShadowMap];
    const NiRect<unsigned> &rect = aData.kShadowMapRect;
    unsigned surfaceWidth = props.uiWidth;
    unsigned viewWidth = rect.m_right - rect.m_left;
    float surfaceHeight = float(props.uiHeight);
    float height = (surfaceHeight / float(rect.m_top - rect.m_bottom)) *
                   (kfrustum.m_fTop - kfrustum.m_fBottom);
    float originalWidth = kfrustum.m_fRight - kfrustum.m_fLeft;
    float bottom = kfrustum.m_fBottom - rect.m_bottom * height / surfaceHeight;
    float width = (float(surfaceWidth) / float(viewWidth)) * originalWidth;
    kfrustum.m_fBottom = bottom;
    kfrustum.m_fTop = bottom + height;
    kfrustum.m_fRight = kfrustum.m_fLeft + width;
  }
  ComputeProjection(aData.kProjection, camera, kfrustum, GetIsParabolicLight());
}
}   // namespace f4m_1428c9800

// @f4 0x1428c9cf0
// BSShadowLight::`scalar deleting destructor'
namespace f4m_1428c9d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowLight_dtor(void*, int);

void* BSShadowLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSShadowLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428c9d00

// @f4 0x1428ca040
// BSShadowLight::GetProjection   bsshadowlight.h:166
namespace f4m_1428ca050 {
struct FUN_1428ca050_Struct {
    uint8_t unk000[0x198];
    uint8_t* array;
};

extern "C" void BSShadowLight_GetProjection(FUN_1428ca050_Struct* self, uint32_t index, uint8_t* out)
{
    uint8_t* elem = self->array + static_cast<uint64_t>(index) * 0xF0;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(out), v0);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x10), v1);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x20), v2);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x30), v3);
}
}   // namespace f4m_1428ca050
