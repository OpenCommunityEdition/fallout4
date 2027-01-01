#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a69040
// hkxMesh::UserChannelInfo::UserChannelInfo   hkxmesh.h:40
namespace f4m_141a69050 {
// src: PC_PDB_2019 0x141a69050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkxAttributeHolder
{
public:
    virtual ~hkxAttributeHolder();

    uint8_t pad08[0x18];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkxMesh {
class UserChannelInfo : public hkxAttributeHolder
{
public:
    UserChannelInfo(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 20
    hkStringPtr m_className;   // 28
};
}


hkxMesh::UserChannelInfo::UserChannelInfo(hkFinishLoadedObjectFlag f)
    : m_name(f), m_className(f)
{
}
}   // namespace f4m_141a69050

// @f4 0x141a692a0
// hkxAttributeGroup::~hkxAttributeGroup
namespace f4m_141a692b0 {
// Havok 2014.1 hkxAttribute.h
struct hkxAttribute
{
	hkStringPtr m_name;
	hkRefVariant m_value;
};

// Havok 2014.1 hkxAttributeGroup.h
struct hkxAttributeGroup
{
	~hkxAttributeGroup();

	hkStringPtr m_name;
	hkArray<struct hkxAttribute> m_attributes;
};

// src: PC_PDB_2019 0x141a692b0
hkxAttributeGroup::~hkxAttributeGroup()
{
}
}   // namespace f4m_141a692b0
