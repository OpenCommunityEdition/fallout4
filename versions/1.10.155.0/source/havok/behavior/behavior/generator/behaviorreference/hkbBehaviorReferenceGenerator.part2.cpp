#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a9df0
// hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator   hkbbehaviorreferencegenerator.cpp:50
namespace f4m_1418a9e00 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_padding[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
    const char* m_string;
};

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_behaviorName;
};

// src: PC_PDB_2019 0x1418a9e00
hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
    , m_behaviorName(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 2;
}
}   // namespace f4m_1418a9e00
