#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1419b3920
// hkaBoneAttachment::hkaBoneAttachment   hkaboneattachment.h:57
namespace f4m_1419b3930 {
// src: PC_PDB_2019 0x1419b3930 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x10];
};

class hkaBoneAttachment : public hkReferencedObject
{
public:
    hkaBoneAttachment(hkFinishLoadedObjectFlag);

    hkStringPtr m_originalSkeletonName;   // 10
    uint8_t m_boneFromAttachment[0x40];   // 20 hkMatrix4f
    uint8_t m_attachment[0x8];   // 60 hkRefVariant
    hkStringPtr m_name;   // 68
    short m_boneIndex;   // 70
};

hkaBoneAttachment::hkaBoneAttachment(hkFinishLoadedObjectFlag f)
    : m_originalSkeletonName(f), m_name(f)
{
}
}   // namespace f4m_1419b3930
