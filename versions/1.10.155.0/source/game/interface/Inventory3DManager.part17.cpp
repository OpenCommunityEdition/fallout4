#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <string>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141289c60
// BaseLoadedInventoryModel::BaseLoadedInventoryModel   inventory3dmanager.cpp:1483
namespace f4m_141289c70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    float m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern void* DAT_1458d0788;
unsigned char TESForm_IsCreated(void*, void*, void*, void*);
void BGSCreatedObjectManager_IncrementRef(void*, void*);

void* BaseLoadedInventoryModel_ctor(Object* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4, float apArg5)
{
    apArg1->m0 = apArg2;
    if ((apArg2 != 0 && (TESForm_IsCreated(apArg2, apArg2, apArg3, apArg4)) != 0) && apArg2->m1a == 0x30)
    {
        BGSCreatedObjectManager_IncrementRef(DAT_1458d0788, apArg2);
    }
    apArg1->m8 = apArg3;
    apArg1->m10 = apArg4->m0;
    void* value2 = apArg4->m0;
    if (apArg4->m0 != 0)
    {
        void* value = apArg4->m0;
        _InterlockedIncrement((long*)&apArg4->m0->m8);
        value2 = value;
    }
    apArg1->m10 = value2;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    (&apArg1->m2c)[0] = apArg5;
    apArg1->m38 = 0;
    apArg1->m28 = 0x7f7fffff;
    return apArg1;
}
}   // namespace f4m_141289c70

// @f4 0x141289d10
// BaseLoadedInventoryModel::~BaseLoadedInventoryModel   inventory3dmanager.cpp:1490
namespace f4m_141289d20 {
struct Object;
class Type1_8;
class Type2_10;
struct Type3_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
	Type2_10* p10;
};

class Type1_8
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

class Type2_10
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

extern unsigned __int64 DAT_1458d0788;
unsigned char TESForm_IsCreated(Type3_0*);
void BGSCreatedObjectManager_DecrementRef(unsigned __int64, Type3_0*);

void BaseLoadedInventoryModel_dtor(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (((unsigned char)(v0->u10 >> 0xe) & 1))
	{
	v0->V0(1);
	}
	}
	Type2_10* v1 = apThis->p10;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V1();
	}
	}
	Type3_0* v2 = apThis->p0;
	if (v2)
	{
	unsigned char r2 = TESForm_IsCreated(v2);
	if ((unsigned char)r2)
	{
	if (v2->u1a == 0x30)
	{
	BGSCreatedObjectManager_DecrementRef(DAT_1458d0788, v2);
	return;
	}
	}
	}
}
}   // namespace f4m_141289d20

// @f4 0x141289db0
// LoadedInventoryModel::LoadedInventoryModel   inventory3dmanager.cpp:1468
namespace f4m_141289dc0 {
class NiNode;
class MemoryManager
{
    friend class NiNode;
protected:
    static void UpdateInitState(char* manager, uint32_t* fence) throw();
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class TESForm;
class TESBoundObject;
class NiAVObject;
class NiCamera;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: RTTI (class name)
class NiNode
{
public:
    NiNode(unsigned int capacity) throw();
    virtual ~NiNode();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0x10, true);
    }

    char pad08[0x140 - 0x8];
};

class BaseLoadedInventoryModel
{
public:
    BaseLoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius) throw();

    char pad00[0x40];
};

struct Interpolator_141289dc0
{
    Interpolator_141289dc0() throw()
    {
        elapsed = 0;
        duration = 0;
        finished = true;
    }

    char pad00[0x3c];
    uint32_t elapsed;   // 0x7c
    uint32_t duration;  // 0x80
    bool finished;      // 0x84
    char pad45[3];
};

class LoadedInventoryModel : public BaseLoadedInventoryModel
{
public:
    LoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera* apRenderCamera);

    Interpolator_141289dc0 LocationRotationInterp;  // 0x40
    NiNode* pLightOffsetNode;                       // 0x88
    unsigned __int64 ItemHash;                      // 0x90
    NiCamera* pRenderCamera;                        // 0x98
};

// src: PC_PDB_2019 0x141289dc0
LoadedInventoryModel::LoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera* apRenderCamera)
    : BaseLoadedInventoryModel(apItemBase, apModelObj, aspModel, afBoundRadius)
    , ItemHash(hash)
    , pRenderCamera(apRenderCamera)
{
    pLightOffsetNode = new NiNode(0);
}
}   // namespace f4m_141289dc0

// @f4 0x141289e60
// LoadedInventoryModel::Update   inventory3dmanager.cpp:1432
namespace f4m_141289e70 {
struct NiPoint3 { float x, y, z; NiPoint3& operator=(const NiPoint3& r) { x = r.x; y = r.y; z = r.z; return *this; } };
class NiMatrix3 { public: float m[12]; };
struct NiQuaternion
{
    float w, x, y, z;
    void ToRotation(NiMatrix3& rot) const;
};
struct NiTransform
{
    NiMatrix3 rotate;       // 0x00
    NiPoint3 translate;     // 0x30
    float scale;
};
class NiCamera;
class NiUpdateData
{
public:
    NiUpdateData(NiCamera* cam) { flags = 0; renderObjects = 0; fadeNodeDepth = 0; camera = cam; time = 0.0f; }
    float time;
    NiCamera* camera;
    unsigned int flags;
    unsigned int renderObjects;
    unsigned int fadeNodeDepth;
};
class NiAVObject
{
public:
    char pad[0x30];
    NiTransform m_kLocal;       // 0x30
    char pad2[0x108 - 0x30 - sizeof(NiTransform)];
    unsigned __int64 m_uFlags;  // 0x108
    void Update(NiUpdateData& data);
};
typedef NiAVObject NiNode;

struct RotationPositionInfo
{
    NiPoint3 position;
    NiQuaternion rotation;
};

class EaseInEaseOutInterpolator {};
class GetCurrentRotationPositionFunctor {};
template <class T, class I, class F>
struct BSTInterpolator
{
    char data[0x44];
    void GetCurrent(T& out);
};

struct BaseLoadedInventoryModel
{
    void* vtbl;
    NiNode* pModelNode;     // 0x08?
};

struct LoadedInventoryModel
{
    void* pad00;
    void* pad08;
    NiNode* pModel;                 // 0x10 (via base)
    char pad18[0x40 - 0x18];
    BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> LocationRotationInterp; // 0x40
    bool update;                    // 0x84
    char pad85[3];
    NiNode* pLightOffsetNode;       // 0x88
    unsigned __int64 ItemHash;      // 0x90
    NiCamera* pRenderCamera;        // 0x98
    void Update();
};

// src: PC_PDB_2019 0x141289e70
void LoadedInventoryModel::Update()
{
    RotationPositionInfo currPos;
    if (!update)
    {
        LocationRotationInterp.GetCurrent(currPos);
        float x = currPos.position.x;
        float y = currPos.position.y;
        NiNode* model = pModel;
        float z = currPos.position.z;
        model->m_kLocal.translate.x = x;
        model->m_kLocal.translate.y = y;
        model->m_kLocal.translate.z = z;
        NiNode* light = pLightOffsetNode;
        light->m_kLocal.translate.x = x;
        light->m_kLocal.translate.y = y;
        light->m_kLocal.translate.z = z;
        currPos.rotation.ToRotation(pModel->m_kLocal.rotate);
    }
    else if (!(pModel->m_uFlags & 1))
    {
        LocationRotationInterp.GetCurrent(currPos);
    }
    NiUpdateData data(pRenderCamera);
    pModel->Update(data);
}
}   // namespace f4m_141289e70

// @f4 0x14128a270
// Inventory3DManager::~Inventory3DManager   inventory3dmanager.cpp:227
namespace f4m_14128a280 {
class MemoryManager;
struct Record_140080790;
void ClearEmbeddedList(Record_140080790 *);
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
void Inventory3DManager_dtor(uint8_t *self);
class MemoryManager {
    friend void Inventory3DManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142c5fba8;
extern uint8_t DAT_142d88db8;
extern int DAT_143807fc4;
extern int DAT_143807fc8;
extern uint8_t * DAT_143807fd0;
extern int64_t DAT_143807fe0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern int64_t * DAT_1458cd0a0;
extern int64_t * DAT_1458cf070;
extern int64_t * DAT_1458d0800;

void BGSInventoryItem_dtor(uint8_t *);
void BSTScatterTableBase_dtor(uint8_t *);
void BSTArray_DestructItems(uint8_t *, uint32_t, uint32_t);

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

void Inventory3DManager_dtor(uint8_t *self)
{
    int *v2;
    uint8_t *_Src;
    uint8_t *v3;
    uint64_t *v4;
    int64_t *v5;
    int64_t *_Dst;
    uint32_t home_8 [2];

    *(uint8_t ***)self = (uint8_t **)(&DAT_142d88db8);
    BSCRC32::GenerateCRC(*(unsigned int *)(home_8), (uint64_t)self, 0);
    if (DAT_143807fe0 != 0) {
        _Dst = (int64_t *)((uint64_t)(DAT_143807fc4 - 1U & home_8[0]) * 0x10 + DAT_143807fe0);
        if (_Dst[1] != 0) {
            v5 = (int64_t *)0x0;
            do {
                if ((uint8_t *)*_Dst == self) {
                    _Src = (uint8_t *)_Dst[1];
                    if (_Src == DAT_143807fd0) {
                        if (v5 != (int64_t *)0x0) {
                            v5[1] = (int64_t)DAT_143807fd0;
                        }
                        _Dst[1] = 0;
                    }
                    else {
                        _Dst[1] = 0;
                        memcpy_s(_Dst,0x10,_Src,0x10);
                        *(uint64_t *)(_Src + 8) = 0;
                    }
                    DAT_143807fc8 = DAT_143807fc8 + 1;
                    break;
                }
                v5 = _Dst;
                _Dst = (int64_t *)_Dst[1];
            } while (_Dst != (int64_t *)DAT_143807fd0);
        }
    }
    (*(void (**)(int64_t *))(*DAT_1458cf070 + 0x10))(DAT_1458cf070);
    (*(void (**)(int64_t *))(*DAT_1458cd0a0 + 0x10))(DAT_1458cd0a0);
    (*(void (**)(int64_t *))(*DAT_1458d0800 + 0x10))(DAT_1458d0800);
    BSTScatterTableBase_dtor ((uint8_t *)(self + 0xf8));
    BGSInventoryItem_dtor((uint8_t *)(self + 200));
    BSFixedString_dtor((uint8_t *)(self + 0xc0));
    v3 = *(uint8_t **)(self + 0xb8);
    if (v3 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
            ClearEmbeddedList((Record_140080790 *)(v3));
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
        }
    }
    v4 = *(uint64_t **)(self + 0xa8);
    if (v4 != (uint64_t *)0x0) {
        v2 = (int *)(v4 + 6);
        if (_InterlockedDecrement((long *)&*v2) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v4)(v4,1);
        }
    }
    if (*(int64_t *)(self + 0x30) != 0) {
        BSTArray_DestructItems((uint8_t *)(self + 0x30),0, *(uint32_t *)(self + 0x40));
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x30));
        *(uint32_t *)(self + 0x40) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x40));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x30));
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c5fba8);
    return;
}
}   // namespace f4m_14128a280

// @f4 0x14128a430
// Inventory3DManager::Begin3D   inventory3dmanager.cpp:237
namespace f4m_14128a440 {
// src: PC_PDB_2019 0x14128a440 (declaration types; members are read and written at byte offsets)

extern float DAT_143807c90;
extern float DAT_143807ca8;
extern uint64_t pPlayer;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* BSTSmartPointer_op_assign(uint8_t*, uint8_t*);
uint8_t* TESObjectREFR_ctor(uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void TESForm_SetTemporary(uint8_t*);
void TESObjectREFR_SetOwner(uint8_t*, uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void Inventory3DManager_Begin3D(uint8_t* self)
{
    uint8_t* v0;
    float t0;
    float t1;
    uint8_t* r2;
    uint8_t* r3;
    t0 = DAT_143807ca8;
    t1 = DAT_143807c90;
    *(uint32_t*)(self + 0x1c) = 0x3f800000;
    *(float*)(self + 0x14) = t1;
    *(float*)(self + 0x18) = t0;
    *(uint8_t*)(self + 0x10) = (uint8_t)(((uint8_t*)(self + 0x10))[0] | (uint8_t)0x10);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r2 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x110, 0x10, true);
    if (((uint64_t)r2 != (uint64_t)0)) {
        r3 = TESObjectREFR_ctor(r2);
        v0 = r3;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(self + 0xb0) = (uint64_t)v0;
    TESForm_SetTemporary(v0);
    TESObjectREFR_SetOwner((uint8_t*)*(uint64_t*)(self + 0xb0), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)pPlayer + 0xe0));
    BSTSmartPointer_op_assign((self + 0xb8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb0) + 0x100));
    *(uint64_t*)(self + 0x124) = (uint64_t)0;
    *(uint8_t*)(self + 0x139) = (uint8_t)0x0;
}
}   // namespace f4m_14128a440

// @f4 0x14128a510
// Inventory3DManager::Display   inventory3dmanager.cpp:965
#pragma push_macro("DAT_142c4b194")
#pragma push_macro("DAT_142c4b1ec")
#pragma push_macro("DAT_145b5b6d8")
#pragma push_macro("DAT_146721cc8")
namespace f4m_14128a520 {
struct BGSInventoryItem
{
    void* pObject;
    void* spStackData;
};

struct InventoryItemStack
{
    char pad[0x20];
    unsigned int uiCount;
};

struct ExtraDataList;
struct TESForm;
struct NiAVObject;

struct LoadedInventoryModel
{
    char pad[0x10];
    NiAVObject* pObject;
    char remaining[0x88];
};

struct LoadedModelsArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace nsInventory3DManager
{

    struct NewInventoryMenuItemLoadTask
    {
        char pad[0x34];
        int eState;
    };
}

struct NiUpdateData
{
    float fTime;
    char pad[4];
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct Inventory3DManager
{
    char base[0x10];
    signed char bUseBoundForScale : 1;
    signed char bStartedZoomThisFrame : 1;
    signed char bUseStoredModelPosition : 1;
    signed char bRotating : 1;
    signed char bModelPositionInScreenCoords : 1;
    signed char bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) LoadedModelsArray LoadedModelsA;
    char pad48[0x60];
    nsInventory3DManager::NewInventoryMenuItemLoadTask* spLoadTask;
    char padB0[0x18];
    BGSInventoryItem QueuedDisplayItem;
    unsigned int uiItemExtraIndex;
    char padDC[4];
    TESForm* pItemBase;
    char padE8[0x50];
    bool bQueueShowItem;

    void Display();
};

extern "C" void BGSInventoryItem_dtor(BGSInventoryItem* item);
extern "C" void BGSInventoryItem_op_assign(BGSInventoryItem* item, const BGSInventoryItem* source);
extern "C" ExtraDataList* BGSInventoryItem_GetExtraDataAt(BGSInventoryItem* item, unsigned int extraIndex);
extern "C" InventoryItemStack* BGSInventoryItem_GetStackAt(BGSInventoryItem* item, unsigned int extraIndex);
extern "C" void LoadedInventoryModel_Update(LoadedInventoryModel* model);
extern "C" void Inventory3DManager_LoadInventoryItem(Inventory3DManager* manager, TESForm* item, const ExtraDataList* extraData, unsigned int count);
extern "C" void Inventory3DManager_ClearModel(Inventory3DManager* manager);
extern "C" void Inventory3DManager_FinishItemLoadTask(Inventory3DManager* manager);
extern "C" void NiAVObject_Update(NiAVObject* object, NiUpdateData* update);
extern "C" bool QueuedFile_GetAllChildrenFinished(nsInventory3DManager::NewInventoryMenuItemLoadTask* task);
static LoadedInventoryModel* lastModel_14128a520(LoadedModelsArray& a)
{
    return static_cast<LoadedInventoryModel*>(a.data) + (a.size - 1);
}

extern "C" uint8_t DAT_146721cb8[];
#define DAT_146721cc8 (*(unsigned int*)(DAT_146721cb8 + 0x10))
extern "C" uint8_t DAT_145b5b6c8[];
#define DAT_145b5b6d8 (*(unsigned __int64*)(DAT_145b5b6c8 + 0x10))
extern "C" uint8_t DAT_142c4b1dc[];
#define DAT_142c4b1ec (*(const float*)(DAT_142c4b1dc + 0x10))
extern "C" uint8_t DAT_142c4b184[];
#define DAT_142c4b194 (*(const float*)(DAT_142c4b184 + 0x10))

// src: PC_PDB_2019 0x14128a520
void Inventory3DManager::Display()
{
    unsigned int zero = 0;
    if (bQueueShowItem)
    {
        Inventory3DManager_ClearModel(this);
        unsigned int uiCount = BGSInventoryItem_GetStackAt(&QueuedDisplayItem, uiItemExtraIndex)->uiCount;
        const ExtraDataList* ExtraDataAt = BGSInventoryItem_GetExtraDataAt(&QueuedDisplayItem, uiItemExtraIndex);
        Inventory3DManager_LoadInventoryItem(this, pItemBase, ExtraDataAt, uiCount);
        BGSInventoryItem clearedItem = { reinterpret_cast<void*>(static_cast<unsigned __int64>(zero)),
                                         reinterpret_cast<void*>(static_cast<unsigned __int64>(zero)) };
        BGSInventoryItem_op_assign(&QueuedDisplayItem, &clearedItem);
        BGSInventoryItem_dtor(&clearedItem);
        uiItemExtraIndex = zero;
        pItemBase = reinterpret_cast<TESForm*>(static_cast<unsigned __int64>(zero));
        bQueueShowItem = false;
    }

    nsInventory3DManager::NewInventoryMenuItemLoadTask* m_pObject = spLoadTask;
    if (m_pObject != nullptr && m_pObject->eState == 5 && QueuedFile_GetAllChildrenFinished(m_pObject))
        Inventory3DManager_FinishItemLoadTask(this);

    for (unsigned int i = zero; i < LoadedModelsA.size; ++i)
        LoadedInventoryModel_Update(static_cast<LoadedInventoryModel*>(LoadedModelsA.data) + i);

    DAT_146721cc8 = zero;
    if (spLoadTask == nullptr && LoadedModelsA.size != zero)
    {
        if (!bQueueShowItem)
        {
            NiUpdateData update;
            __int64 iLastTime = static_cast<__int64>(DAT_145b5b6d8);
            update.fTime = static_cast<float>(iLastTime);
            if (iLastTime < 0)
                update.fTime += DAT_142c4b1ec;
            update.fTime *= DAT_142c4b194;
            LoadedInventoryModel* pBuffer = static_cast<LoadedInventoryModel*>(LoadedModelsA.data);
            update.pCamera = reinterpret_cast<void*>(static_cast<unsigned __int64>(zero));
            update.Flags = zero;
            update.RenderObjects = zero;
            update.FadeNodeDepth = zero;
            NiAVObject_Update(lastModel_14128a520(LoadedModelsA)->pObject, &update);
        }
    }
    DAT_146721cc8 = 1;
}
}   // namespace f4m_14128a520
#pragma pop_macro("DAT_142c4b194")
#pragma pop_macro("DAT_142c4b1ec")
#pragma pop_macro("DAT_145b5b6d8")
#pragma pop_macro("DAT_146721cc8")

// @f4 0x14128a690
// Inventory3DManager::End3D   inventory3dmanager.cpp:254
namespace f4m_14128a6a0 {
class TESObjectREFR;

template <class T, class Untyped> class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle &r) : handle(r.handle) {}
    unsigned int handle;
};
template <int A, int B> class BSUntypedPointerHandle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136(void *apNew3D, bool abFlag);
    RefHandle GetHandle();
};

namespace DeferredDeleter {
void Add(const RefHandle &ahRef);
}

class BGSCreatedObjectManager {
public:
    void DecrementRef(class AlchemyItem *apAlchItem);
};
extern BGSCreatedObjectManager *DAT_1458d0788;
extern bool TESForm_IsCreated(const TESForm *self);

namespace Interface3D {
class Renderer {
public:
    static Renderer *GetByName(const BSFixedString &astrName);
    void Offscreen_Clear3D();
    void Offscreen_ClearLights();
};
}

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool bUserEventEnabled;
};

struct LoadedInventoryModel {
    TESForm *pItemBase;      // 0x0
    TESForm *pModelObj;      // 0x8
    NiRefObject *spModel;    // 0x10
    unsigned char pad[0x88];

    static bool IsTemporary(const TESForm *f) { return (f->iFormFlags >> 14) & 1; }
    __forceinline void Destroy() {
        if (pModelObj && IsTemporary(pModelObj))
            delete pModelObj;
        if (spModel)
            spModel->DecRefCount();
        TESForm *item = pItemBase;
        if (item && TESForm_IsCreated(item) && item->cFormType == 0x30)
            DAT_1458d0788->DecrementRef(reinterpret_cast<AlchemyItem *>(item));
    }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T *begin() const {
        T *first;
        if (!size)
            first = 0;
        else
            first = static_cast<T *>(data);
        return first;
    }
    T *end() const {
        T *last;
        if (!size)
            last = 0;
        else
            last = static_cast<T *>(data) + size;
        return last;
    }
    __forceinline void Clear() {
        T *items = static_cast<T *>(data);
        if (items) {
            unsigned int n = size;
            for (unsigned int i = 0; i < n; ++i, ++items)
                items->Destroy();
            size = 0;
        }
    }
};

class Inventory3DManager : public BSInputEventUser {
public:
    void End3D();
    void UnloadInventoryItem();

protected:
    void UnloadModel(LoadedInventoryModel &aLoadedModel);

public:
    unsigned char pad_011[0x1f];
    BSTArray<LoadedInventoryModel> LoadedModelsA;  // 0x30
    unsigned char pad_048[0x68];
    TESObjectREFR *pTempRef;  // 0xb0
    unsigned char pad_0b8[0x8];
    BSFixedString str3DRendererName;  // 0xc0
    unsigned char pad_0c8[0x74];
    bool AddedLightsToScene;  // 0x13c
};

// src: PC_PDB_2019 0x14128a6a0
void Inventory3DManager::End3D() {
    UnloadInventoryItem();
    Interface3D::Renderer *pRenderer = Interface3D::Renderer::GetByName(str3DRendererName);
    if (pRenderer) {
        pRenderer->Offscreen_Clear3D();
        pRenderer->Offscreen_ClearLights();
        AddedLightsToScene = false;
        if (pTempRef)
            pTempRef->unresolved_vfunc_136(0, true);
    }
    LoadedInventoryModel *it = LoadedModelsA.begin();
    LoadedInventoryModel *last = LoadedModelsA.end();
    LoadedInventoryModel **pit = &it;
    for (; *pit != last; ++*pit)
        UnloadModel(**pit);
    LoadedModelsA.Clear();
    DeferredDeleter::Add(pTempRef->GetHandle());
    pTempRef = 0;
}
}   // namespace f4m_14128a6a0

// @f4 0x14128a800
// Inventory3DManager::LoadInventoryItem   inventory3dmanager.cpp:395
namespace f4m_14128a810 {
class TESForm;
class ExtraDataList;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
    };

    template <class Visitor>
    void ForEachStack(Visitor& visitor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        const Stack* stack = spStackData;
        while (result == BSContainer::kContinue && stack) {
            result = visitor(*stack);
            stack = stack->spNextStack;
        }
    }

    TESForm* pObject;
    Stack* spStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

extern "C" BGSInventoryInterface* DAT_1458d4980;
void* GetIndexedStackNodeValue(const void* item, unsigned int index);

class InventoryUserUIInterfaceEntry {
    class StackIndexArray {
        enum { kInline = 0x80000000u };
        uint32_t capacity;
        union {
            uint16_t inlineData[4];
            const uint16_t* heapData;
        };
        BSTArrayBase items;

    public:
        const uint16_t& operator[](uint32_t index) const
        {
            return (capacity & kInline ? inlineData : heapData)[index];
        }
        uint32_t Size() const { return items.size; }
    };

    template <class Function>
    struct SelectedStackVisitor {
        const StackIndexArray& indices;
        Function& function;
        uint32_t selection;
        uint32_t stackIndex;

        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (indices[selection] == stackIndex) {
                function(stack);
                if (++selection == indices.Size())
                    result = BSContainer::kStop;
            }
            ++stackIndex;
            return result;
        }
    };

public:
    unsigned int hInvHandle;
    StackIndexArray usStackIndexA;

    template <class Function>
    void ForEachSelectedStack(Function& function) const
    {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hInvHandle);
        if (item) {
            SelectedStackVisitor<Function> visit = {usStackIndexA, function, 0, 0};
            item->ForEachStack(visit);
        }
    }
};

struct CollectStackData {
    const ExtraDataList*& extra;
    short& count;

    void operator()(const BGSInventoryItem::Stack& stack)
    {
        if (!extra)
            extra = stack.spExtra;
        count += static_cast<short>(stack.uiCount);
    }
};

class Inventory3DManager {
public:
    void LoadInventoryItem(const InventoryUserUIInterfaceEntry& arEntry);
    void LoadInventoryItem(TESForm* form, const ExtraDataList* extra, unsigned int count);
};

// src: PC_PDB_2019 0x14128a810
void Inventory3DManager::LoadInventoryItem(const InventoryUserUIInterfaceEntry& arEntry)
{
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        short count = 0;
        const ExtraDataList* pextra = nullptr;
        CollectStackData collectStack = {pextra, count};
        arEntry.ForEachSelectedStack(collectStack);
        const unsigned int stackIndex = arEntry.usStackIndexA[0];
        TESForm* form = item->pObject;
        const unsigned int itemCount = count;
        const ExtraDataList* stackExtra = static_cast<const ExtraDataList*>(GetIndexedStackNodeValue(item, stackIndex));
        LoadInventoryItem(form, stackExtra, itemCount);
    }
}
}   // namespace f4m_14128a810

// @f4 0x14128b440
// Inventory3DManager::GetModelAvailable   inventory3dmanager.cpp:316
namespace f4m_14128b450 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	char pad44[0x64];
	unsigned __int64 ua8;
	char padb0[0x88];
	unsigned char u138;
};



unsigned char Inventory3DManager_GetModelAvailable(Object* apThis)
{
	if (!apThis->ua8)
	{
	if (apThis->u40)
	{
	if (!apThis->u138)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_14128b450

// @f4 0x14128b470
// Inventory3DManager::GetModelTranslate   inventory3dmanager.cpp:323
namespace f4m_14128b480 {
extern NiPoint3 NiPoint3_ZERO;

struct PathNode {
    uint8_t unk00[0xa0];
    NiPoint3 worldTranslate;
};

struct PathStage {
    uint64_t unk00;
    uint64_t unk08;
    PathNode* node;
    uint8_t unk18[0x88];
};

struct StageArray {
    bool empty() const { return size == 0; }
    const PathStage& back() const { return data[size - 1]; }

    PathStage* data;
    uint64_t capacity;
    uint32_t size;
};

struct PathFollower {
    NiPoint3 Inventory3DManager_GetModelTranslate() const;

    uint8_t unk00[0x30];
    StageArray stages;
    uint8_t unk48[0x60];
    void* override;
    uint8_t unkb0[0x88];
    bool finished;
};

// The last stage's node position, or the zero point when overridden, empty or finished.
NiPoint3 PathFollower::Inventory3DManager_GetModelTranslate() const {
    const NiPoint3* position;
    if (!override && !stages.empty() && !finished) {
        position = &stages.back().node->worldTranslate;
    } else {
        position = &NiPoint3_ZERO;
    }
    return *position;
}
}   // namespace f4m_14128b480

// @f4 0x14128b4e0
// Inventory3DManager::GetModelRotation   inventory3dmanager.cpp:330
namespace f4m_14128b4f0 {
struct Matrix3
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
};

struct CountHolder
{
    volatile int value; // +0x0
};

struct CountPlain
{
    int value; // +0x0
};

extern Matrix3 NiMatrix3_IDENTITY;

Matrix3* Inventory3DManager_GetModelRotation(void* self, Matrix3* result)
{
    CountPlain* plain = (CountPlain*)((uint8_t*)self + 0x40);
    CountHolder* count = (CountHolder*)((uint8_t*)self + 0x40);
    const Matrix3* matrix;
    if (*(void**)((uint8_t*)self + 0xa8) == 0 && plain->value != 0 && *((uint8_t*)self + 0x138) == 0)
    {
        unsigned int index = (unsigned int)count->value - 1;
        uint8_t* data = *(uint8_t**)((uint8_t*)self + 0x30);
        uint8_t* element = data + (uint64_t)index * 0xa0;
        void* model = *(void**)(element + 0x10);
        matrix = (const Matrix3*)((uint8_t*)model + 0x70);
    }
    else
    {
        matrix = &NiMatrix3_IDENTITY;
    }
    _mm_store_ps((float*)result, _mm_load_ps((const float*)matrix));
    _mm_store_ps((float*)((uint8_t*)result + 0x10), _mm_load_ps((const float*)((uint8_t*)matrix + 0x10)));
    _mm_store_ps((float*)((uint8_t*)result + 0x20), _mm_load_ps((const float*)((uint8_t*)matrix + 0x20)));
    return result;
}
}   // namespace f4m_14128b4f0

// @f4 0x14128b550
// Inventory3DManager::GetModelInitialRotation   inventory3dmanager.cpp:1274
namespace f4m_14128b560 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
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

struct LoadedInventoryModel;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool bInputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
public:
    void GetModelInitialRotation(NiMatrix3& arMatrix);

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    void* unk28;
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
};

// src: PC_PDB_2019 0x14128b560
void Inventory3DManager::GetModelInitialRotation(NiMatrix3& arMatrix)
{
    arMatrix = InitialRotation;
}
}   // namespace f4m_14128b560

// @f4 0x14128b5d0
// Inventory3DManager::GetModelScale   inventory3dmanager.cpp:337
namespace f4m_14128b5e0 {
extern const float DAT_142c48d60; // 1.0

struct Data_14128b5e0
{
    uint8_t unk00[0x6c];
    float   value; // 0x6c
};

// A 0xa0-byte entry.
struct Entry_14128b5e0
{
    uint8_t         unk00[0x10];
    Data_14128b5e0* data; // 0x10
    uint8_t         unk18[0x88];
};

struct Object_14128b5e0
{
    float Inventory3DManager_GetModelScale() const;

    uint8_t          unk000[0x30];

    // A BSTArray of entries.
    struct Array
    {
        bool             empty() const { return size == 0; }
        Entry_14128b5e0& back() const { return data[size - 1]; }

        Entry_14128b5e0* data;     // 0x30
        uint32_t         capacity; // 0x38
        uint32_t         pad3C;
        uint32_t         size;     // 0x40
    } entries;
    uint8_t          unk048[0x60];
    void*            unkA8;   // 0xa8
    uint8_t          unk0B0[0x88];
    bool             unk138;  // 0x138
};

// The last entry's value, or 1 when there is none or the object is busy.
float Object_14128b5e0::Inventory3DManager_GetModelScale() const
{
    if (unkA8 || entries.empty() || unk138)
    {
        return DAT_142c48d60;
    }
    return entries.back().data->value;
}
}   // namespace f4m_14128b5e0

// @f4 0x14128b620
// Inventory3DManager::SetModelScreenPosition   inventory3dmanager.cpp:343
namespace f4m_14128b630 {
// Inventory3DManager  // src: PDB 1.10.155
struct Inventory3DManager
{
    unsigned char pad0[0x10];
    signed char bUseBoundForScale : 1;
    signed char bStartedZoomThisFrame : 1;
    signed char bUseStoredModelPosition : 1;
    signed char bRotating : 1;
    signed char bModelPositionInScreenCoords : 1;
    signed char bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
};

// Inventory3DManager::SetModelScreenPosition  // src: PDB 1.10.155
void Inventory3DManager_SetModelScreenPosition(Inventory3DManager* self, const NiPoint3* arPosition, bool abScreenCoords)
{
    NiPoint3* pos = &self->ModelPosition;
    pos->x = arPosition->x;
    pos->y = arPosition->y;
    pos->z = arPosition->z;
    self->bModelPositionInScreenCoords = abScreenCoords;
}
}   // namespace f4m_14128b630

// @f4 0x14128b650
// Inventory3DManager::SetModelScale   inventory3dmanager.cpp:351
namespace f4m_14128b660 {
struct Self14128b660 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
void Inventory3DManager_SetModelScale(Self14128b660* self, float value)
{
    self->value = value;
}
}   // namespace f4m_14128b660

// @f4 0x14128b660
// Inventory3DManager::EnableRendering   inventory3dmanager.cpp:685
namespace f4m_14128b670 {
namespace Interface3D {
    class Renderer {
    public:
        uint8_t pad0[0x4d];
        unsigned char m4d;
    };
}

struct ScatterTable {
    uint32_t pad0;
    uint32_t size;
    uint32_t capacity;
    uint8_t padc[0x14];
    void* table;
};

class Inventory3DManager {
public:
    uint8_t pad0[0xc0];
    BSFixedString rendererName;
    uint8_t padC8[0x30];
    ScatterTable scatter;
};

extern unsigned char Inventory3DManager_AllRenderingDisabled;

void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt(void*, void*, uint32_t, const BSFixedString*, void*);
Interface3D::Renderer* Interface3D_Renderer_GetByName(const BSFixedString*);

void Inventory3DManager_EnableRendering(Inventory3DManager* pThis, const BSFixedString& aUserID) {
    uint8_t result;
    __declspec(align(16)) uint32_t uiHash;
    ScatterTable& users = pThis->scatter;
    BSCRC32_GenerateCRC(&uiHash, (uint64_t)aUserID.pData, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(&users, users.table, uiHash, &aUserID, &result);
    Interface3D::Renderer* pRenderer = Interface3D_Renderer_GetByName(&pThis->rendererName);
    if (pRenderer != 0) {
        unsigned char enabled;
        if (Inventory3DManager_AllRenderingDisabled != 0 || (users.size - users.capacity) != 0) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        pRenderer->m4d = enabled;
    }
}
}   // namespace f4m_14128b670

// @f4 0x14128b710
// Inventory3DManager::DisableRendering   inventory3dmanager.cpp:694
namespace f4m_14128b720 {
struct BSTSetKeyValuePolicy;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class P> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class KVP, class Hash, class Alloc, unsigned int N> struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableBase {
protected:
    bool SetAtIfNotPresentImpl(const BSFixedString& arKey, const BSFixedString& arValue);

public:
    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04 (capacity)
    uint32_t uiFree;            // 0x08
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8> >
    FixedStringTableBase;

struct FixedStringSet : FixedStringTableBase {
    bool Insert(const BSFixedString& arKey) { return SetAtIfNotPresentImpl(arKey, arKey); }
    bool IsEmpty() const { return uiSize - uiFree == 0; }
};

extern bool Inventory3DManager_AllRenderingDisabled;

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& arName);

    void SetEnabled(bool abEnabled) { bEnabled = abEnabled; }

    uint8_t unk00[0x4d];
    bool bEnabled;              // 0x4d
};
}

class Inventory3DManager {
public:
    void DisableRendering(const BSFixedString& aUserID);

    void UpdateRendererEnabled()
    {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(str3DRendererName);
        if (renderer)
            renderer->SetEnabled(!Inventory3DManager_AllRenderingDisabled && DisableRendererUsers.IsEmpty());
    }

    uint8_t unk00[0xc0];
    BSFixedString str3DRendererName;    // 0xc0
    uint8_t unkC8[0x28];
    uint64_t unkF0;                     // 0xf0
    FixedStringSet DisableRendererUsers; // 0xf8
};

// src: PC_PDB_2019 0x14128b720
void Inventory3DManager::DisableRendering(const BSFixedString& aUserID)
{
    DisableRendererUsers.Insert(aUserID);
    UpdateRendererEnabled();
}
}   // namespace f4m_14128b720

// @f4 0x14128b780
// Inventory3DManager::UpdateRenderingEnable   inventory3dmanager.cpp:702
namespace f4m_14128b790 {
struct Target_14128b790
{
	char pad00[0x4d];
	uint8_t flag;               // 0x4d
};

struct Obj_14128b790
{
	char pad00[0xc0];
	char sub[0x3c];             // 0xc0
	uint32_t a;                 // 0xfc
	uint32_t b;                 // 0x100
};

extern uint8_t Inventory3DManager_AllRenderingDisabled;

Target_14128b790* Interface3D_Renderer_GetByName(void* sub);

void Inventory3DManager_UpdateRenderingEnable(Obj_14128b790* self)
{
	Target_14128b790* t = Interface3D_Renderer_GetByName(self->sub);
	if (t) {
		bool v = !Inventory3DManager_AllRenderingDisabled && self->a - self->b == 0;
		t->flag = v;
	}
}
}   // namespace f4m_14128b790

// @f4 0x14128b7d0
// Inventory3DManager::SetAllRenderingDisabled   inventory3dmanager.cpp:1423
namespace f4m_14128b7e0 {
// The global input state.  src: reasoned name
extern "C" char Inventory3DManager_AllRenderingDisabled;

// The global handler object.  src: reasoned name
extern "C" char DAT_143807fc0[];

// Notifies the handler of the new state.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl(void* aHandler, void** aFlag);

// Stores the input mode and notifies the handler.
// src: reasoned name
void Inventory3DManager_SetAllRenderingDisabled(unsigned char a1)
{
    Inventory3DManager_AllRenderingDisabled = a1;
    unsigned char flag;
    memset(&flag, 0, sizeof(flag));
    void* p = &flag;
    BSTScatterTableBase_ForEachImpl(DAT_143807fc0, &p);
}
}   // namespace f4m_14128b7e0

// @f4 0x14128b810
// Inventory3DManager::StartMouseRotation   inventory3dmanager.cpp:880
namespace f4m_14128b820 {
struct Record_14128b820
{
    unsigned char unknown[0x139];
    unsigned char value;
};

void Inventory3DManager_StartMouseRotation(Record_14128b820* self)
{
    self->value = 1;
}
}   // namespace f4m_14128b820

// @f4 0x14128b820
// Inventory3DManager::StopMouseRotation   inventory3dmanager.cpp:886
namespace f4m_14128b830 {
// src: REASONED sets the field to the observed constant.
void SetByteAt139To0(uint8_t* fields) {
    fields[313] = 0x0;
}
}   // namespace f4m_14128b830

// @f4 0x14128b830
// Inventory3DManager::ShouldHandleEvent   inventory3dmanager.cpp:1033
namespace f4m_14128b840 {
class BSFixedString;
class BSInputDeviceManager;

// src: modding community (InputEvent: slot 2 gives the control name; the device at +0x10)
class Inventory3DInputEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t device;   // 10
};

// src: RTTI (.?AVInventory3DManager@@); fields from this function
struct Inventory3DManagerView {
    uint8_t unk00[0xb0];
    void* unkB0;     // B0 (the shown item)
    uint8_t unkB8[0x30];
    bool unkE8;      // E8
};

extern BSInputDeviceManager* DAT_145a5f668;              // the input device manager
const BSFixedString* UserEvents_QRightStick();                    // the control the manager takes
bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* manager);       // whether a gamepad is in use

// src: RTTI (slot 1 of Inventory3DManager's vtable, its input handler); the function's name is not known. Takes
// events while an item is shown: its own control, or (without a gamepad) keyboard and mouse events.
bool Inventory3DManager_ShouldHandleEvent(Inventory3DManagerView* manager, Inventory3DInputEvent* event)
{
    if (!manager->unkB0 || manager->unkE8) {
        return false;
    }
    const BSFixedString* control = UserEvents_QRightStick();
    if (*reinterpret_cast<const void* const*>(event->v02()) == *reinterpret_cast<const void* const*>(control) ||
        (!BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668) && event->device <= 1)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14128b840

// @f4 0x14128bbf0
// Inventory3DManager::HighlightPart   inventory3dmanager.cpp:1172
namespace f4m_14128bc00 {
class NiAVObject;
class BSFixedString;

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
    extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
}

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

    static MemoryManager& GetSingleton() throw() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class BSGeometrySegmentFlagData {
public:
    void SetAllSegmentBoneNames(const BSFixedString& aBoneName) throw();
    void SetSegmentBoneName(unsigned int auiSegmentId, const BSFixedString& aBoneName) throw();

    uint8_t pad00[0x68];
};

class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* apObject) throw();
    ~VatsEffectTarget() throw();

    static void* operator new(size_t aSize) throw() {
        return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    volatile long uiRefCount;                  // 0x00
    uint8_t pad04[0x34];                       // 0x04
    BSGeometrySegmentFlagData segmentFlagData; // 0x38
    bool bSingleSegment;                       // 0xA0
    uint8_t padA1[7];                          // 0xA1
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(VatsEffectTarget* apPtr) throw() {
        if (apPtr) {
            _InterlockedIncrement(&apPtr->uiRefCount);
        }
    }

    static void Release(VatsEffectTarget* apPtr) throw() {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr = 0) throw() : pPtr(apPtr) {
        RefCount::Acquire(pPtr);
    }

    ~BSTSmartPointer() throw() {
        RefCount::Release(pPtr);
    }

    T* operator->() const throw() { return pPtr; }

    T* pPtr;
};

class VatsEffectControl {
public:
    static void ClearTargets() throw();
    static void Enable(bool abEnable, bool abUnknown) throw();
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>& arTarget) throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) throw() {
        return static_cast<T*>(this->data)[auiIndex];
    }
};

struct LoadedInventoryModel {
    uint8_t pad00[0x10];
    NiAVObject* spModel;
    uint8_t pad18[0x88];
};

class BSInputEventUser {
public:
    uint8_t pad00[0x10];
};

class Inventory3DManager : public BSInputEventUser {
public:
    void HighlightPart(unsigned int auiIndex);
    __forceinline NiAVObject* GetLastModel() const throw() {
        uint32_t i = nModels - 1;
        return pModels[i].spModel;
    }

    uint8_t pad10[0x20];                                             // 0x10
    LoadedInventoryModel* pModels;                                   // 0x30
    uint8_t pad38[8];                                                // 0x38
    uint32_t nModels;                                                // 0x40
    uint8_t pad44[0x64];                                             // 0x44
    void* spLoadTask;                                                // 0xA8
    uint8_t padB0[0x84];                                             // 0xB0
    unsigned int uiHightlightedPart;                                 // 0x134
    bool bQueueShowItem;                                             // 0x138
};

// src: PC_PDB_2019 0x14128bc00
void Inventory3DManager::HighlightPart(unsigned int auiIndex) {
    uiHightlightedPart = auiIndex;
    if (!spLoadTask && nModels != 0 && !bQueueShowItem) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Enable(false, false);
        BSTSmartPointer<VatsEffectTarget> sptarget(
            new VatsEffectTarget(GetLastModel()));
        VatsEffectTarget* pTarget = sptarget.pPtr;
        if (!pTarget->bSingleSegment) {
            pTarget->segmentFlagData.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDisabledC);
        }
        pTarget->segmentFlagData.SetSegmentBoneName(
            (static_cast<uint32_t>(static_cast<uint8_t>(auiIndex)) << 16) | 0xff00,
            BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        pTarget->bSingleSegment = true;
        VatsEffectControl::AddTarget(sptarget);
    }
}
}   // namespace f4m_14128bc00

// @f4 0x14128bd50
// Inventory3DManager::HighlightPart   inventory3dmanager.cpp:1186
namespace f4m_14128bd60 {
// src: PC_PDB_2019 0x14128bd60

class NiAVObject;
class VatsEffectTarget;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool zero);
    void Deallocate(void* pMemory, bool flag);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pState);

    friend class VatsEffectTarget;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class VatsEffectTarget
{
public:
    __declspec(nothrow) VatsEffectTarget(NiAVObject* pWeaponPart);
    ~VatsEffectTarget();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    static void operator delete(void* pMemory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(pMemory, false);
    }

private:
    volatile long m_uiRefCount;
    void* m_pUnk08;
    void* m_pUnk10;
    void* m_pUnk18;
    void* m_pUnk20;
    void* m_pUnk28;
    void* m_pUnk30;
    void* m_pUnk38;
    void* m_pUnk40;
    void* m_pUnk48;
    void* m_pUnk50;
    void* m_pUnk58;
    void* m_pUnk60;
    void* m_pUnk68;
    void* m_pUnk70;
    void* m_pUnk78;
    void* m_pUnk80;
    void* m_pUnk88;
    void* m_pUnk90;
    void* m_pUnk98;
    void* m_pUnkA0;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* Get() const { return m_pObject; }

    void Release()
    {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRefCount() == 0)
            delete pObject;
    }

private:
    T* m_pObject;
};

class VatsEffectControl
{
public:
    static void ClearTargets();
    static void Enable(bool abEnable, bool abReset);
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& spTarget);
};

class Inventory3DManager
{
public:
    void HighlightPart(NiAVObject* pWeaponPart);
};

void Inventory3DManager::HighlightPart(NiAVObject* pWeaponPart)
{
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Enable(false, false);
    BSTSmartPointer<VatsEffectTarget> sptarget = new VatsEffectTarget(pWeaponPart);
    VatsEffectControl::AddTarget(sptarget);
    sptarget.Release();
}
}   // namespace f4m_14128bd60

// @f4 0x14128be20
// Inventory3DManager::StoreModelPosition   inventory3dmanager.cpp:1207
namespace f4m_14128be30 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiPoint2
{
public:
    float x;
    float y;
};

class NiMatrix3
{
public:
    float entry[3][4];
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint32_t refCount;
    void* name;
    void* controllers;
    void* extraData;
    NiNode* parent;
    NiTransform local;
};

struct LoadedInventoryModel
{
    void* item;
    void* extra;
    NiAVObject* spModel;
    uint8_t unk18[0x88];
};

struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const { return size <= 0; }
    LoadedInventoryModel& back() { return static_cast<LoadedInventoryModel*>(data)[size - 1]; }
    LoadedInventoryModel& operator[](uint32_t index) { return static_cast<LoadedInventoryModel*>(data)[index]; }
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool inputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
public:
    void StoreModelPosition();

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    LoadedInventoryModelArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
};

// src: PC_PDB_2019 0x14128be30
void Inventory3DManager::StoreModelPosition()
{
    if (!LoadedModelsA.empty())
    {
        bUseStoredModelPosition = true;
        LoadedInventoryModel& model = LoadedModelsA.back();
        StoredPostion = model.spModel->local.translate;
        StoredRotation.FromRotation(model.spModel->local.rotate);
    }
}
}   // namespace f4m_14128be30

// @f4 0x14128be70
// Inventory3DManager::StoreModelXRotation   inventory3dmanager.cpp:1224
namespace f4m_14128be80 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& back() { return ((T*)data)[size - 1]; }
    uint32_t GetSize() const { return size; }
};


class NiPoint4_14128be80
{
public:
    __m128 v;
};

__declspec(align(16)) class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float& arfZAngle, float& arfYAngle, float& arfXAngle) const;

    NiPoint4_14128be80 entry[3];
};

class NiAVObject_14128be80
{
public:
    char pad000[0x70];
    NiMatrix3 localRotate;              // 0x70 (local NiTransform)
};

class LoadedInventoryModel
{
public:
    char pad00[0x10];
    NiAVObject_14128be80* spModel;      // 0x10
    char pad18[0xa0 - 0x18];
};

class Inventory3DManager
{
public:
    void StoreModelXRotation();

    char pad000[0x30];
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x30
    char pad48[0x60 - 0x48];
    NiMatrix3 InitialRotation;          // 0x60
    char pad90[0x120 - 0x90];
    float fStoredXRotation;             // 0x120
};

// src: PC_PDB_2019 0x14128be80
void Inventory3DManager::StoreModelXRotation()
{
    if (LoadedModelsA.GetSize() > 0)
    {
        NiMatrix3 rot = LoadedModelsA.back().spModel->localRotate;
        float fx, fy, fz;
        rot.ToEulerAnglesZYX(fx, fy, fz);
        float fxInitial, fyInitial, fzInitial;
        InitialRotation.ToEulerAnglesZYX(fxInitial, fyInitial, fzInitial);
        fStoredXRotation = fx - fxInitial;
    }
}
}   // namespace f4m_14128be80

// @f4 0x14128c6d0
// Inventory3DManager::ClearModel   inventory3dmanager.cpp:1194
namespace f4m_14128c6e0 {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void Interface3D_Renderer_Offscreen_Clear3D(void* self);
extern "C" void Interface3D_Renderer_Offscreen_ClearLights(void* self);

struct Cls_14128c6e0 {
    uint8_t unk00[0xb0];
    void* ptr0b0;
    uint8_t unk0b8[0x08];
    uint8_t unk0c0[0x7c];
    uint8_t flag13c;
};

extern "C" void Inventory3DManager_ClearModel(Cls_14128c6e0* self)
{
    void* p = Interface3D_Renderer_GetByName(&self->unk0c0[0]);
    if (p != nullptr) {
        Interface3D_Renderer_Offscreen_Clear3D(p);
        Interface3D_Renderer_Offscreen_ClearLights(p);
        void* q = self->ptr0b0;
        self->flag13c = 0;
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            typedef void (*Fn)(void*, int, bool);
            Fn fn = reinterpret_cast<Fn>(vtbl[0x440 / 8]);
            fn(q, 0, true);
        }
    }
}
}   // namespace f4m_14128c6e0

// @f4 0x14128c740
// Inventory3DManager::QueueLoad3D   inventory3dmanager.cpp:1366
namespace f4m_14128c750 {
void BGSInventoryItem_ShareWith(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Inventory3DManager_QueueLoad3D(char* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    BGSInventoryItem_ShareWith(arg1, (arg0 + 0xC8));
    *reinterpret_cast<uint32_t*>((arg0 + 0xD8)) = arg2;
    if (arg3 != 0) {
        *reinterpret_cast<char**>((arg0 + 0xE0)) = arg3;
    } else {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>((arg0 + 0xE0)) = value2;
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x138)) = 1;
}
}   // namespace f4m_14128c750

// @f4 0x14128c7c0
// Inventory3DManager::GetBoundObj   inventory3dmanager.cpp:851
namespace f4m_14128c7d0 {
// src: PC_PDB_2019 0x14128c7d0
class BSString {
 public:
  char* pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

class TESForm;

class TESBoundObject {
 public:
  virtual ~TESBoundObject();
};

struct TESDescription {
  void Get(BSString* apOut, TESForm* apParent);
};

class Inventory3DManager;

class MemoryManager {
 public:
  void Deallocate(void* apMem, bool abAligned);

 protected:
  static void UpdateInitState(char* apBuf, unsigned* apFence);
  friend class Inventory3DManager;
};

class BGSMenuDisplayObject {
 public:
  static BGSMenuDisplayObject* GetFormAsMenuDisplayObject(TESForm* apForm);
  virtual void vfunc0();
  virtual void vfunc1();
  virtual void vfunc2();
  virtual void vfunc3();
  virtual void vfunc4();
  virtual void vfunc5();
  virtual void vfunc6();
  virtual TESBoundObject* GetBoundObject();
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class TESForm {
 public:
  virtual ~TESForm();
  void* SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

// Form subtype that carries a description and a linked bound object.
class TESFormWithDescription : public TESForm {
 public:
  void* fields_[(0xe8 - 0x20) / 8];
  TESDescription Description;
  void* more_[(0x188 - 0xe9) / 8];
  TESBoundObject* pLinkedObject;
};

class Inventory3DManager {
 public:
  TESBoundObject* GetBoundObj(TESForm* apItemBase) const;
};

TESBoundObject* Inventory3DManager::GetBoundObj(TESForm* apItemBase) const {
  unsigned type = apItemBase->cFormType;
  if (type == 0x19 || type == 0x7b || type == 0x15) {
    BGSMenuDisplayObject* obj = BGSMenuDisplayObject::GetFormAsMenuDisplayObject(apItemBase);
    if (obj)
      return obj->GetBoundObject();
    return 0;
  }
  if (type == 0x2b)
    return (TESBoundObject*)apItemBase;
  if (type == 0x1e) {
    TESFormWithDescription* item = (TESFormWithDescription*)apItemBase;
    TESBoundObject* result = (TESBoundObject*)apItemBase;
    BSString text = {0, 0, 0};
    item->Description.Get(&text, 0);
    char* data = text.pString;
    unsigned len = text.sLen == 0xFFFF ? (unsigned)strlen(data) : text.sLen;
    if (len == 0)
      result = item->pLinkedObject;
    if (data) {
      if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
      ((MemoryManager*)DAT_1438cc980)->Deallocate(data, false);
    }
    return result;
  }
  return (TESBoundObject*)apItemBase;
}
}   // namespace f4m_14128c7d0

// @f4 0x14128dae0
// Inventory3DManager::UpdateItemTransition   inventory3dmanager.cpp:1024
namespace f4m_14128daf0 {
extern "C" void LoadedInventoryModel_Update(void* self);

struct FUN_14128daf0_Struct {
    uint64_t unk00[6];
    void* unk30;
    uint64_t unk38;
    uint32_t unk40;
};

extern "C" void Inventory3DManager_UpdateItemTransition(FUN_14128daf0_Struct* self)
{
    uint32_t i = 0;
    if (self->unk40 > 0) {
        do {
            LoadedInventoryModel_Update(reinterpret_cast<uint8_t*>(self->unk30) + (static_cast<uint64_t>(i) * 0xA0));
            ++i;
        } while (i < self->unk40);
    }
}
}   // namespace f4m_14128daf0

// @f4 0x14128e110
// nsInventory3DManager::WorkshopMenuItemLoadTask::~WorkshopMenuItemLoadTask   inventory3dmanager.cpp:184
namespace f4m_14128e120 {
class TESObjectREFR;
class NiAVObject;

namespace nsInventory3DManager {
    class WorkshopMenuItemLoadTask;
}

typedef nsInventory3DManager::WorkshopMenuItemLoadTask WorkshopLoadTask;

extern const void* const DAT_142d28d58[];
extern const void* const DAT_142d28e10[];

uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* reference, uint32_t* handle);
void DeferredDeleter_Add(const uint32_t* handle);
void nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(WorkshopLoadTask* task);

// src: RTTI (WorkshopMenuItemLoadTask) and the reference cleanup before base destruction.
void DestroyWorkshopMenuItemLoadTask(WorkshopLoadTask* task)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(task);
    *reinterpret_cast<const void* const**>(storage) = DAT_142d28d58;
    *reinterpret_cast<const void* const**>(storage + 0x60) = DAT_142d28e10;
    TESObjectREFR*& preview = *reinterpret_cast<TESObjectREFR**>(storage + 0xe0);

    if (preview) {
        typedef void (*Set3D)(TESObjectREFR*, NiAVObject*, bool);
        Set3D* dispatch = *reinterpret_cast<Set3D**>(preview);
        dispatch[136](preview, nullptr, true);

        uint32_t handle;
        DeferredDeleter_Add(TESObjectREFR_GetHandle(preview, &handle));
    }
    nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(task);
}
}   // namespace f4m_14128e120

// @f4 0x14128e490
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::QueueMaterialSwap   inventory3dmanager.cpp:1647
namespace f4m_14128e4a0 {
void BSTScatterTableBase_ForEachImpl_2(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_QueueMaterialSwap(uint64_t p0, char* p1)
{
    uint64_t l30;
    l30 = p0;
    BSTScatterTableBase_ForEachImpl_2((p1 + 0x28), &l30);
}
}   // namespace f4m_14128e4a0

// @f4 0x14128ec50
// <lambda_e8e2c18fc34949482e59d0caae4d60e5>::operator()   inventory3dmanager.cpp:139
namespace f4m_14128ec60 {
// lambda_e8e2c18f_op_call: 317 bytes.
// Real name (PC_PDB_2019): <lambda_e8e2c18fc34949482e59d0caae4d60e5>::operator()
// Original source file: Game/Interface/Inventory3DManager.cpp
// Tag it: // src: PC_PDB_2019 0x14128ec60
// Read it with `python3 f4check.py --disasm 0x14128ec60` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

struct NiRTTI {
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

extern const NiRTTI NiBillboardNode_ms_RTTI;

class NiNode;
class NiSwitchNode;
class NiFadeNode;
class BSFadeNode;
class BSTriShape;
class BSLightingShaderProperty;
class NiGeometry;
class NiParticleSystem;
class NiParticles;
class NiLight;
class BSLines;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() = 0;

    volatile long m_uiRefCount;
    unsigned int m_padding;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const = 0;
    virtual const NiNode* IsNode() const = 0;
    virtual NiNode* IsNode() = 0;
    virtual const NiSwitchNode* IsSwitchNode() const = 0;
    virtual NiSwitchNode* IsSwitchNode() = 0;
    virtual const NiFadeNode* IsFadeNode() const = 0;
    virtual NiFadeNode* IsFadeNode() = 0;
    virtual const BSFadeNode* IsBSFadeNode() const = 0;
    virtual BSFadeNode* IsBSFadeNode() = 0;
    virtual const BSTriShape* IsBSTriShape() const = 0;
    virtual BSTriShape* IsBSTriShape() = 0;
    virtual const BSLightingShaderProperty* IsLightingShaderProperty() const = 0;
    virtual BSLightingShaderProperty* IsLightingShaderProperty() = 0;
    virtual const NiGeometry* IsGeometry() const = 0;
    virtual NiGeometry* IsGeometry() = 0;
    virtual NiParticles* IsParticlesGeom() = 0;
    virtual NiParticleSystem* IsParticleSystem() = 0;
    virtual BSLines* IsLinesGeom() = 0;
    virtual NiLight* IsLight() = 0;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

struct NiTransform {
    float rotation[12];
    float scale;
    float translation[3];
};

struct NiBound {
    float center[3];
    float radius;
};

template <class T, class Owner>
struct NiTFlags {
    unsigned __int64 m_flags;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

const char* BSstristr(const char* apString1, const char* apString2);

enum BSVisitControl {
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};

struct CalcWorldBoundVisitor;
BSVisitControl lambda_e8e2c18f_op_call(CalcWorldBoundVisitor* visitor, NiAVObject* apObj);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
public:
    Key key;
    Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void* pHeap;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key, class Value, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int BucketCount>
struct BSTScatterTableTraits {
public:
    typedef Key key_type;
    typedef Value value_type;
    typedef Storage<Key, Value> storage_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
public:
    BSTScatterTableEntry* pNext;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::storage_type storage_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
    };

    template <class PreviousValueHandler>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue,
               const key_type& aKey, const value_type& aValue,
               PreviousValueHandler& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
struct BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>,
      public BSTScatterTableScrapAllocator<typename Traits::entry_type> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::storage_type storage_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* pTable;

private:
    friend BSVisitControl lambda_e8e2c18f_op_call(CalcWorldBoundVisitor* visitor, NiAVObject* apObj);
    void Rehash();
};

typedef NiPointer<NiAVObject> InventoryKey;
typedef NiNode* InventoryValue;
typedef BSTScatterTableDefaultHashPolicy<InventoryKey> InventoryHashPolicy;
typedef BSTScatterTableEntry<InventoryKey, InventoryValue, BSTScatterTableDefaultKVStorage> InventoryEntry;
typedef BSTScatterTableScrapAllocator<InventoryEntry> InventoryAllocator;
typedef BSTScatterTableTraits<InventoryKey, InventoryValue, BSTScatterTableDefaultKVStorage,
                              InventoryHashPolicy, InventoryAllocator, 8> InventoryTraits;
typedef BSTScatterTableKernel<InventoryTraits> InventoryTableKernel;
typedef BSTScatterTableBase<InventoryTraits> InventoryTable;
typedef InventoryTableKernel::NoOpPreviousValueFunctor InventoryPreviousValueHandler;

struct InventoryTableCapture {
    void* m_context;
    InventoryTable m_table;
};

struct CalcWorldBoundVisitor {
    InventoryTableCapture* m_data;
};

// src: PC_PDB_2019 0x14128ec60
BSVisitControl lambda_e8e2c18f_op_call(CalcWorldBoundVisitor* visitor, NiAVObject* apObj)
{
    if (!apObj->IsLight() && !apObj->IsParticleSystem()) {
        const NiRTTI* rtti = apObj->GetRTTI();
        while (rtti) {
            if (rtti == &NiBillboardNode_ms_RTTI)
                goto addToTable;
            rtti = rtti->m_pkBaseRTTI;
        }
        if (!BSstristr(apObj->m_kName.QString(), "TritiumDot") &&
            !BSstristr(apObj->m_kName.QString(), "ScreenGlowEffect"))
            return kContinue;
    }

addToTable:
    NiNode* parent = apObj->m_pkParent;
    NiPointer<NiAVObject> key;
    key.m_pObject = apObj;
    _InterlockedIncrement(&apObj->m_uiRefCount);
    InventoryTable* table = &visitor->m_data->m_table;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(apObj), 0);
    const unsigned int hash = crc;
    BSTScatterTableKernel<InventoryTraits>::NoOpPreviousValueFunctor handler;
    while (!table->SetAt(table->pTable, hash, key, parent, handler))
        table->Rehash();
    if (_InterlockedDecrement(&apObj->m_uiRefCount) == 0)
        apObj->DeleteThis();
    return kContinue;
}
}   // namespace f4m_14128ec60

// @f4 0x14128eda0
// <lambda_fd0cb86589421f0c4c21dfa626d01907>::operator()   inventory3dmanager.cpp:153
namespace f4m_14128edb0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_fd0cb865_op_call(void* p0, char* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    char* v2 = *reinterpret_cast<char**>(p1);
    (*reinterpret_cast<void (***)(char*, char*)>(p2))[61](p2, v2);
    return 1;
}
}   // namespace f4m_14128edb0

// @f4 0x14128edd0
// <lambda_fd0cb86589421f0c4c21dfa626d01907>::<helper_func_cdecl>   inventory3dmanager.cpp:156
namespace f4m_14128ede0 {
struct ApplyArgument;

// Object receiving the argument through virtual slot 61.
class ApplyTarget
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
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Apply(ApplyArgument* argument);
};

// Visitor that applies its stored argument to every target.
struct ApplyVisitor
{
    ApplyArgument* argument;

    int lambda_fd0cb865(ApplyTarget* target);
};

// Applies the argument to the target and continues the visit.
int ApplyVisitor::lambda_fd0cb865(ApplyTarget* target)
{
    target->Apply(argument);
    return 1;
}
}   // namespace f4m_14128ede0

// @f4 0x14128ee10
// <lambda_97904d572f6f0e594c6ad0ea522dd0f8>::operator()   inventory3dmanager.cpp:164
namespace f4m_14128ee20 {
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
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(void* value, bool flag);
};

int lambda_97904d57_op_call(void* context, void* const& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128ee20

// @f4 0x14128ee40
// <lambda_97904d572f6f0e594c6ad0ea522dd0f8>::<helper_func_cdecl>   inventory3dmanager.cpp:167
namespace f4m_14128ee50 {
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
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(uint64_t value, bool flag);
};

int lambda_97904d57(const uint64_t& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128ee50

// @f4 0x14128eef0
// <lambda_925c7cc0e9390f99f4bbd579dc6ed1ff>::operator()   inventory3dmanager.cpp:456
namespace f4m_14128ef00 {
// src: PC_PDB_2019 0x14128ef00
// Inventory3DManager lambda (Game/Interface/Inventory3DManager.cpp): folds the name of each attached mod into a
// running hash, using the standard library's string hash.

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game routes the global heap operators to its own heap.  src: PC_PDB_2019
inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// src: modding community (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitializeData(void* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent);
    virtual void CopyComponent(BaseFormComponent* apComponent, void* apOwner);
};

// src: modding community (TESFullName)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

// src: modding community (BGSMod::Attachment::Mod: TESForm, then TESFullName at +0x20)
class BGSModAttachmentMod
{
public:
    char formData[0x20];         // 00 (TESForm)
    TESFullName fullName;        // 20
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Reasoned: the lambda's captures (the running hash, by reference).
struct ModNameHashCaptures
{
    unsigned __int64& uiHash;
};

// src: PC_PDB_2019 0x14128ef00 (<lambda>::operator())
BSContainer::ForEachResult lambda_925c7cc0_op_call(const ModNameHashCaptures* apCaptures, const BGSModAttachmentMod* apMod)
{
    std::string name(apMod->fullName.GetFullName());
    apCaptures->uiHash += std::hash<std::string>()(name);
    return BSContainer::kContinue;
}
}   // namespace f4m_14128ef00

// @f4 0x14128f010
// <lambda_c6c95ac01bfcc639813a859319cf0d92>::operator()   inventory3dmanager.cpp:604
namespace f4m_14128f020 {
// A runtime type information node; the base-type chain hangs off it.  // src: PDB 1.10.155
struct NiRTTI {
    const char* m_pcName;       // 0x00
    const NiRTTI* m_pkBaseRTTI; // 0x08
};

// An interned string holding an object's name.  // src: PDB 1.10.155
struct BSFixedString {
    const char* m_pcData; // 0x00
};

struct NiTimeController;
struct NiNode;
struct NiAVObject;

// A scene-graph object: reference count at 0x08, name at 0x10, parent node at 0x28.  // src: PDB 1.10.155
struct NiAVObject {
    void** m_pVtbl;                    // 0x00  ReleaseRef, DeleteThis, ...
    volatile long m_uiRefCount;        // 0x08
    int m_iPad0C;                      // 0x0C
    BSFixedString m_kName;             // 0x10
    NiTimeController* m_pkControllers; // 0x18
    void* pExtra;                      // 0x20
    NiNode* m_pkParent;                // 0x28
};

// One slot of the scatter table: the key, its value and the next slot in its chain.  // src: PDB 1.10.155
struct ScatterTableEntry {
    NiAVObject* m_pkKey;         // 0x00
    NiNode* m_pkValue;           // 0x08
    ScatterTableEntry* m_pkNext; // 0x10
};

// A map from scene-graph objects to their parent node.  // src: PDB 1.10.155
struct SceneGraphMap {
    unsigned int m_uiUnused00;         // 0x00
    unsigned int m_uiSize;             // 0x04
    unsigned int m_uiFree;             // 0x08
    unsigned int m_uiLastFree;         // 0x0C
    ScatterTableEntry* m_pkTerminator; // 0x10
    void* m_pScrapAllocator;           // 0x18
    ScatterTableEntry* m_pkTable;      // 0x20
};

// The traversal state a visitor points at: a flag, then the map it fills.  // src: reasoned
struct SceneGraphCollector {
    bool m_bFlag;         // 0x00
    char m_pad01[7];      // 0x01
    SceneGraphMap m_kMap; // 0x08
};

// The visitor handed to the scene-graph walk.  // src: reasoned
struct SceneGraphVisitor {
    SceneGraphCollector* m_pCollector; // 0x00
};

// The insert's previous-value functor when no previous value is wanted.  // src: PDB 1.10.155
struct NoOpPreviousValueFunctor {
};

// src: PDB 1.10.155
template <class T>
struct NiPointer {
    T* m_pObject; // 0x00
};

extern const char DAT_142d898b0[];    // "TritiumDot"
extern const char DAT_142d898c0[];    // "ScreenGlowEffect"
extern unsigned char NiBillboardNode_ms_RTTI[]; // NiBillboardNode::ms_RTTI

extern const char* BSFixedString_QString(BSFixedString* apString);                      // BSFixedString::QString
extern const char* BSstristr_f(const char* apString, const char* apSubstring); // BSstristr
extern void BSCRC32_GenerateCRC(unsigned int* apuiCRC, __int64 ullData, __int64 ullCRC); // BSCRC32::GenerateCRC
extern bool BSTScatterTableKernel_SetAt(SceneGraphMap* apMap, ScatterTableEntry* apTable, unsigned int auiHash,
    NiPointer<NiAVObject>* apKey, NiNode** apValue,
    NoOpPreviousValueFunctor* apFunctor); // SetAt
extern void BSTScatterTableBase_Rehash(SceneGraphMap* apMap); // Rehash

// Records one walked scene-graph object in the map, under the names that mark it as a display glow.
__int64 __fastcall lambda_c6c95ac0_op_call(SceneGraphVisitor* apVisitor, NiAVObject* apObject)
{
    unsigned int aiCRC;
    char cPrevious;
    NiNode* aValue;
    NiPointer<NiAVObject> aKey;

    if (((void* (__fastcall*)(NiAVObject*))(*(void***)apObject)[0xA0 / 8])(apObject) == nullptr
        && ((void* (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x90 / 8])(apObject) == nullptr) {
        const NiRTTI* pRTTI =
            ((const NiRTTI* (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x10 / 8])(apObject);
        for (; pRTTI != nullptr; pRTTI = pRTTI->m_pkBaseRTTI) {
            if (pRTTI == (const NiRTTI*)NiBillboardNode_ms_RTTI)
                goto add_entry;
        }
        if (BSstristr_f(BSFixedString_QString(&apObject->m_kName), DAT_142d898b0) == nullptr
            && BSstristr_f(BSFixedString_QString(&apObject->m_kName), DAT_142d898c0) == nullptr)
            return 0;
    }

add_entry:
    aKey.m_pObject = apObject;
    aValue = apObject->m_pkParent;
    _InterlockedIncrement(&apObject->m_uiRefCount);

    SceneGraphMap* pMap = &apVisitor->m_pCollector->m_kMap;
    BSCRC32_GenerateCRC(&aiCRC, (__int64)apObject, 0);
    unsigned int uiHash = aiCRC;
    while (!BSTScatterTableKernel_SetAt(pMap, pMap->m_pkTable, uiHash, &aKey, &aValue,
        (NoOpPreviousValueFunctor*)&cPrevious))
        BSTScatterTableBase_Rehash(pMap);

    if (_InterlockedDecrement(&apObject->m_uiRefCount) == 0)
        ((void (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x08 / 8])(apObject);

    return 0;
}
}   // namespace f4m_14128f020

// @f4 0x14128f160
// <lambda_e25afecedd969c1b8f2e3d031e17bb4f>::operator()   inventory3dmanager.cpp:615
namespace f4m_14128f170 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e25afece_op_call(void* p0, char* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    char* v2 = *reinterpret_cast<char**>(p1);
    (*reinterpret_cast<void (***)(char*, char*)>(p2))[61](p2, v2);
    return 1;
}
}   // namespace f4m_14128f170

// @f4 0x14128f190
// <lambda_e25afecedd969c1b8f2e3d031e17bb4f>::<helper_func_cdecl>   inventory3dmanager.cpp:618
namespace f4m_14128f1a0 {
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
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8(void* value);
};

int lambda_e25afece(void* const& source, Object* object)
{
    object->unknown1e8(source);
    return 1;
}
}   // namespace f4m_14128f1a0

// @f4 0x14128f7e0
// <lambda_919549973bbdb108e758dc638fe86b60>::operator()   inventory3dmanager.cpp:673
namespace f4m_14128f7f0 {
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
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(void* value, bool flag);
};

int lambda_91954997_op_call(void* context, void* const& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128f7f0

// @f4 0x14128f810
// <lambda_919549973bbdb108e758dc638fe86b60>::<helper_func_cdecl>   inventory3dmanager.cpp:676
namespace f4m_14128f820 {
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
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(uint64_t value, bool flag);
};

int lambda_91954997(const uint64_t& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128f820

// @f4 0x14128fb50
// <lambda_130e467df80e78c6bfc81450b6f7790f>::operator()   inventory3dmanager.cpp:1425
namespace f4m_14128fb60 {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" uint8_t Inventory3DManager_AllRenderingDisabled;

struct Cls_14128fb60 {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int lambda_130e467d_op_call(void* self, Cls_14128fb60* obj)
{
    void* result = Interface3D_Renderer_GetByName(&obj->unkC0);
    if (result != nullptr) {
        uint8_t cl;
        if (Inventory3DManager_AllRenderingDisabled != 0 || obj->f0fc - obj->f100 != 0) {
            cl = 0;
        } else {
            cl = 1;
        }
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x4d) = cl;
    }
    return 1;
}
}   // namespace f4m_14128fb60

// @f4 0x14128fbb0
// <lambda_130e467df80e78c6bfc81450b6f7790f>::<helper_func_cdecl>   inventory3dmanager.cpp:1428
namespace f4m_14128fbc0 {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" uint8_t Inventory3DManager_AllRenderingDisabled;

struct Cls_14128fbc0 {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int lambda_130e467d(Cls_14128fbc0* self)
{
    uint8_t* result = static_cast<uint8_t*>(Interface3D_Renderer_GetByName(&self->unkC0));
    if (result != nullptr) {
        uint8_t flag;
        if (Inventory3DManager_AllRenderingDisabled != 0 || self->f0fc - self->f100 != 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        result[0x4d] = flag;
    }
    return 1;
}
}   // namespace f4m_14128fbc0

// @f4 0x14128fc40
// <lambda_69226b114831f2cebe8c706cf29b816b>::operator()   inventory3dmanager.cpp:1605
namespace f4m_14128fc50 {
// src: PC_PDB_2019 0x14128fc50 (a lambda's operator())
// Queues the first-person model of a form: folds the FNV-1a hash of the form's model name into the queued file's
// checksum, then requests "<model>_1.nif" (falling back to the third-person model) and adds the handle to the queue.

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* manager, int32_t* state);              // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);  // MemoryManager::Deallocate

inline void MemoryManagerFree(void* memory) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// std::string as laid out by VC++ 2012, released through the game's memory manager.
struct ModelNameString {
    union {
        char buffer[16];
        char* pointer;
    };
    size_t size;      // 10
    size_t capacity;  // 18

    ModelNameString() {
        capacity = 15;
        size = 0;
        buffer[0] = 0;
    }

    void Release() {
        if (capacity >= 16) {
            MemoryManagerFree(pointer);
        }
    }

    const char* Data() const { return capacity >= 16 ? pointer : buffer; }
};

ModelNameString* std_basic_string_assign(ModelNameString* text, const char* value, size_t length);  // basic_string::assign

BSFixedString* BSFixedString_ctor(BSFixedString* text);  // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* text);            // BSFixedString::~BSFixedString

struct TESModel;

struct TESModelVtbl {
    void* unknownSlots[7];
    const char* (*GetModel)(TESModel* model);  // 38
};

// Constructed and destroyed explicitly through the game's TESModel constructor and destructor.
struct TESModel {
    TESModelVtbl* vtable;      // 00
    uint8_t unknown08[0x28];
};

void TESModel_ctor(TESModel* model);                    // TESModel::TESModel
void TESModel_dtor(TESModel* model);                    // TESModel::~TESModel
void TESModel_SetModel(TESModel* model, const char* name);  // TESModel::SetModel

class TESModelSource {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual const char* GetModelName();  // 40
};

class TESForm {
public:
    uint8_t unknown00[0x20];
    TESModelSource modelSource;  // 20
    uint8_t unknown28[0x20];
    TESModel model;              // 48
};

struct ModelHandle {
    void* entry;
};

struct ModelRequestArgs {
    uint8_t unknown00[0x8];
    uint8_t flags;  // 08
};

class QueuedModelFile {
public:
    uint8_t unknown00[0xb8];
    uint64_t nameChecksum;  // b8
};

int TESModelDB_Request(TESModel* model, ModelHandle& handle, QueuedModelFile* file, const ModelRequestArgs& args);  // TESModelDB::Request
void BSQueuedResourceCollection_Add(QueuedModelFile* collection, ModelHandle& handle, bool queued, BSFixedString& name);       // BSQueuedResourceCollection::Add
int BSsprintf(char* buffer, size_t size, const char* format, ...);                                        // FormatTextBuffer
char* BSstristr_2(char* text, const char* search);                                                         // BSstristr

inline uint64_t HashModelName(const char* text, size_t length) {
    uint64_t hash = 0xcbf29ce484222325ull;
    for (size_t index = 0; index < length; ++index) {
        hash = (hash ^ static_cast<uint8_t>(text[index])) * 0x100000001b3ull;
    }
    return hash;
}

struct QueueFirstPersonModel {
    QueuedModelFile* file;       // 00
    void* unused08;              // 08
    ModelRequestArgs* args;      // 10
    ModelHandle* handle;         // 18

    int lambda_69226b11_op_call(TESForm* form);
};

int QueueFirstPersonModel::lambda_69226b11_op_call(TESForm* form) {
    {
        const char* name = form->modelSource.GetModelName();
        ModelNameString modelName;
        std_basic_string_assign(&modelName, name, *name == 0 ? 0 : strlen(name));
        uint64_t hash = HashModelName(modelName.Data(), modelName.size);
        file->nameChecksum += (hash >> 32) ^ hash;
        modelName.Release();
    }

    TESModel firstPersonModModel;
    TESModel_ctor(&firstPersonModModel);
    char cmodelName[0x106];
    BSsprintf(cmodelName, sizeof(cmodelName), "%s", form->model.vtable->GetModel(&form->model));
    char* extension = BSstristr_2(cmodelName, ".nif");
    if (extension) {
        *extension = 0;
        strcat_s(cmodelName, sizeof(cmodelName), "_1.nif");
    }
    TESModel_SetModel(&firstPersonModModel, cmodelName);
    args->flags &= ~4;
    int error = TESModelDB_Request(&firstPersonModModel, *handle, file, *args);
    if (error != 0 && error != 6) {
        args->flags |= 4;
        error = TESModelDB_Request(&form->model, *handle, file, *args);
    }
    if (error == 0 || error == 6) {
        ModelHandle& queuedHandle = *handle;
        BSFixedString emptyName;
        BSQueuedResourceCollection_Add(file, queuedHandle, error == 6, *BSFixedString_ctor(&emptyName));
        BSFixedString_dtor(&emptyName);
    }
    TESModel_dtor(&firstPersonModModel);
    return 1;
}
}   // namespace f4m_14128fc50

// @f4 0x14128fe60
// <lambda_08ce46275c3600815fbdb3646e354da7>::operator()   inventory3dmanager.cpp:1648
namespace f4m_14128fe70 {
void BSTArray_Add(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_08ce4627_op_call(char* p0, void* p1, void* p2)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    BSTArray_Add((v1 + 0xB8), p2);
    return 1;
}
}   // namespace f4m_14128fe70

// @f4 0x141290020
// <lambda_ece5f08e6e15ed2c796bbb882f85132a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141290030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_4(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ece5f08e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_4((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141290030

// @f4 0x1412900a0
// <lambda_3fbd210b0816bb0d726e05a1ef23147e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412900b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3fbd210b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412900b0

// @f4 0x1412901c0
// <lambda_31a88824dbca5bd1f9dbf1cf2f76ea0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412901d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_31a88824_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412901d0

// @f4 0x1412901e0
// <lambda_31a88824dbca5bd1f9dbf1cf2f76ea0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412901f0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_31a88824(void* entry)
{
    BSResource_EntryDB_Force(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412901f0

// @f4 0x141290280
// <lambda_6f19b897713a509ecedffb263dc2b1ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141290290 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_6f19b897_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141290290

// @f4 0x1412902a0
// <lambda_6f19b897713a509ecedffb263dc2b1ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412902b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_6f19b897(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412902b0

// @f4 0x1412902f0
// <lambda_c0b9a22489f288d9472bb0b904afbc43>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141290300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c0b9a224_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141290300

// @f4 0x141290340
// <lambda_c0b9a22489f288d9472bb0b904afbc43>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141290350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c0b9a224(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141290350

// @f4 0x141290510
// <lambda_4a3d82799bb36c0ce28a813d5a64d09f>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_141290520 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_925c7cc0_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_925c7cc0_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_4a3d8279_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_4a3d8279_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_141290520

// @f4 0x141290590
// <lambda_1eff7c84ea34447bfeb8ee2f0bf6c17b>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1412905a0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_69226b11_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_69226b11_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_1eff7c84_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_1eff7c84_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1412905a0

// @f4 0x141290600
// GetCurrentRotationPositionFunctor<RotationPositionInfo>::operator()<RotationPositionInfo>   bstinterpolator.h:139
namespace f4m_141290610 {
// src: PC_PDB_2019 0x141290610
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};

class NiQuaternion
{
public:
    float w, x, y, z;
    void Slerp(float t, const NiQuaternion& p, const NiQuaternion& q);
};

struct RotationPositionInfo
{
    NiPoint3 kPosition;
    NiQuaternion kRotation;
};

template <class T> class GetCurrentRotationPositionFunctor
{
public:
    template <class U> void operator()(U& afCurrent, U afStart, U afFinish, float afPercent) const
    {
        afCurrent.kRotation.Slerp(afPercent, afStart.kRotation, afFinish.kRotation);
        afCurrent.kPosition = afStart.kPosition + (afFinish.kPosition - afStart.kPosition) * afPercent;
    }
};

template void GetCurrentRotationPositionFunctor<RotationPositionInfo>::operator()<RotationPositionInfo>(RotationPositionInfo&, RotationPositionInfo, RotationPositionInfo, float) const;
}   // namespace f4m_141290610

// @f4 0x141290fe0
// Find<LoadedInventoryModel,`anonymous namespace'::ModelSearchFunctor,BSTArrayHeapAllocator,TESBoundObject *>   bstarrayalg.h:197
namespace f4m_141290ff0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESBoundObject {
public:
    void* formComponent;
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};

struct LoadedInventoryModel {
    void* spItemBase;
    TESBoundObject* pModelObj;
    unsigned char modelAndInterpolation[120];
    void* pLightOffsetNode;
    unsigned __int64 ItemHash;
    void* pRenderCamera;
};

namespace {
class ModelSearchFunctor {
public:
    unsigned __int64 ItemHash;

    bool operator()(const LoadedInventoryModel& model, TESBoundObject* item) const {
        if (item->cFormType == 0x2b || item->cFormType == 0x1d ||
            (item->cFormType == 0x24 && item->TestFlag(14)) ||
            item->cFormType == 0x2c)
            return model.ItemHash == ItemHash;
        return model.pModelObj == item;
    }
};
}

template<class T, class Functor, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, const Functor&);

// src: PC_PDB_2019 0x141290ff0
template<>
unsigned Find<LoadedInventoryModel, ModelSearchFunctor, BSTArrayHeapAllocator, TESBoundObject*>(
    const BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>& arArray, TESBoundObject* const& arValue,
    unsigned aiStartIndex, const ModelSearchFunctor& arFunctor) {
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i) {
        if (arFunctor(static_cast<const LoadedInventoryModel*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_141290ff0

// @f4 0x1412910a0
// BSTSetBase<BSTSetTraits<Inventory3DManager *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_130e467df80e78c6bfc81450b6f7790f> >   bstset.h:102
namespace f4m_1412910b0 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1412910b0

// @f4 0x141291100
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_69226b114831f2cebe8c706cf29b816b> >   bgsobjectinstanceextra.h:175
namespace f4m_141291110 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_141291110

// @f4 0x141291130
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_925c7cc0e9390f99f4bbd579dc6ed1ff> >   bgsobjectinstanceextra.h:175
namespace f4m_141291140 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_141291140

// @f4 0x141291160
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_f1effe48eb3ecacce57c1eb6bd274f50> >   inventoryuseruiinterface.h:95
namespace f4m_141291170 {
class ExtraDataList;

// One inventory item: the object and its list of stacks.
class BGSInventoryItem {
public:
    // One stack of the item: a count and the stack's extra data.
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;     // 08
        Stack* pNextStack;       // 10
        ExtraDataList* pExtra;   // 18
        uint32_t uiCount;       // 20
        uint16_t usFlags;        // 24
    };

    void* pObject;       // 00
    Stack* pStackData;   // 08
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

namespace InventoryInterface {
struct Handle {
    uint32_t id;
};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

// A small array: the high bit of the capacity marks the in-place buffer.
template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t uiCapacity;   // 00
    union {
        T* pHeapData;
        T localData[N];
    };                     // 08
    uint32_t uiSize;       // 10

    const T* GetData() const { return (uiCapacity & 0x80000000) ? localData : pHeapData; }
    const T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }
    uint32_t size() const { return uiSize; }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;           // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 08

    template <class T>
    void ForEachEntryStack(const T& arFunctor) const;
};

// Keeps the first stack's extra data and sums the counts of the visited stacks.
struct StackTotals {
    ExtraDataList** ppExtra;
    uint16_t* pCount;

    void operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!*ppExtra) {
            *ppExtra = arStack.pExtra;
        }
        *pCount = static_cast<uint16_t>(*pCount + arStack.uiCount);
    }
};

// src: PC_PDB_2019 0x141291170
template <class T>
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const T& arFunctor) const
{
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(hInvHandle.id);
    if (pItem) {
        uint32_t uiIndex = 0;
        uint32_t uiStackIndex = 0;
        const BGSInventoryItem::Stack* pStack = pItem->pStackData;
        BSContainer::ForEachResult eResult;
        do {
            if (!pStack) {
                break;
            }
            eResult = BSContainer::Continue;
            if (usStackIndexA[uiIndex] == uiStackIndex) {
                arFunctor(*pStack);
                ++uiIndex;
                if (uiIndex == usStackIndexA.size()) {
                    eResult = BSContainer::Stop;
                }
            }
            pStack = pStack->pNextStack;
            ++uiStackIndex;
        } while (eResult == BSContainer::Continue);
    }
}

template void InventoryUserUIInterfaceEntry::ForEachEntryStack<StackTotals>(const StackTotals& arFunctor) const;
}   // namespace f4m_141291170

// @f4 0x141291310
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTScatterTableScrapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_141291320 {
struct _141291320_Obj {
    void (**vtbl)(...);
    void Call1d0(uint64_t key, bool flag) {
        reinterpret_cast<void (*)(_141291320_Obj*, uint64_t, bool)>(vtbl[0x1d0 / 8])(this, key, flag);
    }
};
struct _141291320_Entry {
    uint64_t key;
    _141291320_Obj* val;
    _141291320_Entry* next;
};

struct _141291320_Iter {
    _141291320_Entry* cur;
    _141291320_Entry* end;

    _141291320_Iter(_141291320_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141291320_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141291320_Entry* entries;

    _141291320_Iter Begin() const {
        return _141291320_Iter(entries, cap);
    }

    _141291320_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291320
void _141291320_TraverseEntries(_141291320_Table* table) {
    _141291320_Iter it = table->Begin();
    _141291320_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1d0(it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_141291320

// @f4 0x1412913b0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTScatterTableScrapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_1412913c0 {
struct _1412913c0_Obj {
    void (**vtbl)(...);
    void Call1d0(uint64_t key, bool flag) {
        reinterpret_cast<void (*)(_1412913c0_Obj*, uint64_t, bool)>(vtbl[0x1d0 / 8])(this, key, flag);
    }
};
struct _1412913c0_Entry {
    uint64_t key;
    _1412913c0_Obj* val;
    _1412913c0_Entry* next;
};

struct _1412913c0_Iter {
    _1412913c0_Entry* cur;
    _1412913c0_Entry* end;

    _1412913c0_Iter(_1412913c0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1412913c0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1412913c0_Entry* entries;

    _1412913c0_Iter Begin() const {
        return _1412913c0_Iter(entries, cap);
    }

    _1412913c0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1412913c0
void _1412913c0_TraverseEntries(_1412913c0_Table* table) {
    _1412913c0_Iter it = table->Begin();
    _1412913c0_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1d0(it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_1412913c0

// @f4 0x141291450
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTScatterTableScrapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_141291460 {
struct _141291460_Obj {
    void (**vtbl)(...);
    void Call1e8(uint64_t key) {
        reinterpret_cast<void (*)(_141291460_Obj*, uint64_t)>(vtbl[0x1e8 / 8])(this, key);
    }
};
struct _141291460_Entry {
    uint64_t key;
    _141291460_Obj* val;
    _141291460_Entry* next;
};

struct _141291460_Iter {
    _141291460_Entry* cur;
    _141291460_Entry* end;

    _141291460_Iter(_141291460_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141291460_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141291460_Entry* entries;

    _141291460_Iter Begin() const {
        return _141291460_Iter(entries, cap);
    }

    _141291460_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291460
void _141291460_TraverseEntries(_141291460_Table* table) {
    _141291460_Iter it = table->Begin();
    _141291460_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1e8(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141291460

// @f4 0x1412914f0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTScatterTableScrapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_141291500 {
struct _141291500_Obj {
    void (**vtbl)(...);
    void Call1e8(uint64_t key) {
        reinterpret_cast<void (*)(_141291500_Obj*, uint64_t)>(vtbl[0x1e8 / 8])(this, key);
    }
};
struct _141291500_Entry {
    uint64_t key;
    _141291500_Obj* val;
    _141291500_Entry* next;
};

struct _141291500_Iter {
    _141291500_Entry* cur;
    _141291500_Entry* end;

    _141291500_Iter(_141291500_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141291500_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141291500_Entry* entries;

    _141291500_Iter Begin() const {
        return _141291500_Iter(entries, cap);
    }

    _141291500_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141291500
void _141291500_TraverseEntries(_141291500_Table* table) {
    _141291500_Iter it = table->Begin();
    _141291500_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call1e8(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141291500

// @f4 0x141291590
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1505
namespace f4m_1412915a0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    struct SetForEachShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) { return (*pFunctor)(arKey); }
        F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


namespace Interface3D
{
    class Renderer
    {
    public:
        static Renderer* GetByName(const BSFixedString& arName);
        // src: reasoned names (only the flag at +0x4d is used here)
        char cRendererData[0x4d];
        bool bEnabled;
    };
}
// A global flag (unnamed in the symbol map).
extern bool Inventory3DManager_AllRenderingDisabled;

// src: reasoned names (only the renderer name at +0xc0 and the counts at +0xfc/+0x100 are used here)
class Inventory3DManager
{
public:
    char cManagerData[0xc0];
    BSFixedString sRendererName;
    char cItemData[0x34];
    unsigned int uiLoadedCount;
    unsigned int uiQueuedCount;

    // src: reasoned name
    unsigned int QPendingCount() const { return uiLoadedCount - uiQueuedCount; }
};

// The lambda passed to ForEach: enable each manager's renderer when nothing is pending.
struct UpdateRendererFunctor
{
    BSContainer::ForEachResult operator()(Inventory3DManager* apManager) const
    {
        Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(apManager->sRendererName);
        if (pRenderer)
        {
            bool bEnable;
            if (Inventory3DManager_AllRenderingDisabled || apManager->QPendingCount())
                bEnable = false;
            else
                bEnable = true;
            pRenderer->bEnabled = bEnable;
        }
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<Inventory3DManager*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > ManagerSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1412915a0
void BSTScatterTableBase_ForEachImpl(const ManagerSet::table_type* apTable, const ManagerSet::SetForEachConstShimFunctor<UpdateRendererFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1412915a0

// @f4 0x141291650
// BGSObjectInstanceExtra::ForEachMod<<lambda_015c529c2250e1604530df65f3587f83> >   bgsobjectinstanceextra.h:162
namespace f4m_141291660 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_141291660

// @f4 0x141291670
// BGSObjectInstanceExtra::ForEachMod<<lambda_42cf04e497e79856e71cd5db849ed67d> >   bgsobjectinstanceextra.h:162
namespace f4m_141291680 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_141291680

// @f4 0x141291690
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_1eff7c84ea34447bfeb8ee2f0bf6c17b> >   bgsobjectinstanceextra.h:144
namespace f4m_1412916a0 {
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
extern "C" uint32_t lambda_69226b11_op_call(void* context, void* record, uint8_t kind);

struct SubBlock {
    void* base;
    uint32_t offset;
};

struct OwnerBlock {
    uint8_t reserved[0x18];
    SubBlock* sub;
};

// BGSObjectInstanceExtra_ForEachModIndexData
void BGSObjectInstanceExtra_ForEachModIndexData(OwnerBlock* owner, void** out)
{
    SubBlock* sub = owner->sub;
    if (!sub)
        return;

    void* base = sub->base;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->offset;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint8_t* cur = entry + 4;
            uint32_t value = *(uint32_t*)entry;
            void* resolved = BGSObjectInstanceExtra_GetModFromID(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*out;
            if (cur[2] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint32_t flags = *(uint32_t*)((uint8_t*)resolved + 0x10);
                bool check = (flags >> 7) & 1;
                if (check)
                    goto next_item;
            }
            if (!lambda_69226b11_op_call(node[1], resolved, cur[0]))
                return;
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace f4m_1412916a0

// @f4 0x141291780
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_4a3d82799bb36c0ce28a813d5a64d09f> >   bgsobjectinstanceextra.h:144
namespace f4m_141291790 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_925c7cc0_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_2(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_925c7cc0_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_141291790

// @f4 0x141291b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::ProcessBusyHandles<<lambda_31a88824dbca5bd1f9dbf1cf2f76ea0c> >   bsqueuedresourcecollection.h:192
namespace f4m_141291b30 {
extern "C" void* DAT_1458d0800;
extern "C" void BSResource_EntryDB_Force(void* db, void* handle);

struct ResourceEntry_141291b30 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141291b30 {
    ResourceEntry_141291b30* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141291b30 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141291b30* heapData;
        uint8_t localStorage[0x20];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141291b30* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141291b30*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141291b30();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141291b30
uint32_t QueuedResourceList_141291b30::DrainPending_141291b30() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141291b30* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_Force(DAT_1458d0800, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141291b30

// @f4 0x141291c00
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::ProcessBusyHandles<<lambda_5e61238877ff27d86956925800881508> >   bsqueuedresourcecollection.h:192
namespace f4m_141291c10 {
struct ResourceEntry_141291c10 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_141291c10 {
    ResourceEntry_141291c10* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_141291c10 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_141291c10* pHeap;
        HandleEntry_141291c10 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_141291c10* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_141291c10 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apStreamer, ResourceEntry_141291c10* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_141291c10 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_141291c10 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_141291c10& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x141291c10
uint32_t BSQueuedResourceCollection_141291c10::ProcessBusyHandles(const RescheduleFunctor_141291c10& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_141291c10* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_141291c10* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_141291c10

// @f4 0x141291d20
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::ProcessBusyHandles<<lambda_713cfb1c8ed4c5d19280cb1e6da74ee5> >   bsqueuedresourcecollection.h:192
namespace f4m_141291d30 {
struct ResourceEntry_141291d30 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_141291d30 {
    ResourceEntry_141291d30* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_141291d30 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_141291d30* pHeap;
        HandleEntry_141291d30 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_141291d30* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_141291d30 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* apStreamer, ResourceEntry_141291d30* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_141291d30 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_141291d30 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_141291d30& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x141291d30
uint32_t BSQueuedResourceCollection_141291d30::ProcessBusyHandles(const RescheduleFunctor_141291d30& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_141291d30* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_141291d30* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_2(DAT_1458d0800 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_141291d30

// @f4 0x141291e40
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::ProcessBusyHandles<<lambda_b440dda124a064b32afe857dbe8faffa> >   bsqueuedresourcecollection.h:192
namespace f4m_141291e50 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t BSQueuedResourceCollection_ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* BSResource_Streamer_PopMatchingEntry(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::BSQueuedResourceCollection_ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_141291e50

// @f4 0x141292050
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::ProcessBusyHandles<<lambda_da6567698befeff705585a743638f6f4> >   bsqueuedresourcecollection.h:192
namespace f4m_141292060 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* DAT_1458cf070;
extern "C" void BSResource_EntryDB_Force_2(void* db, void* handle);

struct ResourceEntry_141291b30 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141291b30 {
    ResourceEntry_141291b30* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141291b30 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141291b30* heapData;
        uint8_t localStorage[0x20];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141291b30* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141291b30*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141292060();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141292060
uint32_t QueuedResourceList_141291b30::DrainPending_141292060() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141291b30* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_Force_2(DAT_1458cf070, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141292060

// @f4 0x1412921d0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::ProcessBusyHandles<<lambda_fc34540166e49001c22e147dca04823d> >   bsqueuedresourcecollection.h:192
namespace f4m_1412921e0 {
struct ResourceEntry_1412921e0 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_1412921e0 {
    ResourceEntry_1412921e0* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_1412921e0 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_1412921e0* pHeap;
        HandleEntry_1412921e0 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_1412921e0* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_1412921e0 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_3(void* apStreamer, ResourceEntry_1412921e0* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_1412921e0 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_1412921e0 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_1412921e0& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x1412921e0
uint32_t BSQueuedResourceCollection_1412921e0::ProcessBusyHandles(const RescheduleFunctor_1412921e0& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_1412921e0* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_1412921e0* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_3(DAT_1458cf070 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_1412921e0

// @f4 0x141292330
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:438
namespace f4m_141292340 {
struct ScatterEntry_141292340 {
    uint64_t key;
    ScatterEntry_141292340* next;

    ScatterEntry_141292340(const uint64_t& newKey, ScatterEntry_141292340* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141292340;
extern ScatterEntry_141292340* BSTScatterTableKernel_GetNewEntry(ScatterTable_141292340* table, ScatterEntry_141292340* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141292340 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141292340* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_141292340* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_141292340::InsertEntry(ScatterEntry_141292340* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_141292340* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141292340(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141292340* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141292340* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141292340* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141292340(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141292340), entry, sizeof(ScatterEntry_141292340));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141292340(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292340

// @f4 0x141292460
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_141292470 {
struct NiObj_141292470 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_141292470 {
    NiObj_141292470* ptr;
    NiPtr_141292470(const NiPtr_141292470& other) : ptr(other.ptr) {
        NiObj_141292470* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_141292470 {
    NiPtr_141292470 key;
    uint64_t value;
    ScatterEntry_141292470* next;
    ScatterEntry_141292470(const NiPtr_141292470& newKey, const uint64_t& newValue, ScatterEntry_141292470* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141292470;
extern ScatterEntry_141292470* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_141292470* table, ScatterEntry_141292470* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, NiObj_141292470* key, uint32_t seed);

struct ScatterTable_141292470 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141292470* sentinel;
    bool SetAt(ScatterEntry_141292470* entries, uint32_t hash, const NiPtr_141292470* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141292470
bool ScatterTable_141292470::SetAt(ScatterEntry_141292470* entries, uint32_t hash, const NiPtr_141292470* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141292470* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141292470(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141292470* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141292470* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141292470* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141292470(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141292470), entry, sizeof(ScatterEntry_141292470));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141292470(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292470

// @f4 0x141292600
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1058
namespace f4m_141292610 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141292610

// @f4 0x141292690
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTScatterTableScrapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_1412926a0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1412926a0

// @f4 0x141292720
// BSVisit::TraverseScenegraphAVObjects<<lambda_c6c95ac01bfcc639813a859319cf0d92> >   bsnodevisitation.h:431
namespace f4m_141292730 {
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

int lambda_c6c95ac0_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_c6c95ac0_op_call(visitor, node);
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
}   // namespace f4m_141292730

// @f4 0x1412927f0
// BSVisit::TraverseScenegraphAVObjects<<lambda_e8e2c18fc34949482e59d0caae4d60e5> >   bsnodevisitation.h:431
namespace f4m_141292800 {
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

int lambda_e8e2c18f_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_2(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_e8e2c18f_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292800

// @f4 0x1412928c0
// BSVisit::TraverseScenegraphGeometries<<lambda_cf5458241e0944715d5525956a776b14> >   bsnodevisitation.h:165
namespace f4m_1412928d0 {
struct Node_1412928d0;
struct Leaf_1412928d0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1412928d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1412928d0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1412928d0* AsLeaf();
};

struct Node_1412928d0 {
    uint8_t unk00[0x128];
    Object_1412928d0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_cf545824_op_call(void* visitor, Leaf_1412928d0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1412928d0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1412928d0* leaf = object->AsLeaf()) {
            result = lambda_cf545824_op_call(visitor, leaf);
        } else if (Node_1412928d0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1412928d0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412928d0

// @f4 0x141292f10
// BSTSmartPointer<TESForm,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::BSTSmartPointer<TESForm,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>   bstsmartpointer.h:116
namespace f4m_141292f20 {
extern "C" bool TESForm_IsCreated(void* obj);
extern "C" void BGSCreatedObjectManager_IncrementRef(void* mgr, void* obj);
extern "C" void* DAT_1458d0788;

extern "C" void** BSTSmartPointer_ctor(void** self, void* obj)
{
    *self = obj;
    if (obj != nullptr) {
        if (TESForm_IsCreated(obj)) {
            if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1A) == 0x30) {
                BGSCreatedObjectManager_IncrementRef(DAT_1458d0788, obj);
            }
        }
    }
    return self;
}
}   // namespace f4m_141292f20

// @f4 0x1412933f0
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::~BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141293400 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_4(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_141293400

// @f4 0x1412938e0
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask::~NewInventoryMenuItemMaterialSwapTextureLoadTask
namespace f4m_1412938f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    unsigned char m88; // +0x88
    uint8_t pad89[0x1f];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0xf];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x17];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};


void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object3*);
void BSTArrayHeapAllocator_dtor(Object3*);
void BSFixedString_dtor(void*);
void IEntryDB_PostFlushNotify_dtor(void*);
void QueuedFile_dtor(void*);

void nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(Object* apArg1)
{
    if (apArg1->md0 != 0)
    {
        Object2* value = apArg1->md0;
        long count0 = _InterlockedDecrement((long*)&apArg1->md0->m30);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    Object3* sub = (Object3*)&apArg1->mb8;
    void* value8 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value3 = sub->m0;
            int value4 = sub->m10;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value4;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x10;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value8 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSTArray_Clear_2(&apArg1->m88, 1);
    BSTArrayBase_dtor(&apArg1->ma8);
    IEntryDB_PostFlushNotify_dtor(&apArg1->m60);
    QueuedFile_dtor(apArg1);
}
}   // namespace f4m_1412938f0

// @f4 0x141293c60
// BSTSetBase<BSTSetTraits<Inventory3DManager *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_130e467df80e78c6bfc81450b6f7790f> >::operator()   bstset.h:155
namespace f4m_141293c70 {
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" uint8_t Inventory3DManager_AllRenderingDisabled;

struct Cls_141293c70 {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int BSTSetBase_SetForEachConstShimFunctor_op_call(void* self, void** arg)
{
    Cls_141293c70* obj = static_cast<Cls_141293c70*>(*arg);
    uint8_t* result = static_cast<uint8_t*>(Interface3D_Renderer_GetByName(&obj->unkC0));
    if (result != nullptr) {
        uint8_t cl;
        if (Inventory3DManager_AllRenderingDisabled != 0 || obj->f0fc - obj->f100 != 0) {
            cl = 0;
        } else {
            cl = 1;
        }
        result[0x4d] = cl;
    }
    return 1;
}
}   // namespace f4m_141293c70

// @f4 0x141293d80
// EaseInEaseOutInterpolator::operator()   bstinterpolator.h:67
namespace f4m_141293d90 {
float sinf_f(float);

float EaseInEaseOutInterpolator_op_call(uint8_t *self,float a1)
{
    float v1;
    float v2;

    v1 = sinf_f(a1 * 3.1415927f + 1.5707964f);
    v1 = (1.0f - v1) * 0.5f;
    if (v1 > 1.0f) {
        return 1.0f;
    }
    v2 = 0.0f;
    if (v1 >= 0.0f) {
        v2 = v1;
    }
    return v2;
}
}   // namespace f4m_141293d90

// @f4 0x141294c40
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141294c50 {
struct EntryArray
{
    void* data;
    void* allocator;
    uint32_t size;
};

void BSTArray_DestructItems(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(EntryArray* array);

void BSTArray_Clear_4(EntryArray* array, bool releaseStorage)
{
    if (array->data)
    {
        BSTArray_DestructItems(array, 0, array->size);
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }
}
}   // namespace f4m_141294c50

// @f4 0x141294fe0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_141294ff0 {
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry_1402e6b20 {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement_1402e6b20 {
    QueuedEntry_1402e6b20* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray_1402e6b20 {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement_1402e6b20* pHeap;
        char kLocal[sizeof(QueuedElement_1402e6b20)];
    };
};

struct BSQueuedResourceCollection_1402e6b20 {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray_1402e6b20 kElements;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int BSQueuedResourceCollection_DoGetBusyHandleCount(BSQueuedResourceCollection_1402e6b20* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement_1402e6b20* pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
        QueuedEntry_1402e6b20* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}
}   // namespace f4m_141294ff0

// @f4 0x141295080
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_141295090 {
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry_1402e6b20 {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement_1402e6b20 {
    QueuedEntry_1402e6b20* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray_1402e6b20 {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement_1402e6b20* pHeap;
        char kLocal[sizeof(QueuedElement_1402e6b20)];
    };
};

struct BSQueuedResourceCollection_1402e6b20 {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray_1402e6b20 kElements;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int BSQueuedResourceCollection_DoGetBusyHandleCount_2(BSQueuedResourceCollection_1402e6b20* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement_1402e6b20* pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
        QueuedEntry_1402e6b20* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}
}   // namespace f4m_141295090

// @f4 0x141295240
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::GenerateKey   bsqueuedresourcecollection.h:182
namespace f4m_141295250 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct {
        uint16_t sequence;
        uint16_t serialLow;
        uint16_t serialHigh;
        uint8_t type;
        uint8_t priority;
    } parts;
};

class QueuedFile {
protected:
    virtual void GenerateKey();
    QueueKey key;
};

class BSQueuedResourceCollectionBase : public QueuedFile {};
namespace BSResource { template <class Traits> class EntryDB; }
namespace BSMaterialDB { struct DBTraits; }

template <class Database, unsigned Capacity>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    virtual void GenerateKey();
};

// src: PC_PDB_2019 0x141295250
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) +
                ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141295250

// @f4 0x141295290
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::GenerateKey   bsqueuedresourcecollection.h:182
namespace f4m_1412952a0 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1412952a0
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1412952a0

// @f4 0x1412953d0
// BSTInterpolator<RotationPositionInfo,EaseInEaseOutInterpolator,GetCurrentRotationPositionFunctor>::GetInterpolationValue   bstinterpolator.inl:81
namespace f4m_1412953e0 {
extern uint64_t DAT_145b5b6d8;

struct RotationPositionInfo {
    float rotation[4];
    NiPoint3 position;
};
class GetCurrentRotationPositionFunctor {};
class EaseInEaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return (1.0f - sinf(fraction * pi + pi / 2)) * 0.5f;
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x1412953e0
template<>
float BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(DAT_145b5b6d8);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace f4m_1412953e0

// @f4 0x1412957e0
// BSTInterpolator<RotationPositionInfo,EaseInEaseOutInterpolator,GetCurrentRotationPositionFunctor>::QFinished   bstinterpolator.h:40
namespace f4m_1412957f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
};

unsigned int BSTInterpolator_QFinished(UnkObject* self) {
    return self->unk44;
}
}   // namespace f4m_1412957f0

// @f4 0x141295840
// nsInventory3DManager::NewInventoryMenuItemLoadTask::QModelHandles   inventory3dmanager.h:268
namespace f4m_141295850 {
struct Obj { char m_pad[1]; };
Obj* nsInventory3DManager_NewInventoryMenuItemLoadTask_QModelHandles(Obj* self) { return (Obj*)((char*)self + 0x88); }
}   // namespace f4m_141295850

// @f4 0x141295b20
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141295b30 {
extern void BSTArray_DestructItems(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSizeA0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0xa0);
    entries->size -= count;
}
}   // namespace f4m_141295b30

// @f4 0x141295d40
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:370
namespace f4m_141295d50 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141295d50

// @f4 0x141296280
// BSTInterpolator<RotationPositionInfo,EaseInEaseOutInterpolator,GetCurrentRotationPositionFunctor>::StartInterpolation   bstinterpolator.inl:39
namespace f4m_141296290 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141296290 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases and layouts of the stand-in types)

// appTimer.uiLastTime (src: PDB 1.10.155: the member uiLastTime, at +0x18, of the global BSTimer appTimer); the shared map names neither
extern unsigned __int64 DAT_145b5b6d8;

// src: PDB 1.10.155 (class, the constructor, the size, 0x1)
class EaseInEaseOutInterpolator
{
public:
    EaseInEaseOutInterpolator();
};

// src: PDB 1.10.155 (class template, the constructor, the size, 0x1)
template <class T>
class GetCurrentRotationPositionFunctor
{
public:
    GetCurrentRotationPositionFunctor();
};

// src: PDB 1.10.155 (class, the constructors, static members and members, the size, 0x10)
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion();

    static const NiQuaternion IDENTITY;
    static const NiQuaternion ZERO;
    static const float ms_fEpsilon;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (struct, members, the size, 0x1c)
struct RotationPositionInfo
{
    NiPoint3 Position;
    NiQuaternion Rotation;
};

// src: PDB 1.10.155 (class template and its instantiation, members, the size, 0x48)
template <class TValue, class TInterpolator, template <class> class TFunctor>
class BSTInterpolator
{
public:
    void StartInterpolation(TValue aStart, TValue aFinish, float afMilliseconds, float afStartPercent);
    void StartInterpolation(TInterpolator& aInterpFunc, TFunctor<TValue>& aCurrFunc, TValue aStart, TValue aFinish,
                            float afMilliseconds, float afStartPercent)
    {
        Interpolate = aInterpFunc;
        GetCurr = aCurrFunc;
        Start = aStart;
        Finish = aFinish;
        fStartTime = static_cast<float>(DAT_145b5b6d8) - afMilliseconds * afStartPercent;
        fDuration = afMilliseconds;
        bFinished = false;
    }

    TInterpolator Interpolate;  // 00
    TFunctor<TValue> GetCurr;   // 01
    TValue Start;               // 04
    TValue Finish;              // 20
    float fDuration;            // 3c
    float fStartTime;           // 40
    bool bFinished;             // 44
};

// src: PC_PDB_2019 0x141296290
template <>
void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor>::StartInterpolation(
    RotationPositionInfo aStart, RotationPositionInfo aFinish, float afMilliseconds, float afStartPercent)
{
    StartInterpolation(Interpolate, GetCurr, aStart, aFinish, afMilliseconds, afStartPercent);
}
}   // namespace f4m_141296290

// @f4 0x142ac9df0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac9e00 {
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
}   // namespace f4m_142ac9e00

// @f4 0x142ac9e20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac9e30 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac9e30

// @f4 0x142ac9e30
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ac9e40 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac9e40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac9e40

// @f4 0x142ac9f20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac9f30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac9f30

// @f4 0x142ac9f90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac9fa0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac9fa0

// @f4 0x142acb4b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142acb4c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142acb4c0

// @f4 0x142acb5b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142acb5c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142acb5c0

// @f4 0x142acb5d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142acb5e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142acb5e0

// @f4 0x142acb5f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142acb600 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adbdf4;
extern float DAT_145adbdf8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adbdf4 = fBS2HkScaleSC_f;
	DAT_145adbdf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142acb600

// @f4 0x142acb620
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acb630 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adbde4;
extern float DAT_145adbde8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adbde4 = fHk2BSScaleSC;
	DAT_145adbde8 = fHk2BSScaleSC;
}
}   // namespace f4m_142acb630

// @f4 0x142bf2580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf2590 {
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
void DestroyNiPtrArray_142bf2590() {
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
}   // namespace f4m_142bf2590

// @f4 0x142bf2610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf2620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf2620

// @f4 0x142bf2620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf2630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf2630

// @f4 0x142bf2630
// nsInventory3DManager::`dynamic atexit destructor for 'Active3DManagers''
namespace f4m_142bf2640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143807fc0;
void BSTScatterTableBase_dtor_2(void *object);

void nsInventory3DManager_destroy_Active3DManagers() { BSTScatterTableBase_dtor_2(&DAT_143807fc0); }
}   // namespace f4m_142bf2640
