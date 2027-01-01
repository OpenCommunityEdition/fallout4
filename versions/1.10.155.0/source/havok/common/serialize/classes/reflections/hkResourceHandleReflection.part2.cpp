#include "f4_common.h"


// @f4 0x141de9100
// hkMemoryResourceHandle::ExternalLink::ExternalLink   hkresourcehandle.h:263
namespace f4m_141de9110 {
// src: PC_PDB_2019 0x141de9110 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkMemoryResourceHandle {
class ExternalLink
{
public:
    ExternalLink(hkFinishLoadedObjectFlag);

    hkStringPtr m_memberName;   // 00
    hkStringPtr m_externalId;   // 08
};
}


hkMemoryResourceHandle::ExternalLink::ExternalLink(hkFinishLoadedObjectFlag f)
    : m_memberName(f), m_externalId(f)
{
}
}   // namespace f4m_141de9110
