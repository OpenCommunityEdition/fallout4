#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"


// 1.10.163: 0x1403cf060
namespace f4m_1403cf060 {
// src: PDB 1.10.155 (function name and parameter name, written under FUN_1403cf060)
// src: PDB 1.10.155 (class, member, method, enumerator and template argument names, bases, virtual slots and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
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
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class TESObjectCELL;
class TESWorldSpace;
struct LOADED_CELL_DATA;
struct LOADED_REF_DATA;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members, the destructor, GetSize, GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 with their parameters; the IsNode
// overload pair in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

// src: PDB 1.10.155 (base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

private:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

class BSFixedString;

// src: PDB 1.10.155 (base, virtual slots 40 to 57 with their parameters, members m_pkParent, m_uFlags and
// fFadeAmount; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x8];
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char unknown11d[0x3];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();

private:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the nested CELL_CULL_NODE enumeration with its enumerators, members sCellFlags,
// pWorldSpace and pLoadedData; the size, 0xf0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    enum CELL_CULL_NODE
    {
        CCN_ACTOR = 0,
        CCN_MARKER = 1,
        CCN_LAND = 2,
        CCN_STATIC = 3,
        CCN_DYNAMIC = 4,
        CCN_OCCLUSION_PLANE = 5,
        CCN_PORTAL = 6,
        CCN_MULTIBOUND = 7,
        CCN_COLLISION = 8,
        CCN_LIGHT_MARKER = 9,
        CCN_SOUND_MARKER = 10,
        CCN_WATER = 11,
        NUM_CCN = 12
    };

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];
};

// src: PDB 1.10.155 (bases, members pParentCell and pLoadedData, FindReferenceFor3D and its parameter; the size,
// 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

private:
    unsigned char unknown030[0x88];

public:
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x30];
    LOADED_REF_DATA* pLoadedData;
    unsigned char unknown0f8[0x18];
};

// src: PDB 1.10.155 (class lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff: captures; its call operator and its parameter)
// The inner lambda of CullChildrenOfMultibounds, written as the closure the compiler generates (its captures);
// its call operator runs at its own address, reached here through its map name ProcessReference (the parameter
// names are ours). The closure type below is the PDB's lambda type for that instance with its function scope
// dropped, as the map spells it.
class lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff
{
public:
    void operator()(TESObjectREFR* apRef) const;

    TESObjectCELL::CELL_CULL_NODE& aeAsProxyForNode;
    bool& abCull;
};

void ProcessReference(void* apFunctor, void* apRef);

// src: PDB 1.10.155 (class lambda_2d4453cd76f123c175bf7590ea924d6b: capture, constructor and call operator with its parameter)
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda nested in the outer lambda of CullChildrenOfMultibounds, written as the closure the compiler
// generates (its capture, its constructor and its call operator); the closure's name is the PDB's lambda name
// with its function scope dropped, and its call operator's parameter name is the PDB's.
class lambda_2d4453cd76f123c175bf7590ea924d6b
{
public:
    lambda_2d4453cd76f123c175bf7590ea924d6b(lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& _FnShowHideRef)
        : fnShowHideRef(_FnShowHideRef)
    {
    }

    BSContainer::ForEachResult operator()(NiAVObject* apObjRoot) const
    {
        if (TESObjectREFR* apRef = TESObjectREFR::FindReferenceFor3D(apObjRoot))
        {
            NiPointer<TESObjectREFR> spRef(apRef);
            ProcessReference(&fnShowHideRef, apRef);
        }
        return BSContainer::Continue;
    }

    lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& fnShowHideRef;
};

// src: PDB 1.10.155 (class lambda_838016aff36c66bc8d94084289796761: capture, constructor and call operator with its parameter)
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The outer lambda of CullChildrenOfMultibounds, written as the closure the compiler generates (its capture, its
// constructor and its call operator); the closure's name is the PDB's lambda name with its function scope
// dropped, and its call operator's parameter name is the PDB's.
class lambda_838016aff36c66bc8d94084289796761
{
public:
    lambda_838016aff36c66bc8d94084289796761(lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& _FnShowHideRef)
        : fnShowHideRef(_FnShowHideRef)
    {
    }

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const;

    lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& fnShowHideRef;
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters (overload pairs in descending slot
// order); the size, 0x140). The instance over the lambda type that the shared map does not name is declared as
// the FUN_ overload below.
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    BSContainer::ForEachResult FUN_1403cf060(const lambda_838016aff36c66bc8d94084289796761& aFunctor) const;
    BSContainer::ForEachResult FUN_1403cef30(const lambda_2d4453cd76f123c175bf7590ea924d6b& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

BSContainer::ForEachResult lambda_838016aff36c66bc8d94084289796761::operator()(NiAVObject* apChild) const
{
    if (apChild && apChild->IsNode())
        apChild->IsNode()->FUN_1403cef30(lambda_2d4453cd76f123c175bf7590ea924d6b(fnShowHideRef));
    return BSContainer::Continue;
}

// NiNode::ForEachChild<lambda_2d4453cd76f123c175bf7590ea924d6b> (src: PDB 1.10.155, with its parameter aFunctor)
// The nested instance over the nested lambda type that the shared map does not name, written as its FUN_
// overload; the body is the template's: each child of the node is passed to the functor while it answers
// Continue, and its last answer is returned.
BSContainer::ForEachResult NiNode::FUN_1403cef30(const lambda_2d4453cd76f123c175bf7590ea924d6b& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int uiIndex = 0; result == BSContainer::Continue && uiIndex < m_kChildren.GetSize(); ++uiIndex)
    {
        NiAVObject* apChild = m_kChildren.GetAt(uiIndex);
        if (apChild)
            result = aFunctor(apChild);
    }
    return result;
}

// NiNode::ForEachChild<lambda_838016aff36c66bc8d94084289796761> (src: PDB 1.10.155, with its parameter aFunctor)
// The instance is written as its FUN_ overload; the body is the template's: each child of the node is passed to
// the functor while it answers Continue, and its last answer is returned.
BSContainer::ForEachResult NiNode::FUN_1403cf060(const lambda_838016aff36c66bc8d94084289796761& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int uiIndex = 0; result == BSContainer::Continue && uiIndex < m_kChildren.GetSize(); ++uiIndex)
    {
        NiAVObject* apChild = m_kChildren.GetAt(uiIndex);
        if (apChild)
            result = aFunctor(apChild);
    }
    return result;
}
}   // namespace f4m_1403cf060
