#pragma once

namespace bnet { namespace _impl { class IPool; }}

namespace bnet {

namespace _impl {

class IPool {
public:
    virtual unsigned char * Allocate() = 0;
    virtual void Deallocate(void *) = 0;
    virtual unsigned __int64 GetElementSize() const = 0;
protected:
    virtual ~IPool();
    IPool(const bnet::_impl::IPool &);
    IPool();
    bnet::_impl::IPool & operator=(const bnet::_impl::IPool &);
};

}  // namespace _impl

}  // namespace bnet
