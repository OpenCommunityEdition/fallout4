#pragma once

inline hkReferencedObject * hkbVariableValueSet::getObject(int variableIndex) const {
    return m_variantVariableValues[m_wordVariableValues[variableIndex].get<int>()];
}

inline void hkbVariableValueSet::setObject(int variableIndex, hkReferencedObject * object) {
    hkRefVariant & variant = m_variantVariableValues[m_wordVariableValues[variableIndex].get<int>()];
    if (variant != object)
        variant = object;
}

inline hkRefVariant & hkbVariableValueSet::accessObject(int variableIndex) {
    return m_variantVariableValues[m_wordVariableValues[variableIndex].get<int>()];
}

inline hkbVariableValue & hkbVariableValueSet::accessWord(int variableIndex) {
    return m_wordVariableValues[variableIndex];
}

inline hkbVariableValue hkbVariableValueSet::getVariableValue(int variableIndex) const {
    return m_wordVariableValues[variableIndex];
}

inline void hkbVariableValueSet::removeLastWord() {
    m_wordVariableValues.removeAt(m_wordVariableValues.getSize() - 1);
}

inline void hkbVariableValueSet::removeLastQuad() {
    int variableIndex = m_wordVariableValues.getSize() - 1;
    m_quadVariableValues.removeAt(m_wordVariableValues[variableIndex].get<int>());
    m_wordVariableValues.removeAt(variableIndex);
}

inline void hkbVariableValueSet::removeLastObject() {
    int variableIndex = m_wordVariableValues.getSize() - 1;
    m_variantVariableValues.removeAt(m_wordVariableValues[variableIndex].get<int>());
    m_wordVariableValues.removeAt(variableIndex);
}

inline int hkbVariableValueSet::getNumValues() const {
    return m_wordVariableValues.getSize();
}
