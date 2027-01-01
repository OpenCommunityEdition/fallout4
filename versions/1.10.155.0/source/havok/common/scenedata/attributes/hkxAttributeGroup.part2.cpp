#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x141a99470
// hkxAttributeGroup::getIntValue   hkxattributegroup.cpp:54
namespace f4m_141a99480 {
class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    hkArray<hkBool> m_bools;
    hkArray<float> m_times;
};

class hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    hkArray<int> m_ints;
    hkArray<float> m_times;
};

class hkxEnum;
class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt
{
public:
    hkRefPtr<hkxEnum> m_enum;
};

struct hkxAttribute;
struct hkxAttributeGroup
{
    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;

    const hkxSparselyAnimatedBool* hkxAttributeGroup_findBoolAttributeByName(const char* name) const;
    const hkxSparselyAnimatedInt* hkxAttributeGroup_findIntAttributeByName(const char* name) const;
    const hkxSparselyAnimatedEnum* hkxAttributeGroup_findEnumAttributeByName(const char* name) const;
    hkResult getIntValue(const char* name, bool warnIfNotFound, int& intOut) const;
};

int hkError_messageWarning(int id, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x141a99480
hkResult hkxAttributeGroup::getIntValue(const char* name, bool warnIfNotFound, int& intOut) const
{
    if (const hkxSparselyAnimatedInt* attribute = hkxAttributeGroup_findIntAttributeByName(name)) {
        intOut = attribute->m_ints[0];
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedBool* attribute = hkxAttributeGroup_findBoolAttributeByName(name)) {
        intOut = attribute->m_bools[0];
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedEnum* attribute = hkxAttributeGroup_findEnumAttributeByName(name)) {
        intOut = attribute->m_ints[0];
        return HK_SUCCESS;
    }

    if (warnIfNotFound) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Integer attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(static_cast<int>(0xabbaab81u), assertBuf, "Attributes\\hkxAttributeGroup.cpp", 87);
    }
    return HK_FAILURE;
}
}   // namespace f4m_141a99480

// @f4 0x141a995e0
// hkxAttributeGroup::getStringValue   hkxattributegroup.cpp:100
namespace f4m_141a995f0 {
class hkxEnum
{
public:
    hkResult getNameOfValue(int value, const char** nameOut) const;
};

class hkxSparselyAnimatedString : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_strings;
    hkArray<float> m_times;
};

class hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    hkArray<int> m_ints;
    hkArray<float> m_times;
};

class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt
{
public:
    hkRefPtr<hkxEnum> m_enum;
};

struct hkxAttribute;
struct hkxAttributeGroup
{
    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;

    const hkxSparselyAnimatedEnum* hkxAttributeGroup_findEnumAttributeByName(const char* name) const;
    const hkxSparselyAnimatedString* hkxAttributeGroup_findStringAttributeByName(const char* name) const;
    hkResult getStringValue(const char* name, bool warnIfNotFound, const char*& stringOut) const;
};

int hkError_messageWarning(int id, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x141a995f0
hkResult hkxAttributeGroup::getStringValue(const char* name, bool warnIfNotFound, const char*& stringOut) const
{
    if (const hkxSparselyAnimatedString* attribute = hkxAttributeGroup_findStringAttributeByName(name)) {
        stringOut = attribute->m_strings[0].cString();
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedEnum* attribute = hkxAttributeGroup_findEnumAttributeByName(name)) {
        attribute->m_enum->getNameOfValue(attribute->m_ints[0], &stringOut);
        return HK_SUCCESS;
    }

    if (warnIfNotFound) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "String attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(static_cast<int>(0xabbaab81u), assertBuf, "Attributes\\hkxAttributeGroup.cpp", 125);
    }
    return HK_FAILURE;
}
}   // namespace f4m_141a995f0

// @f4 0x141a99920
// hkxAttributeGroup::getQuaternionValue   hkxattributegroup.cpp:166
namespace f4m_141a99930 {
// src: PC_PDB_2019 0x141a99930 (hkxAttributeGroup::getQuaternionValue, Havok/Common/SceneData/Attributes/hkxAttributeGroup.cpp)
// Looks up an animated quaternion attribute by name and copies its first key into quaternionOut;
// warns (when asked to) and fails if the group has no such attribute.

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int e) : m_enum(e) {}

    int m_enum;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void load4(const float* p) { m_quad = _mm_loadu_ps(p); }

    __m128 m_quad;
};

// src: Havok (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

// src: Havok (hkxAnimatedQuaternion: hkReferencedObject header, then hkArray<hkReal> m_quaternions)
class hkxAnimatedQuaternion
{
public:
    void* m_vtable;              // 00
    int m_memSizeAndRefCount;    // 08
    float* m_quaternions;        // 10 hkArray<hkReal>::m_data
};

// src: Havok (hkOstream)
class hkOstream
{
public:
    virtual ~hkOstream();

    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkStringPtr& str);

    int m_memSizeAndRefCount;   // 08 hkReferencedObject
    void* m_writer;             // 10 hkRefPtr<hkStreamWriter>
};

// src: Havok (hkErrStream)
class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

// hkError::messageWarning (src: Havok HK_WARN), not bound in the shared symbol map.
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (hkxAttributeGroup)
struct hkxAttributeGroup
{
    hkResult getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const;

    hkStringPtr m_name;         // 00
};

// hkxAttributeGroup::findQuaternionAttributeByName (src: Havok), not bound in the shared symbol map.
const hkxAnimatedQuaternion* hkxAttributeGroup_findQuaternionAttributeByName(const hkxAttributeGroup* group, const char* name);

hkResult hkxAttributeGroup::getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const
{
    const hkxAnimatedQuaternion* q = hkxAttributeGroup_findQuaternionAttributeByName(this, name);
    if (q)
    {
        quaternionOut.m_vec.load4(q->m_quaternions);
        return hkResult(0);
    }

    if (warnIfNotFound)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Quaternion attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\hkxAttributeGroup.cpp", 176);
    }
    return hkResult(1);
}
}   // namespace f4m_141a99930

// @f4 0x141a99ca0
// hkxAttributeGroup::findAttributeVariantByName   hkxattributegroup.cpp:212
namespace f4m_141a99cb0 {
// Looking up an attribute's value by name in a scene attribute group: an empty variant when there is no such attribute.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkxAttribute
{
    hkxAttribute();

    hkStringPtr m_name;
    hkRefVariant m_value;
};

struct hkxAttributeGroup
{
    int findAttributeIndexByName(const char* name) const;
    hkRefVariant findAttributeVariantByName(const char* name) const;

    hkStringPtr m_name;
    hkArray<hkxAttribute, ContainerHeap> m_attributes;
};

// src: PC_PDB_2019 0x141a99cb0
hkRefVariant hkxAttributeGroup::findAttributeVariantByName(const char* name) const
{
    const int index = findAttributeIndexByName(name);
    hkVariant v;
    v.m_object = 0;
    v.m_class = 0;
    return (index < 0) ? hkRefVariant(v) : m_attributes[index].m_value;
}
}   // namespace f4m_141a99cb0
