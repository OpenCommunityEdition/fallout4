#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/json/jsonbuilder.h"

namespace bnet { namespace JSON { class Serializer; }}

namespace bnet {

namespace JSON {

class Serializer {
public:
    template <class T>
    class implObject {
        // TODO implObject: DEPENDENT implObject(const bnet::JSON::Serializer::implObject<T> &)
        // TODO implObject: DEPENDENT implObject(T &, bnet::_impl::JsonBuilder &)
        // TODO implObject: DEPENDENT implObject(bnet::JSON::Serializer::implObject<T> &&)
    public:
        const T & End();
        const T & EndObject();
    private:
        bnet::JSON::Serializer::implObject<T> & operator=(const bnet::JSON::Serializer::implObject<T> &);
        // TODO m_ended: its type differs between instantiations, such as bool
    protected:
        T & m_parent;
        bnet::_impl::JsonBuilder & m_builder;
    };
    typedef bnet::JSON::Serializer::Object<bnet::JSON::Serializer> ?$Object@VSerializer@JSON@bnet@@;
    typedef bnet::JSON::Serializer::implObject<bnet::JSON::Serializer> ?$implObject@VSerializer@JSON@bnet@@;
    Serializer();
    bnet::JSON::Serializer::Object<bnet::JSON::Serializer> Start();
    const char * c_str() const;
private:
    bnet::_impl::JsonBuilder m_builder;  // 0x0
};

}  // namespace JSON

}  // namespace bnet
