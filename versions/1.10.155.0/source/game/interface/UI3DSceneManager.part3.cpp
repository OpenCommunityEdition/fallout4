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

// @f4 0x142ad0280
// `dynamic initializer for 'fBackgroundScreenLight3Z''   ui3dscenemanager.cpp:71
namespace f4m_142ad0290 {
// src: PC_PDB_2019 0x142ad0290: fBackgroundScreenLight3Z. One definition, two functions: its dynamic initializer 0x142ad0290 and its atexit
// destructor 0x142bf5f80.
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
}   // namespace f4m_142ad0290

// @f4 0x142bf5bb0
// `dynamic atexit destructor for 'fBackgroundScreenLight2DiffuseColorB''
namespace f4m_142bf5bc0 {
// src: PC_PDB_2019 0x142acfc00: fBackgroundScreenLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acfc00 and its atexit
// destructor 0x142bf5bc0.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
}   // namespace f4m_142bf5bc0

// @f4 0x142bf5bf0
// `dynamic atexit destructor for 'fBackgroundScreenLight2DiffuseColorG''
namespace f4m_142bf5c00 {
// src: PC_PDB_2019 0x142acfc70: fBackgroundScreenLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfc70 and its atexit
// destructor 0x142bf5c00.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
}   // namespace f4m_142bf5c00

// @f4 0x142bf5c30
// `dynamic atexit destructor for 'fBackgroundScreenLight2DiffuseColorR''
namespace f4m_142bf5c40 {
// src: PC_PDB_2019 0x142acfce0: fBackgroundScreenLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acfce0 and its atexit
// destructor 0x142bf5c40.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
}   // namespace f4m_142bf5c40

// @f4 0x142bf5c70
// `dynamic atexit destructor for 'fBackgroundScreenLight2DimmerValue''
namespace f4m_142bf5c80 {
// src: PC_PDB_2019 0x142acfd50: fBackgroundScreenLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acfd50 and its atexit
// destructor 0x142bf5c80.
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
}   // namespace f4m_142bf5c80

// @f4 0x142bf5cb0
// `dynamic atexit destructor for 'fBackgroundScreenLight2Radius''
namespace f4m_142bf5cc0 {
// src: PC_PDB_2019 0x142acfdc0: fBackgroundScreenLight2Radius. One definition, two functions: its dynamic initializer 0x142acfdc0 and its atexit
// destructor 0x142bf5cc0.
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
}   // namespace f4m_142bf5cc0

// @f4 0x142bf5cf0
// `dynamic atexit destructor for 'fBackgroundScreenLight2X''
namespace f4m_142bf5d00 {
// src: PC_PDB_2019 0x142acfe30: fBackgroundScreenLight2X. One definition, two functions: its dynamic initializer 0x142acfe30 and its atexit
// destructor 0x142bf5d00.
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
}   // namespace f4m_142bf5d00

// @f4 0x142bf5d30
// `dynamic atexit destructor for 'fBackgroundScreenLight2Y''
namespace f4m_142bf5d40 {
// src: PC_PDB_2019 0x142acfea0: fBackgroundScreenLight2Y. One definition, two functions: its dynamic initializer 0x142acfea0 and its atexit
// destructor 0x142bf5d40.
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
}   // namespace f4m_142bf5d40

// @f4 0x142bf5d70
// `dynamic atexit destructor for 'fBackgroundScreenLight2Z''
namespace f4m_142bf5d80 {
// src: PC_PDB_2019 0x142acff10: fBackgroundScreenLight2Z. One definition, two functions: its dynamic initializer 0x142acff10 and its atexit
// destructor 0x142bf5d80.
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
}   // namespace f4m_142bf5d80

// @f4 0x142bf5db0
// `dynamic atexit destructor for 'fBackgroundScreenLight3DiffuseColorB''
namespace f4m_142bf5dc0 {
// src: PC_PDB_2019 0x142acff80: fBackgroundScreenLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acff80 and its atexit
// destructor 0x142bf5dc0.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142bf5dc0

// @f4 0x142bf5df0
// `dynamic atexit destructor for 'fBackgroundScreenLight3DiffuseColorG''
namespace f4m_142bf5e00 {
// src: PC_PDB_2019 0x142acfff0: fBackgroundScreenLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfff0 and its atexit
// destructor 0x142bf5e00.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf5e00

// @f4 0x142bf5e30
// `dynamic atexit destructor for 'fBackgroundScreenLight3DiffuseColorR''
namespace f4m_142bf5e40 {
// src: PC_PDB_2019 0x142ad0060: fBackgroundScreenLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0060 and its atexit
// destructor 0x142bf5e40.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf5e40

// @f4 0x142bf5e70
// `dynamic atexit destructor for 'fBackgroundScreenLight3DimmerValue''
namespace f4m_142bf5e80 {
// src: PC_PDB_2019 0x142ad00d0: fBackgroundScreenLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142ad00d0 and its atexit
// destructor 0x142bf5e80.
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
}   // namespace f4m_142bf5e80

// @f4 0x142bf5eb0
// `dynamic atexit destructor for 'fBackgroundScreenLight3Radius''
namespace f4m_142bf5ec0 {
// src: PC_PDB_2019 0x142ad0140: fBackgroundScreenLight3Radius. One definition, two functions: its dynamic initializer 0x142ad0140 and its atexit
// destructor 0x142bf5ec0.
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
}   // namespace f4m_142bf5ec0

// @f4 0x142bf5ef0
// `dynamic atexit destructor for 'fBackgroundScreenLight3X''
namespace f4m_142bf5f00 {
// src: PC_PDB_2019 0x142ad01b0: fBackgroundScreenLight3X. One definition, two functions: its dynamic initializer 0x142ad01b0 and its atexit
// destructor 0x142bf5f00.
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
}   // namespace f4m_142bf5f00

// @f4 0x142bf5f30
// `dynamic atexit destructor for 'fBackgroundScreenLight3Y''
namespace f4m_142bf5f40 {
// src: PC_PDB_2019 0x142ad0220: fBackgroundScreenLight3Y. One definition, two functions: its dynamic initializer 0x142ad0220 and its atexit
// destructor 0x142bf5f40.
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
}   // namespace f4m_142bf5f40

// @f4 0x142bf5f70
// `dynamic atexit destructor for 'fBackgroundScreenLight3Z''
namespace f4m_142bf5f80 {
// src: PC_PDB_2019 0x142ad0290: fBackgroundScreenLight3Z. One definition, two functions: its dynamic initializer 0x142ad0290 and its atexit
// destructor 0x142bf5f80.
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
}   // namespace f4m_142bf5f80

// @f4 0x142bf5fb0
// `dynamic atexit destructor for 'fBackgroundScreenLightDiffuseColorB''
namespace f4m_142bf5fc0 {
// src: PC_PDB_2019 0x142ad0300: fBackgroundScreenLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0300 and its atexit
// destructor 0x142bf5fc0.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
}   // namespace f4m_142bf5fc0

// @f4 0x142bf5ff0
// `dynamic atexit destructor for 'fBackgroundScreenLightDiffuseColorG''
namespace f4m_142bf6000 {
// src: PC_PDB_2019 0x142ad0370: fBackgroundScreenLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0370 and its atexit
// destructor 0x142bf6000.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
}   // namespace f4m_142bf6000

// @f4 0x142bf6030
// `dynamic atexit destructor for 'fBackgroundScreenLightDiffuseColorR''
namespace f4m_142bf6040 {
// src: PC_PDB_2019 0x142ad03e0: fBackgroundScreenLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad03e0 and its atexit
// destructor 0x142bf6040.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
}   // namespace f4m_142bf6040

// @f4 0x142bf6070
// `dynamic atexit destructor for 'fBackgroundScreenLightDimmerValue''
namespace f4m_142bf6080 {
// src: PC_PDB_2019 0x142ad0450: fBackgroundScreenLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0450 and its atexit
// destructor 0x142bf6080.
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
}   // namespace f4m_142bf6080

// @f4 0x142bf60b0
// `dynamic atexit destructor for 'fBackgroundScreenLightRadius''
namespace f4m_142bf60c0 {
// src: PC_PDB_2019 0x142ad04c0: fBackgroundScreenLightRadius. One definition, two functions: its dynamic initializer 0x142ad04c0 and its atexit
// destructor 0x142bf60c0.
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
}   // namespace f4m_142bf60c0

// @f4 0x142bf60f0
// `dynamic atexit destructor for 'fBackgroundScreenLightX''
namespace f4m_142bf6100 {
// src: PC_PDB_2019 0x142ad0530: fBackgroundScreenLightX. One definition, two functions: its dynamic initializer 0x142ad0530 and its atexit
// destructor 0x142bf6100.
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
}   // namespace f4m_142bf6100

// @f4 0x142bf6130
// `dynamic atexit destructor for 'fBackgroundScreenLightY''
namespace f4m_142bf6140 {
// src: PC_PDB_2019 0x142ad05a0: fBackgroundScreenLightY. One definition, two functions: its dynamic initializer 0x142ad05a0 and its atexit
// destructor 0x142bf6140.
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
}   // namespace f4m_142bf6140

// @f4 0x142bf6170
// `dynamic atexit destructor for 'fBackgroundScreenLightZ''
namespace f4m_142bf6180 {
// src: PC_PDB_2019 0x142ad0610: fBackgroundScreenLightZ. One definition, two functions: its dynamic initializer 0x142ad0610 and its atexit
// destructor 0x142bf6180.
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
}   // namespace f4m_142bf6180

// @f4 0x142bf61b0
// `dynamic atexit destructor for 'fLockpickLightDiffuseColorB''
namespace f4m_142bf61c0 {
// src: PC_PDB_2019 0x142ad0680: fLockpickLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0680 and its atexit
// destructor 0x142bf61c0.
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142bf61c0

// @f4 0x142bf61f0
// `dynamic atexit destructor for 'fLockpickLightDiffuseColorG''
namespace f4m_142bf6200 {
// src: PC_PDB_2019 0x142ad06f0: fLockpickLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad06f0 and its atexit
// destructor 0x142bf6200.
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142bf6200

// @f4 0x142bf6230
// `dynamic atexit destructor for 'fLockpickLightDiffuseColorR''
namespace f4m_142bf6240 {
// src: PC_PDB_2019 0x142ad0760: fLockpickLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0760 and its atexit
// destructor 0x142bf6240.
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142bf6240

// @f4 0x142bf6270
// `dynamic atexit destructor for 'fLockpickLightDimmerValue''
namespace f4m_142bf6280 {
// src: PC_PDB_2019 0x142ad07d0: fLockpickLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad07d0 and its atexit
// destructor 0x142bf6280.
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);
}   // namespace f4m_142bf6280

// @f4 0x142bf62b0
// `dynamic atexit destructor for 'fLockpickLightRadius''
namespace f4m_142bf62c0 {
// src: PC_PDB_2019 0x142ad0840: fLockpickLightRadius. One definition, two functions: its dynamic initializer 0x142ad0840 and its atexit
// destructor 0x142bf62c0.
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
}   // namespace f4m_142bf62c0

// @f4 0x142bf62f0
// `dynamic atexit destructor for 'fLockpickLightX''
namespace f4m_142bf6300 {
// src: PC_PDB_2019 0x142ad08b0: fLockpickLightX. One definition, two functions: its dynamic initializer 0x142ad08b0 and its atexit
// destructor 0x142bf6300.
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
}   // namespace f4m_142bf6300

// @f4 0x142bf6330
// `dynamic atexit destructor for 'fLockpickLightY''
namespace f4m_142bf6340 {
// src: PC_PDB_2019 0x142ad0920: fLockpickLightY. One definition, two functions: its dynamic initializer 0x142ad0920 and its atexit
// destructor 0x142bf6340.
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
}   // namespace f4m_142bf6340

// @f4 0x142bf6370
// `dynamic atexit destructor for 'fLockpickLightZ''
namespace f4m_142bf6380 {
// src: PC_PDB_2019 0x142ad0990: fLockpickLightZ. One definition, two functions: its dynamic initializer 0x142ad0990 and its atexit
// destructor 0x142bf6380.
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
}   // namespace f4m_142bf6380

// @f4 0x142bf63b0
// `dynamic atexit destructor for 'fUIRaceSexLight2DiffuseColorB''
namespace f4m_142bf63c0 {
// src: PC_PDB_2019 0x142ad0a00: fUIRaceSexLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0a00 and its atexit
// destructor 0x142bf63c0.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142bf63c0

// @f4 0x142bf63f0
// `dynamic atexit destructor for 'fUIRaceSexLight2DiffuseColorG''
namespace f4m_142bf6400 {
// src: PC_PDB_2019 0x142ad0a70: fUIRaceSexLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0a70 and its atexit
// destructor 0x142bf6400.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142bf6400

// @f4 0x142bf6430
// `dynamic atexit destructor for 'fUIRaceSexLight2DiffuseColorR''
namespace f4m_142bf6440 {
// src: PC_PDB_2019 0x142ad0ae0: fUIRaceSexLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0ae0 and its atexit
// destructor 0x142bf6440.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142bf6440

// @f4 0x142bf6470
// `dynamic atexit destructor for 'fUIRaceSexLight2DimmerValue''
namespace f4m_142bf6480 {
// src: PC_PDB_2019 0x142ad0b50: fUIRaceSexLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142ad0b50 and its atexit
// destructor 0x142bf6480.
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
}   // namespace f4m_142bf6480

// @f4 0x142bf64b0
// `dynamic atexit destructor for 'fUIRaceSexLight2Radius''
namespace f4m_142bf64c0 {
// src: PC_PDB_2019 0x142ad0bc0: fUIRaceSexLight2Radius. One definition, two functions: its dynamic initializer 0x142ad0bc0 and its atexit
// destructor 0x142bf64c0.
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
}   // namespace f4m_142bf64c0

// @f4 0x142bf64f0
// `dynamic atexit destructor for 'fUIRaceSexLight2X''
namespace f4m_142bf6500 {
// src: PC_PDB_2019 0x142ad0c30: fUIRaceSexLight2X. One definition, two functions: its dynamic initializer 0x142ad0c30 and its atexit
// destructor 0x142bf6500.
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
}   // namespace f4m_142bf6500

// @f4 0x142bf6530
// `dynamic atexit destructor for 'fUIRaceSexLight2Y''
namespace f4m_142bf6540 {
// src: PC_PDB_2019 0x142ad0ca0: fUIRaceSexLight2Y. One definition, two functions: its dynamic initializer 0x142ad0ca0 and its atexit
// destructor 0x142bf6540.
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
}   // namespace f4m_142bf6540

// @f4 0x142bf6570
// `dynamic atexit destructor for 'fUIRaceSexLight2Z''
namespace f4m_142bf6580 {
// src: PC_PDB_2019 0x142ad0d10: fUIRaceSexLight2Z. One definition, two functions: its dynamic initializer 0x142ad0d10 and its atexit
// destructor 0x142bf6580.
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
}   // namespace f4m_142bf6580

// @f4 0x142bf65b0
// `dynamic atexit destructor for 'fUIRaceSexLightDiffuseColorB''
namespace f4m_142bf65c0 {
// src: PC_PDB_2019 0x142ad0d80: fUIRaceSexLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0d80 and its atexit
// destructor 0x142bf65c0.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142bf65c0

// @f4 0x142bf65f0
// `dynamic atexit destructor for 'fUIRaceSexLightDiffuseColorG''
namespace f4m_142bf6600 {
// src: PC_PDB_2019 0x142ad0df0: fUIRaceSexLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0df0 and its atexit
// destructor 0x142bf6600.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142bf6600

// @f4 0x142bf6630
// `dynamic atexit destructor for 'fUIRaceSexLightDiffuseColorR''
namespace f4m_142bf6640 {
// src: PC_PDB_2019 0x142ad0e60: fUIRaceSexLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0e60 and its atexit
// destructor 0x142bf6640.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142bf6640

// @f4 0x142bf6670
// `dynamic atexit destructor for 'fUIRaceSexLightDimmerValue''
namespace f4m_142bf6680 {
// src: PC_PDB_2019 0x142ad0ed0: fUIRaceSexLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0ed0 and its atexit
// destructor 0x142bf6680.
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
}   // namespace f4m_142bf6680

// @f4 0x142bf66b0
// `dynamic atexit destructor for 'fUIRaceSexLightRadius''
namespace f4m_142bf66c0 {
// src: PC_PDB_2019 0x142ad0f40: fUIRaceSexLightRadius. One definition, two functions: its dynamic initializer 0x142ad0f40 and its atexit
// destructor 0x142bf66c0.
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
}   // namespace f4m_142bf66c0

// @f4 0x142bf66f0
// `dynamic atexit destructor for 'fUIRaceSexLightX''
namespace f4m_142bf6700 {
// src: PC_PDB_2019 0x142ad0fb0: fUIRaceSexLightX. One definition, two functions: its dynamic initializer 0x142ad0fb0 and its atexit
// destructor 0x142bf6700.
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
}   // namespace f4m_142bf6700

// @f4 0x142bf6730
// `dynamic atexit destructor for 'fUIRaceSexLightY''
namespace f4m_142bf6740 {
// src: PC_PDB_2019 0x142ad1020: fUIRaceSexLightY. One definition, two functions: its dynamic initializer 0x142ad1020 and its atexit
// destructor 0x142bf6740.
SettingT<INISettingCollection> fUIRaceSexLightY("fUIRaceSexLightY:Interface", 600.0f);
}   // namespace f4m_142bf6740

// @f4 0x142bf6770
// `dynamic atexit destructor for 'fUIRaceSexLightZ''
namespace f4m_142bf6780 {
// src: PC_PDB_2019 0x142ad1090: fUIRaceSexLightZ. One definition, two functions: its dynamic initializer 0x142ad1090 and its atexit
// destructor 0x142bf6780.
SettingT<INISettingCollection> fUIRaceSexLightZ("fUIRaceSexLightZ:Interface", 60.5f);
}   // namespace f4m_142bf6780
