#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x1401cea40
// FillUserNameGlobal   globalfunc.cpp:97
namespace f4m_1401cea50 {
extern "C" __declspec(dllimport) int GetUserNameA(char* name, unsigned long* length);
extern "C" __declspec(dllimport) int sprintf(char* buffer, const char* format, ...);

extern char userNameG[512];

struct UserIdentityCache
{
    void FillUserNameGlobal_f();
};

void UserIdentityCache::FillUserNameGlobal_f()
{
    unsigned long nameCapacity = sizeof(userNameG);
    if (GetUserNameA(userNameG, &nameCapacity))
    {
        char diagnostic[272];
        sprintf(diagnostic, "User Name: %s", userNameG);
    }
}
}   // namespace f4m_1401cea50

// @f4 0x1401cea90
// GetHighestPriority   globalfunc.cpp:123
namespace f4m_1401ceaa0 {
extern uint16_t NiInterpController_INVALID_INDEX;
extern uint8_t NiMultiTargetTransformController_ms_RTTI;

struct NiTimeController;

extern "C" NiTimeController* NiObjectNET_GetController(void* obj, const void* type);

struct NiAVObject
{
	uint8_t pad00[0x120];
};

struct PriorityEntry
{
	uint8_t pad00[0x1C];
	int8_t priority;
	uint8_t pad1D[0x2B];
};

struct PriorityController
{
	uint8_t pad00[0x48];
	PriorityEntry* entries;
	void** items;
	uint16_t count;
};

// src: PC_PDB_2019 0x1401ceaa0
int GetHighestPriority(NiAVObject* apRoot, NiAVObject* apObj)
{
	if (!apRoot || !apObj)
		return 0;

	PriorityController* controller = (PriorityController*)NiObjectNET_GetController(apRoot, &NiMultiTargetTransformController_ms_RTTI);
	if (!controller)
		return 0;

	int count = (uint16_t)controller->count;
	uint16_t index = 0;
	if (count <= 0)
		return 0;

	void** items = controller->items;
	do
	{
		if (items[index] == apObj)
		{
			if (index == NiInterpController_INVALID_INDEX)
				return 0;
			return controller->entries[index].priority;
		}
		++index;
	} while ((uint16_t)index < count);

	return 0;
}
}   // namespace f4m_1401ceaa0

// @f4 0x1401ceb10
// RemoveScabbard   globalfunc.cpp:146
namespace f4m_1401ceb20 {
// RemoveScabbard  // src: PDB 1.10.155

struct NiObject {
    void** vtable;
    unsigned int m_uiRefCount;
    char pad0[4];
    BSFixedString m_kName;  // 0x10
};

struct NiNode;

struct NiObjectVTable {
    char pad0[0x20];
    NiNode* (*IsNode_2)(NiObject* self);  // 0x20
};

struct NiChildArray {
    void* vftable;
    NiObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

struct NiNode {
    void** vtable;
    char pad0[0x118];
    NiChildArray m_kChildren;  // 0x120
};

struct NiNodeVTable {
    char pad0[0x1f8];
    void (*DetachChildAt_2)(NiNode* self, unsigned int index);  // 0x1f8
};

extern "C" const char* BSFixedString_QString(BSFixedString* self);  // BSFixedString::QString  src: PDB 1.10.155

extern "C" const char DAT_142c5e258[];  // "Scb"
extern "C" const char DAT_142c5e260[];  // "FadeNode "

extern "C" char RemoveScabbard_f(NiNode* apNode)
{
    NiNode* node = apNode;
    if (node != nullptr)
    {
    restart:
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
        {
            NiObject* child = node->m_kChildren.m_pBase[i];
            if (child == nullptr)
                continue;

            const char* name = BSFixedString_QString(&child->m_kName);
            if (name == nullptr)
                continue;

            if (_stricmp(name, DAT_142c5e258) == 0)
            {
                ((NiNodeVTable*)node->vtable)->DetachChildAt_2(node, i);
                return true;
            }
            if (_strnicmp(name, DAT_142c5e260, 9) == 0)
            {
                node = ((NiObjectVTable*)child->vtable)->IsNode_2(child);
                if (node != nullptr)
                    goto restart;
                break;
            }
        }
    }
    return false;
}
}   // namespace f4m_1401ceb20

// @f4 0x1401ced70
// TintScenegraph   globalfunc.cpp:528
namespace f4m_1401ced80 {
struct Object;
struct Arg;

// Captures by reference.  src: reasoned name
struct Pack {
    void** result;
    Arg* arg;
};

void BSVisit_TraverseScenegraphGeometries(Object* object, Pack* pack);

// Runs the worker with a cleared result slot.
void TintScenegraph_f(Object* object, Arg* arg)
{
    void* result = 0;
    Pack pack = { &result, arg };
    BSVisit_TraverseScenegraphGeometries(object, &pack);
}
}   // namespace f4m_1401ced80

// @f4 0x1401cedb0
// UnTintScenegraph   globalfunc.cpp:556
namespace f4m_1401cedc0 {
// UnTintScenegraph_f: starts a recursive walk of a scene object's tree (BSVisit_TraverseScenegraphGeometries_2) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int BSVisit_TraverseScenegraphGeometries_2(void* object, const WalkVisitor& visitor);   // the recursive walk

int UnTintScenegraph_f(void* object)
{
    return BSVisit_TraverseScenegraphGeometries_2(object, WalkVisitor());
}
}   // namespace f4m_1401cedc0

// @f4 0x1401cedd0
// GetTintColor   globalfunc.cpp:573
namespace f4m_1401cede0 {
uint64_t BSVisit_TraverseScenegraphGeometries_3(uint64_t, uint64_t);

bool GetTintColor_f(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg2;
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BSVisit_TraverseScenegraphGeometries_3(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return static_cast<uint32_t>(callResult1) == 1;
}
}   // namespace f4m_1401cede0

// @f4 0x1401cf320
// FindFirstNiCameraRecurse   globalfunc.cpp:1125
namespace f4m_1401cf330 {
class NiNode;
struct NiRTTI {const char* name;const NiRTTI* base;};
extern const NiRTTI NiCamera_ms_RTTI;
class NiAVObject;
struct NiObjectDispatch {
 void* earlier[2];const NiRTTI* (*GetRTTI)(const NiAVObject*);
 void* middle;NiNode* (*AsNode)(NiAVObject*);
};
class NiAVObject {
public:
 const NiObjectDispatch* dispatch;unsigned char objectState[280];
 const NiRTTI* GetRTTI()const{return dispatch->GetRTTI(this);}
 NiNode* IsNode(){return dispatch->AsNode(this);}
 bool IsKindOf(const NiRTTI* type)const {
  for(const NiRTTI* current=GetRTTI();current;current=current->base)if(current==type)return true;
  return false;
 }
};
template<class T>class NiTObjectArray {public:void* dispatch;T* data;unsigned short capacity,size;unsigned short effectiveSize,growBy;T GetAt(unsigned int i)const{return data[i];}};
class NiNode:public NiAVObject {public:NiTObjectArray<NiAVObject*> children;};
class NiCamera:public NiAVObject {};
template<class T>T* CameraCast(NiAVObject* object) {if(!object)return 0;return object->IsKindOf(&NiCamera_ms_RTTI)?static_cast<T*>(object):0;}
// src: PC_PDB_2019 0x1401cf330
NiCamera* FindFirstNiCameraRecurse(NiAVObject* apObject) {
 NiCamera* camera=CameraCast<NiCamera>(apObject);
 if(camera) return camera;
 NiNode* node=apObject->IsNode();
 if(node)for(unsigned int index=0;index<node->children.size&&!camera;++index) {
  NiAVObject* child=node->children.GetAt(index);
  if(child)camera=FindFirstNiCameraRecurse(child);
 }
 return camera;
}
}   // namespace f4m_1401cf330

// @f4 0x1401cf530
// BoundInFrustum   globalfunc.cpp:406
namespace f4m_1401cf540 {
class NiBound
{
public:
    float x;
    float y;
    float z;
    float radius;
};

class NiCamera;

extern uint32_t DAT_1458d5540;
extern uint8_t cullPlanes[96];
extern uint32_t DAT_1458d5530;
extern uint32_t DAT_1458d5534;
extern NiCamera* plastCamera;
extern void* DAT_145b5b6d8;
extern void* ilasttime;
extern __m128 DAT_142c49190;
extern float DAT_1458d54d0_planes[24];

void NiPlane_ctor(void* plane);
void NiFrustumPlanes_Set(void* planes, NiCamera const* camera);

// src: PC_PDB_2019 0x1401cf540
bool BoundInFrustum(NiBound const& aBound, NiCamera* apCamera)
{
    if (apCamera == 0)
        return false;

    uint32_t flags = DAT_1458d5540;
    if ((flags & 1) == 0)
    {
        DAT_1458d5540 = flags | 1;
        uint8_t* plane = cullPlanes;
        for (int i = 5; i >= 0; --i)
        {
            NiPlane_ctor(plane);
            plane += 0x10;
        }
        DAT_1458d5530 = 0x3f;
        DAT_1458d5534 = 0x3f;
    }

    if (plastCamera != apCamera || ilasttime != DAT_145b5b6d8)
    {
        NiFrustumPlanes_Set(cullPlanes, apCamera);
        plastCamera = apCamera;
        ilasttime = DAT_145b5b6d8;
    }

    float radius = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(aBound.radius), DAT_142c49190));
    float y = aBound.y;
    float x = aBound.x;
    float z = aBound.z;

    const float* p = DAT_1458d54d0_planes;
    for (uint32_t i = 0; i < 6; ++i)
    {
        float value = x * p[0] + y * p[1] + z * p[2] - p[3];
        if (!(value > radius))
            return false;
        p += 4;
    }
    return true;
}
}   // namespace f4m_1401cf540

// @f4 0x1401cf670
// PointInFrustum   globalfunc.cpp:473
namespace f4m_1401cf680 {
// src: modding community (NiBound: a sphere)
struct NiBound
{
    NiPoint3 center;
    float    radius;
};

bool BoundInFrustum_f(const NiBound* bound, void* object);

// Whether the sphere at the centre with the radius touches the object (false without an object).
bool PointInFrustum_f(const NiPoint3* center, void* object, float radius)
{
    if (!object)
        return false;
    NiBound bound;
    bound.center = *center;
    bound.radius = radius;
    return BoundInFrustum_f(&bound, object);
}
}   // namespace f4m_1401cf680

// @f4 0x1401cfb80
// CullChildMarkersOn3D   globalfunc.cpp:1405
namespace f4m_1401cfb90 {
struct Argument {
  unsigned char value;
  void *data;
};

void BSVisit_TraverseScenegraphAVObjects(void *object, Argument *argument);

void CullChildMarkersOn3D_f(void *object, unsigned char value) {
  Argument argument;
  argument.value = value;
  argument.data = nullptr;
  BSVisit_TraverseScenegraphAVObjects(object, &argument);
}
}   // namespace f4m_1401cfb90

// @f4 0x1401cfbd0
// <lambda_96f0f7ddbdcb9959d68be996219e1cb6>::operator()   globalfunc.cpp:531
namespace f4m_1401cfbe0 {
void* AllocateDefaultAlignedBytes(uint64_t size) throw();

struct RefCounted_1401cfbe0 {
    void** vtbl;
    long refCount;      // 0x08
};

struct SharedDataBlock {
    char pad00[0x10];
    RefCounted_1401cfbe0* type;     // 0x10
    char pad18[0x2c - 0x18];
    uint32_t values[4];                // 0x2c
};

struct Type_1401cfbe0 {
    char pad00[0x10];
    RefCounted_1401cfbe0* type;
};

struct SharedDataUser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual bool IsEnabled();         // 0x1d8
    char pad08[0x50 - 8];
    Type_1401cfbe0* typeRef;           // 0x50
};

struct Actor_1401cfbe0 {
    char pad00[0x138];
    SharedDataUser* user;   // 0x138
};

extern RefCounted_1401cfbe0* DAT_146541fb0;

SharedDataBlock* BSEffectShaderData_ctor(void* memory);
void SharedDataUser_SetBlock(SharedDataUser* user, SharedDataBlock* block);

struct Functor_1401cfbe0 {
    SharedDataBlock** block;    // 0x00
    uint32_t* values;              // 0x08

    int lambda_96f0f7dd_op_call(Actor_1401cfbe0* actor);
};

int Functor_1401cfbe0::lambda_96f0f7dd_op_call(Actor_1401cfbe0* actor)
{
    SharedDataUser* user = actor->user;
    if (user && user->IsEnabled()) {
        Type_1401cfbe0* typeRef = user->typeRef;
        if (!typeRef || typeRef->type == DAT_146541fb0) {
            if (!*block) {
                void* memory = AllocateDefaultAlignedBytes(0x88);
                *block = memory ? BSEffectShaderData_ctor(memory) : 0;
                const uint32_t* v = values;
                SharedDataBlock* b = *block;
                b->values[0] = v[0];
                b->values[1] = v[1];
                b->values[2] = v[2];
                b->values[3] = v[3];
                RefCounted_1401cfbe0* newType = DAT_146541fb0;
                SharedDataBlock* cur = *block;
                RefCounted_1401cfbe0* old = cur->type;
                if (old != newType) {
                    if (newType)
                        _InterlockedIncrement(&newType->refCount);
                    cur->type = newType;
                    if (old) {
                        if (_InterlockedDecrement(&old->refCount) == 0) {
                            typedef void (__fastcall *Fn)(void*);
                            (*(Fn**)old)[1](old);
                        }
                    }
                }
            }
            SharedDataUser_SetBlock(user, *block);
        }
    }
    return 0;
}
}   // namespace f4m_1401cfbe0

// @f4 0x1401cfcc0
// <lambda_986b34330bf1035c80f466d2f6fc3f7d>::operator()   globalfunc.cpp:558
namespace f4m_1401cfcd0 {
extern "C" void BSEffectShaderData_scalar_deleting_destructor(void* self, int32_t flag);
extern "C" void BSShaderProperty_ClearRenderPasses(void* self);
extern "C" void* DAT_146541fb0;

struct RefCounted_1401cfcd0 {
    volatile long refCount;
};

struct Sub_1401cfcd0 {
    uint64_t unk00;
    uint64_t unk08;
    void* typeInfo;
};

struct Obj_1401cfcd0 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Sub_1401cfcd0* unk50;
};

struct Container_1401cfcd0 {
    uint8_t unk00[0x138];
    Obj_1401cfcd0* unk138;
};

extern "C" int32_t lambda_986b3433_op_call(Container_1401cfcd0* self, Container_1401cfcd0* param_rdx)
{
    Obj_1401cfcd0* obj = param_rdx->unk138;
    if (obj == nullptr) {
        return 0;
    }
    uint8_t al = (reinterpret_cast<uint8_t (*)(void*)>(obj->vtable[0x1d8 / 8]))(obj);
    if (al == 0) {
        return 0;
    }
    Sub_1401cfcd0* sub = obj->unk50;
    if (sub == nullptr) {
        return 0;
    }
    if (sub->typeInfo != DAT_146541fb0) {
        return 0;
    }
    obj->unk2c = 0x7fffffff;
    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1401cfcd0*>(sub)->refCount) == 0) {
        Sub_1401cfcd0* sub2 = obj->unk50;
        if (sub2 != nullptr) {
            BSEffectShaderData_scalar_deleting_destructor(sub2, 1);
        }
    }
    obj->unk50 = nullptr;
    BSShaderProperty_ClearRenderPasses(obj);
    return 0;
}
}   // namespace f4m_1401cfcd0

// @f4 0x1401cfd40
// <lambda_986b34330bf1035c80f466d2f6fc3f7d>::<helper_func_cdecl>   globalfunc.cpp:565
namespace f4m_1401cfd50 {
extern void* DAT_146541fb0;

struct Shared_1401cfd50
{
    volatile long refCount;           // 0x00
    char pad04[0xc];
    void* type;                       // 0x10
};

void BSEffectShaderData_scalar_deleting_destructor(Shared_1401cfd50* p, uint32_t flags);

class Child_1401cfd50
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual bool Check();            // 0x1d8
    char pad08[0x2c - 8];
    int32_t value;                    // 0x2c
    char pad30[0x50 - 0x30];
    Shared_1401cfd50* shared;         // 0x50

    void BSShaderProperty_ClearRenderPasses();
};

class Owner_1401cfd50
{
public:
    char pad00[0x138];
    Child_1401cfd50* child;           // 0x138

    int lambda_986b3433();
};

int Owner_1401cfd50::lambda_986b3433()
{
    Child_1401cfd50* c = child;
    if (c && c->Check())
    {
        Shared_1401cfd50* s = c->shared;
        if (s && s->type == DAT_146541fb0)
        {
            c->value = 0x7fffffff;
            if (_InterlockedDecrement(&s->refCount) == 0)
            {
                if (c->shared)
                    BSEffectShaderData_scalar_deleting_destructor(c->shared, 1);
            }
            c->shared = 0;
            c->BSShaderProperty_ClearRenderPasses();
        }
    }
    return 0;
}
}   // namespace f4m_1401cfd50

// @f4 0x1401cfe60
// GetCollisionObjectIndex   globalfunc.cpp:603
namespace f4m_1401cfe70 {
// GetCollisionObjectIndex_f: no string or RTTI evidence identifies this routine, so it keeps
// its address as its name.  src: reasoned from the shape of the two call sites.

// A node in the intrusive chain returned by the holder's virtual accessor.
struct TypeDescriptor {
    void* reserved;
    TypeDescriptor* next;
};

extern "C" TypeDescriptor BSFadeNode_ms_RTTI;
extern "C" void* FixedStrings_strArrow;
extern "C" void* BSFixedString_QString(void* object);

// The polymorphic holder consulted through its third virtual slot.
struct TypeHolder {
    virtual void* first();
    virtual void* second();
    virtual TypeDescriptor* getTypeChain();
    char reserved[8];
    void* typeTag;
};

struct SourceObject {
    char reserved[0x10];
    TypeHolder* holder;
};

struct CallbackContext {
    char reserved0[0x10];
    uint32_t counter;
    char reserved14[4];
    void* watched;
    uint32_t snapshot;
    char reserved24[4];
    uint8_t flags;
};

void GetCollisionObjectIndex_f(SourceObject* source, CallbackContext* context)
{
    if (context->flags & 2) {
        TypeHolder* holder = source->holder;
        if (holder != nullptr) {
            TypeDescriptor* node = holder->getTypeChain();
            while (node != nullptr) {
                if (node == &BSFadeNode_ms_RTTI)
                    return;
                node = node->next;
            }
        }
    }

    if (context->flags & 4) {
        if (TypeHolder* holder = source->holder) {
            if (BSFixedString_QString(&holder->typeTag) != nullptr) {
                if (source->holder->typeTag == FixedStrings_strArrow)
                    return;
            }
        }
    }

    if (source == context->watched)
        context->snapshot = context->counter;
    ++context->counter;
}
}   // namespace f4m_1401cfe70

// @f4 0x1401cfef0
// GetCollisionObjectByIndex   globalfunc.cpp:656
namespace f4m_1401cff00 {
struct TypeNode
{
    void* reserved;
    TypeNode* next;
};

// The object a candidate belongs to.
struct OwnerObject
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual TypeNode* GetTypeChain();

    uint64_t reserved;
    uint64_t category;
};

struct Candidate
{
    uint64_t reserved0;
    uint64_t reserved1;
    OwnerObject* owner;

    void GetCollisionObjectByIndex_f(struct MatchQuery* query);
};

// A query that counts candidates and remembers the one at a target position.
struct MatchQuery
{
    uint8_t reserved0[0x10];
    uint32_t count;
    uint32_t reserved1;
    Candidate* match;
    uint32_t target;
    uint32_t reserved2;
    uint32_t flags;
};

extern TypeNode BSFadeNode_ms_RTTI;
extern uint64_t FixedStrings_strArrow;

void* BSFixedString_QString(void* object);

// Counts this candidate for the query unless the query's filters exclude it; stores it when it is at the target position.
void Candidate::GetCollisionObjectByIndex_f(MatchQuery* query)
{
    if (query->flags & 2)
    {
        if (owner)
        {
            for (TypeNode* node = owner->GetTypeChain(); node; node = node->next)
            {
                if (node == &BSFadeNode_ms_RTTI)
                {
                    return;
                }
            }
        }
    }
    if (query->flags & 4)
    {
        if (owner && BSFixedString_QString(&owner->category))
        {
            if (owner->category == FixedStrings_strArrow)
            {
                return;
            }
        }
    }
    uint32_t current = query->count;
    if (current == query->target)
    {
        query->match = this;
    }
    query->count = current + 1;
}
}   // namespace f4m_1401cff00

// @f4 0x1401d0520
// RecurseAndGetGeometryByIndexInSceneGraph   globalfunc.cpp:1042
namespace f4m_1401d0530 {
struct SceneNodeName {
    const char* text;
};

const char* BSFixedString_QString(SceneNodeName* name);

struct SceneNode;

struct SceneNodeChildren {
    char pad_00[0x128];
    SceneNode** children;
    char pad_130[2];
    uint16_t childCount;
};

struct SceneNode {
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual SceneNodeChildren* GetChildren();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void* GetShape();

    void* field_08;
    SceneNodeName name;
};

SceneNode* RecurseAndGetGeometryByIndexInSceneGraph_f(SceneNode* node, int* skipCount, bool matchDecal, bool matchBlock, bool matchSkinned)
{
    if (!node)
        return 0;
    if (node->GetShape()) {
        if (matchDecal) {
            if (!BSFixedString_QString(&node->name) || strncmp(BSFixedString_QString(&node->name), "Decal", 5) == 0)
                goto children;
        }
        if (matchSkinned) {
            if (!BSFixedString_QString(&node->name) || strncmp(BSFixedString_QString(&node->name), "Skinned Decal", 13) == 0)
                goto children;
        }
        if (matchBlock) {
            if (strncmp(BSFixedString_QString(&node->name), "Block (", 7) != 0)
                goto children;
        }
        if (*skipCount == 0)
            return node;
        --*skipCount;
    }
children:
    SceneNodeChildren* group = node->GetChildren();
    if (group) {
        for (unsigned i = 0; i < group->childCount; ++i) {
            SceneNode* child = group->children[i];
            SceneNode* found = RecurseAndGetGeometryByIndexInSceneGraph_f(child, skipCount, matchDecal, matchBlock, matchSkinned);
            if (found)
                return found;
        }
    }
    return 0;
}
}   // namespace f4m_1401d0530

// @f4 0x1401d06f0
// <lambda_fd467079604679cd9eea2070834c9966>::operator()   globalfunc.cpp:1496
namespace f4m_1401d0700 {
struct JsonValue1401d0700 {
    uint64_t data[24];
};

struct JsonReader1401d0700 {
    uint64_t data[24];
};

struct lambda_fd467079604679cd9eea2070834c9966 {
    bool* result;
    JsonValue1401d0700* value;

    void operator()(const char* apBuffer, uint64_t aLength);
};

extern "C" void Json_Reader_ctor(JsonReader1401d0700* reader);
extern "C" bool Json_Reader_parse(JsonReader1401d0700* reader, const char* begin, const char* end,
                              JsonValue1401d0700* value, bool collectComments);
extern "C" void Json_Reader_dtor(JsonReader1401d0700* reader);

// src: PC_PDB_2019 0x1401d0700
void lambda_fd467079604679cd9eea2070834c9966::operator()(const char* apBuffer, uint64_t aLength)
{
    JsonReader1401d0700 kreader;
    Json_Reader_ctor(&kreader);

    char* end = const_cast<char*>(apBuffer) + aLength;
    *end = '\0';
    while (true) {
        int ch = static_cast<int>(static_cast<int8_t>(end[-1]));
        --end;
        if ((ch - 0x5d) & static_cast<int>(0xffffffdfu)) {
            if (end != apBuffer)
                continue;
            break;
        }
        ++end;
        bool collectComments = false;
        bool parsed = Json_Reader_parse(&kreader, apBuffer, end, value, collectComments);
        *result = parsed;
        break;
    }

    Json_Reader_dtor(&kreader);
}
}   // namespace f4m_1401d0700

// @f4 0x1401d0c90
// BSVisit::TraverseScenegraphGeometries<<lambda_96f0f7ddbdcb9959d68be996219e1cb6> >   bsnodevisitation.h:165
namespace f4m_1401d0ca0 {
struct Node_1401d0ca0;
struct Leaf_1401d0ca0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401d0ca0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401d0ca0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401d0ca0* AsLeaf();
};

struct Node_1401d0ca0 {
    uint8_t unk00[0x128];
    Object_1401d0ca0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_96f0f7dd_op_call(void* visitor, Leaf_1401d0ca0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1401d0ca0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401d0ca0* leaf = object->AsLeaf()) {
            result = lambda_96f0f7dd_op_call(visitor, leaf);
        } else if (Node_1401d0ca0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401d0ca0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0ca0

// @f4 0x1401d0d50
// BSVisit::TraverseScenegraphGeometries<<lambda_986b34330bf1035c80f466d2f6fc3f7d> >   bsnodevisitation.h:165
namespace f4m_1401d0d60 {
struct Node_1401d0d60;
struct Leaf_1401d0d60;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401d0d60 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401d0d60* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401d0d60* AsLeaf();
};

struct Node_1401d0d60 {
    uint8_t unk00[0x128];
    Object_1401d0d60** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_986b3433_op_call(void* visitor, Leaf_1401d0d60* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1401d0d60* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401d0d60* leaf = object->AsLeaf()) {
            result = lambda_986b3433_op_call(visitor, leaf);
        } else if (Node_1401d0d60* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401d0d60* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0d60

// @f4 0x1401d0e10
// BSVisit::TraverseScenegraphGeometries<<lambda_f103ab6d87544d8313f617a8c19c2842> >   bsnodevisitation.h:165
namespace f4m_1401d0e20 {
struct Node_1401d0e20;
struct Leaf_1401d0e20;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401d0e20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401d0e20* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401d0e20* AsLeaf();
};

struct Node_1401d0e20 {
    uint8_t unk00[0x128];
    Object_1401d0e20** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_f103ab6d_op_call(void* visitor, Leaf_1401d0e20* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_3(Object_1401d0e20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401d0e20* leaf = object->AsLeaf()) {
            result = lambda_f103ab6d_op_call(visitor, leaf);
        } else if (Node_1401d0e20* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401d0e20* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0e20

// @f4 0x1401d10b0
// BSEffectShaderData::BSEffectShaderData   bseffectshaderdata.h:70
namespace f4m_1401d10c0 {
// src: PC_PDB_2019 0x1401d10c0 (declaration types; members are read and written at byte offsets)

uint64_t BSEffectShaderData_ctor(uint8_t* a0)
{
    *(uint32_t*)(a0) = 0;
    *(uint64_t*)(a0 + 0x8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    ((uint64_t*)(a0 + 0x28))[0] = (uint64_t)3;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x5c) = 0;
    *(uint32_t*)(a0 + 0x80) = 0;
    *(uint32_t*)(a0 + 0x4c) = 0x3f800000;
    *(uint32_t*)(a0 + 0x50) = 0x3f800000;
    *(uint64_t*)(a0 + 0x54) = (uint64_t)0x3f800000;
    *(uint32_t*)(a0 + 0x60) = 0x3f800000;
    *(uint32_t*)(a0 + 0x64) = 0x3f800000;
    *(uint64_t*)(a0 + 0x68) = (uint64_t)0x3f800000;
    *(uint32_t*)(a0 + 0x70) = 6;
    *(uint32_t*)(a0 + 0x74) = 7;
    *(uint64_t*)(a0 + 0x78) = (uint64_t)1;
    return (uint64_t)a0;
}
}   // namespace f4m_1401d10c0

// @f4 0x1401d1130
// `anonymous namespace'::CullChildMarkersFunctor::CullChildMarkersFunctor   globalfunc.cpp:1368
namespace f4m_1401d1140 {
struct Object;

struct Object
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
};



Object* CullChildMarkersFunctor_ctor(Object* apThis, unsigned char auiArg1)
{
	apThis->u0 = (unsigned char)auiArg1;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401d1140

// @f4 0x1401d1140
// `anonymous namespace'::EditorMarkerRemover::EditorMarkerRemover   globalfunc.cpp:216
namespace f4m_1401d1150 {
extern uint8_t NiControllerManager_ms_RTTI;

struct RefCounted_1401d1150 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                          
};

struct LookupResult_1401d1150 {
    void* unk00;                            
    void* unk08;                            
    void* unk10;                            
    void* unk18;                            
    void* unk20;                            
    void* unk28;                            
    void* unk30;                            
    void* unk38;                            
    void* unk40;                            
    void* unk48;                            
    void* unk50;                            
    void* unk58;                            
    void* unk60;                            
    void* unk68;                            
    void* unk70;                            
    void* unk78;                            
    void* unk80;                            
    void* unk88;                            
    void* unk90;                            
    void* unk98;                            
    void* unka0;                            
    void* unka8;                            
    void* unkb0;                            
    void* unkb8;                            
    RefCounted_1401d1150* found;            
};

struct Target_1401d1150 {
    RefCounted_1401d1150* first;            
    RefCounted_1401d1150* second;           
};

LookupResult_1401d1150* NiObjectNET_GetController(RefCounted_1401d1150* key, void* data);

Target_1401d1150* EditorMarkerRemover_ctor(Target_1401d1150* target, RefCounted_1401d1150* __restrict incoming)
{
    target->first = 0;
    (&target->second)[0] = incoming;
    if (incoming != 0)
        _InterlockedIncrement(&incoming->refCount);

    LookupResult_1401d1150* result = NiObjectNET_GetController(incoming, &NiControllerManager_ms_RTTI);
    if (result != 0) {
        RefCounted_1401d1150* value = result->found;
        RefCounted_1401d1150* previous = target->first;
        if (previous != value) {
            if (value != 0)
                _InterlockedIncrement(&value->refCount);
            target->first = value;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk08();
        }
    }
    return target;
}
}   // namespace f4m_1401d1150

// @f4 0x1401d12b0
// std::_Deque_alloc<0,std::_Deque_base_types<Json::Value *,std::allocator<Json::Value *> > >::~_Deque_alloc<0,std::_Deque_base_types<Json::Value *,std::allocator<Json::Value *> > >   deque:883
namespace f4m_1401d12c0 {
namespace std
{
    struct _Container_proxy;

    struct __declspec(dllimport) _Container_base12
    {
        ~_Container_base12() throw();
        void _Orphan_all();
        _Container_proxy* _Myproxy;
    };
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeContainerProxy(void* proxy)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, proxy, false);
}

void std_Deque_alloc_dtor(std::_Container_base12* container)
{
    container->_Orphan_all();
    FreeContainerProxy(container->_Myproxy);
    container->_Myproxy = 0;
    container->~_Container_base12();
}
}   // namespace f4m_1401d12c0

// @f4 0x1401d1310
// std::_Deque_alloc<0,std::_Deque_base_types<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo> > >::~_Deque_alloc<0,std::_Deque_base_types<Json::Reader::ErrorInfo,std::allocator<Json::Read   deque:883
namespace f4m_1401d1320 {
namespace std {
struct __declspec(dllimport) _Container_base12
{
    void _Orphan_all();
    ~_Container_base12();
};
}

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

struct Object_1401d1320 : std::_Container_base12
{
    void* buffer;
};

void std_Deque_alloc_dtor_2(Object_1401d1320* collection)
{
    collection->_Orphan_all();
    void* buffer = collection->buffer;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
    collection->buffer = 0;
    collection->_Container_base12::~_Container_base12();
}
}   // namespace f4m_1401d1320

// @f4 0x1401d1400
// std::deque<Json::Value *,std::allocator<Json::Value *> >::~deque<Json::Value *,std::allocator<Json::Value *> >   deque:1221
namespace f4m_1401d1410 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void std_deque_Tidy(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* proxy, bool aligned);

namespace std {
struct _Container_base12 {
    void __declspec(dllimport) _Orphan_all();
    __declspec(dllimport) ~_Container_base12();
    void* _Myproxy;                   
};
}

void std_deque_dtor(std::_Container_base12* container)
{
    std_deque_Tidy(container);
    container->_Orphan_all();
    void* proxy = container->_Myproxy;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, proxy, false);
    container->_Myproxy = 0;
    container->~_Container_base12();
}
}   // namespace f4m_1401d1410

// @f4 0x1401d1550
// `anonymous namespace'::EditorMarkerRemover::~EditorMarkerRemover
namespace f4m_1401d1560 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; EditorMarkerRemover_dtor releases both, the second first.
struct PointerPair_1401d1560
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void EditorMarkerRemover_dtor();
};

void PointerPair_1401d1560::EditorMarkerRemover_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1401d1560

// @f4 0x1401d1630
// Json::Reader::~Reader
namespace f4m_1401d1640 {
extern "C" void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
extern "C" void std_deque_dtor(void* self);
extern "C" void std_deque_dtor_2(void* self);

extern BSSpinLock DAT_1438cce00;

extern MemoryManager DAT_1438cc980;

// Small-string storage shared by the two text members.
union StringData {
    char buf[16];
    void* block;
};

struct Text {
    StringData data;
    uint64_t size;
    uint64_t capacity;
};

// The owner of the text members and of the two containers that precede them.
struct Owner {
    char container0[0x28];
    char container1[0x28];
    Text text1;
    char unknown[0x28];
    Text text2;
};

void Json_Reader_dtor(Owner* self)
{
    if (self->text2.capacity >= 0x10) {
        void* block = self->text2.data.block;
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }
    self->text2.capacity = 0xf;
    self->text2.size = 0;
    self->text2.data.buf[0] = 0;
    if (self->text1.capacity >= 0x10) {
        void* block = self->text1.data.block;
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }
    self->text1.capacity = 0xf;
    self->text1.size = 0;
    self->text1.data.buf[0] = 0;
    std_deque_dtor_2(&self->container1);
    std_deque_dtor(self);
}
}   // namespace f4m_1401d1640

// @f4 0x1401d17a0
// `anonymous namespace'::CullChildMarkersFunctor::operator()   globalfunc.cpp:1371
namespace f4m_1401d17b0 {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;

struct FixedString
{
    const void* entry;
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void ApplyLocalTransformToWorld();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool culled);

    uint32_t referenceCount;
    FixedString name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
};

struct MarkerCullVisitor
{
    bool culled;
    NiAVObject* fadeRoot;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr(const char* text, const char* substring);

uint32_t CullChildMarkersFunctor_op_call(MarkerCullVisitor* visitor, NiAVObject* object)
{
    const uint64_t fadeVisibilityFlag = 1ull << 30;
    if (object)
    {
        if (!visitor->fadeRoot)
        {
            visitor->fadeRoot = ((static_cast<uint8_t>(object->flags >> 14) & uint8_t(1)) == uint8_t(1)) ? object->IsFadeNode() : nullptr;
        }

        const char* name = BSFixedString_QString(&object->name);
        if (name && *name &&
            (BSstristr(name, "EditorMarker") ||
             BSstristr(name, "LRTMarker") ||
             BSstristr(name, "AnimInteractionMarker") ||
             BSstristr(name, "FurnitureMarker")))
        {
            object->SetAppCulled(visitor->culled);
            if (visitor->fadeRoot)
            {
                visitor->fadeRoot->flags &= ~fadeVisibilityFlag;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401d17b0

// @f4 0x1401d1890
// `anonymous namespace'::EditorMarkerRemover::operator()   globalfunc.cpp:281
namespace f4m_1401d18a0 {
class Arg1;
class Type1_28;

struct Member10_Arg1
{
	char data[0x18];
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
	char pad08[0x8];
	Member10_Arg1 k10;
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61(Arg1*);
};

extern unsigned char DAT_14378f110;
extern unsigned char DAT_14378f0f8;
extern char DAT_142c5e270[];
unsigned __int64 BSFixedString_QString(void*);
unsigned __int64 BSstristr(unsigned __int64, void*);

unsigned int EditorMarkerRemover_op_call(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = BSFixedString_QString(&apArg1->k10);
	unsigned __int64 v1;
	v1 = r0;
	if (r0)
	{
	unsigned __int64 r1 = BSFixedString_QString(&apArg1->k10);
	unsigned __int64 r2 = BSstristr(r1, DAT_142c5e270);
	if (r2)
	{
	if (DAT_14378f110)
	{
	apArg1->V45(!DAT_14378f0f8);
	return 2;
	}
	Type1_28* v0 = apArg1->p28;
	if (v0)
	{
	v0->V61(apArg1);
	}
	return 2;
	}
	v1 = r2;
	}
	return 0;
}
}   // namespace f4m_1401d18a0

// @f4 0x1401d1930
// BSEffectShaderData::`scalar deleting destructor'
namespace f4m_1401d1940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSEffectShaderData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m18 != 0)
    {
        Object3* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object4* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401d1940

// @f4 0x1401d1c30
// FixedStrings::QArrow   globalfunc.h:547
namespace f4m_1401d1c40 {
// src: reasoned name

extern unsigned char FixedStrings_strArrow[];

void* FixedStrings_QArrow()
{
    return FixedStrings_strArrow;
}
}   // namespace f4m_1401d1c40

// @f4 0x1401d1c40
// BSEffectShaderData::QBaseTexture   bseffectshaderdata.h:74
namespace f4m_1401d1c50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSEffectShaderData_QBaseTexture(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1401d1c50

// @f4 0x1401d1c70
// BSEffectShaderData::QFillColor   bseffectshaderdata.h:115
namespace f4m_1401d1c80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
};

void* BSEffectShaderData_QFillColor(UnkObject* self) {
    return &self->unk2C;
}
}   // namespace f4m_1401d1c80

// @f4 0x1401d1d50
// BSEffectShaderData::SetBaseTexture   bseffectshaderdata.h:79
namespace f4m_1401d1d60 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08() = 0;

    long refCount;     
    uint32_t unk0c;
};

struct RefHolder1d1d60_1401d1d60
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedObject* target;  
};

void BSEffectShaderData_SetBaseTexture(RefHolder1d1d60_1401d1d60* holder, RefCountedObject* incoming)
{
    RefCountedObject* previous = holder->target;

    if (previous != incoming)
    {
        if (incoming != nullptr)
            _InterlockedIncrement(&incoming->refCount);

        holder->target = incoming;

        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_1401d1d60

// @f4 0x1401d1de0
// BSShaderProperty::SetEffectShaderData   bsshaderproperty.h:429
namespace f4m_1401d1df0 {
struct SharedDataBlock
{
    long refCount;
};

void BSEffectShaderData_scalar_deleting_destructor(SharedDataBlock* block, int flags);

struct SharedDataUser
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int limit;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SharedDataBlock* block;
};

void BSShaderProperty_ClearRenderPasses(SharedDataUser* user);

// src: reasoned name (swaps the shared block reference, resets the limit, then refreshes)
void SharedDataUser_SetBlock(SharedDataUser* user, SharedDataBlock* block)
{
    if (block)
        _InterlockedIncrement(&block->refCount);
    user->limit = 0x7fffffff;
    if (user->block && _InterlockedDecrement(&user->block->refCount) == 0 && user->block)
        BSEffectShaderData_scalar_deleting_destructor(user->block, 1);
    user->block = block;
    BSShaderProperty_ClearRenderPasses(user);
}
}   // namespace f4m_1401d1df0

// @f4 0x1401d1f70
// std::_Deque_alloc<0,std::_Deque_base_types<Json::Value *,std::allocator<Json::Value *> > >::_Free_proxy   deque:906
namespace f4m_1401d1f80 {
namespace std {
struct _Container_proxy;

// The msvcp110 export the game's code calls (the inline header version is empty without iterator debugging).
struct _Container_base12 {
    __declspec(dllimport) void _Orphan_all();

    _Container_proxy* _Myproxy;
};
}

extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock) throw();  // MemoryManager::Deallocate

// The iterator-debugging proxy holder of a std container whose allocator frees through the MemoryManager.
struct MemoryManagerContainerProxyBase : std::_Container_base12 {
    void _Free_proxy();
};

// src: VS2012 <xmemory>/<vector> (_Free_proxy: orphan every iterator, free the proxy, clear the pointer);
// the owning container type is not known.
void MemoryManagerContainerProxyBase::_Free_proxy()
{
    _Orphan_all();
    void* proxy = _Myproxy;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, proxy, false);
    _Myproxy = 0;
}
}   // namespace f4m_1401d1f80

// @f4 0x1401d1fd0
// std::_Deque_alloc<0,std::_Deque_base_types<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo> > >::_Free_proxy   deque:906
namespace f4m_1401d1fe0 {
// src: PC_PDB_2019 0x1401d1fe0
// std::_Deque_alloc<0, std::_Deque_base_types<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> > >::_Free_proxy
// Original source file: Shared/Misc/GlobalFunc.cpp

namespace std
{
	// The container base; its orphan bookkeeping is an imported CRT routine.
	class _Container_base12
	{
	public:
		__declspec(dllimport) void _Orphan_all();
	};
}

// The game's build declares this static member with a name Visual C++ 2012 cannot emit
// (it mangles static members as S, the shared symbols bind K), so it is called by its
// placeholder, as the shared header convention allows.
extern "C" void MemoryManager_UpdateInitState(char* pManager, unsigned int* pInitState);

extern char         DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class _Deque_alloc : public std::_Container_base12
{
public:
	void** _Pmap;

	void _Free_proxy();
};

void _Deque_alloc::_Free_proxy()
{
	_Orphan_all();

	void* pMap = _Pmap;
	if (DAT_1438cce00 != 2) {
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	((MemoryManager*)&DAT_1438cc980)->Deallocate(pMap, false);
	_Pmap = 0;
}
}   // namespace f4m_1401d1fe0

// @f4 0x142b59c20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b59c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b59c30
