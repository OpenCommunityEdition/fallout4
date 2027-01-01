#pragma once

namespace bnet { namespace _impl { class IPool; class PooledBuffer; }}

namespace bnet {

namespace _impl {

class PooledBuffer {
    PooledBuffer(const _impl::PooledBuffer &);
public:
    PooledBuffer(_impl::PooledBuffer &&);
    PooledBuffer(_impl::IPool *);
    ~PooledBuffer();
private:
    _impl::PooledBuffer &operator=(const _impl::PooledBuffer &);
public:
    _impl::PooledBuffer &operator=(_impl::PooledBuffer &&);
    unsigned char *get() const { return m_buffer; }
    unsigned __int64 size() const;
    void resize(unsigned __int64);
    void invalidate();
private:
    void clear();
    _impl::IPool *m_pool;
    unsigned char *m_buffer;
    unsigned __int64 m_size;
    unsigned __int64 m_allocatedSize;
    bool m_usingPool;
};

}  // namespace _impl

}  // namespace bnet
