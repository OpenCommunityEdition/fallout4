#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141ddfdb0
// finishLoadedObjecthkbNodeInternalStateInfo   hkbbehaviorgraphinternalstatereflection.cpp:144
namespace f4m_141ddfdc0 {
// src: REASONED 0x141ddfdc0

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

class hkbNodeInternalStateInfo
{
public:
    virtual ~hkbNodeInternalStateInfo();

    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbNodeInternalStateInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141ddfdc0
