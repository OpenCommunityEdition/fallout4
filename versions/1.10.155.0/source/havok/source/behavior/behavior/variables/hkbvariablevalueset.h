#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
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
    HK_DECLARE_CLASS_ALLOCATOR(hkbVariableValueSet);
    static const hkClass & staticClass();

    hkbVariableValueSet(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_wordVariableValues(flag), m_quadVariableValues(flag), m_variantVariableValues(flag) {}

    hkbVariableValueSet() {}

    // A word is in the array itself; a quad or an object is in an array of its own, and the word is its index there.
    template <class T>
    T getWord(int variableIndex) const { return m_wordVariableValues[variableIndex].get<T>(); }

    template <class T>
    const T & getQuad(int variableIndex) const {
        return reinterpret_cast<const T &>(m_quadVariableValues[m_wordVariableValues[variableIndex].get<int>()]);
    }

    template <class T>
    void setWord(int variableIndex, T value) { m_wordVariableValues[variableIndex].set<T>(value); }

    template <class T>
    void setQuad(int variableIndex, const T & value) {
        reinterpret_cast<T &>(m_quadVariableValues[m_wordVariableValues[variableIndex].get<int>()]) = value;
    }

    template <class T>
    int addWord(T value) {
        int variableIndex = m_wordVariableValues.getSize();
        hkbVariableValue variableValue;
        variableValue.set<T>(value);
        m_wordVariableValues.pushBack(variableValue);
        return variableIndex;
    }

    template <class T>
    int addQuad(const T & value) {
        int variableIndex = m_wordVariableValues.getSize();
        int quadIndex = m_quadVariableValues.getSize();
        hkbVariableValue variableValue;
        variableValue.set<int>(quadIndex);
        m_wordVariableValues.pushBack(variableValue);
        m_quadVariableValues.setSize(quadIndex + 1);
        reinterpret_cast<T &>(m_quadVariableValues[quadIndex]) = value;
        return variableIndex;
    }

    hkReferencedObject * getObject(int variableIndex) const;
    void setObject(int variableIndex, hkReferencedObject * object);
    hkbVariableValue getVariableValue(int variableIndex) const;
    hkbVariableValue & accessWord(int variableIndex);
    hkRefVariant & accessObject(int variableIndex);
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

#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.inl"
