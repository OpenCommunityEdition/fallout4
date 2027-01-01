#pragma once

namespace bnet { namespace _impl { class IPool; class PooledBuffer; }}

namespace bnet {

namespace _impl {

class PooledBuffer {
    PooledBuffer(const bnet::_impl::PooledBuffer &);
public:
    PooledBuffer(bnet::_impl::PooledBuffer &&);
    PooledBuffer(bnet::_impl::IPool *);
    ~PooledBuffer();
private:
    bnet::_impl::PooledBuffer & operator=(const bnet::_impl::PooledBuffer &);
public:
    bnet::_impl::PooledBuffer & operator=(bnet::_impl::PooledBuffer &&);
    unsigned char * get() const;
    unsigned __int64 size() const;
    void resize(unsigned __int64);
    void invalidate();
private:
    void clear();
    bnet::_impl::IPool * m_pool;  // 0x0
    unsigned char * m_buffer;  // 0x8
    unsigned __int64 m_size;  // 0x10
    unsigned __int64 m_allocatedSize;  // 0x18
    bool m_usingPool;  // 0x20
};

}  // namespace _impl

}  // namespace bnet
