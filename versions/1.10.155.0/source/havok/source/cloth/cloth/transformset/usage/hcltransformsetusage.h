#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hclTransformSetUsage;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSFORM,
        COMPONENT_INVTRANSPOSE,
        NUM_COMPONENTS,
    };
    enum InternalFlags {
        USAGE_NONE,
        USAGE_READ,
        USAGE_WRITE,
        USAGE_FULL_WRITE = 4,
        USAGE_READ_BEFORE_WRITE = 8,
    };
    struct TransformTracker {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransformTracker);
        static const hkClass & staticClass();
        TransformTracker(hkFinishLoadedObjectFlag flag) : m_read(flag), m_readBeforeWrite(flag), m_written(flag) {}
        TransformTracker() {}
        void setNumberOfTransforms(unsigned int);
        hkBool isRead(unsigned int) const;
        hkBool isWritten(unsigned int) const;
        hkBool isReadBeforeWrite(unsigned int) const;
        static const hkInternalClassMember Members[0];
        hkBitField m_read;  // 0x0
        hkBitField m_readBeforeWrite;  // 0x18
        hkBitField m_written;  // 0x30
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclTransformSetUsage);
    static const hkClass & staticClass();
    hclTransformSetUsage(const hclTransformSetUsage &);
    hclTransformSetUsage(hkFinishLoadedObjectFlag flag) : m_perComponentTransformTrackers(flag) {}
    hclTransformSetUsage();
    hkBool isComponentRead(hclTransformSetUsage::Component) const;
    hkBool isComponentWritten(hclTransformSetUsage::Component) const;
    hkBool isComponentFullyWritten(hclTransformSetUsage::Component) const;
    hkBool isComponentReadBeforeWrite(hclTransformSetUsage::Component) const;
    hkBool isComponentUsed(hclTransformSetUsage::Component) const;
    hkBool trackingPerTransformUsage() const { return hkBool(m_perComponentTransformTrackers.getSize() == 2); }
    hkBool isComponentTransformRead(hclTransformSetUsage::Component, unsigned int) const;
    hkBool isComponentTransformWritten(hclTransformSetUsage::Component, unsigned int) const;
    hkBool isComponentTransformReadBeforeWrite(hclTransformSetUsage::Component, unsigned int) const;
    void clear();
    static const hkInternalClassMember Members[0];
    unsigned char m_perComponentFlags[2];  // 0x0
    hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;  // 0x8
};
