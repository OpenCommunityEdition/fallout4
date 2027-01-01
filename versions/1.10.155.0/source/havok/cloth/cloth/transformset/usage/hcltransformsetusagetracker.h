#pragma once
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothData;
class hkBool;
struct hkContainerHeapAllocator;

class hclTransformSetUsageTracker {
public:
    struct ComponentTransformTrackers {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hclTransformSetUsage::TransformTracker m_componentTrackers[2];  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void trackClothDataTransformSetUsage(hclClothData *);
    void flagAllTransformsRead(unsigned int, hclTransformSetUsage::Component);
    void flagAllTransformsWritten(unsigned int, hclTransformSetUsage::Component);
    void flagTransformRead(unsigned int, unsigned int, hclTransformSetUsage::Component);
    void flagTransformWritten(unsigned int, unsigned int, hclTransformSetUsage::Component);
    const hclClothData * getClothData() const;
protected:
    hclTransformSetUsageTracker(const hclClothData *);
    void getTransformSetUsageResult(unsigned int, hclTransformSetUsage &) const;
    hkBool isRead(unsigned int, hclTransformSetUsage::Component) const;
    hkBool isReadBeforeWrite(unsigned int, hclTransformSetUsage::Component) const;
    hkBool isWritten(unsigned int, hclTransformSetUsage::Component) const;
    hkBool isFullyWritten(unsigned int, hclTransformSetUsage::Component) const;
    const hclClothData * m_clothData;  // 0x0
    hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers, hkContainerHeapAllocator> m_transformSetTransformUsage;  // 0x8
};
