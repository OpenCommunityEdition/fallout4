#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkaBoneAttachment;
class hkbCharacterStringData;
class hkbFootIkDriverInfo;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbVariableInfo;
class hkbVariableValueSet;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbCharacterData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterData);
    static const hkClass & staticClass();

    hkbCharacterData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_characterControllerSetup(flag), m_characterPropertyInfos(flag), m_numBonesPerLod(flag),
          m_characterPropertyValues(flag), m_footIkDriverInfo(flag), m_handIkDriverInfo(flag), m_aiControlDriverInfo(flag),
          m_stringData(flag), m_mirroredSkeletonInfo(flag), m_boneAttachmentBoneIndices(flag), m_boneAttachmentTransforms(flag) {}

    hkbCharacterData();
    virtual ~hkbCharacterData();
    const hkbCharacterStringData * getStringData() const;
    hkbCharacterStringData * accessStringData();
    void setStringData(hkbCharacterStringData *);
    const hkbMirroredSkeletonInfo * getMirroredSkeletonInfo() const;
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo *);
    int addCharacterPropertyObject(const char *, hkReferencedObject *);
    void getBoneAttachment(int, hkaBoneAttachment &) const;
    int getNumBoneAttachments() const;
    static const hkInternalClassMember Members[0];
    hkbCharacterControllerSetup m_characterControllerSetup;  // 0x10
    hkVector4f m_modelUpMS;  // 0x40
    hkVector4f m_modelForwardMS;  // 0x50
    hkVector4f m_modelRightMS;  // 0x60
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;  // 0x70
    hkArray<int, hkContainerHeapAllocator> m_numBonesPerLod;  // 0x80
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;  // 0x90
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;  // 0x98
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;  // 0xa0
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;  // 0xa8
    hkRefPtr<hkbCharacterStringData> m_stringData;  // 0xb0
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;  // 0xb8
    hkArray<short, hkContainerHeapAllocator> m_boneAttachmentBoneIndices;  // 0xc0
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneAttachmentTransforms;  // 0xd0
    float m_scale;  // 0xe0
    short m_numHands;  // 0xe4
    short m_numFloatSlots;  // 0xe6
};
