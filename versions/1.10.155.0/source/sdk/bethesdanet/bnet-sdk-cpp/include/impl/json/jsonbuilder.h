#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { namespace _impl { class JsonBuilder; template <class T> class StdAllocator; }}

namespace bnet {

namespace _impl {

class JsonBuilder {
public:
    enum Mode {
        EditingObject,
        EditingArray,
    };
    struct LevelData {
        LevelData(bnet::_impl::JsonBuilder::Mode);
        bnet::_impl::JsonBuilder::Mode mode;  // 0x0
        bool needSeparator;  // 0x4
    };
    JsonBuilder(const char *);
    JsonBuilder();
    void AddKeyValue(const char *, const bnet::_impl::JsonBuilder &);
    void AddKeyObject(const char *, const char *);
    void ObjectBegin(const char *);
    void ObjectBegin();
    void ObjectEnd();
    void ArrayBegin(const char *);
    void ArrayBegin();
    void Set(const bnet::_impl::JsonBuilder &);
    void Push(const bnet::_impl::JsonBuilder &);
    void PushObjectBegin();
    void PushArrayBegin();
    void ArrayEnd();
    const char * c_str() const;
    unsigned __int64 size() const;
    void Clear();
private:
    bool IsEmpty() const;
    void AddKey(const char *);
    void AddSeparator();
    bool IsSeparatorNeeded() const;
    void SetSeparatorNeeded();
    bnet::_impl::JsonBuilder::Mode GetMode() const;
    static const unsigned __int64 JSON_SIZE;
    static const unsigned __int64 JSON_DEEPNESS;
    bnet::_impl::FixedString<4096, 1, 1, bnet::_impl::StdAllocator<char> > m_json;  // 0x0
    bnet::_impl::FixedVector<bnet::_impl::JsonBuilder::LevelData, 6, 1, bnet::_impl::StdAllocator<bnet::_impl::JsonBuilder::LevelData> > m_editionStack;  // 0x1020
};

namespace _detail {

class ToValue {
public:
    ToValue(__int64);
    ToValue(long);
    ToValue(int);
    ToValue(unsigned __int64);
    ToValue(unsigned long);
    ToValue(unsigned int);
    ToValue(bool);
    ToValue(double);
    ToValue(float);
    ToValue(const char *);
    ToValue(void *);
    const char * c_str() const;
private:
    static void GetJsonChar(const char *, const char *&, unsigned __int64 &);
public:
    static const unsigned __int64 STRING_SIZE;
    bnet::_impl::FixedString<1800, 1, 0, bnet::_impl::StdAllocator<char> > m_str;  // 0x0
};

}  // namespace _detail

}  // namespace _impl

}  // namespace bnet
