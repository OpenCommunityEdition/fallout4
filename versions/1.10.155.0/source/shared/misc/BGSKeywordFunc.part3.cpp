#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <atomic>

// @f4 0x1401b14e0
// BGSKeywordFunc::RemapNode   bgskeywordfunc.cpp:47
namespace f4m_1401b14f0 {
struct FixedNodeName
{
    const char* text;
};

struct SceneNode;
typedef SceneNode* (*FindNodeByName)(SceneNode*, const FixedNodeName*);

struct SceneNode
{
    const char* dispatch;

    SceneNode* Find(const FixedNodeName* name)
    {
        return (*reinterpret_cast<const FindNodeByName*>(dispatch + 0x170))(this, name);
    }
};

struct ProjectileNodeSet
{
    void* dispatch;
    FixedNodeName* nodeNames;
    uint32_t nameCapacity;
    uint32_t nameStorage;
    uint32_t nameCount;
    uint32_t nodeFlags;
    void* nodeOwner;
    SceneNode* root;
};

struct NodeVisitor
{
    ProjectileNodeSet* owner;
    SceneNode** target;
};

extern uint32_t DAT_1458d4ac0;
extern FixedNodeName sDefaultRemapSource_f;
extern FixedNodeName sDefaultRemapTarget_f;

void BSFixedString_ctor(FixedNodeName* name, const char* text);
void RemapNode_2_destroy_sDefaultRemapSource();
void RemapNode_2_destroy_sDefaultRemapTarget();
int atexit_f(void (*cleanup)());
void BSVisit_TraverseScenegraphAVObjectsPostOrder(SceneNode* root, NodeVisitor* visitor);

void BGSKeywordFunc_RemapNode(ProjectileNodeSet* nodes)
{
    const FixedNodeName* name = &sDefaultRemapSource_f;
    if (!(DAT_1458d4ac0 & 1))
    {
        DAT_1458d4ac0 |= 1;
        BSFixedString_ctor(&sDefaultRemapSource_f, "ProjectileNode");
        atexit_f(RemapNode_2_destroy_sDefaultRemapSource);
    }
    if (!(DAT_1458d4ac0 & 2))
    {
        DAT_1458d4ac0 |= 2;
        BSFixedString_ctor(&sDefaultRemapTarget_f, "P-ProjectileNode");
        atexit_f(RemapNode_2_destroy_sDefaultRemapTarget);
    }

    if (nodes->root)
    {
        if (nodes->nameCount > 1)
            name = &nodes->nodeNames[1];
        SceneNode* target = nodes->root->Find(name);
        if (target)
        {
            NodeVisitor visitor = { nodes, &target };
            BSVisit_TraverseScenegraphAVObjectsPostOrder(nodes->root, &visitor);
        }
    }
}
}   // namespace f4m_1401b14f0

// @f4 0x1401b15d0
// <lambda_dc1c99aed9882c89044fb1299498e518>::operator()   bgskeywordfunc.cpp:69
namespace f4m_1401b15e0 {
class BSFixedString
{
public:
    ~BSFixedString();

    const void* pData;
};

class NiAVObject;
class NiNode;

struct NiObjectVTable
{
    void* objectFunctions[4];
    NiNode* (*IsNode)(NiAVObject*);
    void* sceneFunctions[53];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool InsertExtraData(NiExtraData* extra);

    const NiObjectVTable* vtable;
    unsigned char objectData[0x20];
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;
    unsigned char localRotation[0x30];
    NiPoint3 localTranslate;
};

class NiNode : public NiAVObject {};
namespace BSConnectPoint
{
    class Parent
    {
    public:
        NiNode* FindParent(NiNode* root, const char* suffix, NiNode* alternateRoot) const;

        long refCount;
        BSFixedString parentName;
        BSFixedString name;
        float rotation[4];
        NiPoint3 position;
    };

    class Parents : public NiExtraData {};

    class ChildOrigin : public NiExtraData
    {
    public:
        void SetOrigin(NiNode* origin, bool weak);
    };
}

class KeywordElements : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    const BSFixedString& operator[](uint32_t index) const
    {
        return static_cast<const BSFixedString*>(data)[index];
    }
};

struct KeywordFunctionParameters
{
    KeywordElements elements;
};

class lambda_dc1c99aed9882c89044fb1299498e518
{
public:
    int operator()(NiAVObject* apObject) const;

    const KeywordFunctionParameters* parameters;
    NiAVObject** sourceNode;
};

extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString sDefaultRemapTarget_f;
extern const char DAT_142c4bb83[];

void BSConnectPoint_Parents_FindMatch(const BSConnectPoint::Parents* parents, BSConnectPoint::Parent** result,
                   const BSFixedString& name, const char* suffix);
BSConnectPoint::ChildOrigin* BSConnectPoint_ChildOrigin_ctor(void* memory);

// src: PC_PDB_2019 0x1401b15e0
int lambda_dc1c99aed9882c89044fb1299498e518::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {

        const BSConnectPoint::Parents* parents =
            static_cast<const BSConnectPoint::Parents*>(apObject->GetExtraData(BSConnectPoint_Parents_TagS));
        if (parents)
        {
            const BSFixedString& targetName =
                parameters->elements.size > 2 ? parameters->elements[2] : sDefaultRemapTarget_f;
            BSConnectPoint::Parent* spparent;
            BSConnectPoint_Parents_FindMatch(parents, &spparent, targetName, DAT_142c4bb83);
            if (spparent)
            {
                NiPoint3 position;
                position.x = spparent->position.x;
                position.y = spparent->position.y;
                position.z = spparent->position.z;
                (*sourceNode)->localTranslate = position;

                BSConnectPoint::Parent* connectPoint = spparent;
                NiNode* parent = connectPoint->FindParent(apObject->vtable->IsNode(apObject), nullptr, nullptr);
                if (parent)
                {
                    NiNode* origin = (*sourceNode)->parent;
                    bool weak = false;
                    for (NiNode* ancestor = parent; ancestor; ancestor = ancestor->parent)
                    {
                        if (ancestor == origin)
                        {
                            weak = true;
                            break;
                        }
                    }

                    BSConnectPoint::ChildOrigin* childOrigin;
                    void* memory = MemoryManager::Instance().Allocate(0x30, 0, false);
                    if (memory)
                    {
                        childOrigin = BSConnectPoint_ChildOrigin_ctor(memory);
                        if (childOrigin)
                        childOrigin->IncRefCount();
                    }
                    else
                    {
                        childOrigin = nullptr;
                    }

                    childOrigin->SetOrigin(origin, weak);
                    (*sourceNode)->InsertExtraData(childOrigin);
                    parent->vtable->AttachChild(parent, *sourceNode, true);

                    if (childOrigin)
                    childOrigin->DecRefCount();
                }

                BSConnectPoint::Parent* releasing = spparent;
                if (releasing && _InterlockedDecrement(&releasing->refCount) == 0)
                {
                    releasing->name.~BSFixedString();
                    releasing->parentName.~BSFixedString();
                    MemoryManager::Instance().Deallocate(releasing, false);
                }
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401b15e0

// @f4 0x1401b17e0
// BGSKeywordFunc::RegisterFunctions   bgskeywordfunc.cpp:134
namespace f4m_1401b17f0 {
// src: PDB 1.10.155 BGSKeywordFunc::RegisterFunctions
// Registers the "remapNode" function in the global keyword scatter table once.

struct KeywordFunctionParameters;
typedef void (*KeywordFunction)(const KeywordFunctionParameters* params);

struct NoOpPreviousValueFunctor {
    unsigned char unused;
};

extern "C" {
extern unsigned char bFunctionsRegistered;         // registration flag
extern const char DAT_142c5cf10[];          // "remapNode"
extern unsigned char DAT_1436d94a0[];       // keyword scatter table
extern void* DAT_1436d94c0;                 // scatter table entries

BSFixedString* BSFixedString_ctor(BSFixedString* self, const char* text);
void BSFixedString_dtor(BSFixedString* self);
void BSCRC32_GenerateCRC(unsigned int* outCRC, uint64_t key, unsigned int initial);

void BGSKeywordFunc_RemapNode(const KeywordFunctionParameters* params);  // src: PDB 1.10.155 BGSKeywordFunc::RemapNode
bool BSTScatterTableKernel_SetAt(void* table, void* entries, unsigned int hash, const BSFixedString* key, KeywordFunction* value, NoOpPreviousValueFunctor* previousValueHandler);
void BSTScatterTableBase_Rehash(void* table);
}

void BGSKeywordFunc_RegisterFunctions()
{
    if (bFunctionsRegistered == 0)
    {
        NoOpPreviousValueFunctor arPreviousValueHandler;
        unsigned int aiCRC;
        KeywordFunction aValue = BGSKeywordFunc_RemapNode;
        BSFixedString keyStorage;
        BSFixedString* key = BSFixedString_ctor(&keyStorage, DAT_142c5cf10);

        BSCRC32_GenerateCRC(&aiCRC, *(uint64_t*)key, 0);
        unsigned int hash = aiCRC;
        while (!BSTScatterTableKernel_SetAt(DAT_1436d94a0, DAT_1436d94c0, hash, key, &aValue, &arPreviousValueHandler))
            BSTScatterTableBase_Rehash(DAT_1436d94a0);
        BSFixedString_dtor(&keyStorage);
        bFunctionsRegistered = 1;
    }
}
}   // namespace f4m_1401b17f0

// @f4 0x1401b1bf0
// BSVisit::TraverseScenegraphAVObjectsPostOrder<<lambda_dc1c99aed9882c89044fb1299498e518> >   bsnodevisitation.h:468
namespace f4m_1401b1c00 {
class BGSKeyword;
class NiNode;

void BSFixedString_dtor(BSFixedString* string);

// src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
class NiTransform {
public:
    float m_Rotate[12];                                  // 0x00, NiMatrix3
    NiPoint3 m_Translate;                                // 0x30
    float m_fScale;                                      // 0x3C
};

// src: PDB 1.10.155
class NiBound {
public:
    NiPoint3 m_kCenter;                                  // 0x00
    float m_fRadius;                                     // 0x0C
};

// src: PDB 1.10.155
class NiObject;
class NiCollisionObject;

// src: PDB 1.10.155
class NiObject : public NiRefObject {
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject {
public:
    virtual const void* GetRTTI() const;                 // 0x10
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;                          // 0x20

    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // 0x141b97a10
    bool InsertExtraData(NiExtraData* apExtraData);                 // 0x141b97d50

    BSFixedString m_kName;                               // 0x10
    NiPointer<NiObject> m_spControllers;                 // 0x18
    void* pExtra;                                        // 0x20
};

// src: PDB 1.10.155
class NiAVObject : public NiObjectNET {
public:
    virtual void IsSwitchNode();                         // 0x28
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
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
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();                            // 0x1c8

    NiNode* m_pkParent;                                  // 0x28
    NiTransform m_kLocal;                                // 0x30
    NiTransform m_kWorld;                                // 0x70
    NiBound m_kWorldBound;                               // 0xb0
    NiTransform m_kPreviousWorld;                        // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;    // 0x100
    uint64_t m_uFlags;                                   // 0x108
    uint64_t uiUserData;                                 // 0x110
    float fFadeAmount;                                   // 0x118
    uint8_t eMultType;                                   // 0x11c
    uint8_t cMeshLODFadingLevel;                         // 0x11d
    uint8_t ucCurrentMeshLODLevel;                       // 0x11e
    uint8_t ucPreviousMeshLODLevel;                      // 0x11f
};

// src: PDB 1.10.155
class NiTObjectArrayChildren {
public:
    unsigned int GetSize() const { return m_usSize; }

    const NiPointer<NiAVObject>& GetChildAtOffset(ptrdiff_t childOffset) const
    {
        const auto* children = reinterpret_cast<const char*>(m_pBase);
        return *reinterpret_cast<const NiPointer<NiAVObject>*>(children + childOffset);
    }

    virtual ~NiTObjectArrayChildren();                               // 0x00
    NiPointer<NiAVObject>* m_pBase;                      // 0x08
    uint16_t m_usMaxSize;                                // 0x10
    uint16_t m_usSize;                                   // 0x12
    uint16_t m_usESize;                                  // 0x14
    uint16_t m_usGrowBy;                                 // 0x16
};

// src: PDB 1.10.155
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstInsert);   // 0x1d0

    NiTObjectArrayChildren m_kChildren;                  // 0x120
    uint32_t DirtyState;                                 // 0x138
    float fMeshLODFadeAmount;                            // 0x13c
};

namespace BSConnectPoint
{
    // src: PC_PDB_2019
    class Parent {
    public:
        // src: reasoned from intrusive ownership of the connect point.
        void Release()
        {
            if (_InterlockedDecrement(&uiRefCount) == 0)
            {
                BSFixedString_dtor(&Name);
                BSFixedString_dtor(&ParentName);
                MemoryManager::Instance().Deallocate(this, false);
            }
        }

        long uiRefCount;
        BSFixedString ParentName;
        BSFixedString Name;
        float Rot[4];
        NiPoint3 Pos;
        float fScale;
    };

    // src: PC_PDB_2019
    class Parents : public NiExtraData {};

    // src: PC_PDB_2019
    class ChildOrigin : public NiExtraData {
    public:
        void SetOrigin(NiNode* apOrigin, bool abKeptBones);

        bool WeakOrigin;
        NiNode* pOrigin;
        uint32_t uiID;
        uint8_t cIndex;
        bool bKeptBones;
    };
}

BSConnectPoint::ChildOrigin* BSConnectPoint_ChildOrigin_ctor(void* memory);
void BSConnectPoint_Parents_FindMatch(const BSConnectPoint::Parents* parents, BSConnectPoint::Parent** match,
                   const BSFixedString& name, const char* source);

NiNode* BSConnectPoint_Parent_FindParent(const BSConnectPoint::Parent* parent, NiNode* root, const char* name, const char* parentName);

extern BSFixedString sDefaultRemapTarget_f; // src: PC_PDB_2019 sDefaultRemapTarget
extern BSFixedString BSConnectPoint_Parents_TagS; // src: PDB 1.10.155 BSConnectPoint::Parents::TagS
extern const char DAT_142c4bb83[];

// src: PDB 1.10.155
class BSScrapArrayString : public BSScrapArrayAllocator {
public:
    uint32_t iSize;                                      // 0x18
};

// src: PDB 1.10.155
class KeywordFunctionParameters {
public:
    BSScrapArrayString KeywordElementsA;                 // 0x00
    const BGSKeyword* rKeyword;                          // 0x20
    NiAVObject* p3D;                                     // 0x28
};

namespace BSVisit
{
    // src: PDB 1.10.155
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

// src: reasoned from the scenegraph remap
class RemapNodeVisitor {
public:
    const KeywordFunctionParameters& arParameters;
    NiAVObject*& psourceNode;
};

namespace BSVisit
{
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* apAVObject, Visitor& visitor);

    // src: PC_PDB_2019 0x1401b1c00
    template <>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder<RemapNodeVisitor>(NiAVObject* apAVObject,
                                                                         RemapNodeVisitor& visitor)
    {
        BSVisitControl control = kContinue;
        // Q14: The two phases share storage for the child count and the parent match.
        union {
            unsigned int childCount;
            BSConnectPoint::Parent* parentMatch;
        } phase;

        if (apAVObject)
        {
            if (NiNode* node = apAVObject->IsNode())
            {
                unsigned int child = 0;
                const unsigned int count = node->m_kChildren.GetSize();
                phase.childCount = count;
                if (count)
                {
                    // Q14: Track the array displacement alongside the child index.
                    ptrdiff_t childOffset = 0;
                    for (; child < phase.childCount && control != kStop;
                         ++child, childOffset += sizeof(NiPointer<NiAVObject>))
                    {
                        control = TraverseScenegraphAVObjectsPostOrder(
                            node->m_kChildren.GetChildAtOffset(childOffset), visitor);
                    }
                    if (control == kStop)
                        goto traversalDone;
                }
            }

            auto* parents = static_cast<BSConnectPoint::Parents*>(apAVObject->GetExtraData(BSConnectPoint_Parents_TagS));
            if (!parents)
                goto noMatch;

            const BSFixedString& remapTarget =
                visitor.arParameters.KeywordElementsA.iSize > 2
                    ? static_cast<const BSFixedString*>(visitor.arParameters.KeywordElementsA.data)[2]
                    : sDefaultRemapTarget_f;
            typedef BSConnectPoint::Parent* ParentMatch;
            ParentMatch* match = new (&phase.parentMatch) ParentMatch;
            BSConnectPoint_Parents_FindMatch(parents, match, remapTarget, DAT_142c4bb83);
            if (!*match)
                goto noMatch;

            const NiPoint3 position = { (*match)->Pos.x, (*match)->Pos.y, (*match)->Pos.z };
            NiPoint3& translation = visitor.psourceNode->m_kLocal.m_Translate;
            translation.x = position.x;
            translation.y = position.y;
            translation.z = position.z;

            const BSConnectPoint::Parent* parent = *match;
            NiNode* originNode = BSConnectPoint_Parent_FindParent(parent, apAVObject->IsNode(), nullptr, nullptr);
            if (originNode)
            {
                bool attachedToSource = false;
                NiNode* sourceParent = visitor.psourceNode->m_pkParent;
                for (NiNode* ancestor = originNode; ancestor; ancestor = ancestor->m_pkParent)
                {
                    if (ancestor == sourceParent)
                    {
                        attachedToSource = true;
                        break;
                    }
                }
                BSConnectPoint::ChildOrigin* childOrigin = nullptr;
                void* memory = MemoryManager::Instance().Allocate(sizeof(BSConnectPoint::ChildOrigin), 0, false);
                if (memory)
                {
                    childOrigin = BSConnectPoint_ChildOrigin_ctor(memory);
                    if (childOrigin)
                        childOrigin->IncRefCount();
                }
                childOrigin->SetOrigin(sourceParent, attachedToSource);
                visitor.psourceNode->InsertExtraData(childOrigin);
                originNode->AttachChild(visitor.psourceNode, true);
                if (childOrigin)
                    childOrigin->DecRefCount();
            }
            if (BSConnectPoint::Parent* matchedParent = *match)
                matchedParent->Release();
            control = kStop;
            goto traversalDone;
        }
        goto traversalDone;

    noMatch:
        control = kContinue;
    traversalDone:
        return control;
    }
}
}   // namespace f4m_1401b1c00

// @f4 0x1401b2020
// BSConnectPoint::ChildOrigin::ChildOrigin   bsconnectpoint.h:299
namespace f4m_1401b2030 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
	char pad19[0x7];
	unsigned __int64 u20;
	unsigned int u28;
	unsigned short u2c;
};

extern char BSConnectPoint_ChildOrigin_TagS[];
extern void* DAT_142c5cd88[];
void NiExtraData_ctor(Object*, void*);

Object* BSConnectPoint_ChildOrigin_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis, BSConnectPoint_ChildOrigin_TagS);
	apThis->u18 = 1;
	apThis->pVtable = DAT_142c5cd88;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0;
	return apThis;
}
}   // namespace f4m_1401b2030

// @f4 0x1401b2060
// BGSKeywordFunc::KeywordFunctionParameters::KeywordFunctionParameters   bgskeywordfunc.cpp:34
namespace f4m_1401b2070 {
void BSTArrayBase_ctor(BSTArrayBase* base); // constructor

class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : allocator(NULL), data(NULL), capacity(0) {}

    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

struct Object_1401b2070
{
    Object_1401b2070* BGSKeywordFunc_KeywordFunctionParameters_ctor(void* second, void* first);

    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x18
    void*                 first;     // 0x20
    void*                 second;    // 0x28
};

// Constructor: an empty scrap array and the two values.
Object_1401b2070* Object_1401b2070::BGSKeywordFunc_KeywordFunctionParameters_ctor(void* second, void* first)
{
    allocator.BSScrapArrayAllocator::BSScrapArrayAllocator();
    BSTArrayBase_ctor(&base);
    this->first = first;
    this->second = second;
    return this;
}
}   // namespace f4m_1401b2070

// @f4 0x1401b2280
// BSConnectPoint::ChildOrigin::~ChildOrigin   bsconnectpoint.h:303
namespace f4m_1401b2290 {
uint64_t NiExtraData_dtor(uint64_t);
class DispatchInterface1401b2290_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142c5cd88[];

uint64_t BSConnectPoint_ChildOrigin_dtor(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5cd88);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 != 0) {
        return NiExtraData_dtor(arg1);
    }
    if (value3 == 0) {
        return NiExtraData_dtor(arg1);
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return NiExtraData_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface1401b2290_2b*>(value3)->Invoke();
    return NiExtraData_dtor(arg1);
}
}   // namespace f4m_1401b2290

// @f4 0x1401b22c0
// BGSKeywordFunc::KeywordFunctionParameters::~KeywordFunctionParameters
namespace f4m_1401b22d0 {
extern void BSFixedString_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BGSKeywordFunc_KeywordFunctionParameters_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_1401b22d0

// @f4 0x1401b2820
// BSConnectPoint::ChildOrigin::IncOrigin   bsconnectpoint.h:345
namespace f4m_1401b2830 {
struct FUN_1401b2830_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: adds a reference unless told the caller already holds one (the owner is not used).
struct FUN_1401b2830_Owner
{
    void BSConnectPoint_ChildOrigin_IncOrigin(FUN_1401b2830_Object* object, bool alreadyHeld);
};

void FUN_1401b2830_Owner::BSConnectPoint_ChildOrigin_IncOrigin(FUN_1401b2830_Object* object, bool alreadyHeld)
{
    if (!alreadyHeld && object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_1401b2830

// @f4 0x1401b2c40
// BSConnectPoint::ChildOrigin::SetOrigin   bsconnectpoint.h:316
namespace f4m_1401b2c50 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1401b2c50_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSConnectPoint_ChildOrigin_SetOrigin(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    if (!(arg3 != 0)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
    }
    const uint8_t value391 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value391 != 0)) {
        if (!(value431 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value431);
                reinterpret_cast<DispatchInterface1401b2c50_3f*>(value431)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg3));
}
}   // namespace f4m_1401b2c50

// @f4 0x1429af280
// BGSKeywordFunc::`dynamic initializer for 'Process3DFunctionsM''   bgskeywordfunc.cpp:130
namespace f4m_1429af290 {
extern uint8_t BGSKeywordFunc_destroy_Process3DFunctionsM;
void* atexit_f(void*);

void* BGSKeywordFunc_init_Process3DFunctionsM(void) {
    return atexit_f(&BGSKeywordFunc_destroy_Process3DFunctionsM);
}
}   // namespace f4m_1429af290

// @f4 0x142b597f0
// BGSKeywordFunc::`dynamic atexit destructor for 'Process3DFunctionsM''
namespace f4m_142b59800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d94a0;
void BSTScatterTableBase_dtor(void *object);

void BGSKeywordFunc_destroy_Process3DFunctionsM_2() { BSTScatterTableBase_dtor(&DAT_1436d94a0); }
}   // namespace f4m_142b59800

// @f4 0x142b59800
// `BGSKeywordFunc::RemapNode'::`2'::`dynamic atexit destructor for 'sDefaultRemapSource''
namespace f4m_142b59810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sDefaultRemapSource_f;
void BSFixedString_dtor(void *object);

void RemapNode_2_destroy_sDefaultRemapSource() { BSFixedString_dtor(&sDefaultRemapSource_f); }
}   // namespace f4m_142b59810

// @f4 0x142b59810
// `BGSKeywordFunc::RemapNode'::`2'::`dynamic atexit destructor for 'sDefaultRemapTarget''
namespace f4m_142b59820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sDefaultRemapTarget_f;
void BSFixedString_dtor(void *object);

void RemapNode_2_destroy_sDefaultRemapTarget() { BSFixedString_dtor(&sDefaultRemapTarget_f); }
}   // namespace f4m_142b59820
