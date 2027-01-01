#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class ElementNode; }
namespace bnet { namespace JSON { struct String; }}
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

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
        typedef bnet::_impl::FixedVector<bnet::JSON::Query::Node, 8, 1, bnet::_impl::StdAllocator<bnet::JSON::Query::Node> > ChildVector;
        typedef const bnet::_impl::FixedVector<bnet::JSON::Query::Node, 8, 1, bnet::_impl::StdAllocator<bnet::JSON::Query::Node> > & ChildRange;
        typedef bnet::JSON::Query::Node::Tag<bnet::JSON::Array<int> > ?$Tag@U?$Array@H@JSON@bnet@@;
        typedef bnet::JSON::Query::Node::Tag<bnet::JSON::Array<double> > ?$Tag@U?$Array@N@JSON@bnet@@;
        typedef bnet::JSON::Query::Node::Tag<bnet::JSON::Array<bool> > ?$Tag@U?$Array@_N@JSON@bnet@@;
        typedef bnet::JSON::Query::Node::Tag<bnet::JSON::Array<bnet::JSON::String> > ?$Tag@U?$Array@UString@JSON@bnet@@@JSON@bnet@@;
        typedef bnet::JSON::Query::Node::Tag<bnet::JSON::String> ?$Tag@UString@JSON@bnet@@;
        typedef bnet::JSON::Query::Node::Tag<int> ?$Tag@H;
        typedef bnet::JSON::Query::Node::Tag<double> ?$Tag@N;
        typedef bnet::JSON::Query::Node::Tag<bool> ?$Tag@_N;
    private:
        Node(const bnet::JSON::Query::Node &);
        Node(bnet::UniquePtr<bnet::JSON::Query::Node::pImpl>);
    public:
        Node(bnet::JSON::Query::Node &&);
        Node();
    private:
        bnet::JSON::Query::Node & operator=(const bnet::JSON::Query::Node &);
    public:
        bnet::JSON::Query::Node & operator=(bnet::JSON::Query::Node &&);
        const bnet::ElementNode & GetElementNode() const;
        bnet::JSON::String GetKey() const;
        bnet::JSON::Query::Node::Type GetType(const char *) const;
        bnet::JSON::Query::Node::Type GetType() const;
    private:
        bool GetValue(const char *, bnet::JSON::Query::Node::Tag<bool>) const;
        double GetValue(const char *, bnet::JSON::Query::Node::Tag<double>) const;
        int GetValue(const char *, bnet::JSON::Query::Node::Tag<int>) const;
        bnet::JSON::String GetValue(const char *, bnet::JSON::Query::Node::Tag<bnet::JSON::String>) const;
        bnet::JSON::Array<bnet::JSON::String> GetValue(const char *, bnet::JSON::Query::Node::Tag<bnet::JSON::Array<bnet::JSON::String> >) const;
        bnet::JSON::Array<bool> GetValue(const char *, bnet::JSON::Query::Node::Tag<bnet::JSON::Array<bool> >) const;
        bnet::JSON::Array<double> GetValue(const char *, bnet::JSON::Query::Node::Tag<bnet::JSON::Array<double> >) const;
        bnet::JSON::Array<int> GetValue(const char *, bnet::JSON::Query::Node::Tag<bnet::JSON::Array<int> >) const;
    public:
        const bnet::_impl::FixedVector<bnet::JSON::Query::Node, 8, 1, bnet::_impl::StdAllocator<bnet::JSON::Query::Node> > & GetChildren() const;
        bnet::JSON::Query::Error GetNodeError(const char *, bnet::JSON::Query::Node *) const;
        bnet::JSON::Query::Node GetNode(const char *) const;
        bnet::JSON::Query::Error GetNodeArrayError(const char *, bnet::JSON::Array<bnet::JSON::Query::Node> *) const;
        bnet::JSON::Array<bnet::JSON::Query::Node> GetNodeArray(const char *) const;
    private:
        bnet::JSON::Query::Error GetError(const char *, bool *) const;
        bnet::JSON::Query::Error GetError(const char *, double *) const;
        bnet::JSON::Query::Error GetError(const char *, int *) const;
        bnet::JSON::Query::Error GetError(const char *, bnet::JSON::String *) const;
        bnet::JSON::Query::Error GetError(const char *, bnet::JSON::Array<bnet::JSON::String> *) const;
        bnet::JSON::Query::Error GetError(const char *, bnet::JSON::Array<bool> *) const;
        bnet::JSON::Query::Error GetError(const char *, bnet::JSON::Array<double> *) const;
        bnet::JSON::Query::Error GetError(const char *, bnet::JSON::Array<int> *) const;
        bnet::UniquePtr<bnet::JSON::Query::Node::pImpl> m_pImpl;  // 0x0
    };
    Query(const char *, unsigned __int64);
    Query(const char *);
    const bnet::JSON::Query::Node & GetRoot() const;
private:
    bnet::UniquePtr<bnet::JSON::Query::pImpl> m_pImpl;  // 0x0
};

struct String {
    typedef const char value_type;
    typedef unsigned __int64 size_type;
    typedef const char & reference;
    typedef char & const_reference;
    typedef char * iterator;
    typedef const char * const_iterator;
private:
    String(bnet::UniquePtr<bnet::JSON::String::pImpl>);
public:
    String(bnet::JSON::String &&);
    String(const bnet::JSON::String &);
    String();
    bnet::JSON::String & operator=(bnet::JSON::String &&);
    bnet::JSON::String & operator=(const bnet::JSON::String &);
    const char * begin() const;
    const char * data() const;
    const char * end() const;
    unsigned __int64 size() const;
    bnet::_impl::FixedString<2048, 1, 1, bnet::_impl::StdAllocator<char> > ToString() const;
private:
    void SetPimpl(bnet::UniquePtr<bnet::JSON::String::pImpl>);
    bnet::UniquePtr<bnet::JSON::String::pImpl> m_pImpl;  // 0x0
};

}  // namespace JSON

}  // namespace bnet
