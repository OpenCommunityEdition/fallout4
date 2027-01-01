#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbEventSequencedData::hkbEventSequencedData() {}

hkbEventSequencedData::hkbEventSequencedData(const hkbEventSequencedData &data) {
    m_events = data.m_events;
}

hkbRealVariableSequencedData::hkbRealVariableSequencedData() {}

hkbRealVariableSequencedData::hkbRealVariableSequencedData(const hkbRealVariableSequencedData &data) : m_variableIndex(data.m_variableIndex) {
    m_samples = data.m_samples;
}

hkbBoolVariableSequencedData::hkbBoolVariableSequencedData() {}

hkbBoolVariableSequencedData::hkbBoolVariableSequencedData(const hkbBoolVariableSequencedData &data) : m_variableIndex(data.m_variableIndex) {
    m_samples = data.m_samples;
}

hkbIntVariableSequencedData::hkbIntVariableSequencedData() {}

hkbIntVariableSequencedData::hkbIntVariableSequencedData(const hkbIntVariableSequencedData &data) : m_variableIndex(data.m_variableIndex) {
    m_samples = data.m_samples;
}
