#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCharacterData(hkFinishLoadedObjectFlag);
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
