#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkVector4f;
class hkbVariableValue;
class hkbVariableValueSet;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbVariableValueSet : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbVariableValueSet(hkFinishLoadedObjectFlag);
    hkbVariableValueSet();
    hkReferencedObject * getObject(int) const;
    void setObject(int, hkReferencedObject *);
    hkbVariableValue getVariableValue(int) const;
    hkbVariableValue & accessWord(int variableIndex);
    hkRefVariant & accessObject(int);
    int addObject(hkReferencedObject *);
    void removeLastWord();
    void removeLastQuad();
    void removeLastObject();
    int getNumValues() const;
    void operator=(const hkbVariableValueSet &);
    void clear();
    static const hkInternalClassMember Members[0];
private:
    hkArray<hkbVariableValue, hkContainerHeapAllocator> m_wordVariableValues;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_quadVariableValues;  // 0x20
    hkArray<hkRefVariant, hkContainerHeapAllocator> m_variantVariableValues;  // 0x30
};
