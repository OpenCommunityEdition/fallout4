#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198d900
// hkbCharacterData::addCharacterPropertyObject   hkbcharacterdata.cpp:76
namespace f4m_14198d910 {
// src: PC_PDB_2019 0x14198d910
// Havok/Behavior/Behavior/Character/hkbCharacterData.cpp

class hkbFootIkDriverInfo;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;

struct hkbRoleAttribute
{
    enum Role
    {
        ROLE_DEFAULT = 0
    };

    hkEnum<Role, hkInt16> m_role;
    hkInt16 m_flags;
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_POINTER = 5
    };

    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};

struct hkbVariableValue
{
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkbVariableValueSet() {}
    virtual ~hkbVariableValueSet();

    int addObject(hkReferencedObject* obj);

    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
    struct FileNameMeshNamePair
    {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };

    hkArray<FileNameMeshNamePair> m_skinNames;
    hkArray<FileNameMeshNamePair> m_boneAttachmentNames;
    hkArray<hkStringPtr> m_animationNames;
    hkArray<hkStringPtr> m_animationFilenames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

struct hkbRigidBodySetup
{
    hkUint32 m_collisionFilterInfo;
    hkInt8 m_type;
    hkRefPtr<hkReferencedObject> m_shapeSetup;
    hkStringPtr m_shapeSetupName;
};

struct hkbCharacterControllerSetup
{
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
    hkUint32 m_controllerType;
};

class hkbCharacterData : public hkReferencedObject
{
public:
    int addCharacterPropertyObject(const char* name, hkReferencedObject* obj);

    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<hkInt16> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    hkReal m_scale;
    hkInt16 m_numHands;
    hkInt16 m_numFloatSlots;
};

int hkbCharacterData::addCharacterPropertyObject(const char* name, hkReferencedObject* obj)
{
    hkbVariableInfo info;
    info.m_role.m_role = hkbRoleAttribute::ROLE_DEFAULT;
    info.m_role.m_flags = 0;
    info.m_type = hkbVariableInfo::VARIABLE_TYPE_POINTER;

    m_stringData->m_characterPropertyNames.pushBack(name);
    m_characterPropertyInfos.pushBack(info);

    if (m_characterPropertyValues == 0)
    {
        m_characterPropertyValues.setAndDontIncrementRefCount(new hkbVariableValueSet());
    }

    return m_characterPropertyValues->addObject(obj);
}
}   // namespace f4m_14198d910

// @f4 0x14198daa0
// hkbCharacterData::getBoneAttachment   hkbcharacterdata.cpp:49
namespace f4m_14198dab0 {
struct hkbCharacterStringData {
  struct FileNameMeshNamePair {
    hkStringPtr m_fileName;
    hkStringPtr m_meshName;
  };
  char pad[0x20];
  hkArray<FileNameMeshNamePair> m_boneAttachmentNames;
};
class hkaBoneAttachment {
public:
  char pad0[0x20];
  hkMatrix4f m_boneFromAttachment;
  void *m_attachment;
  hkStringPtr m_name;
  short m_boneIndex;
};
class hkbCharacterData {
public:
  void getBoneAttachment(int index, hkaBoneAttachment &attachmentOut) const;
  char pad[0xb0];
  hkbCharacterStringData *m_stringData;
  char pad1[0xc0 - 0xb8];
  hkArray<short> m_boneAttachmentBoneIndices;
  hkArray<hkMatrix4f> m_boneAttachmentTransforms;
};

// src: PC_PDB_2019 0x14198dab0
void hkbCharacterData::getBoneAttachment(int index, hkaBoneAttachment &attachmentOut) const
{
  attachmentOut.m_boneFromAttachment = m_boneAttachmentTransforms[index];
  attachmentOut.m_name = m_stringData ? hkStringPtr(m_stringData->m_boneAttachmentNames[index].m_meshName) : hkStringPtr((const char *)0);
  attachmentOut.m_boneIndex = m_boneAttachmentBoneIndices[index];
}
}   // namespace f4m_14198dab0
