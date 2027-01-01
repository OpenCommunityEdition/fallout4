#pragma once
#include "game/interface/pipboyvalue.h"

class BSBinarySerializer;
template <class T> class PipboyPrimitiveValue;
namespace Json { class Value; }

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
protected:
    virtual void OnValueChanged();
public:
    PipboyPrimitiveValue(T aValue, PipboyValue * apParent);
    virtual ~PipboyPrimitiveValue();
    PipboyPrimitiveValue<T> & operator=(T aValue);
    operator T() const;
    void Serialize(BSBinarySerializer & arSerializer) const;
    virtual void Serialize(Json::Value & arSerializer) const;
    void SerialiseString(BSBinarySerializer & arSerializer) const;
    void SerialiseString(Json::Value & arSerializer) const;
    virtual void SerializeChanges(BSBinarySerializer & arSerializer, bool abFullSerialize);
protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const;
    T Value;
};
