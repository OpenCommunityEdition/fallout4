#pragma once
#include <type_traits>
#include <utility>
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/customdata/customdatatype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/customdata/impl/customdatavalue.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/uniqueptrfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

#undef BNET_FILE
#define BNET_FILE "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\CustomData/CustomDataValue.h"

namespace bnet {

namespace CustomData {

namespace Constant {

extern const char *const DEFAULT_VALUE_STRING;

}  // namespace Constant

class Value {
public:
    typedef bnet::_impl::FixedString<16, true, false> StringT;
    virtual ~Value() {}
    virtual UniquePtr<Value> Clone() const = 0;
protected:
    virtual Value *Clone(unsigned char *, unsigned __int64) const = 0;
public:
    virtual UniquePtr<Value> MakePtr() = 0;
    virtual bnet::_impl::FixedString<16, true, false> ToString() const = 0;
protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const = 0;
    Value(Value &&other) : m_type(other.m_type) {}
    Value(const Value &other) : m_type(other.m_type) {}
public:
    Value(ValueType type);
protected:
    Value &operator=(Value &&);
    Value &operator=(const Value &);
public:
    ValueType GetType() const { return m_type; }
protected:
    static unsigned __int64 GetValueRequiredPlacementBufferSize(const Value &);
    static Value *CloneValue(const Value &, unsigned char *, unsigned __int64);
private:
    ValueType m_type;
};

template <int Type>
class ElementalValue : public Value {
public:
    typedef Value Base;
    typedef typename _impl::TypeFromValueType<Type>::type ValueTypeT;

    static const ValueType VALUE_TYPE = static_cast<ValueType>(Type);

    ElementalValue() : Base(VALUE_TYPE), m_value() {}
    ElementalValue(ValueTypeT value) : Base(VALUE_TYPE), m_value(value) {}
    ElementalValue(const ElementalValue &other) : Base(other), m_value(other.m_value) {}

    ValueTypeT GetValue() const { return m_value; }
    void SetValue(ValueTypeT value) { m_value = value; }

    virtual UniquePtr<Value> Clone() const {
        return bnet::_impl::UniquePtrFactory::Create(bnet::_impl::Memory::New<ElementalValue>(*this));
    }

    virtual UniquePtr<Value> MakePtr() {
        return bnet::_impl::UniquePtrFactory::Create(bnet::_impl::Memory::New<ElementalValue>(std::move(*this)));
    }

    virtual StringT ToString() const { return Base::ToString(); }

protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const { return sizeof(ElementalValue); }

    virtual Value *Clone(unsigned char *buffer, unsigned __int64 bufferSize) const {
        BNET_ASSERT(131, bufferSize >= GetRequiredPlacementBufferSize(), "Buffer too small for placement");
        return bnet::_impl::Memory::PlacementNew<ElementalValue>(buffer, *this);
    }

private:
    ValueTypeT m_value;
};

template <int Type>
class NumericValue : public ElementalValue<Type> {
public:
    typedef ElementalValue<Type> Base;

    NumericValue() {}
    NumericValue(typename Base::ValueTypeT value) : Base(value) {}
    NumericValue(const NumericValue &other) : Base(other) {}

    virtual UniquePtr<Value> Clone() const {
        return bnet::_impl::UniquePtrFactory::Create(bnet::_impl::Memory::New<NumericValue>(*this));
    }

    virtual UniquePtr<Value> MakePtr() {
        return bnet::_impl::UniquePtrFactory::Create(bnet::_impl::Memory::New<NumericValue>(std::move(*this)));
    }

protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const { return sizeof(NumericValue); }

    virtual Value *Clone(unsigned char *buffer, unsigned __int64 bufferSize) const {
        BNET_ASSERT(180, bufferSize >= GetRequiredPlacementBufferSize(), "Buffer too small for placement");
        return bnet::_impl::Memory::PlacementNew<NumericValue>(buffer, *this);
    }
};

class StringValue : public Value {
public:
    typedef Value Base;
    virtual const char *GetValue() const = 0;
    virtual void SetValue(const char *, unsigned __int64) = 0;
    StringValue();

    virtual StringT ToString() const { return StringT(GetValue()); }

    static const ValueType VALUE_TYPE;
};

template <int Size>
class FixedStringValue : public StringValue {
public:
    typedef StringValue Base;

    FixedStringValue(const char *value = Constant::DEFAULT_VALUE_STRING) : m_value(value) {}
    FixedStringValue(const FixedStringValue &other) : Base(other), m_value(other.m_value) {}
    FixedStringValue(FixedStringValue &&other) : Base(std::move(other)), m_value(std::move(other.m_value)) {}

    virtual const char *GetValue() const { return m_value.c_str(); }
    virtual void SetValue(const char *value, unsigned __int64 count) { m_value.Set(value, count); }

    virtual UniquePtr<Value> Clone() const {
        return bnet::_impl::UniquePtrFactory::Create(bnet::_impl::Memory::New<FixedStringValue>(*this));
    }

    virtual UniquePtr<Value> MakePtr() {
        return bnet::_impl::UniquePtrFactory::Create(bnet::_impl::Memory::New<FixedStringValue>(std::move(*this)));
    }

protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const { return sizeof(FixedStringValue); }

    virtual Value *Clone(unsigned char *buffer, unsigned __int64 bufferSize) const {
        BNET_ASSERT(257, bufferSize >= GetRequiredPlacementBufferSize(), "Buffer too small for placement");
        return bnet::_impl::Memory::PlacementNew<FixedStringValue>(buffer, *this);
    }

private:
    bnet::_impl::FixedString<Size> m_value;
};

class BinaryValue : public Value {
public:
    typedef Value Base;
    typedef bnet::_impl::FixedVector<unsigned char, 128> BufferT;
    BinaryValue(BinaryValue &&);
    BinaryValue(const BinaryValue &);
    BinaryValue();
    const bnet::_impl::FixedVector<unsigned char, 128> &GetBuffer() const;
    bnet::_impl::FixedVector<unsigned char, 128> &GetBuffer();
protected:
    virtual Value *Clone(unsigned char *, unsigned __int64) const;
public:
    virtual UniquePtr<Value> Clone() const;
    virtual UniquePtr<Value> MakePtr();
    virtual bnet::_impl::FixedString<16, true, false> ToString() const;
protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const;
public:
    static const ValueType VALUE_TYPE;
private:
    bnet::_impl::FixedVector<unsigned char, 128> m_buffer;
};

// The class that holds a value of the type T.
template <class T>
struct ValueTypeFromType {
    typedef NumericValue<_impl::ValueTypeEnumFromType<T>::VALUE_TYPE> type;
};

template <>
struct ValueTypeFromType<bool> {
    typedef ElementalValue<Boolean> type;
};

template <>
struct ValueTypeFromType<const char *> {
    typedef FixedStringValue<128> type;
};

class ObjectValue : public Value {
public:
    class Member {
    public:
        Member(ObjectValue::Member &&);
        Member(const ObjectValue::Member &);
        Member(const char *, const Value &);
        Member(const char *, UniquePtr<Value> &&);
        ObjectValue::Member &operator=(ObjectValue::Member &&);
        ObjectValue::Member &operator=(const ObjectValue::Member &);
        const char *GetKey() const;
        const Value &GetValue() const;
        Value &GetValue();
    private:
        bnet::_impl::FixedString<32> m_key;
        UniquePtr<Value> m_value;
    };
    typedef Value Base;
    typedef bnet::_impl::FixedVector<ObjectValue::Member, 128> MemberArrayT;
    ObjectValue(ObjectValue &&);
    ObjectValue(const ObjectValue &);
    ObjectValue();
    ObjectValue &operator=(ObjectValue &&);
    ObjectValue &operator=(const ObjectValue &);
    const Value *operator[](const char *) const;
    Value *operator[](const char *);
    unsigned __int64 GetMemberCount() const;
    const ObjectValue::Member &GetMember(unsigned __int64) const;
    ObjectValue::Member &GetMember(unsigned __int64);
    Value *Find(const char *);
    const Value *Find(const char *) const;
protected:
    virtual Value *Clone(unsigned char *, unsigned __int64) const;
public:
    virtual UniquePtr<Value> Clone() const;
    UniquePtr<ObjectValue> CloneConcrete() const;
    virtual UniquePtr<Value> MakePtr();
    UniquePtr<ObjectValue> MakeConcretePtr();
    virtual bnet::_impl::FixedString<16, true, false> ToString() const;
    ObjectValue &AddMember(const char *key, UniquePtr<Value> &&value);
    ObjectValue &AddMember(const char *key, Value &&value) { return AddMemberInternal(key, value.MakePtr()); }

    template <class T>
    ObjectValue &AddMember(const char *key);

    ObjectValue &AddMember(const char *key, int value);
    ObjectValue &AddMember(const char *key, const char *value);
protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const;
    static const char *GetNextKeyFromPath(const char *, bnet::_impl::FixedString<32> &);
    static bool CompareKey(const char *, const char *);
private:
    ObjectValue &AddMemberInternal(const char *, const Value &);
    ObjectValue &AddMemberInternal(const char *, UniquePtr<Value> &&);
public:
    static const ValueType VALUE_TYPE;
protected:
    bnet::_impl::FixedVector<ObjectValue::Member, 128> m_members;
};

class ArrayValue : public Value {
public:
    typedef Value Base;
    virtual Value &operator[](unsigned __int64) = 0;
    virtual const Value &operator[](unsigned __int64) const = 0;
    virtual unsigned __int64 size() const = 0;
    ArrayValue(ArrayType);
    virtual ~ArrayValue();
    ArrayType GetArrayType() const;
    virtual bnet::_impl::FixedString<16, true, false> ToString() const;
    static const ValueType VALUE_TYPE;
private:
    ArrayType m_arrayType;
};

class DeterminedArrayValue : public ArrayValue {
public:
    typedef ArrayValue Base;
protected:
    virtual void DoPush(UniquePtr<Value> &&) = 0;
    virtual void DoPush(const Value &) = 0;
public:
    DeterminedArrayValue();
    DeterminedArrayValue &Push(UniquePtr<Value> &&);
    DeterminedArrayValue &Push(Value &&);
private:
    DeterminedArrayValue &PushInternal(UniquePtr<Value> &&);
    DeterminedArrayValue &PushInternal(const Value &);
};

class UndeterminedArrayValue : public ArrayValue {
public:
    typedef ArrayValue Base;
    virtual ValueType GetNodeType() const = 0;
protected:
    virtual void DoPush(UniquePtr<Value> &&) = 0;
    virtual void DoPush(const Value &) = 0;
public:
    UndeterminedArrayValue();
    UndeterminedArrayValue &Push(UniquePtr<Value> &&);
    UndeterminedArrayValue &Push(Value &&);
    BNetError GetError() const;
private:
    UndeterminedArrayValue &PushInternal(const Value &);
    UndeterminedArrayValue &PushInternal(UniquePtr<Value> &&);
    BNetError m_error;
};

namespace detail {

template <class T>
struct ValueHelper {
    typedef ValueTypeFromType<T> impl;
    typedef typename impl::type type;
};

template <class T>
bool ValueTypeCheck(const Value *value) {
    return value && std::remove_pointer<T>::type::VALUE_TYPE == value->GetType();
}

}  // namespace detail

template <class T>
T ValueCast(Value *value) {
    if (!detail::ValueTypeCheck<T>(value))
        return nullptr;
    return static_cast<T>(value);
}

template <class T>
ObjectValue &ObjectValue::AddMember(const char *key) {
    return AddMemberInternal(key, typename detail::ValueHelper<T>::type());
}

}  // namespace CustomData

}  // namespace bnet
