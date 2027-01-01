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

// @f4 0x1401ce9e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401ce9f0 {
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
}   // namespace f4m_1401ce9f0

// @f4 0x1401cea00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401cea10 {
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
}   // namespace f4m_1401cea10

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

// @f4 0x1401cebe0
// RunOnPreDisplayOnAllControllers   globalfunc.cpp:176
namespace f4m_1401cebf0 {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;
struct NiUpdateData;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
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
    virtual void IsParticleSystem();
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

    uint32_t referenceCount;
};

struct NiTimeController : NiObject
{
    virtual void Start(float time);
    virtual void Stop();
    virtual void Update(NiUpdateData& updateData);
    virtual void SetTarget(NiAVObject* target);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float time);
    virtual void OnPreDisplay();

    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiAVObject* target;
    NiTimeController* next;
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

struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

void RunOnPreDisplayOnAllControllers_f(NiAVObject* object)
{
    if (!object)
    {
        return;
    }
    for (NiTimeController* controller = object->controllers; controller; controller = controller->next)
    {
        controller->OnPreDisplay();
    }
    if (NiNode* node = object->IsNode())
    {
        for (uint32_t index = 0; index < node->children.length; ++index)
        {
            RunOnPreDisplayOnAllControllers_f(node->children.entries[index]);
        }
    }
}
}   // namespace f4m_1401cebf0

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

// @f4 0x1401cee00
// GetCollisionObjectIndexInSceneGraph   globalfunc.cpp:626
namespace f4m_1401cee10 {
// Runs a type-11 search through bhkWorld_DoObjectRec with GetCollisionObjectIndex_f as the per-hit callback and returns the index it
// finds, or -1. The three flags become bits 0-2 of the query. Real name unknown.

struct SearchQuery
{
    void* unk00;            // 00
    uint32_t type;          // 08
    uint32_t unk0c;         // 0c
    uint32_t unk10;         // 10
    uint32_t unk14;         // 14
    void* target;           // 18
    uint32_t result;        // 20
    uint32_t unk24;         // 24
    uint32_t flags;         // 28
    uint32_t unk2c;         // 2c
    void* unk30;            // 30
    bool active;            // 38
};

void GetCollisionObjectIndex_f();
void bhkWorld_DoObjectRec(void* world, SearchQuery* query, void (*callback)());

int32_t GetCollisionObjectIndexInSceneGraph_f(void* world, void* target, bool flag0, bool flag1, bool flag2)
{
    SearchQuery query;
    query.target = target;
    query.unk10 = 0;
    query.type = 0xb;
    query.active = true;
    query.result = 0xffffffff;
    uint32_t flags = 0;
    if (flag0)
        flags = 1;
    query.flags = flags;
    if (flag1)
        query.flags |= 2;
    if (flag2)
        query.flags |= 4;
    bhkWorld_DoObjectRec(world, &query, GetCollisionObjectIndex_f);
    return query.result != 0xffffffff ? (int32_t)query.result : -1;
}
}   // namespace f4m_1401cee10

// @f4 0x1401cee80
// GetCollisionObjectByIndexInSceneGraph   globalfunc.cpp:679
namespace f4m_1401cee90 {
// A task handed to the dispatcher.
struct Task
{
    void* object;             // 0x00
    uint32_t op;              // 0x08
    uint32_t pad0c;
    uint32_t value;           // 0x10
    void* result;             // 0x18
    uint32_t index;           // 0x20
    uint32_t pad24;
    uint32_t flags;           // 0x28
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint8_t one;              // 0x38
};

extern "C" void bhkWorld_DoObjectRec(void* ctx, Task* task, void (*callback)());
extern "C" void GetCollisionObjectByIndex_f();

// Builds the task and runs it.
extern "C" void* GetCollisionObjectByIndexInSceneGraph_f(void* ctx, int32_t index, bool first, bool second, bool third)
{
    Task task;
    task.value = 0;
    task.result = 0;
    task.index = index;
    task.op = 0xb;
    task.one = 1;
    int32_t flags = 0;
    if (first)
        flags = 1;
    task.flags = flags;
    if (second)
        task.flags |= 2;
    if (third)
        task.flags |= 4;
    bhkWorld_DoObjectRec(ctx, &task, &GetCollisionObjectByIndex_f);
    return task.result;
}
}   // namespace f4m_1401cee90

// @f4 0x1401ceef0
// GetObjectCountInSceneGraph   globalfunc.cpp:715
namespace f4m_1401cef00 {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

// src: PC_PDB_2019 0x1401cef00
int GetObjectCountInSceneGraph(NiAVObject* object, bool skipDecals, bool skipSkinnedDecals)
{
    int count = 0;
    if (object) {
        if ((!skipDecals || (object->GetName().QString() && strncmp(object->GetName().QString(), "Decal", 5))) &&
            (!skipSkinnedDecals || (object->GetName().QString() && strncmp(object->GetName().QString(), "Skinned Decal", 5)))) {
            count = 1;
        }
        NiNode* node = object->AsNode();
        if (node) {
            for (unsigned int index = 0; index < node->GetArrayCount(); ++index)
                count += GetObjectCountInSceneGraph(node->GetAt(index), skipDecals, skipSkinnedDecals);
        }
    }
    return count;
}
}   // namespace f4m_1401cef00

// @f4 0x1401cf000
// GetObjectIndexInSceneGraph   globalfunc.cpp:791
namespace f4m_1401cf010 {
extern bool RecurseAndGetObjectIndexInSceneGraph_f(void *owner, const void *key, uint32_t *index,
                          bool firstOption, bool secondOption);

// src: reasoned optional index lookup with an invalid-index sentinel.
int32_t FindOptionalKeyIndex(void *owner, const void *key, bool firstOption,
                            bool secondOption) {
  uint32_t index = 0;
  if (RecurseAndGetObjectIndexInSceneGraph_f(owner, key, &index, firstOption, secondOption))
    return static_cast<int32_t>(index);
  return -1;
}
}   // namespace f4m_1401cf010

// @f4 0x1401cf040
// GetObjectByIndexInSceneGraph   globalfunc.cpp:848
namespace f4m_1401cf050 {
uint64_t RecurseAndGetObjectByIndexInSceneGraph_f(uint64_t, uint64_t);

uint64_t GetObjectByIndexInSceneGraph_f(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    if (!(static_cast<uint32_t>(arg2) != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    outputValue1 = static_cast<uint32_t>(arg2);
    const uint64_t callResult1 = RecurseAndGetObjectByIndexInSceneGraph_f(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1401cf050

// @f4 0x1401cf070
// GetGeometryCountInSceneGraph   globalfunc.cpp:869
namespace f4m_1401cf080 {
class NiNode;
class BSGeometry;
class NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsLeafAnim();
    virtual void* IsTriShape();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;  // +0x10
    void* m_spControllers;  // +0x18
    void* m_pkExtra;        // +0x20
    const char* GetName() const { return m_kName.QString(); }
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;  // +0x28
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;              // +0x08
    uint16_t m_usMaxSize;    // +0x10
    uint16_t m_usSize;       // +0x12
    uint16_t m_usESize;      // +0x14
    uint16_t m_usGrowBy;     // +0x16
    uint16_t GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTObjectArray<NiAVObject*> m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x1401cf080
int GetGeometryCountInSceneGraph(NiAVObject* apRoot, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
    int iCount = 0;
    if (apRoot) {
        if (apRoot->IsGeometry()) {
            if ((!abIgnoreDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Decal", 5)))
                && (!abIgnoreSkinnedDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Skinned Decal", 13)))
                && (!abRestrictToBlocks || !strncmp(apRoot->GetName(), "Block (", 7)))
                iCount = 1;
        } else {
            NiNode* pNode = apRoot->IsNode();
            if (pNode) {
                for (unsigned int i = 0; i < pNode->m_kChildren.GetSize(); ++i)
                    iCount += GetGeometryCountInSceneGraph(pNode->m_kChildren.GetAt(i), abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
            }
        }
    }
    return iCount;
}
}   // namespace f4m_1401cf080

// @f4 0x1401cf1d0
// GetGeometryIndexInSceneGraph   globalfunc.cpp:953
namespace f4m_1401cf1e0 {
bool RecurseAndGetGeometryIndexInSceneGraph_f(uint64_t object, void* context, uint32_t* count, uint8_t flags, uint8_t value, uint8_t input);

uint32_t GetGeometryIndexInSceneGraph_f(uint64_t object, void* context, uint8_t flags, uint8_t value, uint8_t input)
{
    uint32_t count = 0;
    return RecurseAndGetGeometryIndexInSceneGraph_f(object, context, &count, flags, value, input) ? count : -1;
}
}   // namespace f4m_1401cf1e0

// @f4 0x1401cf210
// GetGeometryIndexInSceneGraph   globalfunc.cpp:1021
namespace f4m_1401cf220 {
bool RecurseAndGetGeometryIndexInSceneGraph_2(uint64_t object, void* context, uint32_t* count, uint8_t flags, uint8_t value, uint8_t input);

uint32_t GetGeometryIndexInSceneGraph_2(uint64_t object, void* context, uint8_t flags, uint8_t value, uint8_t input)
{
    uint32_t count = 0;
    return RecurseAndGetGeometryIndexInSceneGraph_2(object, context, &count, flags, value, input) ? count : -1;
}
}   // namespace f4m_1401cf220

// @f4 0x1401cf250
// GetGeometryByIndexInSceneGraph   globalfunc.cpp:1086
namespace f4m_1401cf260 {
uint64_t RecurseAndGetGeometryByIndexInSceneGraph_f(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t GetGeometryByIndexInSceneGraph_f(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint32_t outputValue1;
    if (!(static_cast<uint32_t>(arg2) != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    outputValue1 = static_cast<uint32_t>(arg2);
    const uint64_t callResult1 = RecurseAndGetGeometryByIndexInSceneGraph_f(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg3, arg4, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5))));
    return callResult1;
}
}   // namespace f4m_1401cf260

// @f4 0x1401cf290
// FindFirstNiTimeControllerRecurse   globalfunc.cpp:1100
namespace f4m_1401cf2a0 {
// src: PC_PDB_2019 0x141ba6400
class NiRTTI;
// src: RTTI
class NiTimeController;
class NiNode;
// src: RTTI
class NiAVObject;

// src: PC_PDB_2019 0x141b97e00
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual NiNode* unk18();

    NiTimeController* GetController(const NiRTTI* apRTTI) const;  // src: PC_PDB_2019 0x141b97e00
};

class NiAVObject : public NiObjectNET
{
};

// src: RTTI
class NiNode : public NiAVObject
{
public:
    char pad08[0x120];
    NiAVObject** m_ppChildren;      // child array base
    unsigned short m_usCapacity;
    unsigned short m_usSize;
};

extern NiRTTI NiTimeController_ms_RTTI;   // NiTimeController RTTI

// src: PC_PDB_2019 0x1401cf2a0
NiTimeController* FindFirstNiTimeControllerRecurse_f(NiAVObject* apObject)
{
    NiTimeController* pController = apObject->GetController(&NiTimeController_ms_RTTI);
    if (pController)
    {
        return pController;
    }
    NiNode* pNode = apObject->unk18();
    if (pNode)
    {
        for (unsigned int i = 0; i < pNode->m_usSize && !pController; ++i)
        {
            NiAVObject* pChild = pNode->m_ppChildren[i];
            if (pChild)
            {
                pController = FindFirstNiTimeControllerRecurse_f(pChild);
            }
        }
    }
    return pController;
}
}   // namespace f4m_1401cf2a0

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

// @f4 0x1401cf510
// NodeInFrustum   globalfunc.cpp:393
namespace f4m_1401cf520 {
struct FUN_1401cf520_Part
{
    uint8_t data[8];
};

bool BoundInFrustum_f(FUN_1401cf520_Part* part);

struct FUN_1401cf520_Object
{
    uint8_t            unk00[0xb0];
    FUN_1401cf520_Part part; // 0xb0
};

// Reasoned: BoundInFrustum_f of the object's part at 0xb0 (false without an object).
bool NodeInFrustum_f(FUN_1401cf520_Object* object)
{
    return object ? BoundInFrustum_f(&object->part) : false;
}
}   // namespace f4m_1401cf520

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

// @f4 0x1401cf7b0
// SetPhase   globalfunc.cpp:1259
namespace f4m_1401cf7c0 {
struct TimeController
{
    std::aligned_storage<0x18, 8>::type controllerBase;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    void* target;
    TimeController* next;
};

struct SceneNode;
struct SceneObject
{
    virtual ~SceneObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const SceneNode* AsNode() const;
    virtual SceneNode* AsNode();

    uint32_t referenceCount;
    const char* name;
    TimeController* controllers;
};

struct SceneNode
{
    std::aligned_storage<0x128, 8>::type nodeState;
    SceneObject** children;
    uint16_t capacity;
    uint16_t childCount;
};

void SetPhase_f(const SceneObject* object, float phase)
{
    if (object)
    {
        for (TimeController* controller = object->controllers; controller; controller = controller->next)
            controller->phase = phase;

        const SceneNode* node = object->AsNode();
        if (node)
        {
            for (uint32_t index = 0; index < node->childCount; ++index)
                SetPhase_f(node->children[index], phase);
        }
    }
}
}   // namespace f4m_1401cf7c0

// @f4 0x1401cfa60
// GetLocationCellOrWorld   globalfunc.cpp:1287
namespace f4m_1401cfa70 {
bool GetLocationCellOrWorld_f(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg3) = static_cast<uint64_t>(0);
    if (!(arg1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value3)) != 0x4a)) {
            *reinterpret_cast<uint64_t*>(arg3) = arg1;
            return static_cast<bool>(1);
        }
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value3)) != 0x3f)) {
            *reinterpret_cast<uint64_t*>(arg2) = arg1;
            return static_cast<bool>(1);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_1401cfa70

// @f4 0x1401cfa90
// GetLocationCell   globalfunc.cpp:1313
namespace f4m_1401cfaa0 {
struct FUN_1401cfaa0_Struct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x05];
};

extern "C" {
    void* TESWorldSpace_GetCellFromWorldCoord(void* self);
}

extern "C" void* GetLocationCell_f(FUN_1401cfaa0_Struct* self)
{
    if (!self)
    {
        return nullptr;
    }

    if (self->unk1a == 0x3f)
    {
        return self;
    }

    return TESWorldSpace_GetCellFromWorldCoord(self);
}
}   // namespace f4m_1401cfaa0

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

// @f4 0x1401cff80
// RecurseAndGetObjectIndexInSceneGraph   globalfunc.cpp:748
namespace f4m_1401cff90 {
class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();

    uint64_t unk008;
    BSFixedString m_name;   // +0x010
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int index) { return m_pBase[index]; }

    T* m_pBase;                 // +0x08
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_children;   // +0x120
};

// src: PC_PDB_2019 0x1401cff90
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject* object, NiAVObject* target, int& index, bool ignoreDecals, bool ignoreSkinnedDecals)
{
    if (object == target) {
        return true;
    }
    if (object) {
        if ((!ignoreDecals || (object->m_name.QString() && strncmp(object->m_name.QString(), "Decal", 5) != 0))
            && (!ignoreSkinnedDecals || (object->m_name.QString() && strncmp(object->m_name.QString(), "Skinned Decal", 13) != 0))) {
            ++index;
        }
        NiNode* node = object->IsNode();
        if (node) {
            for (unsigned int i = 0; i < node->m_children.GetSize(); ++i) {
                bool found = RecurseAndGetObjectIndexInSceneGraph(node->m_children.GetAt(i).m_pObject, target, index, ignoreDecals, ignoreSkinnedDecals);
                if (found) {
                    return found;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1401cff90

// @f4 0x1401d00a0
// RecurseAndGetObjectByIndexInSceneGraph   globalfunc.cpp:811
namespace f4m_1401d00b0 {
// src: PC_PDB_2019 0x1401d00b0

class NiNode;

struct NiTransform {
    float m_Rotate[3][4];   // +0x00
    float m_Translate[3];   // +0x30
    float m_fScale;         // +0x3c
};

struct NiBound {
    float m_kCenter[3];     // +0x00
    float m_fRadius;        // +0x0c
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void* GetRTTI() const;
    virtual void* IsGeometry();
    virtual void* IsFadeNode();
    virtual NiNode* IsNode();

    uint32_t m_uiRefCount;          // +0x08
    BSFixedString m_kName;          // +0x10
    void* m_spControllers;          // +0x18
    void* m_pExtraDataList;         // +0x20
    NiNode* m_pkParent;             // +0x28
    NiTransform m_kLocal;           // +0x30
    NiTransform m_kWorld;           // +0x70
    NiBound m_kWorldBound;          // +0xb0
    NiTransform m_kPreviousWorld;   // +0xc0
    void* m_spCollisionObject;      // +0x100
    uint64_t m_uFlags;              // +0x108
    uint64_t uiUserData;            // +0x110
    float fFadeAmount;              // +0x118
    uint8_t eMultType;              // +0x11c
    uint8_t cMeshLODFadingLevel;    // +0x11d
    uint8_t ucCurrentMeshLODLevel;  // +0x11e
    uint8_t ucPreviousMeshLODLevel; // +0x11f
};

class NiNode : public NiAVObject {
public:
    unsigned short GetArrayCount() const { return m_uiChildCount; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_ppChildren[uiIndex]; }

    void* m_kChildrenVtable;          // +0x120
    NiAVObject** m_ppChildren;        // +0x128
    unsigned short m_uiCapacity;      // +0x130
    unsigned short m_uiChildCount;    // +0x132
};

NiAVObject* RecurseAndGetObjectByIndexInSceneGraph(NiAVObject* apRoot, int& ariIndex, bool abIgnoreDecals,
                                                   bool abIgnoreSkinnedDecals)
{
    if (!apRoot) {
        return 0;
    }

    if ((!abIgnoreDecals || (apRoot->m_kName.QString() && strncmp(apRoot->m_kName.QString(), "Decal", 5))) &&
        (!abIgnoreSkinnedDecals ||
         (apRoot->m_kName.QString() && strncmp(apRoot->m_kName.QString(), "Skinned Decal", 13)))) {
        if (ariIndex == 0) {
            return apRoot;
        }
        --ariIndex;
    }

    NiNode* pNode = apRoot->IsNode();
    if (pNode) {
        for (unsigned int i = 0; i < pNode->GetArrayCount(); ++i) {
            NiAVObject* pResult =
                RecurseAndGetObjectByIndexInSceneGraph(pNode->GetAt(i), ariIndex, abIgnoreDecals, abIgnoreSkinnedDecals);
            if (pResult) {
                return pResult;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401d00b0

// @f4 0x1401d01d0
// RecurseAndGetGeometryIndexInSceneGraph   globalfunc.cpp:911
namespace f4m_1401d01e0 {
struct Collection_1401d01e0;

struct Subject_1401d01e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Collection_1401d01e0* Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void* Unk50();

    uint8_t unk08[8];
    void* unk10;
};

struct Collection_1401d01e0
{
    uint8_t unk00[0x128];
    void** elements;
    uint8_t unk130[2];
    uint16_t count;
};

const char* BSFixedString_QString(void* source);

bool RecurseAndGetGeometryIndexInSceneGraph(Subject_1401d01e0* apRoot, Subject_1401d01e0* apObject, int& ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);

// src: PC_PDB_2019 0x1401d01e0
bool RecurseAndGetGeometryIndexInSceneGraph(Subject_1401d01e0* apRoot, Subject_1401d01e0* apObject, int& ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
    if (apRoot == apObject)
        return true;
    if (!apRoot)
        return false;

    if (apRoot->Unk50())
    {
        if (!abIgnoreDecals || (BSFixedString_QString(&apRoot->unk10) && strncmp(BSFixedString_QString(&apRoot->unk10), "Decal", 5) != 0))
        {
            if (!abIgnoreSkinnedDecals || (BSFixedString_QString(&apRoot->unk10) && strncmp(BSFixedString_QString(&apRoot->unk10), "Skinned Decal", 13) != 0))
            {
                if (!abRestrictToBlocks || strncmp(BSFixedString_QString(&apRoot->unk10), "Block (", 7) == 0)
                    ++ariIndex;
            }
        }
    }

    Collection_1401d01e0* collection = apRoot->Unk20();
    if (!collection)
        return false;

    uint32_t index = 0;
    while (index < collection->count)
    {
        Subject_1401d01e0* element = reinterpret_cast<Subject_1401d01e0*>(collection->elements[index]);
        bool found = RecurseAndGetGeometryIndexInSceneGraph(element, apObject, ariIndex, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
        if (found)
            return found;
        ++index;
    }
    return false;
}
}   // namespace f4m_1401d01e0

// @f4 0x1401d0350
// RecurseAndGetGeometryIndexInSceneGraph   globalfunc.cpp:975
namespace f4m_1401d0360 {
class NiRTTI;
class NiNode;
class BSGeometry;
class BSShaderProperty;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void Pad3();
  virtual NiNode *IsNode();
  virtual void Pad5();
  virtual void Pad6();
  virtual void Pad7();
  virtual void Pad8();
  virtual void Pad9();
  virtual BSGeometry *IsGeometry();
  void *pad08;
};

class NiObjectNET : public NiObject {
public:
  BSFixedString name;
};

class NiAVObject : public NiObjectNET {
public:
};

class BSShaderProperty : public NiObject {
public:
};

class BSGeometry : public NiAVObject {
public:
  char pad18[0x138 - 0x18];
  BSShaderProperty *shaderProperty;
};

class NiNode : public NiAVObject {
public:
  char pad18[0x128 - 0x18];
  NiAVObject **children;
  unsigned short capacity;
  unsigned short size;
  NiAVObject *GetAt(unsigned int i) const { return children[i]; }
  unsigned short GetSize() const { return size; }
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
extern const NiRTTI BSGrassShaderProperty_ms_RTTI;

// src: PC_PDB_2019 0x1401d0360
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, int &ariIndex,
                                            bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
  if (apRoot) {
    BSGeometry *pGeom = apRoot->IsGeometry();
    if (pGeom) {
      BSShaderProperty *pProp =
          (pGeom->shaderProperty && pGeom->shaderProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) ||
                  (pGeom->shaderProperty && pGeom->shaderProperty->GetRTTI() == &BSGrassShaderProperty_ms_RTTI)
              ? pGeom->shaderProperty
              : 0;
      if (pProp == apShaderProperty)
        return true;
      if ((!abIgnoreDecals || (apRoot->name.QString() && strncmp(apRoot->name.QString(), "Decal", 5))) &&
          (!abIgnoreSkinnedDecals ||
           (apRoot->name.QString() && strncmp(apRoot->name.QString(), "Skinned Decal", 13))) &&
          (!abRestrictToBlocks || !strncmp(apRoot->name.QString(), "Block (", 7)))
        ++ariIndex;
    }
    NiNode *pNode = apRoot->IsNode();
    if (pNode) {
      for (unsigned int i = 0; i < pNode->GetSize(); ++i) {
        bool bResult = RecurseAndGetGeometryIndexInSceneGraph(pNode->GetAt(i), apShaderProperty, ariIndex, abIgnoreDecals,
                                                              abRestrictToBlocks, abIgnoreSkinnedDecals);
        if (bResult)
          return bResult;
      }
    }
    return false;
  }
  return false;
}
}   // namespace f4m_1401d0360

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

// @f4 0x1401d0680
// `anonymous namespace'::ResetParticleSystems   globalfunc.cpp:1194
namespace f4m_1401d0690 {
extern "C" char NiParticleSystem_ms_RTTI;

struct SelfVtbl;

struct Self
{
    SelfVtbl* m_pVtbl;
    char pad008[0x194];
    unsigned char m_b19c;
};

struct SelfVtbl
{
    char pad000[0x10];
    void* (*m_pfn10)(Self* self);
};

int ResetParticleSystems_f(Self* self)
{
    if (self == NULL)
        return 0;
    void* p = self->m_pVtbl->m_pfn10(self);
    if (p == NULL)
        return 0;
    do
    {
        if (p == &NiParticleSystem_ms_RTTI)
        {
            self->m_b19c = 1;
            return 0;
        }
        p = *(void**)((char*)p + 8);
    } while (p != NULL);
    return 0;
}
}   // namespace f4m_1401d0690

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

// @f4 0x1401d0790
// <lambda_5d2eec919b31cb6292dbdff79bee0321>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d07a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5d2eec91_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d07a0

// @f4 0x1401d0810
// <lambda_a552e173f9743cfcf7a68e5107e38917>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d0820 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a552e173_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d0820

// @f4 0x1401d08a0
// <lambda_3abe72d7b28eabd51f7683e6fd5bc10a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d08b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_3abe72d7_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d08b0

// @f4 0x1401d08c0
// <lambda_3abe72d7b28eabd51f7683e6fd5bc10a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d08d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3abe72d7(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d08d0

// @f4 0x1401d0950
// <lambda_a3d253e7dc9627d3d5850719d0749ad2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d0960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3d253e7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401d0960

// @f4 0x1401d09a0
// <lambda_a3d253e7dc9627d3d5850719d0749ad2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d09b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3d253e7(ManagedObject* const& object)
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
}   // namespace f4m_1401d09b0

// @f4 0x1401d0a40
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::CullChildMarkersFunctor>   bsnodevisitation.h:394
namespace f4m_1401d0a50 {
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

int CullChildMarkersFunctor_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = CullChildMarkersFunctor_op_call(visitor, node);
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
}   // namespace f4m_1401d0a50

// @f4 0x1401d0b10
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::EditorMarkerRemover>   bsnodevisitation.h:394
namespace f4m_1401d0b20 {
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

int EditorMarkerRemover_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_2(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = EditorMarkerRemover_op_call(visitor, node);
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
}   // namespace f4m_1401d0b20

// @f4 0x1401d0be0
// BSVisit::TraverseScenegraphGeometries<enum BSVisit::BSVisitControl __cdecl(BSGeometry *)>   bsnodevisitation.h:165
namespace f4m_1401d0bf0 {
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
int BSVisit_TraverseScenegraphGeometries_4(SceneObject* a_object, GeometryVisitor a_visitor)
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
					result = BSVisit_TraverseScenegraphGeometries_4(child, a_visitor);
				}
			}
		}
	}
	return result;
}
}   // namespace f4m_1401d0bf0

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

// @f4 0x1401d0ee0
// std::_Wrap_alloc<std::allocator<char> >::destroy<char *>   xmemory0:907
namespace f4m_1401d0ef0 {
void std_Wrap_alloc_destroy()
{
}
}   // namespace f4m_1401d0ef0

// @f4 0x1401d0ef0
// std::allocator<char>::destroy<char *>   xmemory0:621
namespace f4m_1401d0f00 {
// Does nothing (an empty override or callback).
void std_allocator_destroy()
{
}
}   // namespace f4m_1401d0f00

// @f4 0x1401d0f00
// std::allocator_traits<std::allocator<char> >::destroy<char *>   xmemory0:755
namespace f4m_1401d0f10 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy()
{
}
}   // namespace f4m_1401d0f10

// @f4 0x1401d0f10
// std::_Wrap_alloc<std::allocator<Json::Value *> >::destroy<Json::Value * *>   xmemory0:907
namespace f4m_1401d0f20 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_2()
{
}
}   // namespace f4m_1401d0f20

// @f4 0x1401d0f20
// std::allocator<Json::Value *>::destroy<Json::Value * *>   xmemory0:621
namespace f4m_1401d0f30 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_2()
{
}
}   // namespace f4m_1401d0f30

// @f4 0x1401d0f30
// std::allocator_traits<std::allocator<Json::Value *> >::destroy<Json::Value * *>   xmemory0:755
namespace f4m_1401d0f40 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_2()
{
}
}   // namespace f4m_1401d0f40

// @f4 0x1401d0f40
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> >::destroy<Json::Reader::ErrorInfo *>   xmemory0:907
namespace f4m_1401d0f50 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_3()
{
}
}   // namespace f4m_1401d0f50

// @f4 0x1401d0f50
// std::allocator<Json::Reader::ErrorInfo>::destroy<Json::Reader::ErrorInfo *>   xmemory0:621
namespace f4m_1401d0f60 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_3()
{
}
}   // namespace f4m_1401d0f60

// @f4 0x1401d0f60
// std::allocator_traits<std::allocator<Json::Reader::ErrorInfo> >::destroy<Json::Reader::ErrorInfo *>   xmemory0:755
namespace f4m_1401d0f70 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_3()
{
}
}   // namespace f4m_1401d0f70

// @f4 0x1401d0f70
// std::_Wrap_alloc<std::allocator<Json::Value *> >::destroy<Json::Value *>   xmemory0:907
namespace f4m_1401d0f80 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_4()
{
}
}   // namespace f4m_1401d0f80

// @f4 0x1401d0f80
// std::allocator<Json::Value *>::destroy<Json::Value *>   xmemory0:621
namespace f4m_1401d0f90 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_4()
{
}
}   // namespace f4m_1401d0f90

// @f4 0x1401d0f90
// std::allocator_traits<std::allocator<Json::Value *> >::destroy<Json::Value *>   xmemory0:755
namespace f4m_1401d0fa0 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_4()
{
}
}   // namespace f4m_1401d0fa0

// @f4 0x1401d0fa0
// std::_Wrap_alloc<std::allocator<std::_Container_proxy> >::destroy<std::_Container_proxy>   xmemory0:907
namespace f4m_1401d0fb0 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_5()
{
}
}   // namespace f4m_1401d0fb0

// @f4 0x1401d0fb0
// std::allocator<std::_Container_proxy>::destroy<std::_Container_proxy>   xmemory0:621
namespace f4m_1401d0fc0 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_5()
{
}
}   // namespace f4m_1401d0fc0

// @f4 0x1401d0fc0
// std::allocator_traits<std::allocator<std::_Container_proxy> >::destroy<std::_Container_proxy>   xmemory0:755
namespace f4m_1401d0fd0 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_5()
{
}
}   // namespace f4m_1401d0fd0

// @f4 0x1401d0fd0
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> >::destroy<Json::Reader::ErrorInfo>   xmemory0:907
namespace f4m_1401d0fe0 {
extern void Reader_ErrorInfo_dtor(void* value);

void std_Wrap_alloc_destroy_6(void*, void* value)
{
    Reader_ErrorInfo_dtor(value);
}
}   // namespace f4m_1401d0fe0

// @f4 0x1401d0fe0
// std::allocator<Json::Reader::ErrorInfo>::destroy<Json::Reader::ErrorInfo>   xmemory0:621
namespace f4m_1401d0ff0 {
extern void Reader_ErrorInfo_dtor(void* value);

void std_allocator_destroy_6(void*, void* value)
{
    Reader_ErrorInfo_dtor(value);
}
}   // namespace f4m_1401d0ff0

// @f4 0x1401d0ff0
// std::allocator_traits<std::allocator<Json::Reader::ErrorInfo> >::destroy<Json::Reader::ErrorInfo>   xmemory0:755
namespace f4m_1401d1000 {
extern void Reader_ErrorInfo_dtor(void* value);

void std_allocator_traits_destroy_6(void*, void* value)
{
    Reader_ErrorInfo_dtor(value);
}
}   // namespace f4m_1401d1000

// @f4 0x1401d1000
// NiPointer<NiAVObjectPalette>::NiPointer<NiAVObjectPalette>   nismartpointer.h:106
namespace f4m_1401d1010 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_1401d1010

// @f4 0x1401d1020
// NiTFlags<unsigned short,NiProperty>::NiTFlags<unsigned short,NiProperty>   niflags.h:25
namespace f4m_1401d1030 {
struct Object
{
	unsigned short u0;
};


Object* NiTFlags_ctor(Object* apThis)
{
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_1401d1030

// @f4 0x1401d1030
// std::_Wrap_alloc<std::allocator<char> >::_Wrap_alloc<std::allocator<char> >   xmemory0:830
namespace f4m_1401d1040 {
uint64_t std_Wrap_alloc_ctor(uint64_t value)
{
    return value;
}
}   // namespace f4m_1401d1040

// @f4 0x1401d1040
// std::_Wrap_alloc<std::allocator<Json::Value *> >::_Wrap_alloc<std::allocator<Json::Value *> >   xmemory0:830
namespace f4m_1401d1050 {
// Returns the object itself.
void* std_Wrap_alloc_ctor_2(void* self) { return self; }
}   // namespace f4m_1401d1050

// @f4 0x1401d1050
// std::_Wrap_alloc<std::allocator<std::_Container_proxy> >::_Wrap_alloc<std::allocator<std::_Container_proxy> >   xmemory0:830
namespace f4m_1401d1060 {
// Returns the object itself.
void* std_Wrap_alloc_ctor_3(void* self) { return self; }
}   // namespace f4m_1401d1060

// @f4 0x1401d1060
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> >::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> >   xmemory0:830
namespace f4m_1401d1070 {
// Returns the object itself.
void* std_Wrap_alloc_ctor_4(void* self) { return self; }
}   // namespace f4m_1401d1070

// @f4 0x1401d1070
// std::allocator<char>::allocator<char>   xmemory0:565
namespace f4m_1401d1080 {
// Returns the object itself.
void* std_allocator_ctor(void* self) { return self; }
}   // namespace f4m_1401d1080

// @f4 0x1401d1080
// std::allocator<Json::Value *>::allocator<Json::Value *>   xmemory0:565
namespace f4m_1401d1090 {
// Returns the object itself.
void* std_allocator_ctor_2(void* self) { return self; }
}   // namespace f4m_1401d1090

// @f4 0x1401d1090
// std::allocator<std::_Container_proxy>::allocator<std::_Container_proxy>   xmemory0:565
namespace f4m_1401d10a0 {
// Returns the object itself.
void* std_allocator_ctor_3(void* self) { return self; }
}   // namespace f4m_1401d10a0

// @f4 0x1401d10a0
// std::allocator<Json::Reader::ErrorInfo>::allocator<Json::Reader::ErrorInfo>   xmemory0:565
namespace f4m_1401d10b0 {
// Returns the object itself.
void* std_allocator_ctor_4(void* self) { return self; }
}   // namespace f4m_1401d10b0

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

// @f4 0x1401d11b0
// NiAlphaProperty::NiAlphaProperty   nialphaproperty.inl:18
namespace f4m_1401d11c0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	volatile unsigned short u28;
	volatile unsigned char u2a;
};
extern void* DAT_142c5e0f8[];
void NiObjectNET_ctor(Object* apThis);

Object* NiAlphaProperty_ctor(Object* apThis)
{
	NiObjectNET_ctor(apThis);
	apThis->pVtable = DAT_142c5e0f8;
	apThis->u28 = 0xec;
	apThis->u2a = 0;
	return apThis;
}
}   // namespace f4m_1401d11c0

// @f4 0x1401d11e0
// NiFrustumPlanes::NiFrustumPlanes   nifrustumplanes.inl:19
namespace f4m_1401d11f0 {
uint64_t NiPlane_ctor(uint64_t);

uint64_t NiFrustumPlanes_ctor(uint64_t arg1)
{
    uint64_t loopValue1 = arg1;
    uint32_t loopValue2 = 5;
    do {
        NiPlane_ctor(loopValue1);
        loopValue1 = (loopValue1 + 16);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x3f;
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = 0x3f;
    return arg1;
}
}   // namespace f4m_1401d11f0

// @f4 0x1401d1260
// NiProperty::NiProperty   niproperty.inl:18
namespace f4m_1401d1270 {
extern char DAT_142c5df98;

struct VtableObject {
    void* vtable;
};

void NiObjectNET_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* NiProperty_ctor(VtableObject* object)
{
    NiObjectNET_ctor(object);
    object->vtable = &DAT_142c5df98;
    return object;
}
}   // namespace f4m_1401d1270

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

// @f4 0x1401d1390
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::~basic_string<char,std::char_traits<char>,std::allocator<char> >   xstring:963
namespace f4m_1401d13a0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct String_1401d13a0 {
    union {
        char buf[16];
        char* ptr;
    };
    uint64_t size;
    uint64_t capacity;

    void std_basic_string_dtor();
};

void String_1401d13a0::std_basic_string_dtor()
{
    if (capacity >= 16) {
        char* p = ptr;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }
    capacity = 15;
    size = 0;
    buf[0] = 0;
}
}   // namespace f4m_1401d13a0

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

// @f4 0x1401d14f0
// BSEffectShaderData::~BSEffectShaderData
namespace f4m_1401d1500 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1401d1500_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1401d1500_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1401d1500_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint8_t unknown0[16];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

void BSEffectShaderData_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field20;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1401d1500_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->field18;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1401d1500_34*>(value341)->Invoke();
        }
    }
    const uint64_t value551 = typed1->field10;
    if (!(value551 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value551)->value));
        if (!(atomicValue641 != 0)) {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface1401d1500_49*>(value551)->Invoke();
        }
    }
}
}   // namespace f4m_1401d1500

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

// @f4 0x1401d15a0
// Json::Reader::ErrorInfo::~ErrorInfo
namespace f4m_1401d15b0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct StringHolder_1401d15b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* buffer;
    uint64_t unk20;
    void* unk28;
    uint64_t capacity;
};

void Reader_ErrorInfo_dtor(StringHolder_1401d15b0* holder)
{
    if (holder->capacity >= 0x10)
    {
        void* buffer = holder->buffer;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
    }

    holder->capacity = 0xf;
    holder->unk28 = 0;
    *(uint8_t*)&holder->buffer = 0;
}
}   // namespace f4m_1401d15b0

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

// @f4 0x1401d1710
// NiPointer<NiAVObjectPalette>::operator=   nismartpointer.h:155
namespace f4m_1401d1720 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401d1720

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

// @f4 0x1401d19d0
// Json::Reader::ErrorInfo::`scalar deleting destructor'
namespace f4m_1401d19e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Reader_ErrorInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Reader_ErrorInfo_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Reader_ErrorInfo_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d19e0

// @f4 0x1401d1a30
// NiAlphaProperty::`scalar deleting destructor'
namespace f4m_1401d1a40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NiObjectNET_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiAlphaProperty_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d1a40

// @f4 0x1401d1a90
// NiProperty::`scalar deleting destructor'
namespace f4m_1401d1aa0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NiObjectNET_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiProperty_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d1aa0

// @f4 0x1401d1bc0
// NiFrustumPlanes::GetPlane   nifrustumplanes.inl:40
namespace f4m_1401d1bd0 {
// Returns the address of an element in a 16-byte-strided array rooted at base.
char* NiFrustumPlanes_GetPlane(char* base, uint32_t index)
{
    return base + (uint64_t)index * 16;
}
}   // namespace f4m_1401d1bd0

// @f4 0x1401d1bd0
// NiAlphaProperty::GetRTTI   nialphaproperty.h:37
namespace f4m_1401d1be0 {
struct NiRTTI;
extern const NiRTTI NiAlphaProperty_ms_RTTI;

class NiAlphaProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAlphaProperty::GetRTTI() const
{
    return &NiAlphaProperty_ms_RTTI;
}
}   // namespace f4m_1401d1be0

// @f4 0x1401d1be0
// NiProperty::GetRTTI   niproperty.h:23
namespace f4m_1401d1bf0 {
class NiRTTI;
extern const NiRTTI NiProperty_ms_RTTI;

class NiProperty {
public:
    virtual const NiRTTI* NiProperty_GetRTTI() const;
};

const NiRTTI* NiProperty::NiProperty_GetRTTI() const
{
    return &NiProperty_ms_RTTI;
}
}   // namespace f4m_1401d1bf0

// @f4 0x1401d1bf0
// NiBound::GetRadius   nibound.inl:52
namespace f4m_1401d1c00 {
// A four-component float record; only the fourth component is read here.
struct FloatRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
};

// Returns the fourth float component of the record.
float NiBound_GetRadius(FloatRecord* record)
{
    return record->unk0C;
}
}   // namespace f4m_1401d1c00

// @f4 0x1401d1c00
// NiTextKey::GetText   nitextkey.inl:31
namespace f4m_1401d1c10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* NiTextKey_GetText(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401d1c10

// @f4 0x1401d1c10
// NiControllerSequence::GetTextKeys   nicontrollersequence.inl:172
namespace f4m_1401d1c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* NiControllerSequence_GetTextKeys(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1401d1c20

// @f4 0x1401d1c20
// NiTextKey::GetTime   nitextkey.inl:26
namespace f4m_1401d1c30 {
struct UnkObject {
    float unk00;
};

float NiTextKey_GetTime(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1401d1c30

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

// @f4 0x1401d1c50
// BSXFlags::QEditorMarker   bsxflags.h:112
namespace f4m_1401d1c60 {
struct Object_1401d1c60
{
    uint32_t BSXFlags_QEditorMarker() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 5; // 0x18
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1401d1c60::BSXFlags_QEditorMarker() const
{
    return flag;
}
}   // namespace f4m_1401d1c60

// @f4 0x1401d1c60
// BSShaderProperty::QEffectShaderData   bsshaderproperty.h:423
namespace f4m_1401d1c70 {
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
    void* unk50;
};

void* BSShaderProperty_QEffectShaderData(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1401d1c70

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

// @f4 0x1401d1c80
// BSSystemFile::Read   bssystemfile.h:124
namespace f4m_1401d1c90 {
extern "C" {
    
    int32_t BSSystemFile_DoRead();
}














void BSSystemFile_Read(int32_t* out_val) {
    int32_t result = BSSystemFile_DoRead();
    
    
    out_val[0] &= 0x80000000;
    
    
    out_val[0] |= result;
}
}   // namespace f4m_1401d1c90

// @f4 0x1401d1d10
// NiAlphaProperty::SetAlphaBlending   nialphaproperty.inl:29
namespace f4m_1401d1d20 {
void NiAlphaProperty_SetAlphaBlending(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_1401d1d20

// @f4 0x1401d1d30
// NiAlphaProperty::SetAlphaTesting   nialphaproperty.inl:66
namespace f4m_1401d1d40 {
extern "C" void NiAlphaProperty_SetAlphaTesting(void* rcx, uint8_t r8)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}
}   // namespace f4m_1401d1d40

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

// @f4 0x1401d1d80
// NiTFlags<unsigned short,NiProperty>::SetBit   niflags.h:43
namespace f4m_1401d1d90 {
void NiTFlags_SetBit(uint16_t* value, bool enable, uint16_t mask)
{
    if (enable)
        *value |= mask;
    else
        *value &= ~mask;
}
}   // namespace f4m_1401d1d90

// @f4 0x1401d1da0
// NiAlphaProperty::SetBit   nialphaproperty.h:41
namespace f4m_1401d1db0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint16_t flags;
};

void NiAlphaProperty_SetBit(Object* object, bool enable, uint16_t mask)
{
    if (enable)
        object->flags |= mask;
    else
        object->flags &= ~mask;
}
}   // namespace f4m_1401d1db0

// @f4 0x1401d1dc0
// NiAlphaProperty::SetDestBlendMode   nialphaproperty.inl:52
namespace f4m_1401d1dd0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint16_t flags;
};

void NiAlphaProperty_SetDestBlendMode(Object* object, uint16_t value)
{
    value <<= 5;
    object->flags &= 0xfe1f;
    object->flags |= value;
}
}   // namespace f4m_1401d1dd0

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

// @f4 0x1401d1eb0
// NiAlphaProperty::SetSrcBlendMode   nialphaproperty.inl:40
namespace f4m_1401d1ec0 {
uint32_t NiAlphaProperty_SetSrcBlendMode(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x28) & static_cast<uint16_t>(0xffe1));
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x28) | (static_cast<uint16_t>(arg2) + static_cast<uint16_t>(arg2)));
    return 0xffe1;
}
}   // namespace f4m_1401d1ec0

// @f4 0x1401d1ed0
// NiAlphaProperty::SetTestMode   nialphaproperty.inl:78
namespace f4m_1401d1ee0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint16_t flags;
};

void NiAlphaProperty_SetTestMode(Object* object, uint16_t bits)
{
    object->flags = (object->flags & 0xe3ff) | (bits << 0xa);
}
}   // namespace f4m_1401d1ee0

// @f4 0x1401d1ef0
// NiAlphaProperty::Type   nialphaproperty.inl:134
namespace f4m_1401d1f00 {
class NiAlphaProperty;

int NiAlphaProperty_Type(const NiAlphaProperty*)
{
    return 0;
}
}   // namespace f4m_1401d1f00

// @f4 0x1401d1f50
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Eos   xstring:2217
namespace f4m_1401d1f60 {
struct StringBuffer {
    uint8_t* data;
    uint8_t pad8[0x8];
    uint64_t size;
    uint64_t capacity;
};

void std_basic_string_Eos(StringBuffer* s, uint64_t length)
{
    s->size = length;
    uint8_t* p = s->capacity >= 0x10 ? s->data : (uint8_t*)s;
    p[length] = 0;
}
}   // namespace f4m_1401d1f60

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

// @f4 0x1401d2090
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Tidy   xstring:2253
namespace f4m_1401d20a0 {
struct String {
    uint8_t* data;
    uint8_t pad8[0x8];
    uint64_t size;
    uint64_t capacity;

    void std_basic_string_Tidy(bool _Built, uint64_t _Newsize);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void memcpy_f(void*, void*, uint64_t);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void String::std_basic_string_Tidy(bool _Built, uint64_t _Newsize)
{
    if (_Built && 0x10 <= capacity)
    {
        uint8_t* ptr = data;
        if (1 <= _Newsize)
            memcpy_f(this, ptr, _Newsize);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
    }
    capacity = 0xf;
    size = _Newsize;
    ((uint8_t*)_Newsize)[(uintptr_t)this] = 0;
}
}   // namespace f4m_1401d20a0

// @f4 0x1401d21f0
// std::deque<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo> >::_Tidy   deque:1857
namespace f4m_1401d2200 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

static inline void Free_1401d2200(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct String_1401d2200
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;
    uint64_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* p = ptr;
            Free_1401d2200(p);
        }
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

struct Entry_1401d2200
{
    char pad00[0x18];
    String_1401d2200 name;      // 0x18
};

struct EntryDeque_1401d2200
{
    void* proxy;                // 0x00
    Entry_1401d2200** map;      // 0x08
    uint64_t mapSize;           // 0x10
    uint64_t offset;            // 0x18
    uint64_t size;              // 0x20

    enum { BlockSize = 1 };

    bool empty() const { return size == 0; }
    uint64_t GetBlock(uint64_t off) const { return (off / BlockSize) & (mapSize - 1); }
    void pop_back()
    {
        if (!empty())
        {
            uint64_t newOffset = size + offset - 1;
            uint64_t block = GetBlock(newOffset);
            (map[block] + newOffset % BlockSize)->name.Tidy();
            if (--size == 0)
                offset = 0;
        }
    }

    void std_deque_Tidy_2();
};

void EntryDeque_1401d2200::std_deque_Tidy_2()
{
    while (!empty())
        pop_back();
    for (uint64_t count = mapSize; count > 0;)
    {
        --count;
        if (map[count])
            Free_1401d2200(map[count]);
    }
    if (map)
        Free_1401d2200(map);
    mapSize = 0;
    map = 0;
}
}   // namespace f4m_1401d2200

// @f4 0x1401d2350
// std::char_traits<char>::copy   iosfwd:528
namespace f4m_1401d2360 {
uint64_t memcpy_f();

uint64_t std_char_traits_copy(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return arg1;
    }
    memcpy_f();
    return arg1;
}
}   // namespace f4m_1401d2360

// @f4 0x1401d2370
// std::_Wrap_alloc<std::allocator<char> >::deallocate   xmemory0:886
namespace f4m_1401d2380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2380

// @f4 0x1401d23b0
// std::_Wrap_alloc<std::allocator<Json::Value * *> >::deallocate   xmemory0:886
namespace f4m_1401d23c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d23c0

// @f4 0x1401d23f0
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *> >::deallocate   xmemory0:886
namespace f4m_1401d2400 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2400

// @f4 0x1401d2430
// std::_Wrap_alloc<std::allocator<Json::Value *> >::deallocate   xmemory0:886
namespace f4m_1401d2440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2440

// @f4 0x1401d2470
// std::_Wrap_alloc<std::allocator<std::_Container_proxy> >::deallocate   xmemory0:886
namespace f4m_1401d2480 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2480

// @f4 0x1401d24b0
// std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> >::deallocate   xmemory0:886
namespace f4m_1401d24c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d24c0

// @f4 0x1401d24f0
// std::allocator<char>::deallocate   xmemory0:585
namespace f4m_1401d2500 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2500

// @f4 0x1401d2530
// std::allocator<Json::Value * *>::deallocate   xmemory0:585
namespace f4m_1401d2540 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2540

// @f4 0x1401d2570
// std::allocator<Json::Reader::ErrorInfo *>::deallocate   xmemory0:585
namespace f4m_1401d2580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2580

// @f4 0x1401d25b0
// std::allocator<Json::Value *>::deallocate   xmemory0:585
namespace f4m_1401d25c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d25c0

// @f4 0x1401d25f0
// std::allocator<std::_Container_proxy>::deallocate   xmemory0:585
namespace f4m_1401d2600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2600

// @f4 0x1401d2630
// std::allocator<Json::Reader::ErrorInfo>::deallocate   xmemory0:585
namespace f4m_1401d2640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2640

// @f4 0x1429afa40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429afa50 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429afa50

// @f4 0x1429afa50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429afa60 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429afa60

// @f4 0x1429afa60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429afa70 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429afa70

// @f4 0x1429afa70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429afa80 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429afa80

// @f4 0x1429afa80
// FixedStrings::`dynamic initializer for 'ActorMobilityNotFullyCrippled''   globalfunc.cpp:1725
namespace f4m_1429afa90 {
struct BSFixedString;
extern BSFixedString FixedStrings_ActorMobilityNotFullyCrippled;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_ActorMobilityNotFullyCrippled();
int atexit_f(void (*function)());

// Builds the global "bActorMobilityNotFullyCrippled" string and schedules its release.  src: STRING "bActorMobilityNotFullyCrippled"
int FixedStrings_init_ActorMobilityNotFullyCrippled()
{
    BSFixedString_ctor(&FixedStrings_ActorMobilityNotFullyCrippled, "bActorMobilityNotFullyCrippled");
    return atexit_f(FixedStrings_destroy_ActorMobilityNotFullyCrippled);
}
}   // namespace f4m_1429afa90

// @f4 0x1429afab0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429afac0 {
extern char EmptyIdentifierSC_f;
void SubgraphIdentifier_ctor(void *object, int value);

void SubgraphDataUtils_init_EmptyIdentifierSC() { SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0); }
}   // namespace f4m_1429afac0

// @f4 0x1429afac0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429afad0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429afad0

// @f4 0x1429afae0
// FixedStrings::`dynamic initializer for 'strActorResponse''   globalfunc.cpp:1651
namespace f4m_1429afaf0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strActorResponse;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strActorResponse();
int atexit_f(void (*function)());

// Builds the global "ActorResponse" string and schedules its release.  src: STRING "ActorResponse"
int FixedStrings_init_strActorResponse()
{
    BSFixedString_ctor(&FixedStrings_strActorResponse, "ActorResponse");
    return atexit_f(FixedStrings_destroy_strActorResponse);
}
}   // namespace f4m_1429afaf0

// @f4 0x1429afb10
// FixedStrings::`dynamic initializer for 'strAimCrippleWobble''   globalfunc.cpp:1724
namespace f4m_1429afb20 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimCrippleWobble;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimCrippleWobble();
int atexit_f(void (*function)());

// Builds the global "fCrippledWobbleWeight" string and schedules its release.  src: STRING "fCrippledWobbleWeight"
int FixedStrings_init_strAimCrippleWobble()
{
    BSFixedString_ctor(&FixedStrings_strAimCrippleWobble, "fCrippledWobbleWeight");
    return atexit_f(FixedStrings_destroy_strAimCrippleWobble);
}
}   // namespace f4m_1429afb20

// @f4 0x1429afb40
// FixedStrings::`dynamic initializer for 'strAimHeadingCurrent''   globalfunc.cpp:1699
namespace f4m_1429afb50 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimHeadingCurrent;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimHeadingCurrent();
int atexit_f(void (*function)());

// Builds the global "AimHeadingCurrent" string and schedules its release.  src: STRING "AimHeadingCurrent"
int FixedStrings_init_strAimHeadingCurrent()
{
    BSFixedString_ctor(&FixedStrings_strAimHeadingCurrent, "AimHeadingCurrent");
    return atexit_f(FixedStrings_destroy_strAimHeadingCurrent);
}
}   // namespace f4m_1429afb50

// @f4 0x1429afb70
// FixedStrings::`dynamic initializer for 'strAimHeadingMaxLeft''   globalfunc.cpp:1695
namespace f4m_1429afb80 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimHeadingMaxLeft;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimHeadingMaxLeft();
int atexit_f(void (*function)());

// Builds the global "AimHeadingMaxCCW" string and schedules its release.  src: STRING "AimHeadingMaxCCW"
int FixedStrings_init_strAimHeadingMaxLeft()
{
    BSFixedString_ctor(&FixedStrings_strAimHeadingMaxLeft, "AimHeadingMaxCCW");
    return atexit_f(FixedStrings_destroy_strAimHeadingMaxLeft);
}
}   // namespace f4m_1429afb80

// @f4 0x1429afba0
// FixedStrings::`dynamic initializer for 'strAimHeadingMaxRight''   globalfunc.cpp:1696
namespace f4m_1429afbb0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimHeadingMaxRight;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimHeadingMaxRight();
int atexit_f(void (*function)());

// Builds the global "AimHeadingMaxCW" string and schedules its release.  src: STRING "AimHeadingMaxCW"
int FixedStrings_init_strAimHeadingMaxRight()
{
    BSFixedString_ctor(&FixedStrings_strAimHeadingMaxRight, "AimHeadingMaxCW");
    return atexit_f(FixedStrings_destroy_strAimHeadingMaxRight);
}
}   // namespace f4m_1429afbb0

// @f4 0x1429afbd0
// FixedStrings::`dynamic initializer for 'strAimLookingCurrent''   globalfunc.cpp:1700
namespace f4m_1429afbe0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimLookingCurrent;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimLookingCurrent();
int atexit_f(void (*function)());

// Builds the global "AimPitchCurrent" string and schedules its release.  src: STRING "AimPitchCurrent"
int FixedStrings_init_strAimLookingCurrent()
{
    BSFixedString_ctor(&FixedStrings_strAimLookingCurrent, "AimPitchCurrent");
    return atexit_f(FixedStrings_destroy_strAimLookingCurrent);
}
}   // namespace f4m_1429afbe0

// @f4 0x1429afc00
// FixedStrings::`dynamic initializer for 'strAimLookingMaxDown''   globalfunc.cpp:1698
namespace f4m_1429afc10 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimLookingMaxDown;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimLookingMaxDown();
int atexit_f(void (*function)());

// Builds the global "AimPitchMaxDown" string and schedules its release.  src: STRING "AimPitchMaxDown"
int FixedStrings_init_strAimLookingMaxDown()
{
    BSFixedString_ctor(&FixedStrings_strAimLookingMaxDown, "AimPitchMaxDown");
    return atexit_f(FixedStrings_destroy_strAimLookingMaxDown);
}
}   // namespace f4m_1429afc10

// @f4 0x1429afc30
// FixedStrings::`dynamic initializer for 'strAimLookingMaxUp''   globalfunc.cpp:1697
namespace f4m_1429afc40 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimLookingMaxUp;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimLookingMaxUp();
int atexit_f(void (*function)());

// Builds the global "AimPitchMaxUp" string and schedules its release.  src: STRING "AimPitchMaxUp"
int FixedStrings_init_strAimLookingMaxUp()
{
    BSFixedString_ctor(&FixedStrings_strAimLookingMaxUp, "AimPitchMaxUp");
    return atexit_f(FixedStrings_destroy_strAimLookingMaxUp);
}
}   // namespace f4m_1429afc40

// @f4 0x1429afc60
// FixedStrings::`dynamic initializer for 'strAimSightsName''   globalfunc.cpp:1594
namespace f4m_1429afc70 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimSightsName;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimSightsName();
int atexit_f(void (*function)());

// Builds the global "AimSight" string and schedules its release.  src: STRING "AimSight"
int FixedStrings_init_strAimSightsName()
{
    BSFixedString_ctor(&FixedStrings_strAimSightsName, "AimSight");
    return atexit_f(FixedStrings_destroy_strAimSightsName);
}
}   // namespace f4m_1429afc70

// @f4 0x1429afc90
// FixedStrings::`dynamic initializer for 'strAimWobble''   globalfunc.cpp:1722
namespace f4m_1429afca0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimWobble;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimWobble();
int atexit_f(void (*function)());

// Builds the global "AimWobble" string and schedules its release.  src: STRING "AimWobble"
int FixedStrings_init_strAimWobble()
{
    BSFixedString_ctor(&FixedStrings_strAimWobble, "AimWobble");
    return atexit_f(FixedStrings_destroy_strAimWobble);
}
}   // namespace f4m_1429afca0

// @f4 0x1429afcc0
// FixedStrings::`dynamic initializer for 'strAimWobbleSpeedMult''   globalfunc.cpp:1723
namespace f4m_1429afcd0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimWobbleSpeedMult;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAimWobbleSpeedMult();
int atexit_f(void (*function)());

// Builds the global "AimWobbleSpeedMult" string and schedules its release.  src: STRING "AimWobbleSpeedMult"
int FixedStrings_init_strAimWobbleSpeedMult()
{
    BSFixedString_ctor(&FixedStrings_strAimWobbleSpeedMult, "AimWobbleSpeedMult");
    return atexit_f(FixedStrings_destroy_strAimWobbleSpeedMult);
}
}   // namespace f4m_1429afcd0

// @f4 0x1429afcf0
// FixedStrings::`dynamic initializer for 'strAllowRotation''   globalfunc.cpp:1689
namespace f4m_1429afd00 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAllowRotation;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAllowRotation();
int atexit_f(void (*function)());

// Builds the global "bAllowRotation" string and schedules its release.  src: STRING "bAllowRotation"
int FixedStrings_init_strAllowRotation()
{
    BSFixedString_ctor(&FixedStrings_strAllowRotation, "bAllowRotation");
    return atexit_f(FixedStrings_destroy_strAllowRotation);
}
}   // namespace f4m_1429afd00

// @f4 0x1429afd20
// FixedStrings::`dynamic initializer for 'strAmmoMultiple''   globalfunc.cpp:1620
namespace f4m_1429afd30 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAmmoMultiple;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAmmoMultiple();
int atexit_f(void (*function)());

// Builds the global "AmmoMultiple" string and schedules its release.  src: STRING "AmmoMultiple"
int FixedStrings_init_strAmmoMultiple()
{
    BSFixedString_ctor(&FixedStrings_strAmmoMultiple, "AmmoMultiple");
    return atexit_f(FixedStrings_destroy_strAmmoMultiple);
}
}   // namespace f4m_1429afd30

// @f4 0x1429afd50
// FixedStrings::`dynamic initializer for 'strAmmoSingle''   globalfunc.cpp:1619
namespace f4m_1429afd60 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAmmoSingle;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAmmoSingle();
int atexit_f(void (*function)());

// Builds the global "AmmoSingle" string and schedules its release.  src: STRING "AmmoSingle"
int FixedStrings_init_strAmmoSingle()
{
    BSFixedString_ctor(&FixedStrings_strAmmoSingle, "AmmoSingle");
    return atexit_f(FixedStrings_destroy_strAmmoSingle);
}
}   // namespace f4m_1429afd60

// @f4 0x1429afd80
// FixedStrings::`dynamic initializer for 'strAnimObjDraw''   globalfunc.cpp:1750
namespace f4m_1429afd90 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimObjDraw;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAnimObjDraw();
int atexit_f(void (*function)());

// Builds the global "AnimObjDraw" string and schedules its release.  src: STRING "AnimObjDraw"
int FixedStrings_init_strAnimObjDraw()
{
    BSFixedString_ctor(&FixedStrings_strAnimObjDraw, "AnimObjDraw");
    return atexit_f(FixedStrings_destroy_strAnimObjDraw);
}
}   // namespace f4m_1429afd90

// @f4 0x1429afdb0
// FixedStrings::`dynamic initializer for 'strAnimObjLoad''   globalfunc.cpp:1749
namespace f4m_1429afdc0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimObjLoad;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAnimObjLoad();
int atexit_f(void (*function)());

// Builds the global "AnimObjLoad" string and schedules its release.  src: STRING "AnimObjLoad"
int FixedStrings_init_strAnimObjLoad()
{
    BSFixedString_ctor(&FixedStrings_strAnimObjLoad, "AnimObjLoad");
    return atexit_f(FixedStrings_destroy_strAnimObjLoad);
}
}   // namespace f4m_1429afdc0

// @f4 0x1429afde0
// FixedStrings::`dynamic initializer for 'strAnimVariableScaleName''   globalfunc.cpp:1628
namespace f4m_1429afdf0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimVariableScaleName;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAnimVariableScaleName();
int atexit_f(void (*function)());

// Builds the global "fScale" string and schedules its release.  src: STRING "fScale"
int FixedStrings_init_strAnimVariableScaleName()
{
    BSFixedString_ctor(&FixedStrings_strAnimVariableScaleName, "fScale");
    return atexit_f(FixedStrings_destroy_strAnimVariableScaleName);
}
}   // namespace f4m_1429afdf0

// @f4 0x1429afe10
// FixedStrings::`dynamic initializer for 'strAnimationDriven''   globalfunc.cpp:1688
namespace f4m_1429afe20 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimationDriven;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAnimationDriven();
int atexit_f(void (*function)());

// Builds the global "bAnimationDriven" string and schedules its release.  src: STRING "bAnimationDriven"
int FixedStrings_init_strAnimationDriven()
{
    BSFixedString_ctor(&FixedStrings_strAnimationDriven, "bAnimationDriven");
    return atexit_f(FixedStrings_destroy_strAnimationDriven);
}
}   // namespace f4m_1429afe20

// @f4 0x1429afe40
// FixedStrings::`dynamic initializer for 'strArmorModBodyPartPropName''   globalfunc.cpp:1729
namespace f4m_1429afe50 {
struct BSFixedString;
extern BSFixedString FixedStrings_strArmorModBodyPartPropName;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strArmorModBodyPartPropName();
int atexit_f(void (*function)());

// Builds the global "ebBodyPart" string and schedules its release.  src: STRING "ebBodyPart"
int FixedStrings_init_strArmorModBodyPartPropName()
{
    BSFixedString_ctor(&FixedStrings_strArmorModBodyPartPropName, "ebBodyPart");
    return atexit_f(FixedStrings_destroy_strArmorModBodyPartPropName);
}
}   // namespace f4m_1429afe50

// @f4 0x1429afe70
// FixedStrings::`dynamic initializer for 'strArrow0''   globalfunc.cpp:1597
namespace f4m_1429afe80 {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrow0;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strArrow0();
int atexit_f(void (*function)());

// Builds the global "Arrow:0" string and schedules its release.  src: STRING "Arrow:0"
int FixedStrings_init_strArrow0()
{
    BSFixedString_ctor(&FixedStrings_strArrow0, "Arrow:0");
    return atexit_f(FixedStrings_destroy_strArrow0);
}
}   // namespace f4m_1429afe80

// @f4 0x1429afea0
// FixedStrings::`dynamic initializer for 'strArrow''   globalfunc.cpp:1586
namespace f4m_1429afeb0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrow;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strArrow();
int atexit_f(void (*function)());

// Builds the global "Arrow" string and schedules its release.  src: STRING "Arrow"
int FixedStrings_init_strArrow()
{
    BSFixedString_ctor(&FixedStrings_strArrow, "Arrow");
    return atexit_f(FixedStrings_destroy_strArrow);
}
}   // namespace f4m_1429afeb0

// @f4 0x1429afed0
// FixedStrings::`dynamic initializer for 'strArrowQuiver''   globalfunc.cpp:1587
namespace f4m_1429afee0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrowQuiver;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strArrowQuiver();
int atexit_f(void (*function)());

// Builds the global "ArrowQuiver" string and schedules its release.  src: STRING "ArrowQuiver"
int FixedStrings_init_strArrowQuiver()
{
    BSFixedString_ctor(&FixedStrings_strArrowQuiver, "ArrowQuiver");
    return atexit_f(FixedStrings_destroy_strArrowQuiver);
}
}   // namespace f4m_1429afee0

// @f4 0x1429aff00
// FixedStrings::`dynamic initializer for 'strArrowRelease''   globalfunc.cpp:1658
namespace f4m_1429aff10 {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrowRelease;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strArrowRelease();
int atexit_f(void (*function)());

// Builds the global "arrowRelease" string and schedules its release.  src: STRING "arrowRelease"
int FixedStrings_init_strArrowRelease()
{
    BSFixedString_ctor(&FixedStrings_strArrowRelease, "arrowRelease");
    return atexit_f(FixedStrings_destroy_strArrowRelease);
}
}   // namespace f4m_1429aff10

// @f4 0x1429aff30
// FixedStrings::`dynamic initializer for 'strAttachLight''   globalfunc.cpp:1590
namespace f4m_1429aff40 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttachLight;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAttachLight();
int atexit_f(void (*function)());

// Builds the global "p-AttachLight" string and schedules its release.  src: STRING "p-AttachLight"
int FixedStrings_init_strAttachLight()
{
    BSFixedString_ctor(&FixedStrings_strAttachLight, "p-AttachLight");
    return atexit_f(FixedStrings_destroy_strAttachLight);
}
}   // namespace f4m_1429aff40

// @f4 0x1429aff60
// FixedStrings::`dynamic initializer for 'strAttachLightOverride''   globalfunc.cpp:1591
namespace f4m_1429aff70 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttachLightOverride;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAttachLightOverride();
int atexit_f(void (*function)());

// Builds the global "p-AttachLightOverride" string and schedules its release.  src: STRING "p-AttachLightOverride"
int FixedStrings_init_strAttachLightOverride()
{
    BSFixedString_ctor(&FixedStrings_strAttachLightOverride, "p-AttachLightOverride");
    return atexit_f(FixedStrings_destroy_strAttachLightOverride);
}
}   // namespace f4m_1429aff70

// @f4 0x1429aff90
// FixedStrings::`dynamic initializer for 'strAttachSound''   globalfunc.cpp:1565
namespace f4m_1429affa0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttachSound;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAttachSound();
int atexit_f(void (*function)());

// Builds the global "AttachSound" string and schedules its release.  src: STRING "AttachSound"
int FixedStrings_init_strAttachSound()
{
    BSFixedString_ctor(&FixedStrings_strAttachSound, "AttachSound");
    return atexit_f(FixedStrings_destroy_strAttachSound);
}
}   // namespace f4m_1429affa0

// @f4 0x1429affc0
// FixedStrings::`dynamic initializer for 'strAttackStopEvent''   globalfunc.cpp:1726
namespace f4m_1429affd0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttackStopEvent;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void FixedStrings_destroy_strAttackStopEvent();
int atexit_f(void (*function)());

// Builds the global "attackStop" string and schedules its release.  src: STRING "attackStop"
int FixedStrings_init_strAttackStopEvent()
{
    BSFixedString_ctor(&FixedStrings_strAttackStopEvent, "attackStop");
    return atexit_f(FixedStrings_destroy_strAttackStopEvent);
}
}   // namespace f4m_1429affd0

// @f4 0x1429afff0
// FixedStrings::`dynamic initializer for 'strAttackWinEnd''   globalfunc.cpp:1673
namespace f4m_1429b0000 {
class BSFixedString;

extern BSFixedString FixedStrings_strAttackWinEnd;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strAttackWinEnd();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strAttackWinEnd()
{
    BSFixedString_ctor(&FixedStrings_strAttackWinEnd, "AttackWinEnd");
    atexit_f(FixedStrings_destroy_strAttackWinEnd);
}
}   // namespace f4m_1429b0000

// @f4 0x1429b0020
// FixedStrings::`dynamic initializer for 'strAttackWinStart''   globalfunc.cpp:1672
namespace f4m_1429b0030 {
class BSFixedString;

extern BSFixedString FixedStrings_strAttackWinStart;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strAttackWinStart();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strAttackWinStart()
{
    BSFixedString_ctor(&FixedStrings_strAttackWinStart, "AttackWinStart");
    atexit_f(FixedStrings_destroy_strAttackWinStart);
}
}   // namespace f4m_1429b0030

// @f4 0x1429b0050
// FixedStrings::`dynamic initializer for 'strAxeBone''   globalfunc.cpp:1579
namespace f4m_1429b0060 {
class BSFixedString;

extern BSFixedString FixedStrings_strAxeBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strAxeBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strAxeBone()
{
    BSFixedString_ctor(&FixedStrings_strAxeBone, "WeaponAxe");
    atexit_f(FixedStrings_destroy_strAxeBone);
}
}   // namespace f4m_1429b0060

// @f4 0x1429b0080
// FixedStrings::`dynamic initializer for 'strBackpack''   globalfunc.cpp:1600
namespace f4m_1429b0090 {
class BSFixedString;

extern BSFixedString FixedStrings_strBackpack;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strBackpack();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strBackpack()
{
    BSFixedString_ctor(&FixedStrings_strBackpack, "Backpack");
    atexit_f(FixedStrings_destroy_strBackpack);
}
}   // namespace f4m_1429b0090

// @f4 0x1429b00b0
// FixedStrings::`dynamic initializer for 'strBip01Spine2''   globalfunc.cpp:1563
namespace f4m_1429b00c0 {
extern unsigned char FixedStrings_strBip01Spine2[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void FixedStrings_destroy_strBip01Spine2();

void FixedStrings_init_strBip01Spine2()
{
    BSFixedString_ctor(FixedStrings_strBip01Spine2, "NPC Spine2 [Spn2]");
    atexit_f(FixedStrings_destroy_strBip01Spine2);
}
}   // namespace f4m_1429b00c0

// @f4 0x1429b00e0
// FixedStrings::`dynamic initializer for 'strBip01Spine''   globalfunc.cpp:1562
namespace f4m_1429b00f0 {
// FixedStrings_init_strBip01Spine: static initialiser for the "NPC Spine [Spn0]" node name string; schedules its
// release at exit.

extern BSFixedString FixedStrings_strBip01Spine;

BSFixedString* BSFixedString_ctor(BSFixedString* a_string, const char* a_text);
void FixedStrings_destroy_strBip01Spine();
int atexit_f(void (*a_function)());

int FixedStrings_init_strBip01Spine()
{
    BSFixedString_ctor(&FixedStrings_strBip01Spine, "NPC Spine [Spn0]");
    return atexit_f(FixedStrings_destroy_strBip01Spine);
}
}   // namespace f4m_1429b00f0

// @f4 0x1429b0110
// FixedStrings::`dynamic initializer for 'strBlastRadiusNode''   globalfunc.cpp:1602
namespace f4m_1429b0120 {
class BSFixedString;

extern BSFixedString FixedStrings_strBlastRadiusNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strBlastRadiusNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strBlastRadiusNode()
{
    BSFixedString_ctor(&FixedStrings_strBlastRadiusNode, "BlastRadiusNode");
    atexit_f(FixedStrings_destroy_strBlastRadiusNode);
}
}   // namespace f4m_1429b0120

// @f4 0x1429b0140
// FixedStrings::`dynamic initializer for 'strBodyMorphOffset''   globalfunc.cpp:1621
namespace f4m_1429b0150 {
class BSFixedString;

extern BSFixedString FixedStrings_strBodyMorphOffset;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strBodyMorphOffset();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strBodyMorphOffset()
{
    BSFixedString_ctor(&FixedStrings_strBodyMorphOffset, "fBodyMorphOffset");
    atexit_f(FixedStrings_destroy_strBodyMorphOffset);
}
}   // namespace f4m_1429b0150

// @f4 0x1429b0170
// FixedStrings::`dynamic initializer for 'strBowBone''   globalfunc.cpp:1583
namespace f4m_1429b0180 {
class BSFixedString;

extern BSFixedString FixedStrings_strBowBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strBowBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strBowBone()
{
    BSFixedString_ctor(&FixedStrings_strBowBone, "WeaponBow");
    atexit_f(FixedStrings_destroy_strBowBone);
}
}   // namespace f4m_1429b0180

// @f4 0x1429b01a0
// FixedStrings::`dynamic initializer for 'strBowZoom''   globalfunc.cpp:1643
namespace f4m_1429b01b0 {
class BSFixedString;

extern BSFixedString FixedStrings_strBowZoom;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strBowZoom();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strBowZoom()
{
    BSFixedString_ctor(&FixedStrings_strBowZoom, "BowZoom");
    atexit_f(FixedStrings_destroy_strBowZoom);
}
}   // namespace f4m_1429b01b0

// @f4 0x1429b01d0
// FixedStrings::`dynamic initializer for 'strCameraControlNode''   globalfunc.cpp:1615
namespace f4m_1429b01e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strCameraControlNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strCameraControlNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strCameraControlNode()
{
    BSFixedString_ctor(&FixedStrings_strCameraControlNode, "Camera Control");
    atexit_f(FixedStrings_destroy_strCameraControlNode);
}
}   // namespace f4m_1429b01e0

// @f4 0x1429b0200
// FixedStrings::`dynamic initializer for 'strCloseString''   globalfunc.cpp:1572
namespace f4m_1429b0210 {
class BSFixedString;

extern BSFixedString FixedStrings_strCloseString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strCloseString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strCloseString()
{
    BSFixedString_ctor(&FixedStrings_strCloseString, "Close");
    atexit_f(FixedStrings_destroy_strCloseString);
}
}   // namespace f4m_1429b0210

// @f4 0x1429b0230
// FixedStrings::`dynamic initializer for 'strConstraintOffset''   globalfunc.cpp:1702
namespace f4m_1429b0240 {
class BSFixedString;

extern BSFixedString FixedStrings_strConstraintOffset;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strConstraintOffset();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strConstraintOffset()
{
    BSFixedString_ctor(&FixedStrings_strConstraintOffset, "ConstraintOffset");
    atexit_f(FixedStrings_destroy_strConstraintOffset);
}
}   // namespace f4m_1429b0240

// @f4 0x1429b0260
// FixedStrings::`dynamic initializer for 'strCrashLand''   globalfunc.cpp:1649
namespace f4m_1429b0270 {
class BSFixedString;

extern BSFixedString FixedStrings_strCrashLand;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strCrashLand();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strCrashLand()
{
    BSFixedString_ctor(&FixedStrings_strCrashLand, "bCrashLand");
    atexit_f(FixedStrings_destroy_strCrashLand);
}
}   // namespace f4m_1429b0270

// @f4 0x1429b0290
// FixedStrings::`dynamic initializer for 'strCullBoneEvent''   globalfunc.cpp:1740
namespace f4m_1429b02a0 {
class BSFixedString;

extern BSFixedString FixedStrings_strCullBoneEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strCullBoneEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strCullBoneEvent()
{
    BSFixedString_ctor(&FixedStrings_strCullBoneEvent, "CullBone");
    atexit_f(FixedStrings_destroy_strCullBoneEvent);
}
}   // namespace f4m_1429b02a0

// @f4 0x1429b02c0
// FixedStrings::`dynamic initializer for 'strDVPG''   globalfunc.cpp:1573
namespace f4m_1429b02d0 {
class BSFixedString;

extern BSFixedString FixedStrings_strDVPG;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDVPG();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDVPG()
{
    BSFixedString_ctor(&FixedStrings_strDVPG, "DVPG");
    atexit_f(FixedStrings_destroy_strDVPG);
}
}   // namespace f4m_1429b02d0

// @f4 0x1429b02f0
// FixedStrings::`dynamic initializer for 'strDaggerBone''   globalfunc.cpp:1578
namespace f4m_1429b0300 {
class BSFixedString;

extern BSFixedString FixedStrings_strDaggerBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDaggerBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDaggerBone()
{
    BSFixedString_ctor(&FixedStrings_strDaggerBone, "WeaponDagger");
    atexit_f(FixedStrings_destroy_strDaggerBone);
}
}   // namespace f4m_1429b0300

// @f4 0x1429b0320
// FixedStrings::`dynamic initializer for 'strDecal''   globalfunc.cpp:1595
namespace f4m_1429b0330 {
class BSFixedString;

extern BSFixedString FixedStrings_strDecal;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDecal();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDecal()
{
    BSFixedString_ctor(&FixedStrings_strDecal, "Decal");
    atexit_f(FixedStrings_destroy_strDecal);
}
}   // namespace f4m_1429b0330

// @f4 0x1429b0350
// FixedStrings::`dynamic initializer for 'strDecalNode''   globalfunc.cpp:1568
namespace f4m_1429b0360 {
class BSFixedString;

extern BSFixedString FixedStrings_strDecalNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDecalNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDecalNode()
{
    BSFixedString_ctor(&FixedStrings_strDecalNode, "Decal Node");
    atexit_f(FixedStrings_destroy_strDecalNode);
}
}   // namespace f4m_1429b0360

// @f4 0x1429b0380
// FixedStrings::`dynamic initializer for 'strDialogueCameraEventRefNode''   globalfunc.cpp:1746
namespace f4m_1429b0390 {
class BSFixedString;

extern BSFixedString FixedStrings_strDialogueCameraEventRefNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDialogueCameraEventRefNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDialogueCameraEventRefNode()
{
    BSFixedString_ctor(&FixedStrings_strDialogueCameraEventRefNode, "DialogueCameraEventRefNode");
    atexit_f(FixedStrings_destroy_strDialogueCameraEventRefNode);
}
}   // namespace f4m_1429b0390

// @f4 0x1429b03b0
// FixedStrings::`dynamic initializer for 'strDialogueCameraMidGroundNode''   globalfunc.cpp:1745
namespace f4m_1429b03c0 {
class BSFixedString;

extern BSFixedString FixedStrings_strDialogueCameraMidGroundNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDialogueCameraMidGroundNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDialogueCameraMidGroundNode()
{
    BSFixedString_ctor(&FixedStrings_strDialogueCameraMidGroundNode, "DialogueCameraMidGroundNode");
    atexit_f(FixedStrings_destroy_strDialogueCameraMidGroundNode);
}
}   // namespace f4m_1429b03c0

// @f4 0x1429b03e0
// FixedStrings::`dynamic initializer for 'strDialogueCameraMidLookAtNode''   globalfunc.cpp:1744
namespace f4m_1429b03f0 {
class BSFixedString;

extern BSFixedString FixedStrings_strDialogueCameraMidLookAtNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDialogueCameraMidLookAtNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDialogueCameraMidLookAtNode()
{
    BSFixedString_ctor(&FixedStrings_strDialogueCameraMidLookAtNode, "DialogueCameraMidLookAtNode");
    atexit_f(FixedStrings_destroy_strDialogueCameraMidLookAtNode);
}
}   // namespace f4m_1429b03f0

// @f4 0x1429b0410
// FixedStrings::`dynamic initializer for 'strDirection''   globalfunc.cpp:1680
namespace f4m_1429b0420 {
class BSFixedString;

extern BSFixedString FixedStrings_strDirection;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDirection();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDirection()
{
    BSFixedString_ctor(&FixedStrings_strDirection, "Direction");
    atexit_f(FixedStrings_destroy_strDirection);
}
}   // namespace f4m_1429b0420

// @f4 0x1429b0440
// FixedStrings::`dynamic initializer for 'strDirectionDegrees''   globalfunc.cpp:1727
namespace f4m_1429b0450 {
class BSFixedString;

extern BSFixedString FixedStrings_strDirectionDegrees;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDirectionDegrees();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDirectionDegrees()
{
    BSFixedString_ctor(&FixedStrings_strDirectionDegrees, "DirectionDegrees");
    atexit_f(FixedStrings_destroy_strDirectionDegrees);
}
}   // namespace f4m_1429b0450

// @f4 0x1429b0470
// FixedStrings::`dynamic initializer for 'strDismemberedLimbName''   globalfunc.cpp:1734
namespace f4m_1429b0480 {
class BSFixedString;

extern BSFixedString FixedStrings_strDismemberedLimbName;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDismemberedLimbName();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDismemberedLimbName()
{
    BSFixedString_ctor(&FixedStrings_strDismemberedLimbName, "DismemberedLimb");
    atexit_f(FixedStrings_destroy_strDismemberedLimbName);
}
}   // namespace f4m_1429b0480

// @f4 0x1429b04a0
// FixedStrings::`dynamic initializer for 'strDogNose''   globalfunc.cpp:1765
namespace f4m_1429b04b0 {
class BSFixedString;

extern BSFixedString FixedStrings_strDogNose;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strDogNose();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strDogNose()
{
    BSFixedString_ctor(&FixedStrings_strDogNose, "Dogmeat_Nose");
    atexit_f(FixedStrings_destroy_strDogNose);
}
}   // namespace f4m_1429b04b0

// @f4 0x1429b04d0
// FixedStrings::`dynamic initializer for 'strEditorMarker''   globalfunc.cpp:1585
namespace f4m_1429b04e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strEditorMarker;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strEditorMarker();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strEditorMarker()
{
    BSFixedString_ctor(&FixedStrings_strEditorMarker, "EditorMarker");
    atexit_f(FixedStrings_destroy_strEditorMarker);
}
}   // namespace f4m_1429b04e0

// @f4 0x1429b0500
// FixedStrings::`dynamic initializer for 'strEndAnim''   globalfunc.cpp:1659
namespace f4m_1429b0510 {
class BSFixedString;

extern BSFixedString FixedStrings_strEndAnim;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strEndAnim();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strEndAnim()
{
    BSFixedString_ctor(&FixedStrings_strEndAnim, "EndAnim");
    atexit_f(FixedStrings_destroy_strEndAnim);
}
}   // namespace f4m_1429b0510

// @f4 0x1429b0530
// FixedStrings::`dynamic initializer for 'strEnglish''   globalfunc.cpp:1654
namespace f4m_1429b0540 {
extern unsigned char FixedStrings_strEnglish[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void FixedStrings_destroy_strEnglish();

void FixedStrings_init_strEnglish()
{
    BSFixedString_ctor(FixedStrings_strEnglish, "en");
    atexit_f(FixedStrings_destroy_strEnglish);
}
}   // namespace f4m_1429b0540

// @f4 0x1429b0560
// FixedStrings::`dynamic initializer for 'strFemaleOffset''   globalfunc.cpp:1629
namespace f4m_1429b0570 {
class BSFixedString;

extern BSFixedString FixedStrings_strFemaleOffset;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strFemaleOffset();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strFemaleOffset()
{
    BSFixedString_ctor(&FixedStrings_strFemaleOffset, "FemaleOffset");
    atexit_f(FixedStrings_destroy_strFemaleOffset);
}
}   // namespace f4m_1429b0570

// @f4 0x1429b0590
// FixedStrings::`dynamic initializer for 'strFlameProjectileLength''   globalfunc.cpp:1692
namespace f4m_1429b05a0 {
class BSFixedString;

extern BSFixedString FixedStrings_strFlameProjectileLength;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strFlameProjectileLength();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strFlameProjectileLength()
{
    BSFixedString_ctor(&FixedStrings_strFlameProjectileLength, "fFlameProjectileLength");
    atexit_f(FixedStrings_destroy_strFlameProjectileLength);
}
}   // namespace f4m_1429b05a0

// @f4 0x1429b05c0
// FixedStrings::`dynamic initializer for 'strForwardCastPointString''   globalfunc.cpp:1758
namespace f4m_1429b05d0 {
class BSFixedString;

extern BSFixedString FixedStrings_strForwardCastPointString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strForwardCastPointString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strForwardCastPointString()
{
    BSFixedString_ctor(&FixedStrings_strForwardCastPointString, "P-WS-AutoPlace");
    atexit_f(FixedStrings_destroy_strForwardCastPointString);
}
}   // namespace f4m_1429b05d0

// @f4 0x1429b05f0
// FixedStrings::`dynamic initializer for 'strGetUpType''   globalfunc.cpp:1690
namespace f4m_1429b0600 {
class BSFixedString;

extern BSFixedString FixedStrings_strGetUpType;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strGetUpType();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strGetUpType()
{
    BSFixedString_ctor(&FixedStrings_strGetUpType, "iGetUpType");
    atexit_f(FixedStrings_destroy_strGetUpType);
}
}   // namespace f4m_1429b0600

// @f4 0x1429b0620
// FixedStrings::`dynamic initializer for 'strGraphDeleting''   globalfunc.cpp:1623
namespace f4m_1429b0630 {
class BSFixedString;

extern BSFixedString FixedStrings_strGraphDeleting;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strGraphDeleting();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strGraphDeleting()
{
    BSFixedString_ctor(&FixedStrings_strGraphDeleting, "GraphDeleting");
    atexit_f(FixedStrings_destroy_strGraphDeleting);
}
}   // namespace f4m_1429b0630

// @f4 0x1429b0650
// FixedStrings::`dynamic initializer for 'strHavokDynamicEvent''   globalfunc.cpp:1701
namespace f4m_1429b0660 {
class BSFixedString;

extern BSFixedString FixedStrings_strHavokDynamicEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHavokDynamicEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHavokDynamicEvent()
{
    BSFixedString_ctor(&FixedStrings_strHavokDynamicEvent, "TurnDynamic");
    atexit_f(FixedStrings_destroy_strHavokDynamicEvent);
}
}   // namespace f4m_1429b0660

// @f4 0x1429b0680
// FixedStrings::`dynamic initializer for 'strHeadMagicNode''   globalfunc.cpp:1609
namespace f4m_1429b0690 {
class BSFixedString;

extern BSFixedString FixedStrings_strHeadMagicNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHeadMagicNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHeadMagicNode()
{
    BSFixedString_ctor(&FixedStrings_strHeadMagicNode, "Head");
    atexit_f(FixedStrings_destroy_strHeadMagicNode);
}
}   // namespace f4m_1429b0690

// @f4 0x1429b06b0
// FixedStrings::`dynamic initializer for 'strHitFrame''   globalfunc.cpp:1638
namespace f4m_1429b06c0 {
class BSFixedString;

extern BSFixedString FixedStrings_strHitFrame;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHitFrame();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHitFrame()
{
    BSFixedString_ctor(&FixedStrings_strHitFrame, "HitFrame");
    atexit_f(FixedStrings_destroy_strHitFrame);
}
}   // namespace f4m_1429b06c0

// @f4 0x1429b06e0
// FixedStrings::`dynamic initializer for 'strHitReactionBodyPart''   globalfunc.cpp:1713
namespace f4m_1429b06f0 {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionBodyPart;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHitReactionBodyPart();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHitReactionBodyPart()
{
    BSFixedString_ctor(&FixedStrings_strHitReactionBodyPart, "cHitReactionBodyPart");
    atexit_f(FixedStrings_destroy_strHitReactionBodyPart);
}
}   // namespace f4m_1429b06f0

// @f4 0x1429b0710
// FixedStrings::`dynamic initializer for 'strHitReactionDir''   globalfunc.cpp:1714
namespace f4m_1429b0720 {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionDir;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHitReactionDir();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHitReactionDir()
{
    BSFixedString_ctor(&FixedStrings_strHitReactionDir, "cHitReactionDir");
    atexit_f(FixedStrings_destroy_strHitReactionDir);
}
}   // namespace f4m_1429b0720

// @f4 0x1429b0740
// FixedStrings::`dynamic initializer for 'strHitReactionXChainTwist''   globalfunc.cpp:1709
namespace f4m_1429b0750 {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionXChainTwist;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHitReactionXChainTwist();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHitReactionXChainTwist()
{
    BSFixedString_ctor(&FixedStrings_strHitReactionXChainTwist, "XTwist");
    atexit_f(FixedStrings_destroy_strHitReactionXChainTwist);
}
}   // namespace f4m_1429b0750

// @f4 0x1429b0770
// FixedStrings::`dynamic initializer for 'strHitReactionYChainTwist''   globalfunc.cpp:1710
namespace f4m_1429b0780 {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionYChainTwist;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHitReactionYChainTwist();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHitReactionYChainTwist()
{
    BSFixedString_ctor(&FixedStrings_strHitReactionYChainTwist, "YTwist");
    atexit_f(FixedStrings_destroy_strHitReactionYChainTwist);
}
}   // namespace f4m_1429b0780

// @f4 0x1429b07a0
// FixedStrings::`dynamic initializer for 'strHitReactionZChainTwist''   globalfunc.cpp:1711
namespace f4m_1429b07b0 {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionZChainTwist;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHitReactionZChainTwist();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHitReactionZChainTwist()
{
    BSFixedString_ctor(&FixedStrings_strHitReactionZChainTwist, "ZTwist");
    atexit_f(FixedStrings_destroy_strHitReactionZChainTwist);
}
}   // namespace f4m_1429b07b0

// @f4 0x1429b07d0
// FixedStrings::`dynamic initializer for 'strHorseSaddleNode''   globalfunc.cpp:1616
namespace f4m_1429b07e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strHorseSaddleNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHorseSaddleNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHorseSaddleNode()
{
    BSFixedString_ctor(&FixedStrings_strHorseSaddleNode, "SaddleBone");
    atexit_f(FixedStrings_destroy_strHorseSaddleNode);
}
}   // namespace f4m_1429b07e0

// @f4 0x1429b0800
// FixedStrings::`dynamic initializer for 'strHorseSpeedSampled''   globalfunc.cpp:1683
namespace f4m_1429b0810 {
class BSFixedString;

extern BSFixedString FixedStrings_strHorseSpeedSampled;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHorseSpeedSampled();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHorseSpeedSampled()
{
    BSFixedString_ctor(&FixedStrings_strHorseSpeedSampled, "HorseSpeedSampled");
    atexit_f(FixedStrings_destroy_strHorseSpeedSampled);
}
}   // namespace f4m_1429b0810

// @f4 0x1429b0830
// FixedStrings::`dynamic initializer for 'strHumanoidFootIKEnable''   globalfunc.cpp:1631
namespace f4m_1429b0840 {
class BSFixedString;

extern BSFixedString FixedStrings_strHumanoidFootIKEnable;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strHumanoidFootIKEnable();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strHumanoidFootIKEnable()
{
    BSFixedString_ctor(&FixedStrings_strHumanoidFootIKEnable, "bHumanoidFootIKEnable");
    atexit_f(FixedStrings_destroy_strHumanoidFootIKEnable);
}
}   // namespace f4m_1429b0840

// @f4 0x1429b0860
// FixedStrings::`dynamic initializer for 'strIdleStopEvent''   globalfunc.cpp:1719
namespace f4m_1429b0870 {
class BSFixedString;

extern BSFixedString FixedStrings_strIdleStopEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIdleStopEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIdleStopEvent()
{
    BSFixedString_ctor(&FixedStrings_strIdleStopEvent, "IdleStop");
    atexit_f(FixedStrings_destroy_strIdleStopEvent);
}
}   // namespace f4m_1429b0870

// @f4 0x1429b0890
// FixedStrings::`dynamic initializer for 'strIdleStopTime''   globalfunc.cpp:1748
namespace f4m_1429b08a0 {
class BSFixedString;

extern BSFixedString FixedStrings_strIdleStopTime;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIdleStopTime();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIdleStopTime()
{
    BSFixedString_ctor(&FixedStrings_strIdleStopTime, "fIdleStopTime");
    atexit_f(FixedStrings_destroy_strIdleStopTime);
}
}   // namespace f4m_1429b08a0

// @f4 0x1429b08c0
// FixedStrings::`dynamic initializer for 'strImod''   globalfunc.cpp:1667
namespace f4m_1429b08d0 {
class BSFixedString;

extern BSFixedString FixedStrings_strImod;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strImod();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strImod()
{
    BSFixedString_ctor(&FixedStrings_strImod, "Imod");
    atexit_f(FixedStrings_destroy_strImod);
}
}   // namespace f4m_1429b08d0

// @f4 0x1429b08f0
// FixedStrings::`dynamic initializer for 'strInitialStumbleDirection''   globalfunc.cpp:1712
namespace f4m_1429b0900 {
// FixedStrings::`dynamic initializer for 'strInitialStumbleDirection''
// src: PDB 1.10.155

extern const char DAT_142c5ebf0[];     // "fStumbleDir"
extern unsigned char FixedStrings_strInitialStumbleDirection[];  // FixedStrings::strInitialStumbleDirection

void BSFixedString_ctor(void* fixedString, const char* text);  // BSFixedString::BSFixedString
void FixedStrings_destroy_strInitialStumbleDirection();                                     // dynamic atexit destructor
int atexit_f(void (*func)());                        // atexit

void FixedStrings_init_strInitialStumbleDirection()
{
    BSFixedString_ctor(FixedStrings_strInitialStumbleDirection, DAT_142c5ebf0);
    atexit_f(FixedStrings_destroy_strInitialStumbleDirection);
}
}   // namespace f4m_1429b0900

// @f4 0x1429b0920
// FixedStrings::`dynamic initializer for 'strInjured''   globalfunc.cpp:1647
namespace f4m_1429b0930 {
class BSFixedString;

extern BSFixedString FixedStrings_strInjured;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strInjured();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strInjured()
{
    BSFixedString_ctor(&FixedStrings_strInjured, "Injured");
    atexit_f(FixedStrings_destroy_strInjured);
}
}   // namespace f4m_1429b0930

// @f4 0x1429b0950
// FixedStrings::`dynamic initializer for 'strIsAimActive''   globalfunc.cpp:1694
namespace f4m_1429b0960 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsAimActive;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsAimActive();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsAimActive()
{
    BSFixedString_ctor(&FixedStrings_strIsAimActive, "bAimActive");
    atexit_f(FixedStrings_destroy_strIsAimActive);
}
}   // namespace f4m_1429b0960

// @f4 0x1429b0980
// FixedStrings::`dynamic initializer for 'strIsBowZoomed''   globalfunc.cpp:1644
namespace f4m_1429b0990 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsBowZoomed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsBowZoomed();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsBowZoomed()
{
    BSFixedString_ctor(&FixedStrings_strIsBowZoomed, "bBowZoomed");
    atexit_f(FixedStrings_destroy_strIsBowZoomed);
}
}   // namespace f4m_1429b0990

// @f4 0x1429b09b0
// FixedStrings::`dynamic initializer for 'strIsFemale''   globalfunc.cpp:1635
namespace f4m_1429b09c0 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsFemale;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsFemale();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsFemale()
{
    BSFixedString_ctor(&FixedStrings_strIsFemale, "bIsFemale");
    atexit_f(FixedStrings_destroy_strIsFemale);
}
}   // namespace f4m_1429b09c0

// @f4 0x1429b09e0
// FixedStrings::`dynamic initializer for 'strIsFirstPerson''   globalfunc.cpp:1630
namespace f4m_1429b09f0 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsFirstPerson;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsFirstPerson();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsFirstPerson()
{
    BSFixedString_ctor(&FixedStrings_strIsFirstPerson, "IsFirstPerson");
    atexit_f(FixedStrings_destroy_strIsFirstPerson);
}
}   // namespace f4m_1429b09f0

// @f4 0x1429b0a10
// FixedStrings::`dynamic initializer for 'strIsGraphDriven''   globalfunc.cpp:1732
namespace f4m_1429b0a20 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsGraphDriven;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsGraphDriven();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsGraphDriven()
{
    BSFixedString_ctor(&FixedStrings_strIsGraphDriven, "bGraphDriven");
    atexit_f(FixedStrings_destroy_strIsGraphDriven);
}
}   // namespace f4m_1429b0a20

// @f4 0x1429b0a40
// FixedStrings::`dynamic initializer for 'strIsInMT''   globalfunc.cpp:1742
namespace f4m_1429b0a50 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsInMT;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsInMT();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsInMT()
{
    BSFixedString_ctor(&FixedStrings_strIsInMT, "bIsInMT");
    atexit_f(FixedStrings_destroy_strIsInMT);
}
}   // namespace f4m_1429b0a50

// @f4 0x1429b0a70
// FixedStrings::`dynamic initializer for 'strIsInSneak''   globalfunc.cpp:1741
namespace f4m_1429b0a80 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsInSneak;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsInSneak();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsInSneak()
{
    BSFixedString_ctor(&FixedStrings_strIsInSneak, "iIsInSneak");
    atexit_f(FixedStrings_destroy_strIsInSneak);
}
}   // namespace f4m_1429b0a80

// @f4 0x1429b0aa0
// FixedStrings::`dynamic initializer for 'strIsLeftCastReady''   globalfunc.cpp:1636
namespace f4m_1429b0ab0 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsLeftCastReady;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsLeftCastReady();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsLeftCastReady()
{
    BSFixedString_ctor(&FixedStrings_strIsLeftCastReady, "bMLh_Ready");
    atexit_f(FixedStrings_destroy_strIsLeftCastReady);
}
}   // namespace f4m_1429b0ab0

// @f4 0x1429b0ad0
// FixedStrings::`dynamic initializer for 'strIsNPC''   globalfunc.cpp:1626
namespace f4m_1429b0ae0 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsNPC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsNPC();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsNPC()
{
    BSFixedString_ctor(&FixedStrings_strIsNPC, "IsNPC");
    atexit_f(FixedStrings_destroy_strIsNPC);
}
}   // namespace f4m_1429b0ae0

// @f4 0x1429b0b00
// FixedStrings::`dynamic initializer for 'strIsPlayer''   globalfunc.cpp:1625
namespace f4m_1429b0b10 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsPlayer;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsPlayer();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsPlayer()
{
    BSFixedString_ctor(&FixedStrings_strIsPlayer, "IsPlayer");
    atexit_f(FixedStrings_destroy_strIsPlayer);
}
}   // namespace f4m_1429b0b10

// @f4 0x1429b0b30
// FixedStrings::`dynamic initializer for 'strIsRightCastReady''   globalfunc.cpp:1637
namespace f4m_1429b0b40 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsRightCastReady;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsRightCastReady();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsRightCastReady()
{
    BSFixedString_ctor(&FixedStrings_strIsRightCastReady, "bMRh_Ready");
    atexit_f(FixedStrings_destroy_strIsRightCastReady);
}
}   // namespace f4m_1429b0b40

// @f4 0x1429b0b60
// FixedStrings::`dynamic initializer for 'strIsShouting''   globalfunc.cpp:1624
namespace f4m_1429b0b70 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsShouting;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsShouting();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsShouting()
{
    BSFixedString_ctor(&FixedStrings_strIsShouting, "IsShouting");
    atexit_f(FixedStrings_destroy_strIsShouting);
}
}   // namespace f4m_1429b0b70

// @f4 0x1429b0b90
// FixedStrings::`dynamic initializer for 'strIsVoiceReady''   globalfunc.cpp:1634
namespace f4m_1429b0ba0 {
class BSFixedString;

extern BSFixedString FixedStrings_strIsVoiceReady;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strIsVoiceReady();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strIsVoiceReady()
{
    BSFixedString_ctor(&FixedStrings_strIsVoiceReady, "bVoiceReady");
    atexit_f(FixedStrings_destroy_strIsVoiceReady);
}
}   // namespace f4m_1429b0ba0

// @f4 0x1429b0bc0
// FixedStrings::`dynamic initializer for 'strLand''   globalfunc.cpp:1648
namespace f4m_1429b0bd0 {
class BSFixedString;

extern BSFixedString FixedStrings_strLand;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLand();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLand()
{
    BSFixedString_ctor(&FixedStrings_strLand, "Land");
    atexit_f(FixedStrings_destroy_strLand);
}
}   // namespace f4m_1429b0bd0

// @f4 0x1429b0bf0
// FixedStrings::`dynamic initializer for 'strLandTypeIndex''   globalfunc.cpp:1650
namespace f4m_1429b0c00 {
class BSFixedString;

extern BSFixedString FixedStrings_strLandTypeIndex;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLandTypeIndex();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLandTypeIndex()
{
    BSFixedString_ctor(&FixedStrings_strLandTypeIndex, "LandTypeIndex");
    atexit_f(FixedStrings_destroy_strLandTypeIndex);
}
}   // namespace f4m_1429b0c00

// @f4 0x1429b0c20
// FixedStrings::`dynamic initializer for 'strLaserSightsName''   globalfunc.cpp:1593
namespace f4m_1429b0c30 {
class BSFixedString;

extern BSFixedString FixedStrings_strLaserSightsName;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLaserSightsName();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLaserSightsName()
{
    BSFixedString_ctor(&FixedStrings_strLaserSightsName, "LaserSight");
    atexit_f(FixedStrings_destroy_strLaserSightsName);
}
}   // namespace f4m_1429b0c30

// @f4 0x1429b0c50
// FixedStrings::`dynamic initializer for 'strLeft''   globalfunc.cpp:1703
namespace f4m_1429b0c60 {
class BSFixedString;

extern BSFixedString FixedStrings_strLeft;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLeft();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLeft()
{
    BSFixedString_ctor(&FixedStrings_strLeft, "Left");
    atexit_f(FixedStrings_destroy_strLeft);
}
}   // namespace f4m_1429b0c60

// @f4 0x1429b0c80
// FixedStrings::`dynamic initializer for 'strLeftGraphName''   globalfunc.cpp:1645
namespace f4m_1429b0c90 {
class BSFixedString;

extern BSFixedString FixedStrings_strLeftGraphName;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLeftGraphName();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLeftGraphName()
{
    BSFixedString_ctor(&FixedStrings_strLeftGraphName, "bLeftHand");
    atexit_f(FixedStrings_destroy_strLeftGraphName);
}
}   // namespace f4m_1429b0c90

// @f4 0x1429b0cb0
// FixedStrings::`dynamic initializer for 'strLeftMagicNode''   globalfunc.cpp:1610
namespace f4m_1429b0cc0 {
extern unsigned char FixedStrings_strLeftMagicNode[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void FixedStrings_destroy_strLeftMagicNode();

void FixedStrings_init_strLeftMagicNode()
{
    BSFixedString_ctor(FixedStrings_strLeftMagicNode, "NPC L MagicNode [LMag]");
    atexit_f(FixedStrings_destroy_strLeftMagicNode);
}
}   // namespace f4m_1429b0cc0

// @f4 0x1429b0ce0
// FixedStrings::`dynamic initializer for 'strLeftSpellRelease''   globalfunc.cpp:1655
namespace f4m_1429b0cf0 {
class BSFixedString;

extern BSFixedString FixedStrings_strLeftSpellRelease;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLeftSpellRelease();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLeftSpellRelease()
{
    BSFixedString_ctor(&FixedStrings_strLeftSpellRelease, "MLh_SpellFire_Event");
    atexit_f(FixedStrings_destroy_strLeftSpellRelease);
}
}   // namespace f4m_1429b0cf0

// @f4 0x1429b0d10
// FixedStrings::`dynamic initializer for 'strLeftWeaponSpeed''   globalfunc.cpp:1642
namespace f4m_1429b0d20 {
class BSFixedString;

extern BSFixedString FixedStrings_strLeftWeaponSpeed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLeftWeaponSpeed();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLeftWeaponSpeed()
{
    BSFixedString_ctor(&FixedStrings_strLeftWeaponSpeed, "leftWeaponSpeedMult");
    atexit_f(FixedStrings_destroy_strLeftWeaponSpeed);
}
}   // namespace f4m_1429b0d20

// @f4 0x1429b0d40
// FixedStrings::`dynamic initializer for 'strLightOff''   globalfunc.cpp:1608
namespace f4m_1429b0d50 {
class BSFixedString;

extern BSFixedString FixedStrings_strLightOff;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLightOff();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLightOff()
{
    BSFixedString_ctor(&FixedStrings_strLightOff, "##LightOff");
    atexit_f(FixedStrings_destroy_strLightOff);
}
}   // namespace f4m_1429b0d50

// @f4 0x1429b0d70
// FixedStrings::`dynamic initializer for 'strLightOn''   globalfunc.cpp:1604
namespace f4m_1429b0d80 {
class BSFixedString;

extern BSFixedString FixedStrings_strLightOn;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLightOn();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLightOn()
{
    BSFixedString_ctor(&FixedStrings_strLightOn, "##LightOn");
    atexit_f(FixedStrings_destroy_strLightOn);
}
}   // namespace f4m_1429b0d80

// @f4 0x1429b0da0
// FixedStrings::`dynamic initializer for 'strLimbNodeName''   globalfunc.cpp:1618
namespace f4m_1429b0db0 {
class BSFixedString;

extern BSFixedString FixedStrings_strLimbNodeName;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLimbNodeName();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLimbNodeName()
{
    BSFixedString_ctor(&FixedStrings_strLimbNodeName, "Severed Limbs");
    atexit_f(FixedStrings_destroy_strLimbNodeName);
}
}   // namespace f4m_1429b0db0

// @f4 0x1429b0dd0
// FixedStrings::`dynamic initializer for 'strLookAtNode''   globalfunc.cpp:1743
namespace f4m_1429b0de0 {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLookAtNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLookAtNode()
{
    BSFixedString_ctor(&FixedStrings_strLookAtNode, "LookAtNode");
    atexit_f(FixedStrings_destroy_strLookAtNode);
}
}   // namespace f4m_1429b0de0

// @f4 0x1429b0e00
// FixedStrings::`dynamic initializer for 'strLookAtOnGain''   globalfunc.cpp:1678
namespace f4m_1429b0e10 {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtOnGain;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLookAtOnGain();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLookAtOnGain()
{
    BSFixedString_ctor(&FixedStrings_strLookAtOnGain, "LookAtOnGain");
    atexit_f(FixedStrings_destroy_strLookAtOnGain);
}
}   // namespace f4m_1429b0e10

// @f4 0x1429b0e30
// FixedStrings::`dynamic initializer for 'strLookAtOnLeadIn''   globalfunc.cpp:1679
namespace f4m_1429b0e40 {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtOnLeadIn;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLookAtOnLeadIn();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLookAtOnLeadIn()
{
    BSFixedString_ctor(&FixedStrings_strLookAtOnLeadIn, "LookAtOnLeadIn");
    atexit_f(FixedStrings_destroy_strLookAtOnLeadIn);
}
}   // namespace f4m_1429b0e40

// @f4 0x1429b0e60
// FixedStrings::`dynamic initializer for 'strLookAtOutOfRange''   globalfunc.cpp:1684
namespace f4m_1429b0e70 {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtOutOfRange;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strLookAtOutOfRange();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strLookAtOutOfRange()
{
    BSFixedString_ctor(&FixedStrings_strLookAtOutOfRange, "LookAtOutOfRange");
    atexit_f(FixedStrings_destroy_strLookAtOutOfRange);
}
}   // namespace f4m_1429b0e70

// @f4 0x1429b0e90
// FixedStrings::`dynamic initializer for 'strMaceBone''   globalfunc.cpp:1580
namespace f4m_1429b0ea0 {
class BSFixedString;

extern BSFixedString FixedStrings_strMaceBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMaceBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMaceBone()
{
    BSFixedString_ctor(&FixedStrings_strMaceBone, "WeaponMace");
    atexit_f(FixedStrings_destroy_strMaceBone);
}
}   // namespace f4m_1429b0ea0

// @f4 0x1429b0ec0
// FixedStrings::`dynamic initializer for 'strMagicLeft''   globalfunc.cpp:1612
namespace f4m_1429b0ed0 {
class BSFixedString;

extern BSFixedString FixedStrings_strMagicLeft;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMagicLeft();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMagicLeft()
{
    BSFixedString_ctor(&FixedStrings_strMagicLeft, "MagicLeft");
    atexit_f(FixedStrings_destroy_strMagicLeft);
}
}   // namespace f4m_1429b0ed0

// @f4 0x1429b0ef0
// FixedStrings::`dynamic initializer for 'strMagicOther''   globalfunc.cpp:1614
namespace f4m_1429b0f00 {
class BSFixedString;

extern BSFixedString FixedStrings_strMagicOther;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMagicOther();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMagicOther()
{
    BSFixedString_ctor(&FixedStrings_strMagicOther, "MagicOther");
    atexit_f(FixedStrings_destroy_strMagicOther);
}
}   // namespace f4m_1429b0f00

// @f4 0x1429b0f20
// FixedStrings::`dynamic initializer for 'strMagicRight''   globalfunc.cpp:1613
namespace f4m_1429b0f30 {
class BSFixedString;

extern BSFixedString FixedStrings_strMagicRight;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMagicRight();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMagicRight()
{
    BSFixedString_ctor(&FixedStrings_strMagicRight, "MagicRight");
    atexit_f(FixedStrings_destroy_strMagicRight);
}
}   // namespace f4m_1429b0f30

// @f4 0x1429b0f50
// FixedStrings::`dynamic initializer for 'strMantleDistance''   globalfunc.cpp:1763
namespace f4m_1429b0f60 {
class BSFixedString;

extern BSFixedString FixedStrings_strMantleDistance;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMantleDistance();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMantleDistance()
{
    BSFixedString_ctor(&FixedStrings_strMantleDistance, "fVaultDistance");
    atexit_f(FixedStrings_destroy_strMantleDistance);
}
}   // namespace f4m_1429b0f60

// @f4 0x1429b0f80
// FixedStrings::`dynamic initializer for 'strMantleHeight''   globalfunc.cpp:1762
namespace f4m_1429b0f90 {
class BSFixedString;

extern BSFixedString FixedStrings_strMantleHeight;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMantleHeight();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMantleHeight()
{
    BSFixedString_ctor(&FixedStrings_strMantleHeight, "fVaultHeight");
    atexit_f(FixedStrings_destroy_strMantleHeight);
}
}   // namespace f4m_1429b0f90

// @f4 0x1429b0fb0
// FixedStrings::`dynamic initializer for 'strMarkerSource''   globalfunc.cpp:1588
namespace f4m_1429b0fc0 {
class BSFixedString;

extern BSFixedString FixedStrings_strMarkerSource;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMarkerSource();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMarkerSource()
{
    BSFixedString_ctor(&FixedStrings_strMarkerSource, "MarkerSource");
    atexit_f(FixedStrings_destroy_strMarkerSource);
}
}   // namespace f4m_1429b0fc0

// @f4 0x1429b0fe0
// FixedStrings::`dynamic initializer for 'strMarkerTarget''   globalfunc.cpp:1589
namespace f4m_1429b0ff0 {
class BSFixedString;

extern BSFixedString FixedStrings_strMarkerTarget;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMarkerTarget();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMarkerTarget()
{
    BSFixedString_ctor(&FixedStrings_strMarkerTarget, "MarkerTarget");
    atexit_f(FixedStrings_destroy_strMarkerTarget);
}
}   // namespace f4m_1429b0ff0

// @f4 0x1429b1010
// FixedStrings::`dynamic initializer for 'strMaxHeadTrackAngle''   globalfunc.cpp:1653
namespace f4m_1429b1020 {
class BSFixedString;

extern BSFixedString FixedStrings_strMaxHeadTrackAngle;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMaxHeadTrackAngle();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMaxHeadTrackAngle()
{
    BSFixedString_ctor(&FixedStrings_strMaxHeadTrackAngle, "LookAtHeadingMaxAngle");
    atexit_f(FixedStrings_destroy_strMaxHeadTrackAngle);
}
}   // namespace f4m_1429b1020

// @f4 0x1429b1040
// FixedStrings::`dynamic initializer for 'strModelSwapNode''   globalfunc.cpp:1569
namespace f4m_1429b1050 {
class BSFixedString;

extern BSFixedString FixedStrings_strModelSwapNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strModelSwapNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strModelSwapNode()
{
    BSFixedString_ctor(&FixedStrings_strModelSwapNode, "ModelSwapNode");
    atexit_f(FixedStrings_destroy_strModelSwapNode);
}
}   // namespace f4m_1429b1050

// @f4 0x1429b1070
// FixedStrings::`dynamic initializer for 'strMovementDirection''   globalfunc.cpp:1664
namespace f4m_1429b1080 {
class BSFixedString;

extern BSFixedString FixedStrings_strMovementDirection;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strMovementDirection();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strMovementDirection()
{
    BSFixedString_ctor(&FixedStrings_strMovementDirection, "MovementDirection");
    atexit_f(FixedStrings_destroy_strMovementDirection);
}
}   // namespace f4m_1429b1080

// @f4 0x1429b10a0
// FixedStrings::`dynamic initializer for 'strNifRound''   globalfunc.cpp:1605
namespace f4m_1429b10b0 {
class BSFixedString;

extern BSFixedString FixedStrings_strNifRound;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strNifRound();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strNifRound()
{
    BSFixedString_ctor(&FixedStrings_strNifRound, "##NifRound");
    atexit_f(FixedStrings_destroy_strNifRound);
}
}   // namespace f4m_1429b10b0

// @f4 0x1429b10d0
// FixedStrings::`dynamic initializer for 'strObjectActivated''   globalfunc.cpp:1691
namespace f4m_1429b10e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strObjectActivated;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strObjectActivated();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strObjectActivated()
{
    BSFixedString_ctor(&FixedStrings_strObjectActivated, "ObjectActivated");
    atexit_f(FixedStrings_destroy_strObjectActivated);
}
}   // namespace f4m_1429b10e0

// @f4 0x1429b1100
// FixedStrings::`dynamic initializer for 'strOpenString''   globalfunc.cpp:1571
namespace f4m_1429b1110 {
class BSFixedString;

extern BSFixedString FixedStrings_strOpenString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strOpenString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strOpenString()
{
    BSFixedString_ctor(&FixedStrings_strOpenString, "Open");
    atexit_f(FixedStrings_destroy_strOpenString);
}
}   // namespace f4m_1429b1110

// @f4 0x1429b1130
// FixedStrings::`dynamic initializer for 'strOriginPointString''   globalfunc.cpp:1755
namespace f4m_1429b1140 {
class BSFixedString;

extern BSFixedString FixedStrings_strOriginPointString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strOriginPointString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strOriginPointString()
{
    BSFixedString_ctor(&FixedStrings_strOriginPointString, "P-WS-Origin");
    atexit_f(FixedStrings_destroy_strOriginPointString);
}
}   // namespace f4m_1429b1140

// @f4 0x1429b1160
// FixedStrings::`dynamic initializer for 'strPairedKillTarget''   globalfunc.cpp:1693
namespace f4m_1429b1170 {
class BSFixedString;

extern BSFixedString FixedStrings_strPairedKillTarget;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPairedKillTarget();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPairedKillTarget()
{
    BSFixedString_ctor(&FixedStrings_strPairedKillTarget, "PairedKillTarget");
    atexit_f(FixedStrings_destroy_strPairedKillTarget);
}
}   // namespace f4m_1429b1170

// @f4 0x1429b1190
// FixedStrings::`dynamic initializer for 'strPartialCover''   globalfunc.cpp:1728
namespace f4m_1429b11a0 {
class BSFixedString;

extern BSFixedString FixedStrings_strPartialCover;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPartialCover();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPartialCover()
{
    BSFixedString_ctor(&FixedStrings_strPartialCover, "bPartialCover");
    atexit_f(FixedStrings_destroy_strPartialCover);
}
}   // namespace f4m_1429b11a0

// @f4 0x1429b11c0
// FixedStrings::`dynamic initializer for 'strPerchFireNode''   globalfunc.cpp:1617
namespace f4m_1429b11d0 {
class BSFixedString;

extern BSFixedString FixedStrings_strPerchFireNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPerchFireNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPerchFireNode()
{
    BSFixedString_ctor(&FixedStrings_strPerchFireNode, "PerchFireNode");
    atexit_f(FixedStrings_destroy_strPerchFireNode);
}
}   // namespace f4m_1429b11d0

// @f4 0x1429b11f0
// FixedStrings::`dynamic initializer for 'strPermanentDecal''   globalfunc.cpp:1596
namespace f4m_1429b1200 {
class BSFixedString;

extern BSFixedString FixedStrings_strPermanentDecal;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPermanentDecal();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPermanentDecal()
{
    BSFixedString_ctor(&FixedStrings_strPermanentDecal, "Permanent Decal");
    atexit_f(FixedStrings_destroy_strPermanentDecal);
}
}   // namespace f4m_1429b1200

// @f4 0x1429b1220
// FixedStrings::`dynamic initializer for 'strPickup''   globalfunc.cpp:1704
namespace f4m_1429b1230 {
class BSFixedString;

extern BSFixedString FixedStrings_strPickup;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPickup();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPickup()
{
    BSFixedString_ctor(&FixedStrings_strPickup, "PickUp");
    atexit_f(FixedStrings_destroy_strPickup);
}
}   // namespace f4m_1429b1230

// @f4 0x1429b1250
// FixedStrings::`dynamic initializer for 'strPinnedLimb''   globalfunc.cpp:1599
namespace f4m_1429b1260 {
class BSFixedString;

extern BSFixedString FixedStrings_strPinnedLimb;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPinnedLimb();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPinnedLimb()
{
    BSFixedString_ctor(&FixedStrings_strPinnedLimb, "PinnedLimb");
    atexit_f(FixedStrings_destroy_strPinnedLimb);
}
}   // namespace f4m_1429b1260

// @f4 0x1429b1280
// FixedStrings::`dynamic initializer for 'strPlayerResponse''   globalfunc.cpp:1652
namespace f4m_1429b1290 {
class BSFixedString;

extern BSFixedString FixedStrings_strPlayerResponse;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPlayerResponse();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPlayerResponse()
{
    BSFixedString_ctor(&FixedStrings_strPlayerResponse, "PlayerCharacterResponse");
    atexit_f(FixedStrings_destroy_strPlayerResponse);
}
}   // namespace f4m_1429b1290

// @f4 0x1429b12b0
// FixedStrings::`dynamic initializer for 'strPowered''   globalfunc.cpp:1753
namespace f4m_1429b12c0 {
class BSFixedString;

extern BSFixedString FixedStrings_strPowered;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPowered();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPowered()
{
    BSFixedString_ctor(&FixedStrings_strPowered, "Powered");
    atexit_f(FixedStrings_destroy_strPowered);
}
}   // namespace f4m_1429b12c0

// @f4 0x1429b12e0
// FixedStrings::`dynamic initializer for 'strPreHitFrame''   globalfunc.cpp:1669
namespace f4m_1429b12f0 {
class BSFixedString;

extern BSFixedString FixedStrings_strPreHitFrame;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strPreHitFrame();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strPreHitFrame()
{
    BSFixedString_ctor(&FixedStrings_strPreHitFrame, "preHitFrame");
    atexit_f(FixedStrings_destroy_strPreHitFrame);
}
}   // namespace f4m_1429b12f0

// @f4 0x1429b1310
// FixedStrings::`dynamic initializer for 'strPrn''   globalfunc.cpp:1574
namespace f4m_1429b1320 {
extern unsigned char FixedStrings_strPrn[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void FixedStrings_destroy_strPrn();

void FixedStrings_init_strPrn()
{
    BSFixedString_ctor(FixedStrings_strPrn, "Prn");
    atexit_f(FixedStrings_destroy_strPrn);
}
}   // namespace f4m_1429b1320

// @f4 0x1429b1340
// FixedStrings::`dynamic initializer for 'strProjectileNode''   globalfunc.cpp:1601
namespace f4m_1429b1350 {
class BSFixedString;

extern BSFixedString FixedStrings_strProjectileNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strProjectileNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strProjectileNode()
{
    BSFixedString_ctor(&FixedStrings_strProjectileNode, "ProjectileNode");
    atexit_f(FixedStrings_destroy_strProjectileNode);
}
}   // namespace f4m_1429b1350

// @f4 0x1429b1370
// FixedStrings::`dynamic initializer for 'strQuiverBone''   globalfunc.cpp:1584
namespace f4m_1429b1380 {
class BSFixedString;

extern BSFixedString FixedStrings_strQuiverBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strQuiverBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strQuiverBone()
{
    BSFixedString_ctor(&FixedStrings_strQuiverBone, "Quiver");
    atexit_f(FixedStrings_destroy_strQuiverBone);
}
}   // namespace f4m_1429b1380

// @f4 0x1429b13a0
// FixedStrings::`dynamic initializer for 'strRaceHeadSkinned''   globalfunc.cpp:1598
namespace f4m_1429b13b0 {
extern void* RACE_HEAD_NODE_NAME_SKINNED;
extern unsigned char FixedStrings_strRaceHeadSkinned[];

void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void FixedStrings_destroy_strRaceHeadSkinned();

void FixedStrings_init_strRaceHeadSkinned()
{
    BSFixedString_ctor(FixedStrings_strRaceHeadSkinned, RACE_HEAD_NODE_NAME_SKINNED);
    atexit_f(FixedStrings_destroy_strRaceHeadSkinned);
}
}   // namespace f4m_1429b13b0

// @f4 0x1429b13d0
// FixedStrings::`dynamic initializer for 'strRefAttachNode''   globalfunc.cpp:1570
namespace f4m_1429b13e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strRefAttachNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strRefAttachNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strRefAttachNode()
{
    BSFixedString_ctor(&FixedStrings_strRefAttachNode, "REF_ATTACH_NODE");
    atexit_f(FixedStrings_destroy_strRefAttachNode);
}
}   // namespace f4m_1429b13e0

// @f4 0x1429b1400
// FixedStrings::`dynamic initializer for 'strReloadComplete''   globalfunc.cpp:1739
namespace f4m_1429b1410 {
class BSFixedString;

extern BSFixedString FixedStrings_strReloadComplete;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strReloadComplete();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strReloadComplete()
{
    BSFixedString_ctor(&FixedStrings_strReloadComplete, "ReloadComplete");
    atexit_f(FixedStrings_destroy_strReloadComplete);
}
}   // namespace f4m_1429b1410

// @f4 0x1429b1430
// FixedStrings::`dynamic initializer for 'strReloadEnd''   globalfunc.cpp:1738
namespace f4m_1429b1440 {
class BSFixedString;

extern BSFixedString FixedStrings_strReloadEnd;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strReloadEnd();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strReloadEnd()
{
    BSFixedString_ctor(&FixedStrings_strReloadEnd, "ReloadEnd");
    atexit_f(FixedStrings_destroy_strReloadEnd);
}
}   // namespace f4m_1429b1440

// @f4 0x1429b1460
// FixedStrings::`dynamic initializer for 'strReloadSpeedMult''   globalfunc.cpp:1731
namespace f4m_1429b1470 {
class BSFixedString;

extern BSFixedString FixedStrings_strReloadSpeedMult;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strReloadSpeedMult();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strReloadSpeedMult()
{
    BSFixedString_ctor(&FixedStrings_strReloadSpeedMult, "ReloadSpeedMult");
    atexit_f(FixedStrings_destroy_strReloadSpeedMult);
}
}   // namespace f4m_1429b1470

// @f4 0x1429b1490
// FixedStrings::`dynamic initializer for 'strRightGraphName''   globalfunc.cpp:1646
namespace f4m_1429b14a0 {
class BSFixedString;

extern BSFixedString FixedStrings_strRightGraphName;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strRightGraphName();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strRightGraphName()
{
    BSFixedString_ctor(&FixedStrings_strRightGraphName, "bRightHand");
    atexit_f(FixedStrings_destroy_strRightGraphName);
}
}   // namespace f4m_1429b14a0

// @f4 0x1429b14c0
// FixedStrings::`dynamic initializer for 'strRightMagicNode''   globalfunc.cpp:1611
namespace f4m_1429b14d0 {
extern unsigned char FixedStrings_strRightMagicNode[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void FixedStrings_destroy_strRightMagicNode();

void FixedStrings_init_strRightMagicNode()
{
    BSFixedString_ctor(FixedStrings_strRightMagicNode, "NPC R MagicNode [RMag]");
    atexit_f(FixedStrings_destroy_strRightMagicNode);
}
}   // namespace f4m_1429b14d0

// @f4 0x1429b14f0
// FixedStrings::`dynamic initializer for 'strRightSpellRelease''   globalfunc.cpp:1656
namespace f4m_1429b1500 {
class BSFixedString;

extern BSFixedString FixedStrings_strRightSpellRelease;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strRightSpellRelease();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strRightSpellRelease()
{
    BSFixedString_ctor(&FixedStrings_strRightSpellRelease, "MRh_SpellFire_Event");
    atexit_f(FixedStrings_destroy_strRightSpellRelease);
}
}   // namespace f4m_1429b1500

// @f4 0x1429b1520
// FixedStrings::`dynamic initializer for 'strRimod''   globalfunc.cpp:1668
namespace f4m_1429b1530 {
class BSFixedString;

extern BSFixedString FixedStrings_strRimod;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strRimod();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strRimod()
{
    BSFixedString_ctor(&FixedStrings_strRimod, "Rimod");
    atexit_f(FixedStrings_destroy_strRimod);
}
}   // namespace f4m_1429b1530

// @f4 0x1429b1550
// FixedStrings::`dynamic initializer for 'strRotationPointString''   globalfunc.cpp:1756
namespace f4m_1429b1560 {
class BSFixedString;

extern BSFixedString FixedStrings_strRotationPointString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strRotationPointString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strRotationPointString()
{
    BSFixedString_ctor(&FixedStrings_strRotationPointString, "P-WS-Rotation");
    atexit_f(FixedStrings_destroy_strRotationPointString);
}
}   // namespace f4m_1429b1560

// @f4 0x1429b1580
// FixedStrings::`dynamic initializer for 'strScb''   globalfunc.cpp:1606
namespace f4m_1429b1590 {
extern unsigned char FixedStrings_strScb[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void FixedStrings_destroy_strScb();

void FixedStrings_init_strScb()
{
    BSFixedString_ctor(FixedStrings_strScb, "Scb");
    atexit_f(FixedStrings_destroy_strScb);
}
}   // namespace f4m_1429b1590

// @f4 0x1429b15b0
// FixedStrings::`dynamic initializer for 'strSecondSyncFootLeftEvent''   globalfunc.cpp:1717
namespace f4m_1429b15c0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSecondSyncFootLeftEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSecondSyncFootLeftEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSecondSyncFootLeftEvent()
{
    BSFixedString_ctor(&FixedStrings_strSecondSyncFootLeftEvent, "SyncLeft2");
    atexit_f(FixedStrings_destroy_strSecondSyncFootLeftEvent);
}
}   // namespace f4m_1429b15c0

// @f4 0x1429b15e0
// FixedStrings::`dynamic initializer for 'strSecondSyncFootRightEvent''   globalfunc.cpp:1718
namespace f4m_1429b15f0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSecondSyncFootRightEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSecondSyncFootRightEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSecondSyncFootRightEvent()
{
    BSFixedString_ctor(&FixedStrings_strSecondSyncFootRightEvent, "SyncRight2");
    atexit_f(FixedStrings_destroy_strSecondSyncFootRightEvent);
}
}   // namespace f4m_1429b15f0

// @f4 0x1429b1610
// FixedStrings::`dynamic initializer for 'strShieldBone''   globalfunc.cpp:1581
namespace f4m_1429b1620 {
class BSFixedString;

extern BSFixedString FixedStrings_strShieldBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strShieldBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strShieldBone()
{
    BSFixedString_ctor(&FixedStrings_strShieldBone, "Shield");
    atexit_f(FixedStrings_destroy_strShieldBone);
}
}   // namespace f4m_1429b1620

// @f4 0x1429b1640
// FixedStrings::`dynamic initializer for 'strSightedSpeedMult''   globalfunc.cpp:1747
namespace f4m_1429b1650 {
class BSFixedString;

extern BSFixedString FixedStrings_strSightedSpeedMult;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSightedSpeedMult();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSightedSpeedMult()
{
    BSFixedString_ctor(&FixedStrings_strSightedSpeedMult, "SightedSpeedMult");
    atexit_f(FixedStrings_destroy_strSightedSpeedMult);
}
}   // namespace f4m_1429b1650

// @f4 0x1429b1670
// FixedStrings::`dynamic initializer for 'strSinkMaxPointString''   globalfunc.cpp:1757
namespace f4m_1429b1680 {
class BSFixedString;

extern BSFixedString FixedStrings_strSinkMaxPointString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSinkMaxPointString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSinkMaxPointString()
{
    BSFixedString_ctor(&FixedStrings_strSinkMaxPointString, "P-WS-SinkMax");
    atexit_f(FixedStrings_destroy_strSinkMaxPointString);
}
}   // namespace f4m_1429b1680

// @f4 0x1429b16a0
// FixedStrings::`dynamic initializer for 'strSkinnedDecalNode''   globalfunc.cpp:1567
namespace f4m_1429b16b0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSkinnedDecalNode;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSkinnedDecalNode();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSkinnedDecalNode()
{
    BSFixedString_ctor(&FixedStrings_strSkinnedDecalNode, "Skinned Decal Node");
    atexit_f(FixedStrings_destroy_strSkinnedDecalNode);
}
}   // namespace f4m_1429b16b0

// @f4 0x1429b16d0
// FixedStrings::`dynamic initializer for 'strSnapToDirectAtTarget''   globalfunc.cpp:1764
namespace f4m_1429b16e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSnapToDirectAtTarget;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSnapToDirectAtTarget();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSnapToDirectAtTarget()
{
    BSFixedString_ctor(&FixedStrings_strSnapToDirectAtTarget, "SnapToDirectAtTarget");
    atexit_f(FixedStrings_destroy_strSnapToDirectAtTarget);
}
}   // namespace f4m_1429b16e0

// @f4 0x1429b1700
// FixedStrings::`dynamic initializer for 'strSoundMarker''   globalfunc.cpp:1566
namespace f4m_1429b1710 {
class BSFixedString;

extern BSFixedString FixedStrings_strSoundMarker;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSoundMarker();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSoundMarker()
{
    BSFixedString_ctor(&FixedStrings_strSoundMarker, "Sound Marker");
    atexit_f(FixedStrings_destroy_strSoundMarker);
}
}   // namespace f4m_1429b1710

// @f4 0x1429b1730
// FixedStrings::`dynamic initializer for 'strSpecialIdle_AreaEffect''   globalfunc.cpp:1564
namespace f4m_1429b1740 {
class BSFixedString;

extern BSFixedString FixedStrings_strSpecialIdle_AreaEffect;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSpecialIdle_AreaEffect();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSpecialIdle_AreaEffect()
{
    BSFixedString_ctor(&FixedStrings_strSpecialIdle_AreaEffect, "SpecialIdle_AreaEffect");
    atexit_f(FixedStrings_destroy_strSpecialIdle_AreaEffect);
}
}   // namespace f4m_1429b1740

// @f4 0x1429b1760
// FixedStrings::`dynamic initializer for 'strSpeed''   globalfunc.cpp:1675
namespace f4m_1429b1770 {
class BSFixedString;

extern BSFixedString FixedStrings_strSpeed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSpeed();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSpeed()
{
    BSFixedString_ctor(&FixedStrings_strSpeed, "Speed");
    atexit_f(FixedStrings_destroy_strSpeed);
}
}   // namespace f4m_1429b1770

// @f4 0x1429b1790
// FixedStrings::`dynamic initializer for 'strSpeedSampled''   globalfunc.cpp:1681
namespace f4m_1429b17a0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSpeedSampled;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSpeedSampled();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSpeedSampled()
{
    BSFixedString_ctor(&FixedStrings_strSpeedSampled, "SpeedSampled");
    atexit_f(FixedStrings_destroy_strSpeedSampled);
}
}   // namespace f4m_1429b17a0

// @f4 0x1429b17c0
// FixedStrings::`dynamic initializer for 'strSpeedSmoothed''   globalfunc.cpp:1682
namespace f4m_1429b17d0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSpeedSmoothed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSpeedSmoothed();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSpeedSmoothed()
{
    BSFixedString_ctor(&FixedStrings_strSpeedSmoothed, "SpeedSmoothed");
    atexit_f(FixedStrings_destroy_strSpeedSmoothed);
}
}   // namespace f4m_1429b17d0

// @f4 0x1429b17f0
// FixedStrings::`dynamic initializer for 'strStaggerDirection''   globalfunc.cpp:1666
namespace f4m_1429b1800 {
class BSFixedString;

extern BSFixedString FixedStrings_strStaggerDirection;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strStaggerDirection();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strStaggerDirection()
{
    BSFixedString_ctor(&FixedStrings_strStaggerDirection, "staggerDirection");
    atexit_f(FixedStrings_destroy_strStaggerDirection);
}
}   // namespace f4m_1429b1800

// @f4 0x1429b1820
// FixedStrings::`dynamic initializer for 'strStaggerMagnitude''   globalfunc.cpp:1665
namespace f4m_1429b1830 {
class BSFixedString;

extern BSFixedString FixedStrings_strStaggerMagnitude;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strStaggerMagnitude();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strStaggerMagnitude()
{
    BSFixedString_ctor(&FixedStrings_strStaggerMagnitude, "staggerMagnitude");
    atexit_f(FixedStrings_destroy_strStaggerMagnitude);
}
}   // namespace f4m_1429b1830

// @f4 0x1429b1850
// FixedStrings::`dynamic initializer for 'strStopEffect''   globalfunc.cpp:1660
namespace f4m_1429b1860 {
class BSFixedString;

extern BSFixedString FixedStrings_strStopEffect;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strStopEffect();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strStopEffect()
{
    BSFixedString_ctor(&FixedStrings_strStopEffect, "StopEffect");
    atexit_f(FixedStrings_destroy_strStopEffect);
}
}   // namespace f4m_1429b1860

// @f4 0x1429b1880
// FixedStrings::`dynamic initializer for 'strStumpGeomName''   globalfunc.cpp:1733
namespace f4m_1429b1890 {
class BSFixedString;

extern BSFixedString FixedStrings_strStumpGeomName;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strStumpGeomName();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strStumpGeomName()
{
    BSFixedString_ctor(&FixedStrings_strStumpGeomName, "Stump");
    atexit_f(FixedStrings_destroy_strStumpGeomName);
}
}   // namespace f4m_1429b1890

// @f4 0x1429b18b0
// FixedStrings::`dynamic initializer for 'strSwordBone''   globalfunc.cpp:1577
namespace f4m_1429b18c0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSwordBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSwordBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSwordBone()
{
    BSFixedString_ctor(&FixedStrings_strSwordBone, "WeaponSword");
    atexit_f(FixedStrings_destroy_strSwordBone);
}
}   // namespace f4m_1429b18c0

// @f4 0x1429b18e0
// FixedStrings::`dynamic initializer for 'strSyncFootLeftEvent''   globalfunc.cpp:1715
namespace f4m_1429b18f0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncFootLeftEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncFootLeftEvent()
{
    BSFixedString_ctor(&FixedStrings_strSyncFootLeftEvent, "SyncLeft");
    atexit_f(FixedStrings_destroy_strSyncFootLeftEvent);
}
}   // namespace f4m_1429b18f0

// @f4 0x1429b1910
// FixedStrings::`dynamic initializer for 'strSyncFootRightEvent''   globalfunc.cpp:1716
namespace f4m_1429b1920 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncFootRightEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncFootRightEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncFootRightEvent()
{
    BSFixedString_ctor(&FixedStrings_strSyncFootRightEvent, "SyncRight");
    atexit_f(FixedStrings_destroy_strSyncFootRightEvent);
}
}   // namespace f4m_1429b1920

// @f4 0x1429b1940
// FixedStrings::`dynamic initializer for 'strSyncForwardState''   globalfunc.cpp:1685
namespace f4m_1429b1950 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncForwardState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncForwardState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncForwardState()
{
    BSFixedString_ctor(&FixedStrings_strSyncForwardState, "iSyncForwardState");
    atexit_f(FixedStrings_destroy_strSyncForwardState);
}
}   // namespace f4m_1429b1950

// @f4 0x1429b1970
// FixedStrings::`dynamic initializer for 'strSyncGunDown''   globalfunc.cpp:1736
namespace f4m_1429b1980 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncGunDown;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncGunDown();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncGunDown()
{
    BSFixedString_ctor(&FixedStrings_strSyncGunDown, "iSyncGunDown");
    atexit_f(FixedStrings_destroy_strSyncGunDown);
}
}   // namespace f4m_1429b1980

// @f4 0x1429b19a0
// FixedStrings::`dynamic initializer for 'strSyncJumpState''   globalfunc.cpp:1751
namespace f4m_1429b19b0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncJumpState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncJumpState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncJumpState()
{
    BSFixedString_ctor(&FixedStrings_strSyncJumpState, "iSyncJumpState");
    atexit_f(FixedStrings_destroy_strSyncJumpState);
}
}   // namespace f4m_1429b19b0

// @f4 0x1429b19d0
// FixedStrings::`dynamic initializer for 'strSyncLocomotionState''   globalfunc.cpp:1632
namespace f4m_1429b19e0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncLocomotionState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncLocomotionState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncLocomotionState()
{
    BSFixedString_ctor(&FixedStrings_strSyncLocomotionState, "iSyncIdleLocomotion");
    atexit_f(FixedStrings_destroy_strSyncLocomotionState);
}
}   // namespace f4m_1429b19e0

// @f4 0x1429b1a00
// FixedStrings::`dynamic initializer for 'strSyncSightedState''   globalfunc.cpp:1686
namespace f4m_1429b1a10 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncSightedState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncSightedState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncSightedState()
{
    BSFixedString_ctor(&FixedStrings_strSyncSightedState, "iSyncSightedState");
    atexit_f(FixedStrings_destroy_strSyncSightedState);
}
}   // namespace f4m_1429b1a10

// @f4 0x1429b1a30
// FixedStrings::`dynamic initializer for 'strSyncStrafeState''   globalfunc.cpp:1687
namespace f4m_1429b1a40 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncStrafeState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncStrafeState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncStrafeState()
{
    BSFixedString_ctor(&FixedStrings_strSyncStrafeState, "iSyncStrafeState");
    atexit_f(FixedStrings_destroy_strSyncStrafeState);
}
}   // namespace f4m_1429b1a40

// @f4 0x1429b1a60
// FixedStrings::`dynamic initializer for 'strSyncSwimState''   globalfunc.cpp:1752
namespace f4m_1429b1a70 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncSwimState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncSwimState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncSwimState()
{
    BSFixedString_ctor(&FixedStrings_strSyncSwimState, "iSyncSwimState");
    atexit_f(FixedStrings_destroy_strSyncSwimState);
}
}   // namespace f4m_1429b1a70

// @f4 0x1429b1a90
// FixedStrings::`dynamic initializer for 'strSyncTurnState''   globalfunc.cpp:1633
namespace f4m_1429b1aa0 {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncTurnState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strSyncTurnState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strSyncTurnState()
{
    BSFixedString_ctor(&FixedStrings_strSyncTurnState, "iSyncTurnState");
    atexit_f(FixedStrings_destroy_strSyncTurnState);
}
}   // namespace f4m_1429b1aa0

// @f4 0x1429b1ac0
// FixedStrings::`dynamic initializer for 'strTorchFire''   globalfunc.cpp:1603
namespace f4m_1429b1ad0 {
class BSFixedString;

extern BSFixedString FixedStrings_strTorchFire;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTorchFire();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTorchFire()
{
    BSFixedString_ctor(&FixedStrings_strTorchFire, "TorchFire");
    atexit_f(FixedStrings_destroy_strTorchFire);
}
}   // namespace f4m_1429b1ad0

// @f4 0x1429b1af0
// FixedStrings::`dynamic initializer for 'strTunneling''   globalfunc.cpp:1737
namespace f4m_1429b1b00 {
class BSFixedString;

extern BSFixedString FixedStrings_strTunneling;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTunneling();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTunneling()
{
    BSFixedString_ctor(&FixedStrings_strTunneling, "bTunneling");
    atexit_f(FixedStrings_destroy_strTunneling);
}
}   // namespace f4m_1429b1b00

// @f4 0x1429b1b20
// FixedStrings::`dynamic initializer for 'strTurnDelta''   globalfunc.cpp:1676
namespace f4m_1429b1b30 {
class BSFixedString;

extern BSFixedString FixedStrings_strTurnDelta;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTurnDelta();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTurnDelta()
{
    BSFixedString_ctor(&FixedStrings_strTurnDelta, "TurnDelta");
    atexit_f(FixedStrings_destroy_strTurnDelta);
}
}   // namespace f4m_1429b1b30

// @f4 0x1429b1b50
// FixedStrings::`dynamic initializer for 'strTurnDeltaSmoothed''   globalfunc.cpp:1677
namespace f4m_1429b1b60 {
class BSFixedString;

extern BSFixedString FixedStrings_strTurnDeltaSmoothed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTurnDeltaSmoothed();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTurnDeltaSmoothed()
{
    BSFixedString_ctor(&FixedStrings_strTurnDeltaSmoothed, "TurnDeltaSmoothed");
    atexit_f(FixedStrings_destroy_strTurnDeltaSmoothed);
}
}   // namespace f4m_1429b1b60

// @f4 0x1429b1b80
// FixedStrings::`dynamic initializer for 'strTweenEndEvent''   globalfunc.cpp:1706
namespace f4m_1429b1b90 {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenEndEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTweenEndEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTweenEndEvent()
{
    BSFixedString_ctor(&FixedStrings_strTweenEndEvent, "PathTweenerEnd");
    atexit_f(FixedStrings_destroy_strTweenEndEvent);
}
}   // namespace f4m_1429b1b90

// @f4 0x1429b1bb0
// FixedStrings::`dynamic initializer for 'strTweenPosition''   globalfunc.cpp:1661
namespace f4m_1429b1bc0 {
struct FixedString;

extern FixedString FixedStrings_strTweenPosition;

void BSFixedString_ctor(FixedString* string, const char* text);
void FixedStrings_destroy_strTweenPosition();
int atexit_f(void (*cleanup)());

int FixedStrings_init_strTweenPosition()
{
    BSFixedString_ctor(&FixedStrings_strTweenPosition, "TweenPosition");
    return atexit_f(FixedStrings_destroy_strTweenPosition);
}
}   // namespace f4m_1429b1bc0

// @f4 0x1429b1be0
// FixedStrings::`dynamic initializer for 'strTweenRotateEndEvent''   globalfunc.cpp:1708
namespace f4m_1429b1bf0 {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenRotateEndEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTweenRotateEndEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTweenRotateEndEvent()
{
    BSFixedString_ctor(&FixedStrings_strTweenRotateEndEvent, "PathTweenerRotateEnd");
    atexit_f(FixedStrings_destroy_strTweenRotateEndEvent);
}
}   // namespace f4m_1429b1bf0

// @f4 0x1429b1c10
// FixedStrings::`dynamic initializer for 'strTweenRotateStartEvent''   globalfunc.cpp:1707
namespace f4m_1429b1c20 {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenRotateStartEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTweenRotateStartEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTweenRotateStartEvent()
{
    BSFixedString_ctor(&FixedStrings_strTweenRotateStartEvent, "PathTweenerRotateStart");
    atexit_f(FixedStrings_destroy_strTweenRotateStartEvent);
}
}   // namespace f4m_1429b1c20

// @f4 0x1429b1c40
// FixedStrings::`dynamic initializer for 'strTweenRotation''   globalfunc.cpp:1662
namespace f4m_1429b1c50 {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenRotation;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTweenRotation();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTweenRotation()
{
    BSFixedString_ctor(&FixedStrings_strTweenRotation, "TweenRotation");
    atexit_f(FixedStrings_destroy_strTweenRotation);
}
}   // namespace f4m_1429b1c50

// @f4 0x1429b1c70
// FixedStrings::`dynamic initializer for 'strTweenStartEvent''   globalfunc.cpp:1705
namespace f4m_1429b1c80 {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenStartEvent;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strTweenStartEvent();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strTweenStartEvent()
{
    BSFixedString_ctor(&FixedStrings_strTweenStartEvent, "PathTweenerStart");
    atexit_f(FixedStrings_destroy_strTweenStartEvent);
}
}   // namespace f4m_1429b1c80

// @f4 0x1429b1ca0
// FixedStrings::`dynamic initializer for 'strUnequip''   globalfunc.cpp:1592
namespace f4m_1429b1cb0 {
class BSFixedString;

extern BSFixedString FixedStrings_strUnequip;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strUnequip();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strUnequip()
{
    BSFixedString_ctor(&FixedStrings_strUnequip, "Unequip");
    atexit_f(FixedStrings_destroy_strUnequip);
}
}   // namespace f4m_1429b1cb0

// @f4 0x1429b1cd0
// FixedStrings::`dynamic initializer for 'strUnpowered''   globalfunc.cpp:1754
namespace f4m_1429b1ce0 {
class BSFixedString;

extern BSFixedString FixedStrings_strUnpowered;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strUnpowered();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strUnpowered()
{
    BSFixedString_ctor(&FixedStrings_strUnpowered, "Unpowered");
    atexit_f(FixedStrings_destroy_strUnpowered);
}
}   // namespace f4m_1429b1ce0

// @f4 0x1429b1d00
// FixedStrings::`dynamic initializer for 'strUpperBody''   globalfunc.cpp:1607
namespace f4m_1429b1d10 {
class BSFixedString;

extern BSFixedString FixedStrings_strUpperBody;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strUpperBody();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strUpperBody()
{
    BSFixedString_ctor(&FixedStrings_strUpperBody, "UpperBody");
    atexit_f(FixedStrings_destroy_strUpperBody);
}
}   // namespace f4m_1429b1d10

// @f4 0x1429b1d30
// FixedStrings::`dynamic initializer for 'strVelocityZ''   globalfunc.cpp:1674
namespace f4m_1429b1d40 {
class BSFixedString;

extern BSFixedString FixedStrings_strVelocityZ;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strVelocityZ();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strVelocityZ()
{
    BSFixedString_ctor(&FixedStrings_strVelocityZ, "VelocityZ");
    atexit_f(FixedStrings_destroy_strVelocityZ);
}
}   // namespace f4m_1429b1d40

// @f4 0x1429b1d60
// FixedStrings::`dynamic initializer for 'strVoiceRelease''   globalfunc.cpp:1657
namespace f4m_1429b1d70 {
class BSFixedString;

extern BSFixedString FixedStrings_strVoiceRelease;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strVoiceRelease();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strVoiceRelease()
{
    BSFixedString_ctor(&FixedStrings_strVoiceRelease, "Voice_SpellFire_Event");
    atexit_f(FixedStrings_destroy_strVoiceRelease);
}
}   // namespace f4m_1429b1d70

// @f4 0x1429b1d90
// FixedStrings::`dynamic initializer for 'strWantSprint''   globalfunc.cpp:1639
namespace f4m_1429b1da0 {
class BSFixedString;

extern BSFixedString FixedStrings_strWantSprint;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWantSprint();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWantSprint()
{
    BSFixedString_ctor(&FixedStrings_strWantSprint, "iSyncSprintState");
    atexit_f(FixedStrings_destroy_strWantSprint);
}
}   // namespace f4m_1429b1da0

// @f4 0x1429b1dc0
// FixedStrings::`dynamic initializer for 'strWardStrengthC''   globalfunc.cpp:1663
namespace f4m_1429b1dd0 {
class BSFixedString;

extern BSFixedString FixedStrings_strWardStrengthC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWardStrengthC();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWardStrengthC()
{
    BSFixedString_ctor(&FixedStrings_strWardStrengthC, "fCastStrength");
    atexit_f(FixedStrings_destroy_strWardStrengthC);
}
}   // namespace f4m_1429b1dd0

// @f4 0x1429b1df0
// FixedStrings::`dynamic initializer for 'strWeapBackBone''   globalfunc.cpp:1582
namespace f4m_1429b1e00 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeapBackBone;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeapBackBone();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeapBackBone()
{
    BSFixedString_ctor(&FixedStrings_strWeapBackBone, "WeaponBack");
    atexit_f(FixedStrings_destroy_strWeapBackBone);
}
}   // namespace f4m_1429b1e00

// @f4 0x1429b1e20
// FixedStrings::`dynamic initializer for 'strWeapon''   globalfunc.cpp:1575
namespace f4m_1429b1e30 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeapon;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeapon();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeapon()
{
    BSFixedString_ctor(&FixedStrings_strWeapon, "Weapon");
    atexit_f(FixedStrings_destroy_strWeapon);
}
}   // namespace f4m_1429b1e30

// @f4 0x1429b1e50
// FixedStrings::`dynamic initializer for 'strWeaponAdjust''   globalfunc.cpp:1640
namespace f4m_1429b1e60 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponAdjust;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponAdjust();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponAdjust()
{
    BSFixedString_ctor(&FixedStrings_strWeaponAdjust, "weapAdj");
    atexit_f(FixedStrings_destroy_strWeaponAdjust);
}
}   // namespace f4m_1429b1e60

// @f4 0x1429b1e80
// FixedStrings::`dynamic initializer for 'strWeaponCharge''   globalfunc.cpp:1720
namespace f4m_1429b1e90 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponCharge;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponCharge();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponCharge()
{
    BSFixedString_ctor(&FixedStrings_strWeaponCharge, "iWeaponCharge");
    atexit_f(FixedStrings_destroy_strWeaponCharge);
}
}   // namespace f4m_1429b1e90

// @f4 0x1429b1eb0
// FixedStrings::`dynamic initializer for 'strWeaponDrawnSyncState''   globalfunc.cpp:1730
namespace f4m_1429b1ec0 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponDrawnSyncState;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponDrawnSyncState();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponDrawnSyncState()
{
    BSFixedString_ctor(&FixedStrings_strWeaponDrawnSyncState, "iSyncWeaponDrawState");
    atexit_f(FixedStrings_destroy_strWeaponDrawnSyncState);
}
}   // namespace f4m_1429b1ec0

// @f4 0x1429b1ee0
// FixedStrings::`dynamic initializer for 'strWeaponFire''   globalfunc.cpp:1735
namespace f4m_1429b1ef0 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponFire;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponFire();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponFire()
{
    BSFixedString_ctor(&FixedStrings_strWeaponFire, "WeaponFire");
    atexit_f(FixedStrings_destroy_strWeaponFire);
}
}   // namespace f4m_1429b1ef0

// @f4 0x1429b1f10
// FixedStrings::`dynamic initializer for 'strWeaponLeft''   globalfunc.cpp:1576
namespace f4m_1429b1f20 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponLeft;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponLeft();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponLeft()
{
    BSFixedString_ctor(&FixedStrings_strWeaponLeft, "WeaponLeft");
    atexit_f(FixedStrings_destroy_strWeaponLeft);
}
}   // namespace f4m_1429b1f20

// @f4 0x1429b1f40
// FixedStrings::`dynamic initializer for 'strWeaponLeftSwing''   globalfunc.cpp:1671
namespace f4m_1429b1f50 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponLeftSwing;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponLeftSwing();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponLeftSwing()
{
    BSFixedString_ctor(&FixedStrings_strWeaponLeftSwing, "weaponLeftSwing");
    atexit_f(FixedStrings_destroy_strWeaponLeftSwing);
}
}   // namespace f4m_1429b1f50

// @f4 0x1429b1f70
// FixedStrings::`dynamic initializer for 'strWeaponPower''   globalfunc.cpp:1721
namespace f4m_1429b1f80 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponPower;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponPower();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponPower()
{
    BSFixedString_ctor(&FixedStrings_strWeaponPower, "fWeaponPower");
    atexit_f(FixedStrings_destroy_strWeaponPower);
}
}   // namespace f4m_1429b1f80

// @f4 0x1429b1fa0
// FixedStrings::`dynamic initializer for 'strWeaponSpeed''   globalfunc.cpp:1641
namespace f4m_1429b1fb0 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponSpeed;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponSpeed();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponSpeed()
{
    BSFixedString_ctor(&FixedStrings_strWeaponSpeed, "weaponSpeedMult");
    atexit_f(FixedStrings_destroy_strWeaponSpeed);
}
}   // namespace f4m_1429b1fb0

// @f4 0x1429b1fd0
// FixedStrings::`dynamic initializer for 'strWeaponSwing''   globalfunc.cpp:1670
namespace f4m_1429b1fe0 {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponSwing;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWeaponSwing();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWeaponSwing()
{
    BSFixedString_ctor(&FixedStrings_strWeaponSwing, "weaponSwing");
    atexit_f(FixedStrings_destroy_strWeaponSwing);
}
}   // namespace f4m_1429b1fe0

// @f4 0x1429b2000
// FixedStrings::`dynamic initializer for 'strWorkshopPowerInputString''   globalfunc.cpp:1760
namespace f4m_1429b2010 {
class BSFixedString;

extern BSFixedString FixedStrings_strWorkshopPowerInputString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWorkshopPowerInputString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWorkshopPowerInputString()
{
    BSFixedString_ctor(&FixedStrings_strWorkshopPowerInputString, "P-WS-Input");
    atexit_f(FixedStrings_destroy_strWorkshopPowerInputString);
}
}   // namespace f4m_1429b2010

// @f4 0x1429b2030
// FixedStrings::`dynamic initializer for 'strWorkshopPowerOutputString''   globalfunc.cpp:1761
namespace f4m_1429b2040 {
class BSFixedString;

extern BSFixedString FixedStrings_strWorkshopPowerOutputString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWorkshopPowerOutputString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWorkshopPowerOutputString()
{
    BSFixedString_ctor(&FixedStrings_strWorkshopPowerOutputString, "P-WS-Output");
    atexit_f(FixedStrings_destroy_strWorkshopPowerOutputString);
}
}   // namespace f4m_1429b2040

// @f4 0x1429b2060
// FixedStrings::`dynamic initializer for 'strWorkshopSnapPointString''   globalfunc.cpp:1759
namespace f4m_1429b2070 {
class BSFixedString;

extern BSFixedString FixedStrings_strWorkshopSnapPointString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_strWorkshopSnapPointString();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_strWorkshopSnapPointString()
{
    BSFixedString_ctor(&FixedStrings_strWorkshopSnapPointString, "P-WS-Snap");
    atexit_f(FixedStrings_destroy_strWorkshopSnapPointString);
}
}   // namespace f4m_1429b2070

// @f4 0x1429b2090
// FixedStrings::`dynamic initializer for 'striIsPlayer''   globalfunc.cpp:1627
namespace f4m_1429b20a0 {
class BSFixedString;

extern BSFixedString FixedStrings_striIsPlayer;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void FixedStrings_destroy_striIsPlayer();
extern int atexit_f(void (*cleanup)());

void FixedStrings_init_striIsPlayer()
{
    BSFixedString_ctor(&FixedStrings_striIsPlayer, "iIsPlayer");
    atexit_f(FixedStrings_destroy_striIsPlayer);
}
}   // namespace f4m_1429b20a0

// @f4 0x1429b20c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429b20d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d54c4;
extern "C" float DAT_1458d54c8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d54c4 = v;
    DAT_1458d54c8 = v;
}
}   // namespace f4m_1429b20d0

// @f4 0x1429b20f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429b2100 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d54b4;
extern "C" float DAT_1458d54b8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d54b4 = v;
    DAT_1458d54b8 = v;
}
}   // namespace f4m_1429b2100

// @f4 0x142b59bf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b59c00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b59c00

// @f4 0x142b59c00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b59c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b59c10

// @f4 0x142b59c10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b59c20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b59c20

// @f4 0x142b59c20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b59c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b59c30

// @f4 0x142b59c30
// FixedStrings::`dynamic atexit destructor for 'ActorMobilityNotFullyCrippled''
namespace f4m_142b59c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_ActorMobilityNotFullyCrippled;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_ActorMobilityNotFullyCrippled() { BSFixedString_dtor(&FixedStrings_ActorMobilityNotFullyCrippled); }
}   // namespace f4m_142b59c40

// @f4 0x142b59c40
// FixedStrings::`dynamic atexit destructor for 'strActorResponse''
namespace f4m_142b59c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strActorResponse;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strActorResponse() { BSFixedString_dtor(&FixedStrings_strActorResponse); }
}   // namespace f4m_142b59c50

// @f4 0x142b59c50
// FixedStrings::`dynamic atexit destructor for 'strAimCrippleWobble''
namespace f4m_142b59c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimCrippleWobble;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimCrippleWobble() { BSFixedString_dtor(&FixedStrings_strAimCrippleWobble); }
}   // namespace f4m_142b59c60

// @f4 0x142b59c60
// FixedStrings::`dynamic atexit destructor for 'strAimHeadingCurrent''
namespace f4m_142b59c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimHeadingCurrent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimHeadingCurrent() { BSFixedString_dtor(&FixedStrings_strAimHeadingCurrent); }
}   // namespace f4m_142b59c70

// @f4 0x142b59c70
// FixedStrings::`dynamic atexit destructor for 'strAimHeadingMaxLeft''
namespace f4m_142b59c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimHeadingMaxLeft;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimHeadingMaxLeft() { BSFixedString_dtor(&FixedStrings_strAimHeadingMaxLeft); }
}   // namespace f4m_142b59c80

// @f4 0x142b59c80
// FixedStrings::`dynamic atexit destructor for 'strAimHeadingMaxRight''
namespace f4m_142b59c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimHeadingMaxRight;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimHeadingMaxRight() { BSFixedString_dtor(&FixedStrings_strAimHeadingMaxRight); }
}   // namespace f4m_142b59c90

// @f4 0x142b59c90
// FixedStrings::`dynamic atexit destructor for 'strAimLookingCurrent''
namespace f4m_142b59ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimLookingCurrent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimLookingCurrent() { BSFixedString_dtor(&FixedStrings_strAimLookingCurrent); }
}   // namespace f4m_142b59ca0

// @f4 0x142b59ca0
// FixedStrings::`dynamic atexit destructor for 'strAimLookingMaxDown''
namespace f4m_142b59cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimLookingMaxDown;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimLookingMaxDown() { BSFixedString_dtor(&FixedStrings_strAimLookingMaxDown); }
}   // namespace f4m_142b59cb0

// @f4 0x142b59cb0
// FixedStrings::`dynamic atexit destructor for 'strAimLookingMaxUp''
namespace f4m_142b59cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimLookingMaxUp;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimLookingMaxUp() { BSFixedString_dtor(&FixedStrings_strAimLookingMaxUp); }
}   // namespace f4m_142b59cc0

// @f4 0x142b59cc0
// FixedStrings::`dynamic atexit destructor for 'strAimSightsName''
namespace f4m_142b59cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimSightsName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimSightsName() { BSFixedString_dtor(&FixedStrings_strAimSightsName); }
}   // namespace f4m_142b59cd0

// @f4 0x142b59cd0
// FixedStrings::`dynamic atexit destructor for 'strAimWobble''
namespace f4m_142b59ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimWobble;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimWobble() { BSFixedString_dtor(&FixedStrings_strAimWobble); }
}   // namespace f4m_142b59ce0

// @f4 0x142b59ce0
// FixedStrings::`dynamic atexit destructor for 'strAimWobbleSpeedMult''
namespace f4m_142b59cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimWobbleSpeedMult;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAimWobbleSpeedMult() { BSFixedString_dtor(&FixedStrings_strAimWobbleSpeedMult); }
}   // namespace f4m_142b59cf0

// @f4 0x142b59cf0
// FixedStrings::`dynamic atexit destructor for 'strAllowRotation''
namespace f4m_142b59d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAllowRotation;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAllowRotation() { BSFixedString_dtor(&FixedStrings_strAllowRotation); }
}   // namespace f4m_142b59d00

// @f4 0x142b59d00
// FixedStrings::`dynamic atexit destructor for 'strAmmoMultiple''
namespace f4m_142b59d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAmmoMultiple;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAmmoMultiple() { BSFixedString_dtor(&FixedStrings_strAmmoMultiple); }
}   // namespace f4m_142b59d10

// @f4 0x142b59d10
// FixedStrings::`dynamic atexit destructor for 'strAmmoSingle''
namespace f4m_142b59d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAmmoSingle;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAmmoSingle() { BSFixedString_dtor(&FixedStrings_strAmmoSingle); }
}   // namespace f4m_142b59d20

// @f4 0x142b59d20
// FixedStrings::`dynamic atexit destructor for 'strAnimObjDraw''
namespace f4m_142b59d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimObjDraw;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAnimObjDraw() { BSFixedString_dtor(&FixedStrings_strAnimObjDraw); }
}   // namespace f4m_142b59d30

// @f4 0x142b59d30
// FixedStrings::`dynamic atexit destructor for 'strAnimObjLoad''
namespace f4m_142b59d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimObjLoad;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAnimObjLoad() { BSFixedString_dtor(&FixedStrings_strAnimObjLoad); }
}   // namespace f4m_142b59d40

// @f4 0x142b59d40
// FixedStrings::`dynamic atexit destructor for 'strAnimVariableScaleName''
namespace f4m_142b59d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimVariableScaleName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAnimVariableScaleName() { BSFixedString_dtor(&FixedStrings_strAnimVariableScaleName); }
}   // namespace f4m_142b59d50

// @f4 0x142b59d50
// FixedStrings::`dynamic atexit destructor for 'strAnimationDriven''
namespace f4m_142b59d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimationDriven;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAnimationDriven() { BSFixedString_dtor(&FixedStrings_strAnimationDriven); }
}   // namespace f4m_142b59d60

// @f4 0x142b59d60
// FixedStrings::`dynamic atexit destructor for 'strArmorModBodyPartPropName''
namespace f4m_142b59d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArmorModBodyPartPropName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strArmorModBodyPartPropName() { BSFixedString_dtor(&FixedStrings_strArmorModBodyPartPropName); }
}   // namespace f4m_142b59d70

// @f4 0x142b59d70
// FixedStrings::`dynamic atexit destructor for 'strArrow0''
namespace f4m_142b59d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrow0;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strArrow0() { BSFixedString_dtor(&FixedStrings_strArrow0); }
}   // namespace f4m_142b59d80

// @f4 0x142b59d80
// FixedStrings::`dynamic atexit destructor for 'strArrow''
namespace f4m_142b59d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrow;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strArrow() { BSFixedString_dtor(&FixedStrings_strArrow); }
}   // namespace f4m_142b59d90

// @f4 0x142b59d90
// FixedStrings::`dynamic atexit destructor for 'strArrowQuiver''
namespace f4m_142b59da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrowQuiver;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strArrowQuiver() { BSFixedString_dtor(&FixedStrings_strArrowQuiver); }
}   // namespace f4m_142b59da0

// @f4 0x142b59da0
// FixedStrings::`dynamic atexit destructor for 'strArrowRelease''
namespace f4m_142b59db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrowRelease;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strArrowRelease() { BSFixedString_dtor(&FixedStrings_strArrowRelease); }
}   // namespace f4m_142b59db0

// @f4 0x142b59db0
// FixedStrings::`dynamic atexit destructor for 'strAttachLight''
namespace f4m_142b59dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttachLight;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAttachLight() { BSFixedString_dtor(&FixedStrings_strAttachLight); }
}   // namespace f4m_142b59dc0

// @f4 0x142b59dc0
// FixedStrings::`dynamic atexit destructor for 'strAttachLightOverride''
namespace f4m_142b59dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttachLightOverride;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAttachLightOverride() { BSFixedString_dtor(&FixedStrings_strAttachLightOverride); }
}   // namespace f4m_142b59dd0

// @f4 0x142b59dd0
// FixedStrings::`dynamic atexit destructor for 'strAttachSound''
namespace f4m_142b59de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttachSound;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAttachSound() { BSFixedString_dtor(&FixedStrings_strAttachSound); }
}   // namespace f4m_142b59de0

// @f4 0x142b59de0
// FixedStrings::`dynamic atexit destructor for 'strAttackStopEvent''
namespace f4m_142b59df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttackStopEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAttackStopEvent() { BSFixedString_dtor(&FixedStrings_strAttackStopEvent); }
}   // namespace f4m_142b59df0

// @f4 0x142b59df0
// FixedStrings::`dynamic atexit destructor for 'strAttackWinEnd''
namespace f4m_142b59e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttackWinEnd;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAttackWinEnd() { BSFixedString_dtor(&FixedStrings_strAttackWinEnd); }
}   // namespace f4m_142b59e00

// @f4 0x142b59e00
// FixedStrings::`dynamic atexit destructor for 'strAttackWinStart''
namespace f4m_142b59e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttackWinStart;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAttackWinStart() { BSFixedString_dtor(&FixedStrings_strAttackWinStart); }
}   // namespace f4m_142b59e10

// @f4 0x142b59e10
// FixedStrings::`dynamic atexit destructor for 'strAxeBone''
namespace f4m_142b59e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAxeBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strAxeBone() { BSFixedString_dtor(&FixedStrings_strAxeBone); }
}   // namespace f4m_142b59e20

// @f4 0x142b59e20
// FixedStrings::`dynamic atexit destructor for 'strBackpack''
namespace f4m_142b59e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBackpack;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBackpack() { BSFixedString_dtor(&FixedStrings_strBackpack); }
}   // namespace f4m_142b59e30

// @f4 0x142b59e30
// FixedStrings::`dynamic atexit destructor for 'strBip01Spine2''
namespace f4m_142b59e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBip01Spine2;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBip01Spine2() { BSFixedString_dtor(&FixedStrings_strBip01Spine2); }
}   // namespace f4m_142b59e40

// @f4 0x142b59e40
// FixedStrings::`dynamic atexit destructor for 'strBip01Spine''
namespace f4m_142b59e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBip01Spine;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBip01Spine() { BSFixedString_dtor(&FixedStrings_strBip01Spine); }
}   // namespace f4m_142b59e50

// @f4 0x142b59e50
// FixedStrings::`dynamic atexit destructor for 'strBlastRadiusNode''
namespace f4m_142b59e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBlastRadiusNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBlastRadiusNode() { BSFixedString_dtor(&FixedStrings_strBlastRadiusNode); }
}   // namespace f4m_142b59e60

// @f4 0x142b59e60
// FixedStrings::`dynamic atexit destructor for 'strBodyMorphOffset''
namespace f4m_142b59e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBodyMorphOffset;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBodyMorphOffset() { BSFixedString_dtor(&FixedStrings_strBodyMorphOffset); }
}   // namespace f4m_142b59e70

// @f4 0x142b59e70
// FixedStrings::`dynamic atexit destructor for 'strBowBone''
namespace f4m_142b59e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBowBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBowBone() { BSFixedString_dtor(&FixedStrings_strBowBone); }
}   // namespace f4m_142b59e80

// @f4 0x142b59e80
// FixedStrings::`dynamic atexit destructor for 'strBowZoom''
namespace f4m_142b59e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBowZoom;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strBowZoom() { BSFixedString_dtor(&FixedStrings_strBowZoom); }
}   // namespace f4m_142b59e90

// @f4 0x142b59e90
// FixedStrings::`dynamic atexit destructor for 'strCameraControlNode''
namespace f4m_142b59ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCameraControlNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strCameraControlNode() { BSFixedString_dtor(&FixedStrings_strCameraControlNode); }
}   // namespace f4m_142b59ea0

// @f4 0x142b59ea0
// FixedStrings::`dynamic atexit destructor for 'strCloseString''
namespace f4m_142b59eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCloseString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strCloseString() { BSFixedString_dtor(&FixedStrings_strCloseString); }
}   // namespace f4m_142b59eb0

// @f4 0x142b59eb0
// FixedStrings::`dynamic atexit destructor for 'strConstraintOffset''
namespace f4m_142b59ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strConstraintOffset;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strConstraintOffset() { BSFixedString_dtor(&FixedStrings_strConstraintOffset); }
}   // namespace f4m_142b59ec0

// @f4 0x142b59ec0
// FixedStrings::`dynamic atexit destructor for 'strCrashLand''
namespace f4m_142b59ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCrashLand;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strCrashLand() { BSFixedString_dtor(&FixedStrings_strCrashLand); }
}   // namespace f4m_142b59ed0

// @f4 0x142b59ed0
// FixedStrings::`dynamic atexit destructor for 'strCullBoneEvent''
namespace f4m_142b59ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCullBoneEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strCullBoneEvent() { BSFixedString_dtor(&FixedStrings_strCullBoneEvent); }
}   // namespace f4m_142b59ee0

// @f4 0x142b59ee0
// FixedStrings::`dynamic atexit destructor for 'strDVPG''
namespace f4m_142b59ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDVPG;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDVPG() { BSFixedString_dtor(&FixedStrings_strDVPG); }
}   // namespace f4m_142b59ef0

// @f4 0x142b59ef0
// FixedStrings::`dynamic atexit destructor for 'strDaggerBone''
namespace f4m_142b59f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDaggerBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDaggerBone() { BSFixedString_dtor(&FixedStrings_strDaggerBone); }
}   // namespace f4m_142b59f00

// @f4 0x142b59f00
// FixedStrings::`dynamic atexit destructor for 'strDecal''
namespace f4m_142b59f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDecal;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDecal() { BSFixedString_dtor(&FixedStrings_strDecal); }
}   // namespace f4m_142b59f10

// @f4 0x142b59f10
// FixedStrings::`dynamic atexit destructor for 'strDecalNode''
namespace f4m_142b59f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDecalNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDecalNode() { BSFixedString_dtor(&FixedStrings_strDecalNode); }
}   // namespace f4m_142b59f20

// @f4 0x142b59f20
// FixedStrings::`dynamic atexit destructor for 'strDialogueCameraEventRefNode''
namespace f4m_142b59f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDialogueCameraEventRefNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDialogueCameraEventRefNode() { BSFixedString_dtor(&FixedStrings_strDialogueCameraEventRefNode); }
}   // namespace f4m_142b59f30

// @f4 0x142b59f30
// FixedStrings::`dynamic atexit destructor for 'strDialogueCameraMidGroundNode''
namespace f4m_142b59f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDialogueCameraMidGroundNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDialogueCameraMidGroundNode() { BSFixedString_dtor(&FixedStrings_strDialogueCameraMidGroundNode); }
}   // namespace f4m_142b59f40

// @f4 0x142b59f40
// FixedStrings::`dynamic atexit destructor for 'strDialogueCameraMidLookAtNode''
namespace f4m_142b59f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDialogueCameraMidLookAtNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDialogueCameraMidLookAtNode() { BSFixedString_dtor(&FixedStrings_strDialogueCameraMidLookAtNode); }
}   // namespace f4m_142b59f50

// @f4 0x142b59f50
// FixedStrings::`dynamic atexit destructor for 'strDirection''
namespace f4m_142b59f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDirection;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDirection() { BSFixedString_dtor(&FixedStrings_strDirection); }
}   // namespace f4m_142b59f60

// @f4 0x142b59f60
// FixedStrings::`dynamic atexit destructor for 'strDirectionDegrees''
namespace f4m_142b59f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDirectionDegrees;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDirectionDegrees() { BSFixedString_dtor(&FixedStrings_strDirectionDegrees); }
}   // namespace f4m_142b59f70

// @f4 0x142b59f70
// FixedStrings::`dynamic atexit destructor for 'strDismemberedLimbName''
namespace f4m_142b59f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDismemberedLimbName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDismemberedLimbName() { BSFixedString_dtor(&FixedStrings_strDismemberedLimbName); }
}   // namespace f4m_142b59f80

// @f4 0x142b59f80
// FixedStrings::`dynamic atexit destructor for 'strDogNose''
namespace f4m_142b59f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDogNose;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strDogNose() { BSFixedString_dtor(&FixedStrings_strDogNose); }
}   // namespace f4m_142b59f90

// @f4 0x142b59f90
// FixedStrings::`dynamic atexit destructor for 'strEditorMarker''
namespace f4m_142b59fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strEditorMarker;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strEditorMarker() { BSFixedString_dtor(&FixedStrings_strEditorMarker); }
}   // namespace f4m_142b59fa0

// @f4 0x142b59fa0
// FixedStrings::`dynamic atexit destructor for 'strEndAnim''
namespace f4m_142b59fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strEndAnim;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strEndAnim() { BSFixedString_dtor(&FixedStrings_strEndAnim); }
}   // namespace f4m_142b59fb0

// @f4 0x142b59fb0
// FixedStrings::`dynamic atexit destructor for 'strEnglish''
namespace f4m_142b59fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strEnglish;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strEnglish() { BSFixedString_dtor(&FixedStrings_strEnglish); }
}   // namespace f4m_142b59fc0

// @f4 0x142b59fc0
// FixedStrings::`dynamic atexit destructor for 'strFemaleOffset''
namespace f4m_142b59fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strFemaleOffset;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strFemaleOffset() { BSFixedString_dtor(&FixedStrings_strFemaleOffset); }
}   // namespace f4m_142b59fd0

// @f4 0x142b59fd0
// FixedStrings::`dynamic atexit destructor for 'strFlameProjectileLength''
namespace f4m_142b59fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strFlameProjectileLength;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strFlameProjectileLength() { BSFixedString_dtor(&FixedStrings_strFlameProjectileLength); }
}   // namespace f4m_142b59fe0

// @f4 0x142b59fe0
// FixedStrings::`dynamic atexit destructor for 'strForwardCastPointString''
namespace f4m_142b59ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strForwardCastPointString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strForwardCastPointString() { BSFixedString_dtor(&FixedStrings_strForwardCastPointString); }
}   // namespace f4m_142b59ff0

// @f4 0x142b59ff0
// FixedStrings::`dynamic atexit destructor for 'strGetUpType''
namespace f4m_142b5a000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strGetUpType;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strGetUpType() { BSFixedString_dtor(&FixedStrings_strGetUpType); }
}   // namespace f4m_142b5a000

// @f4 0x142b5a000
// FixedStrings::`dynamic atexit destructor for 'strGraphDeleting''
namespace f4m_142b5a010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strGraphDeleting;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strGraphDeleting() { BSFixedString_dtor(&FixedStrings_strGraphDeleting); }
}   // namespace f4m_142b5a010

// @f4 0x142b5a010
// FixedStrings::`dynamic atexit destructor for 'strHavokDynamicEvent''
namespace f4m_142b5a020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHavokDynamicEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHavokDynamicEvent() { BSFixedString_dtor(&FixedStrings_strHavokDynamicEvent); }
}   // namespace f4m_142b5a020

// @f4 0x142b5a020
// FixedStrings::`dynamic atexit destructor for 'strHeadMagicNode''
namespace f4m_142b5a030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHeadMagicNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHeadMagicNode() { BSFixedString_dtor(&FixedStrings_strHeadMagicNode); }
}   // namespace f4m_142b5a030

// @f4 0x142b5a030
// FixedStrings::`dynamic atexit destructor for 'strHitFrame''
namespace f4m_142b5a040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHitFrame;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHitFrame() { BSFixedString_dtor(&FixedStrings_strHitFrame); }
}   // namespace f4m_142b5a040

// @f4 0x142b5a040
// FixedStrings::`dynamic atexit destructor for 'strHitReactionBodyPart''
namespace f4m_142b5a050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHitReactionBodyPart;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHitReactionBodyPart() { BSFixedString_dtor(&FixedStrings_strHitReactionBodyPart); }
}   // namespace f4m_142b5a050

// @f4 0x142b5a050
// FixedStrings::`dynamic atexit destructor for 'strHitReactionDir''
namespace f4m_142b5a060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHitReactionDir;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHitReactionDir() { BSFixedString_dtor(&FixedStrings_strHitReactionDir); }
}   // namespace f4m_142b5a060

// @f4 0x142b5a060
// FixedStrings::`dynamic atexit destructor for 'strHitReactionXChainTwist''
namespace f4m_142b5a070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHitReactionXChainTwist;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHitReactionXChainTwist() { BSFixedString_dtor(&FixedStrings_strHitReactionXChainTwist); }
}   // namespace f4m_142b5a070

// @f4 0x142b5a070
// FixedStrings::`dynamic atexit destructor for 'strHitReactionYChainTwist''
namespace f4m_142b5a080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHitReactionYChainTwist;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHitReactionYChainTwist() { BSFixedString_dtor(&FixedStrings_strHitReactionYChainTwist); }
}   // namespace f4m_142b5a080

// @f4 0x142b5a080
// FixedStrings::`dynamic atexit destructor for 'strHitReactionZChainTwist''
namespace f4m_142b5a090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHitReactionZChainTwist;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHitReactionZChainTwist() { BSFixedString_dtor(&FixedStrings_strHitReactionZChainTwist); }
}   // namespace f4m_142b5a090

// @f4 0x142b5a090
// FixedStrings::`dynamic atexit destructor for 'strHorseSaddleNode''
namespace f4m_142b5a0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHorseSaddleNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHorseSaddleNode() { BSFixedString_dtor(&FixedStrings_strHorseSaddleNode); }
}   // namespace f4m_142b5a0a0

// @f4 0x142b5a0a0
// FixedStrings::`dynamic atexit destructor for 'strHorseSpeedSampled''
namespace f4m_142b5a0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHorseSpeedSampled;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHorseSpeedSampled() { BSFixedString_dtor(&FixedStrings_strHorseSpeedSampled); }
}   // namespace f4m_142b5a0b0

// @f4 0x142b5a0b0
// FixedStrings::`dynamic atexit destructor for 'strHumanoidFootIKEnable''
namespace f4m_142b5a0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strHumanoidFootIKEnable;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strHumanoidFootIKEnable() { BSFixedString_dtor(&FixedStrings_strHumanoidFootIKEnable); }
}   // namespace f4m_142b5a0c0

// @f4 0x142b5a0c0
// FixedStrings::`dynamic atexit destructor for 'strIdleStopEvent''
namespace f4m_142b5a0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIdleStopEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIdleStopEvent() { BSFixedString_dtor(&FixedStrings_strIdleStopEvent); }
}   // namespace f4m_142b5a0d0

// @f4 0x142b5a0d0
// FixedStrings::`dynamic atexit destructor for 'strIdleStopTime''
namespace f4m_142b5a0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIdleStopTime;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIdleStopTime() { BSFixedString_dtor(&FixedStrings_strIdleStopTime); }
}   // namespace f4m_142b5a0e0

// @f4 0x142b5a0e0
// FixedStrings::`dynamic atexit destructor for 'strImod''
namespace f4m_142b5a0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strImod;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strImod() { BSFixedString_dtor(&FixedStrings_strImod); }
}   // namespace f4m_142b5a0f0

// @f4 0x142b5a0f0
// FixedStrings::`dynamic atexit destructor for 'strInitialStumbleDirection''
namespace f4m_142b5a100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strInitialStumbleDirection;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strInitialStumbleDirection() { BSFixedString_dtor(&FixedStrings_strInitialStumbleDirection); }
}   // namespace f4m_142b5a100

// @f4 0x142b5a100
// FixedStrings::`dynamic atexit destructor for 'strInjured''
namespace f4m_142b5a110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strInjured;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strInjured() { BSFixedString_dtor(&FixedStrings_strInjured); }
}   // namespace f4m_142b5a110

// @f4 0x142b5a110
// FixedStrings::`dynamic atexit destructor for 'strIsAimActive''
namespace f4m_142b5a120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsAimActive;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsAimActive() { BSFixedString_dtor(&FixedStrings_strIsAimActive); }
}   // namespace f4m_142b5a120

// @f4 0x142b5a120
// FixedStrings::`dynamic atexit destructor for 'strIsBowZoomed''
namespace f4m_142b5a130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsBowZoomed;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsBowZoomed() { BSFixedString_dtor(&FixedStrings_strIsBowZoomed); }
}   // namespace f4m_142b5a130

// @f4 0x142b5a130
// FixedStrings::`dynamic atexit destructor for 'strIsFemale''
namespace f4m_142b5a140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsFemale;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsFemale() { BSFixedString_dtor(&FixedStrings_strIsFemale); }
}   // namespace f4m_142b5a140

// @f4 0x142b5a140
// FixedStrings::`dynamic atexit destructor for 'strIsFirstPerson''
namespace f4m_142b5a150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsFirstPerson;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsFirstPerson() { BSFixedString_dtor(&FixedStrings_strIsFirstPerson); }
}   // namespace f4m_142b5a150

// @f4 0x142b5a150
// FixedStrings::`dynamic atexit destructor for 'strIsGraphDriven''
namespace f4m_142b5a160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsGraphDriven;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsGraphDriven() { BSFixedString_dtor(&FixedStrings_strIsGraphDriven); }
}   // namespace f4m_142b5a160

// @f4 0x142b5a160
// FixedStrings::`dynamic atexit destructor for 'strIsInMT''
namespace f4m_142b5a170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsInMT;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsInMT() { BSFixedString_dtor(&FixedStrings_strIsInMT); }
}   // namespace f4m_142b5a170

// @f4 0x142b5a170
// FixedStrings::`dynamic atexit destructor for 'strIsInSneak''
namespace f4m_142b5a180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsInSneak;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsInSneak() { BSFixedString_dtor(&FixedStrings_strIsInSneak); }
}   // namespace f4m_142b5a180

// @f4 0x142b5a180
// FixedStrings::`dynamic atexit destructor for 'strIsLeftCastReady''
namespace f4m_142b5a190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsLeftCastReady;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsLeftCastReady() { BSFixedString_dtor(&FixedStrings_strIsLeftCastReady); }
}   // namespace f4m_142b5a190

// @f4 0x142b5a190
// FixedStrings::`dynamic atexit destructor for 'strIsNPC''
namespace f4m_142b5a1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsNPC;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsNPC() { BSFixedString_dtor(&FixedStrings_strIsNPC); }
}   // namespace f4m_142b5a1a0

// @f4 0x142b5a1a0
// FixedStrings::`dynamic atexit destructor for 'strIsPlayer''
namespace f4m_142b5a1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsPlayer;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsPlayer() { BSFixedString_dtor(&FixedStrings_strIsPlayer); }
}   // namespace f4m_142b5a1b0

// @f4 0x142b5a1b0
// FixedStrings::`dynamic atexit destructor for 'strIsRightCastReady''
namespace f4m_142b5a1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsRightCastReady;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsRightCastReady() { BSFixedString_dtor(&FixedStrings_strIsRightCastReady); }
}   // namespace f4m_142b5a1c0

// @f4 0x142b5a1c0
// FixedStrings::`dynamic atexit destructor for 'strIsShouting''
namespace f4m_142b5a1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsShouting;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsShouting() { BSFixedString_dtor(&FixedStrings_strIsShouting); }
}   // namespace f4m_142b5a1d0

// @f4 0x142b5a1d0
// FixedStrings::`dynamic atexit destructor for 'strIsVoiceReady''
namespace f4m_142b5a1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strIsVoiceReady;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strIsVoiceReady() { BSFixedString_dtor(&FixedStrings_strIsVoiceReady); }
}   // namespace f4m_142b5a1e0

// @f4 0x142b5a1e0
// FixedStrings::`dynamic atexit destructor for 'strLand''
namespace f4m_142b5a1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLand;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLand() { BSFixedString_dtor(&FixedStrings_strLand); }
}   // namespace f4m_142b5a1f0

// @f4 0x142b5a1f0
// FixedStrings::`dynamic atexit destructor for 'strLandTypeIndex''
namespace f4m_142b5a200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLandTypeIndex;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLandTypeIndex() { BSFixedString_dtor(&FixedStrings_strLandTypeIndex); }
}   // namespace f4m_142b5a200

// @f4 0x142b5a200
// FixedStrings::`dynamic atexit destructor for 'strLaserSightsName''
namespace f4m_142b5a210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLaserSightsName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLaserSightsName() { BSFixedString_dtor(&FixedStrings_strLaserSightsName); }
}   // namespace f4m_142b5a210

// @f4 0x142b5a210
// FixedStrings::`dynamic atexit destructor for 'strLeft''
namespace f4m_142b5a220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLeft;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLeft() { BSFixedString_dtor(&FixedStrings_strLeft); }
}   // namespace f4m_142b5a220

// @f4 0x142b5a220
// FixedStrings::`dynamic atexit destructor for 'strLeftGraphName''
namespace f4m_142b5a230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLeftGraphName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLeftGraphName() { BSFixedString_dtor(&FixedStrings_strLeftGraphName); }
}   // namespace f4m_142b5a230

// @f4 0x142b5a230
// FixedStrings::`dynamic atexit destructor for 'strLeftMagicNode''
namespace f4m_142b5a240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLeftMagicNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLeftMagicNode() { BSFixedString_dtor(&FixedStrings_strLeftMagicNode); }
}   // namespace f4m_142b5a240

// @f4 0x142b5a240
// FixedStrings::`dynamic atexit destructor for 'strLeftSpellRelease''
namespace f4m_142b5a250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLeftSpellRelease;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLeftSpellRelease() { BSFixedString_dtor(&FixedStrings_strLeftSpellRelease); }
}   // namespace f4m_142b5a250

// @f4 0x142b5a250
// FixedStrings::`dynamic atexit destructor for 'strLeftWeaponSpeed''
namespace f4m_142b5a260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLeftWeaponSpeed;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLeftWeaponSpeed() { BSFixedString_dtor(&FixedStrings_strLeftWeaponSpeed); }
}   // namespace f4m_142b5a260

// @f4 0x142b5a260
// FixedStrings::`dynamic atexit destructor for 'strLightOff''
namespace f4m_142b5a270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLightOff;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLightOff() { BSFixedString_dtor(&FixedStrings_strLightOff); }
}   // namespace f4m_142b5a270

// @f4 0x142b5a270
// FixedStrings::`dynamic atexit destructor for 'strLightOn''
namespace f4m_142b5a280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLightOn;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLightOn() { BSFixedString_dtor(&FixedStrings_strLightOn); }
}   // namespace f4m_142b5a280

// @f4 0x142b5a280
// FixedStrings::`dynamic atexit destructor for 'strLimbNodeName''
namespace f4m_142b5a290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLimbNodeName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLimbNodeName() { BSFixedString_dtor(&FixedStrings_strLimbNodeName); }
}   // namespace f4m_142b5a290

// @f4 0x142b5a290
// FixedStrings::`dynamic atexit destructor for 'strLookAtNode''
namespace f4m_142b5a2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLookAtNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLookAtNode() { BSFixedString_dtor(&FixedStrings_strLookAtNode); }
}   // namespace f4m_142b5a2a0

// @f4 0x142b5a2a0
// FixedStrings::`dynamic atexit destructor for 'strLookAtOnGain''
namespace f4m_142b5a2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLookAtOnGain;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLookAtOnGain() { BSFixedString_dtor(&FixedStrings_strLookAtOnGain); }
}   // namespace f4m_142b5a2b0

// @f4 0x142b5a2b0
// FixedStrings::`dynamic atexit destructor for 'strLookAtOnLeadIn''
namespace f4m_142b5a2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLookAtOnLeadIn;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLookAtOnLeadIn() { BSFixedString_dtor(&FixedStrings_strLookAtOnLeadIn); }
}   // namespace f4m_142b5a2c0

// @f4 0x142b5a2c0
// FixedStrings::`dynamic atexit destructor for 'strLookAtOutOfRange''
namespace f4m_142b5a2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strLookAtOutOfRange;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strLookAtOutOfRange() { BSFixedString_dtor(&FixedStrings_strLookAtOutOfRange); }
}   // namespace f4m_142b5a2d0

// @f4 0x142b5a2d0
// FixedStrings::`dynamic atexit destructor for 'strMaceBone''
namespace f4m_142b5a2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMaceBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMaceBone() { BSFixedString_dtor(&FixedStrings_strMaceBone); }
}   // namespace f4m_142b5a2e0

// @f4 0x142b5a2e0
// FixedStrings::`dynamic atexit destructor for 'strMagicLeft''
namespace f4m_142b5a2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMagicLeft;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMagicLeft() { BSFixedString_dtor(&FixedStrings_strMagicLeft); }
}   // namespace f4m_142b5a2f0

// @f4 0x142b5a2f0
// FixedStrings::`dynamic atexit destructor for 'strMagicOther''
namespace f4m_142b5a300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMagicOther;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMagicOther() { BSFixedString_dtor(&FixedStrings_strMagicOther); }
}   // namespace f4m_142b5a300

// @f4 0x142b5a300
// FixedStrings::`dynamic atexit destructor for 'strMagicRight''
namespace f4m_142b5a310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMagicRight;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMagicRight() { BSFixedString_dtor(&FixedStrings_strMagicRight); }
}   // namespace f4m_142b5a310

// @f4 0x142b5a310
// FixedStrings::`dynamic atexit destructor for 'strMantleDistance''
namespace f4m_142b5a320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMantleDistance;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMantleDistance() { BSFixedString_dtor(&FixedStrings_strMantleDistance); }
}   // namespace f4m_142b5a320

// @f4 0x142b5a320
// FixedStrings::`dynamic atexit destructor for 'strMantleHeight''
namespace f4m_142b5a330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMantleHeight;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMantleHeight() { BSFixedString_dtor(&FixedStrings_strMantleHeight); }
}   // namespace f4m_142b5a330

// @f4 0x142b5a330
// FixedStrings::`dynamic atexit destructor for 'strMarkerSource''
namespace f4m_142b5a340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMarkerSource;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMarkerSource() { BSFixedString_dtor(&FixedStrings_strMarkerSource); }
}   // namespace f4m_142b5a340

// @f4 0x142b5a340
// FixedStrings::`dynamic atexit destructor for 'strMarkerTarget''
namespace f4m_142b5a350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMarkerTarget;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMarkerTarget() { BSFixedString_dtor(&FixedStrings_strMarkerTarget); }
}   // namespace f4m_142b5a350

// @f4 0x142b5a350
// FixedStrings::`dynamic atexit destructor for 'strMaxHeadTrackAngle''
namespace f4m_142b5a360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMaxHeadTrackAngle;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMaxHeadTrackAngle() { BSFixedString_dtor(&FixedStrings_strMaxHeadTrackAngle); }
}   // namespace f4m_142b5a360

// @f4 0x142b5a360
// FixedStrings::`dynamic atexit destructor for 'strModelSwapNode''
namespace f4m_142b5a370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strModelSwapNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strModelSwapNode() { BSFixedString_dtor(&FixedStrings_strModelSwapNode); }
}   // namespace f4m_142b5a370

// @f4 0x142b5a370
// FixedStrings::`dynamic atexit destructor for 'strMovementDirection''
namespace f4m_142b5a380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strMovementDirection;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strMovementDirection() { BSFixedString_dtor(&FixedStrings_strMovementDirection); }
}   // namespace f4m_142b5a380

// @f4 0x142b5a380
// FixedStrings::`dynamic atexit destructor for 'strNifRound''
namespace f4m_142b5a390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strNifRound;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strNifRound() { BSFixedString_dtor(&FixedStrings_strNifRound); }
}   // namespace f4m_142b5a390

// @f4 0x142b5a390
// FixedStrings::`dynamic atexit destructor for 'strObjectActivated''
namespace f4m_142b5a3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strObjectActivated;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strObjectActivated() { BSFixedString_dtor(&FixedStrings_strObjectActivated); }
}   // namespace f4m_142b5a3a0

// @f4 0x142b5a3a0
// FixedStrings::`dynamic atexit destructor for 'strOpenString''
namespace f4m_142b5a3b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strOpenString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strOpenString() { BSFixedString_dtor(&FixedStrings_strOpenString); }
}   // namespace f4m_142b5a3b0

// @f4 0x142b5a3b0
// FixedStrings::`dynamic atexit destructor for 'strOriginPointString''
namespace f4m_142b5a3c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strOriginPointString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strOriginPointString() { BSFixedString_dtor(&FixedStrings_strOriginPointString); }
}   // namespace f4m_142b5a3c0

// @f4 0x142b5a3c0
// FixedStrings::`dynamic atexit destructor for 'strPairedKillTarget''
namespace f4m_142b5a3d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPairedKillTarget;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPairedKillTarget() { BSFixedString_dtor(&FixedStrings_strPairedKillTarget); }
}   // namespace f4m_142b5a3d0

// @f4 0x142b5a3d0
// FixedStrings::`dynamic atexit destructor for 'strPartialCover''
namespace f4m_142b5a3e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPartialCover;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPartialCover() { BSFixedString_dtor(&FixedStrings_strPartialCover); }
}   // namespace f4m_142b5a3e0

// @f4 0x142b5a3e0
// FixedStrings::`dynamic atexit destructor for 'strPerchFireNode''
namespace f4m_142b5a3f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPerchFireNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPerchFireNode() { BSFixedString_dtor(&FixedStrings_strPerchFireNode); }
}   // namespace f4m_142b5a3f0

// @f4 0x142b5a3f0
// FixedStrings::`dynamic atexit destructor for 'strPermanentDecal''
namespace f4m_142b5a400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPermanentDecal;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPermanentDecal() { BSFixedString_dtor(&FixedStrings_strPermanentDecal); }
}   // namespace f4m_142b5a400

// @f4 0x142b5a400
// FixedStrings::`dynamic atexit destructor for 'strPickup''
namespace f4m_142b5a410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPickup;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPickup() { BSFixedString_dtor(&FixedStrings_strPickup); }
}   // namespace f4m_142b5a410

// @f4 0x142b5a410
// FixedStrings::`dynamic atexit destructor for 'strPinnedLimb''
namespace f4m_142b5a420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPinnedLimb;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPinnedLimb() { BSFixedString_dtor(&FixedStrings_strPinnedLimb); }
}   // namespace f4m_142b5a420

// @f4 0x142b5a420
// FixedStrings::`dynamic atexit destructor for 'strPlayerResponse''
namespace f4m_142b5a430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPlayerResponse;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPlayerResponse() { BSFixedString_dtor(&FixedStrings_strPlayerResponse); }
}   // namespace f4m_142b5a430

// @f4 0x142b5a430
// FixedStrings::`dynamic atexit destructor for 'strPowered''
namespace f4m_142b5a440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPowered;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPowered() { BSFixedString_dtor(&FixedStrings_strPowered); }
}   // namespace f4m_142b5a440

// @f4 0x142b5a440
// FixedStrings::`dynamic atexit destructor for 'strPreHitFrame''
namespace f4m_142b5a450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPreHitFrame;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPreHitFrame() { BSFixedString_dtor(&FixedStrings_strPreHitFrame); }
}   // namespace f4m_142b5a450

// @f4 0x142b5a450
// FixedStrings::`dynamic atexit destructor for 'strPrn''
namespace f4m_142b5a460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strPrn;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strPrn() { BSFixedString_dtor(&FixedStrings_strPrn); }
}   // namespace f4m_142b5a460

// @f4 0x142b5a460
// FixedStrings::`dynamic atexit destructor for 'strProjectileNode''
namespace f4m_142b5a470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strProjectileNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strProjectileNode() { BSFixedString_dtor(&FixedStrings_strProjectileNode); }
}   // namespace f4m_142b5a470

// @f4 0x142b5a470
// FixedStrings::`dynamic atexit destructor for 'strQuiverBone''
namespace f4m_142b5a480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strQuiverBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strQuiverBone() { BSFixedString_dtor(&FixedStrings_strQuiverBone); }
}   // namespace f4m_142b5a480

// @f4 0x142b5a480
// FixedStrings::`dynamic atexit destructor for 'strRaceHeadSkinned''
namespace f4m_142b5a490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRaceHeadSkinned;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRaceHeadSkinned() { BSFixedString_dtor(&FixedStrings_strRaceHeadSkinned); }
}   // namespace f4m_142b5a490

// @f4 0x142b5a490
// FixedStrings::`dynamic atexit destructor for 'strRefAttachNode''
namespace f4m_142b5a4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRefAttachNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRefAttachNode() { BSFixedString_dtor(&FixedStrings_strRefAttachNode); }
}   // namespace f4m_142b5a4a0

// @f4 0x142b5a4a0
// FixedStrings::`dynamic atexit destructor for 'strReloadComplete''
namespace f4m_142b5a4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strReloadComplete;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strReloadComplete() { BSFixedString_dtor(&FixedStrings_strReloadComplete); }
}   // namespace f4m_142b5a4b0

// @f4 0x142b5a4b0
// FixedStrings::`dynamic atexit destructor for 'strReloadEnd''
namespace f4m_142b5a4c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strReloadEnd;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strReloadEnd() { BSFixedString_dtor(&FixedStrings_strReloadEnd); }
}   // namespace f4m_142b5a4c0

// @f4 0x142b5a4c0
// FixedStrings::`dynamic atexit destructor for 'strReloadSpeedMult''
namespace f4m_142b5a4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strReloadSpeedMult;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strReloadSpeedMult() { BSFixedString_dtor(&FixedStrings_strReloadSpeedMult); }
}   // namespace f4m_142b5a4d0

// @f4 0x142b5a4d0
// FixedStrings::`dynamic atexit destructor for 'strRightGraphName''
namespace f4m_142b5a4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRightGraphName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRightGraphName() { BSFixedString_dtor(&FixedStrings_strRightGraphName); }
}   // namespace f4m_142b5a4e0

// @f4 0x142b5a4e0
// FixedStrings::`dynamic atexit destructor for 'strRightMagicNode''
namespace f4m_142b5a4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRightMagicNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRightMagicNode() { BSFixedString_dtor(&FixedStrings_strRightMagicNode); }
}   // namespace f4m_142b5a4f0

// @f4 0x142b5a4f0
// FixedStrings::`dynamic atexit destructor for 'strRightSpellRelease''
namespace f4m_142b5a500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRightSpellRelease;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRightSpellRelease() { BSFixedString_dtor(&FixedStrings_strRightSpellRelease); }
}   // namespace f4m_142b5a500

// @f4 0x142b5a500
// FixedStrings::`dynamic atexit destructor for 'strRimod''
namespace f4m_142b5a510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRimod;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRimod() { BSFixedString_dtor(&FixedStrings_strRimod); }
}   // namespace f4m_142b5a510

// @f4 0x142b5a510
// FixedStrings::`dynamic atexit destructor for 'strRotationPointString''
namespace f4m_142b5a520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strRotationPointString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strRotationPointString() { BSFixedString_dtor(&FixedStrings_strRotationPointString); }
}   // namespace f4m_142b5a520

// @f4 0x142b5a520
// FixedStrings::`dynamic atexit destructor for 'strScb''
namespace f4m_142b5a530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strScb;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strScb() { BSFixedString_dtor(&FixedStrings_strScb); }
}   // namespace f4m_142b5a530

// @f4 0x142b5a530
// FixedStrings::`dynamic atexit destructor for 'strSecondSyncFootLeftEvent''
namespace f4m_142b5a540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSecondSyncFootLeftEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSecondSyncFootLeftEvent() { BSFixedString_dtor(&FixedStrings_strSecondSyncFootLeftEvent); }
}   // namespace f4m_142b5a540

// @f4 0x142b5a540
// FixedStrings::`dynamic atexit destructor for 'strSecondSyncFootRightEvent''
namespace f4m_142b5a550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSecondSyncFootRightEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSecondSyncFootRightEvent() { BSFixedString_dtor(&FixedStrings_strSecondSyncFootRightEvent); }
}   // namespace f4m_142b5a550

// @f4 0x142b5a550
// FixedStrings::`dynamic atexit destructor for 'strShieldBone''
namespace f4m_142b5a560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strShieldBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strShieldBone() { BSFixedString_dtor(&FixedStrings_strShieldBone); }
}   // namespace f4m_142b5a560

// @f4 0x142b5a560
// FixedStrings::`dynamic atexit destructor for 'strSightedSpeedMult''
namespace f4m_142b5a570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSightedSpeedMult;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSightedSpeedMult() { BSFixedString_dtor(&FixedStrings_strSightedSpeedMult); }
}   // namespace f4m_142b5a570

// @f4 0x142b5a570
// FixedStrings::`dynamic atexit destructor for 'strSinkMaxPointString''
namespace f4m_142b5a580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSinkMaxPointString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSinkMaxPointString() { BSFixedString_dtor(&FixedStrings_strSinkMaxPointString); }
}   // namespace f4m_142b5a580

// @f4 0x142b5a580
// FixedStrings::`dynamic atexit destructor for 'strSkinnedDecalNode''
namespace f4m_142b5a590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSkinnedDecalNode;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSkinnedDecalNode() { BSFixedString_dtor(&FixedStrings_strSkinnedDecalNode); }
}   // namespace f4m_142b5a590

// @f4 0x142b5a590
// FixedStrings::`dynamic atexit destructor for 'strSnapToDirectAtTarget''
namespace f4m_142b5a5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSnapToDirectAtTarget;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSnapToDirectAtTarget() { BSFixedString_dtor(&FixedStrings_strSnapToDirectAtTarget); }
}   // namespace f4m_142b5a5a0

// @f4 0x142b5a5a0
// FixedStrings::`dynamic atexit destructor for 'strSoundMarker''
namespace f4m_142b5a5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSoundMarker;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSoundMarker() { BSFixedString_dtor(&FixedStrings_strSoundMarker); }
}   // namespace f4m_142b5a5b0

// @f4 0x142b5a5b0
// FixedStrings::`dynamic atexit destructor for 'strSpecialIdle_AreaEffect''
namespace f4m_142b5a5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSpecialIdle_AreaEffect;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSpecialIdle_AreaEffect() { BSFixedString_dtor(&FixedStrings_strSpecialIdle_AreaEffect); }
}   // namespace f4m_142b5a5c0

// @f4 0x142b5a5c0
// FixedStrings::`dynamic atexit destructor for 'strSpeed''
namespace f4m_142b5a5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSpeed;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSpeed() { BSFixedString_dtor(&FixedStrings_strSpeed); }
}   // namespace f4m_142b5a5d0

// @f4 0x142b5a5d0
// FixedStrings::`dynamic atexit destructor for 'strSpeedSampled''
namespace f4m_142b5a5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSpeedSampled;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSpeedSampled() { BSFixedString_dtor(&FixedStrings_strSpeedSampled); }
}   // namespace f4m_142b5a5e0

// @f4 0x142b5a5e0
// FixedStrings::`dynamic atexit destructor for 'strSpeedSmoothed''
namespace f4m_142b5a5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSpeedSmoothed;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSpeedSmoothed() { BSFixedString_dtor(&FixedStrings_strSpeedSmoothed); }
}   // namespace f4m_142b5a5f0

// @f4 0x142b5a5f0
// FixedStrings::`dynamic atexit destructor for 'strStaggerDirection''
namespace f4m_142b5a600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strStaggerDirection;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strStaggerDirection() { BSFixedString_dtor(&FixedStrings_strStaggerDirection); }
}   // namespace f4m_142b5a600

// @f4 0x142b5a600
// FixedStrings::`dynamic atexit destructor for 'strStaggerMagnitude''
namespace f4m_142b5a610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strStaggerMagnitude;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strStaggerMagnitude() { BSFixedString_dtor(&FixedStrings_strStaggerMagnitude); }
}   // namespace f4m_142b5a610

// @f4 0x142b5a610
// FixedStrings::`dynamic atexit destructor for 'strStopEffect''
namespace f4m_142b5a620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strStopEffect;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strStopEffect() { BSFixedString_dtor(&FixedStrings_strStopEffect); }
}   // namespace f4m_142b5a620

// @f4 0x142b5a620
// FixedStrings::`dynamic atexit destructor for 'strStumpGeomName''
namespace f4m_142b5a630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strStumpGeomName;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strStumpGeomName() { BSFixedString_dtor(&FixedStrings_strStumpGeomName); }
}   // namespace f4m_142b5a630

// @f4 0x142b5a630
// FixedStrings::`dynamic atexit destructor for 'strSwordBone''
namespace f4m_142b5a640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSwordBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSwordBone() { BSFixedString_dtor(&FixedStrings_strSwordBone); }
}   // namespace f4m_142b5a640

// @f4 0x142b5a640
// FixedStrings::`dynamic atexit destructor for 'strSyncFootLeftEvent''
namespace f4m_142b5a650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncFootLeftEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncFootLeftEvent() { BSFixedString_dtor(&FixedStrings_strSyncFootLeftEvent); }
}   // namespace f4m_142b5a650

// @f4 0x142b5a650
// FixedStrings::`dynamic atexit destructor for 'strSyncFootRightEvent''
namespace f4m_142b5a660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncFootRightEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncFootRightEvent() { BSFixedString_dtor(&FixedStrings_strSyncFootRightEvent); }
}   // namespace f4m_142b5a660

// @f4 0x142b5a660
// FixedStrings::`dynamic atexit destructor for 'strSyncForwardState''
namespace f4m_142b5a670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncForwardState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncForwardState() { BSFixedString_dtor(&FixedStrings_strSyncForwardState); }
}   // namespace f4m_142b5a670

// @f4 0x142b5a670
// FixedStrings::`dynamic atexit destructor for 'strSyncGunDown''
namespace f4m_142b5a680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncGunDown;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncGunDown() { BSFixedString_dtor(&FixedStrings_strSyncGunDown); }
}   // namespace f4m_142b5a680

// @f4 0x142b5a680
// FixedStrings::`dynamic atexit destructor for 'strSyncJumpState''
namespace f4m_142b5a690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncJumpState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncJumpState() { BSFixedString_dtor(&FixedStrings_strSyncJumpState); }
}   // namespace f4m_142b5a690

// @f4 0x142b5a690
// FixedStrings::`dynamic atexit destructor for 'strSyncLocomotionState''
namespace f4m_142b5a6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncLocomotionState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncLocomotionState() { BSFixedString_dtor(&FixedStrings_strSyncLocomotionState); }
}   // namespace f4m_142b5a6a0

// @f4 0x142b5a6a0
// FixedStrings::`dynamic atexit destructor for 'strSyncSightedState''
namespace f4m_142b5a6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncSightedState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncSightedState() { BSFixedString_dtor(&FixedStrings_strSyncSightedState); }
}   // namespace f4m_142b5a6b0

// @f4 0x142b5a6b0
// FixedStrings::`dynamic atexit destructor for 'strSyncStrafeState''
namespace f4m_142b5a6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncStrafeState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncStrafeState() { BSFixedString_dtor(&FixedStrings_strSyncStrafeState); }
}   // namespace f4m_142b5a6c0

// @f4 0x142b5a6c0
// FixedStrings::`dynamic atexit destructor for 'strSyncSwimState''
namespace f4m_142b5a6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncSwimState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncSwimState() { BSFixedString_dtor(&FixedStrings_strSyncSwimState); }
}   // namespace f4m_142b5a6d0

// @f4 0x142b5a6d0
// FixedStrings::`dynamic atexit destructor for 'strSyncTurnState''
namespace f4m_142b5a6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strSyncTurnState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strSyncTurnState() { BSFixedString_dtor(&FixedStrings_strSyncTurnState); }
}   // namespace f4m_142b5a6e0

// @f4 0x142b5a6e0
// FixedStrings::`dynamic atexit destructor for 'strTorchFire''
namespace f4m_142b5a6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTorchFire;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTorchFire() { BSFixedString_dtor(&FixedStrings_strTorchFire); }
}   // namespace f4m_142b5a6f0

// @f4 0x142b5a6f0
// FixedStrings::`dynamic atexit destructor for 'strTunneling''
namespace f4m_142b5a700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTunneling;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTunneling() { BSFixedString_dtor(&FixedStrings_strTunneling); }
}   // namespace f4m_142b5a700

// @f4 0x142b5a700
// FixedStrings::`dynamic atexit destructor for 'strTurnDelta''
namespace f4m_142b5a710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTurnDelta;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTurnDelta() { BSFixedString_dtor(&FixedStrings_strTurnDelta); }
}   // namespace f4m_142b5a710

// @f4 0x142b5a710
// FixedStrings::`dynamic atexit destructor for 'strTurnDeltaSmoothed''
namespace f4m_142b5a720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTurnDeltaSmoothed;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTurnDeltaSmoothed() { BSFixedString_dtor(&FixedStrings_strTurnDeltaSmoothed); }
}   // namespace f4m_142b5a720

// @f4 0x142b5a720
// FixedStrings::`dynamic atexit destructor for 'strTweenEndEvent''
namespace f4m_142b5a730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTweenEndEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTweenEndEvent() { BSFixedString_dtor(&FixedStrings_strTweenEndEvent); }
}   // namespace f4m_142b5a730

// @f4 0x142b5a730
// FixedStrings::`dynamic atexit destructor for 'strTweenPosition''
namespace f4m_142b5a740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTweenPosition;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTweenPosition() { BSFixedString_dtor(&FixedStrings_strTweenPosition); }
}   // namespace f4m_142b5a740

// @f4 0x142b5a740
// FixedStrings::`dynamic atexit destructor for 'strTweenRotateEndEvent''
namespace f4m_142b5a750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTweenRotateEndEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTweenRotateEndEvent() { BSFixedString_dtor(&FixedStrings_strTweenRotateEndEvent); }
}   // namespace f4m_142b5a750

// @f4 0x142b5a750
// FixedStrings::`dynamic atexit destructor for 'strTweenRotateStartEvent''
namespace f4m_142b5a760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTweenRotateStartEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTweenRotateStartEvent() { BSFixedString_dtor(&FixedStrings_strTweenRotateStartEvent); }
}   // namespace f4m_142b5a760

// @f4 0x142b5a760
// FixedStrings::`dynamic atexit destructor for 'strTweenRotation''
namespace f4m_142b5a770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTweenRotation;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTweenRotation() { BSFixedString_dtor(&FixedStrings_strTweenRotation); }
}   // namespace f4m_142b5a770

// @f4 0x142b5a770
// FixedStrings::`dynamic atexit destructor for 'strTweenStartEvent''
namespace f4m_142b5a780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strTweenStartEvent;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strTweenStartEvent() { BSFixedString_dtor(&FixedStrings_strTweenStartEvent); }
}   // namespace f4m_142b5a780

// @f4 0x142b5a780
// FixedStrings::`dynamic atexit destructor for 'strUnequip''
namespace f4m_142b5a790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strUnequip;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strUnequip() { BSFixedString_dtor(&FixedStrings_strUnequip); }
}   // namespace f4m_142b5a790

// @f4 0x142b5a790
// FixedStrings::`dynamic atexit destructor for 'strUnpowered''
namespace f4m_142b5a7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strUnpowered;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strUnpowered() { BSFixedString_dtor(&FixedStrings_strUnpowered); }
}   // namespace f4m_142b5a7a0

// @f4 0x142b5a7a0
// FixedStrings::`dynamic atexit destructor for 'strUpperBody''
namespace f4m_142b5a7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strUpperBody;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strUpperBody() { BSFixedString_dtor(&FixedStrings_strUpperBody); }
}   // namespace f4m_142b5a7b0

// @f4 0x142b5a7b0
// FixedStrings::`dynamic atexit destructor for 'strVelocityZ''
namespace f4m_142b5a7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strVelocityZ;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strVelocityZ() { BSFixedString_dtor(&FixedStrings_strVelocityZ); }
}   // namespace f4m_142b5a7c0

// @f4 0x142b5a7c0
// FixedStrings::`dynamic atexit destructor for 'strVoiceRelease''
namespace f4m_142b5a7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strVoiceRelease;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strVoiceRelease() { BSFixedString_dtor(&FixedStrings_strVoiceRelease); }
}   // namespace f4m_142b5a7d0

// @f4 0x142b5a7d0
// FixedStrings::`dynamic atexit destructor for 'strWantSprint''
namespace f4m_142b5a7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWantSprint;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWantSprint() { BSFixedString_dtor(&FixedStrings_strWantSprint); }
}   // namespace f4m_142b5a7e0

// @f4 0x142b5a7e0
// FixedStrings::`dynamic atexit destructor for 'strWardStrengthC''
namespace f4m_142b5a7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWardStrengthC;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWardStrengthC() { BSFixedString_dtor(&FixedStrings_strWardStrengthC); }
}   // namespace f4m_142b5a7f0

// @f4 0x142b5a7f0
// FixedStrings::`dynamic atexit destructor for 'strWeapBackBone''
namespace f4m_142b5a800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeapBackBone;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeapBackBone() { BSFixedString_dtor(&FixedStrings_strWeapBackBone); }
}   // namespace f4m_142b5a800

// @f4 0x142b5a800
// FixedStrings::`dynamic atexit destructor for 'strWeapon''
namespace f4m_142b5a810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeapon;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeapon() { BSFixedString_dtor(&FixedStrings_strWeapon); }
}   // namespace f4m_142b5a810

// @f4 0x142b5a810
// FixedStrings::`dynamic atexit destructor for 'strWeaponAdjust''
namespace f4m_142b5a820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponAdjust;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponAdjust() { BSFixedString_dtor(&FixedStrings_strWeaponAdjust); }
}   // namespace f4m_142b5a820

// @f4 0x142b5a820
// FixedStrings::`dynamic atexit destructor for 'strWeaponCharge''
namespace f4m_142b5a830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponCharge;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponCharge() { BSFixedString_dtor(&FixedStrings_strWeaponCharge); }
}   // namespace f4m_142b5a830

// @f4 0x142b5a830
// FixedStrings::`dynamic atexit destructor for 'strWeaponDrawnSyncState''
namespace f4m_142b5a840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponDrawnSyncState;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponDrawnSyncState() { BSFixedString_dtor(&FixedStrings_strWeaponDrawnSyncState); }
}   // namespace f4m_142b5a840

// @f4 0x142b5a840
// FixedStrings::`dynamic atexit destructor for 'strWeaponFire''
namespace f4m_142b5a850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponFire;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponFire() { BSFixedString_dtor(&FixedStrings_strWeaponFire); }
}   // namespace f4m_142b5a850

// @f4 0x142b5a850
// FixedStrings::`dynamic atexit destructor for 'strWeaponLeft''
namespace f4m_142b5a860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponLeft;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponLeft() { BSFixedString_dtor(&FixedStrings_strWeaponLeft); }
}   // namespace f4m_142b5a860

// @f4 0x142b5a860
// FixedStrings::`dynamic atexit destructor for 'strWeaponLeftSwing''
namespace f4m_142b5a870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponLeftSwing;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponLeftSwing() { BSFixedString_dtor(&FixedStrings_strWeaponLeftSwing); }
}   // namespace f4m_142b5a870

// @f4 0x142b5a870
// FixedStrings::`dynamic atexit destructor for 'strWeaponPower''
namespace f4m_142b5a880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponPower;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponPower() { BSFixedString_dtor(&FixedStrings_strWeaponPower); }
}   // namespace f4m_142b5a880

// @f4 0x142b5a880
// FixedStrings::`dynamic atexit destructor for 'strWeaponSpeed''
namespace f4m_142b5a890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponSpeed;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponSpeed() { BSFixedString_dtor(&FixedStrings_strWeaponSpeed); }
}   // namespace f4m_142b5a890

// @f4 0x142b5a890
// FixedStrings::`dynamic atexit destructor for 'strWeaponSwing''
namespace f4m_142b5a8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWeaponSwing;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWeaponSwing() { BSFixedString_dtor(&FixedStrings_strWeaponSwing); }
}   // namespace f4m_142b5a8a0

// @f4 0x142b5a8a0
// FixedStrings::`dynamic atexit destructor for 'strWorkshopPowerInputString''
namespace f4m_142b5a8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWorkshopPowerInputString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWorkshopPowerInputString() { BSFixedString_dtor(&FixedStrings_strWorkshopPowerInputString); }
}   // namespace f4m_142b5a8b0

// @f4 0x142b5a8b0
// FixedStrings::`dynamic atexit destructor for 'strWorkshopPowerOutputString''
namespace f4m_142b5a8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWorkshopPowerOutputString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWorkshopPowerOutputString() { BSFixedString_dtor(&FixedStrings_strWorkshopPowerOutputString); }
}   // namespace f4m_142b5a8c0

// @f4 0x142b5a8c0
// FixedStrings::`dynamic atexit destructor for 'strWorkshopSnapPointString''
namespace f4m_142b5a8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strWorkshopSnapPointString;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_strWorkshopSnapPointString() { BSFixedString_dtor(&FixedStrings_strWorkshopSnapPointString); }
}   // namespace f4m_142b5a8d0

// @f4 0x142b5a8d0
// FixedStrings::`dynamic atexit destructor for 'striIsPlayer''
namespace f4m_142b5a8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_striIsPlayer;
void BSFixedString_dtor(void *object);

void FixedStrings_destroy_striIsPlayer() { BSFixedString_dtor(&FixedStrings_striIsPlayer); }
}   // namespace f4m_142b5a8e0
