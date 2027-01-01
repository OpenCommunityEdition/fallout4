#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbSequencedDataClass;
extern hkClass hkbEventSequencedDataClass;
extern hkClass hkbEventSequencedDataSequencedEventClass;
extern hkClass hkbRealVariableSequencedDataClass;
extern hkClass hkbRealVariableSequencedDataSampleClass;
extern hkClass hkbBoolVariableSequencedDataClass;
extern hkClass hkbBoolVariableSequencedDataSampleClass;
extern hkClass hkbIntVariableSequencedDataClass;
extern hkClass hkbIntVariableSequencedDataSampleClass;

const hkClass &hkbBoolVariableSequencedData::Sample::staticClass() {
    return hkbBoolVariableSequencedDataSampleClass;
}

const hkClass &hkbBoolVariableSequencedData::staticClass() {
    return hkbBoolVariableSequencedDataClass;
}

const hkClass &hkbEventSequencedData::SequencedEvent::staticClass() {
    return hkbEventSequencedDataSequencedEventClass;
}

const hkClass &hkbEventSequencedData::staticClass() {
    return hkbEventSequencedDataClass;
}

const hkClass &hkbIntVariableSequencedData::Sample::staticClass() {
    return hkbIntVariableSequencedDataSampleClass;
}

const hkClass &hkbIntVariableSequencedData::staticClass() {
    return hkbIntVariableSequencedDataClass;
}

const hkClass &hkbRealVariableSequencedData::Sample::staticClass() {
    return hkbRealVariableSequencedDataSampleClass;
}

const hkClass &hkbRealVariableSequencedData::staticClass() {
    return hkbRealVariableSequencedDataClass;
}

const hkClass &hkbSequencedData::staticClass() {
    return hkbSequencedDataClass;
}
