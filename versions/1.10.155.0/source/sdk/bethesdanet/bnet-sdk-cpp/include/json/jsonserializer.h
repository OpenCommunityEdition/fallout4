#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/json/jsonbuilder.h"

namespace bnet {

namespace JSON {

class Serializer {
public:
    // An object that is being written. Parent is what it is in, and where End goes back to.
    template <class Parent>
    class implObject {
    public:
        implObject(Parent &parent, _impl::JsonBuilder &builder);
        implObject(const implObject &other);
        implObject(implObject &&other);

        const Parent &End();
        const Parent &EndObject();

    private:
        implObject &operator=(const implObject &other);

        bool m_ended;

    protected:
        Parent &m_parent;
        _impl::JsonBuilder &m_builder;
    };

    template <class Parent>
    class Object : public implObject<Parent> {
    public:
        Object(Parent &parent, _impl::JsonBuilder &builder);
    };

    Serializer();

    Object<Serializer> Start();
    const char *c_str() const;

private:
    _impl::JsonBuilder m_builder;
};

}  // namespace JSON

}  // namespace bnet
