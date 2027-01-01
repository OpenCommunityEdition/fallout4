#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141cd8550
// BSMultiBoundNode::LoadBinary   bsmultiboundnode.cpp:156
namespace f4m_141cd8560 {
uint64_t NiNode_LoadBinary();
uint64_t NiStream_ReadLinkID(uint64_t);
class DispatchInterface141cd8560_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSMultiBoundNode_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiNode_LoadBinary();
    const uint64_t callResult2 = NiStream_ReadLinkID(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    if (value3 < 0x4e) {
        return callResult2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cd8560_3d*>(value4)->Invoke(arg1 + 0x148, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cd8560

// @f4 0x141cd8660
// BSMultiBoundNode::SaveBinary   bsmultiboundnode.cpp:200
namespace f4m_141cd8670 {
// Writes a multi-bound node: its node data, a link to its multi-bound object, then its culling mode.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void NiNode_SaveBinary(NiStream& stream);   // NiNode::SaveBinary, the base class's own
};

// src: RTTI (BSMultiBound)
class BSMultiBound : public NiObject
{
};

// src: RTTI (BSMultiBoundNode); its two fields as the NIF format names them (NifTools nif.xml).
class BSMultiBoundNode : public NiNode
{
public:
    void BSMultiBoundNode_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;
    uint32_t cullingMode;
};

void BSMultiBoundNode::BSMultiBoundNode_SaveBinary(NiStream& stream)
{
    NiNode::NiNode_SaveBinary(stream);
    stream.SaveLinkID(multiBound);
    stream.ostr->Write(&cullingMode, sizeof(cullingMode));
}
}   // namespace f4m_141cd8670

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

// @f4 0x141cd8800
// BSMultiBoundNode::~BSMultiBoundNode   bsmultiboundnode.cpp:115
namespace f4m_141cd8810 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_141cd8810
{
public:
    virtual ~RefObject_141cd8810();
    virtual void DeleteThis();

    uint32_t refCount;      // 0x08
};

class Handle_141cd8810
{
public:
    ~Handle_141cd8810() throw()
    {
        RefObject_141cd8810* p = object;
        if (p && AtomicDecrement((long*)&p->refCount) == 0)
            p->DeleteThis();
    }

    void Reset() throw()
    {
        RefObject_141cd8810* p = object;
        if (p) {
            object = 0;
            if (AtomicDecrement((long*)&p->refCount) == 0)
                p->DeleteThis();
        }
    }

    RefObject_141cd8810* object;
};

class Base_FUN_141cd4a20
{
public:
    virtual void v0();
    virtual ~Base_FUN_141cd4a20() throw();

    char pad08[0x140 - 0x8];
};

class BSMultiBoundNode : public Base_FUN_141cd4a20
{
public:
    virtual ~BSMultiBoundNode() throw();

    Handle_141cd8810 multiBound;    // 0x140
};

BSMultiBoundNode::~BSMultiBoundNode() throw()
{
    multiBound.Reset();
}
}   // namespace f4m_141cd8810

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

// @f4 0x141cd8ed0
// BSMultiBoundNode::`scalar deleting destructor'
namespace f4m_141cd8ee0 {
extern "C" {
extern const void* const DAT_142e31e98[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
}

struct RefCountedHandle_141cd8ee0
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;                             
};

struct NodeObject_141cd8ee0
{
    const void* const* vtable;                 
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
    uint64_t unk68;                            
    uint64_t unk70;                            
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint64_t unk88;                            
    uint64_t unk90;                            
    uint64_t unk98;                            
    uint64_t unkA0;                            
    uint64_t unkA8;                            
    uint64_t unkB0;                            
    uint64_t unkB8;                            
    uint64_t unkC0;                            
    uint64_t unkC8;                            
    uint64_t unkD0;                            
    uint64_t unkD8;                            
    uint64_t unkE0;                            
    uint64_t unkE8;                            
    uint64_t unkF0;                            
    uint64_t unkF8;                            
    uint64_t unk100;                           
    uint64_t unk108;                           
    uint64_t unk110;                           
    uint64_t unk118;                           
    uint64_t unk120;                           
    uint64_t unk128;                           
    uint64_t unk130;                           
    uint64_t unk138;                           
    RefCountedHandle_141cd8ee0* unk140;        
};

void BSNiNode_dtor(NodeObject_141cd8ee0* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, bool flag);

void* BSMultiBoundNode_scalar_deleting_destructor(NodeObject_141cd8ee0* object, uint32_t flags)
{
    object->vtable = DAT_142e31e98;

    RefCountedHandle_141cd8ee0* oldHandle = object->unk140;
    if (oldHandle)
    {
        object->unk140 = 0;
        long count0 = _InterlockedDecrement(&oldHandle->refCount);
        if (count0 == 0)
            oldHandle->DeleteThis();
    }

    RefCountedHandle_141cd8ee0* nextHandle = object->unk140;
    if (nextHandle)
    {
        if (_InterlockedDecrement(&nextHandle->refCount) == 0)
            nextHandle->DeleteThis();
    }

    BSNiNode_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141cd8ee0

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
