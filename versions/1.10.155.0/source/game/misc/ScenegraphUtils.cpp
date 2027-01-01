#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140d56240
// ScenegraphUtils::IsRigidBodyActive   scenegraphutils.cpp:109
namespace f4m_140d56250 {
class NiAVObject;
class NiObjectNET;
class hknpBody { public: char unk00[0x40]; unsigned int uiFlags; };
struct hknpBodyId { unsigned int value; };
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
};
class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    char unk00[0x18];
    unsigned int uiFlags;
};
class NiNode
{
public:
    char unk00[0x128];
    NiAVObject** ppChildren;
    unsigned short usCapacity;
    unsigned short usChildCount;
};
class BSFadeNode : public NiNode
{
public:
    enum AppFrustrumResult { kNotActive = 0, kActive = 1 };
};
bhkNPCollisionObject* FindbhkNiCollisionObject_f(NiAVObject* apObject);
namespace ScenegraphUtils {
// src: PC_PDB_2019 0x140d56250
BSFadeNode::AppFrustrumResult IsRigidBodyActive(BSFadeNode* apScene)
{
    BSFadeNode::AppFrustrumResult eResult = BSFadeNode::kNotActive;
    bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject((NiAVObject*)apScene);
    if (!pCollision)
    {
        BSXFlags* pFlags = BSXFlags::Find((NiObjectNET*)apScene);
        if (pFlags && (pFlags->uiFlags & 2))
        {
            NiAVObject* pChild;
            if (apScene->usChildCount <= 0)
                pChild = 0;
            else
                pChild = apScene->ppChildren[0];
            pCollision = FindbhkNiCollisionObject_f(pChild);
        }
    }
    if (pCollision && pCollision->GetBodyId().value != 0x7fffffff)
    {
        const hknpBody* pBody = pCollision->GetBody();
        if (pBody && (pBody->uiFlags & 8))
            eResult = BSFadeNode::kActive;
    }
    return eResult;
}
}
}   // namespace f4m_140d56250

// @f4 0x140d562e0
// ScenegraphUtils::ReparentChildrenByName   scenegraphutils.cpp:146
namespace f4m_140d562f0 {
class BSFixedString;
class NiNode;

// src: reasoned
class NiAVObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* AsNode();
};

// src: reasoned
class NiNode : public NiAVObject {
public:
    virtual void x5();
    virtual void x6();
    virtual void x7();
    virtual void x8();
    virtual void x9();
    virtual void x10();
    virtual void x11();
    virtual void x12();
    virtual void x13();
    virtual void x14();
    virtual void x15();
    virtual void x16();
    virtual void x17();
    virtual void x18();
    virtual void x19();
    virtual void x20();
    virtual void x21();
    virtual void x22();
    virtual void x23();
    virtual void x24();
    virtual void x25();
    virtual void x26();
    virtual void x27();
    virtual void x28();
    virtual void x29();
    virtual void x30();
    virtual void x31();
    virtual void x32();
    virtual void x33();
    virtual void x34();
    virtual void x35();
    virtual void x36();
    virtual void x37();
    virtual void x38();
    virtual void x39();
    virtual void x40();
    virtual void x41();
    virtual void x42();
    virtual void x43();
    virtual void x44();
    virtual void x45();
    virtual void x46();
    virtual void x47();
    virtual void x48();
    virtual void x49();
    virtual void x50();
    virtual void x51();
    virtual void x52();
    virtual void x53();
    virtual void x54();
    virtual void x55();
    virtual void x56();
    virtual void x57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    unsigned char pad[0x128 - 8];
    NiAVObject** m_data;
    unsigned short m_usMax;
    unsigned short m_usSize;
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abStoreInCache, bool abCheckExact);
};

namespace ScenegraphUtils {
// src: PC_PDB_2019 0x140d562f0
bool ReparentChildrenByName(NiAVObject* apSceneRoot, const BSFixedString& arFrom, const BSFixedString& arTo, unsigned int auiChildIndex) {
    NiAVObject* pFromObj = BSUtilities::GetObjectByName(apSceneRoot, arFrom, true, true);
    NiAVObject* pToObj = BSUtilities::GetObjectByName(apSceneRoot, arTo, true, true);
    NiNode* pFrom = pFromObj ? pFromObj->AsNode() : 0;
    NiNode* pTo = pToObj ? pToObj->AsNode() : 0;
    bool bResult = false;
    if (pFrom && pTo) {
        if (auiChildIndex == (unsigned int)-1) {
            for (unsigned int i = 0; i < pFrom->m_usSize; ++i) {
                NiAVObject* pChild = pFrom->m_data[i];
                if (pChild) {
                    pTo->AttachChild(pChild, true);
                    bResult = true;
                }
            }
        } else if (auiChildIndex < pFrom->m_usSize) {
            NiAVObject* pChild = pFrom->m_data[auiChildIndex];
            if (pChild) {
                pTo->AttachChild(pChild, true);
                bResult = true;
            }
        }
    }
    return bResult;
}
}
}   // namespace f4m_140d562f0

// @f4 0x140d56400
// ScenegraphUtils::AccumulateTransformToChild   scenegraphutils.cpp:233
namespace f4m_140d56410 {
void NiTransform_MakeIdentity(char*);
void ScenegraphUtils_AccumulateTransformToChildRec(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScenegraphUtils_AccumulateTransformToChild(char* arg0, char* arg1, char* arg2)
{
    NiTransform_MakeIdentity(arg2);
    if (arg0 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x6C));
        *reinterpret_cast<uint32_t*>((arg2 + 0x3C)) = value2;
    }
    ScenegraphUtils_AccumulateTransformToChildRec(arg0, arg1, arg2);
}
}   // namespace f4m_140d56410

// @f4 0x140d56450
// `anonymous namespace'::FindbhkNiCollisionObject   scenegraphutils.cpp:44
namespace f4m_140d56460 {
// src: PC_PDB_2019 0x140d56460

class NiNode_140d56460;
class NiAVObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140d56460* IsNode();
};
class NiNode_140d56460 : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* obj);
};
extern "C" uint32_t __fastcall BSVisit_TraverseScenegraphAVObjects(NiAVObject* obj, bhkNPCollisionObject*& out);

bhkNPCollisionObject* FindbhkNiCollisionObject_f(NiAVObject* obj) {
    bhkNPCollisionObject* out = 0;
    if (obj) {
        bhkNPCollisionObject* col = bhkNPCollisionObject::GetbhkNPCollisionObject(obj);
        out = col;
        uint32_t res = (col != 0);
        if (res != 2) {
            NiNode_140d56460* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = BSVisit_TraverseScenegraphAVObjects(child, out);
                }
            }
        }
    }
    return out;
}
}   // namespace f4m_140d56460

// @f4 0x140d56520
// ScenegraphUtils::`anonymous namespace'::AccumulateTransformToChildRec   scenegraphutils.cpp:209
namespace f4m_140d56530 {
struct Row_140d56530 {
    float v[4];
    void Set(float x, float y, float z, float w) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }
    Row_140d56530& operator=(const Row_140d56530& o) {
        Set(o.v[0], o.v[1], o.v[2], o.v[3]);
        return *this;
    }
};

struct RowB_140d56530 {
    float v[4];
    RowB_140d56530& operator=(const RowB_140d56530& o) {
        float a = o.v[0];
        float b = o.v[1];
        float c = o.v[2];
        float d = o.v[3];
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
        return *this;
    }
};

struct RowC_140d56530 {
    float v[4];
    RowC_140d56530& operator=(const RowC_140d56530& o) {
        v[0] = o.v[0];
        v[1] = o.v[1];
        v[2] = o.v[2];
        v[3] = o.v[3];
        return *this;
    }
};

struct Matrix_140d56530 {
    Row_140d56530 row0;
    RowB_140d56530 row1;
    Row_140d56530 row2;
    RowC_140d56530 row3;
    Matrix_140d56530& operator=(const Matrix_140d56530& o) {
        row0 = o.row0;
        row1 = o.row1;
        row2 = o.row2;
        row3 = o.row3;
        return *this;
    }
};

struct Node_140d56530 {
    char pad[0x28];
    Node_140d56530* parent;   // 0x28
    Matrix_140d56530 local;   // 0x30
};

Matrix_140d56530* NiTransform_op_times(Matrix_140d56530* self, Matrix_140d56530* result, const Matrix_140d56530* other);

bool ScenegraphUtils_AccumulateTransformToChildRec(Node_140d56530* end, Node_140d56530* node, Matrix_140d56530* out)
{
    while (node != end) {
        if (!node)
            break;
        Matrix_140d56530 temp;
        *out = *NiTransform_op_times(out, &temp, &node->local);
        node = node->parent;
    }
    return node != 0;
}
}   // namespace f4m_140d56530

// @f4 0x140d56610
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::FindCollisionObjectFunctor>   bsnodevisitation.h:394
namespace f4m_140d56620 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual NiNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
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
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i].m_pObject; }
    unsigned int GetArrayCount() const { return m_kChildren.m_usSize; }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkipChildren = 2
    };
}

namespace
{
    struct FindCollisionObjectFunctor
    {
        bhkNPCollisionObject* pCollisionObject;

        BSVisit::BSVisitControl operator()(NiAVObject* apObject)
        {
            pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
            return pCollisionObject ? BSVisit::kStop : BSVisit::kContinue;
        }
    };
}

namespace BSVisit
{
    // src: PC_PDB_2019 0x140d56620
    template <class T>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, T& visitor)
    {
        BSVisitControl eControl = kContinue;
        if (apAVObject)
        {
            eControl = visitor(apAVObject);
            if (eControl == kSkipChildren)
                eControl = kContinue;
            else
            {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode)
                {
                    const unsigned int uiCount = pNode->GetArrayCount();
                    for (unsigned int i = 0; i < uiCount && eControl != kStop; ++i)
                        eControl = TraverseScenegraphAVObjects(pNode->GetAt(i), visitor);
                }
            }
        }
        return eControl;
    }

    template BSVisitControl TraverseScenegraphAVObjects<FindCollisionObjectFunctor>(NiAVObject* apAVObject, FindCollisionObjectFunctor& visitor);
}
}   // namespace f4m_140d56620

// @f4 0x140d566d0
// `anonymous namespace'::FindCollisionObjectFunctor::operator()   scenegraphutils.cpp:37
namespace f4m_140d566e0 {
char* bhkNPCollisionObject_GetbhkNPCollisionObject(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FindCollisionObjectFunctor_op_call(char* arg0, char* arg1)
{
    char* result1 = bhkNPCollisionObject_GetbhkNPCollisionObject(arg1);
    *reinterpret_cast<char**>(arg0) = result1;
    bool value2 = result1 != 0;
    return value2;
}
}   // namespace f4m_140d566e0
