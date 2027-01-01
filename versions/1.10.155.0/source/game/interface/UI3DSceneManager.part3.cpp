#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1412b6320
// UI3DSceneManager::CreateUICamera   ui3dscenemanager.cpp:222
namespace f4m_1412b6330 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
class ShadowSceneNode;

extern float DAT_1438c7bd8;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiCamera : public NiRefObject {
public:
  NiCamera();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 16, true);
  }
  char cameraData[0x17c - 0x10];
  float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
  struct Rect {
    float left, right, top, bottom;
    Rect(float l, float r, float t, float b)
        : left(l), right(r), top(t), bottom(b) {}
  } kPort;
  float m_fLODAdjust;
  char tail[8];
};

enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
  char renderData[0x558 - 0x10];
  ShadowSceneNode *pActiveShadowSceneNode;
  unsigned eRenderMode;
  char renderState[0x590 - 0x564];
};

class BSCullingProcess : public NiMemObject {
public:
  BSCullingProcess(class NiVisibleArray *);
  char cullingState[0x18];
  NiCamera *pCamera;
  char planes[0x1a0 - 0x20];
};
class NiNode : public NiMemObject {
public:
  static void *operator new(size_t n) throw() {
    return NiCamera::operator new(n);
  }
  NiNode(unsigned);
  char objects[0x140];
};
class ShadowSceneNode : public NiMemObject {
public:
  static void *operator new(size_t n) throw() {
    return NiCamera::operator new(n);
  }
  ShadowSceneNode(unsigned, unsigned);
  struct Methods {
    void *nodeMethods[58];
    void (*AttachChild)(ShadowSceneNode *, NiNode *, bool);
  };
  Methods *methods;
  char nodeData[0x224 - 8];
  unsigned char cSceneGraphIndex;
  char lighting[0x330 - 0x225];
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags;
  unsigned RenderObjects;
  unsigned FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class UI3DSceneManager {
public:
  void *scene;
  BSCullingProcess *p3dInterfaceCullingProcess;
  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;
  NiPointer<NiCamera> spUICamera;
  BSSpinLock ScenegraphLock;
  ShadowSceneNode *pShadowNode;
  NiNode *pSchemeParentNodesA[8];
  void SetCameraFOV(float);
  void CreateUICamera();
};
extern bool NiCamera_LookAtWorldPoint(NiCamera *, const NiPoint3 &, const NiPoint3 &);
extern void NiAVObject_Update(NiCamera *, NiUpdateData &);
extern void BSCullingProcess_SetAccumulator(BSCullingProcess *, BSShaderAccumulator *);
extern void BSShaderManager_SetShadowSceneNode(int, ShadowSceneNode *);
// src: PC_PDB_2019 0x1412b6330
void UI3DSceneManager::CreateUICamera() {
  MemoryContext context(0x42);
  spUICamera = new NiCamera;
  spUICamera->kPort = NiCamera::Rect(0, 1, 1, 0);
  SetCameraFOV(DAT_1438c7bd8);

  NiCamera_LookAtWorldPoint(spUICamera.ptr, NiPoint3(0, -1, 0), NiPoint3(0, 0, 1));
  NiCamera *camera = spUICamera.ptr;
  camera->m_fMinNearPlaneDist = 1;
  NiUpdateData UpdateData2;
  NiAVObject_Update(camera, UpdateData2);
  spUICamera->m_fLODAdjust = 0;
  p3dInterfaceCullingProcess = new BSCullingProcess(0);
  sp3dInterfaceAccum = new BSShaderAccumulator(BCM_DEFAULT);
  BSCullingProcess_SetAccumulator(p3dInterfaceCullingProcess, sp3dInterfaceAccum.ptr);
  p3dInterfaceCullingProcess->pCamera = spUICamera.ptr;
  sp3dInterfaceAccum->eRenderMode = 0x18;
  ShadowSceneNode *shadow = new ShadowSceneNode(8, 8);
  pShadowNode = shadow;
  shadow->cSceneGraphIndex = 1;
  BSShaderManager_SetShadowSceneNode(1, shadow);
  sp3dInterfaceAccum->pActiveShadowSceneNode = pShadowNode;
  for (unsigned i = 0; i < 8; ++i) {
    NiNode *node = new NiNode(0);
    pShadowNode->methods->AttachChild(pShadowNode, node, true);
    pSchemeParentNodesA[i] = node;
  }
}
}   // namespace f4m_1412b6330

// @f4 0x1412b6700
// UI3DSceneManager::AttachChild   ui3dscenemanager.cpp:510
namespace f4m_1412b6710 {
class NiAVObject;

enum INTERFACE_LIGHT_SCHEME {};

class NiNode {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
};

class UI3DSceneManager {
public:
    void AttachChild(NiAVObject* apNewChild, INTERFACE_LIGHT_SCHEME aeLightScheme);

    uint8_t unk00[0x20];
    BSSpinLock lock;                  // +0x20
    uint64_t unk28;
    NiNode* sceneRoots[8];            // +0x30, one per light scheme
};

// src: PC_PDB_2019 0x1412b6710
// Attaches the child under the root of light schemes 1-7, under the manager's lock.
void UI3DSceneManager::AttachChild(NiAVObject* apNewChild, INTERFACE_LIGHT_SCHEME aeLightScheme)
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (static_cast<uint32_t>(aeLightScheme - 1) <= 6) {
        sceneRoots[aeLightScheme]->AttachChild(apNewChild, true);
    }
}
}   // namespace f4m_1412b6710

// @f4 0x1412b7160
// UI3DSceneManager::SetVatsEffectCamera   ui3dscenemanager.cpp:744
namespace f4m_1412b7170 {
// src: PC_PDB_2019 0x1412b7170

// The reference-counted head of every engine object: its virtual table, the
// destroy slot the counts reach through it, and the count itself.
class NiRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis();

	void IncRefCount()
	{
		_InterlockedIncrement(&m_uiRefCount);
	}

	void DecRefCount()
	{
		if (_InterlockedDecrement(&m_uiRefCount) == 0)
			DeleteThis();
	}

	volatile long m_uiRefCount;   // +0x8
};

class NiCamera : public NiRefObject
{
};

class BSShaderAccumulator;

// A counted pointer: holding one adds a reference, dropping it removes one.
template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}

	NiPointer(const NiPointer& aCopy)
	{
		T* pObject = aCopy.m_pObject;
		if (pObject)
			pObject->IncRefCount();
		m_pObject = pObject;
	}

	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}

	operator T*() const
	{
		return m_pObject;
	}

	T* m_pObject;
};

class VatsEffectControl
{
public:
	static void SetCustomCamera(NiCamera* apCamera);
};

// The singleton base: the static buffer the manager is allocated in.
class BSTSingletonSDMBase
{
public:
	void* m_pStaticBuffer;   // +0x0
};

// The manager that draws the interface: the culling process it owns, the
// accumulator it renders through and the camera that accumulator looks from.
class UI3DSceneManager : public BSTSingletonSDMBase
{
public:
	void SetVatsEffectCamera(bool abReset);

	void*                             m_p3dInterfaceCullingProcess;   // +0x8
	NiPointer<BSShaderAccumulator>    m_sp3dInterfaceAccum;          // +0x10
	NiPointer<NiCamera>               m_spUICamera;                  // +0x18
};

void UI3DSceneManager::SetVatsEffectCamera(bool abReset)
{
	VatsEffectControl::SetCustomCamera(abReset ? NiPointer<NiCamera>() : m_spUICamera);
}
}   // namespace f4m_1412b7170
