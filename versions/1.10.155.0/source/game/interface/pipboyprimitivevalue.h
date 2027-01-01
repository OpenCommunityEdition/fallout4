#pragma once
#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/misc/bgslocalizedstring.h"

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
protected:
    virtual void OnValueChanged();

public:
    PipboyPrimitiveValue(T aValue, PipboyValue *apParent);
    virtual ~PipboyPrimitiveValue();

    PipboyPrimitiveValue<T> &operator=(T aValue);
    operator T() const;

    void Serialize(BSBinarySerializer &arSerializer) const;
    virtual void Serialize(Json::Value &arSerializer) const;
    void SerialiseString(BSBinarySerializer &arSerializer) const;
    void SerialiseString(Json::Value &arSerializer) const;
    virtual void SerializeChanges(BSBinarySerializer &arSerializer, bool abFullSerialize);

protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const;

    T Value;
};

template <class T>
PipboyPrimitiveValue<T>::PipboyPrimitiveValue(T aValue, PipboyValue *apParent) : PipboyValue(apParent), Value(aValue) {
}

template <class T>
PipboyPrimitiveValue<T>::~PipboyPrimitiveValue() {
}

template <class T>
PipboyPrimitiveValue<T> &PipboyPrimitiveValue<T>::operator=(T aValue) {
    if (Value != aValue) {
        Value = aValue;
        OnValueChanged();
    }

    return *this;
}

template <class T>
void PipboyPrimitiveValue<T>::OnValueChanged() {
    SetDirty();
}

template <class T>
PipboyPrimitiveValue<T>::operator T() const {
    return Value;
}

template <class T>
void PipboyPrimitiveValue<T>::Serialize(Json::Value &arSerializer) const {
    arSerializer = Json::Value(Value);
}

template <>
inline void PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::Serialize(Json::Value &arSerializer) const {
    SerialiseString(arSerializer);
}

template <>
inline void PipboyPrimitiveValue<BSFixedString>::Serialize(Json::Value &arSerializer) const {
    SerialiseString(arSerializer);
}

template <>
inline void PipboyPrimitiveValue<BSFixedStringCS>::Serialize(Json::Value &arSerializer) const {
    SerialiseString(arSerializer);
}

template <>
inline void PipboyPrimitiveValue<BGSLocalizedString>::Serialize(Json::Value &arSerializer) const {
    SerialiseString(arSerializer);
}

template <class T>
void PipboyPrimitiveValue<T>::SerialiseString(Json::Value &arSerializer) const {
    arSerializer = Json::Value(Json::StaticString(Value.QString()));
}

template <class T>
void PipboyPrimitiveValue<T>::SerializeChanges(BSBinarySerializer &arSerializer, bool abFullSerialize) {
    PipboyValue::SerializeChanges(arSerializer, abFullSerialize);
    Serialize(arSerializer);
}

template <class T>
void PipboyPrimitiveValue<T>::Serialize(BSBinarySerializer &arSerializer) const {
    arSerializer.Serialize(Value);
}

template <>
inline void PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::Serialize(BSBinarySerializer &arSerializer) const {
    SerialiseString(arSerializer);
}

template <>
inline void PipboyPrimitiveValue<BSFixedString>::Serialize(BSBinarySerializer &arSerializer) const {
    SerialiseString(arSerializer);
}

template <>
inline void PipboyPrimitiveValue<BSFixedStringCS>::Serialize(BSBinarySerializer &arSerializer) const {
    SerialiseString(arSerializer);
}

template <>
inline void PipboyPrimitiveValue<BGSLocalizedString>::Serialize(BSBinarySerializer &arSerializer) const {
    SerialiseString(arSerializer);
}

template <class T>
void PipboyPrimitiveValue<T>::SerialiseString(BSBinarySerializer &arSerializer) const {
    arSerializer.Serialize(Value.QString(), Value.QLength());
}

template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<bool>::GetType() const { return SDT_BOOL; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<char>::GetType() const { return SDT_INT_8; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<unsigned char>::GetType() const { return SDT_UINT_8; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<int>::GetType() const { return SDT_INT_32; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<unsigned int>::GetType() const { return SDT_UINT_32; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<float>::GetType() const { return SDT_FLOAT; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<BSFixedString>::GetType() const { return SDT_STRING; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<BSFixedStringCS>::GetType() const { return SDT_STRING; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::GetType() const { return SDT_STRING; }
template <> inline PipboyValue::SERIALIZATION_DATA_TYPE PipboyPrimitiveValue<BGSLocalizedString>::GetType() const { return SDT_STRING; }
