#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/customdata/customdatatype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class UniquePtr; }
namespace bnet { namespace CustomData { class ArrayValue; class BinaryValue; class DeterminedArrayValue; class ObjectValue; class StringValue; class UndeterminedArrayValue; class Value; template <class T> struct ValueTypeFromType; template <int T> class ElementalValue; }}
namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

namespace CustomData {

class Value {
public:
    typedef bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > StringT;
    virtual ~Value();
    virtual bnet::UniquePtr<bnet::CustomData::Value> Clone() const = 0;
protected:
    virtual bnet::CustomData::Value * Clone(unsigned char *, unsigned __int64) const = 0;
public:
    virtual bnet::UniquePtr<bnet::CustomData::Value> MakePtr() = 0;
    virtual bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > ToString() const = 0;
protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const = 0;
    Value(bnet::CustomData::Value && other);
    Value(const bnet::CustomData::Value & other);
public:
    Value(bnet::CustomData::ValueType other);
protected:
    bnet::CustomData::Value & operator=(bnet::CustomData::Value &&);
    bnet::CustomData::Value & operator=(const bnet::CustomData::Value &);
public:
    bnet::CustomData::ValueType GetType() const;
protected:
    static unsigned __int64 GetValueRequiredPlacementBufferSize(const bnet::CustomData::Value &);
    static bnet::CustomData::Value * CloneValue(const bnet::CustomData::Value &, unsigned char *, unsigned __int64);
private:
    bnet::CustomData::ValueType m_type;  // 0x8
};

template <int T>
class ElementalValue : public bnet::CustomData::Value {
public:
    typedef bnet::CustomData::Value Base;
    // TODO typedef DEPENDENT ValueTypeT
    // TODO ElementalValue: DEPENDENT ElementalValue(const bnet::CustomData::ElementalValue<T> &)
    // TODO ElementalValue: DEPENDENT ElementalValue(DEPENDENT)
    // TODO ElementalValue: DEPENDENT ElementalValue()
    // TODO GetValue: DEPENDENT GetValue()
    // TODO SetValue: DEPENDENT SetValue(DEPENDENT)
    // TODO Clone: bnet::CustomData::Value * Clone(DEPENDENT *, DEPENDENT)
    virtual bnet::UniquePtr<bnet::CustomData::Value> Clone() const;
    virtual bnet::UniquePtr<bnet::CustomData::Value> MakePtr();
    // TODO ToString: bnet::_impl::FixedString<DEPENDENT, DEPENDENT, DEPENDENT, bnet::_impl::StdAllocator<DEPENDENT> > ToString()
    // TODO GetRequiredPlacementBufferSize: DEPENDENT GetRequiredPlacementBufferSize()
    static const bnet::CustomData::ValueType VALUE_TYPE;
    // TODO m_value: its type differs between instantiations, such as int
};

template <int T>
class NumericValue : public bnet::CustomData::ElementalValue<T> {
public:
    typedef bnet::CustomData::ElementalValue<T> Base;
    // TODO NumericValue: DEPENDENT NumericValue(const bnet::CustomData::NumericValue<T> &)
    // TODO NumericValue: DEPENDENT NumericValue(DEPENDENT)
    // TODO NumericValue: DEPENDENT NumericValue()
    // TODO Clone: bnet::CustomData::Value * Clone(DEPENDENT *, DEPENDENT)
    virtual bnet::UniquePtr<bnet::CustomData::Value> Clone() const;
    virtual bnet::UniquePtr<bnet::CustomData::Value> MakePtr();
    // TODO GetRequiredPlacementBufferSize: DEPENDENT GetRequiredPlacementBufferSize()
};

class StringValue : public bnet::CustomData::Value {
public:
    typedef bnet::CustomData::Value Base;
    virtual const char * GetValue() const = 0;
    virtual void SetValue(const char *, unsigned __int64) = 0;
    StringValue();
    virtual bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > ToString() const;
    static const bnet::CustomData::ValueType VALUE_TYPE;
};

template <int T>
class FixedStringValue : public bnet::CustomData::StringValue {
public:
    typedef bnet::CustomData::StringValue Base;
    // TODO FixedStringValue: DEPENDENT FixedStringValue(bnet::CustomData::FixedStringValue<T> &&)
    // TODO FixedStringValue: DEPENDENT FixedStringValue(const bnet::CustomData::FixedStringValue<T> &)
    // TODO FixedStringValue: DEPENDENT FixedStringValue(const DEPENDENT *)
    // TODO GetValue: const DEPENDENT * GetValue()
    // TODO SetValue: DEPENDENT SetValue(const DEPENDENT *, DEPENDENT)
    // TODO Clone: bnet::CustomData::Value * Clone(DEPENDENT *, DEPENDENT)
    virtual bnet::UniquePtr<bnet::CustomData::Value> Clone() const;
    virtual bnet::UniquePtr<bnet::CustomData::Value> MakePtr();
    // TODO GetRequiredPlacementBufferSize: DEPENDENT GetRequiredPlacementBufferSize()
    // TODO m_value: its type differs between instantiations, such as ?
};

class BinaryValue : public bnet::CustomData::Value {
public:
    typedef bnet::CustomData::Value Base;
    typedef bnet::_impl::FixedVector<unsigned char, 128, 1, bnet::_impl::StdAllocator<unsigned char> > BufferT;
    BinaryValue(bnet::CustomData::BinaryValue &&);
    BinaryValue(const bnet::CustomData::BinaryValue &);
    BinaryValue();
    const bnet::_impl::FixedVector<unsigned char, 128, 1, bnet::_impl::StdAllocator<unsigned char> > & GetBuffer() const;
    bnet::_impl::FixedVector<unsigned char, 128, 1, bnet::_impl::StdAllocator<unsigned char> > & GetBuffer();
protected:
    virtual bnet::CustomData::Value * Clone(unsigned char *, unsigned __int64) const;
public:
    virtual bnet::UniquePtr<bnet::CustomData::Value> Clone() const;
    virtual bnet::UniquePtr<bnet::CustomData::Value> MakePtr();
    virtual bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > ToString() const;
protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const;
public:
    static const bnet::CustomData::ValueType VALUE_TYPE;
private:
    bnet::_impl::FixedVector<unsigned char, 128, 1, bnet::_impl::StdAllocator<unsigned char> > m_buffer;  // 0x10
};

template <class T>
struct ValueTypeFromType {
    // TODO typedef DEPENDENT type
};

class ObjectValue : public bnet::CustomData::Value {
public:
    class Member {
    public:
        Member(bnet::CustomData::ObjectValue::Member &&);
        Member(const bnet::CustomData::ObjectValue::Member &);
        Member(const char *, const bnet::CustomData::Value &);
        Member(const char *, bnet::UniquePtr<bnet::CustomData::Value> &&);
        bnet::CustomData::ObjectValue::Member & operator=(bnet::CustomData::ObjectValue::Member &&);
        bnet::CustomData::ObjectValue::Member & operator=(const bnet::CustomData::ObjectValue::Member &);
        const char * GetKey() const;
        const bnet::CustomData::Value & GetValue() const;
        bnet::CustomData::Value & GetValue();
    private:
        bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_key;  // 0x0
        bnet::UniquePtr<bnet::CustomData::Value> m_value;  // 0x40
    };
    typedef bnet::CustomData::Value Base;
    typedef bnet::_impl::FixedVector<bnet::CustomData::ObjectValue::Member, 128, 1, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member> > MemberArrayT;
    ObjectValue(bnet::CustomData::ObjectValue &&);
    ObjectValue(const bnet::CustomData::ObjectValue &);
    ObjectValue();
    bnet::CustomData::ObjectValue & operator=(bnet::CustomData::ObjectValue &&);
    bnet::CustomData::ObjectValue & operator=(const bnet::CustomData::ObjectValue &);
    const bnet::CustomData::Value * operator[](const char *) const;
    bnet::CustomData::Value * operator[](const char *);
    unsigned __int64 GetMemberCount() const;
    const bnet::CustomData::ObjectValue::Member & GetMember(unsigned __int64) const;
    bnet::CustomData::ObjectValue::Member & GetMember(unsigned __int64);
    bnet::CustomData::Value * Find(const char *);
    const bnet::CustomData::Value * Find(const char *) const;
protected:
    virtual bnet::CustomData::Value * Clone(unsigned char *, unsigned __int64) const;
public:
    virtual bnet::UniquePtr<bnet::CustomData::Value> Clone() const;
    bnet::UniquePtr<bnet::CustomData::ObjectValue> CloneConcrete() const;
    virtual bnet::UniquePtr<bnet::CustomData::Value> MakePtr();
    bnet::UniquePtr<bnet::CustomData::ObjectValue> MakeConcretePtr();
    virtual bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > ToString() const;
    bnet::CustomData::ObjectValue & AddMember(const char * key, bnet::UniquePtr<bnet::CustomData::Value> && value);
    bnet::CustomData::ObjectValue & AddMember(const char * key, bnet::CustomData::Value && value);
    bnet::CustomData::ObjectValue & AddMember(const char * key, int value);
    bnet::CustomData::ObjectValue & AddMember(const char * key, const char * value);
protected:
    virtual unsigned __int64 GetRequiredPlacementBufferSize() const;
    static const char * GetNextKeyFromPath(const char *, bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > &);
    static bool CompareKey(const char *, const char *);
private:
    bnet::CustomData::ObjectValue & AddMemberInternal(const char *, const bnet::CustomData::Value &);
    bnet::CustomData::ObjectValue & AddMemberInternal(const char *, bnet::UniquePtr<bnet::CustomData::Value> &&);
public:
    static const bnet::CustomData::ValueType VALUE_TYPE;
protected:
    bnet::_impl::FixedVector<bnet::CustomData::ObjectValue::Member, 128, 1, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member> > m_members;  // 0x10
};

class ArrayValue : public bnet::CustomData::Value {
public:
    typedef bnet::CustomData::Value Base;
    virtual bnet::CustomData::Value & operator[](unsigned __int64) = 0;
    virtual const bnet::CustomData::Value & operator[](unsigned __int64) const = 0;
    virtual unsigned __int64 size() const = 0;
    ArrayValue(bnet::CustomData::ArrayType);
    virtual ~ArrayValue();
    bnet::CustomData::ArrayType GetArrayType() const;
    virtual bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > ToString() const;
    static const bnet::CustomData::ValueType VALUE_TYPE;
private:
    bnet::CustomData::ArrayType m_arrayType;  // 0x10
};

class DeterminedArrayValue : public bnet::CustomData::ArrayValue {
public:
    typedef bnet::CustomData::ArrayValue Base;
protected:
    virtual void DoPush(bnet::UniquePtr<bnet::CustomData::Value> &&) = 0;
    virtual void DoPush(const bnet::CustomData::Value &) = 0;
public:
    DeterminedArrayValue();
    bnet::CustomData::DeterminedArrayValue & Push(bnet::UniquePtr<bnet::CustomData::Value> &&);
    bnet::CustomData::DeterminedArrayValue & Push(bnet::CustomData::Value &&);
private:
    bnet::CustomData::DeterminedArrayValue & PushInternal(bnet::UniquePtr<bnet::CustomData::Value> &&);
    bnet::CustomData::DeterminedArrayValue & PushInternal(const bnet::CustomData::Value &);
};

class UndeterminedArrayValue : public bnet::CustomData::ArrayValue {
public:
    typedef bnet::CustomData::ArrayValue Base;
    virtual bnet::CustomData::ValueType GetNodeType() const = 0;
protected:
    virtual void DoPush(bnet::UniquePtr<bnet::CustomData::Value> &&) = 0;
    virtual void DoPush(const bnet::CustomData::Value &) = 0;
public:
    UndeterminedArrayValue();
    bnet::CustomData::UndeterminedArrayValue & Push(bnet::UniquePtr<bnet::CustomData::Value> &&);
    bnet::CustomData::UndeterminedArrayValue & Push(bnet::CustomData::Value &&);
    bnet::BNetError GetError() const;
private:
    bnet::CustomData::UndeterminedArrayValue & PushInternal(const bnet::CustomData::Value &);
    bnet::CustomData::UndeterminedArrayValue & PushInternal(bnet::UniquePtr<bnet::CustomData::Value> &&);
    bnet::BNetError m_error;  // 0x18
};

namespace detail {

template <class T>
struct ValueHelper {
    typedef bnet::CustomData::ValueTypeFromType<T> impl;
    // TODO typedef DEPENDENT type
};

}  // namespace detail

}  // namespace CustomData

}  // namespace bnet
