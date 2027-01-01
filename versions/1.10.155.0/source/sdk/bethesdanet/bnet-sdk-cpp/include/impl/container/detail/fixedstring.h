#pragma once

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}
namespace bnet { namespace _impl { namespace _detail { template <class T, int U, int V, int W, class X> class FixedString; }}}

namespace bnet {

namespace _impl {

namespace _detail {

template <class T>
struct FixedStringUtility {
    static int vFormat(T *, unsigned __int64, const T *, char *);
};

template <class T, int U, int V, int W, class X>
class FixedString {
public:
    class FakeVector {
    public:
        const char * data() const;
        char * data();
        bool empty() const;
        void clear();
        void resize(unsigned __int64, char);
        void reserve(unsigned __int64);
        unsigned __int64 capacity() const;
        char & operator[](unsigned __int64);
        char operator[](unsigned __int64) const;
    };
    typedef char value_type;
    // TODO typedef DEPENDENT DynamicBufferT
    FixedString(bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > && other);
    FixedString(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & other);
    FixedString(const char * other, unsigned __int64 count);
    FixedString(const char * other);
    FixedString();
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & append(const char * other, unsigned __int64 count);
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & append(const char *);
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & operator=(bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > && other);
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & operator=(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & other);
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & operator=(const char * other);
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & operator+=(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & other);
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & operator+=(const char * other);
    bool operator==(const char *) const;
    bool operator==(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    bool operator!=(const char *) const;
    bool operator!=(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    bool operator<(const char *) const;
    bool operator<(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    bool operator>(const char *) const;
    bool operator>(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    bool operator<=(const char *) const;
    bool operator<=(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    bool operator>=(const char *) const;
    bool operator>=(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    const char * c_str() const;
    unsigned __int64 size() const;
    unsigned __int64 length() const;
    unsigned __int64 capacity() const;
    bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > & format(const char *, ...);
    int vFormat(const char *, char *);
    void resize(unsigned __int64 n);
    void clear();
    void reserve(unsigned __int64);
    const char * data() const;
    char * data();
protected:
    void Reset();
private:
    void Append(const char * pSrc, unsigned __int64 count);
    void Append(const char * pSrc);
    bool IsUsingDynamicBuffer() const;
    void Assert(bool condition, const char * msg);
    int Compare(const char *) const;
    int Compare(const bnet::_impl::_detail::FixedString<char, U, V, W, bnet::_impl::StdAllocator<char> > &) const;
    static bool IsOverflowEnabled();
public:
    static const unsigned __int64 CAPACITY;
    // TODO m_dynamicBuffer: its type differs between instantiations, such as std::vector<char, bnet::_impl::StdAllocator<char> >
private:
    unsigned __int64 m_length;
    char m_buffer[U];
};

}  // namespace _detail

}  // namespace _impl

}  // namespace bnet
