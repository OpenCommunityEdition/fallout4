#pragma once
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;
template <class T, class U> class hkArray;

class hkbGenerator : public hkbNode {
public:
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    virtual void setLocalTime(const hkbContext &, float);
    virtual void startEcho(float) {}
    virtual void preUpdate(const hkbContext &, float) {}
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> &, const hkbContext &);
    HK_DECLARE_CLASS_ALLOCATOR(hkbGenerator);
    static const hkClass & staticClass();
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag), m_partitionInfo(flag) {}
protected:
    hkbGenerator(const hkbGenerator &arHkbGenerator) : hkbNode(arHkbGenerator), m_syncInfo(0) {}
public:
    hkbGenerator(hkbNodeType type) : hkbNode(type), m_syncInfo(0) {}
    virtual ~hkbGenerator();
    hkbGeneratorSyncInfo & accessSyncInfo();
    const hkbGeneratorSyncInfo & getSyncInfo() const { return *m_syncInfo; }
    void discardSyncInfo();
    hkbGeneratorPartitionInfo & accessPartitionInfo() { return m_partitionInfo; }
    const hkbGeneratorPartitionInfo & getPartitionInfo() const { return m_partitionInfo; }
    bool hasSyncInfo() const { return m_syncInfo != 0; }
    static const hkInternalClassMember Members[0];
private:
    hkbGeneratorPartitionInfo m_partitionInfo;  // 0x50
    hkbGeneratorSyncInfo * m_syncInfo;  // 0x78
    signed char m_pad[4];  // 0x80
};

#include "havok/source/behavior/behavior/generator/hkbgenerator.inl"
