#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x140648de0
// Precipitation::RenderOcclusionMap   precipitation.cpp:351
namespace f4m_140648df0 {
extern "C" long _InterlockedIncrement(long volatile *);

class NiCamera {
public:
  void *vtbl;
  volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->m_uiRefCount);
  }
  NiPointer(const NiPointer &arPointer) {
    T *pObject = arPointer.m_pObject;
    if (pObject)
      _InterlockedIncrement(&pObject->m_uiRefCount);
    m_pObject = pObject;
  }
  ~NiPointer();
};

class BSParticleShaderCubeEmitter;
class BSParticleShaderProperty {
public:
  char pad[0x70];
  BSParticleShaderCubeEmitter *pEmitter;
};
class BSGeometry {
public:
  char pad[0x138];
  BSParticleShaderProperty *pShaderProperty;
};

class Precipitation {
public:
  struct OcclusionMapData {
    char pad[0x40];
    NiPointer<NiCamera> spCamera;
    char pad48[0x18];
  };
  char pad0[0x10];
  OcclusionMapData kOcclusionData;
  char pad70[0x10];
  BSGeometry *spCurrentPrecip;

  static void RenderOcclusionMap();

private:
  void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter *apEmitter);
  void ComputeProjection(NiPointer<NiCamera> aspCamera) const;
};

struct SkyObjectData {
  char pad[0x20];
  struct Inner {
    char pad[0x48];
    int iCount;
  } *pInner;
};
struct SkyObject {
  char pad[0xfb8];
  SkyObjectData *pData;
};

class Sky {
public:
  static Sky *GetInstance();
  SkyObjectData *GetData() const { return pObject ? pObject->pData : 0; }
  char pad[0x48];
  SkyObject *pObject;
  char pad50[0x50];
  Precipitation *pPrecipitation;
};

struct PrecipSettings {
  char pad[0x2f8];
  float fValue;
};

namespace BSGraphics {
enum SetRenderTargetMode {};
enum ClearDepthStencilTarget {};
class Renderer {
public:
  void SetClearColor(float r, float g, float b, float a);
  void ClearDepthStencil(ClearDepthStencilTarget aeClearFlags);
  void Flush();
  void RestorePreviousClearColor();
};
class RenderTargetManager {
public:
  void AcquireRenderTarget(int aRenderTarget);
  void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);
  void SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abUseHTILE);
  void SetCurrentViewportForceToRenderTargetDimensions();
  void ReleaseRenderTarget(int aRenderTarget);
};
}

extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer *self);
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer *self);
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool Precipitation_bRainOcclusion;
extern const float DAT_142c48d60;
extern bool Precipitation_bClearOcclusionMap;
extern PrecipSettings *BSShaderManager_St;

// src: PC_PDB_2019 0x140648df0
void Precipitation::RenderOcclusionMap() {
  Sky *pSky = Sky::GetInstance();
  Precipitation *pPrecip = pSky->pPrecipitation;
  if (Precipitation_bRainOcclusion) {
    SkyObjectData *pData = pSky->pObject ? pSky->pObject->pData : 0;
    BSParticleShaderCubeEmitter *pEmitter = 0;
    bool bEmpty = pData && pData->pInner->iCount == 0;
    if (!(0.0f >= BSShaderManager_St->fValue) || (bEmpty && pPrecip->spCurrentPrecip)) {
      if (pPrecip->spCurrentPrecip)
        pEmitter = pPrecip->spCurrentPrecip->pShaderProperty->pEmitter;
      pPrecip->RenderOcclusionMapImpl(pEmitter);
    }
  } else {
    if (Precipitation_bClearOcclusionMap) {
      BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
      BSGraphics_gRenderer.SetClearColor(DAT_142c48d60, DAT_142c48d60, DAT_142c48d60, DAT_142c48d60);
      BSGraphics_gRenderTargetManager.AcquireRenderTarget(0x56);
      BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x56, (BSGraphics::SetRenderTargetMode)0);
      BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(8, (BSGraphics::SetRenderTargetMode)0, 0, false);
      BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
      BSGraphics_gRenderer.ClearDepthStencil((BSGraphics::ClearDepthStencilTarget)3);
      BSGraphics_gRenderer.Flush();
      BSGraphics_gRenderer.RestorePreviousClearColor();
      BSGraphics_gRenderTargetManager.ReleaseRenderTarget(0x56);
      BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
      Precipitation_bClearOcclusionMap = false;
    }
    pPrecip->ComputeProjection(pPrecip->kOcclusionData.spCamera);
  }
}
}   // namespace f4m_140648df0

// @f4 0x140648f70
// Precipitation::ToggleRainOcclusion   precipitation.cpp:343
namespace f4m_140648f80 {
// Flips the flag at Precipitation_bRainOcclusion and, when that leaves it clear, sets the byte at Precipitation_bClearOcclusionMap.
// That second byte is only ever tested against zero and then written back as zero by the routine
// that runs while the first flag is clear, so this leaves a request behind for that routine to
// pick up: the flag is what selects the path, the byte is the one-shot that says the path changed.
// Both globals are moved byte-wide at every site that touches them, are only ever compared against
// zero and are only ever written zero or one, which is what makes them flags rather than counters;
// nothing here says what either one reports on.
// src: reasoned name (flipping the flag and leaving the one-shot is all this function does). The
// shared symbol map names neither global, the function has no owner and touches no string.

extern bool Precipitation_bRainOcclusion;      // flipped here; elsewhere its value selects between two paths
extern bool Precipitation_bClearOcclusionMap;      // set here; tested and cleared by the routine that handles a clear

void ToggleFlagAndArmOneShot()
{
    bool flipped = Precipitation_bRainOcclusion == 0;

    Precipitation_bRainOcclusion = flipped;

    if (!flipped) {
        Precipitation_bClearOcclusionMap = 1;
    }
}
}   // namespace f4m_140648f80

// @f4 0x140648fa0
// Precipitation::ToggleRainSplashes   precipitation.cpp:403
namespace f4m_140648fb0 {
extern uint8_t bRainSplash;
extern uint8_t DAT_1438c9fb0;

void SettingHandlerMap_SettingUpdated(void* object);

void Precipitation_ToggleRainSplashes()
{
    bool flag = (DAT_1438c9fb0 == 0);
    DAT_1438c9fb0 = flag;
    SettingHandlerMap_SettingUpdated(&bRainSplash);
}
}   // namespace f4m_140648fb0

// @f4 0x140648fc0
// Precipitation::SetWetnessEnvMap   precipitation.cpp:589
namespace f4m_140648fd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x70];
    void* m70;
    unsigned char m78;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x320];
    Object5* m320;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern Object3* BSShaderManager_St;
extern Object4* DAT_146541fc8;
void* BSResource_RHandleType_op_assign(void*, int);
void* BSFixedString_op_assign(void*, Object2*);
void* BSFixedString_QString(void*);
int BSFixedString_QLength(void*);
void* BSTextureDB_Request(void*, void*, unsigned char, unsigned char, int, int, unsigned char, unsigned char, unsigned char);

void Precipitation_SetWetnessEnvMap(Object* apArg1, Object2* apArg2)
{
    if ((void*)apArg2->m0 != (void*)apArg1->m70)
    {
        BSFixedString_op_assign(&apArg1->m70, apArg2);
        BSResource_RHandleType_op_assign(&apArg1->m78, 0);
        Object3* value1 = BSShaderManager_St;
        Object4* value2 = DAT_146541fc8;
        Object5* value3 = value1->m320;
        if ((void*)value3 != (void*)value2)
        {
            Object5* value4 = value3;
            if (value2 != 0)
            {
                _InterlockedIncrement((long*)&value2->m8);
            }
            value1->m320 = (Object5*)value2;
            if (value4 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value4->m8);
                if (count0 == 0)
                {
                    void* vtable = *(void**)value4;
                    ((void(*)(void*))(((void**)vtable)[1]))(value4);
                }
            }
        }
        if (BSFixedString_QLength(&apArg1->m70) != 0)
        {
            BSTextureDB_Request((BSFixedString_QString(&apArg1->m70)), &apArg1->m78, 1, 1, 0, 0, 0, 1, 1);
        }
    }
}
}   // namespace f4m_140648fd0

// @f4 0x140649080
// Precipitation::UpdateWetnessEnvMap   precipitation.cpp:608
namespace f4m_140649090 {
struct RefCountedObject_140649090 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct SourceObject_140649090 {
    uint8_t unk00[0xc];
    uint32_t flags;
    uint8_t unk10[0x10];
    RefCountedObject_140649090* child;
};

struct Object_140649090 {
    uint8_t unk00[0x78];
    SourceObject_140649090* source;
};

struct Globals_140649090 {
    uint8_t unk00[0x320];
    RefCountedObject_140649090* current;
};

extern void* BSShaderManager_St;

void BSResource_RHandleType_op_assign(SourceObject_140649090** field, int32_t arg);

void Precipitation_UpdateWetnessEnvMap(Object_140649090* object)
{
    SourceObject_140649090* __restrict source = object->source;
    SourceObject_140649090** field = &object->source;

    if (!source)
        return;
    if ((0x70000000 & source->flags) != 0x30000000)
        return;

    SourceObject_140649090* __restrict current = *field;
    Globals_140649090* globals = (Globals_140649090*)BSShaderManager_St;
    RefCountedObject_140649090* previous = globals->current;
    RefCountedObject_140649090* incoming = current->child;

    if (previous != incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        (&globals->current)[0] = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    return BSResource_RHandleType_op_assign(field, 0);
}
}   // namespace f4m_140649090

// @f4 0x140649100
// Precipitation::Precipitation   precipitation.cpp:85
namespace f4m_140649110 {
uint64_t Precipitation_OcclusionMapData_ctor(uint64_t);
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142cbfa48[];
extern float DAT_142c5bf78;
extern float Precipitation_fCurrentCubeSize;

uint64_t Precipitation_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142cbfa48);
    Precipitation_OcclusionMapData_ctor((arg1 + 16));
    BSFixedString_ctor(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
    const float value7 = DAT_142c5bf78;
    *reinterpret_cast<uint32_t*>(arg1 + 0x90) = 0x45800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0x3f800000;
    Precipitation_fCurrentCubeSize = value7;
    return arg1;
}
}   // namespace f4m_140649110

// @f4 0x140649280
// Precipitation::OcclusionMapData::OcclusionMapData   precipitation.cpp:93
namespace f4m_140649290 {
struct OcclusionMapData;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct OcclusionMapData
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    Object5* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x554];
    int m560; // +0x560
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
Object2* NiCamera_ctor(void*);
void* BSCullingProcess_ctor(void*, int);
Object4* BSShaderAccumulator_ctor(void*, int);

void* Precipitation_OcclusionMapData_ctor(OcclusionMapData* apThis)
{
    apThis->m40 = 0;
    apThis->m48 = 0;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_Allocate(DAT_1438cc980, 0x1a0, 0, 0);
    void* value4;
    if (result2 != 0)
    {
        void* result3 = BSCullingProcess_ctor(result2, 0);
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apThis->m58 = value4;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = MemoryManager_Allocate(DAT_1438cc980, 0x1a0, 0x10, 1);
    Object2* value8;
    if (result5 != 0)
    {
        Object2* result6 = (Object2*)NiCamera_ctor(result5);
        value8 = result6;
    }
    else
    {
        value8 = 0;
    }
    if ((void*)apThis->m40 != (void*)value8)
    {
        Object3* value10 = apThis->m40;
        if (value8 != 0)
        {
            void* value9 = apThis->m40;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object3*)value9;
        }
        apThis->m40 = (Object3*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result9 = MemoryManager_Allocate(DAT_1438cc980, 0x590, 0, 0);
    Object4* value15 = 0;
    if (result9 != 0)
    {
        Object4* result10 = (Object4*)(BSShaderAccumulator_ctor(result9, 0x63));
        value15 = result10;
    }
    if ((void*)apThis->m48 != (void*)value15)
    {
        Object5* value17 = apThis->m48;
        if (value15 != 0)
        {
            void* value16 = apThis->m48;
            _InterlockedIncrement((long*)&value15->m8);
            value17 = (Object5*)value16;
        }
        apThis->m48 = (Object5*)value15;
        if (value17 != 0)
        {
            if (_InterlockedDecrement((long*)&value17->m8) == 0)
            {
                value17->vf1();
            }
        }
    }
    apThis->m48->m560 = 0xe;
    return apThis;
}
}   // namespace f4m_140649290

// @f4 0x1406493f0
// Precipitation::OcclusionMapData::~OcclusionMapData   precipitation.cpp:104
namespace f4m_140649400 {
struct RefTarget_140649400 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                    
};

struct Slot58Object_140649400 {
    virtual void unk00() = 0;         
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void unkc0(int flags) = 0;
};

struct MainObject_140649400 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint64_t unk38;                   
    RefTarget_140649400* field40;     
    RefTarget_140649400* field48;     
    uint64_t unk50;                   
    Slot58Object_140649400* field58;  
};

void Precipitation_OcclusionMapData_dtor(MainObject_140649400* object)
{
    Slot58Object_140649400* slot58 = object->field58;
    if (slot58)
        slot58->unkc0(1);

    RefTarget_140649400* first = object->field40;
    if (first) {
        object->field40 = 0;
        long count = _InterlockedDecrement(&first->refCount);
        if (count == 0)
            first->unk08();
    }

    RefTarget_140649400* second = object->field48;
    if (second) {
        long count = _InterlockedDecrement(&second->refCount);
        if (count == 0)
            second->unk08();
    }

    RefTarget_140649400* third = object->field40;
    if (third) {
        long count = _InterlockedDecrement(&third->refCount);
        if (count == 0)
            third->unk08();
    }
}
}   // namespace f4m_140649400

// @f4 0x140649a60
// Precipitation::FlushAll   precipitation.cpp:619
namespace f4m_140649a70 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();      // +0x08
    void DecRefCount()
    {
        if (!AtomicDecrement(&m_uiRefCount))
            DeleteThis();
    }
    volatile long m_uiRefCount;     // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void DetachChild(NiAVObject* pChild);   // +0x1E8
};

extern NiNode* Main_spWeatherRoot;

class Precipitation
{
public:
    virtual ~Precipitation();
    void FlushAll();

    char pad08[8];                          // 0x08 (alignment gap before kOcclusionData)
    char kOcclusionData[0x60];              // 0x10
    void* WaterEnvMapName;                  // 0x70
    void* hWaterEnvMapTexture;              // 0x78
    NiPointer<BSGeometry> spCurrentPrecip;  // 0x80
    NiPointer<BSGeometry> spLastPrecip;     // 0x88
    float fLastCubeSize;                    // 0x90
    float fCurrentParticleDensity;          // 0x94
    float fLastParticleDensity;             // 0x98
    float PrevWetness;                      // 0x9c
};

// src: PC_PDB_2019 0x140649a70
void Precipitation::FlushAll()
{
    if (spLastPrecip)
    {
        if (Main_spWeatherRoot)
            Main_spWeatherRoot->DetachChild(spLastPrecip);
        spLastPrecip = 0;
    }
    if (spCurrentPrecip)
    {
        if (Main_spWeatherRoot)
            Main_spWeatherRoot->DetachChild(spCurrentPrecip);
        spCurrentPrecip = 0;
    }
}
}   // namespace f4m_140649a70

// @f4 0x14064a710
// `anonymous namespace'::UpdateParticles   precipitation.cpp:124
namespace f4m_14064a720 {
class NiCamera;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool abAppCulled);
};

class BSGeometry : public NiAVObject {
};

class Sky {
public:
    enum {
        kFlagParticlesActive = 0x100000
    };

    static Sky* GetInstance();

    uint32_t uiUnknown000;
    uint32_t uiUnknown004;
    uint32_t uiUnknown008;
    uint32_t uiUnknown00C;
    uint32_t uiUnknown010;
    uint32_t uiUnknown014;
    uint32_t uiUnknown018;
    uint32_t uiUnknown01C;
    uint32_t uiUnknown020;
    uint32_t uiUnknown024;
    uint32_t uiUnknown028;
    uint32_t uiUnknown02C;
    uint32_t uiUnknown030;
    uint32_t uiUnknown034;
    uint32_t uiUnknown038;
    uint32_t uiUnknown03C;
    uint32_t uiUnknown040;
    uint32_t uiUnknown044;
    uint32_t uiUnknown048;
    uint32_t uiUnknown04C;
    uint32_t uiUnknown050;
    uint32_t uiUnknown054;
    uint32_t uiUnknown058;
    uint32_t uiUnknown05C;
    uint32_t uiUnknown060;
    uint32_t uiUnknown064;
    uint32_t uiUnknown068;
    uint32_t uiUnknown06C;
    uint32_t uiUnknown070;
    uint32_t uiUnknown074;
    uint32_t uiUnknown078;
    uint32_t uiUnknown07C;
    uint32_t uiUnknown080;
    uint32_t uiUnknown084;
    uint32_t uiUnknown088;
    uint32_t uiUnknown08C;
    uint32_t uiUnknown090;
    uint32_t uiUnknown094;
    uint32_t uiUnknown098;
    uint32_t uiUnknown09C;
    uint32_t uiUnknown0A0;
    uint32_t uiUnknown0A4;
    uint32_t uiUnknown0A8;
    uint32_t uiUnknown0AC;
    uint32_t uiUnknown0B0;
    uint32_t uiUnknown0B4;
    uint32_t uiUnknown0B8;
    uint32_t uiUnknown0BC;
    uint32_t uiUnknown0C0;
    uint32_t uiUnknown0C4;
    uint32_t uiUnknown0C8;
    uint32_t uiUnknown0CC;
    uint32_t uiUnknown0D0;
    uint32_t uiUnknown0D4;
    uint32_t uiUnknown0D8;
    uint32_t uiUnknown0DC;
    uint32_t uiUnknown0E0;
    uint32_t uiUnknown0E4;
    uint32_t uiUnknown0E8;
    uint32_t uiUnknown0EC;
    uint32_t uiUnknown0F0;
    uint32_t uiUnknown0F4;
    uint32_t uiUnknown0F8;
    uint32_t uiUnknown0FC;
    uint32_t uiUnknown100;
    uint32_t uiUnknown104;
    uint32_t uiUnknown108;
    uint32_t uiUnknown10C;
    uint32_t uiUnknown110;
    uint32_t uiUnknown114;
    uint32_t uiUnknown118;
    uint32_t uiUnknown11C;
    uint32_t uiUnknown120;
    uint32_t uiUnknown124;
    uint32_t uiUnknown128;
    uint32_t uiUnknown12C;
    uint32_t uiUnknown130;
    uint32_t uiUnknown134;
    uint32_t uiUnknown138;
    uint32_t uiUnknown13C;
    uint32_t uiUnknown140;
    uint32_t uiUnknown144;
    uint32_t uiUnknown148;
    uint32_t uiUnknown14C;
    uint32_t uiUnknown150;
    uint32_t uiUnknown154;
    uint32_t uiUnknown158;
    uint32_t uiUnknown15C;
    uint32_t uiUnknown160;
    uint32_t uiUnknown164;
    uint32_t uiUnknown168;
    uint32_t uiUnknown16C;
    uint32_t uiUnknown170;
    uint32_t uiUnknown174;
    uint32_t uiUnknown178;
    uint32_t uiUnknown17C;
    uint32_t uiUnknown180;
    uint32_t uiUnknown184;
    uint32_t uiUnknown188;
    uint32_t uiUnknown18C;
    uint32_t uiUnknown190;
    uint32_t uiUnknown194;
    uint32_t uiUnknown198;
    uint32_t uiUnknown19C;
    uint32_t uiUnknown1A0;
    uint32_t uiUnknown1A4;
    uint32_t uiUnknown1A8;
    uint32_t uiUnknown1AC;
    uint32_t uiUnknown1B0;
    uint32_t uiUnknown1B4;
    uint32_t uiUnknown1B8;
    uint32_t uiUnknown1BC;
    uint32_t uiUnknown1C0;
    uint32_t uiUnknown1C4;
    uint32_t uiUnknown1C8;
    uint32_t uiUnknown1CC;
    uint32_t uiUnknown1D0;
    uint32_t uiUnknown1D4;
    uint32_t uiUnknown1D8;
    uint32_t uiUnknown1DC;
    uint32_t uiUnknown1E0;
    uint32_t uiUnknown1E4;
    uint32_t uiUnknown1E8;
    uint32_t uiUnknown1EC;
    uint32_t uiUnknown1F0;
    uint32_t uiUnknown1F4;
    uint32_t uiUnknown1F8;
    uint32_t uiUnknown1FC;
    uint32_t uiUnknown200;
    uint32_t uiUnknown204;
    uint32_t uiUnknown208;
    uint32_t uiUnknown20C;
    uint32_t uiUnknown210;
    uint32_t uiUnknown214;
    uint32_t uiUnknown218;
    uint32_t uiUnknown21C;
    uint32_t uiUnknown220;
    uint32_t uiUnknown224;
    uint32_t uiUnknown228;
    uint32_t uiUnknown22C;
    uint32_t uiUnknown230;
    uint32_t uiUnknown234;
    uint32_t uiUnknown238;
    uint32_t uiUnknown23C;
    uint32_t uiUnknown240;
    uint32_t uiUnknown244;
    uint32_t uiUnknown248;
    uint32_t uiUnknown24C;
    uint32_t uiUnknown250;
    uint32_t uiUnknown254;
    uint32_t uiUnknown258;
    uint32_t uiUnknown25C;
    uint32_t uiUnknown260;
    uint32_t uiUnknown264;
    uint32_t uiUnknown268;
    uint32_t uiUnknown26C;
    uint32_t uiUnknown270;
    uint32_t uiUnknown274;
    uint32_t uiUnknown278;
    uint32_t uiUnknown27C;
    uint32_t uiUnknown280;
    uint32_t uiUnknown284;
    uint32_t uiUnknown288;
    uint32_t uiUnknown28C;
    uint32_t uiUnknown290;
    uint32_t uiUnknown294;
    uint32_t uiUnknown298;
    uint32_t uiUnknown29C;
    uint32_t uiUnknown2A0;
    uint32_t uiUnknown2A4;
    uint32_t uiUnknown2A8;
    uint32_t uiUnknown2AC;
    uint32_t uiUnknown2B0;
    uint32_t uiUnknown2B4;
    uint32_t uiUnknown2B8;
    uint32_t uiUnknown2BC;
    uint32_t uiUnknown2C0;
    uint32_t uiUnknown2C4;
    uint32_t uiUnknown2C8;
    uint32_t uiUnknown2CC;
    uint32_t uiUnknown2D0;
    uint32_t uiUnknown2D4;
    uint32_t uiUnknown2D8;
    uint32_t uiUnknown2DC;
    uint32_t uiUnknown2E0;
    uint32_t uiUnknown2E4;
    uint32_t uiUnknown2E8;
    uint32_t uiUnknown2EC;
    uint32_t uiUnknown2F0;
    uint32_t uiUnknown2F4;
    uint32_t uiUnknown2F8;
    uint32_t uiUnknown2FC;
    uint32_t uiUnknown300;
    uint32_t uiUnknown304;
    uint32_t uiUnknown308;
    uint32_t uiUnknown30C;
    uint32_t uiUnknown310;
    uint32_t uiUnknown314;
    uint32_t uiUnknown318;
    float fParticleDensity;
    float fParticleFade;
    uint32_t uiUnknown324;
    uint32_t uiUnknown328;
    uint32_t uiUnknown32C;
    uint32_t uiUnknown330;
    uint32_t uiUnknown334;
    uint32_t uiUnknown338;
    uint32_t uiUnknown33C;
    uint32_t uiUnknown340;
    uint32_t uiUnknown344;
    uint32_t uiUnknown348;
    uint32_t uiUnknown34C;
    uint32_t uiUnknown350;
    uint32_t uiUnknown354;
    uint32_t uiUnknown358;
    uint32_t uiUnknown35C;
    uint32_t uiUnknown360;
    uint32_t uiUnknown364;
    uint32_t uiUnknown368;
    uint32_t uiUnknown36C;
    uint32_t uiUnknown370;
    uint32_t uiUnknown374;
    uint32_t uiUnknown378;
    uint32_t uiUnknown37C;
    uint32_t uiUnknown380;
    uint32_t uiUnknown384;
    uint32_t uiUnknown388;
    uint32_t uiUnknown38C;
    uint32_t uiUnknown390;
    uint32_t uiFlags;
};

class BGSShaderParticleGeometryData {
public:
    static void UpdateShaderGeometry(BSGeometry* apGeom, NiCamera* apCamera, float afDelta, float afCubeSize, float afDensity,
                                     float afParam1, float afParam2);
};

// The scene holder whose camera the particles are updated against.
struct CameraHolder {
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    NiCamera* pCamera;
};

extern CameraHolder* Main_spWorldRoot;
extern float DAT_143718b98;

void UpdateParticles_f(BSGeometry* apGeom, float afDensity, float afDelta, float afCubeSize);

// src: PC_PDB_2019 0x14064a720 (`anonymous namespace'::UpdateParticles)
void UpdateParticles_f(BSGeometry* apGeom, float afDensity, float afDelta, float afCubeSize) {
    if (apGeom) {
        if (!(afDensity > 0.0f)) {
            apGeom->SetAppCulled(true);
        } else {
            apGeom->SetAppCulled(false);
            float fParam1 = -1.0f;
            float fParam2 = -1.0f;
            if ((Sky::GetInstance()->uiFlags & Sky::kFlagParticlesActive) > 0) {
                fParam1 = DAT_143718b98 * Sky::GetInstance()->fParticleDensity;
                fParam2 = Sky::GetInstance()->fParticleFade;
            }
            BGSShaderParticleGeometryData::UpdateShaderGeometry(apGeom, Main_spWorldRoot->pCamera, afDelta, afCubeSize, afDensity,
                                                                fParam1, fParam2);
        }
    }
}
}   // namespace f4m_14064a720

// @f4 0x14064ae50
// BSCullingGroup::~BSCullingGroup   bscullingprocess.h:205
namespace f4m_14064ae60 {
struct TimedPart;
void BSTObjectArena_dtor(TimedPart* part) throw();

// One of the three 64-byte parts; ended by BSTObjectArena_dtor.
struct TimedPart {
    ~TimedPart() throw() { BSTObjectArena_dtor(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct SharedPart;
void BSTObjectArena_dtor_2(SharedPart* part) throw();

// The 56-byte part that comes before them; ended by BSTObjectArena_dtor_2.
struct SharedPart {
    ~SharedPart() throw() { BSTObjectArena_dtor_2(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// An object made of a shared part and three timed parts.
struct CompositeObject {
    ~CompositeObject() throw();

    void BSCullingGroup_Cleanup(bool unk1, bool unk2) throw();

    uint64_t unk00;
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
    SharedPart shared;
    TimedPart first;
    TimedPart second;
    TimedPart third;
};

// Shuts the object down, then ends its parts from the last to the first.
CompositeObject::~CompositeObject() throw()
{
    BSCullingGroup_Cleanup(true, true);
}
}   // namespace f4m_14064ae60

// @f4 0x14064b030
// Precipitation::`scalar deleting destructor'
namespace f4m_14064b040 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Precipitation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Precipitation_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Precipitation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14064b040

// @f4 0x14064b700
// BSCullingGroup::SetCamera   bscullingprocess.h:207
namespace f4m_14064b710 {
// Frustum plane: out-of-line default ctor NiPlane_ctor.
class Plane_FUN_141baac60 {
public:
    Plane_FUN_141baac60() throw();
    float normal[3];
    float constant;
};

struct FrustumPlanes {
    Plane_FUN_141baac60 planes[6];
    uint32_t activePlanes;
    uint32_t planeMask;
};

struct Camera {
    char prefix[0x70];
    char world;
    char padding[0xef];
    char frustum;
};

struct Owner {
    char prefix[0x160];
    Camera* camera;
};

void NiFrustumPlanes_Set(FrustumPlanes* planes, void* frustum, void* world) throw();
void BSCullingGroup_SetClipPlanes(Owner* owner, FrustumPlanes* planes) throw();

void BSCullingGroup_SetCamera(Owner* owner, Camera* camera) throw()
{
    owner->camera = camera;
    FrustumPlanes planes;
    planes.activePlanes = 0x3f;
    planes.planeMask = 0x3f;
    NiFrustumPlanes_Set(&planes, &camera->frustum, &camera->world);
    BSCullingGroup_SetClipPlanes(owner, &planes);
}
}   // namespace f4m_14064b710

// @f4 0x14064b8c0
// BSParticleShaderCubeEmitter::SetOcclusionWorldViewProj   bsparticleshaderemitter.h:278
namespace f4m_14064b8d0 {
struct SourceData
{
    __m128 data0;
    __m128 data1;
    __m128 data2;
    __m128 data3;
};

struct TargetData
{
    uint8_t unknown000[0xed0];
    __m128 data0;
    __m128 data1;
    __m128 data2;
    __m128 data3;
};

void BSParticleShaderCubeEmitter_SetOcclusionWorldViewProj(TargetData* object, const SourceData* source)
{
    object->data0 = source->data0;
    object->data1 = source->data1;
    object->data2 = source->data2;
    object->data3 = source->data3;
}
}   // namespace f4m_14064b8d0

// @f4 0x14064b930
// ShadowSceneNode::SetWetnessEnvMap   shadowscenenode.h:293
namespace f4m_14064b940 {
struct RefCounted_14064b940
{
    virtual void Unk00();
    virtual void Release();

    long refCount;              
};

struct Holder_14064b940
{
    uint8_t unk000[0x320];
    RefCounted_14064b940* object;   
};

void ShadowSceneNode_SetWetnessEnvMap(Holder_14064b940* holder, RefCounted_14064b940** source)
{
    RefCounted_14064b940* incoming = *source;
    RefCounted_14064b940* previous = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_14064b940

// @f4 0x14064b970
// BSCullingGroup::StartAdding   bscullingprocess.h:247
namespace f4m_14064b980 {
// BSCullingGroup::StartAdding  // src: PDB 1.10.155

struct BSCuller;
struct BSCullingGroup;

extern "C" BSCuller* BSTObjectArena_Reserve(void* arena);
extern "C" void BSCullingGroup_SetCamera(BSCullingGroup* group, const void* camera);

#pragma pack(push, 1)
struct GeometryFlags  // src: PDB 1.10.155 (BSCuller::GeometryFlags)
{
    bool bCullResults;
    bool bAlwaysRender;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
};
#pragma pack(pop)

struct BSCuller  // src: PDB 1.10.155
{
    char pad00[0x3060];
    GeometryFlags pFlags[512];
    void* pCompoundFrustum;
    unsigned int uiSize;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
    bool bIgnorePrecull;
};

struct CullerArena
{
    char arena[0x38];
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    char pad00[0x60];
    CullerArena kP1SubGroupA;
    CullerArena kNodeCuller;
    BSCuller* pCurN;
    CullerArena kP1GeomCuller;
    BSCuller* pCurP1;
    CullerArena kP2GeomCuller;
    BSCuller* pCurP2;
    char pad158[0x12];
    bool bIgnorePrecull;
};

void BSCullingGroup_StartAdding(BSCullingGroup* group, const void* apCamera)
{
    BSCuller* culler = BSTObjectArena_Reserve(&group->kNodeCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurN = culler;

    culler = BSTObjectArena_Reserve(&group->kP1GeomCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurP1 = culler;

    culler = BSTObjectArena_Reserve(&group->kP2GeomCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurP2 = culler;

    group->pCurN->bIgnorePrecull = group->bIgnorePrecull;
    group->pCurP1->bIgnorePrecull = group->bIgnorePrecull;
    group->pCurP2->bIgnorePrecull = group->bIgnorePrecull;
    BSCullingGroup_SetCamera(group, apCamera);
}
}   // namespace f4m_14064b980

// @f4 0x14064baf0
// DirectX::XMMatrixMultiplyTranspose   directxmathmatrix.inl:388
namespace f4m_14064bb00 {
struct Matrix4 {
    __m128 rows[4];
};

static inline __m128 TransformRow(__m128 row, const Matrix4& b)
{
    __m128 x = _mm_shuffle_ps(row, row, 0x00);
    __m128 y = _mm_shuffle_ps(row, row, 0x55);
    __m128 z = _mm_shuffle_ps(row, row, 0xaa);
    __m128 w = _mm_shuffle_ps(row, row, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(w, b.rows[3]), _mm_mul_ps(y, b.rows[1])), _mm_add_ps(_mm_mul_ps(z, b.rows[2]), _mm_mul_ps(x, b.rows[0])));
}

Matrix4 DirectX_XMMatrixMultiplyTranspose(const Matrix4& a, const Matrix4& b)
{
    __m128 r0 = TransformRow(a.rows[0], b);
    __m128 r1 = TransformRow(a.rows[1], b);
    __m128 r2 = TransformRow(a.rows[2], b);
    __m128 r3 = TransformRow(a.rows[3], b);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    Matrix4 result;
    result.rows[0] = r0;
    result.rows[1] = r1;
    result.rows[2] = r2;
    result.rows[3] = r3;
    return result;
}
}   // namespace f4m_14064bb00

// @f4 0x1429da3f0
// `dynamic initializer for 'Precipitation::kRainDirection''   precipitation.cpp:162
namespace f4m_1429da400 {
struct Vector_1429da400 {
    float x;
    float y;
    float z;
};
extern Vector_1429da400 NiPoint3_UNIT_Z;
extern Vector_1429da400 Precipitation_kRainDirection;

// Stores the negation of the vector at 0x1438487c0 at 0x1459db948.
void init_kRainDirection()
{
    Precipitation_kRainDirection.x = -NiPoint3_UNIT_Z.x;
    Precipitation_kRainDirection.y = -NiPoint3_UNIT_Z.y;
    Precipitation_kRainDirection.z = -NiPoint3_UNIT_Z.z;
}
}   // namespace f4m_1429da400

// @f4 0x1429da450
// `anonymous namespace'::`dynamic initializer for 'PrecipLoadArgs''   precipitation.cpp:79
namespace f4m_1429da460 {
extern unsigned char DAT_1459db940;
void atexit_f(void (*)());
void destroy_PrecipLoadArgs();

void init_PrecipLoadArgs()
{
    DAT_1459db940 = (DAT_1459db940 & 0xec) | 0x2c;
    atexit_f(destroy_PrecipLoadArgs);
}
}   // namespace f4m_1429da460

// @f4 0x142b70a60
// `anonymous namespace'::`dynamic atexit destructor for 'PrecipLoadArgs''
namespace f4m_142b70a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_PrecipLoadArgs()
{
}
}   // namespace f4m_142b70a70
