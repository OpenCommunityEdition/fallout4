#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141dea680
// finishLoadedObjecthkbAuxiliaryNodeInfo   hkbvdbcommandsreflection.cpp:224
namespace f4m_141dea690 {
// src: REASONED 0x141dea690

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbAuxiliaryNodeInfo
{
public:
    virtual ~hkbAuxiliaryNodeInfo();

    hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbAuxiliaryNodeInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace f4m_141dea690

// @f4 0x141deaa90
// finishLoadedObjecthkbEventRaisedInfo   hkbvdbcommandsreflection.cpp:1090
namespace f4m_141deaaa0 {
// src: REASONED 0x141deaaa0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbEventRaisedInfo
{
public:
    virtual ~hkbEventRaisedInfo();

    hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbEventRaisedInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbEventRaisedInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace f4m_141deaaa0

// @f4 0x141deb040
// hkbBehaviorInfo::IdToNamePair::IdToNamePair   hkbvdbcommands.h:414
namespace f4m_141deb050 {
// src: PC_PDB_2019 0x141deb050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbBehaviorInfo {
class IdToNamePair
{
public:
    IdToNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_behaviorName;   // 00
    hkStringPtr m_nodeName;   // 08
    uint8_t m_toolType[0x2];   // 10 hkEnum<enum hkbToolNodeType::NodeType,unsigned short>
    unsigned short m_id;   // 12
};
}


hkbBehaviorInfo::IdToNamePair::IdToNamePair(hkFinishLoadedObjectFlag flag)
    : m_behaviorName(flag), m_nodeName(flag)
{
}
}   // namespace f4m_141deb050
