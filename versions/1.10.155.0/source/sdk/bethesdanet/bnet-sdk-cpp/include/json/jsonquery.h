#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class ElementNode; }
namespace bnet { namespace JSON { struct String; template <class T> struct Array; }}

namespace bnet {

namespace JSON {

class Query {
public:
    enum Error {
        Ok,
        ParseError,
        BadQuery,
        NotFound,
        NodeEmpty,
        NodeNull,
        WrongType,
        InvalidNode,
        Unkown,
    };
    struct Node {
        enum Type {
            ErrorType,
            Object,
            Array,
            String,
            Integer,
            Double,
            Bool,
            Null,
        };
        typedef _impl::FixedVector<Node, 8> ChildVector;
        typedef const _impl::FixedVector<Node, 8> &ChildRange;

        // Chooses the overload of GetValue for a type.
        template <class T>
        struct Tag {
        };

    private:
        class pImpl;

        Node(const Node &);
        Node(UniquePtr<pImpl>);
    public:
        Node(Node &&);
        Node();
    private:
        Node &operator=(const Node &);
    public:
        Node &operator=(Node &&);
        const ElementNode &GetElementNode() const;
        JSON::String GetKey() const;
        Type GetType(const char *) const;
        Type GetType() const;
    private:
        bool GetValue(const char *, Tag<bool>) const;
        double GetValue(const char *, Tag<double>) const;
        int GetValue(const char *, Tag<int>) const;
        JSON::String GetValue(const char *, Tag<JSON::String>) const;
        JSON::Array<JSON::String> GetValue(const char *, Tag<JSON::Array<JSON::String> >) const;
        JSON::Array<bool> GetValue(const char *, Tag<JSON::Array<bool> >) const;
        JSON::Array<double> GetValue(const char *, Tag<JSON::Array<double> >) const;
        JSON::Array<int> GetValue(const char *, Tag<JSON::Array<int> >) const;
    public:
        const _impl::FixedVector<Node, 8> &GetChildren() const;
        Error GetNodeError(const char *, Node *) const;
        Node GetNode(const char *) const;
        Error GetNodeArrayError(const char *, JSON::Array<Node> *) const;
        JSON::Array<Node> GetNodeArray(const char *) const;
    private:
        Error GetError(const char *, bool *) const;
        Error GetError(const char *, double *) const;
        Error GetError(const char *, int *) const;
        Error GetError(const char *, JSON::String *) const;
        Error GetError(const char *, JSON::Array<JSON::String> *) const;
        Error GetError(const char *, JSON::Array<bool> *) const;
        Error GetError(const char *, JSON::Array<double> *) const;
        Error GetError(const char *, JSON::Array<int> *) const;
        UniquePtr<pImpl> m_pImpl;
    };
    Query(const char *, unsigned __int64);
    Query(const char *);
    const Node &GetRoot() const;
private:
    class pImpl;

    UniquePtr<pImpl> m_pImpl;
};

struct String {
    typedef const char value_type;
    typedef unsigned __int64 size_type;
    typedef const char &reference;
    typedef char &const_reference;
    typedef char *iterator;
    typedef const char *const_iterator;
private:
    class pImpl;

    String(UniquePtr<pImpl>);
public:
    String(JSON::String &&);
    String(const JSON::String &);
    String();
    JSON::String &operator=(JSON::String &&);
    JSON::String &operator=(const JSON::String &);
    const char *begin() const;
    const char *data() const;
    const char *end() const;
    unsigned __int64 size() const;
    _impl::FixedString<2048> ToString() const;
private:
    void SetPimpl(UniquePtr<pImpl>);
    UniquePtr<pImpl> m_pImpl;
};

}  // namespace JSON

}  // namespace bnet
