#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringBuf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hkxEnvironment : public hkReferencedObject {
public:
    struct Variable {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Variable);
        static const hkClass &staticClass();
        Variable(hkFinishLoadedObjectFlag flag) : m_name(flag), m_value(flag) {}
        Variable();
        static const hkInternalClassMember Members[];
        hkStringPtr m_name;
        hkStringPtr m_value;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxEnvironment);
    static const hkClass &staticClass();
    hkxEnvironment(hkFinishLoadedObjectFlag);
    hkxEnvironment();
    hkResult setVariable(const char *, const char *);
    const char *getVariableValue(int) const;
    const char *getVariableValue(const char *) const;
    void clear();
    void convertToString(hkStringBuf &) const;
    hkResult interpretString(const char *);
    int getNumVariables() const;
    const char *getVariableName(int) const;
private:
    int findVariableByName(const char *) const;
public:
    static const hkInternalClassMember Members[];
private:
    hkArray<Variable, hkContainerHeapAllocator> m_variables;
};
