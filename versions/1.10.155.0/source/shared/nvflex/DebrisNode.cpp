#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <string.h>
#include <new>

// @f4 0x140265b20
// NVFlex::DebrisNode::CreateClone   debrisnode.cpp:37
namespace f4m_140265b30 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NVFlex_DebrisNode_ctor(unsigned __int64);
void BSNiNode_CopyMembers(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 NVFlex_DebrisNode_CreateClone(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x150, 0x10, true);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = NVFlex_DebrisNode_ctor(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	BSNiNode_CopyMembers(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_140265b30

// @f4 0x140265c30
// NVFlex::DebrisNode::DebrisNode   debrisnode.cpp:67
namespace f4m_140265c40 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct RefCounted_265c40
{
    void* vtable;
    volatile int32_t refCount;
};

extern RefCounted_265c40* DAT_1458e1160;

// Stand-in for the node base class; constructor is BSNiNode_ctor.
class NodeBase_FUN_141cd4740
{
public:
    NodeBase_FUN_141cd4740(void* unused, bool flag) throw();
    virtual ~NodeBase_FUN_141cd4740();
    void NiObjectNET_SetName(const BSFixedString& name) throw();

    char pad08[0x140 - 0x8];
    RefCounted_265c40* shared;      // 0x140
};

namespace NVFlex
{
    class DebrisNode : public NodeBase_FUN_141cd4740
    {
    public:
        DebrisNode(void* arg);
        virtual ~DebrisNode();
    };

    DebrisNode::DebrisNode(void* arg) : NodeBase_FUN_141cd4740(arg, true)
    {
        shared = DAT_1458e1160;
        if (shared)
            _InterlockedIncrement((long*)&shared->refCount);
        NiObjectNET_SetName(BSFixedString("FLEX"));
    }
}
}   // namespace f4m_140265c40

// @f4 0x140265d20
// NVFlex::DebrisNode::AttachRigidBody   debrisnode.cpp:87
namespace f4m_140265d30 {
class NiAVObject;

class NiNode
{
public:
    uint64_t m_nodeFields[40];
};

class TaskQueueInterface
{
public:
    void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abAttachToRoot, bool abKeepWorldTransform);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct GeometryVisitor
{
};

void BSVisit_TraverseScenegraphGeometries(NiAVObject* apObject, const GeometryVisitor& arVisitor);

namespace NVFlex
{
    class DebrisInstanceManager
    {
    public:
        void AddDebrisInstance(NiAVObject* node);
    };

    class DebrisNode : public NiNode
    {
    public:
        DebrisInstanceManager* m_instanceManager;

        void AttachRigidBody(NiAVObject* node);
    };

    // src: PC_PDB_2019 0x140265d30
    void DebrisNode::AttachRigidBody(NiAVObject* node)
    {
        if (node)
        {
            TaskQueueInterface_pInstance->QueueNodeAttach(node, this, true, false);
            BSVisit_TraverseScenegraphGeometries(node, GeometryVisitor());
            m_instanceManager->AddDebrisInstance(node);
        }
    }
}
}   // namespace f4m_140265d30

// @f4 0x140265d80
// NVFlex::DebrisNode::DetachRigidBody   debrisnode.cpp:114
namespace f4m_140265d90 {
uint64_t NVFlex_DebrisInstanceManager_RemoveDebrisInstance(uint64_t);
uint64_t TaskQueueInterface_QueueNodeDetach(uint64_t, uint64_t);

extern uint64_t TaskQueueInterface_pInstance;

void NVFlex_DebrisNode_DetachRigidBody(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x140);
        NVFlex_DebrisInstanceManager_RemoveDebrisInstance(value101);
        const uint64_t value251 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueNodeDetach(value251, arg2);
    }
}
}   // namespace f4m_140265d90

// @f4 0x140265dd0
// <lambda_e306b361088b27f02cdc07c61af7eb9d>::operator()   debrisnode.cpp:77
namespace f4m_140265de0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(unsigned __int64);

unsigned int lambda_e306b361_op_call(Object* apThis)
{
	NVFlex_DebrisInstanceManager_RemoveDebrisInstance(apThis->p0->u140);
	return 1;
}
}   // namespace f4m_140265de0

// @f4 0x140265e00
// <lambda_16cc9d12dc81e5a4931b51b860db1870>::operator()   debrisnode.cpp:95
namespace f4m_140265e10 {
// The RTTI descriptor the object's kind must match.  src: RTTI
extern "C" char BSLightingShaderProperty_ms_RTTI;

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x10 / 8];
    void* (*kind)(Object*);  // 0x10
};

// The object reached through the argument: its table and the flags at 0xe2.
// src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x000
    uint8_t pad008[0xda];
    uint16_t flags;        // 0x0e2
};

// The argument holding the object reference.  src: reasoned name
struct Holder {
    uint8_t pad000[0x138];
    Object* object;  // 0x138
};

// Marks the referenced object when it is of the expected kind.  src: reasoned name
int lambda_16cc9d12_op_call(void* self, Holder* holder)
{
    Object* object = holder->object;
    if (object != NULL) {
        if (object->vtable->kind(object) == &BSLightingShaderProperty_ms_RTTI)
            object->flags = 1;
    }

    return 0;
}
}   // namespace f4m_140265e10

// @f4 0x140265e50
// <lambda_16cc9d12dc81e5a4931b51b860db1870>::<helper_func_cdecl>   debrisnode.cpp:103
namespace f4m_140265e60 {
class DispatchInterface140265e60_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];

uint32_t lambda_16cc9d12(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140265e60_18*>(value1)->Invoke();
    if (callResult1 != reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {
        return 0;
    }
    *reinterpret_cast<uint16_t*>(value1 + 0xe2) = static_cast<uint16_t>(1);
    return 0;
}
}   // namespace f4m_140265e60

// @f4 0x140265ef0
// NiNode::ForEachChild<<lambda_e306b361088b27f02cdc07c61af7eb9d> >   ninode.inl:64
namespace f4m_140265f00 {
void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(__int64, __int64);

static inline bool HasMoreChildren(uint32_t index, uint16_t count)
{
    return index < count && index <= count;
}

int NiNode_ForEachChild(__int64 a0, __int64 a1)
{
    uint64_t functor = (uint64_t)a1;
    uint64_t node = (uint64_t)a0;
    uint32_t index = 0;
    while (HasMoreChildren(index, *(uint16_t*)((uint8_t*)node + 0x132)))
    {
        uint64_t* children = (uint64_t*)(*(uint64_t*)((uint8_t*)node + 0x128));
        uint64_t child = children[index];
        if (child != 0)
        {
            uint64_t holder = *(uint64_t*)functor;
            uint64_t target = *(uint64_t*)((uint8_t*)holder + 0x140);
            NVFlex_DebrisInstanceManager_RemoveDebrisInstance((__int64)target, (__int64)child);
        }
        ++index;
    }
    return 1;
}
}   // namespace f4m_140265f00

// @f4 0x140265f60
// BSVisit::TraverseScenegraphGeometries<<lambda_16cc9d12dc81e5a4931b51b860db1870> >   bsnodevisitation.h:165
namespace f4m_140265f70 {
class NiRTTI;
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
class NiNode;
class BSGeometry;
class NiAVObject;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class NiGeometry* IsNiGeometry();
    virtual BSGeometry* IsGeometry();
};

template<class T> struct NiPointer { T* m_pObject; };

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};
class NiProperty : public NiObjectNET {};
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    struct RenderPassArray { class BSRenderPass* pPassList; };
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList, kDebugRenderPassList;
    class BSFadeNode* pFadeNode;
    class BSEffectShaderData* pEffectData;
    class BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};
struct NiColorA { float r, g, b, a; };
class BSLightingShaderProperty : public BSShaderProperty {
public:
    NiColorA kProjectedUVParams, kProjectedUVColor;
    RenderPassArray kDepthMapRenderPassListA[3];
    class BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    class NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale, fForcedDarkness, fSpecularLODFade, fEnvmapLODFade;
    unsigned int uiBaseTechniqueID, ClearCommandBufferCount;
    unsigned short usDebugTintIndex, uiStencilRef;
};

namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}

namespace BSVisit {
struct DebrisGeometryVisitor {
    BSVisitControl operator()(BSGeometry* geometry) const {
        NiProperty* property = geometry->spProperties[1].m_pObject;
        if (property && property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
            static_cast<BSLightingShaderProperty*>(property)->uiStencilRef = 1;
        return Continue;
    }
};

// src: PC_PDB_2019 0x140265f70
template<class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (apAVObject) {
        if (BSGeometry* geometry = apAVObject->IsGeometry()) {
            result = visitor(geometry);
        } else if (NiNode* node = apAVObject->IsNode()) {
            const unsigned int count = node->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < count && result != BSVisit::Stop; ++i) {
                NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DebrisGeometryVisitor>(NiAVObject*, const DebrisGeometryVisitor&);
}

}   // namespace f4m_140265f70

// @f4 0x140266090
// NVFlex::DebrisNode::`scalar deleting destructor'
namespace f4m_1402660a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NVFlex_DebrisNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* NVFlex_DebrisNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NVFlex_DebrisNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1402660a0

// @f4 0x140266100
// NVFlex::DebrisNode::GetRTTI   debrisnode.h:30
namespace f4m_140266110 {
class NiObject;
class NiRTTI;

extern "C" NiRTTI NVFlex_DebrisNode_ms_RTTI;

// src: RTTI and class-name string, NVFlex::DebrisNode::GetRTTI, slot 2.
extern "C" const NiRTTI* NVFlex_DebrisNode_GetRTTI(const NiObject*)
{
    return &NVFlex_DebrisNode_ms_RTTI;
}
}   // namespace f4m_140266110

// @f4 0x140266110
// BSTSingletonSDM<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared>::QInstance   bstsingleton.h:200
namespace f4m_140266120 {
extern void* DAT_1458e1160;

void* BSTSingletonSDM_QInstance()
{
    return DAT_1458e1160;
}
}   // namespace f4m_140266120

// @f4 0x140266120
// BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> > >::QInstance   bstsingleton.h:138
namespace f4m_140266130 {
// A global singleton pointer.
extern void* DAT_1458e1160;

// Returns the singleton stored at DAT_1458e1160.
void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1458e1160;
}
}   // namespace f4m_140266130

// @f4 0x140266130
// NiPointer<NVFlex::DebrisInstanceManager>::Release   nismartpointer.h:82
namespace f4m_140266140 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140266140 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140266140 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_140266140* a_object);
};

void Object_140266140::NiPointer_Release(Inner_140266140* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140266140

// @f4 0x1429bd580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429bd590 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd590

// @f4 0x1429bd590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429bd5a0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bd5a0

// @f4 0x1429bd5a0
// `dynamic initializer for 'NVFlex::DebrisNode::ms_RTTI''   debrisnode.cpp:31
namespace f4m_1429bd5b0 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t NVFlex_DebrisNode_ms_RTTI;
extern uint8_t BSNiNode_ms_RTTI;
}

// src: string DebrisNode; registers this Gamebryo type.
void RegisterType_DebrisNode()
{
    NiRTTI_ctor(&NVFlex_DebrisNode_ms_RTTI, "DebrisNode", &BSNiNode_ms_RTTI);
}
}   // namespace f4m_1429bd5b0

// @f4 0x142b60cc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b60cd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b60cd0

// @f4 0x142b60cd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b60ce0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b60ce0
