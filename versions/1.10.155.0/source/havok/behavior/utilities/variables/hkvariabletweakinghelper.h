#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        BoolVariableInfo(hkFinishLoadedObjectFlag);
        BoolVariableInfo();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        hkBool m_value;  // 0x8
        hkBool m_tweakOn;  // 0x9
    };
    struct IntVariableInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        IntVariableInfo(hkFinishLoadedObjectFlag);
        IntVariableInfo();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        int m_value;  // 0x8
        hkBool m_tweakOn;  // 0xc
    };
    struct RealVariableInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        RealVariableInfo(hkFinishLoadedObjectFlag);
        RealVariableInfo();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        float m_value;  // 0x8
        hkBool m_tweakOn;  // 0xc
    };
    struct Vector4VariableInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Vector4VariableInfo(hkFinishLoadedObjectFlag);
        Vector4VariableInfo();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        float m_x;  // 0x8
        float m_y;  // 0xc
        float m_z;  // 0x10
        float m_w;  // 0x14
        hkBool m_tweakOn;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkVariableTweakingHelper(hkFinishLoadedObjectFlag);
    hkVariableTweakingHelper(hkbBehaviorGraph *);
    hkVariableTweakingHelper();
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
