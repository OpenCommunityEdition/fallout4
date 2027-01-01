#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkVariableTweakingHelper {
public:
    struct BoolVariableInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoolVariableInfo);
        static const hkClass & staticClass();
        BoolVariableInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        BoolVariableInfo() {}
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        hkBool m_value;  // 0x8
        hkBool m_tweakOn;  // 0x9
    };
    struct IntVariableInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IntVariableInfo);
        static const hkClass & staticClass();
        IntVariableInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        IntVariableInfo() {}
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        int m_value;  // 0x8
        hkBool m_tweakOn;  // 0xc
    };
    struct RealVariableInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RealVariableInfo);
        static const hkClass & staticClass();
        RealVariableInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        RealVariableInfo() {}
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        float m_value;  // 0x8
        hkBool m_tweakOn;  // 0xc
    };
    struct Vector4VariableInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vector4VariableInfo);
        static const hkClass & staticClass();
        Vector4VariableInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        Vector4VariableInfo() {}
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        float m_x;  // 0x8
        float m_y;  // 0xc
        float m_z;  // 0x10
        float m_w;  // 0x14
        hkBool m_tweakOn;  // 0x18
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVariableTweakingHelper);
    static const hkClass & staticClass();

    hkVariableTweakingHelper(hkFinishLoadedObjectFlag flag)
        : m_boolVariableInfo(flag), m_intVariableInfo(flag), m_realVariableInfo(flag), m_vector4VariableInfo(flag), m_boolIndices(flag),
          m_intIndices(flag), m_realIndices(flag), m_vector4Indices(flag) {}

    hkVariableTweakingHelper(hkbBehaviorGraph *);
    hkVariableTweakingHelper() {}
    ~hkVariableTweakingHelper();
    void updateVariables();
    int getBoolVariableIndex(const char *);
    int getIntVariableIndex(const char *);
    int getRealVariableIndex(const char *);
    int getVector4VariableIndex(const char *);
    void setTweakOn(const char *, bool);
    static const hkInternalClassMember Members[0];
    hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator> m_boolVariableInfo;  // 0x0
    hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator> m_intVariableInfo;  // 0x10
    hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator> m_realVariableInfo;  // 0x20
    hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator> m_vector4VariableInfo;  // 0x30
private:
    hkbBehaviorGraph * m_behavior;  // 0x40
    hkArray<int, hkContainerHeapAllocator> m_boolIndices;  // 0x48
    hkArray<int, hkContainerHeapAllocator> m_intIndices;  // 0x58
    hkArray<int, hkContainerHeapAllocator> m_realIndices;  // 0x68
    hkArray<int, hkContainerHeapAllocator> m_vector4Indices;  // 0x78
};
