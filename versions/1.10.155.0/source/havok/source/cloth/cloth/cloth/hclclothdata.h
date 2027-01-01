#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclAction;
class hclBufferDefinition;
class hclClothInstance;
class hclClothState;
class hclOperator;
class hclSimClothData;
class hclTransformSetDefinition;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclClothData : public hkReferencedObject {
public:
    enum Platform {
        HCL_PLATFORM_INVALID,
        HCL_PLATFORM_WIN32,
        HCL_PLATFORM_X64,
        HCL_PLATFORM_MACPPC = 4,
        HCL_PLATFORM_IOS = 8,
        HCL_PLATFORM_MAC386 = 16,
        HCL_PLATFORM_PS3 = 32,
        HCL_PLATFORM_XBOX360 = 64,
        HCL_PLATFORM_WII = 128,
        HCL_PLATFORM_LRB = 256,
        HCL_PLATFORM_LINUX = 512,
        HCL_PLATFORM_PSVITA = 0x400,
        HCL_PLATFORM_ANDROID = 0x800,
        HCL_PLATFORM_CTR = 0x1000,
        HCL_PLATFORM_WIIU = 0x2000,
        HCL_PLATFORM_PS4 = 0x4000,
        HCL_PLATFORM_XBOXONE = 0x8000,
    };
    struct InstanceOptions {
        InstanceOptions();
        unsigned int m_initialState;  // 0x0
        hkBool m_setPose;  // 0x4
        unsigned int m_poseIndex;  // 0x8
        hkTransformf m_transform;  // 0x10
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclClothData);
    static const hkClass & staticClass();

    hclClothData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag), m_simClothDatas(flag), m_bufferDefinitions(flag), m_transformSetDefinitions(flag),
          m_operators(flag), m_clothStateDatas(flag), m_actions(flag) {}

    hclClothData(const char *);
    virtual ~hclClothData();
    const char * getName() const;
    void setName(const char *);
    unsigned int addBufferDefinition(const hclBufferDefinition *);
    const hclBufferDefinition * getBufferDefinition(unsigned int) const;
    unsigned int addTransformSetDefinition(const hclTransformSetDefinition *);
    const hclTransformSetDefinition * getTransformSetDefinition(unsigned int) const;
    unsigned int addOperator(const hclOperator *);
    const hclOperator * getOperator(unsigned int index) const { return m_operators.begin()[static_cast<int>(index)]; }
    unsigned int addClothState(const hclClothState *);
    const hclClothState * getClothState(unsigned int index) const { return m_clothStateDatas.begin()[static_cast<int>(index)]; }
    unsigned int addSimClothData(const hclSimClothData *);
    const hclSimClothData *getSimClothData(unsigned int auiValue) const { return m_simClothDatas[static_cast<int>(auiValue)]; }
    int findMeshBufferIndex(const char *, int, int) const;
    int findClothState(const char *) const;
    void addAction(const hclAction *);
    void removeAction(const hclAction *);
    hclClothInstance * createInstance(const hclClothData::InstanceOptions &) const;
    static hclClothData::Platform getThisPlatform();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkArray<const hclSimClothData *, hkContainerHeapAllocator> m_simClothDatas;  // 0x18
    hkArray<const hclBufferDefinition *, hkContainerHeapAllocator> m_bufferDefinitions;  // 0x28
    hkArray<const hclTransformSetDefinition *, hkContainerHeapAllocator> m_transformSetDefinitions;  // 0x38
    hkArray<const hclOperator *, hkContainerHeapAllocator> m_operators;  // 0x48
    hkArray<const hclClothState *, hkContainerHeapAllocator> m_clothStateDatas;  // 0x58
    hkArray<const hclAction *, hkContainerHeapAllocator> m_actions;  // 0x68
    hkEnum<hclClothData::Platform, unsigned int> m_targetPlatform;  // 0x78
};
