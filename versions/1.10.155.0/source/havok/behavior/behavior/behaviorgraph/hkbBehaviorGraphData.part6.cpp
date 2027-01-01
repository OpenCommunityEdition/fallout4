#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1419afa10
// hkbBehaviorGraphData::removeLastVariable   hkbbehaviorgraphdata.cpp:49
namespace f4m_1419afa20 {
struct hkbRoleAttribute
{
    hkInt16 m_role;
    hkInt16 m_flags;
};

class hkbVariableInfo
{
public:
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION
    };

    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};

class hkbVariableValue
{
public:
    int getInt() const { return m_value; }

private:
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    void removeLastWord()
    {
        m_wordVariableValues.removeAt(m_wordVariableValues.getSize() - 1);
    }

    __forceinline void removeLastObject()
    {
        const int variableIndex = m_wordVariableValues.getSize() - 1;
        m_variantVariableValues.removeAt(m_wordVariableValues[variableIndex].getInt());
        m_wordVariableValues.removeAt(variableIndex);
    }

    __forceinline void removeLastQuad()
    {
        const int variableIndex = m_wordVariableValues.getSize() - 1;
        m_quadVariableValues.removeAt(m_wordVariableValues[variableIndex].getInt());
        m_wordVariableValues.removeAt(variableIndex);
    }

private:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

class hkbEventInfo
{
    hkUint32 m_flags;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    void removeLastVariable();

private:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
    hkRefPtr<hkbVariableValueSet> m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

// src: symbol map 0x1419afa20
void hkbBehaviorGraphData::removeLastVariable()
{
    const int variableIndex = m_stringData->m_variableNames.getSize() - 1;
    m_stringData->m_variableNames.removeAt(variableIndex);

    const hkInt8 type = m_variableInfos[variableIndex].m_type.val();
    if (type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        m_variableInitialValues->removeLastWord();
    } else if (type == hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        m_variableInitialValues->removeLastObject();
    } else {
        m_variableInitialValues->removeLastQuad();
    }

    m_variableInfos.removeAt(variableIndex);
}
}   // namespace f4m_1419afa20
