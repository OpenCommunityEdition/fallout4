#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { namespace _impl { class JsonBuilder; }}

namespace bnet {

namespace _impl {

class JsonBuilder {
public:
    enum Mode {
        EditingObject,
        EditingArray,
    };
    struct LevelData {
        LevelData(_impl::JsonBuilder::Mode);
        _impl::JsonBuilder::Mode mode;
        bool needSeparator;
    };
    JsonBuilder(const char *);
    JsonBuilder();
    void AddKeyValue(const char *, const _impl::JsonBuilder &);
    void AddKeyObject(const char *, const char *);
    void ObjectBegin(const char *);
    void ObjectBegin();
    void ObjectEnd();
    void ArrayBegin(const char *);
    void ArrayBegin();
    void Set(const _impl::JsonBuilder &);
    void Push(const _impl::JsonBuilder &);
    void PushObjectBegin();
    void PushArrayBegin();
    void ArrayEnd();
    const char *c_str() const;
    unsigned __int64 size() const;
    void Clear();
private:
    bool IsEmpty() const;
    void AddKey(const char *);
    void AddSeparator();
    bool IsSeparatorNeeded() const;
    void SetSeparatorNeeded();
    _impl::JsonBuilder::Mode GetMode() const;
    static const unsigned __int64 JSON_SIZE;
    static const unsigned __int64 JSON_DEEPNESS;
    _impl::FixedString<4096> m_json;
    _impl::FixedVector<_impl::JsonBuilder::LevelData, 6> m_editionStack;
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
    const char *c_str() const;
private:
    static void GetJsonChar(const char *, const char *&, unsigned __int64 &);
public:
    static const unsigned __int64 STRING_SIZE;
    _impl::FixedString<1800, true, false> m_str;
};

}  // namespace _detail

}  // namespace _impl

}  // namespace bnet
