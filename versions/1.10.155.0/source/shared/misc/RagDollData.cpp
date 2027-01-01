#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1401e3100
// RagDollData::RagDollData   ragdolldata.cpp:50
namespace f4m_1401e3110 {
struct Object;

struct Object
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
	float f10;
	float f14;
	float f18;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* RagDollData_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->f10 = NiPoint3_ZERO;
	apThis->f14 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->f18 = v0;
	return apThis;
}
}   // namespace f4m_1401e3110

// @f4 0x1401e3140
// RagDollData::~RagDollData   ragdolldata.cpp:58
namespace f4m_1401e3150 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeBuffer(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct ByteSizedBuffer
{
    uint8_t length;
    void* data;
};

void RagDollData_dtor(ByteSizedBuffer* buffer)
{
    FreeBuffer(buffer->data);
    buffer->length = 0;
    buffer->data = 0;
}
}   // namespace f4m_1401e3150

// @f4 0x1401e32c0
// RagDollData::Copy   ragdolldata.cpp:145
namespace f4m_1401e32d0 {
extern char DAT_1438cc980[];       // MemoryManager cbuffer
extern uint32_t DAT_1438cce00;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMemory, bool abAlignmentRequired);
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
};

inline void* operator new[](size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float x, y, z;
};

struct RagDollBone {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

class RagDollData {
public:
    void Copy(RagDollData* apCopy);

    uint8_t iBoneCount;         // 00
    RagDollBone* pBoneArray;    // 08
    NiPoint3 Bip01Rot;          // 10
};

// src: PC_PDB_2019 0x1401e32d0
void RagDollData::Copy(RagDollData* apCopy) {
    if (apCopy) {
        delete[] pBoneArray;
        iBoneCount = apCopy->iBoneCount;
        Bip01Rot = apCopy->Bip01Rot;
        pBoneArray = new RagDollBone[iBoneCount];
        memcpy(pBoneArray, apCopy->pBoneArray, iBoneCount * sizeof(RagDollBone));
    }
}
}   // namespace f4m_1401e32d0

// @f4 0x1401e3410
// RagDollData::UpdateDataFromReference   ragdolldata.cpp:190
namespace f4m_1401e3420 {
class NiNode;
class NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
};
class NiAVObject {
public:
    struct Methods {
        void *inherited[4];
        NiNode *(*AsNode)(NiAVObject *);
    } *methods;
    char objectState[0x28];
    NiMatrix3 m_kLocalRotate;
};
class NiNode : public NiAVObject {
public:
    char nodeState[0x128 - sizeof(NiAVObject)];
    NiAVObject **children;
    unsigned short capacity, size;
    NiAVObject *GetAt(unsigned index) const {
        return size > index ? children[index] : 0;
    }
};
class Actor;
class TESObjectREFR {
public:
    struct Methods {
        void *inherited[140];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    } *methods;
    char formState[0x12];
    unsigned char cFormType;
    NiAVObject *Get3D() { return methods->Get3D(this); }
    Actor *AsActor();
};
class Actor : public TESObjectREFR {};
inline Actor *TESObjectREFR::AsActor() {
    return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class RagDollBone;
class RagDollData {
    unsigned char iBoneCount;
    RagDollBone *pBoneArray;
    NiPoint3 Bip01Rot;
public:
    bool UpdateDataFromReference(TESObjectREFR *apRef);
};

extern bool NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3 *self, float &rfXAngle, float &rfYAngle, float &rfZAngle);
extern void RagDollData_CreateRagDollBoneArray(RagDollData *self, TESObjectREFR *apRef);
extern bool RagDollData_UpdateRagDollDataFromNode(RagDollData *self, NiNode *apNode, unsigned &aiBoneIndex, bool abInit);

// src: PC_PDB_2019 0x1401e3420
bool RagDollData::UpdateDataFromReference(TESObjectREFR *apRef) {
    unsigned ibone = 0;
    bool success = true;
    if (apRef && apRef->Get3D()) {
        NiAVObject *object = apRef->Get3D();
        NiNode *node = object ? object->methods->AsNode(object) : 0;
        if (apRef->AsActor()) {
            NiAVObject *root = apRef->Get3D();
            NiNode *actorNode = root ? root->methods->AsNode(root) : 0;
            NiAVObject *bone = actorNode ? actorNode->GetAt(0) : 0;
            if (bone) {
                NiMatrix3_ToEulerAnglesXYZ(&bone->m_kLocalRotate, Bip01Rot.x, Bip01Rot.y, Bip01Rot.z);
            }
        }
        if (!iBoneCount)
            RagDollData_CreateRagDollBoneArray(this, apRef);
        if (iBoneCount)
            success = RagDollData_UpdateRagDollDataFromNode(this, node, ibone, false);
        if (!success)
            RagDollData_CreateRagDollBoneArray(this, apRef);
    }
    return ibone == iBoneCount && success;
}
}   // namespace f4m_1401e3420

// @f4 0x1401e3960
// RagDollData::CountRagDollBones   ragdolldata.cpp:493
namespace f4m_1401e3970 {
struct Object_1401e3970;

struct Object2_1401e3970
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Object_1401e3970* unk20() = 0;
};

struct ObjectBase_1401e3970
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;
};

struct Object_1401e3970 : ObjectBase_1401e3970
{
    uint8_t unk08[0x100];
    int32_t flags;
    uint8_t unk10c[0x1c];
    Object2_1401e3970** entries;
    uint8_t unk130[2];
    uint16_t count;
};

void* bhkNPCollisionObject_GetbhkNPCollisionObject(Object_1401e3970* object);
uint8_t RagDollData_CountRagDollBones(Object_1401e3970* obj)
{
    uint8_t result = 0;
    if (obj == 0)
        goto done;

    if (bhkNPCollisionObject_GetbhkNPCollisionObject(obj) != 0)
    {
        uint64_t flags = obj->flags;
        if (((uint8_t)(flags >> 14) & 1) != 0)
        {
            if (obj->unk30() != 0)
                goto done;
        }
        result = 1;
    }

    uint32_t count = obj->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Object2_1401e3970* entry = obj->entries[i];
        if (entry != 0)
        {
            Object_1401e3970* sub = entry->unk20();
            if (sub != 0)
                result += RagDollData_CountRagDollBones(sub);
        }
    }

done:
    return result;
}
}   // namespace f4m_1401e3970

// @f4 0x1401e3a10
// RagDollData::CreateRagDollBoneArray   ragdolldata.cpp:465
namespace f4m_1401e3a20 {
struct NiNode;
struct NiAVObject;
struct TESObjectREFR;
class RagDollData;

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool bForce);
unsigned char RagDollData_CountRagDollBones(NiNode* node);
void RagDollData_UpdateRagDollDataFromNode(RagDollData* data, NiNode* node, unsigned int* boneIndex, bool bInitial);
void* op_new_array(size_t size);
}

inline void* operator new[](size_t size)
{
    return op_new_array(size);
}

struct RagDollBone
{
    float values[7];
};

struct NiNodeVTable
{
    void* reserved[4];
    NiNode* (*IsNode_2)(NiAVObject* object);
};

struct NiAVObject
{
    NiNodeVTable* vtable;
};

struct TESObjectREFRVTable
{
    void* reserved[0x460 / 8];
    NiAVObject* (*Get3D)(TESObjectREFR* ref);
};

struct TESObjectREFR
{
    TESObjectREFRVTable* vtable;
};

class __declspec(align(8)) RagDollData
{
public:
    unsigned char iBoneCount;
    unsigned char pad0[7];
    RagDollBone* pBoneArray;
    float pad1[4];

protected:
    void CreateRagDollBoneArray(TESObjectREFR* apRef);
};

void RagDollData::CreateRagDollBoneArray(TESObjectREFR* apRef) // src: PC_PDB_2019 0x1401e3a20
{
    RagDollBone* pBoneArray = this->pBoneArray;
    this->iBoneCount = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(DAT_1438cc980, pBoneArray, false);

    if (apRef == nullptr || apRef->vtable->Get3D(apRef) == nullptr)
        return;

    NiAVObject* model = apRef->vtable->Get3D(apRef);
    NiNode* node;
    if (model != nullptr)
        node = model->vtable->IsNode_2(model);
    else
        node = nullptr;

    unsigned char boneCount = RagDollData_CountRagDollBones(node);
    this->iBoneCount = boneCount;
    if (boneCount == 0)
        return;

    this->pBoneArray = new RagDollBone[boneCount];
    unsigned int ibone = 0;
    RagDollData_UpdateRagDollDataFromNode(this, node, &ibone, true);
}
}   // namespace f4m_1401e3a20

// @f4 0x1401e3b00
// RagDollData::UpdateRagDollDataFromNode   ragdolldata.cpp:320
namespace f4m_1401e3b10 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
  bool ToEulerAnglesXYZ(float &rfXAngle, float &rfYAngle,
                        float &rfZAngle) const;
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

class NiNode;
class BSFadeNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void vf01();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char pad8[0x28];
  NiTransform local;
  char pad70[0x108 - 0x70];
  unsigned long long flags;
  char pad110[0x10];
  bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
template <class T> class NiTObjectArray {
public:
  void *vtable;
  T *data;
  unsigned short capacity;
  unsigned short size;
  unsigned short esize;
  unsigned short growBy;
  unsigned short GetSize() const { return size; }
  T &GetAt(unsigned i) const { return data[i]; }
};
class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiAVObject *> children;
};

class CFilter {
  unsigned int iFilter;

public:
  unsigned int GetLayer() const { return (iFilter >> 8) & 0x1f; }
};
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *GetbhkNPCollisionObject(NiAVObject *apObj);
  CFilter GetCollisionFilterInfo() const;
};

struct RagDollBone {
  unsigned char cLayer;
  NiPoint3 Position;
  NiPoint3 Rotation;
};

class RagDollData {
public:
  unsigned char iBoneCount;
  RagDollBone *pBoneArray;
  NiPoint3 Bip01Rot;

protected:
  bool UpdateRagDollDataFromNode(NiNode *apNode, unsigned int &aiBoneIndex,
                                 bool abInit);
};

// src: PC_PDB_2019 0x1401e3b10
bool RagDollData::UpdateRagDollDataFromNode(NiNode *apNode,
                                            unsigned int &aiBoneIndex,
                                            bool abInit) {
  bool bResult = true;
  if (apNode && aiBoneIndex < iBoneCount) {
    bhkNPCollisionObject *pCollision =
        bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (!pCollision || !apNode->GetFlag(14) || !apNode->IsFadeNode()) {
      if (pCollision) {
        if (abInit)
          pBoneArray[aiBoneIndex].cLayer =
              pCollision->GetCollisionFilterInfo().GetLayer();
        else if (pBoneArray[aiBoneIndex].cLayer !=
                 pCollision->GetCollisionFilterInfo().GetLayer())
          return false;
        pBoneArray[aiBoneIndex].Position = apNode->local.translate;
        apNode->local.rotate.ToEulerAnglesXYZ(
            pBoneArray[aiBoneIndex].Rotation.x,
            pBoneArray[aiBoneIndex].Rotation.y,
            pBoneArray[aiBoneIndex].Rotation.z);
        ++aiBoneIndex;
      }
      unsigned int count = apNode->children.GetSize();
      for (unsigned int i = 0; i < count; ++i) {
        NiAVObject *pChild = apNode->children.GetAt(i);
        if (pChild) {
          NiNode *pNode = pChild->IsNode();
          if (pNode) {
            if (!UpdateRagDollDataFromNode(pNode, aiBoneIndex, abInit))
              bResult = false;
          }
        }
        if (aiBoneIndex >= iBoneCount)
          break;
      }
    }
  }
  return bResult;
}
}   // namespace f4m_1401e3b10

// @f4 0x1401e3cc0
// RagDollData::UpdateNodeFromRagDollData   ragdolldata.cpp:387
namespace f4m_1401e3cd0 {
class NiNode;
class NiCamera;
class NiSwitchNode;
class BSFadeNode;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // src: reasoned (slot 0x30, overridden only by BSFadeNode)
};

class NiAVObject : public NiObject
{
public:
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UpdateWorldData(NiUpdateData* apData);   // src: PC_PDB_2019 0x141ba40f0

    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;               // 0x28
    NiMatrix3 m_kLocalRotate;         // 0x30  src: reasoned
    NiPoint3 m_kLocalTranslate;       // 0x60  src: reasoned
    unsigned char pad_006c[0x9c];
    unsigned long long m_uFlags;     // 0x108  src: reasoned
    unsigned char pad_0110[0x10];
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class CFilter
{
public:
    unsigned int uiFilter;
};

namespace hknpMotionPropertiesId {
    enum Preset {
        STATIC = 0,
        DYNAMIC = 1,   // src: reasoned
        KEYFRAMED = 2
    };
}

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    CFilter GetCollisionFilterInfo() const;
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;

    unsigned char pad_0000[0x18];
    unsigned short usFlags;   // 0x18  src: reasoned
};

struct RagDollBone
{
    unsigned char ucLayer;   // 0x0   src: reasoned
    NiPoint3 kPosition;      // 0x4   src: reasoned
    NiPoint3 kRotation;      // 0x10  src: reasoned
};

class RagDollData
{
public:
    unsigned char iBoneCount;
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;

protected:
    bool UpdateNodeFromRagDollData(NiNode* apNode, unsigned int& aiBoneIndex);
};

// src: PC_PDB_2019 0x1401e3cd0
bool RagDollData::UpdateNodeFromRagDollData(NiNode* apNode, unsigned int& aiBoneIndex)
{
    bool bResult = true;
    if (apNode && aiBoneIndex < iBoneCount)
    {
        bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
        bool bWasFlagged = pCollision ? (pCollision->usFlags & 0x80) != 0 : true;
        bool bSelectiveUpdate = (apNode->m_uFlags >> 14) & 1;
        if (!pCollision || !bSelectiveUpdate || !apNode->IsFadeNode())
        {
            if (pCollision)
            {
                if (pBoneArray[aiBoneIndex].ucLayer != ((pCollision->GetCollisionFilterInfo().uiFilter >> 8) & 0x1F))
                    return false;
                apNode->m_kLocalTranslate = pBoneArray[aiBoneIndex].kPosition;
                NiMatrix3 rot;
                rot.FromEulerAnglesXYZ(pBoneArray[aiBoneIndex].kRotation.x, pBoneArray[aiBoneIndex].kRotation.y, pBoneArray[aiBoneIndex].kRotation.z);
                apNode->m_kLocalRotate = rot;
                pCollision->usFlags |= 0x40;
                pCollision->SetMotionType(hknpMotionPropertiesId::DYNAMIC);
                pCollision->usFlags |= 0x80;
                ++aiBoneIndex;
            }
            {
                NiUpdateData UpdateData;
                apNode->UpdateWorldData(&UpdateData);
            }
            if (pCollision)
            {
                if (bWasFlagged)
                    pCollision->usFlags |= 0x80;
                else
                    pCollision->usFlags &= ~0x80;
            }
            unsigned int uiCount = apNode->m_kChildren.GetSize();
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
                if (pChild)
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && !UpdateNodeFromRagDollData(pChildNode, aiBoneIndex))
                        bResult = false;
                }
                if (aiBoneIndex >= iBoneCount)
                    break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1401e3cd0

// @f4 0x1401e3fe0
// RagDollData::UpdateRagDollDataFromBip01Node   ragdolldata.cpp:545
namespace f4m_1401e3ff0 {
struct NiMatrix3 {
    float entry[3][4];
};

extern "C" bool NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3* matrix, float* outX, float* outY, float* outZ);

struct NiNode;

struct NiAVObject {
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual NiNode* IsNode();

    uint8_t unk08[0x28];
    NiMatrix3 localRotate;
};

struct NiNode : NiAVObject {
    uint8_t unk60[0xC8];
    NiAVObject** childrenData;
    uint16_t childrenSize;
    uint16_t childrenFirstFree;
};

struct TESForm;

struct TESFormVTable {
    void* slots[0x460 / sizeof(void*)];
    NiAVObject* (*Get3D)(TESForm* self);
};

struct TESForm {
    const TESFormVTable* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct Actor : TESForm {};

struct ActorRootChildEulerAngles {
    uint64_t unk00;
    uint64_t unk08;
    float x;
    float y;
    float z;
};

// src: reasoned
void ReadActorRootChildEulerAngles(ActorRootChildEulerAngles* outAngles, TESForm* form) {
    if (!form) {
        return;
    }

    Actor* actor = (form->formType == 0x41) ? static_cast<Actor*>(form) : nullptr;
    if (!actor) {
        return;
    }

    NiAVObject* rootObj = form->vtable->Get3D(form);
    if (!rootObj) {
        return;
    }

    NiNode* rootNode = rootObj->IsNode();
    if (!rootNode) {
        return;
    }

    if (rootNode->childrenFirstFree > 0) {
        NiAVObject* firstChild = rootNode->childrenData[0];
        if (firstChild) {
            NiMatrix3_ToEulerAnglesXYZ(&firstChild->localRotate, &outAngles->x, &outAngles->y, &outAngles->z);
        }
    }
}
}   // namespace f4m_1401e3ff0

// @f4 0x1401e4060
// `anonymous namespace'::ApplyRotationToFirstChild   ragdolldata.cpp:223
namespace f4m_1401e4070 {
class NiNode;
class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiCullingProcess;

// src: PC_PDB_2019 0x1401e4070 for the matrix layout.
class NiPoint4
{
public:
    float x, y, z, w;

    void Set(float xValue, float yValue, float zValue, float wValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
        w = wValue;
    }

    NiPoint4& operator=(const NiPoint4& point)
    {
        Set(point.x, point.y, point.z, point.w);
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row) {
            m_pEntry[row] = matrix.m_pEntry[row];
        }
        return *this;
    }
};

// src: modding community for the scene graph transform and bound layouts.
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: reasoned names for the update time and optional update context.
struct NiUpdateData
{
    float fTime;
    void* controllerContext;
    void* sceneContext;
    uint32_t updateFlags;

    NiUpdateData() : fTime(0.0f), controllerContext(nullptr), sceneContext(nullptr), updateFlags(0)
    {}
};

// src: modding community and PC_PDB_2019 symbols for the scene graph hierarchy.
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual NiNode* IsNiNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsParticleSystem();
    virtual void* IsLines();
    virtual void* IsLight();
    virtual void* IsCamera();
    virtual void* IsCollisionObject();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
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
    virtual void* GetGroup() const;
    virtual void SetGroup(void*);
    virtual void* IsObjectNET();
    virtual void* IsAVObject();
    virtual void* IsTexture();
    virtual void* IsProperty();
    virtual void* IsController();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

// src: PC_PDB_2019 0x1401e4070 for the member layout.
class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(void (*)(NiAVObject*, void*), void*);
    virtual void AttachProperty(void*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: modding community for the sparse child array layout.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T GetAt(unsigned int index) const
    {
        return m_usSize > index ? m_pBase[index] : nullptr;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTArray<NiAVObject*> m_kChildren;
};

namespace
{
// src: PC_PDB_2019 0x1401e4070
void ApplyRotationToFirstChild(NiAVObject& arObject, const NiMatrix3& arRot)
{
    NiNode* node = arObject.IsNiNode();
    if (node) {
        NiAVObject* child = node->GetAt(0);
        if (child) {
            child->m_kLocal.m_Rotate = arRot;
            NiUpdateData UpdateData;
            child->UpdateTransformAndBounds(UpdateData);
        }
    }
}
}
}   // namespace f4m_1401e4070

// @f4 0x1401e4140
// <lambda_10e7051753dd422ef460698c15e9bac6>::operator()   ragdolldata.cpp:298
namespace f4m_1401e4150 {
void bhkNPCollisionObject_ForceNoSync(void*, void*);

int lambda_10e70517_op_call(void* apArg1, void* apArg2)
{
    bhkNPCollisionObject_ForceNoSync(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1401e4150

// @f4 0x1401e4160
// <lambda_10e7051753dd422ef460698c15e9bac6>::<helper_func_cdecl>   ragdolldata.cpp:301
namespace f4m_1401e4170 {
void bhkNPCollisionObject_ForceNoSync();

int lambda_10e70517()
{
    bhkNPCollisionObject_ForceNoSync();
    return 0;
}
}   // namespace f4m_1401e4170

// @f4 0x1401e41a0
// <lambda_b724e61f80e60542127eb3d77372008a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e41b0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b724e61f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e41b0

// @f4 0x1401e4220
// <lambda_494d5d2835c01d516f9d0105f47137f6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e4230 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_494d5d28_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e4230

// @f4 0x1401e42f0
// <lambda_5ecd2605cfbf80b26c0ca4a07ab9dc6b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e4300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ecd2605_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e4300

// @f4 0x1401e4340
// <lambda_5ecd2605cfbf80b26c0ca4a07ab9dc6b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e4350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ecd2605(ManagedObject* const& object)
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
}   // namespace f4m_1401e4350

// @f4 0x1401e43c0
// <lambda_f74a081b5062a5ff32c0cd643aaaf95a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e43d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f74a081b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e43d0

// @f4 0x1401e43e0
// <lambda_f74a081b5062a5ff32c0cd643aaaf95a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e43f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f74a081b(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e43f0

// @f4 0x1401e44f0
// IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor>   ianimationgraphmanagerholder.h:98
namespace f4m_1401e4500 {
struct RefCountedObject {
    virtual void Destroy(uint32_t mode);
    int32_t refCount;
};

struct ObjectSource {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual bool TakeObject(RefCountedObject** object);
};

void BSAnimationGraphManager_ForEachAnimationGraph(RefCountedObject* object, void* context);

// Takes a reference to an object from the source, passes it on with the context, and releases the reference.
void IAnimationGraphManagerHolder_ForEachAnimationGraph(ObjectSource* source, void* context)
{
    RefCountedObject* object = nullptr;
    if (source->TakeObject(&object)) {
        BSAnimationGraphManager_ForEachAnimationGraph(object, context);
    }
    if (object != nullptr) {
        RefCountedObject* held = object;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->Destroy(1);
        }
    }
}
}   // namespace f4m_1401e4500

// @f4 0x1401e4620
// IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::InitRagdollFunctor>   ianimationgraphmanagerholder.h:98
namespace f4m_1401e4630 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_2: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_2, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1401e4630 {
public:
    virtual ~Result_1401e4630();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_2(Result_1401e4630* a_result, void* a_arg);

class Object_1401e4630 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1401e4630** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_2(void* a_arg);
};

void Object_1401e4630::IAnimationGraphManagerHolder_ForEachAnimationGraph_2(void* a_arg)
{
    Result_1401e4630* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_2(result, a_arg);
    }
    Result_1401e4630* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1401e4630

// @f4 0x1401e4750
// IAnimationGraphManagerHolder::ForEachAnimationGraph<AnimationSystemUtils::SyncFromTargetFunctor>   ianimationgraphmanagerholder.h:98
namespace f4m_1401e4760 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_3: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_3, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1401e4760 {
public:
    virtual ~Result_1401e4760();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_3(Result_1401e4760* a_result, void* a_arg);

class Object_1401e4760 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1401e4760** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_3(void* a_arg);
};

void Object_1401e4760::IAnimationGraphManagerHolder_ForEachAnimationGraph_3(void* a_arg)
{
    Result_1401e4760* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_3(result, a_arg);
    }
    Result_1401e4760* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1401e4760

// @f4 0x1401e47a0
// BSVisit::TraverseScenegraphNPCollision<<lambda_10e7051753dd422ef460698c15e9bac6> >   bsnodevisitation.h:241
namespace f4m_1401e47b0 {
struct SceneRTTI;
struct SceneNode;
struct SceneController;
struct SceneExtraData;
struct SceneCollision;
struct CollisionVisitContext;

struct SceneTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct SceneBounds
{
    float center[3];
    float radius;
};

struct SceneObject
{
    virtual ~SceneObject();
    virtual void DeleteThis() throw();
    virtual const SceneRTTI* GetRTTI() const;
    virtual const SceneNode* AsNodeConst() const;
    virtual SceneNode* AsNode();

    long referenceCount;
    const char* name;
    SceneController* controllers;
    SceneExtraData* extraData;
    SceneNode* parent;
    SceneTransform local;
    SceneTransform world;
    SceneBounds worldBounds;
    SceneTransform previousWorld;
    SceneCollision* collision;
    uint64_t flags;
};

struct CollisionDispatch
{
    void (*objectCallbacks[25])();
    void* (*GetPhysicsObject)(SceneCollision* collision);
};

struct SceneCollision
{
    const CollisionDispatch* dispatch;
};

struct SceneChild
{
    SceneObject* object;
    SceneObject* Get() const { return object; }
};

struct SceneChildArray
{
    const void* vtable;
    SceneChild* entries;
    uint16_t capacity;
    uint16_t firstFreeEntry;
};

struct SceneNode : SceneObject
{
    void* userData;
    uint32_t updateFrame;
    SceneChildArray children;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

void bhkNPCollisionObject_ForceNoSync(SceneCollision* collision);

VisitResult BSVisit_TraverseScenegraphNPCollision(SceneObject* object, const CollisionVisitContext& context)
{
    uint32_t index = 0;
    VisitResult result = ContinueVisit;

    if (object)
    {
        SceneCollision* collision = object->collision;
        if (collision && collision->dispatch->GetPhysicsObject(collision))
            bhkNPCollisionObject_ForceNoSync(collision);

        SceneNode* node = object->AsNode();
        if (node)
        {
            const uint32_t count = node->children.firstFreeEntry;
            for (; index < count && result != StopVisit; ++index)
                result = BSVisit_TraverseScenegraphNPCollision(node->children.entries[index].Get(), context);
        }
    }
    return result;
}
}   // namespace f4m_1401e47b0

// @f4 0x1401e48a0
// NiMatrix3::operator==   nimatrix3.inl:599
namespace f4m_1401e48b0 {
// Summary of a four-lane comparison: bit 7 when every lane matched, bit 5 when none did.
struct LaneCompareResult
{
    uint32_t flags;

    bool AllLanes() const { return (flags >> 7) & 1; }
};

inline LaneCompareResult CompareLanesEqual(const float* a, const float* b)
{
    int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(a), _mm_load_ps(b)));
    LaneCompareResult result;
    if (mask == 15)
        result.flags = 0x80;
    else
        result.flags = mask == 0 ? 0x20 : 0;
    return result;
}

// Three 16-byte rows.
__declspec(align(16)) struct SimdMatrix3
{
    float entry[3][4];

    bool NiMatrix3_op_equals(const SimdMatrix3& other) const;
};

// True when all three rows are exactly equal.
bool SimdMatrix3::NiMatrix3_op_equals(const SimdMatrix3& other) const
{
    return CompareLanesEqual(other.entry[0], entry[0]).AllLanes() &&
           CompareLanesEqual(other.entry[1], entry[1]).AllLanes() &&
           CompareLanesEqual(other.entry[2], entry[2]).AllLanes();
}
}   // namespace f4m_1401e48b0

// @f4 0x1401e4930
// NiPoint4::operator==   nipoint4.inl:71
namespace f4m_1401e4940 {
class NiPoint4
{
public:
    float m_pt[4];

    bool operator==(NiPoint4 const& pt) const;
};

// src: PC_PDB_2019 0x1401e4940
bool NiPoint4::operator==(NiPoint4 const& pt) const
{
    __m128 endValue = _mm_load_ps(pt.m_pt);
    __m128 startValue = _mm_load_ps(m_pt);
    __m128 equal = _mm_cmpeq_ps(endValue, startValue);
    unsigned int mask = (unsigned int)_mm_movemask_ps(equal);
    unsigned int result = 0;
    if (mask == 0xF)
        result = 0x80;
    else if (mask == 0)
        result = 0x20;
    return ((result >> 7) & 1) != 0;
}
}   // namespace f4m_1401e4940

// @f4 0x1401e4960
// NiMatrix3::operator!=   nimatrix3.h:99
namespace f4m_1401e4970 {
unsigned char NiMatrix3_op_equals();

bool NiMatrix3_op_differs()
{
    unsigned char result = NiMatrix3_op_equals();
    return result == 0;
}
}   // namespace f4m_1401e4970

// @f4 0x1429b37e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b37f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b37f0

// @f4 0x1429b37f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429b3800 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429b3800

// @f4 0x1429b3810
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429b3820 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458def44;
extern "C" float DAT_1458def48;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458def44 = v;
    DAT_1458def48 = v;
}
}   // namespace f4m_1429b3820

// @f4 0x1429b3840
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429b3850 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458def34;
extern "C" float DAT_1458def38;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458def34 = v;
    DAT_1458def38 = v;
}
}   // namespace f4m_1429b3850
