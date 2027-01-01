#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbAttributeModifier;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbAttributeModifier : public hkbModifier {
public:
    struct Assignment {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Assignment(int, float);
        Assignment();
        static const hkInternalClassMember Members[0];
        int m_attributeIndex;  // 0x0
        float m_attributeValue;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAttributeModifier(hkFinishLoadedObjectFlag);
protected:
    hkbAttributeModifier(const hkbAttributeModifier &);
public:
    hkbAttributeModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator> m_assignments;  // 0x58
};
