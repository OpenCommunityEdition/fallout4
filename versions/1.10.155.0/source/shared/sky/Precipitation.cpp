#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x140648cc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140648cd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140648cd0

// @f4 0x140648ce0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140648cf0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140648cf0

// @f4 0x140648d20
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::<lambda_b4f61d57904c0ffecd01dc78c216c0cd>   setting.h:704
namespace f4m_140648d30 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140648d30

// @f4 0x140648d40
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140648d50 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140648d50

// @f4 0x140648da0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140648db0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140648db0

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

// @f4 0x14064a820
// <lambda_cd9b7838a85eb8011814309a2399e090>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14064a830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_cd9b7838_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14064a830

// @f4 0x14064a8a0
// <lambda_6acb26fa7807579ddfe577e391fb2cf6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14064a8b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6acb26fa_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14064a8b0

// @f4 0x14064a930
// <lambda_60883165090b504b388d7d6c6882ca85>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14064a940 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_60883165_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14064a940

// @f4 0x14064a980
// <lambda_60883165090b504b388d7d6c6882ca85>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14064a990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60883165(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14064a990

// @f4 0x14064aa00
// <lambda_54240f4c24f9324b556146097053a3ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14064aa10 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_54240f4c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14064aa10

// @f4 0x14064aa20
// <lambda_54240f4c24f9324b556146097053a3ac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14064aa30 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_54240f4c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14064aa30

// @f4 0x14064ac30
// DirectX::XMFLOAT4A::XMFLOAT4A   directxmath.h:521
namespace f4m_14064ac40 {
// Returns the object itself.
void* DirectX_XMFLOAT4A_ctor(void* self) { return self; }
}   // namespace f4m_14064ac40

// @f4 0x14064ac40
// DirectX::XMFLOAT4X4::XMFLOAT4X4   directxmath.h:649
namespace f4m_14064ac50 {
// Returns the object itself.
void* DirectX_XMFLOAT4X4_ctor(void* self) { return self; }
}   // namespace f4m_14064ac50

// @f4 0x14064ac50
// DirectX::XMFLOAT4X4A::XMFLOAT4X4A   directxmath.h:665
namespace f4m_14064ac60 {
// Returns the object itself.
void* DirectX_XMFLOAT4X4A_ctor(void* self) { return self; }
}   // namespace f4m_14064ac60

// @f4 0x14064ac60
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::~BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>   bstobjectarena.h:149
namespace f4m_14064ac70 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

namespace CullingJob {
    // One group of objects a culling job tests (0x40 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SubGroup {
        // CullingJob::SubGroup::~SubGroup  // src: PC_PDB_2019
        ~SubGroup();
        uint8_t pad00[0x40];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x14064ac70
template <>
BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_14064ac70

// @f4 0x14064ad50
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::~BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>   bstobjectarena.h:149
namespace f4m_14064ad60 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

// A culler: tests objects against the view (0x3a70 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class BSCuller {
public:
    // BSCuller::~BSCuller  // src: PC_PDB_2019
    ~BSCuller();
    uint8_t pad0000[0x3a70];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x14064ad60
template <>
BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_14064ad60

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

// @f4 0x14064aea0
// NiPointer<BSGeometry>::operator=   nismartpointer.h:143
namespace f4m_14064aeb0 {
class RefCounted_14064aeb0
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;              // 0x08
};

class SmartPointer_14064aeb0
{
public:
    SmartPointer_14064aeb0& NiPointer_op_assign(RefCounted_14064aeb0* const& object);

    RefCounted_14064aeb0* pointer;
};

SmartPointer_14064aeb0& SmartPointer_14064aeb0::NiPointer_op_assign(RefCounted_14064aeb0* const& object)
{
    RefCounted_14064aeb0* old = pointer;
    RefCounted_14064aeb0* incoming = object;
    if (old != incoming)
    {
        if (incoming)
            incoming->IncRef();
        pointer = incoming;
        if (old)
            old->DecRef();
    }
    return *this;
}
}   // namespace f4m_14064aeb0

// @f4 0x14064aee0
// NiFrustumPlanes::operator=
namespace f4m_14064aef0 {
struct Value
{
    float element1;
    float element2;
    float element3;
    float element4;
    float element5;
    float element6;
    float element7;
    float element8;
    float element9;
    float element10;
    float element11;
    float element12;
    float element13;
    float element14;
    float element15;
    float element16;
    float element17;
    float element18;
    float element19;
    float element20;
    float element21;
    float element22;
    float element23;
    float element24;
    float element25;
    float element26;
    float element27;
    float element28;
};

Value* NiFrustumPlanes_op_assign(Value* destination, const Value* source)
{
    destination->element1 = source->element1;
    destination->element2 = source->element2;
    destination->element3 = source->element3;
    destination->element4 = source->element4;
    destination->element5 = source->element5;
    destination->element6 = source->element6;
    destination->element7 = source->element7;
    destination->element8 = source->element8;
    destination->element9 = source->element9;
    destination->element10 = source->element10;
    destination->element11 = source->element11;
    destination->element12 = source->element12;
    destination->element13 = source->element13;
    destination->element14 = source->element14;
    destination->element15 = source->element15;
    destination->element16 = source->element16;
    destination->element17 = source->element17;
    destination->element18 = source->element18;
    destination->element19 = source->element19;
    destination->element20 = source->element20;
    destination->element21 = source->element21;
    destination->element22 = source->element22;
    destination->element23 = source->element23;
    destination->element24 = source->element24;
    destination->element25 = source->element25;
    destination->element26 = source->element26;
    destination->element27 = source->element27;
    destination->element28 = source->element28;
    return destination;
}
}   // namespace f4m_14064aef0

// @f4 0x14064af90
// NiPlane::operator=
namespace f4m_14064afa0 {
struct Vector4 { float x,y,z,w; Vector4(const Vector4& other); };
Vector4::Vector4(const Vector4& other):x(other.x),y(other.y),z(other.z),w(other.w) {}
}   // namespace f4m_14064afa0

// @f4 0x14064afb0
// NiPointer<BSGeometry>::operator!=   nismartpointer.h:185
namespace f4m_14064afc0 {
class NiObject {
public:
    bool NiPointer_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::NiPointer_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_14064afc0

// @f4 0x14064afc0
// NiPointer<NiCamera>::operator*   nismartpointer.h:131
namespace f4m_14064afd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14064afd0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_times(Owner_14064afd0* p) { return p->value; }
}   // namespace f4m_14064afd0

// @f4 0x14064afd0
// BSCuller::`scalar deleting destructor'
namespace f4m_14064afe0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSCuller_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSCuller_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSCuller_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14064afe0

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

// @f4 0x14064b090
// CullingJob::SubGroup::`scalar deleting destructor'
namespace f4m_14064b0a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void CullingJob_SubGroup_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CullingJob_SubGroup_scalar_deleting_destructor(void* object, uint32_t flags)
{
    CullingJob_SubGroup_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14064b0a0

// @f4 0x14064b0f0
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::Allocate   bstobjectarena.h:160
namespace f4m_14064b100 {
class BSCullingGroup {
public:
    struct CullerArenaAlloc;
};

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    void* visibleSet;
    BSCullingGroup* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x14064b100
template <> BSCuller* BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace f4m_14064b100

// @f4 0x14064b150
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Clear   bstobjectarena.h:367
namespace f4m_14064b160 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

namespace CullingJob {
    // One group of objects a culling job tests (0x40 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SubGroup {
        // CullingJob::SubGroup::~SubGroup  // src: PC_PDB_2019
        ~SubGroup();
        uint8_t pad00[0x40];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14064b160
template <>
void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Clear(bool freePages)
{
    while (size) {
        front->~SubGroup();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<CullingJob::SubGroup*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_14064b160

// @f4 0x14064b290
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::Clear   bstobjectarena.h:367
namespace f4m_14064b2a0 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

// A culler: tests objects against the view (0x3a70 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class BSCuller {
public:
    // BSCuller::~BSCuller  // src: PC_PDB_2019
    ~BSCuller();
    uint8_t pad0000[0x3a70];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14064b2a0
template <>
void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Clear(bool freePages)
{
    while (size) {
        front->~BSCuller();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSCuller*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_14064b2a0

// @f4 0x14064b3d0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::ClearFront   bstobjectarena.h:346
namespace f4m_14064b3e0 {
extern "C" void CullingJob_SubGroup_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct FUN_14064b3e0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront(FUN_14064b3e0_Struct* self, uint8_t flag)
{
    CullingJob_SubGroup_dtor(reinterpret_cast<void*>(self->unk28));
    uint64_t base = self->unk00;
    self->unk28 += 0x40;
    if (self->unk28 >= base + 0x400) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_14064b3e0

// @f4 0x14064b420
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::ClearFront   bstobjectarena.h:346
namespace f4m_14064b430 {
void BSCuller_dtor(void* p) throw();

struct Pool_14064b430 {
    char* base;
    char pad[0x20];
    char* cur;
    int32_t count;
    void BSTObjectArena_RemoveHeadPage_2(bool flag) throw();
    void BSTObjectArena_ClearFront_2(bool flag) throw();
};

void Pool_14064b430::BSTObjectArena_ClearFront_2(bool flag) throw() {
    BSCuller_dtor(cur);
    cur += 0x3a70;
    if (cur >= base + 0x3a70) {
        BSTObjectArena_RemoveHeadPage_2(flag);
    }
    --count;
}
}   // namespace f4m_14064b430

// @f4 0x14064b580
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14064b590 {
extern "C" void BSCullingGroup_CullerArenaAlloc_Deallocate();

struct Node_14064b590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct List_14064b590 {
    Node_14064b590* head;
    Node_14064b590* unk08;
    Node_14064b590* unk10;
    Node_14064b590* unk18;
    Node_14064b590* unk20;
    Node_14064b590* unk28;
};

extern "C" void BSTObjectArena_RemoveHeadPage(List_14064b590* self, uint8_t flag)
{
    Node_14064b590* head = self->head;
    Node_14064b590* saved = *reinterpret_cast<Node_14064b590**>(reinterpret_cast<uint8_t*>(head) + 0x400);

    if (head == self->unk10) {
        self->unk08 = reinterpret_cast<Node_14064b590*>(self);
        self->unk20 = nullptr;
        self->unk28 = nullptr;
        self->unk10 = nullptr;
    } else {
        self->unk28 = saved;
    }

    if (flag != 0) {
        BSCullingGroup_CullerArenaAlloc_Deallocate();
        self->head = saved;
        return;
    }

    Node_14064b590* unk18 = self->unk18;
    *reinterpret_cast<Node_14064b590**>(reinterpret_cast<uint8_t*>(head) + 0x400) = unk18;
    Node_14064b590* oldHead = self->head;
    self->head = saved;
    self->unk18 = oldHead;
}
}   // namespace f4m_14064b590

// @f4 0x14064b5f0
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14064b600 {
uint64_t BSCullingGroup_CullerArenaAlloc_Deallocate(uint64_t);

uint64_t BSTObjectArena_RemoveHeadPage_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t callResult571 = BSCullingGroup_CullerArenaAlloc_Deallocate(value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult571;
    } else {
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value761;
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value871;
        result = value871;
    }
    return result;
}
}   // namespace f4m_14064b600

// @f4 0x14064b660
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::Reserve   bstobjectarena.h:72
namespace f4m_14064b670 {
struct Pool_14064b670;

extern "C" void* BSCullingGroup_CullerArenaAlloc_Allocate(unsigned int size);

struct Block_14064b670
{
    unsigned char data[0x3a70];
    Block_14064b670* next;
};

struct Pool_14064b670
{
    unsigned char pad_0[0x8];
    Block_14064b670** tail;
    Block_14064b670* current;
    Block_14064b670* recycled;
    unsigned char* cursor;
    Block_14064b670* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_14064b670(Pool_14064b670* pool)
{
    Block_14064b670* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x3a70)
    {
        Block_14064b670* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_14064b670*)BSCullingGroup_CullerArenaAlloc_Allocate(0x3a78);
        }
        if (fresh != 0)
        {
            Block_14064b670** link = &fresh->next;
            *link = 0;
            Block_14064b670** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x3a70;
    return result;
}
}   // namespace f4m_14064b670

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

// @f4 0x14064b7c0
// NiCullingProcess::SetCustomCullPlanes   nicullingprocess.h:137
namespace f4m_14064b7d0 {
struct RecordState
{
    uint32_t values[28];
};

struct StateOwner
{
    void NiCullingProcess_SetCustomCullPlanes(const RecordState& source);

    RecordState& GetState()
    {
        return *reinterpret_cast<RecordState*>(reinterpret_cast<char*>(this) + 0xac);
    }
};

void StateOwner::NiCullingProcess_SetCustomCullPlanes(const RecordState& source)
{
    RecordState& destination = GetState();
    destination.values[0] = source.values[0];
    destination.values[1] = source.values[1];
    destination.values[2] = source.values[2];
    destination.values[3] = source.values[3];
    destination.values[4] = source.values[4];
    destination.values[5] = source.values[5];
    destination.values[6] = source.values[6];
    destination.values[7] = source.values[7];
    destination.values[8] = source.values[8];
    destination.values[9] = source.values[9];
    destination.values[10] = source.values[10];
    destination.values[11] = source.values[11];
    destination.values[12] = source.values[12];
    destination.values[13] = source.values[13];
    destination.values[14] = source.values[14];
    destination.values[15] = source.values[15];
    destination.values[16] = source.values[16];
    destination.values[17] = source.values[17];
    destination.values[18] = source.values[18];
    destination.values[19] = source.values[19];
    destination.values[20] = source.values[20];
    destination.values[21] = source.values[21];
    destination.values[22] = source.values[22];
    destination.values[23] = source.values[23];
    destination.values[24] = source.values[24];
    destination.values[25] = source.values[25];
    destination.values[26] = source.values[26];
    destination.values[27] = source.values[27];
}
}   // namespace f4m_14064b7d0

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

// @f4 0x14064b8f0
// NiFrustumPlanes::SetPlane   nifrustumplanes.inl:47
namespace f4m_14064b900 {
// A plane: its normal and its distance.  src: modding community (Buffout 4 PDB)
struct NiPlane {
    float normalX;
    float normalY;
    float normalZ;
    float constant;
};

// The planes of a view frustum.  src: modding community (Buffout 4 PDB)
class NiFrustumPlanes {
public:
    void SetPlane(uint32_t index, const NiPlane& plane);

    NiPlane planes[6];
};

// src: modding community (Buffout 4 PDB)
void NiFrustumPlanes::SetPlane(uint32_t index, const NiPlane& plane)
{
    planes[index].normalX = plane.normalX;
    planes[index].normalY = plane.normalY;
    planes[index].normalZ = plane.normalZ;
    planes[index].constant = plane.constant;
}
}   // namespace f4m_14064b900

// @f4 0x14064b920
// NiCullingProcess::SetUseCustomCullPlanes   nicullingprocess.h:131
namespace f4m_14064b930 {
struct Obj {
    char m_pad[0x11f];
    unsigned char m_value;
};

void NiCullingProcess_SetUseCustomCullPlanes(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_14064b930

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

// @f4 0x1429da370
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429da380 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429da380

// @f4 0x1429da3a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429da3b0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429da3b0

// @f4 0x1429da3b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429da3c0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429da3c0

// @f4 0x1429da3c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429da3d0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429da3d0

// @f4 0x1429da3d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429da3e0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429da3e0

// @f4 0x1429da3e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429da3f0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429da3f0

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

// @f4 0x1429da440
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429da450 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429da450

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

// @f4 0x1429da470
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429da480 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429da480

// @f4 0x1429da500
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429da510 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db974;
extern float DAT_1459db978;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db974 = fBS2HkScaleSC_f;
	DAT_1459db978 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429da510

// @f4 0x1429da530
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429da540 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db964;
extern float DAT_1459db968;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db964 = fHk2BSScaleSC;
	DAT_1459db968 = fHk2BSScaleSC;
}
}   // namespace f4m_1429da540

// @f4 0x142b709c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b709d0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b709d0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b709d0

// @f4 0x142b70a20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b70a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b70a30

// @f4 0x142b70a30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b70a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b70a40

// @f4 0x142b70a40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b70a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b70a50

// @f4 0x142b70a50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b70a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b70a60

// @f4 0x142b70a60
// `anonymous namespace'::`dynamic atexit destructor for 'PrecipLoadArgs''
namespace f4m_142b70a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_PrecipLoadArgs()
{
}
}   // namespace f4m_142b70a70
