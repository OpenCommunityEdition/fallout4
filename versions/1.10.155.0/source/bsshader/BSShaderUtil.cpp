#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include <xmmintrin.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14281a870
// BSShaderUtil::SetMaterialAlpha   bsshaderutil.cpp:114
namespace f4m_14281a880 {
struct Target_14281a880;

// The arguments passed on by value.
struct Arguments_14281a880
{
    float value; // 0x00
    bool  flag;  // 0x04
};

void BSVisit_TraverseScenegraphGeometries(Target_14281a880* target, const Arguments_14281a880* arguments);

struct Target_14281a880
{
    uint8_t  unk00[0xBC];
    uint32_t active; // 0xBC
};

// Passes the value and flag to the target when it exists and is active.
void BSShaderUtil_SetMaterialAlpha(Target_14281a880* target, float value, bool flag)
{
    if (target && target->active)
    {
        Arguments_14281a880 arguments;
        arguments.value = value;
        arguments.flag = flag;
        BSVisit_TraverseScenegraphGeometries(target, &arguments);
    }
}
}   // namespace f4m_14281a880

// @f4 0x14281a8b0
// BSShaderUtil::RecursiveSetPropertyWireframe   bsshaderutil.cpp:144
namespace f4m_14281a8c0 {
uint64_t BSShaderProperty_SetFlagRecurse(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t BSShaderUtil_RecursiveSetPropertyWireframe(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSShaderProperty_SetFlagRecurse(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30), static_cast<uint32_t>(static_cast<uint8_t>(arg2)), 0, 0x40);
    return callResult1;
}
}   // namespace f4m_14281a8c0

// @f4 0x14281a9e0
// BSShaderUtil::KillSDM   bsshaderutil.cpp:2255
namespace f4m_14281a9f0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSShaderUtil_pConvertedTextureName;
extern "C" void* BSShaderUtil_pBGConvertedTextureName;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" int BSShaderUtil_KillSDM()
{
    void* rbx = BSShaderUtil_pConvertedTextureName;
    if (rbx != nullptr) {
        BSFixedString_dtor(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    rbx = BSShaderUtil_pBGConvertedTextureName;
    if (rbx != nullptr) {
        BSFixedString_dtor(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    BSShaderUtil_pBGConvertedTextureName = nullptr;
    BSShaderUtil_pConvertedTextureName = nullptr;
    return 0;
}
}   // namespace f4m_14281a9f0

// @f4 0x14281aa90
// BSShaderUtil::SetShadowFlags   bsshaderutil.cpp:2294
namespace f4m_14281aaa0 {
struct NiAVObject
{
    uint8_t pad00[0x108];
    uint64_t m_uFlags;
};

struct ShadowFlagResult
{
    uint8_t found;
    uint8_t blocked;
};

extern "C" void BSVisit_TraverseScenegraphGeometries_2(NiAVObject* apObject, ShadowFlagResult* result);

class BSShaderUtil
{
public:
    static void SetShadowFlags(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x14281aaa0
void BSShaderUtil::SetShadowFlags(NiAVObject* apObject)
{
    NiAVObject* const object = apObject;
    ShadowFlagResult shadowFlagFunctor;
    shadowFlagFunctor.found = 0;
    shadowFlagFunctor.blocked = 0;
    BSVisit_TraverseScenegraphGeometries_2(object, &shadowFlagFunctor);
    if (!shadowFlagFunctor.blocked)
        apObject->m_uFlags |= 0x10000000000ull;
    else
        apObject->m_uFlags &= 0xfffffeffffffffffull;
}
}   // namespace f4m_14281aaa0

// @f4 0x14281aaf0
// BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders   bsshaderutil.cpp:270
namespace f4m_14281ab00 {
// The record whose field at +0x18 is passed on.
struct Record_14281ab00
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_value;  // 18
};

void BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders(void* a_first, void* a_second, void* a_value);

// Forwarder: hands the first two arguments and the record's field at +0x18 to BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders.
void BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_2(void* a_first, void* a_second, Record_14281ab00* a_record)
{
	BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders(a_first, a_second, a_record->m_value);
}
}   // namespace f4m_14281ab00

// @f4 0x14281ab00
// BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders   bsshaderutil.cpp:212
namespace f4m_14281ab10 {
class NiNode;
class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiPoint2
{
public:
    float x, y;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// 112 bytes, 4-byte aligned (NiCullingProcess keeps two of them at 60 and 172).
class NiFrustumPlanes
{
public:
    NiPlane aPlanes[6]; // One plane per frustum face.
    unsigned int uiUnknown60; // meaning unknown
    unsigned int uiUnknown64; // meaning unknown
    unsigned int uiUnknown68; // meaning unknown
    unsigned int uiUnknown6C; // meaning unknown
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void UnknownVirtual08();

    unsigned int uiRefCount;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* pControllers;
    NiExtraDataContainer* pExtraData;
};

class NiBound
{
public:
    NiPoint3 kCenter;
    float fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usUnknown14; // meaning unknown
    unsigned short usUnknown16; // meaning unknown
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class NiCamera : public NiAVObject
{
};

class NiVisibleArray;

class NiFrustum
{
public:
    float fUnknown00; // meaning unknown
    float fUnknown04; // meaning unknown
    float fUnknown08; // meaning unknown
    float fUnknown0C; // meaning unknown
    float fUnknown10; // meaning unknown
    float fUnknown14; // meaning unknown
    bool bUnknown18; // meaning unknown
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150(); // one of the CheckBound overloads
    virtual void UnknownVirtual158(); // one of the CheckBound overloads
    virtual bool WithinFrustum(const NiFrustumPlanes& arPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& arPlanes) const;
};

class BSOcclusionShape : public NiObject
{
public:
    virtual bool IsPlane() const; // name is a guess: true in BSOcclusionPlane, false in BSOcclusionBox

    NiPoint3 kCenter; // Name inferred from the constructor parameter.
    NiMatrix3 kRotation; // Name inferred from the constructor parameter.
    unsigned int uiCullState; // name is a guess: 0 = not tested yet, 1 = active, 2 = culled
    bool bUnknown54; // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3& arViewPoint);
    bool ViewerOnCorrectSide(const NiPoint3& arViewPoint);
    void UpdateFrustumPlanes(const NiPoint3& arViewPoint);

    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    bool WithinFrustum(const NiCamera& arCamera, const NiFrustumPlanes& arPlanes);
    bool UpdateFrustumPlanes(const NiCamera& arCamera);

    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* pNext;
    NiTListItem* pPrev;
    T Element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* pHead;
    NiTListItem<T>* pTail;
};

class BSPortalGraph : public NiRefObject
{
public:
    NiTPointerList<BSOcclusionShape*> kOccluders; // name is a guess (AddOccluder/RemoveOccluder use it)
};

class ShadowSceneNode : public NiNode
{
public:
    unsigned __int64 uiUnknown140; // meaning unknown
    unsigned __int64 uiUnknown148; // meaning unknown
    unsigned __int64 uiUnknown150; // meaning unknown
    unsigned __int64 uiUnknown158; // meaning unknown
    unsigned __int64 uiUnknown160; // meaning unknown
    unsigned __int64 uiUnknown168; // meaning unknown
    unsigned __int64 uiUnknown170; // meaning unknown
    unsigned __int64 uiUnknown178; // meaning unknown
    unsigned __int64 uiUnknown180; // meaning unknown
    unsigned __int64 uiUnknown188; // meaning unknown
    unsigned __int64 uiUnknown190; // meaning unknown
    unsigned __int64 uiUnknown198; // meaning unknown
    unsigned __int64 uiUnknown1A0; // meaning unknown
    unsigned __int64 uiUnknown1A8; // meaning unknown
    unsigned __int64 uiUnknown1B0; // meaning unknown
    unsigned __int64 uiUnknown1B8; // meaning unknown
    unsigned __int64 uiUnknown1C0; // meaning unknown
    unsigned __int64 uiUnknown1C8; // meaning unknown
    unsigned __int64 uiUnknown1D0; // meaning unknown
    unsigned __int64 uiUnknown1D8; // meaning unknown
    unsigned __int64 uiUnknown1E0; // meaning unknown
    unsigned __int64 uiUnknown1E8; // meaning unknown
    unsigned __int64 uiUnknown1F0; // meaning unknown
    unsigned __int64 uiUnknown1F8; // meaning unknown
    unsigned __int64 uiUnknown200; // meaning unknown
    unsigned __int64 uiUnknown208; // meaning unknown
    unsigned __int64 uiUnknown210; // meaning unknown
    unsigned __int64 uiUnknown218; // meaning unknown
    unsigned __int64 uiUnknown220; // meaning unknown
    unsigned __int64 uiUnknown228; // meaning unknown
    unsigned __int64 uiUnknown230; // meaning unknown
    BSPortalGraph* pPortalGraph; // name inferred from SetPortalGraph
};

extern ShadowSceneNode* BSShaderManager_St; // the main shadow scene node (guess)

class BSShaderUtil
{
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSMultiBoundShape* apMultiBoundShape);
};

// src: PC_PDB_2019 0x14281ab10
bool BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSMultiBoundShape* apMultiBoundShape)
{
    bool bVisible = true;
    NiTListItem<BSOcclusionShape*>* pItem = BSShaderManager_St->pPortalGraph->kOccluders.pHead;
    while (pItem && bVisible)
    {
        BSOcclusionShape*& rpShape = pItem->Element;
        pItem = pItem->pNext;
        BSOcclusionShape* pShape = rpShape;
        if (!pShape)
            continue;

        if (pShape->IsPlane())
        {
            BSOcclusionPlane* pPlane = static_cast<BSOcclusionPlane*>(pShape);
            bool bActive = pPlane->uiCullState != 2;
            if (pPlane->uiCullState == 0)
            {
                bActive = pPlane->WithinAdjustedFrustum(akCuller.m_pkCamera->m_kWorld.m_Translate);
                bActive &= pPlane->ViewerOnCorrectSide(akViewPoint);
                pPlane->uiCullState = bActive ? 1 : 2;
            }
            if (bActive)
            {
                pPlane->UpdateFrustumPlanes(akViewPoint);
                if (apMultiBoundShape->CompletelyWithinFrustum(pPlane->kCachedPlanes))
                    bVisible = false;
            }
        }
        else
        {
            BSOcclusionBox* pBox = static_cast<BSOcclusionBox*>(pShape);
            bool bActive = pBox->uiCullState != 2;
            if (pBox->uiCullState == 0)
            {
                bActive = pBox->WithinFrustum(*akCuller.m_pkCamera, akCuller.m_kPlanes);
                if (bActive)
                    bActive = pBox->UpdateFrustumPlanes(*akCuller.m_pkCamera);
                pBox->uiCullState = bActive ? 1 : 2;
            }
            if (bActive && apMultiBoundShape->CompletelyWithinFrustum(pBox->kCachedPlanes[0])
                && apMultiBoundShape->CompletelyWithinFrustum(pBox->kCachedPlanes[1]))
                bVisible = false;
        }
    }
    return bVisible;
}
}   // namespace f4m_14281ab10

// @f4 0x14281aca0
// BSShaderUtil::GetMultiBoundDebugColor   bsshaderutil.cpp:276
namespace f4m_14281acb0 {
class NiColorA {
public:
    float r, g, b, a;
};

struct NiFrustumPlanes {
    char data[112];
};

class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 m_kWorldTranslate;
};

class NiCamera : public NiAVObject {};

class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

    const bool m_bUseVirtualAppend;
    void* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    char m_kFrustum[28];
    NiFrustumPlanes m_kPlanes;
};

class BSMultiBoundShape {
public:
    enum BSMBCullResult { BS_CULL_UNTESTED, BS_CULL_VISIBLE, BS_CULL_CULLED, BS_CULL_OCCLUDED };

    virtual void Vfn00();  virtual void Vfn01();  virtual void Vfn02();  virtual void Vfn03();
    virtual void Vfn04();  virtual void Vfn05();  virtual void Vfn06();  virtual void Vfn07();
    virtual void Vfn08();  virtual void Vfn09();  virtual void Vfn10();  virtual void Vfn11();
    virtual void Vfn12();  virtual void Vfn13();  virtual void Vfn14();  virtual void Vfn15();
    virtual void Vfn16();  virtual void Vfn17();  virtual void Vfn18();  virtual void Vfn19();
    virtual void Vfn20();  virtual void Vfn21();  virtual void Vfn22();  virtual void Vfn23();
    virtual void Vfn24();  virtual void Vfn25();  virtual void Vfn26();  virtual void Vfn27();
    virtual void Vfn28();  virtual void Vfn29();  virtual void Vfn30();  virtual void Vfn31();
    virtual void Vfn32();  virtual void Vfn33();  virtual void Vfn34();  virtual void Vfn35();
    virtual void Vfn36();  virtual void Vfn37();  virtual void Vfn38();  virtual void Vfn39();
    virtual void Vfn40();  virtual void Vfn41();  virtual void Vfn42();  virtual void Vfn43();
    virtual bool WithinFrustum(const NiFrustumPlanes& arPlanes);

    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
    BSMBCullResult kCullResult;
};

class BSMultiBound {
public:
    virtual ~BSMultiBound();

    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

extern "C" NiColorA BSMultiBoundShape_DebugVisColors[4];   // debug colors, by cull result

class BSShaderUtil {
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& arCameraPos, NiCullingProcess& akCuller,
                                                           BSMultiBoundShape* apShape);
    static NiColorA GetMultiBoundDebugColor(NiCullingProcess& akCuller, BSMultiBound* apMultiBound);
};

// src: PC_PDB_2019 0x14281acb0
NiColorA BSShaderUtil::GetMultiBoundDebugColor(NiCullingProcess& akCuller, BSMultiBound* apMultiBound)
{
    bool bInFrustum = apMultiBound->spShape->WithinFrustum(akCuller.m_kPlanes);
    BSMultiBoundShape* pShape = apMultiBound->spShape;
    if (pShape->kCullResult == BSMultiBoundShape::BS_CULL_UNTESTED) {
        bool bVisible = GetMultiBoundVisibleAgainstActiveOccluders(akCuller.m_pkCamera->m_kWorldTranslate, akCuller, pShape);
        if (bInFrustum) {
            if (bVisible) {
                apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_VISIBLE;
                return BSMultiBoundShape_DebugVisColors[BSMultiBoundShape::BS_CULL_VISIBLE];
            }
            apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_OCCLUDED;
            return BSMultiBoundShape_DebugVisColors[BSMultiBoundShape::BS_CULL_OCCLUDED];
        }
        apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_CULLED;
        return BSMultiBoundShape_DebugVisColors[BSMultiBoundShape::BS_CULL_CULLED];
    }
    return BSMultiBoundShape_DebugVisColors[pShape->kCullResult];
}
}   // namespace f4m_14281acb0

// @f4 0x14281b0e0
// BSShaderUtil::AccumulateSceneArray   bsshaderutil.cpp:1527
namespace f4m_14281b0f0 {
struct SceneObject {
  char objectState[0x108];
  unsigned flags;
  bool hidden() const { return (flags & 1) != 0; }
};
struct SceneBatch {
  SceneObject **items;
  unsigned capacity, allocation;
  unsigned size;
};
struct SceneGroup;
struct BatchCullProcess;
struct CullMethods {
  void *inherited[25];
  void (*add)(BatchCullProcess *, SceneObject *);
  void (*begin)(BatchCullProcess *, SceneGroup *, SceneObject *, unsigned);
};
struct BatchCullProcess {
  CullMethods *methods;
  char processState[0x190];
  bool useVirtual;
  void BSCullingProcess_ProcessNonRecurse(SceneGroup *, SceneObject *);
  void BSCullingProcess_ProcessNonRecurse_2(SceneObject *);
};
void BSShaderUtil_AccumulateSceneArray(SceneGroup *group, SceneBatch *batch,
                   BatchCullProcess *process, bool skipHidden) {
  if (!group)
    return;
  unsigned count = batch->size;
  if (count) {
    if (process->useVirtual) {
      if (skipHidden) {
        if (!batch->items[0]->hidden())
          process->methods->begin(process, group, batch->items[0], 0);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          if (!object->hidden())
            process->methods->add(process, object);
        }
        if (count > 1) {
          if (!batch->items[last]->hidden())
            process->methods->add(process, batch->items[last]);
        }
      } else {
        process->methods->begin(process, group, batch->items[0], 0);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          process->methods->add(process, object);
        }
        if (count > 1) {
          process->methods->add(process, batch->items[last]);
        }
      }
    } else {
      if (skipHidden) {
        if (!batch->items[0]->hidden())
          process->BSCullingProcess_ProcessNonRecurse(group, batch->items[0]);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          if (!object->hidden())
            process->BSCullingProcess_ProcessNonRecurse_2(object);
        }
        if (count > 1) {
          if (!batch->items[last]->hidden())
            process->BSCullingProcess_ProcessNonRecurse_2(batch->items[last]);
        }
      } else {
        process->BSCullingProcess_ProcessNonRecurse(group, batch->items[0]);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          process->BSCullingProcess_ProcessNonRecurse_2(object);
        }
        if (count > 1) {
          process->BSCullingProcess_ProcessNonRecurse_2(batch->items[last]);
        }
      }
    }
  }
}
}   // namespace f4m_14281b0f0

// @f4 0x14281b330
// BSShaderUtil::RenderScene   bsshaderutil.cpp:2210
namespace f4m_14281b340 {
extern float DAT_142c48d60;
extern uint8_t BSGraphics_gState;
extern void* BSShaderManager_spCamera;

void BSGraphics_State_SetCameraData(void* locator, void* config, void* passThrough, float minValue, float maxValue);
void BSShaderManager_SetCurrentAccumulator(void* target);

class Target_14281b340 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void* unk140(void* config);
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void* unk178();
};

void* BSShaderUtil_RenderScene(void* config, Target_14281b340* target, void* passThrough)
{
    if (config != 0)
    {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, config, passThrough, 0.0f, DAT_142c48d60);
        BSShaderManager_spCamera = config;
        BSShaderManager_SetCurrentAccumulator(target);
        target->unk140(config);
        target->unk170();
    }
    return target->unk178();
}
}   // namespace f4m_14281b340

// @f4 0x14281cb60
// BSShaderUtil::RenderScenePreResolveDepth   bsshaderutil.cpp:2216
namespace f4m_14281cb70 {
struct PreviewObject;
struct PreviewManager;
struct PreviewWindow;

struct PreviewDispatch {
    void (*otherMethods[40])();
    void (*setObject)(PreviewWindow*, PreviewObject*);
    void (*windowMethods[5])();
    void (*refresh)(PreviewWindow*);
};

struct PreviewWindow {
    const PreviewDispatch* dispatch;
};

extern PreviewManager BSGraphics_gState;
extern PreviewObject* BSShaderManager_spCamera;

void BSGraphics_State_SetCameraData(PreviewManager*, PreviewObject*, bool, float, float);
void BSShaderManager_SetCurrentAccumulator(PreviewWindow*);

void BSShaderUtil_RenderScenePreResolveDepth(PreviewObject* object, PreviewWindow* window, bool update)
{
    if (object) {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, object, update, 0.0f, 1.0f);
        BSShaderManager_spCamera = object;
        BSShaderManager_SetCurrentAccumulator(window);
        window->dispatch->setObject(window, object);
        window->dispatch->refresh(window);
    }
}
}   // namespace f4m_14281cb70

// @f4 0x14281cc00
// BSShaderUtil::EnableBloodDecalGeometry   bsshaderutil.cpp:2347
namespace f4m_14281cc10 {
struct Message_14281cc10 {
    uint32_t id;
    bool flag;
};
void* BSVisit_TraverseScenegraphAVObjects(void* object, Message_14281cc10* message);

// Sends message 26 with the flag.
void* BSShaderUtil_EnableBloodDecalGeometry(void* object, bool flag)
{
    Message_14281cc10 message;
    message.id = 26;
    message.flag = flag;
    return BSVisit_TraverseScenegraphAVObjects(object, &message);
}
}   // namespace f4m_14281cc10

// @f4 0x14281cc30
// BSShaderUtil::FindBloodDecalGeometry   bsshaderutil.cpp:2389
namespace f4m_14281cc40 {
void BSVisit_TraverseScenegraphAVObjects_2(void* object, void** value);

// Asks BSVisit_TraverseScenegraphAVObjects_2 for a pointer, starting from null.
void* BSShaderUtil_FindBloodDecalGeometry(void* object)
{
    void* value = 0;
    BSVisit_TraverseScenegraphAVObjects_2(object, &value);
    return value;
}
}   // namespace f4m_14281cc40

// @f4 0x14281cc60
// BSShaderUtil::SetWeaponBloodAmount   bsshaderutil.cpp:2458
namespace f4m_14281cc70 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c75d78;
extern "C" void* GeomTestFuncs_IsDecal;
extern "C" void BSVisit_TraverseScenegraphAVObjects_3(void* self, void* param);

struct FUN_14281cc70_Struct {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" void BSShaderUtil_SetWeaponBloodAmount(void* self, float value)
{
    FUN_14281cc70_Struct local;
    local.unk00 = &GeomTestFuncs_IsDecal;
    local.unk08 = static_cast<uint32_t>(static_cast<int64_t>((DAT_142c48d60 - value) * DAT_142c75d78));
    local.unk0c = 1;
    BSVisit_TraverseScenegraphAVObjects_3(self, &local);
}
}   // namespace f4m_14281cc70

// @f4 0x14281ccb0
// BSShaderUtil::SetEditorAlphaTestRef   bsshaderutil.cpp:2471
namespace f4m_14281ccc0 {
uint64_t BSVisit_TraverseScenegraphAVObjects_3(uint64_t, uint64_t);

extern unsigned char GeomTestFuncs_IsEditorModifiable[];

uint64_t BSShaderUtil_SetEditorAlphaTestRef(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(GeomTestFuncs_IsEditorModifiable);
    localState1.value2 = static_cast<uint32_t>(static_cast<uint16_t>(arg2));
    const uint64_t callResult1 = BSVisit_TraverseScenegraphAVObjects_3(arg1, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14281ccc0

// @f4 0x14281ccf0
// BSShaderUtil::GetEditorAlphaTestRef   bsshaderutil.cpp:2508
namespace f4m_14281cd00 {
struct FUN_14281cd00_Object;
void BSVisit_TraverseScenegraphGeometries_3(FUN_14281cd00_Object* object, int16_t* value);

// Reasoned: reads a 16-bit value (0xffff when not provided).
struct FUN_14281cd00_Object
{
    uint16_t BSShaderUtil_GetEditorAlphaTestRef();
};

uint16_t FUN_14281cd00_Object::BSShaderUtil_GetEditorAlphaTestRef()
{
    int16_t value = -1;
    BSVisit_TraverseScenegraphGeometries_3(this, &value);
    return value;
}
}   // namespace f4m_14281cd00

// @f4 0x14281cd20
// BSShaderUtil::SetTexturesCanDegrade   bsshaderutil.cpp:2519
namespace f4m_14281cd30 {
class NiAVObject;
class BSFadeNode;

// Vtable of the local visitor class SetTexturesCanDegrade builds (derived from BSShaderProperty::ForEachVisitor).
extern const void* DAT_143095770[];

class BSShaderProperty {
public:
    class ForEachVisitor;
};

// Image of the stack visitor: vtable plus the flag it applies to every texture.
struct CanDegradeVisitor {
    const void* const* vtable;
    bool canDegrade;
};

struct ShaderPropertyStandIn {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void ForEachTexture(CanDegradeVisitor& visitor);
};

class BSGeometry {
public:
    uint8_t unk000[0x138];
    ShaderPropertyStandIn* shaderProperty; // +0x138
};

struct GeometryEntry {
    void* unk00;
    void* unk08;
    BSGeometry* geometry; // +0x10
    void* unk18;
};

struct GeometryArray {
    GeometryEntry* data; // +0x00
    uint32_t capacity;   // +0x08
    uint32_t pad0C;
    uint32_t size;       // +0x10

    GeometryEntry* begin()
    {
        GeometryEntry* first = 0;
        if (size) first = data;
        return first;
    }
    GeometryEntry* end()
    {
        GeometryEntry* last = 0;
        if (size) last = data + size;
        return last;
    }
};

class BSFadeNode {
public:
    uint8_t unk000[0x168];
    GeometryArray geometries; // +0x168
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

// Closure handed to the scene-graph walk: captures the visitor by reference.
struct CanDegradeClosure {
    CanDegradeVisitor* visitor;
};

int BSVisit_TraverseScenegraphGeometries_4(NiAVObject* root, CanDegradeClosure& closure);

class BSShaderUtil {
public:
    static void SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade);
};

// Marks every texture under apRoot as allowed (or not) to drop mip levels.
void BSShaderUtil::SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade)
// src: PC_PDB_2019 0x14281cd30
{
    CanDegradeVisitor visitor;
    visitor.canDegrade = aCanDegrade;
    visitor.vtable = DAT_143095770;
    BSFadeNode* fadeNode = apRoot->IsFadeNode();
    if (fadeNode) {
        for (GeometryEntry& entry : fadeNode->geometries) {
            ShaderPropertyStandIn* property = entry.geometry->shaderProperty;
            if (property) property->ForEachTexture(visitor);
        }
    } else {
        CanDegradeClosure closure = { &visitor };
        BSVisit_TraverseScenegraphGeometries_4(apRoot, closure);
    }
}
}   // namespace f4m_14281cd30

// @f4 0x14281d1f0
// BSShaderUtil::GenerateWorldSpaceProjectionFromWorldSpaceVector   bsshaderutil.cpp:2683
namespace f4m_14281d200 {
// A 4x4 matrix produced by the transform builder.  src: reasoned name
__declspec(align(16)) struct Transform {
    float m[16];   // +0x00
};

extern "C" Transform* BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector(Transform* scratch, const float* from, const float* to);

// Builds the transform between two points and copies it out.  src: reasoned name
void BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector_2(const float* from, const float* to, Transform* out)
{
    Transform scratch;
    Transform* result = BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector(&scratch, from, to);
    *out = *result;
}
}   // namespace f4m_14281d200

// @f4 0x14281d240
// BSShaderUtil::IsCulled   bsshaderutil.cpp:2697
namespace f4m_14281d250 {
union Flags_14281d250
{
    struct
    {
        uint32_t flag0 : 1;                  
        uint32_t unk01 : 13;                 
        uint32_t flag14 : 1;                 
        uint32_t unk0f : 17;                 
    } bits;
    uint64_t value;                          
};

struct Node_14281d250
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();

    uint64_t data08;                         
    uint64_t data10;                         
    uint64_t data18;                         
    uint64_t data20;                         
    Node_14281d250* parent;                  
    uint64_t data30;                         
    uint64_t data38;                         
    uint64_t data40;                         
    uint64_t data48;                         
    uint64_t data50;                         
    uint64_t data58;                         
    uint64_t data60;                         
    uint64_t data68;                         
    uint64_t data70;                         
    uint64_t data78;                         
    uint64_t data80;                         
    uint64_t data88;                         
    uint64_t data90;                         
    uint64_t data98;                         
    uint64_t dataa0;                         
    uint64_t dataa8;                         
    uint64_t datab0;                         
    uint64_t datab8;                         
    uint64_t datac0;                         
    uint64_t datac8;                         
    uint64_t datad0;                         
    uint64_t datad8;                         
    uint64_t datae0;                         
    uint64_t datae8;                         
    uint64_t dataf0;                         
    uint64_t dataf8;                         
    uint64_t data100;                        
    Flags_14281d250 flags;                   
};

extern uint8_t NiSwitchNode_ms_RTTI;
Node_14281d250* NiSwitchNode_GetActiveChild(Node_14281d250* node);

bool BSShaderUtil_IsCulled(Node_14281d250* object)
{
    bool flag = object->flags.bits.flag0;
    Node_14281d250* parent = object->parent;

    if (parent != 0) {
        if (((uint8_t)(object->flags.value >> 14) & 1) != 0 && object->unk30() != 0)
            return flag;
        if (flag)
            return flag;
        if (parent->unk10() == &NiSwitchNode_ms_RTTI) {
            if (NiSwitchNode_GetActiveChild(parent) != object)
                return true;
        }
        bool (*const recurse_14281d250)(Node_14281d250*) = BSShaderUtil_IsCulled;
        return recurse_14281d250(parent);
    }
    return flag;
}
}   // namespace f4m_14281d250

// @f4 0x14281e600
// BSShaderUtil::GenerateHemisphere   bsshaderutil.cpp:543
namespace f4m_14281e610 {
extern float cosf(float angle); // cosine
extern float sinf(float angle); // sine

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) { 
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) { 
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void NiObjectNET_ctor(NiProperty*);
extern BSEffectShaderProperty* BSEffectShaderProperty_ctor(void*);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
extern BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* BSShaderUtil_GenerateHemisphere(float radius, const NiColorA& color) {
    const int slices = 18;
    const int vertexCapacity = 1080;
    const int faceCount = 324;
    const int vertexCount = 3 * faceCount;
    const float latitudeStep = 0.174532935f;
    const float longitudeStep = 0.34906587f;
    unsigned short* indices = static_cast<unsigned short*>(MemoryManager_Allocate(meshHeap(), 1782 * sizeof(unsigned short), 0, false));
    NiPoint3* vertices = new (MemoryManager_Allocate(meshHeap(), vertexCapacity * sizeof(NiPoint3), 0, false)) NiPoint3[vertexCapacity];
    NiColorA* colors = new (MemoryManager_Allocate(meshHeap(), vertexCapacity * sizeof(NiColorA), 0, false)) NiColorA[vertexCapacity];

    float ringX = cosf(latitudeStep);
    float ringRadius = sinf(latitudeStep);
    radius *= 1.0f / cosf(latitudeStep);
    int triangle = 0;
    // Fan from the pole to the first ring.
    for (int j = slices; j > 0; --j, ++triangle) {
        NiPoint3* v = vertices + triangle * 3;
        v[0] = NiPoint3(radius, 0, 0);
        float y2 = cosf(j * longitudeStep) * ringRadius * radius;
        float z2 = sinf(j * longitudeStep) * ringRadius * radius;
        v[2] = NiPoint3(ringX * radius, y2, z2);
        float y1 = cosf((j - 1) * longitudeStep) * ringRadius * radius;
        float z1 = sinf((j - 1) * longitudeStep) * ringRadius * radius;
        v[1] = NiPoint3(ringX * radius, y1, z1);
        NiColorA* c = colors + triangle * 3;
        c[2] = color;
        c[1] = color;
        c[0] = color;
    }

    // Two triangles connect each pair of adjacent meridians.
    for (int ring = 1; ring < 9; ++ring) {
        float oldX = ringX;
        ringX = cosf((ring + 1) * latitudeStep);
        float oldRadius = ringRadius;
        ringRadius = sinf((ring + 1) * latitudeStep);
        float previousHeight = oldX * radius;
        for (int j = 0; j < slices; ++j) {
            NiPoint3* v = vertices + triangle * 3;
            float angle = j * longitudeStep;
            float angleCos = cosf(angle);
            NiPoint3 lowerLeft;
            lowerLeft.x = ringX * radius;
            lowerLeft.y = angleCos * ringRadius * radius;
            float angleSin = sinf(angle);
            lowerLeft.z = angleSin * ringRadius * radius;
            v[0] = lowerLeft;
            NiPoint3 upperLeft;
            upperLeft.x = previousHeight;
            upperLeft.y = angleCos * oldRadius * radius;
            upperLeft.z = angleSin * oldRadius * radius;
            v[2] = upperLeft;
            float nextAngle = (j + 1) * longitudeStep;
            float nextAngleCos = cosf(nextAngle);
            NiPoint3 lowerRight;
            lowerRight.x = ringX * radius;
            lowerRight.y = nextAngleCos * ringRadius * radius;
            float nextAngleSin = sinf(nextAngle);
            lowerRight.z = nextAngleSin * ringRadius * radius;
            v[1] = lowerRight;
            NiColorA* c = colors + triangle * 3;
            c[2] = color;
            c[1] = color;
            c[0] = color;
            NiPoint3 upperRight;
            upperRight.x = previousHeight;
            upperRight.y = nextAngleCos * oldRadius * radius;
            upperRight.z = nextAngleSin * oldRadius * radius;
            ++triangle;
            v = vertices + triangle * 3;
            c = colors + triangle * 3;
            v[0] = upperRight;
            v[2] = lowerRight;
            v[1] = upperLeft;
            c[2] = color;
            c[1] = color;
            c[0] = color;
            ++triangle;
        }
    }

    // Close the equator with a fan about the origin.
    for (int j = 0; j < slices; ++j, ++triangle) {
        NiPoint3* v = vertices + triangle * 3;
        v[0] = NiPoint3(0, 0, 0);
        float y2 = cosf((j - 1) * longitudeStep) * ringRadius * radius;
        float z2 = sinf((j - 1) * longitudeStep) * ringRadius * radius;
        v[2] = NiPoint3(ringX * radius, y2, z2);
        float y1 = cosf(j * longitudeStep) * ringRadius * radius;
        float z1 = sinf(j * longitudeStep) * ringRadius * radius;
        v[1] = NiPoint3(ringX * radius, y1, z1);
        NiColorA* c = colors + triangle * 3;
        c[2] = color;
        c[1] = color;
        c[0] = color;
    }
    for (int i = 0; i < vertexCount; ++i) indices[i] = static_cast<unsigned short>(i);
    BSTriShape* mesh = BSGraphics_Utility_CreateTriShape(faceCount, indices, vertexCount, vertices, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
    MemoryManager_Deallocate(meshHeap(), vertices, false);
    MemoryManager_Deallocate(meshHeap(), colors, false);
    MemoryManager_Deallocate(meshHeap(), indices, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        NiObjectNET_ctor(alpha);
        alpha->methods = &DAT_142c5e0f8;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
    BSShaderProperty_SetFlag(property, 3, true);
    BSShaderProperty_SetFlag(property, 31, true);
    BSShaderProperty_SetFlag(property, 32, false);
    if (property) property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return mesh;
}
}   // namespace f4m_14281e610

// @f4 0x14281f660
// BSShaderUtil::GenerateBox   bsshaderutil.cpp:735
namespace f4m_14281f670 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) { 
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) { 
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void NiObjectNET_ctor(NiProperty*);
extern BSEffectShaderProperty* BSEffectShaderProperty_ctor(void*);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
extern BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* BSShaderUtil_GenerateBox(float width, float height, float depth, const NiColorA& color, bool flag) {
    width *= 0.5f;
    height *= 0.5f;
    depth *= 0.5f;
    NiPoint3 vertices[] = {
        NiPoint3(-width, height, depth),
        NiPoint3(width, height, depth),
        NiPoint3(width, -height, depth),
        NiPoint3(-width, -height, depth),
        NiPoint3(-width, height, -depth),
        NiPoint3(width, height, -depth),
        NiPoint3(width, -height, -depth),
        NiPoint3(-width, -height, -depth)
    };
    unsigned short indices[] = {
        0, 2, 1, 0, 3, 2,
        0, 7, 3, 0, 4, 7,
        1, 4, 0, 1, 5, 4,
        2, 5, 1, 2, 6, 5,
        3, 6, 2, 3, 7, 6,
        4, 6, 7, 4, 5, 6
    };
    NiColorA colors[] = {color, color, color, color, color, color, color, color};
    BSTriShape* mesh = BSGraphics_Utility_CreateTriShape(12, indices, 8, vertices, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        NiObjectNET_ctor(alpha);
        alpha->methods = &DAT_142c5e0f8;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
    BSShaderProperty_SetFlag(property, 3, true);
    BSShaderProperty_SetFlag(property, 31, true);
    BSShaderProperty_SetFlag(property, 32, false);
    if (flag) BSShaderProperty_SetFlag(property, 48, true);
    if (property) property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return mesh;
}
}   // namespace f4m_14281f670

// @f4 0x14281f9b0
// BSShaderUtil::GenerateUnscaledBox   bsshaderutil.cpp:802
namespace f4m_14281f9c0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline MemoryManager *meshHeap() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return &DAT_1438cc980;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiObjectNET {
  const NiPropertyMethods *methods;
  long refCount;
  const char *name;
  struct NiTimeController *controllers;
  struct NiExtraDataContainer *extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template <class T, class Owner> struct NiTFlags {
  T flags;
  explicit NiTFlags(T value) : flags(value) {}
  NiTFlags &operator=(const NiTFlags &rhs) {
    flags = rhs.flags;
    return *this;
  }
};
struct NiAlphaProperty : NiProperty {
  NiTFlags<unsigned short, NiProperty> flags;
  signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void NiObjectNET_ctor(NiProperty *);
extern BSEffectShaderProperty *BSEffectShaderProperty_ctor(void *);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty *, unsigned, bool);

struct BSTriShapeMethods {
  void *inherited[42];
  void (*attach)(BSTriShape *, NiProperty *);
};
class BSGeometry {};
struct BSTriShape : BSGeometry {
  const BSTriShapeMethods *methods;
  char geometryData[0x128];
  NiProperty *properties[2];
};
extern BSTriShape *BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short *, unsigned,
                                 const NiPoint3 *, void *, void *, void *,
                                 void *, void *, const NiColorA *, void *,
                                 void *, void *, void *, void *, bool);

class BSShaderUtil {
public:
  static BSGeometry *GenerateUnscaledBox();
};
// src: PC_PDB_2019 0x14281f9c0
BSGeometry *BSShaderUtil::GenerateUnscaledBox() {
  NiPoint3 kpoints[] = {
      NiPoint3(1, 1, 1),   NiPoint3(1, 1, -1),   NiPoint3(1, -1, 1),
      NiPoint3(1, -1, -1), NiPoint3(-1, 1, 1),   NiPoint3(-1, 1, -1),
      NiPoint3(-1, -1, 1), NiPoint3(-1, -1, -1),
  };
  unsigned short ktriconn[] = {
      2, 3, 1, 2, 1, 0, 5, 7, 6, 5, 6, 4, 7, 2, 6, 7, 3, 2,
      4, 0, 5, 5, 0, 1, 6, 0, 4, 6, 2, 0, 3, 7, 1, 7, 5, 1,
  };
  BSTriShape *mesh = BSGraphics_Utility_CreateTriShape(12, ktriconn, 8, kpoints, 0, 0, 0, 0, 0, 0,
                                   0, 0, 0, 0, 0, false);
  NiAlphaProperty *alpha = static_cast<NiAlphaProperty *>(
      MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
  if (alpha) {
    NiObjectNET_ctor(alpha);
    alpha->methods = &DAT_142c5e0f8;
    alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
    alpha->threshold = 0;
  } else {
    alpha = 0;
  }
  alpha->flags.flags |= 1;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
  mesh->methods->attach(mesh, alpha);
  void *storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
  BSEffectShaderProperty *property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
  BSShaderProperty_SetFlag(property, 3, true);
  BSShaderProperty_SetFlag(property, 31, true);
  BSShaderProperty_SetFlag(property, 32, false);
  if (property)
    property->methods->attach(property, mesh);
  NiProperty *old = mesh->properties[1];
  if (old != property) {
    if (property)
      _InterlockedIncrement(&property->refCount);
    mesh->properties[1] = property;
    if (old) {
      long remaining = _InterlockedDecrement(&old->refCount);
      if (!remaining)
        old->methods->deleteThis(old);
    }
  }
  return mesh;
}
}   // namespace f4m_14281f9c0

// @f4 0x14281fc40
// BSShaderUtil::MakePlanesForMinMaxBox   bsshaderutil.cpp:1417
namespace f4m_14281fc50 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A& operator*=(__m128 scalar)
    {
        Vector() = _mm_mul_ps(Vector(), scalar);
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& other)
    {
        Vector() = _mm_add_ps(Vector(), other.Vector());
        return *this;
    }

private:
    // Only the first three lanes carry point coordinates.
    __m128& Vector() { return *reinterpret_cast<__m128*>(this); }
    const __m128& Vector() const { return *reinterpret_cast<const __m128*>(this); }
};

class NiMatrix3
{
public:
    float entry[3][4];

    NiPoint3A RotatePoint(const NiPoint3& point) const
    {
        NiPoint3A rotated;
        rotated.x = entry[0][0] * point.x + entry[1][0] * point.y + entry[2][0] * point.z;
        rotated.y = entry[0][1] * point.x + entry[1][1] * point.y + entry[2][1] * point.z;
        rotated.z = entry[0][2] * point.x + entry[1][2] * point.y + entry[2][2] * point.z;
        return rotated;
    }
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiPoint3A operator*(const NiPoint3& point) const
    {
        NiPoint3A translation(translate);
        NiPoint3A rotated = rotate.RotatePoint(point);
        rotated *= _mm_set1_ps(scale);
        translation += rotated;
        return translation;
    }
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    NiPlane& operator=(const NiPlane& other)
    {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }

    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes
{
public:
    void SetPlane(unsigned index, const NiPlane& plane) { planes[index] = plane; }
    void EnableAllPlanes() { activePlanes = (1u << 6) - 1; }

private:
    NiPlane planes[6];
    unsigned activePlanes;
};

class BSShaderUtil
{
public:
    static void MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                      NiTransform& transform);
};

// src: shared symbol map
void BSShaderUtil::MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                         NiTransform& transform)
{
    const NiPoint3 worldMin = transform * minimum;
    const NiPoint3 worldMax = transform * maximum;

    planes.SetPlane(0, NiPlane(worldMin, NiPoint3(worldMax.x, worldMax.y, worldMin.z),
                               NiPoint3(worldMax.x, worldMin.y, worldMin.z)));
    planes.SetPlane(1, NiPlane(worldMax, NiPoint3(worldMin.x, worldMin.y, worldMax.z),
                               NiPoint3(worldMax.x, worldMin.y, worldMax.z)));
    planes.SetPlane(2, NiPlane(worldMin, NiPoint3(worldMin.x, worldMax.y, worldMax.z),
                               NiPoint3(worldMin.x, worldMax.y, worldMin.z)));
    planes.SetPlane(3, NiPlane(worldMax, NiPoint3(worldMax.x, worldMin.y, worldMin.z),
                               NiPoint3(worldMax.x, worldMax.y, worldMin.z)));
    planes.SetPlane(4, NiPlane(worldMax, NiPoint3(worldMin.x, worldMax.y, worldMin.z),
                               NiPoint3(worldMin.x, worldMax.y, worldMax.z)));
    // For the minimum-Y plane, the second point takes its Z from the maximum X.
    planes.SetPlane(5, NiPlane(worldMin, NiPoint3(worldMax.x, worldMin.y, worldMax.x),
                               NiPoint3(worldMin.x, worldMin.y, worldMax.z)));
    planes.EnableAllPlanes();
}
}   // namespace f4m_14281fc50

// @f4 0x142820130
// BSShaderUtil::RecursiveSetProjectedData   bsshaderutil.cpp:2855
namespace f4m_142820140 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7d9d0 {
    void* first;
    void* second;
    Pair_141b7d9d0(void* first, void* second) : first(first), second(second) {}
};

void* BSVisit_TraverseScenegraphGeometries_5(void* object, const Pair_141b7d9d0& pair);

// src: reasoned; BSVisit_TraverseScenegraphGeometries_5 with the two values packed into a pair. Name unknown.
void* BSShaderUtil_RecursiveSetProjectedData(void* object, void* first, void* second)
{
    return BSVisit_TraverseScenegraphGeometries_5(object, Pair_141b7d9d0(first, second));
}
}   // namespace f4m_142820140

// @f4 0x142820160
// BSShaderUtil::RecursiveSetProjectedUVParams   bsshaderutil.cpp:2760
namespace f4m_142820170 {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphGeometries_6(void* owner, void* value);

void BSShaderUtil_RecursiveSetProjectedUVParams(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphGeometries_6(owner, &saved);
}
}   // namespace f4m_142820170

// @f4 0x142820180
// BSShaderUtil::RecursiveSetProjectedUVColor   bsshaderutil.cpp:2805
namespace f4m_142820190 {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphGeometries_7(void* owner, void* value);

void BSShaderUtil_RecursiveSetProjectedUVColor(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphGeometries_7(owner, &saved);
}
}   // namespace f4m_142820190

// @f4 0x1428201a0
// BSShaderUtil::InvalidateRenderPasses   bsshaderutil.cpp:2904
namespace f4m_1428201b0 {
void DoInvalidateRenderPasses_f();
void BSVisit_TraverseScenegraphGeometries_8(void*, void (*)());

void BSShaderUtil_InvalidateRenderPasses(void* apArg1)
{
    BSVisit_TraverseScenegraphGeometries_8(apArg1, DoInvalidateRenderPasses_f);
}
}   // namespace f4m_1428201b0

// @f4 0x1428201c0
// BSShaderUtil::ClearRenderPasses   bsshaderutil.cpp:2926
namespace f4m_1428201d0 {
class BSGeometry;

typedef uint32_t (*GeometryVisitor)(BSGeometry* geometry);

uint32_t DoClearRenderPasses_f(BSGeometry* geometry);
uint32_t BSVisit_TraverseScenegraphGeometries_8(BSGeometry* root, GeometryVisitor visit);

// A piece of renderable geometry.  src: modding community (F4SE BSGeometry)
class BSGeometry {
public:
    uint32_t UpdateShaderProperty();
};

// Runs the shader property update over this geometry.  src: modding community (F4SE 0.6.23)
uint32_t BSGeometry::UpdateShaderProperty()
{
    return BSVisit_TraverseScenegraphGeometries_8(this, DoClearRenderPasses_f);
}
}   // namespace f4m_1428201d0

// @f4 0x142820420
// BSShaderUtil::SetCameraFOV   bsshaderutil.cpp:2931
namespace f4m_142820430 {
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(bool bOrtho = false);
};

struct NiRectF {
    float m_left, m_right, m_top, m_bottom;
};

class NiUpdateData {
public:
    float fTime;
    void* pCamera;
    void* pCuller;
    int uiFlags;
};

class NiAVObject {
public:
    // Only the base extent is known from the first NiCamera field.
    uint64_t field000, field008, field010, field018;
    uint64_t field020, field028, field030, field038;
    uint64_t field040, field048, field050, field058;
    uint64_t field060, field068, field070, field078;
    uint64_t field080, field088, field090, field098;
    uint64_t field0A0, field0A8, field0B0, field0B8;
    uint64_t field0C0, field0C8, field0D0, field0D8;
    uint64_t field0E0, field0E8, field0F0, field0F8;
    uint64_t field100, field108, field110, field118;
    void Update(NiUpdateData& kData);
};

class NiCamera : public NiAVObject {
public:
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRectF m_kPort;
    float m_fLODAdjust;
    void SetViewFrustum(const NiFrustum& kFrustum);
};

extern const float DEG_TO_RAD_f;  // DEG_TO_RAD
extern const float DAT_1438c7bd8;  // Reference field of view in degrees
extern unsigned int BSGraphics_gRenderTargetManager;
extern unsigned int DAT_14384fd34;

class BSShaderUtil {
public:
    static void SetCameraFOV(NiCamera* apCamera, float afFOV, float afFar, float afNear);
};

// src: PC_PDB_2019 0x142820430
void BSShaderUtil::SetCameraFOV(NiCamera* apCamera, float afFOV, float afFar, float afNear)
{
    // Q14: Scope the independent writes and keep the paired calculations in evaluation order.
    {
        NiCamera* __restrict camera = apCamera;
        camera->m_fLODAdjust = afFOV / DAT_1438c7bd8;
    }
    float halfFov = DEG_TO_RAD_f * afFOV * 0.5f;

    NiFrustum fr;
    fr.m_fNear = afNear;
    NiRectF rect = {0, 1, 1, 0};
    {
        NiRectF* __restrict view = &apCamera->m_kPort;
        *view = rect;
    }
    fr.m_fFar = afFar;
    apCamera->m_fMaxFarNearRatio = afFar / afNear;

    // The viewport spans are vertical then horizontal. Pixel dimensions are width then height.
    float resolution[2] = {(float)BSGraphics_gRenderTargetManager, (float)DAT_14384fd34};
    float span[2] = {
        apCamera->m_kPort.m_top - rect.m_bottom,
        apCamera->m_kPort.m_right - apCamera->m_kPort.m_left
    };
    float pixels[2] = {span[1] * resolution[0], span[0] * resolution[1]};
    float aspect = pixels[1] / pixels[0];
    float scale = 0.5625f / aspect;
    float t = tanf(halfFov);
    fr.m_fLeft = -(t * scale);
    fr.m_fRight = t * scale;
    fr.m_fBottom = -(t * aspect * scale);
    fr.m_fTop = t * aspect * scale;
    apCamera->SetViewFrustum(fr);

    NiUpdateData UpdateData = {0.0f, 0, 0, 0};
    apCamera->Update(UpdateData);
}
}   // namespace f4m_142820430

// @f4 0x1428205c0
// BSShaderUtil::GetD3DFromNi   bsshaderutil.cpp:3068
namespace f4m_1428205d0 {
struct NiMatrix3 {
    float entry[3][4];
};

struct Matrix4 {
    float m[4][4];
};

struct RendererState {
    uint8_t unk00;
};

extern __declspec(thread) RendererState* BSGraphics_pCurContext;
extern RendererState* BSGraphics_pDefaultContext;

// The renderer state block of the calling thread, or the default one when the thread has none.
inline uint8_t* GetShadowState()
{
    RendererState* state = BSGraphics_pCurContext;
    if (state)
        return reinterpret_cast<uint8_t*>(state) + 0x1b70;
    return reinterpret_cast<uint8_t*>(BSGraphics_pDefaultContext) + 0x1b70;
}

// Builds a scaled world matrix whose translation is relative to the camera position.
void BSShaderUtil_GetD3DFromNi(Matrix4* out, const NiMatrix3* rotate, const NiPoint3* position, float scale)
{
    out->m[0][0] = scale * rotate->entry[0][0];
    out->m[0][1] = scale * rotate->entry[0][1];
    out->m[0][2] = scale * rotate->entry[0][2];
    out->m[0][3] = 0.0f;
    out->m[1][0] = scale * rotate->entry[1][0];
    out->m[1][1] = scale * rotate->entry[1][1];
    out->m[1][2] = scale * rotate->entry[1][2];
    out->m[1][3] = 0.0f;
    out->m[2][0] = scale * rotate->entry[2][0];
    out->m[2][1] = scale * rotate->entry[2][1];
    out->m[2][2] = scale * rotate->entry[2][2];
    out->m[2][3] = 0.0f;
    const NiPoint3& camera = *reinterpret_cast<const NiPoint3*>(GetShadowState() + 0x6b0);
    out->m[3][0] = position->x - camera.x;
    out->m[3][1] = position->y - camera.y;
    out->m[3][2] = position->z - camera.z;
    out->m[3][3] = 1.0f;
}
}   // namespace f4m_1428205d0

// @f4 0x1428206c0
// BSShaderUtil::GetD3DFromNiNoAdjust   bsshaderutil.cpp:3089
namespace f4m_1428206d0 {
struct Matrix4x4 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

struct ScaledTransform {
    float r00;
    float r01;
    float r02;
    float unk0c;
    float r10;
    float r11;
    float r12;
    float unk1c;
    float r20;
    float r21;
    float r22;
    float unk2c;
    float t0;
    float t1;
    float t2;
    float scale;
};

void BSShaderUtil_GetD3DFromNiNoAdjust(Matrix4x4* dest, const ScaledTransform* src)
{
    float s = src->scale;
    dest->m00 = src->r00 * s;
    dest->m01 = src->r01 * s;
    dest->m02 = src->r02 * s;
    dest->m03 = 0.0f;
    dest->m10 = src->r10 * s;
    dest->m11 = src->r11 * s;
    dest->m12 = src->r12 * s;
    dest->m13 = 0.0f;
    dest->m20 = src->r20 * s;
    dest->m21 = src->r21 * s;
    dest->m22 = src->r22 * s;
    dest->m23 = 0.0f;
    dest->m30 = src->t0;
    dest->m31 = src->t1;
    dest->m32 = src->t2;
    dest->m33 = 1.0f;
}
}   // namespace f4m_1428206d0

// @f4 0x142820760
// BSShaderUtil::GetD3DFromNiNoAdjust   bsshaderutil.cpp:3094
namespace f4m_142820770 {
struct Matrix4x3Scaled {
    float m00;   
    float m01;   
    float m02;   
    uint32_t unk0c; 
    float m10;   
    float m11;   
    float m12;   
    uint32_t unk1c; 
    float m20;   
    float m21;   
    float m22;   
    uint32_t unk2c; 
    float x;     
    float y;     
    float z;     
    float w;     
};

struct Vector3Float {
    float x;
    float y;
    float z;
};

struct Matrix3x3Float {
    float m00;
    float m01;
    float m02;
    float pad03;
    float m10;
    float m11;
    float m12;
    float pad13;
    float m20;
    float m21;
    float m22;
};

struct Vector3Int {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void BSShaderUtil_GetD3DFromNiNoAdjust_2(Matrix4x3Scaled* result, const Matrix3x3Float* matrix, const Vector3Int* translation, float scale)
{
    result->m00 = scale * matrix->m00;
    result->m01 = scale * matrix->m01;
    result->m02 = scale * matrix->m02;
    result->unk0c = 0;
    result->m10 = scale * matrix->m10;
    result->m11 = scale * matrix->m11;
    result->m12 = scale * matrix->m12;
    result->unk1c = 0;
    result->m20 = scale * matrix->m20;
    result->m21 = scale * matrix->m21;
    result->m22 = scale * matrix->m22;
    result->unk2c = 0;
    *(uint32_t*)&result->x = translation->x;
    *(uint32_t*)&result->y = translation->y;
    *(uint32_t*)&result->z = translation->z;
    result->w = 1.0f;
}
}   // namespace f4m_142820770

// @f4 0x142820800
// BSShaderUtil::GetD3DTransposeFromNi   bsshaderutil.cpp:3114
namespace f4m_142820810 {
struct Source_142820810 {
    char pad00[0x30];
    char point[0xc];  // 30
    float radius;     // 3C
};
void* BSShaderUtil_GetD3DTransposeFromNi(void* a, Source_142820810* source, void* point, float radius);

// Calls BSShaderUtil_GetD3DTransposeFromNi with the source's point (+0x30) and radius (+0x3c).
void* BSShaderUtil_GetD3DTransposeFromNi_2(void* a, Source_142820810* source)
{
    return BSShaderUtil_GetD3DTransposeFromNi(a, source, source->point, source->radius);
}
}   // namespace f4m_142820810

// @f4 0x142820820
// BSShaderUtil::GetD3DTransposeFromNi   bsshaderutil.cpp:3119
namespace f4m_142820830 {
struct RenderState_142820830 {
    char pad00[0x6b0];
    float offset[3];            // 0x6b0
};

struct Context_142820830 {
    char pad[0x1b70];
    RenderState_142820830 state;
};

extern __declspec(thread) Context_142820830* BSGraphics_pCurContext;
extern Context_142820830* BSGraphics_pDefaultContext;

void BSShaderUtil_GetD3DTransposeFromNi(float* out, const float* rotation, const float* position, float scale)
{
    RenderState_142820830& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    out[0] = scale * rotation[0];
    out[1] = scale * rotation[4];
    out[2] = scale * rotation[8];
    out[3] = position[0] - s.offset[0];
    out[4] = scale * rotation[1];
    out[5] = scale * rotation[5];
    out[6] = scale * rotation[9];
    out[7] = position[1] - s.offset[1];
    out[8] = scale * rotation[2];
    out[9] = scale * rotation[6];
    out[10] = scale * rotation[10];
    out[11] = position[2] - s.offset[2];
    out[15] = 1.0f;
}
}   // namespace f4m_142820830

// @f4 0x142820910
// BSShaderUtil::GetD3DTransposeFromNiNoAdjust   bsshaderutil.cpp:3137
namespace f4m_142820920 {
// A row/column transform matrix. Rows 0-2 hold the rotation, row 3 holds the
// translation along x, y, z, and the bottom-right element holds the scale.
struct Matrix44 {
    float m[4][4];
};

void BSShaderUtil_GetD3DTransposeFromNiNoAdjust(Matrix44* out, const Matrix44* in)
{
    float s = in->m[3][3];
    out->m[0][0] = in->m[0][0] * s;
    out->m[0][1] = in->m[1][0] * s;
    out->m[0][2] = in->m[2][0] * s;
    out->m[0][3] = in->m[3][0];
    out->m[1][0] = in->m[0][1] * s;
    out->m[1][2] = in->m[2][1] * s;
    out->m[1][1] = in->m[1][1] * s;
    out->m[1][3] = in->m[3][1];
    out->m[2][0] = in->m[0][2] * s;
    out->m[2][1] = in->m[1][2] * s;
    out->m[2][2] = in->m[2][2] * s;
    out->m[2][3] = in->m[3][2];
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
}
}   // namespace f4m_142820920

// @f4 0x1428209b0
// BSShaderUtil::GetD3DTransposeFromNiNoAdjust   bsshaderutil.cpp:3142
namespace f4m_1428209c0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
	float f20;
	float f24;
	float f28;
};

struct Object
{
	float f0;
	float f4;
	float f8;
	unsigned int uc;
	float f10;
	float f14;
	float f18;
	unsigned int u1c;
	float f20;
	float f24;
	float f28;
	unsigned int u2c;
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void BSShaderUtil_GetD3DTransposeFromNiNoAdjust_2(Object* apThis, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apThis->f0 = afArg3 * apArg1->f0;
	apThis->f4 = afArg3 * apArg1->f10;
	apThis->f8 = afArg3 * apArg1->f20;
	apThis->uc = apArg2->u0;
	apThis->f10 = afArg3 * apArg1->f4;
	apThis->f18 = afArg3 * apArg1->f24;
	apThis->f14 = afArg3 * apArg1->f14;
	apThis->u1c = apArg2->u4;
	float v0 = afArg3 * apArg1->f8;
	apThis->f20 = v0;
	apThis->f24 = afArg3 * apArg1->f18;
	apThis->f28 = afArg3 * apArg1->f28;
	unsigned int v1 = apArg2->u8;
	apThis->u3c = 0x3f800000;
	apThis->u2c = v1;
	apThis->u30 = 0;
	apThis->u38 = 0;
}
}   // namespace f4m_1428209c0

// @f4 0x142820a50
// BSShaderUtil::CombineObjects   bsshaderutil.cpp:3389
namespace f4m_142820a60 {
struct ShaderProperty;
struct ShaderMethods {
  void *propertyMethods[54];
  unsigned (*getType)(ShaderProperty *);
};
struct ShaderProperty {
  ShaderMethods *methods;
};
struct Geometry {
  char sceneState[0x138];
  ShaderProperty *property;
};
struct GeometryList {
  void *allocation;
  Geometry **objects;
};
struct MaterialKey {
  unsigned textureWidth[5], textureHeight[5], textureFormat[5];
  unsigned char options[6];
  unsigned __int64 flags;
};
extern void BSGraphics_FillCanMergeStruct(MaterialKey *, Geometry *);
extern void BSCRC32_GenerateCRC(unsigned *, const void *, unsigned, unsigned);
struct ScratchAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  void *BSTObjectArenaScrapAlloc_Allocate(size_t);
};
struct GeometryGroup {
  Geometry *objects[512];
  unsigned count, hash;
  GeometryGroup() : count(0), hash(0) { memset(objects, 0, sizeof(objects)); }
  void append(Geometry *object) { objects[count++] = object; }
};
enum VisitControl { Stop, Continue };

template <class T> struct ScratchQueue : ScratchAllocator {
  struct Page {
    unsigned char storage[sizeof(T) * 32];
    Page *next;
    Page(Page **&link, Page *&last) : next(0) {
      *link = this;
      link = &next;
      last = this;
    }
    T *begin() { return reinterpret_cast<T *>(storage); }
    T *end() { return begin() + 32; }
  };
  Page *head, **appendLink, *tail, *spare;
  T *back, *front;
  unsigned size;
  ScratchQueue() {
    BSTObjectArenaScrapAllocBase_ctor();
    head = 0;
    appendLink = &head;
    tail = 0;
    spare = 0;
    back = 0;
    front = 0;
    size = 0;
  }
  T *allocate() {
    if (!tail || back == tail->end()) {
      Page *page = spare;
      if (page)
        spare = page->next;
      else
        page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(sizeof(Page)));
      if (page)
        new (page) Page(appendLink, tail);
      else
        tail = 0;
      back = reinterpret_cast<T *>(tail);
      if (!front)
        front = back;
    }
    ++size;
    return back++;
  }
  struct Iterator {
    T *element;
    Page *page;
    Iterator(const Iterator &it) : element(it.element), page(it.page) {}
    Iterator(T *v, Page *p) : element(v), page(p) {}
  };
  Iterator end() const {
    T *value = back;
    if (tail && value >= tail->end() && tail->next)
      value = tail->next->begin();
    return Iterator(value, 0);
  }
  Iterator begin() const {
    return front == back ? end() : Iterator(head ? front : 0, head);
  }
  template <class Visitor> void visit(Visitor &visitor) {
    Page *p = head;
    T *value = front, *end = p->end();
    VisitControl control = Continue;
    for (unsigned remaining = size; remaining-- && control == Continue;) {
      control = visitor(*value);
      if (++value >= end) {
        p = p->next;
        if (p) {
          value = p->begin();
          end = p->end();
        }
      }
    }
  }
};
struct GroupCollector {
  Geometry *const &object;
  const unsigned &hash;
  bool found;
  VisitControl operator()(GeometryGroup &group) {
    if (group.hash == hash) {
      group.append(object);
      found = true;
      return Stop;
    }
    return Continue;
  }
};
struct GeometryBatcher;
extern void BSShaderUtil_CombineSortedObjects(GeometryBatcher *, Geometry **, unsigned, bool);
struct GroupDispatcher {
  GeometryBatcher *const &batcher;
  const bool &mode;
  VisitControl operator()(GeometryGroup &group) {
    if (group.count)
      BSShaderUtil_CombineSortedObjects(batcher, group.objects, group.count, mode);
    return Continue;
  }
};
extern void BSTObjectArena_dtor(ScratchQueue<Geometry *> *);
extern void BSTObjectArena_dtor_2(ScratchQueue<GeometryGroup> *);
void BSShaderUtil_CombineObjects(GeometryBatcher *batcher, GeometryList *list, unsigned limit,
                   bool mode, unsigned start) {
  while (limit > 512) {
    ScratchQueue<Geometry *> sublist;
    BSShaderUtil_CombineObjects(batcher, list, 512, mode, start);
    limit -= 512;
    start += 512;
    BSTObjectArena_dtor(&sublist);
  }
  ScratchQueue<GeometryGroup> groups;
  new (groups.allocate()) GeometryGroup;
  for (unsigned i = start; i < limit; ++i) {
    Geometry *geometry = list->objects[i];
    if (geometry &&
        geometry->property->methods->getType(geometry->property) == 8) {
      MaterialKey key;
      BSGraphics_FillCanMergeStruct(&key, geometry);
      unsigned hash;
      BSCRC32_GenerateCRC(&hash, &key, sizeof(key), 0);
      GroupCollector collector = {geometry, hash, false};
      groups.visit(collector);
      if (!collector.found) {
        GeometryGroup *group = new (groups.allocate()) GeometryGroup;
        group->objects[0] = geometry;
        group->hash = hash;
        group->count = 1;
      }
    } else {
      groups.begin().element->append(geometry);
    }
  }
  GroupDispatcher dispatch = {batcher, mode};
  groups.visit(dispatch);
  BSTObjectArena_dtor_2(&groups);
}
}   // namespace f4m_142820a60

// @f4 0x1428224a0
// BSShaderUtil::UndoTintGeometry   bsshaderutil.cpp:3919
namespace f4m_1428224b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class Ref_1428224b0
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Ext_1428224b0
{
    char pad00[0x18];
    Ref_1428224b0* ref;         // 0x18
    int32_t value;              // 0x20
};

struct Obj_1428224b0
{
    char pad00[0x138];
    Ref_1428224b0* ref;         // 0x138
};

extern char DAT_146722d70;
Ext_1428224b0* NiObjectNET_GetExtraData(Obj_1428224b0* obj, void* key);
void NiObjectNET_RemoveExtraData(Obj_1428224b0* obj, void* key);

void BSShaderUtil_UndoTintGeometry(Obj_1428224b0* obj, void* unused)
{
    if (!obj)
        return;
    Ext_1428224b0* ext = NiObjectNET_GetExtraData(obj, &DAT_146722d70);
    if (!ext)
        return;
    Ref_1428224b0* incoming = ext->ref;
    Ref_1428224b0* old = obj->ref;
    if (old != incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        obj->ref = incoming;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (incoming && AtomicDecrement(&incoming->refCount) == 0)
        incoming->Destroy();
    ext->value = 0;
    ext->ref = 0;
    NiObjectNET_RemoveExtraData(obj, &DAT_146722d70);
}
}   // namespace f4m_1428224b0

// @f4 0x142822630
// BSShaderUtil::PrepareObjectWithNoLightingRecurse   bsshaderutil.cpp:4099
namespace f4m_142822640 {
typedef __int64 (*Callback)(void);
typedef __int64 (*Callback2)(__int64);
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void BSGeometry_AttachProperty(__int64, __int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSShaderProperty_SetFlag(__int64, int, unsigned char);
__int64 BSEffectShaderProperty_ctor(__int64);
void BSShaderUtil_PrepareObjectWithNoLightingRecurse(__int64);

void BSShaderUtil_PrepareObjectWithNoLightingRecurse(__int64 obj)
{
    __int64 value2;
    __int64 value3;
    unsigned int index;
    __int64 value4;
    unsigned int value5;
    __int64 ptr = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x40))();
    __int64 value = ptr;
    if (ptr != 0) {
        if (*(__int64*)((char*)ptr + 0x138) == 0) {
            if (*(int*)DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            value2 = MemoryManager_Allocate((__int64)DAT_1438cc980, 136, 0, 0);
            if (value2 != 0) {
                value3 = BSEffectShaderProperty_ctor(value2);
            } else {
                value3 = 0;
            }
            BSShaderProperty_SetFlag(value3, 48, 1);
            BSGeometry_AttachProperty(value, value3);
            return;
        }
    }
    __int64 ptr2 = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
    __int64 ptr3 = ptr2;
    if (ptr2 != 0) {
        if (*(int*)((char*)ptr2 + 0xbc) != 0) {
            index = 0;
            if ((unsigned short)index < *(unsigned short*)((char*)ptr2 + 0x132)) {
                do {
                    value4 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x128) + (__int64)index * 8);
                    if (value4 != 0) {
                        BSShaderUtil_PrepareObjectWithNoLightingRecurse(value4);
                    }
                    value5 = *(unsigned short*)((char*)ptr3 + 0x132);
                    ++index;
                } while (index < value5);
            }
        }
    }
}
}   // namespace f4m_142822640

// @f4 0x1428227b0
// <lambda_053cdb09b547cab9fd5e6f9dc8e35001>::operator()   bsshaderutil.cpp:119
namespace f4m_1428227c0 {
class BSShaderMaterial
{
public:
	uint8_t unk00[0x30];
	uint32_t uiRefCount;  // 30
};

class BSShaderProperty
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
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void SetAlpha(float afAlpha);  // 190
	virtual float GetAlpha() const;        // 198

	void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

	uint8_t unk08[0x50];
	BSShaderMaterial* pMaterial;  // 58
};

class BSGeometry
{
public:
	uint8_t unk00[0x138];
	BSShaderProperty* pShaderProperty;  // 138
};

// src: reasoned - geometry visitor that applies an alpha to each shader property (optionally only lowering it),
// re-setting the material as unique first when the count at material+0x30 is zero.
struct SetGeometryAlphaFunctor
{
	uint32_t lambda_053cdb09_op_call(BSGeometry* apGeometry);

	float fAlpha;          // 00
	bool bOnlyIfLower;     // 04
};

uint32_t SetGeometryAlphaFunctor::lambda_053cdb09_op_call(BSGeometry* apGeometry)
{
	BSShaderProperty* pProperty = apGeometry->pShaderProperty;
	if (pProperty && (!bOnlyIfLower || pProperty->GetAlpha() > fAlpha)) {
		if (pProperty->pMaterial->uiRefCount == 0)
			pProperty->SetMaterial(pProperty->pMaterial, true);
		pProperty->SetAlpha(fAlpha);
	}
	return 0;
}
}   // namespace f4m_1428227c0

// @f4 0x142822820
// GeomTestFuncs::IsEditorModifiable   bsshaderutil.cpp:2402
namespace f4m_142822830 {
struct AlphaPropertyData
{
    bool HasHighestFlag() const
    {
        const uint16_t highestFlag = flags >> 15;
        return (highestFlag & 1) != 0;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint16_t flags;   // 0x28
};

struct GeometryProperties
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    AlphaPropertyData* alphaProperty;   // 0x130
};

// Selects the geometry for BSShaderUtil::SetEditorAlphaTestRef: true when bit 15 of the alpha property's flags is set.
bool GeomTestFuncs_IsEditorModifiable_2(GeometryProperties* geometry)
{
    if (geometry->alphaProperty && geometry->alphaProperty->HasHighestFlag())
        return true;
    return false;
}
}   // namespace f4m_142822830

// @f4 0x142822850
// GeomTestFuncs::IsDecal   bsshaderutil.cpp:2410
namespace f4m_142822860 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142822860;
struct Object2_142822860;

struct Object_142822860
{
    uint8_t pad0[0x138];
    Object2_142822860* m138; // +0x138
};

struct Object2_142822860
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};


bool GeomTestFuncs_IsDecal_2(Object_142822860* apArg1)
{
    if (apArg1->m138 != 0 && (unsigned __int64)(apArg1->m138->m30 & 0x4000000) > 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_142822860

// @f4 0x1428228a0
// `BSShaderUtil::SetTexturesCanDegrade'::`2'::functor::operator()   bsshaderutil.cpp:2524
namespace f4m_1428228b0 {
struct Target_1428228b0 {
    char pad00[0x18];
    uint32_t flags;  // 18
};
struct Object_1428228b0 {
    char pad00[8];
    bool enabled;  // 08
};

// Copies the object's flag into bit 6 of the target's flags; answers 1.
uint32_t f_2_functor_op_call(Object_1428228b0* object, Target_1428228b0* target)
{
    if (target) {
        if (object->enabled) {
            target->flags |= 0x40;
        } else {
            target->flags &= ~0x40u;
        }
    }
    return 1;
}
}   // namespace f4m_1428228b0

// @f4 0x1428228d0
// <lambda_0e61fceb422e1482113a5d5913029baf>::<lambda_0e61fceb422e1482113a5d5913029baf>   bsshaderutil.cpp:2540
namespace f4m_1428228e0 {
void* lambda_0e61fceb_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1428228e0

// @f4 0x1428228e0
// <lambda_0e61fceb422e1482113a5d5913029baf>::operator()   bsshaderutil.cpp:2536
namespace f4m_1428228f0 {
struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168() = 0;
    virtual void unknown170() = 0;
    virtual void unknown178() = 0;
    virtual void unknown180() = 0;
    virtual void unknown188() = 0;
    virtual void unknown190() = 0;
    virtual void unknown198() = 0;
    virtual void unknown1a0() = 0;
    virtual void unknown1a8(void* value) = 0;
};

struct Object
{
    uint8_t unknown000[0x138];
    Interface* target;
};

bool lambda_0e61fceb_op_call(void* const& object, Object* source)
{
    Interface* target = source->target;
    if (target != NULL)
    {
        target->unknown1a8(object);
    }
    return true;
}
}   // namespace f4m_1428228f0

// @f4 0x142822920
// <lambda_d171ebc84658118f7fbfbe3e292dff5a>::operator()   bsshaderutil.cpp:2545
namespace f4m_142822930 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8(void* value);
};

struct Container
{
    uint8_t unknown000[0x138];
    Object* object;
};

struct Holder
{
    void* value;
};

int lambda_d171ebc8_op_call(Holder* holder, Container* container)
{
    Object* object = container->object;
    if (object != NULL)
    {
        object->unknown1a8(holder->value);
    }
    return 0;
}
}   // namespace f4m_142822930

// @f4 0x142822950
// `anonymous namespace'::SetModelSpaceProjectionFlag   bsshaderutil.cpp:2864
namespace f4m_142822960 {
extern uint8_t BSLightingShaderProperty_ms_RTTI;
extern uint8_t BSGrassShaderProperty_ms_RTTI;

// src: RTTI
struct BSShaderProperty
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();

    void SetFlag(uint32_t flag, bool enabled);
};

struct ShaderOwner_142822960
{
    uint8_t unk00[0x138];           
    BSShaderProperty* shader;       
};

int SetModelSpaceProjectionFlag_f(ShaderOwner_142822960* owner)
{
    if ((owner->shader != 0 && owner->shader->unk10() == &BSLightingShaderProperty_ms_RTTI) ||
        (owner->shader != 0 && owner->shader->unk10() == &BSGrassShaderProperty_ms_RTTI))
    {
        BSShaderProperty* shader = owner->shader;
        if (shader != 0)
            shader->SetFlag(0x17, true);
    }
    return 0;
}
}   // namespace f4m_142822960

// @f4 0x1428229c0
// `anonymous namespace'::DoInvalidateRenderPasses   bsshaderutil.cpp:2889
namespace f4m_1428229d0 {
struct ShaderPropertyData
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t unk28;
    int lastRenderPassState;   // 0x2c
};

struct GeometryProperties
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    ShaderPropertyData* shaderProperty;   // 0x138
};

enum VisitControl
{
    kVisit_Continue = 0
};

// Visitor of the geometry below an object: resets the render pass state kept in the shader property.
VisitControl DoInvalidateRenderPasses_f(GeometryProperties* geometry)
{
    if (geometry->shaderProperty)
        geometry->shaderProperty->lastRenderPassState = INT32_MAX;
    return kVisit_Continue;
}
}   // namespace f4m_1428229d0

// @f4 0x1428229e0
// `anonymous namespace'::DoClearRenderPasses   bsshaderutil.cpp:2911
namespace f4m_1428229f0 {
struct Object_1428229f0 {
    char pad00[0x138];
    void* target;  // 138
};
void BSShaderProperty_ClearRenderPasses(void* target);

// Runs BSShaderProperty_ClearRenderPasses on the target at +0x138 when there is one; answers 0.
uint32_t DoClearRenderPasses_f(Object_1428229f0* object)
{
    void* target = object->target;
    if (target) {
        BSShaderProperty_ClearRenderPasses(target);
    }
    return 0;
}
}   // namespace f4m_1428229f0

// @f4 0x142822a10
// CanObjectMerge   bsshaderutil.cpp:3176
namespace f4m_142822a20 {
class Target_142822a20 {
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual int32_t GetKind();  // slot 54
};
struct Object_142822a20 {
    char pad00[0x138];
    Target_142822a20* target;  // 138
};

// True when the object exists and its target's kind (slot 54) is 8.
bool CanObjectMerge_f(Object_142822a20* object)
{
    if (!object) {
        return false;
    }
    return object->target->GetKind() == 8;
}
}   // namespace f4m_142822a20

// @f4 0x142822a50
// BSGraphics::FillCanMergeStruct   bsshaderutil.cpp:3197
namespace f4m_142822a60 {
namespace BSGraphics {
class Texture;
enum Format { FORMAT_UNKNOWN = 0 };

class Renderer {
public:
  void GetTextureDimensions(Texture *apTexture, unsigned int &arWidth,
                            unsigned int &arHeight);
  Format GetTextureFormat(Texture *apTexture);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class NiTexture {
public:
  char pad00[0x38];
  BSGraphics::Texture *pRendererTexture;
};

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual int GetType() const;
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void *GetDetailTexture() const;
  char pad08[0x48 - 0x08];
  NiTexture *spDiffuseTexture;
  NiTexture *spNormalTexture;
  NiTexture *spRimSoftLightingTexture;
  NiTexture *spSmoothSpecTexture;
  char pad68[0xc0 - 0x68];
  NiTexture *spEnvironmentTexture;
};

class BSShaderProperty {
public:
  char pad00[0x30];
  unsigned __int64 uiFlags;
  char pad38[0x58 - 0x38];
  BSShaderMaterial *pMaterial;
  bool GetFlag(unsigned __int64 auiFlag) const {
    return (uiFlags & auiFlag) > 0;
  }
};

class BSGeometry {
public:
  char pad00[0x138];
  BSShaderProperty *spShaderProperty;
  unsigned __int64 GetVertexDesc() const;
};

class BSTriShape : public BSGeometry {};

namespace BSGraphics {
struct CanMergeStruct {
  unsigned int uiWidth[5];
  unsigned int uiHeight[5];
  Format eFormat[5];
  bool b3c;
  bool b3d;
  bool b3e;
  bool b3f;
  bool b40;
  bool b41;
  unsigned __int64 uiVertexDesc;
};

void FillCanMergeStruct(CanMergeStruct &arData, const BSTriShape &arGeom);
}

// src: PC_PDB_2019 0x142822a60
void BSGraphics::FillCanMergeStruct(CanMergeStruct &arData,
                                    const BSTriShape &arGeom) {
  BSShaderProperty *pShaderProp = arGeom.spShaderProperty;
  BSShaderMaterial *pMaterial = pShaderProp->pMaterial;
  NiTexture *pnitex[5] = {pMaterial->spDiffuseTexture,
                          pMaterial->spNormalTexture,
                          pMaterial->spSmoothSpecTexture, (NiTexture *)0};
  if (pMaterial->GetType() == 2)
    pnitex[3] = pMaterial->spEnvironmentTexture;
  for (unsigned int i = 0; i < 5; ++i) {
    if (pnitex[i]) {
      Texture *pTexture = pnitex[i]->pRendererTexture;
      BSGraphics_gRenderer.GetTextureDimensions(pTexture, arData.uiWidth[i],
                                         arData.uiHeight[i]);
      arData.eFormat[i] = BSGraphics_gRenderer.GetTextureFormat(pTexture);
    } else {
      arData.eFormat[i] = FORMAT_UNKNOWN;
      arData.uiHeight[i] = 0;
      arData.uiWidth[i] = 0;
    }
  }
  arData.b3c = pShaderProp->GetFlag(0x4000000);
  arData.b3d = pShaderProp->GetFlag(0x1000000000);
  arData.b3e = pShaderProp->GetFlag(0x4000000000) && pnitex[3];
  arData.b40 = pShaderProp->GetFlag(0x2000000000);
  arData.b41 = pShaderProp->GetFlag(0x10);
  arData.uiVertexDesc = arGeom.GetVertexDesc() & 0xf7fdfffff0ffff00;
  arData.b3f = pMaterial->GetDetailTexture() != 0;
}
}   // namespace f4m_142822a60

// @f4 0x142822be0
// `BSShaderUtil::CombineObjects'::`2'::Bucket::Bucket   bsshaderutil.cpp:3395
namespace f4m_142822bf0 {
// Zeroes a 0x1000-byte block and the trailing qword after it.
void* f_2_Bucket_ctor(void* self)
{
    memset(reinterpret_cast<char*>(self) + 0x1000, 0, 8);
    memset(self, 0, 0x1000);
    return self;
}
}   // namespace f4m_142822bf0

// @f4 0x142822c90
// <lambda_e5d2ff3f7d7b74b0882cbbeae17ab122>::operator()   bsshaderutil.cpp:3458
namespace f4m_142822ca0 {
struct Buffer_142822ca0 {
    char data[0x1000];
    uint32_t used;  // 1000
};
struct Context_142822ca0 {
    void** target;  // 00
    uint8_t* flag;  // 08
};
void BSShaderUtil_CombineSortedObjects(void* target, Buffer_142822ca0* buffer, uint32_t used, uint8_t flag);

// Flushes the buffer to the target when it holds anything; answers 1.
uint32_t lambda_e5d2ff3f_op_call(Context_142822ca0* context, Buffer_142822ca0* buffer)
{
    uint32_t used = buffer->used;
    if (used) {
        BSShaderUtil_CombineSortedObjects(*context->target, buffer, used, *context->flag);
    }
    return 1;
}
}   // namespace f4m_142822ca0

// @f4 0x142822cf0
// <lambda_b27fa9bdf2ab79b38a35d3cda3a059c4>::operator()   bsshaderutil.cpp:3611
namespace f4m_142822d00 {
namespace BSGraphics
{
    class Texture;
    enum Format : int;

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* texture, unsigned int& width,
                                  unsigned int& height, unsigned int& arraySize);
        Format GetTextureFormat(Texture* texture);
        static bool IsFormatSRGB(unsigned int format);
    };
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;

        FileID() : uiFile(0), uiExt(0) {}
    };

    struct ID : public FileID
    {
        unsigned int uiDir;

        ID() : uiDir(0) {}
    };
}

namespace BSTextureArray
{
    namespace StaticTexture
    {
        struct LoadDesc
        {
            BSResource::ID ID;
            unsigned int uiIndex;
            unsigned int uiPriority;
            bool bSuccess;

            static void* operator new[](size_t size)
            {
                return MemoryManager::Instance().Allocate(size, 0, false);
            }
        };
    }
}

template <class T>
struct BSStaticArray
{
    T* pData;
    unsigned int uiSize;
};

namespace BSCombinedTriShape
{
    struct TextureArrayDescription
    {
        BSStaticArray<unsigned int> TexIndicesA;
        BSTextureArray::StaticTexture::LoadDesc* pLoadDescs;
        unsigned int uiDescCount;
        unsigned int uiMipCount;
        bool bIsSrgb;
    };
}

struct lambda_b27fa9bdf2ab79b38a35d3cda3a059c4
{
    BSCombinedTriShape::TextureArrayDescription* Descs;
    BSGraphics::Texture** textures;
    unsigned int uiDescCount;
    void operator()(unsigned int aeTexType) const;
};

// src: PC_PDB_2019 0x142822d00
void lambda_b27fa9bdf2ab79b38a35d3cda3a059c4::operator()(unsigned int aeTexType) const
{
    BSCombinedTriShape::TextureArrayDescription& desc = Descs[aeTexType];
    unsigned int uiarrayWidth = 0;
    unsigned int uiarrayHeight = 0;
    BSGraphics_gRenderer.GetTextureDimensions(textures[aeTexType],
                                       uiarrayWidth, uiarrayHeight, desc.uiMipCount);
    desc.bIsSrgb = BSGraphics::Renderer::IsFormatSRGB(
        BSGraphics_gRenderer.GetTextureFormat(textures[aeTexType]));
    desc.pLoadDescs = new BSTextureArray::StaticTexture::LoadDesc[uiDescCount];
    for (unsigned int i = 0; i < uiDescCount; ++i) {
        BSTextureArray::StaticTexture::LoadDesc& loadDesc = desc.pLoadDescs[i];
        loadDesc.uiIndex = 0;
        loadDesc.uiPriority = 0;
        loadDesc.bSuccess = false;
    }
}
}   // namespace f4m_142822d00

// @f4 0x142822e60
// <lambda_2eb45f00d0c980f09e44b0a06e615034>::operator()   bsshaderutil.cpp:3657
namespace f4m_142822e70 {
// Twelve-byte key: a 64-bit id kept as two 32-bit halves, plus a tag.
struct SplitKey {
    unsigned int low;
    unsigned int high;
    unsigned int tag;

    unsigned __int64 Id() const { return ((unsigned __int64)high << 32) | low; }
    void SetId(unsigned __int64 id)
    {
        low = (unsigned int)id;
        high = (unsigned int)(id >> 32);
    }
    bool operator==(const SplitKey& other) const
    {
        bool sameId = Id() == other.Id();
        bool sameTag = tag == other.tag;
        return sameId & sameTag;
    }
};

struct KeyEntry {
    SplitKey key;
    unsigned int index;
    unsigned int uses;
    unsigned int pad14;
};

struct KeyGroup {
    unsigned int* slots;
    void* pad08;
    KeyEntry* entries;
    unsigned int count;
    char pad1c[0xc];
};

void BSTextureSet_GetTextureFileID(void* context, unsigned int id, SplitKey* key);

struct KeyCollector {
    void* context;
    KeyGroup* groups;
    unsigned int* ids;
    void* pad18;
    unsigned int slot;

    void lambda_2eb45f00_op_call(unsigned int group);
};

// Reads the key for one group and stores its entry index in the group's current slot, adding a new entry when absent.
void KeyCollector::lambda_2eb45f00_op_call(unsigned int group)
{
    KeyGroup* target = &groups[group];
    SplitKey key;
    key.SetId(0);
    key.tag = 0;
    BSTextureSet_GetTextureFileID(context, ids[group], &key);
    unsigned int index = 0;
    for (; index < target->count; ++index) {
        if (key == target->entries[index].key) {
            break;
        }
    }
    target->slots[slot] = index;
    if (index == target->count) {
        KeyEntry* entry = &target->entries[index];
        entry->key.tag = key.tag;
        entry->key.SetId(key.Id());
        entry->index = index;
        entry->uses = 0;
        ++target->count;
    }
}
}   // namespace f4m_142822e70

// @f4 0x142822fd0
// <lambda_eb0abfbb8339cf35bc66933baf6e6621>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142822fe0 {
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
bool lambda_eb0abfbb_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142822fe0

// @f4 0x142823050
// <lambda_0694dcf1951220b498c3b17753769508>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142823060 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0694dcf1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142823060

// @f4 0x1428230e0
// <lambda_96d4c346030f9448ed66d9aff1a8f7d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428230f0 {
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_96d4c346_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_1428230f0

// @f4 0x142823100
// <lambda_96d4c346030f9448ed66d9aff1a8f7d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142823110 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_96d4c346(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142823110

// @f4 0x142823150
// <lambda_99804d4820595d285abdffe342711a80>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142823160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_99804d48_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_142823160

// @f4 0x1428231a0
// <lambda_99804d4820595d285abdffe342711a80>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428231b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_99804d48(ManagedObject* const& object)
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
}   // namespace f4m_1428231b0

// @f4 0x142823200
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_bebcec85c1839cf4c3c02cc4f02054c2> >   bstobjectarena.h:401
namespace f4m_142823210 {
// src: PC_PDB_2019 0x142823210
// BSTObjectArena<Bucket, BSTObjectArenaScrapAlloc, 32>::ForEach: walks the arena's filled buckets and offers each of
// them to the functor until the functor asks to stop. BSShaderUtil::CombineObjects uses it to group the triangles of a
// node into buckets that share a key.

class BSTriShape;

namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1,
    kStop = 0
};
}

// Allocator base of the arena (the arena's own fields start at offset 8).
class BSTObjectArenaScrapAlloc
{
public:
    void* pAllocator;
};

struct BSTObjectArenaBucket
{
    BSTriShape* pShapes[512];    // 0x0000: the shapes that share this bucket's key
    unsigned int uCount;         // 0x1000: how many of them are used
    unsigned int uKey;           // 0x1004: the key the bucket collects
};

// The functor CombineObjects hands to ForEach: remember the shape under the bucket with the matching key.
struct BucketMatchFunctor
{
    const unsigned int* pKey;
    BSTriShape* const* ppShape;
    bool* pbFound;

    BSContainer::ForEachResult operator()(BSTObjectArenaBucket& aBucket) const
    {
        if (aBucket.uKey == *pKey)
        {
            aBucket.pShapes[aBucket.uCount++] = *ppShape;
            *pbFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class BSTObjectArena : public BSTObjectArenaScrapAlloc
{
public:
    struct Page
    {
        BSTObjectArenaBucket aBuckets[32];   // 0x00000: 32 buckets of 0x1008 bytes
        Page* pNext;                         // 0x20100
    };

    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30: first bucket handed out
    unsigned int Size;      // 0x38: how many buckets are in use

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& aFunctor) const;
};

template <class Functor>
BSContainer::ForEachResult BSTObjectArena::ForEach(Functor const& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Page* pPage = pHead;
    unsigned int uiLeft = Size;
    BSTObjectArenaBucket* pCurr = reinterpret_cast<BSTObjectArenaBucket*>(pCurrHeadPos);
    BSTObjectArenaBucket* pEnd = pPage->aBuckets + 32;

    while (uiLeft != 0)
    {
        --uiLeft;
        if (eResult != BSContainer::kContinue)
            break;

        eResult = aFunctor(*pCurr);

        ++pCurr;
        if (pCurr >= pEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                pCurr = pPage->aBuckets;
                pEnd = pCurr + 32;
            }
        }
    }
    return eResult;
}

template BSContainer::ForEachResult BSTObjectArena::ForEach<BucketMatchFunctor>(BucketMatchFunctor const& aFunctor) const;
}   // namespace f4m_142823210

// @f4 0x1428232a0
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_e5d2ff3f7d7b74b0882cbbeae17ab122> >   bstobjectarena.h:401
namespace f4m_1428232b0 {
class NiNode;
class BSTriShape;

class BSShaderUtil
{
public:
    // src: PC_PDB_2019 0x142820e60
    static void CombineSortedObjects(NiNode* a_root, BSTriShape** a_shapes, uint32_t a_count, bool a_flag);
};

struct UnkShapeBucket
{
    BSTriShape* shapes[0x200];
    uint32_t count;
    uint32_t unk1004;
};

struct UnkShapeBlock
{
    UnkShapeBucket buckets[0x20];
    UnkShapeBlock* next;
};

struct UnkShapeBucketList
{
    void* unk00;
    UnkShapeBlock* firstBlock;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    UnkShapeBucket* first;
    uint32_t size;
};

struct UnkCombineContext
{
    NiNode** root;
    bool* flag;
};

uint32_t BSTObjectArena_ForEach(UnkShapeBucketList* a_list, UnkCombineContext* a_context)
{
    UnkShapeBlock* block = a_list->firstBlock;
    uint32_t remaining = a_list->size;
    UnkShapeBucket* it = a_list->first;
    UnkShapeBucket* end = block->buckets + 0x20;
    while (remaining) {
        --remaining;
        if (it->count) {
            BSShaderUtil::CombineSortedObjects(*a_context->root, it->shapes, it->count, *a_context->flag);
        }
        ++it;
        if (it >= end) {
            block = block->next;
            if (block) {
                it = block->buckets;
                end = block->buckets + 0x20;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1428232b0

// @f4 0x142823350
// BSFadeNode::ForEachGeometry<<lambda_0e61fceb422e1482113a5d5913029baf> >   bsfadenode.h:318
namespace f4m_142823360 {
class VirtualTarget
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8(uint64_t value);
};

struct Intermediate
{
    uint8_t unknown000[0x138];
    VirtualTarget* unknown138;
};

struct Entry
{
    uint8_t unknown000[0x10];
    Intermediate* unknown010;
    uint8_t unknown018[0x8];
};

struct Container
{
    uint8_t unknown000[0x168];
    Entry* entries;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void BSFadeNode_ForEachGeometry(Container* object, const uint64_t& value)
{
    uint32_t count = object->count;
    Entry* last = 0;
    Entry* first = last;
    if (count != 0)
    {
        first = object->entries;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
    {
        VirtualTarget* target = entry->unknown010->unknown138;
        if (target != 0)
            target->unknown1a8(value);
    }
}
}   // namespace f4m_142823360

// @f4 0x1428233d0
// BSResource::EntryBucketQueue<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,512>::Process<<lambda_096f9708f2372f95   bsresourceentryqueue.h:275
namespace f4m_1428233e0 {
// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    char payload[0x18];
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall BSResource_EntryDBBase_ReleaseEntry(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall BSResource_EntryBucketQueue_Process(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        BSResource_EntryDBBase_ReleaseEntry(*database, entry, step);
    }
}
}   // namespace f4m_1428233e0

// @f4 0x1428234d0
// BSResource::EntryBucketQueue<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,64>::Process<<lambda_8c53fafb9c   bsresourceentryqueue.h:275
namespace f4m_1428234e0 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void BSResource_EntryDBBase_ReleaseEntry_2(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void BSResource_EntryBucketQueue_Process_2(BucketPool* pool, PoolOwner* owner) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry_2(owner->target, node, index);
    }
}
}   // namespace f4m_1428234e0

// @f4 0x1428235c0
// BSVisit::TraverseScenegraphAVObjects<DoEnableWeaponBlood>   bsnodevisitation.h:394
namespace f4m_1428235d0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoEnableWeaponBlood_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoEnableWeaponBlood_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1428235d0

// @f4 0x142823690
// BSVisit::TraverseScenegraphAVObjects<DoSetAlphaTestRef>   bsnodevisitation.h:394
namespace f4m_1428236a0 {
struct Leaf_1428236a0;
struct Node_1428236a0;

class Object_1428236a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1428236a0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1428236a0* unk40();
};

struct Flags_1428236a0 {
    uint8_t unk00[0x28];          
    uint16_t flags;               
    uint8_t value;                
};

struct Leaf_1428236a0 {
    uint8_t unk00[0x130];         
    Flags_1428236a0* flags;       
};

struct Node_1428236a0 {
    uint8_t unk00[0x128];         
    Object_1428236a0** children;  
    uint16_t capacity;            
    uint16_t count;               
};

struct Object2_1428236a0 {
    bool (*callback)(Leaf_1428236a0* leaf); 
    uint8_t byte08;               
    uint8_t unk09;                
    uint8_t unk0a;                
    uint8_t unk0b;                
    uint8_t flag0c;               
};

int BSVisit_TraverseScenegraphAVObjects_3(Object_1428236a0* object, Object2_1428236a0* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1428236a0* leaf = object->unk40()) {
            if (Flags_1428236a0* flags = leaf->flags) {
                if (visitor->callback(leaf)) {
                    if (visitor->flag0c == 0 || (flags->flags & 1)) {
                        flags->flags |= 0x200;
                        flags->value = visitor->byte08;
                    }
                }
            }
        }
        if (Node_1428236a0* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1428236a0* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1428236a0

// @f4 0x142823760
// BSVisit::TraverseScenegraphAVObjects<FindBloodDecalGeometryVisitor>   bsnodevisitation.h:394
namespace f4m_142823770 {
struct NiRTTI;
class NiNode;
class BSGeometry;
class NiCollisionObject;
class NiTimeController;
class NiExtraData;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiAlphaProperty;
class NiSkinInstance;
class BSGraphicsGeometryData;

struct NiTransform { // src: modding community
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

struct NiBound { // src: modding community
    NiPoint3 center;
    float radius;
};

class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* AsNodeConst() const;
    virtual NiNode* AsNode();
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

class NiObjectNET : public NiObject { // src: RTTI
public:
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    uint32_t lastUpdate;
    uint32_t updateFlags;
};

template <class T>
class NiPointer { // src: RTTI
public:
    T* pointer;
};

template <class T>
class NiTObjectArray { // src: RTTI
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t activeCount;
    uint16_t growBy;
};

class NiNode : public NiAVObject { // src: RTTI
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

class BSShaderProperty : public NiObjectNET { // src: RTTI
public:
    float alpha;
    uint32_t lastRenderPassState;
    uint64_t flags;
};

class BSGeometry : public NiAVObject { // src: RTTI
public:
    BSGraphicsGeometryData* geometryData;
    NiAlphaProperty* alphaProperty;
    NiSkinInstance* skinInstance;
    BSShaderProperty* shaderProperty;
};

enum VisitResult { // src: reasoned from the traversal control flow
    kContinue,
    kStop,
    kSkipChildren,
};

// src: reasoned from the shader test and scene traversal
VisitResult FindGeometryByShaderFlags(NiAVObject* object, NiAVObject*& found)
{
    const uint64_t decalFlag = 1ULL << 26;
    const uint64_t secondaryShaderFlag = 1ULL << 49;
    VisitResult result = kContinue;
    if (object) {
        BSGeometry* geometry = object->AsGeometry();
        if (geometry && geometry->shaderProperty) {
            const uint64_t flags = geometry->shaderProperty->flags;
            if ((flags & decalFlag) > 0 || (flags & secondaryShaderFlag) > 0) {
                found = object;
            }
        }


        result = found ? kStop : kContinue;
        if (result == kSkipChildren) {
            result = kContinue;
        } else {
            NiNode* node = object->AsNode();
            if (node) {
                const uint32_t numChildren = node->children.size;
                for (uint32_t childIndex = 0; childIndex < numChildren; ++childIndex) {
                    if (result == kStop) {
                        break;
                    }
                    NiAVObject* child = node->children.data[childIndex].pointer;
                    result = FindGeometryByShaderFlags(child, found);
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_142823770

// @f4 0x142823840
// BSVisit::TraverseScenegraphGeometries<enum BSVisit::BSVisitControl __cdecl(NiAVObject *)>   bsnodevisitation.h:165
namespace f4m_142823850 {
struct SceneNode;
struct SceneGeometry;

// A scene-graph object with the type-cast virtuals at slots 4 (node) and 8 (geometry).
struct SceneObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual SceneNode* AsNode();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual SceneGeometry* AsGeometry();
};

struct SceneObjectArray
{
	SceneObject** m_data;
	unsigned short m_capacity;
	unsigned short m_size;
};

struct SceneNode
{
	void* m_vtable;
	unsigned long long m_unk008;
	unsigned long long m_unk010;
	unsigned long long m_unk018;
	unsigned long long m_unk020;
	unsigned long long m_unk028;
	unsigned long long m_unk030;
	unsigned long long m_unk038;
	unsigned long long m_unk040;
	unsigned long long m_unk048;
	unsigned long long m_unk050;
	unsigned long long m_unk058;
	unsigned long long m_unk060;
	unsigned long long m_unk068;
	unsigned long long m_unk070;
	unsigned long long m_unk078;
	unsigned long long m_unk080;
	unsigned long long m_unk088;
	unsigned long long m_unk090;
	unsigned long long m_unk098;
	unsigned long long m_unk0A0;
	unsigned long long m_unk0A8;
	unsigned long long m_unk0B0;
	unsigned long long m_unk0B8;
	unsigned long long m_unk0C0;
	unsigned long long m_unk0C8;
	unsigned long long m_unk0D0;
	unsigned long long m_unk0D8;
	unsigned long long m_unk0E0;
	unsigned long long m_unk0E8;
	unsigned long long m_unk0F0;
	unsigned long long m_unk0F8;
	unsigned long long m_unk100;
	unsigned long long m_unk108;
	unsigned long long m_unk110;
	unsigned long long m_unk118;
	unsigned long long m_unk120;
	SceneObjectArray m_children;
};

typedef int (*GeometryVisitor)(SceneGeometry* a_geometry);

// Visits every geometry under an object until the visitor returns 1.
int BSVisit_TraverseScenegraphGeometries_8(SceneObject* a_object, GeometryVisitor a_visitor)
{
	int result = 0;
	if (a_object)
	{
		SceneGeometry* geometry = a_object->AsGeometry();
		if (geometry)
		{
			result = a_visitor(geometry);
		}
		else
		{
			SceneNode* node = a_object->AsNode();
			if (node)
			{
				unsigned int count = node->m_children.m_size;
				for (unsigned int i = 0; i < count && result != 1; ++i)
				{
					SceneObject* child = node->m_children.m_data[i];
					result = BSVisit_TraverseScenegraphGeometries_8(child, a_visitor);
				}
			}
		}
	}
	return result;
}
}   // namespace f4m_142823850

// @f4 0x1428238f0
// BSVisit::TraverseScenegraphGeometries<<lambda_053cdb09b547cab9fd5e6f9dc8e35001> >   bsnodevisitation.h:130
namespace f4m_142823900 {
struct Node_142823900;
struct Leaf_142823900;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823900 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823900* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823900* AsLeaf();
};

struct Node_142823900 {
    uint8_t unk00[0x128];
    Object_142823900** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_053cdb09_op_call(void* visitor, Leaf_142823900* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_142823900* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823900* leaf = object->AsLeaf()) {
            result = lambda_053cdb09_op_call(visitor, leaf);
        } else if (Node_142823900* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823900* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823900

// @f4 0x1428239b0
// BSVisit::TraverseScenegraphGeometries<<lambda_d171ebc84658118f7fbfbe3e292dff5a> >   bsnodevisitation.h:165
namespace f4m_1428239c0 {
class NiNode;
class BSGeometry;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct NiMatrix3 {
    float m_pEntry[3][4];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void IsNodeConst();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiShadeProperty {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Apply(void* apData);
};

class BSGeometry : public NiAVObject {
public:
    NiBound m_kModelBound;
    NiPointer<NiShadeProperty> m_spEffectState;
    NiPointer<NiShadeProperty> m_spShaderProperty;
};

namespace BSVisit {

enum BSVisitControl {
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

struct GeometryVisitor {
    void* pData;
    BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        NiShadeProperty* pProperty = apGeometry->m_spShaderProperty;
        if (pProperty)
            pProperty->Apply(pData);
        return BSVISIT_CONTINUE;
    }
};

// src: PC_PDB_2019 0x1428239c0
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const GeometryVisitor& visitor)
{
    BSVisitControl eResult = BSVISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry) {
            eResult = visitor(pGeometry);
        } else {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode) {
                unsigned int uiCount = pNode->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.m_pBase[i], visitor);
            }
        }
    }
    return eResult;
}

}
}   // namespace f4m_1428239c0

// @f4 0x142823a70
// BSVisit::TraverseScenegraphGeometries<DoGetEditorAlphaTestRef>   bsnodevisitation.h:130
namespace f4m_142823a80 {
namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class NiNode;
class BSGeometry;

class BSShaderProperty
{
public:
    unsigned char pad00[0x28];
    unsigned short usFlags;
    unsigned char ucAlphaTestRef;
    bool GetFlag15() const { return ((usFlags >> 15) & 1) != 0; }
};

class NiAVObject
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad08[0x120];
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pBase[i]; }
};

class BSGeometry : public NiAVObject
{
public:
    unsigned char pad08[0x128];
    BSShaderProperty* m_pShaderProperty;
};

class DoGetEditorAlphaTestRef
{
public:
    short sAlphaTestRef;
    BSVisit::BSVisitControl operator()(BSGeometry* apGeom)
    {
        BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
        BSShaderProperty* p = apGeom->m_pShaderProperty;
        if (p && p->GetFlag15()) {
            sAlphaTestRef = p->ucAlphaTestRef;
            eResult = BSVisit::BSVISIT_STOP;
        }
        return eResult;
    }
};

namespace BSVisit
{
    template <class T>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apAVObject) {
            BSGeometry* pGeom = apAVObject->IsGeometry();
            if (pGeom) {
                eResult = visitor(pGeom);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    unsigned int uiCount = pNode->GetArrayCount();
                    for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                        eResult = TraverseScenegraphGeometries(pNode->GetAt(i), visitor);
                }
            }
        }
        return eResult;
    }

    // src: PC_PDB_2019 0x142823a80
    template BSVisitControl TraverseScenegraphGeometries<DoGetEditorAlphaTestRef>(NiAVObject*, DoGetEditorAlphaTestRef&);
}
}   // namespace f4m_142823a80

// @f4 0x142823b40
// BSVisit::TraverseScenegraphGeometries<DoSetProjectedUVColor>   bsnodevisitation.h:130
namespace f4m_142823b50 {
struct Node_142823b50;
struct Leaf_142823b50;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823b50 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823b50* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823b50* AsLeaf();
};

struct Node_142823b50 {
    uint8_t unk00[0x128];
    Object_142823b50** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoSetProjectedUVColor_op_call(void* visitor, Leaf_142823b50* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_7(Object_142823b50* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823b50* leaf = object->AsLeaf()) {
            result = DoSetProjectedUVColor_op_call(visitor, leaf);
        } else if (Node_142823b50* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823b50* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_7(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823b50

// @f4 0x142823c00
// BSVisit::TraverseScenegraphGeometries<DoSetProjectedUVData>   bsnodevisitation.h:130
namespace f4m_142823c10 {
struct Node_142823c10;
struct Leaf_142823c10;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823c10 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823c10* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823c10* AsLeaf();
};

struct Node_142823c10 {
    uint8_t unk00[0x128];
    Object_142823c10** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoSetProjectedUVData_op_call(void* visitor, Leaf_142823c10* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_5(Object_142823c10* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823c10* leaf = object->AsLeaf()) {
            result = DoSetProjectedUVData_op_call(visitor, leaf);
        } else if (Node_142823c10* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823c10* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823c10

// @f4 0x142823cc0
// BSVisit::TraverseScenegraphGeometries<DoSetProjectedUVParams>   bsnodevisitation.h:130
namespace f4m_142823cd0 {
struct Node_142823cd0;
struct Leaf_142823cd0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823cd0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823cd0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823cd0* AsLeaf();
};

struct Node_142823cd0 {
    uint8_t unk00[0x128];
    Object_142823cd0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoSetProjectedUVParams_op_call(void* visitor, Leaf_142823cd0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_6(Object_142823cd0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823cd0* leaf = object->AsLeaf()) {
            result = DoSetProjectedUVParams_op_call(visitor, leaf);
        } else if (Node_142823cd0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823cd0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_6(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823cd0

// @f4 0x142823d80
// BSVisit::TraverseScenegraphGeometries<`anonymous namespace'::RetrieveShadowFlagFunctor>   bsnodevisitation.h:130
namespace f4m_142823d90 {
struct Node_142823d90;
struct Geometry_142823d90;

class Object_142823d90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_142823d90* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry_142823d90* unk40();
};

struct FlagsHolder_142823d90 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t flags; 
};

struct Geometry_142823d90 {
    uint8_t unk00[0x138]; 
    FlagsHolder_142823d90* holder; 
};

struct Node_142823d90 {
    uint8_t unk00[0x128]; 
    Object_142823d90** children; 
    uint16_t capacity; 
    uint16_t count; 
};

struct Visitor_142823d90 {
    uint8_t flag0; 
    uint8_t flag1; 
};

// src: PC_PDB_2019 0x142823d90
int BSVisit_TraverseScenegraphGeometries_2(Object_142823d90* object, Visitor_142823d90* visitor)
{
    int result = 0;

    if (object) {
        if (Geometry_142823d90* geometry = object->unk40()) {
            uint64_t flags = geometry->holder->flags;
            if (!((flags & 0x4000000) > 0 || (flags & 0x8000000) > 0)) {
                visitor->flag1 |= (flags & 0x200) > 0;
            }
            if (visitor->flag0 != 0 && visitor->flag1 != 0)
                return 1;
        } else if (Node_142823d90* node = object->unk20()) {
            uint32_t count = node->count;
            uint32_t index = 0;
            for (; index < count; ++index) {
                if (result == 1)
                    break;
                Object_142823d90* child = node->children[index];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace f4m_142823d90

// @f4 0x142823e50
// BSScrapArray<BSGraphics::TriShape *>::BSScrapArray<BSGraphics::TriShape *>   bsscraparray.inl:48
namespace f4m_142823e60 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142823e60

// @f4 0x142823e80
// BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>::BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142823e90 {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_ctor(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_142823e90

// @f4 0x142823f10
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_142823f20 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_142823f20

// @f4 0x142824080
// BSScrapArray<BSGraphics::TriShape *>::~BSScrapArray<BSGraphics::TriShape *>
namespace f4m_142824090 {
struct BSGraphics_TriShape;  // BSGraphics::TriShape
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSGraphics::TriShape*, BSScrapArrayAllocator>
struct BSGraphics_TriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSGraphics_TriShapePtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_142824090

// @f4 0x1428240b0
// BSStaticArray<unsigned int>::~BSStaticArray<unsigned int>   bsstaticarray.h:136
namespace f4m_1428240c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1428240c0

// @f4 0x142824110
// BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>::~BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142824120 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_142824120

// @f4 0x142824140
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_142824150 {
// One 0x1008-byte queue element.
struct QueueItem {
    uint8_t data[0x1008];
};

// A block of 32 elements; the link to the next block is stored right after the last element.
struct QueueBlock {
    QueueItem items[32];

    QueueItem* End() { return items + 32; }
    QueueBlock*& Next() { return *(QueueBlock**)End(); }
};

// A FIFO queue stored in a chain of blocks, with a list of spare blocks.
struct BlockQueue {
    void* unk00;
    QueueBlock* first;
    QueueBlock** tail;
    QueueBlock* last;
    QueueBlock* spare;
    QueueItem* back;
    QueueItem* front;
    uint32_t count;

    // Unlinks and frees the first block; the next block's start becomes the front.
    void PopBlock()
    {
        QueueBlock* next = first->Next();
        if (first == last) {
            back = 0;
            front = 0;
            tail = &first;
            last = 0;
        } else {
            front = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(first);
        first = next;
    }

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
    void BSTObjectArenaScrapAllocBase_dtor();
    void BSTObjectArena_dtor_2();
};

// Empties the queue: drops every element, frees the used blocks and the spare ones, then finishes with BSTObjectArenaScrapAllocBase_dtor.
void BlockQueue::BSTObjectArena_dtor_2()
{
    while (count != 0) {
        QueueBlock* block = first;
        ++front;
        QueueItem* end = block->End();
        if (front >= end) {
            QueueBlock* next = *(QueueBlock**)end;
            if (block == last) {
                back = 0;
                front = 0;
                tail = &first;
                last = 0;
            } else {
                front = next->items;
            }
            BSTObjectArenaScrapAlloc_Deallocate(block);
            first = next;
        }
        --count;
    }
    while (first)
        PopBlock();
    last = 0;
    back = 0;
    front = 0;
    tail = &first;
    while (spare) {
        QueueBlock* next = spare->Next();
        BSTObjectArenaScrapAlloc_Deallocate(spare);
        spare = next;
    }
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace f4m_142824150

// @f4 0x142824250
// BSCombinedTriShape::TextureArrayDescription::~TextureArrayDescription
namespace f4m_142824260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSCombinedTriShape_TextureArrayDescription_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_142824260

// @f4 0x1428242b0
// BSCombinedTriShape::TextureArrayInfo::~TextureArrayInfo
namespace f4m_1428242c0 {
struct TextureArrayDescription {
    void* data;
    unsigned char reserved[32];
};

struct TextureArrayInfo {
    TextureArrayDescription Descs[5];
};

extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool discard);
extern "C" void MemoryManager_UpdateInitState(char* manager, unsigned int* fence);

extern unsigned char DAT_1438cc980[1];
extern unsigned int DAT_1438cce00;

void BSCombinedTriShape_TextureArrayInfo_dtor(TextureArrayInfo* info)
{
    TextureArrayDescription* desc = info->Descs + 5;
    for (int i = 4; i >= 0; --i) {
        --desc;
        void* block = desc->data;
        if (block) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, block, false);
            desc->data = 0;
        }
    }
}
}   // namespace f4m_1428242c0

// @f4 0x142824380
// DoEnableWeaponBlood::operator()   bsshaderutil.cpp:2313
namespace f4m_142824390 {
// src: PC_PDB_2019 0x142824390
// BSVisit::BSVisitControl DoEnableWeaponBlood::operator()(NiAVObject* apAVObject)

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class NiRTTI;
class BSGeometry;

class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual BSGeometry* IsGeometry();
};

class BSShaderProperty
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const NiRTTI* GetRTTI() const;

    void SetFlag(unsigned int auiFlag, bool abValue);
    bool GetFlag(unsigned int auiFlag) const { return (ulFlags & (1ull << auiFlag)) > 0; }

    char pad08[0x2c - 8];
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
};

struct BSGeometryRendererData
{
    char pad00[0x28];
    unsigned short usFlags;
};

class BSGeometry
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void SetSkinnedDecalsEnabled(bool abEnabled);

    char pad08[0x130 - 8];
    BSGeometryRendererData* pRendererData;
    BSShaderProperty* pShaderProperty;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;

struct DoEnableWeaponBlood
{
    unsigned int uiFlag;
    bool bEnabled;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
};

BSVisit::BSVisitControl DoEnableWeaponBlood::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    if (pGeometry)
    {
        BSShaderProperty* pProperty = pGeometry->pShaderProperty;
        if (pProperty && pProperty->GetFlag(uiFlag) && !pProperty->GetFlag(35))
        {
            pGeometry->SetSkinnedDecalsEnabled(!bEnabled);
            pProperty->SetFlag(0x31, true);
            BSGeometryRendererData* pRendererData = pGeometry->pRendererData;
            if (pRendererData && pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                pRendererData->usFlags &= 0xfe01;
            pGeometry->pShaderProperty->iLastRenderPassState = 0x7fffffff;
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace f4m_142824390

// @f4 0x142824480
// DoSetAlphaTestRef::operator()   bsshaderutil.cpp:2431
namespace f4m_142824490 {
namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0
};
}

struct NiAVObject;

struct NiAVObjectVtbl {
    uint8_t pad00[0x40];
    NiAVObject* (*GetParent)(NiAVObject* object);
};

struct NiAVObject {
    NiAVObjectVtbl* vtable;
    uint8_t pad08[0x128];
    NiAVObject* geometryData;
};

class DoSetAlphaTestRef {
public:
    bool (*fpGeometryTest)(NiAVObject* object);
    uint8_t uiRef;
    uint8_t pad09[3];
    bool BlendedGeomOnly;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
};

// src: PC_PDB_2019 0x142824490
BSVisit::BSVisitControl DoSetAlphaTestRef::operator()(NiAVObject* apAVObject)
{
    NiAVObject* parent = apAVObject->vtable->GetParent(apAVObject);
    if (parent) {
        NiAVObject* geometry = *(NiAVObject**)((uint8_t*)parent + 0x130);
        if (geometry && fpGeometryTest(parent) && (!BlendedGeomOnly || (*(uint16_t*)((uint8_t*)geometry + 0x28) & 1))) {
            *(uint16_t*)((uint8_t*)geometry + 0x28) |= 0x200;
            *(uint8_t*)((uint8_t*)geometry + 0x2a) = uiRef;
        }
    }
    return BSVisit::BSVisitControl_Continue;
}
}   // namespace f4m_142824490

// @f4 0x1428244e0
// DoSetProjectedUVColor::operator()   bsshaderutil.cpp:2778
namespace f4m_1428244f0 {
class DispatchInterface1428244f0_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1428244f0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];
extern unsigned char BSGrassShaderProperty_ms_RTTI[];

uint32_t DoSetProjectedUVColor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1428244f0_1f*>(value1)->Invoke();
    if (callResult1 == reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(value1 + 0x80) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
        *reinterpret_cast<uint32_t*>(value1 + 0x84) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value4 + 0x8);
        *reinterpret_cast<uint32_t*>(value1 + 0x88) = value9;
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(value4 + 0xc);
        *reinterpret_cast<uint32_t*>(value1 + 0x8c) = value11;
        return 0;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1428244f0_34*>(value1)->Invoke();
    if (callResult2 != reinterpret_cast<uintptr_t>(BSGrassShaderProperty_ms_RTTI)) {
        return 0;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6);
    *reinterpret_cast<uint32_t*>(value1 + 0x80) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value6 + 0x4);
    *reinterpret_cast<uint32_t*>(value1 + 0x84) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(value6 + 0x8);
    *reinterpret_cast<uint32_t*>(value1 + 0x88) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(value6 + 0xc);
    *reinterpret_cast<uint32_t*>(value1 + 0x8c) = value13;
    return 0;
}
}   // namespace f4m_1428244f0

// @f4 0x142824560
// DoSetProjectedUVData::operator()   bsshaderutil.cpp:2823
namespace f4m_142824570 {
extern unsigned char BSLightingShaderProperty_ms_RTTI[];  // BSLightingShaderProperty::ms_RTTI  // src: PDB 1.10.155
extern unsigned char BSGrassShaderProperty_ms_RTTI[];  // BSGrassShaderProperty::ms_RTTI  // src: PDB 1.10.155

void BSShaderProperty_SetFlag(void* apProperty, int aFlag, bool aEnable);  // BSShaderProperty::SetFlag  // src: PDB 1.10.155

struct NiColorA
{
    float r;  // 0
    float g;  // 4
    float b;  // 8
    float a;  // c
};

struct BSShaderPropertyLike
{
    virtual void v0() {}
    virtual void v1() {}
    virtual const unsigned char* GetRTTI() const { return nullptr; }  // vtable slot 2, +0x10
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void Update(void* apAVObject) {}  // vtable slot 42, +0x150

    char pad[0x68];
    float projectedUVParams[4];  // 0x70
    float projectedUVColor[4];   // 0x80
};

struct NiUpdateDataLike
{
    char pad[0x138];
    BSShaderPropertyLike* shaderProperty;  // 0x138
};

struct DoSetProjectedUVData
{
    const NiColorA* rParams;  // 0  // src: PDB 1.10.155
    const NiColorA* rColor;   // 8  // src: PDB 1.10.155
};

int DoSetProjectedUVData_op_call(DoSetProjectedUVData* apThis, NiUpdateDataLike* apAVObject)  // DoSetProjectedUVData::operator()  // src: PDB 1.10.155
{
    BSShaderPropertyLike* property = apAVObject->shaderProperty;
    if (property != nullptr && (property->GetRTTI() == BSLightingShaderProperty_ms_RTTI || property->GetRTTI() == BSGrassShaderProperty_ms_RTTI))
    {
        BSShaderProperty_SetFlag(property, 23, true);
        const NiColorA* params = apThis->rParams;
        property->projectedUVParams[0] = params->r;
        property->projectedUVParams[1] = params->g;
        property->projectedUVParams[2] = params->b;
        property->projectedUVParams[3] = params->a;
        const NiColorA* color = apThis->rColor;
        property->projectedUVColor[0] = color->r;
        property->projectedUVColor[1] = color->g;
        property->projectedUVColor[2] = color->b;
        property->projectedUVColor[3] = color->a;
        property->Update(apAVObject);
    }
    return 0;
}
}   // namespace f4m_142824570

// @f4 0x142824630
// DoSetProjectedUVParams::operator()   bsshaderutil.cpp:2735
namespace f4m_142824640 {
// src: modding community (NiColorA)
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// src: modding community (NiRTTI)
struct NiRTTI
{
    const char*   name;
    const NiRTTI* parent;
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI; // the RTTI of the first matching property class
extern const NiRTTI BSGrassShaderProperty_ms_RTTI; // the RTTI of the second matching property class

// src: reasoned (a shader property; GetRTTI is slot 2)
class Property_14282464
{
public:
    virtual void          Unk00();
    virtual void          Unk01();
    virtual const NiRTTI* GetRTTI() const; // slot 2

    uint8_t  unk08[0x68];
    NiColorA color; // 0x70
};

// src: reasoned
struct Geometry_142824640
{
    uint8_t            unk000[0x138];
    Property_14282464* property; // 0x138
};

// src: reasoned
struct ColorVisitor_142824640
{
    int32_t DoSetProjectedUVParams_op_call(Geometry_142824640* geometry);

    const NiColorA* color; // 0x00
};

// Sets the colour on the geometry's property when it is one of the two matching classes. Always continues.
int32_t ColorVisitor_142824640::DoSetProjectedUVParams_op_call(Geometry_142824640* geometry)
{
    Property_14282464* property = geometry->property;
    if (property && (property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI || property->GetRTTI() == &BSGrassShaderProperty_ms_RTTI))
    {
        property->color = *color;
    }
    return 0;
}
}   // namespace f4m_142824640

// @f4 0x1428246a0
// FindBloodDecalGeometryVisitor::operator()   bsshaderutil.cpp:2366
namespace f4m_1428246b0 {
class DispatchInterface1428246b0_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

bool FindBloodDecalGeometryVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult221 = reinterpret_cast<DispatchInterface1428246b0_16*>(arg2)->Invoke();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(callResult221 + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301 + 0x30);
            if ((value421 & 0x4000000) > 0) {
                *reinterpret_cast<uint64_t*>(arg1) = arg2;
            } else {
                if (!((0x2000000000000ULL & value421) <= 0)) {
                    *reinterpret_cast<uint64_t*>(arg1) = arg2;
                }
            }
        }
    }
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
    return value751 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1428246b0

// @f4 0x142824740
// `BSShaderUtil::SetTexturesCanDegrade'::`2'::functor::`scalar deleting destructor'
namespace f4m_142824750 {
// The event sink's virtual table.
extern const void* const DAT_142d3ec88[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* f_2_functor_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d3ec88;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142824750

// @f4 0x142824790
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::Allocate   bstobjectarena.h:160
namespace f4m_1428247a0 {
struct Block_1428247a0 {
    char data[0x1000];
    void* next;  // 1000
};
Block_1428247a0* BSTObjectArena_Reserve();

// Clears the block's data and link.
inline Block_1428247a0* InitBlock_1428247a0(Block_1428247a0* block)
{
    block->next = 0;
    memset(block->data, 0, sizeof(block->data));
    return block;
}

// A new cleared 4 KB block from BSTObjectArena_Reserve.
Block_1428247a0* BSTObjectArena_Allocate()
{
    Block_1428247a0* block = BSTObjectArena_Reserve();
    return block ? InitBlock_1428247a0(block) : 0;
}
}   // namespace f4m_1428247a0

// @f4 0x1428247d0
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1428247e0 {
// src: reasoned name. A block of a chunked queue: 0x20100 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x20100];    // 000
    QueueBlock200* next;  // 20100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x20100-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_140806280 : public ChunkedQueue200 {
public:
    QueuePosition BSTObjectArena_Begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueue200Reader_140806280::BSTObjectArena_Begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1428247e0

// @f4 0x142824840
// BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142824850 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142824850

// @f4 0x142824870
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_142824880 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* alloc, void* page);

struct Item_142824880 {
    uint32_t data[1026];
};

struct Page_142824880 {
    Item_142824880 items[32];
    Page_142824880* next;
};

struct ChunkQueue_142824880 {
    void* alloc;
    Page_142824880* head;
    Page_142824880** tailNext;
    Page_142824880* tail;
    Page_142824880* freeList;
    Item_142824880* headPtr;
    Item_142824880* curItem;
    uint32_t count;

    void PopFrontPage(Page_142824880* cur, Page_142824880* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears all active arena entries and either returns pages to free list or frees them.
// src: PC_PDB_2019 0x142824880
void ChunkQueue_142824880::Clear(bool freePages) {
    while (count != 0) {
        Page_142824880* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_142824880* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_142824880

// @f4 0x1428249c0
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1428249d0 {
// src: PC_PDB_2019 0x1428249d0 (declaration types; members are read and written at byte offsets)

void BSTObjectArenaScrapAlloc_Deallocate(uint8_t*, uint8_t*);

void BSTObjectArena_ClearFront(uint8_t* self, bool a1)
{
    uint64_t t0;
    uint64_t t1;
    *(uint64_t*)(self + 0x30) = (*(uint64_t*)(self + 0x30) + (uint64_t)0x1008);
    t0 = *(uint64_t*)((self + 0x8));
    if ((*(uint64_t*)(self + 0x30) >= (t0 + (uint64_t)0x20100))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x20100));
        if ((t0 == *(uint64_t*)(self + 0x18))) {
            *(uint64_t*)(self + 0x10) = (uint64_t)(self + 0x8);
            *(uint64_t*)(self + 0x28) = (uint64_t)0;
            *(uint64_t*)(self + 0x30) = (uint64_t)0;
            *(uint64_t*)(self + 0x18) = (uint64_t)0;
        } else {
            *(uint64_t*)(self + 0x30) = t1;
        }
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            BSTObjectArenaScrapAlloc_Deallocate(self, (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x20100)) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)(self + 0x20) = *(uint64_t*)((self + 0x8));
        }
        *(uint64_t*)((self + 0x8)) = t1;
    }
    *(uint32_t*)(self + 0x38) = (*(uint32_t*)(self + 0x38) - 1);
}
}   // namespace f4m_1428249d0

// @f4 0x142824a60
// BSGraphics::Renderer::DepthStencilStateSetExMode   bsgraphicsrenderer.inl:414
namespace f4m_142824a70 {
namespace BSGraphics {

enum class DepthStencilExtraMode : uint32_t;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void DepthStencilStateSetExMode(DepthStencilExtraMode mode);
};

struct DepthStencilExtraState {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xb0 - 0x04];  // +0x04
    uint32_t extraMode;   // +0xb0
};

// The depth-stencil state block sits 0x1b70 bytes past the current-state
// base: a per-thread base when present, otherwise the module-wide base.
extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

void Renderer::DepthStencilStateSetExMode(DepthStencilExtraMode mode)
{
    DepthStencilExtraState* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<DepthStencilExtraState*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<DepthStencilExtraState*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->extraMode != value) {
        state->flags |= 4u;
        state->extraMode = value;
    }
}

} // namespace BSGraphics
}   // namespace f4m_142824a70

// @f4 0x142824ab0
// BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142824ac0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_142824ac0

// @f4 0x142824ac0
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_142824ad0 {
struct ResultPair_142824ad0
{
    uint64_t value;   
    uint64_t unk08;   
};

struct SourceObject_142824ad0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

ResultPair_142824ad0* BSTObjectArena_End(SourceObject_142824ad0* source, ResultPair_142824ad0* result)
{
    uint64_t base = source->unk18;
    uint64_t value = source->unk28;

    if (base != 0)
    {
        uint64_t candidate = base + 0x20100;
        if (value >= candidate)
        {
            uint64_t deref = *(uint64_t*)candidate;
            if (deref != 0)
                value = deref;
        }
    }

    result->value = value;
    result->unk08 = 0;
    return result;
}
}   // namespace f4m_142824ad0

// @f4 0x142824b00
// BSShaderManager::GetDebugMode   bsshadermanager.h:654
namespace f4m_142824b10 {
extern unsigned int DAT_146721c1c;
unsigned int BSShaderManager_GetDebugMode()
{
    return DAT_146721c1c;
}
}   // namespace f4m_142824b10

// @f4 0x142824b10
// BSLightingShaderProperty::GetEmitColor   bslightingshaderproperty.h:561
namespace f4m_142824b20 {
struct Vec3_142824b20
{
    float x, y, z;
};

struct Object_142824b20
{
    char pad00[0xb8];
    Vec3_142824b20* direction;      // 0xb8
    char padc0[8];
    float scale;                    // 0xc8

    Vec3_142824b20* BSLightingShaderProperty_GetEmitColor(Vec3_142824b20* out);
};

// Writes the scaled direction vector.
Vec3_142824b20* Object_142824b20::BSLightingShaderProperty_GetEmitColor(Vec3_142824b20* out)
{
    float s = scale;
    *out = *direction;
    out->x *= s;
    out->y *= s;
    out->z *= s;
    return out;
}
}   // namespace f4m_142824b20

// @f4 0x142824b60
// NiAlphaProperty::GetEnableEditorAlphaRef   nialphaproperty.inl:122
namespace f4m_142824b70 {
// Stand-in for the object this getter reads; only the flag word at 0x28 is known.
struct Unk142824B70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

static_assert(offsetof(Unk142824B70, unk28) == 0x28, "flag word offset");

// Returns bit 15 of the flag word.
unsigned int NiAlphaProperty_GetEnableEditorAlphaRef(const Unk142824B70* obj) {
    return obj->unk28 >> 15;
}
}   // namespace f4m_142824b70

// @f4 0x142824b70
// BSBatchRenderer::GetGroupCount   bsbatchrenderer.h:479
namespace f4m_142824b80 {
struct Entry_142824b80 {
    char pad00[0x1c];
    uint32_t value;  // 1C
};
struct Object_142824b80 {
    char pad00[0x358];
    Entry_142824b80* entries[1];  // 358
};

// The value at +0x1c of entry index of the pointer array at +0x358.
uint32_t BSBatchRenderer_GetGroupCount(Object_142824b80* object, int32_t index)
{
    return object->entries[index]->value;
}
}   // namespace f4m_142824b80

// @f4 0x142824b80
// BSCombinedTriShape::GetNiTexture   bscombinedtrishape.h:104
namespace f4m_142824b90 {
struct Object_142824b90 {
    char pad00[0x198];
    void* entries[1];  // 198
};

// Returns entry index of the pointer array at +0x198.
void* BSCombinedTriShape_GetNiTexture(Object_142824b90* object, uint32_t index)
{
    return object->entries[index];
}
}   // namespace f4m_142824b90

// @f4 0x142824b90
// BSShaderAccumulator::GetRenderMode   bsshaderaccumulator.h:214
namespace f4m_142824ba0 {
struct Obj {
    char m_pad_0x0[0x560];
    int m_value;
};

int BSShaderAccumulator_GetRenderMode(Obj* self) { return self->m_value; }
}   // namespace f4m_142824ba0

// @f4 0x142824ba0
// BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142824bb0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray142824bb0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray142824bb0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_142824bb0

// @f4 0x142824be0
// BSTArray<BSGraphics::TriShape *,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142824bf0 {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void BSTArray_InitialSetup(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_142824bf0

// @f4 0x142824cb0
// NiCullingProcess::QCustomCullPlanes   nicullingprocess.h:140
namespace f4m_142824cc0 {
struct Obj { char m_pad[1]; };
Obj* NiCullingProcess_QCustomCullPlanes(Obj* self) { return (Obj*)((char*)self + 0xac); }
}   // namespace f4m_142824cc0

// @f4 0x142824cc0
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_142824cd0 {
class NiAVObject {
public:
    bool IsHidden();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::IsHidden()
{
    return flags == 0;
}
}   // namespace f4m_142824cd0

// @f4 0x142824cd0
// BSLightingShaderMaterialGlowmap::QGlowTexture   bslightingshadermaterial.h:428
namespace f4m_142824ce0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* BSLightingShaderMaterialGlowmap_QGlowTexture(Obj* self) { return self->m_value; }
}   // namespace f4m_142824ce0

// @f4 0x142824ce0
// BSLightingShaderMaterialBase::QLookupTexture   bslightingshadermaterial.h:149
namespace f4m_142824cf0 {
struct UnkObject {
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
    uint64_t unk60;
    void* unk68;
};

void* BSLightingShaderMaterialBase_QLookupTexture(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_142824cf0

// @f4 0x142824cf0
// BSSceneGraph::QMenuSceneGraph   bsscenegraph.h:67
namespace f4m_142824d00 {
// BSSceneGraph_QMenuSceneGraph: returns the byte at +0x158.
// src: reasoned (name unknown)
struct Object_142824d00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint8_t  value;  // 158

    uint8_t BSSceneGraph_QMenuSceneGraph();
};

uint8_t Object_142824d00::BSSceneGraph_QMenuSceneGraph()
{
    return value;
}
}   // namespace f4m_142824d00

// @f4 0x142824d00
// BSDFLightShader::QNonOrthoFilter   bsdflightshader.h:68
namespace f4m_142824d10 {
extern unsigned int BSDFLightShader_uiNonOrthoFilter;
unsigned int BSDFLightShader_QNonOrthoFilter()
{
    return BSDFLightShader_uiNonOrthoFilter;
}
}   // namespace f4m_142824d10

// @f4 0x142824d10
// BSCullingProcess::QRecurseToGeometry   bscullingprocess.h:453
namespace f4m_142824d20 {
// BSCullingProcess_QRecurseToGeometry: returns the byte at +0x198.
// src: reasoned (name unknown)
struct Object_142824d20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint8_t  value;  // 198

    uint8_t BSCullingProcess_QRecurseToGeometry();
};

uint8_t Object_142824d20::BSCullingProcess_QRecurseToGeometry()
{
    return value;
}
}   // namespace f4m_142824d20

// @f4 0x142824d20
// FindBloodDecalGeometryVisitor::QResult   bsshaderutil.cpp:2360
namespace f4m_142824d30 {
struct UnkObject {
    void* unk00;
};

void* FindBloodDecalGeometryVisitor_QResult(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142824d30

// @f4 0x142824d30
// BSDFCompositeShader::QScreenTriShape   bsdfcompositeshader.h:67
namespace f4m_142824d40 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* BSDFCompositeShader_QScreenTriShape(Obj* self) { return self->m_value; }
}   // namespace f4m_142824d40

// @f4 0x142824d40
// BSShadowLight::QShadowMap   bsshadowlight.h:158
namespace f4m_142824d50 {
// One element stored in the indexed table; the field read by this accessor sits at 0x50.
struct Record {
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
    __int64 unk40;
    __int64 unk48;
    int value;  // 0x50
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
};

// The owner object; the pointer to the table of Records lives at 0x198.
struct Owner {
    __int64 unk000;
    __int64 unk008;
    __int64 unk010;
    __int64 unk018;
    __int64 unk020;
    __int64 unk028;
    __int64 unk030;
    __int64 unk038;
    __int64 unk040;
    __int64 unk048;
    __int64 unk050;
    __int64 unk058;
    __int64 unk060;
    __int64 unk068;
    __int64 unk070;
    __int64 unk078;
    __int64 unk080;
    __int64 unk088;
    __int64 unk090;
    __int64 unk098;
    __int64 unk0A0;
    __int64 unk0A8;
    __int64 unk0B0;
    __int64 unk0B8;
    __int64 unk0C0;
    __int64 unk0C8;
    __int64 unk0D0;
    __int64 unk0D8;
    __int64 unk0E0;
    __int64 unk0E8;
    __int64 unk0F0;
    __int64 unk0F8;
    __int64 unk100;
    __int64 unk108;
    __int64 unk110;
    __int64 unk118;
    __int64 unk120;
    __int64 unk128;
    __int64 unk130;
    __int64 unk138;
    __int64 unk140;
    __int64 unk148;
    __int64 unk150;
    __int64 unk158;
    __int64 unk160;
    __int64 unk168;
    __int64 unk170;
    __int64 unk178;
    __int64 unk180;
    __int64 unk188;
    __int64 unk190;
    Record* records;  // 0x198
};

// Returns the value field of the indexed record.  src: indexed table, stride 0xf0.
int BSShadowLight_QShadowMap(Owner* self, uint32_t index) {
    return self->records[index].value;
}
}   // namespace f4m_142824d50

// @f4 0x142824d60
// BSDFLightShader::QSphereShape   bsdflightshader.h:63
namespace f4m_142824d70 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* BSDFLightShader_QSphereShape(Obj* self) { return self->m_value; }
}   // namespace f4m_142824d70

// @f4 0x142824d70
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_142824d80 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_142824d80 {
    uint8_t items[0x20100];
    Page_142824d80* next;
};

struct ChunkQueue_142824d80 {
    uint64_t unk00;
    Page_142824d80* head;
    Page_142824d80** tailNext;
    Page_142824d80* tail;
    Page_142824d80* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_142824d80(ChunkQueue_142824d80* queue, bool freePages) {
    Page_142824d80* cur = queue->head;
    Page_142824d80* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_142824d80

// @f4 0x142824df0
// BSTObjectArena<`BSShaderUtil::CombineObjects'::`2'::Bucket,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_142824e00 {
struct Pool_142824e00;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_142824e00* pool, unsigned int size);

struct Block_142824e00
{
    unsigned char data[0x20100];
    Block_142824e00* next;
};

struct Pool_142824e00
{
    unsigned char pad_0[0x10];
    Block_142824e00** tail;
    Block_142824e00* current;
    Block_142824e00* recycled;
    unsigned char* cursor;
    Block_142824e00* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142824e00(Pool_142824e00* pool)
{
    Block_142824e00* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x20100)
    {
        Block_142824e00* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142824e00*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x20108);
        }
        if (fresh != 0)
        {
            Block_142824e00** link = &fresh->next;
            *link = 0;
            Block_142824e00** oldTail = pool->tail;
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
    pool->cursor = result + 0x1008;
    return result;
}
}   // namespace f4m_142824e00

// @f4 0x142b4b780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142b4b790 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4b790

// @f4 0x142b4b790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4b7a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b4b7a0

// @f4 0x142b4b7a0
// `anonymous namespace'::`dynamic initializer for 'UndoTintExtraTag''   bsshaderutil.cpp:3840
namespace f4m_142b4b7b0 {
class BSFixedString;

extern BSFixedString DAT_146722d70;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_UndoTintExtraTag();

// src: The initializer's string literal supplies the name.
void InitializeUTNTFixedString()
{
    BSFixedString_ctor(&DAT_146722d70, "UTNT");
    atexit_f(destroy_UndoTintExtraTag);
}
}   // namespace f4m_142b4b7b0

// @f4 0x142c09120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142c09130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c09130

// @f4 0x142c09130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c09140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c09140

// @f4 0x142c09140
// `anonymous namespace'::`dynamic atexit destructor for 'UndoTintExtraTag''
namespace f4m_142c09150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146722d70;
void BSFixedString_dtor(void *object);

void destroy_UndoTintExtraTag() { BSFixedString_dtor(&DAT_146722d70); }
}   // namespace f4m_142c09150
