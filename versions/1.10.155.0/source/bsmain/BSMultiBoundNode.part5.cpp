#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141cd8700
// BSMultiBoundNode::CreateObject   bsmultiboundnode.cpp:233
namespace f4m_141cd8710 {
// BSMultiBoundNode_CreateObject: BSMultiBoundNode creation function: allocates a 16-byte aligned node from the
// small-block pool, builds the NiNode base, installs the vtable and clears the multi-bound
// fields.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class BSMultiBoundNode
{
public:
    virtual ~BSMultiBoundNode() {}

    void BSNiNode_ctor();

    unsigned char pad008[0x138];
    void* multiBound;
    unsigned int cullingMode;
    unsigned char pad14c[0x4];
};

BSMultiBoundNode* BSMultiBoundNode_CreateObject()
{
    if (DAT_1438cce00.state != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSMultiBoundNode* node = static_cast<BSMultiBoundNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x150, 0x10, true));
    if (node) {
        node->BSNiNode_ctor();
        node->BSMultiBoundNode::~BSMultiBoundNode();
        node->multiBound = 0;
        *reinterpret_cast<unsigned long long*>(&node->cullingMode) = 0;
        return node;
    }
    return 0;
}
}   // namespace f4m_141cd8710

// @f4 0x141cd8a10
// BSMultiBoundNode::UpdateWorldBound   bsmultiboundnode.cpp:387
namespace f4m_141cd8a20 {
// src: PC_PDB_2019 0x141cd8a20

class NiBound
{
public:
    void Set(const NiPoint3& center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class BSMultiBoundShape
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
    virtual void Slot45();
    virtual bool GetNiBound(NiBound*);
};
template<class T> class NiPointer
{
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};
class BSMultiBound
{
public:
    unsigned char prefix[0x18];
    NiPointer<BSMultiBoundShape> spShape;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeBound[0xa8];
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
    T& operator[](unsigned int i) const { return data[i]; }
};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeTail[8];
};
class BSNiNode : public NiNode {};
class BSCullingProcess
{
public:
    enum BSCPCullingType : int;
};
class BSMultiBoundNode : public BSNiNode
{
public:
    virtual void UpdateWorldBound();
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};
static_assert(sizeof(BSMultiBoundNode) == 0x150, "BSMultiBoundNode layout");

void BSMultiBoundNode::UpdateWorldBound()
{
    if (spMultiBound && spMultiBound->spShape)
    {
        spMultiBound->spShape->GetNiBound(&worldBound);
        return;
    }

    unsigned int count = children.freeIndex;
    worldBound.m_iRadiusAsInt = 0;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
        {
            worldBound.Set(child->worldBound.m_kCenter, child->worldBound.m_fRadius);
            ++i;
            break;
        }
    }
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
            worldBound.Merge(&child->worldBound);
    }
}
}   // namespace f4m_141cd8a20

// @f4 0x141cd8d40
// BSMultiBoundNode::FindMultiboundNode   bsmultiboundnode.cpp:466
namespace f4m_141cd8d50 {
// src: PC_PDB_2019 0x141cd8d50
class NiRTTI
{
public:
    const char* name;
    const NiRTTI* base;
};
extern "C" const NiRTTI BSMultiBoundNode_ms_RTTI;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
private:
    unsigned char objectState[0x20];
};

class NiNode;
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    unsigned char sceneState[0xf0];
};
class NiNode : public NiAVObject { unsigned char childState[0x20]; };
class BSNiNode : public NiNode {};
class BSMultiBound;
template<class T> class NiPointer { T* ptr; };
class BSCullingProcess { public: enum BSCPCullingType : int; };

class BSMultiBoundNode : public BSNiNode
{
public:
    static BSMultiBoundNode* FindMultiboundNode(NiAVObject* apObject);
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(BSMultiBoundNode) == 0x150, "BSMultiBoundNode layout");

inline BSMultiBoundNode* ExactCast(NiAVObject* p)
{
    if (p && p->GetRTTI() == &BSMultiBoundNode_ms_RTTI)
        return static_cast<BSMultiBoundNode*>(p);
    return 0;
}

BSMultiBoundNode* BSMultiBoundNode::FindMultiboundNode(NiAVObject* apObject)
{
    if (apObject)
    {
        while (!ExactCast(apObject))
        {
            if (!apObject->m_pkParent)
                return 0;
            apObject = apObject->m_pkParent;
        }
    }
    if (apObject && apObject->GetRTTI() == &BSMultiBoundNode_ms_RTTI)
        return static_cast<BSMultiBoundNode*>(apObject);
    return 0;
}
}   // namespace f4m_141cd8d50

// @f4 0x142af4de0
// `dynamic initializer for 'BSMultiBoundNode::ms_RTTI''   bsmultiboundnode.cpp:34
namespace f4m_142af4df0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundNode type by name.  src: STRING "BSMultiBoundNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundNode_ms_RTTI, "BSMultiBoundNode", &BSNiNode_ms_RTTI);
}
}   // namespace f4m_142af4df0
