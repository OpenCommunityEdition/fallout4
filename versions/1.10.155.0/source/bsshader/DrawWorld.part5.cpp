#include "f4_common.h"
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x14284d190
// DrawWorld::Init   drawworld.cpp:346
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14284d1a0 {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    void* operator new[](size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    T* pObject;
};

enum BATCHRENDERER_CREATION_MODE
{
    MODE_99 = 0x63,
    MODE_100 = 0x64
};

class BSShaderAccumulator : public NiRefObject
{
public:
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_0010[0xb0 - 0x10];
    bool bByteB0;
    unsigned char pad_00b1[0x560 - 0xb1];
    unsigned int uiDword560;
    unsigned char pad_0564[0x590 - 0x564];
};

class NiVisibleArray;
class BSPortalGraphEntry
{
public:
    BSPortalGraphEntry();
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_0000[0x148];
};

class BSGeometryListCullingProcess
{
public:
    BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet);
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_0000[0x11c];
    bool bByte11C;
    bool bByte11D;
    unsigned char pad_011e[0x150 - 0x11e];
    BSPortalGraphEntry* pPortalGraphEntry;
    unsigned char pad_0158[0x228 - 0x158];
};

class NiCamera : public NiRefObject
{
public:
    NiCamera();
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }

    unsigned char pad_0010[0x1a0 - 0x10];
};

class BSShadowFrustumLight : public NiRefObject
{
public:
    BSShadowFrustumLight(float afLeft, float afRight, float afNear, float afTop, float afFar);
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }

    unsigned char pad_0010[0x210 - 0x10];
};

extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContextScope
{
public:
    AutoMemContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContextScope() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

extern NiPointer<BSShaderAccumulator> DrawWorld_spDrawWorldAccum;
extern NiPointer<BSShaderAccumulator> DrawWorld_spDraw1stPersonAccum;
extern NiPointer<BSShaderAccumulator> DrawWorld_spScreenSplatterAccum;
extern BSGeometryListCullingProcess* DrawWorld_pDrawWorldGeomListCullProc0;
extern BSGeometryListCullingProcess* DrawWorld_pDrawWorldGeomListCullProc1;
extern NiPointer<NiCamera> DrawWorld_sp1stPersonCamera;
extern unsigned int DAT_1438c93e0;
extern unsigned int DAT_1438c93f8;
extern unsigned int DrawWorld_uiMaxFocusLightCount;
extern unsigned int DrawWorld_uiMaxFocusLightCountDialogue;
extern NiPointer<BSShadowFrustumLight>* DrawWorld_spFocusLight;
extern float DrawWorld_kGodrayPostSettings;
extern NiPoint3 DrawWorld_kGodrayMediumSettings;
extern NiPoint3 DAT_1467239ec;
extern NiPoint3 DAT_1467239f8;
extern float DAT_146723a04;
extern float DAT_146723a08;
extern float DAT_146723a04;
extern float DAT_146723a08;

namespace DrawWorld
{
    void Init();
}

// src: PC_PDB_2019 0x14284d1a0
void DrawWorld::Init()
{
    AutoMemContextScope memScope(0x18);

    DrawWorld_spDrawWorldAccum = new BSShaderAccumulator(MODE_99);
    DrawWorld_spDrawWorldAccum->uiDword560 = 0x18;
    DrawWorld_spDraw1stPersonAccum = new BSShaderAccumulator(MODE_99);
    DrawWorld_spDraw1stPersonAccum->uiDword560 = 0x18;
    DrawWorld_spDraw1stPersonAccum->bByteB0 = true;
    DrawWorld_spScreenSplatterAccum = new BSShaderAccumulator(MODE_100);
    DrawWorld_spScreenSplatterAccum->uiDword560 = 0x14;

    DrawWorld_pDrawWorldGeomListCullProc0 = new BSGeometryListCullingProcess(0);
    DrawWorld_pDrawWorldGeomListCullProc1 = new BSGeometryListCullingProcess(0);
    BSPortalGraphEntry* pEntry = new BSPortalGraphEntry;
    DrawWorld_pDrawWorldGeomListCullProc0->pPortalGraphEntry = pEntry;
    DrawWorld_pDrawWorldGeomListCullProc1->pPortalGraphEntry = pEntry;
    DrawWorld_pDrawWorldGeomListCullProc0->bByte11C = true;
    DrawWorld_pDrawWorldGeomListCullProc1->bByte11C = true;
    DrawWorld_pDrawWorldGeomListCullProc0->bByte11D = true;
    DrawWorld_pDrawWorldGeomListCullProc1->bByte11D = true;

    DrawWorld_sp1stPersonCamera = new NiCamera;

    DrawWorld_uiMaxFocusLightCount = DAT_1438c93e0;
    DrawWorld_uiMaxFocusLightCountDialogue = DAT_1438c93f8;
    unsigned int uiCount = DrawWorld_uiMaxFocusLightCount > DrawWorld_uiMaxFocusLightCountDialogue ? DrawWorld_uiMaxFocusLightCount : DrawWorld_uiMaxFocusLightCountDialogue;
    DrawWorld_spFocusLight = new NiPointer<BSShadowFrustumLight>[uiCount];
    for (unsigned int i = 0; i < uiCount; ++i)
        DrawWorld_spFocusLight[i] = new BSShadowFrustumLight(10.0f, 10.0f, 1.0f, 10.0f, 20.0f);

    DrawWorld_kGodrayPostSettings = 1.0f;
    DrawWorld_kGodrayMediumSettings = NiPoint3(0.6f, 1.52f, 3.31f);
    DAT_1467239ec = NiPoint3(2.0f, 2.0f, 2.0f);
    DAT_1467239f8 = NiPoint3(1.0f, 1.0f, 1.0f);
    DAT_146723a04 = 0.75f;
    DAT_146723a08 = 0.0f;
}
}   // namespace f4m_14284d1a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
