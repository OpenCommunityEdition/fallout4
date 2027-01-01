#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkQuaternionf;
class hkRefVariant;
class hkReferencedObject;
class hkVector4f;
class hkxAnimatedFloat;
class hkxAnimatedMatrix;
class hkxAnimatedQuaternion;
class hkxAnimatedVector;
class hkxSparselyAnimatedBool;
class hkxSparselyAnimatedEnum;
class hkxSparselyAnimatedInt;
class hkxSparselyAnimatedString;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hkxAttribute;
struct hkxAttributeGroup;

struct hkxAttributeGroup {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxAttributeGroup(const hkxAttributeGroup &);
    hkxAttributeGroup(hkFinishLoadedObjectFlag);
    hkxAttributeGroup();
    hkxAttributeGroup & operator=(const hkxAttributeGroup &);
    hkResult getBoolValue(const char *, bool, hkBool &) const;
    hkResult getIntValue(const char *, bool, unsigned int &) const;
    hkResult getIntValue(const char *, bool, int &) const;
    hkResult getStringValue(const char *, bool, const char *&) const;
    hkResult getFloatValue(const char *, bool, float &) const;
    hkResult getVectorValue(const char *, bool, hkVector4f &) const;
    hkResult getQuaternionValue(const char *, bool, hkQuaternionf &) const;
    hkResult getMatrixValue(const char *, bool, hkMatrix4f &) const;
    hkxSparselyAnimatedBool * findBoolAttributeByName(const char *) const;
    hkxSparselyAnimatedInt * findIntAttributeByName(const char *) const;
    hkxSparselyAnimatedEnum * findEnumAttributeByName(const char *) const;
    hkxSparselyAnimatedString * findStringAttributeByName(const char *) const;
    hkxAnimatedFloat * findFloatAttributeByName(const char *) const;
    hkxAnimatedVector * findVectorAttributeByName(const char *) const;
    hkxAnimatedQuaternion * findQuaternionAttributeByName(const char *) const;
    hkxAnimatedMatrix * findMatrixAttributeByName(const char *) const;
    int findAttributeIndexByName(const char *) const;
    hkRefVariant findAttributeVariantByName(const char *) const;
    hkReferencedObject * findAttributeObjectByName(const char *, const hkClass *) const;
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    hkArray<hkxAttribute, hkContainerHeapAllocator> m_attributes;  // 0x8
};
