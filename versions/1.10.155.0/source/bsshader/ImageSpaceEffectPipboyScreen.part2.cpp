#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "Setting.h"

// @f4 0x142895fd0
// ImageSpaceEffectPipboyScreen::Setup   imagespaceeffectpipboyscreen.cpp:57
namespace f4m_142895fe0 {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  char constantGroupState[0x90];
  ImageSpaceShaderParam();
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(n, 0, false);
  }
};
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam *, int, int);
template <class T> struct EffectArray {
  void *vtable;
  T *data;
  unsigned short capacity, size, used, growBy;

  void SetAt(unsigned index, const T &value) {
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      if (value)
        ++used;
    } else if (value) {
      if (!data[index])
        ++used;
    } else if (data[index]) {
      --used;
    }
    data[index] = value;
  }
};

struct ImageSpaceTexture;
class ImageSpaceManager;
class ImageSpaceEffect {
public:
  void SetEffectCount(unsigned);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  EffectArray<ImageSpaceEffect *> pEffectList;
  EffectArray<ImageSpaceEffectParam *> pEffectParamList;
  EffectArray<ImageSpaceTexture *> pTextures;
  char textureAndOutputState[80];
  bool bEffectFlag;
  char padding[7];
};
struct ShaderBase {
  virtual void Bind();
  char shaderState[0x110];
};
struct ImageSpaceShader : ShaderBase, ImageSpaceEffect {
  char constantGroupState[0x1f0 - 0x118 - 176];
  int vertexConstants;
  char pixelGroupState[0x14];
  int pixelConstants;
};
class ImageSpaceManager {
public:
  int ScissorRect[4];
  EffectArray<ImageSpaceEffect *> pEffectList;
};

class NiTexture {
public:
  virtual ~NiTexture();
  virtual void DeleteThis();
  long referenceCount;
  void IncRefCount() { _InterlockedIncrement(&referenceCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&referenceCount);
    if (remaining == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value = 0) : ptr(value) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.ptr;
    T *old = ptr;
    if (old == next)
      return *this;
    if (next)
      next->IncRefCount();
    ptr = next;
    if (!old)
      return *this;
    old->DecRefCount();
    return *this;
  }
};
struct ImageSpaceTexture {
  bool bForceAniso;
  NiPointer<NiTexture> pTexture;
  int iRenderTarget, iDepthBuffer, iStencilBuffer;
  int iFilterMode, iClampMode;
  bool AcquiredTarget;
  ImageSpaceTexture()
      : bForceAniso(false), iRenderTarget(-1), iDepthBuffer(-1),
        iStencilBuffer(-1), iFilterMode(0), iClampMode(0),
        AcquiredTarget(false) {}
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
class ImageSpaceEffectPipboyScreen : public ImageSpaceEffect {
public:
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *);
  NiPointer<NiTexture> spScanlineTexture, spVScanTexture;
};
extern void NiTArray_SetSize(void *, unsigned);
extern void ImageSpaceEffect_SetTexture(ImageSpaceEffect *, int, ImageSpaceTexture *, int);
extern void ImageSpaceTexture_SetClampMode(ImageSpaceTexture *, int);
extern void BSShaderManager_GetTexture(const char *, bool, NiPointer<NiTexture> &, bool,
                          bool, bool);
extern void ImageSpaceTexture_SetTexture(ImageSpaceTexture *, NiTexture *);
extern void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffect *, int, int, int, int, int, int,
                          int);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);

// src: PC_PDB_2019 0x142895fe0
void ImageSpaceEffectPipboyScreen::Setup(ImageSpaceManager *apManager,
                                         ImageSpaceEffectParam *) {
  SetEffectCount(1);
  NiTArray_SetSize(&pTextures, 4);
  ImageSpaceEffect_SetTexture(this, 2, new ImageSpaceTexture, 0);
  ImageSpaceTexture *ptex = pTextures.data[2];
  NiPointer<NiTexture> texture;
  BSShaderManager_GetTexture("Textures\\AnimObjects\\Pipboy\\PipboyScan.dds", true, texture,
                false, false, false);
  spScanlineTexture = texture;
  ImageSpaceTexture_SetTexture(ptex, spScanlineTexture.ptr);
  ImageSpaceTexture_SetClampMode(ptex, 3);
  ImageSpaceEffect_SetTexture(this, 3, new ImageSpaceTexture, 0);
  ptex = pTextures.data[3];
  BSShaderManager_GetTexture("Textures\\AnimObjects\\Pipboy\\PipboyVScan.dds", true, texture,
                false, false, false);
  spVScanTexture = texture;
  ImageSpaceTexture_SetTexture(ptex, spVScanTexture.ptr);
  ImageSpaceTexture_SetClampMode(ptex, 0);

  ImageSpaceShaderParam *param = new ImageSpaceShaderParam;
  ImageSpaceShader *shader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[155]);
  shader->bIsActive = true;
  shader->bEffectFlag = false;
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(0, param);
  ImageSpaceEffect_SetEffectInputs(this, 0, 1, 2, 3, 1, 2, 2);
  ImageSpaceEffect_SetEffect(this, 0, shader, param, 0);
}
}   // namespace f4m_142895fe0

// @f4 0x142b4eb00
// `dynamic initializer for 'fPAEffectColorB''   imagespaceeffectpipboyscreen.cpp:23
namespace f4m_142b4eb10 {
// src: PC_PDB_2019 0x142b4eb10: fPAEffectColorB. One definition, two functions: its dynamic initializer 0x142b4eb10 and its atexit
// destructor 0x142c0b320.
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);
}   // namespace f4m_142b4eb10

// @f4 0x142c0b310
// `dynamic atexit destructor for 'fPAEffectColorB''
namespace f4m_142c0b320 {
// src: PC_PDB_2019 0x142b4eb10: fPAEffectColorB. One definition, two functions: its dynamic initializer 0x142b4eb10 and its atexit
// destructor 0x142c0b320.
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);
}   // namespace f4m_142c0b320

// @f4 0x142c0b350
// `dynamic atexit destructor for 'fPAEffectColorG''
namespace f4m_142c0b360 {
// src: PC_PDB_2019 0x142b4eb80: fPAEffectColorG. One definition, two functions: its dynamic initializer 0x142b4eb80 and its atexit
// destructor 0x142c0b360.
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);
}   // namespace f4m_142c0b360

// @f4 0x142c0b3d0
// `dynamic atexit destructor for 'fPipboyEffectColorB''
namespace f4m_142c0b3e0 {
// src: PC_PDB_2019 0x142b4ec60: fPipboyEffectColorB. One definition, two functions: its dynamic initializer 0x142b4ec60 and its atexit
// destructor 0x142c0b3e0.
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);
}   // namespace f4m_142c0b3e0

// @f4 0x142c0b410
// `dynamic atexit destructor for 'fPipboyEffectColorG''
namespace f4m_142c0b420 {
// src: PC_PDB_2019 0x142b4ecd0: fPipboyEffectColorG. One definition, two functions: its dynamic initializer 0x142b4ecd0 and its atexit
// destructor 0x142c0b420.
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);
}   // namespace f4m_142c0b420

// @f4 0x142c0b450
// `dynamic atexit destructor for 'fPipboyEffectColorR''
namespace f4m_142c0b460 {
// src: PC_PDB_2019 0x142b4ed40: fPipboyEffectColorR. One definition, two functions: its dynamic initializer 0x142b4ed40 and its atexit
// destructor 0x142c0b460.
SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
}   // namespace f4m_142c0b460
