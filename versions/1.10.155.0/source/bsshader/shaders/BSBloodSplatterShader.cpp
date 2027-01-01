#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x142832b10
// BSBloodSplatterShader::BSBloodSplatterShader   bsbloodsplattershader.cpp:50
namespace f4m_142832b20 {
// src: PC_PDB_2019 0x142832b20 (declaration types; members are read and written at byte offsets)
// BSBloodSplatterShader::BSBloodSplatterShader(void) (symbols file); callees BSShader::BSShader(char const *),
// BSShaderManager::GetTexture; the strings "BloodSplatter" and "Textures\Blood\FXBloodFlare.dds" in the executable

class NiTexture;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: RTTI
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* a_stream) = 0;
};

// src: RTTI
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* a_name);
    virtual ~BSShader();

    int32_t m_type;               // 18
};

class BSShaderManager
{
public:
    static void GetTexture(const char* a_path, bool a_demand, NiPointer<NiTexture>& a_texture, bool a_flag1, bool a_flag2, bool a_flag3) throw();
};

// src: RTTI
class BSBloodSplatterShader : public BSShader
{
public:
    BSBloodSplatterShader();
    virtual ~BSBloodSplatterShader();
};

extern BSBloodSplatterShader* BSBloodSplatterShader_pInstance;      // the shader instance
extern NiPointer<NiTexture> BSBloodSplatterShader_spDefaultFlareTexture;        // the blood flare texture
extern float BSBloodSplatterShader_LightLoc;
extern float DAT_1467230c4;
extern float DAT_1467230c8;
extern float DAT_1467230cc;

BSBloodSplatterShader::BSBloodSplatterShader() : BSShader("BloodSplatter")
{
    m_type = 9;
    BSBloodSplatterShader_LightLoc = 0.9f;
    DAT_1467230c4 = 0.9f;
    DAT_1467230c8 = 0.0f;
    DAT_1467230cc = 0.1f;
    BSShaderManager::GetTexture("Textures\\Blood\\FXBloodFlare.dds", true, BSBloodSplatterShader_spDefaultFlareTexture, false, false, false);
    BSBloodSplatterShader_pInstance = this;
}
}   // namespace f4m_142832b20

// @f4 0x142832bb0
// BSBloodSplatterShader::~BSBloodSplatterShader   bsbloodsplattershader.cpp:65
namespace f4m_142832bc0 {
extern "C" void* DAT_143096f28;
extern "C" void* DAT_143096f98;
extern "C" void* BSBloodSplatterShader_pInstance;
extern "C" void* BSBloodSplatterShader_spDefaultFlareTexture;
extern "C" void BSShader_dtor(void* self);

struct RefCounted_142832bc0 {
    void* vtable;
    volatile long refCount;
};

struct BSBloodSplatterShader_142832bc0 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void BSBloodSplatterShader_dtor(BSBloodSplatterShader_142832bc0* self)
{
    self->vtable = &DAT_143096f28;
    self->vtable10 = &DAT_143096f98;
    RefCounted_142832bc0* p = static_cast<RefCounted_142832bc0*>(BSBloodSplatterShader_spDefaultFlareTexture);
    BSBloodSplatterShader_pInstance = nullptr;
    if (p != nullptr) {
        BSBloodSplatterShader_spDefaultFlareTexture = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
    }
    BSShader_dtor(self);
}
}   // namespace f4m_142832bc0

// @f4 0x142832c10
// BSBloodSplatterShader::RestoreTechnique   bsbloodsplattershader.cpp:123
namespace f4m_142832c20 {
struct BloodSplatterShaderState_142832c20 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    char unknown1[0x1c];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }

    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct BloodSplatterShaderContext_142832c20 {
    char unknown[0x1b70];
    BloodSplatterShaderState_142832c20 state;
};

extern __declspec(thread) BloodSplatterShaderContext_142832c20* BSGraphics_pCurContext;
extern BloodSplatterShaderContext_142832c20* BSGraphics_pDefaultContext;

struct BSBloodSplatterShader {
    void BSBloodSplatterShader_RestoreTechnique();
};

void BSShader_EndTechnique(BSBloodSplatterShader* shader);

void BSBloodSplatterShader::BSBloodSplatterShader_RestoreTechnique()
{
    BloodSplatterShaderContext_142832c20* context = BSGraphics_pCurContext;
    BloodSplatterShaderState_142832c20& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(0);

    context = BSGraphics_pCurContext;
    BloodSplatterShaderState_142832c20& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    BSShader_EndTechnique(this);
}
}   // namespace f4m_142832c20

// @f4 0x142832ca0
// BSBloodSplatterShader::SetupTechnique   bsbloodsplattershader.cpp:76
namespace f4m_142832cb0 {
struct Texture;

struct RendererState {
  unsigned int dirtyFlags;  // +0x00
  unsigned int reserved04[5];
  unsigned int dirtyFlags2;  // +0x18
  unsigned int reserved1c[35];
  unsigned int stateA8;  // +0xa8
  unsigned int reservedAc[7];
  unsigned int stateC8;  // +0xc8
  unsigned int reservedCc[168];
  unsigned int state36C;  // +0x36c
  unsigned int reserved370[15];
  unsigned int state3AC;  // +0x3ac
};

struct RendererGlobals {
  char reserved[0x1b70];
  RendererState state;
};

struct ThreadData {
  RendererGlobals* renderer;
};

extern __declspec(thread) ThreadData BSGraphics_pCurContext;

extern RendererGlobals* BSGraphics_pDefaultContext;
extern int BSBloodSplatterShader_iAdaptedLightRenderTarget;
extern char BSGraphics_gRenderTargetManager;
extern char BSGraphics_gRenderer;
struct TexHolder {
  char reserved[0x38];
  Texture* texture;
};
extern TexHolder* DAT_146541fc0;

unsigned int BSBloodSplatterShaderMacros_GetVertexShaderID(unsigned int pass);
unsigned int BSBloodSplatterShaderMacros_GetPixelShaderID(unsigned int pass);
void BSGraphics_Renderer_SetTexture(void* renderer, unsigned int slot, Texture* tex);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* mgr, unsigned int a, int b, bool c);

struct BSShader {
  virtual ~BSShader();
  virtual void Reserved1();
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
  char reserved[0x118 - 8];
 protected:
  bool BeginTechnique(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
};

struct BSBloodSplatterShader : BSShader {
  unsigned int uiCurrentTechniqueID;
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

inline RendererState& GetState() {
  RendererGlobals* g = BSGraphics_pCurContext.renderer;
  if (g) return g->state;
  return BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142832cb0
bool BSBloodSplatterShader::SetupTechnique(unsigned int auiCurrentPass) {
  unsigned int zero = 0;
  unsigned int vs = BSBloodSplatterShaderMacros_GetVertexShaderID(auiCurrentPass);
  unsigned int ps = BSBloodSplatterShaderMacros_GetPixelShaderID(auiCurrentPass);
  bool ok = BeginTechnique(vs, 0, 0, ps);
  if (ok) {
    if (auiCurrentPass == 0) {
      RendererState& s = GetState();
      if (s.stateC8 != 3) {
        s.dirtyFlags |= 0x10;
        s.stateC8 = 3;
      }
      RendererState& t = GetState();
      if (t.stateA8) {
        t.stateA8 = zero;
        t.dirtyFlags |= 4;
      }
    } else if (auiCurrentPass == 1) {
      int targetCount = BSBloodSplatterShader_iAdaptedLightRenderTarget;
      if (targetCount > 0) {
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, auiCurrentPass + 2, targetCount, false);
      } else {
        Texture* tex = DAT_146541fc0 ? DAT_146541fc0->texture : 0;
        BSGraphics_Renderer_SetTexture(&BSGraphics_gRenderer, 3, tex);
      }
      RendererState& s = GetState();
      if (s.state36C != zero) {
        s.dirtyFlags2 |= 8;
        s.state36C = zero;
      }
      if (s.state3AC != 1) {
        s.dirtyFlags2 |= 8;
        s.state3AC = 1;
      }
      RendererState& u = GetState();
      if (u.stateC8 != 5) {
        u.dirtyFlags |= 0x10;
        u.stateC8 = 5;
      }
      RendererState& v = GetState();
      if (v.stateA8 != zero) {
        v.stateA8 = zero;
        v.dirtyFlags |= 4;
      }
    }
    uiCurrentTechniqueID = auiCurrentPass;
  }
  return ok;
}
}   // namespace f4m_142832cb0

// @f4 0x142833430
// BSBloodSplatterShader::RestoreGeometry   bsbloodsplattershader.cpp:209
namespace f4m_142833440 {
class BSRenderPass;

class BSBloodSplatterShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSBloodSplatterShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_142833440

// @f4 0x142833440
// BSBloodSplatterShader::GetTechniqueName   bsbloodsplattershader.cpp:220
namespace f4m_142833450 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// src: RTTI (class name)
class BSBloodSplatterShader
{
public:
    void BSBloodSplatterShader_GetTechniqueName(uint32_t technique, char* buffer, uint32_t bufferSize);
};

// Virtual slot 9: writes the technique's name ("BloodSplatter", plus "Flare" for technique 1).
void BSBloodSplatterShader::BSBloodSplatterShader_GetTechniqueName(uint32_t technique, char* buffer, uint32_t bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "BloodSplatter");
    if (technique == 1)
        strcat_s(buffer, bufferSize, "Flare");
}
}   // namespace f4m_142833450

// @f4 0x1428337b0
// <lambda_fcd1d6f33c3050755db104b5371fd506>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428337c0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fcd1d6f3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428337c0

// @f4 0x142833840
// <lambda_9af8c162adef7d79984b3aba5dcb7309>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142833850 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9af8c162_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142833850

// @f4 0x142833860
// <lambda_9af8c162adef7d79984b3aba5dcb7309>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142833870 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_9af8c162(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142833870

// @f4 0x142833890
// BSBloodSplatterShader::`scalar deleting destructor'
namespace f4m_1428338a0 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-reference deleting cleanup. Target uses global retention and dual vtable ABI prefix.
struct Ref {virtual void slot0();virtual void DeleteThis();long count;};extern Ref* BSBloodSplatterShader_spDefaultFlareTexture;extern void* BSBloodSplatterShader_pInstance;
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
extern const unsigned char DAT_143096f28[],DAT_143096f98[];
// src: RTTI BSBloodSplatterShader primary and BSReloadShaderI groups. Explicit ABI prefix view.
struct BSBloodSplatterShader {const void* vtable0;void* field8;const void* vtable10;void BSShader_dtor();BSBloodSplatterShader* BSBloodSplatterShader_scalar_deleting_destructor(unsigned);};
BSBloodSplatterShader* BSBloodSplatterShader::BSBloodSplatterShader_scalar_deleting_destructor(unsigned flags){vtable0=DAT_143096f28;vtable10=DAT_143096f98;Ref* p=BSBloodSplatterShader_spDefaultFlareTexture;BSBloodSplatterShader_pInstance=0;if(p){BSBloodSplatterShader_spDefaultFlareTexture=0;if(!_InterlockedDecrement(&p->count))p->DeleteThis();}BSShader_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_1428338a0

// @f4 0x142833960
// BSShaderUtil::GetXMFromNi   bsshaderutil.h:247
namespace f4m_142833970 {
struct NiTransform {
	__m128 m_Rotate[3];
	__m128 m_Translate; // translation xyz, scale in w
};

namespace DirectX {
struct XMMATRIX {
	__m128 r[4];
};
}

struct ShaderState {
	__m128 unk[0x6b];
	__m128 cameraPos;
};

struct RenderGlobals {
	char unk[0x1b70];
	ShaderState state;
};

struct BSShaderUtil {
	static DirectX::XMMATRIX GetXMFromNi(const NiTransform& kNi);
};

extern __declspec(align(16)) const __m128 DirectX_g_XMOne;
extern RenderGlobals* BSGraphics_pDefaultContext;
extern __declspec(thread) RenderGlobals* BSGraphics_pCurContext;

inline ShaderState* GetState()
{
	if (BSGraphics_pCurContext)
		return &BSGraphics_pCurContext->state;
	return &BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142833970
DirectX::XMMATRIX BSShaderUtil::GetXMFromNi(const NiTransform& kNi)
{
	__m128 trans = kNi.m_Translate;
	ShaderState* s = GetState();
	__m128 scale = _mm_shuffle_ps(trans, trans, 0xff);
	DirectX::XMMATRIX m;
	__m128 t = _mm_sub_ps(trans, s->cameraPos);
	t = _mm_shuffle_ps(t, t, 0x27);
	t = _mm_move_ss(t, DirectX_g_XMOne);
	m.r[1] = _mm_mul_ps(kNi.m_Rotate[1], scale);
	m.r[0] = _mm_mul_ps(kNi.m_Rotate[0], scale);
	m.r[3] = _mm_shuffle_ps(t, t, 0x27);
	m.r[2] = _mm_mul_ps(kNi.m_Rotate[2], scale);
	return m;
}
}   // namespace f4m_142833970

// @f4 0x1428339e0
// ShadowSceneNode::QAverageLightPos   shadowscenenode.h:439
namespace f4m_1428339f0 {
struct Obj { char m_pad[1]; };
Obj* ShadowSceneNode_QAverageLightPos(Obj* self) { return (Obj*)((char*)self + 0x218); }
}   // namespace f4m_1428339f0

// @f4 0x1428339f0
// BSShader::QBSGraphicsTexture   bsshader.h:192
namespace f4m_142833a00 {
// An object with a pointer at +0x38.
struct Holder_142833a00
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* m_value;  // 38
};

// Returns the object's pointer at +0x38, or null when there is no object.
void* BSShader_QBSGraphicsTexture(const Holder_142833a00* a_holder)
{
	return a_holder ? a_holder->m_value : 0;
}
}   // namespace f4m_142833a00

// @f4 0x142833a00
// ImageSpaceTexture::QIsRenderTarget   imagespacetexture.h:80
namespace f4m_142833a10 {
// An object with a signed 32-bit value at +0x10.
struct Signed_142833a10
{
	void* unk00;
	void* unk08;
	int m_value;  // 10

	int ImageSpaceTexture_QIsRenderTarget();
};

// Is the value zero or more?
int Signed_142833a10::ImageSpaceTexture_QIsRenderTarget()
{
	return m_value >= 0;
}
}   // namespace f4m_142833a10

// @f4 0x142833a10
// BSShaderUtil::SetW   bsshaderutil.h:241
namespace f4m_142833a20 {
// Replaces the w component of a with the x component of b.
__m128 BSShaderUtil_SetW(const __m128* a, const __m128* b)
{
    __m128 r = _mm_shuffle_ps(*a, *a, 0x27);
    r = _mm_move_ss(r, *b);
    return _mm_shuffle_ps(r, r, 0x27);
}
}   // namespace f4m_142833a20

// @f4 0x142b4bcb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bcc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bcc0

// @f4 0x142b4bcc0
// `dynamic initializer for 'BSBloodSplatterShader::spDefaultFlareTexture''   bsbloodsplattershader.cpp:36
namespace f4m_142b4bcd0 {
void atexit_f(void (*)());
void destroy_spDefaultFlareTexture();

void init_spDefaultFlareTexture()
{
    atexit_f(destroy_spDefaultFlareTexture);
}
}   // namespace f4m_142b4bcd0

// @f4 0x142c093e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c093f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c093f0

// @f4 0x142c093f0
// `dynamic atexit destructor for 'BSBloodSplatterShader::spDefaultFlareTexture''
namespace f4m_142c09400 {
struct RefObject_142c09400
{
    virtual ~RefObject_142c09400();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09400* BSBloodSplatterShader_spDefaultFlareTexture;

void destroy_spDefaultFlareTexture()
{
    RefObject_142c09400* object = BSBloodSplatterShader_spDefaultFlareTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09400
