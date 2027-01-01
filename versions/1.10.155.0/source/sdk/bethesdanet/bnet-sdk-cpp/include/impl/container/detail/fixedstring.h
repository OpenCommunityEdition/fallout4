#pragma once
#include <stdarg.h>
#include <string.h>
#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/util/stringutil.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/logger/logger.h"

namespace bnet {

namespace _impl {

namespace _detail {

template <class T>
struct FixedStringUtility {
    static int vFormat(T *buffer, unsigned __int64 size, const T *format, va_list args);
};

// A string in a buffer of Size characters. With Overflow a longer string moves to memory of its own, without it it is cut off, which
// Warn reports to the log.
template <class T, int Size, int Overflow, int Warn, class Allocator>
class FixedString {
public:
    // Stands for the memory of its own in a string that cannot have any.
    class FakeVector {
    public:
        T *data() { return nullptr; }
        const T *data() const { return nullptr; }
        bool empty() const { return true; }
        void clear() {}
        void resize(unsigned __int64, T val = T()) {}
        void reserve(unsigned __int64) {}
        unsigned __int64 capacity() const { return 0; }
        T &operator[](unsigned __int64) { return *data(); }
        T operator[](unsigned __int64) const { return T(); }
    };

    typedef T value_type;
    typedef typename std::conditional<Overflow, std::vector<T, Allocator>, FakeVector>::type DynamicBufferT;

    static const unsigned __int64 CAPACITY = Size - 1;

    FixedString() {
        Reset();
    }

    FixedString(const T *other) {
        Reset();
        Append(other);
    }

    FixedString(const T *other, unsigned __int64 count) {
        Reset();
        Append(other, count);
    }

    FixedString(const FixedString &other) {
        Reset();
        Append(other.c_str(), other.size());
    }

    FixedString(FixedString &&other) {
        Reset();
        Move(other);
    }

    FixedString &append(const T *other) {
        Append(other);
        return *this;
    }

    FixedString &append(const T *other, unsigned __int64 count) {
        Append(other, count);
        return *this;
    }

    FixedString &operator=(const T *other) {
        Reset();
        Append(other);
        return *this;
    }

    FixedString &operator=(const FixedString &other) {
        if (this != &other) {
            Reset();
            Append(other.c_str(), other.size());
        }
        return *this;
    }

    FixedString &operator=(FixedString &&other) {
        Reset();
        Move(other);
        return *this;
    }

    FixedString &operator+=(const T *other) {
        Append(other);
        return *this;
    }

    FixedString &operator+=(const FixedString &other) {
        Append(other.c_str(), other.size());
        return *this;
    }

    bool operator==(const T *other) const { return Compare(other) == 0; }
    bool operator==(const FixedString &other) const { return Compare(other) == 0; }
    bool operator!=(const T *other) const { return Compare(other) != 0; }
    bool operator!=(const FixedString &other) const { return Compare(other) != 0; }
    bool operator<(const T *other) const { return Compare(other) < 0; }
    bool operator<(const FixedString &other) const { return Compare(other) < 0; }
    bool operator>(const T *other) const { return Compare(other) > 0; }
    bool operator>(const FixedString &other) const { return Compare(other) > 0; }
    bool operator<=(const T *other) const { return Compare(other) <= 0; }
    bool operator<=(const FixedString &other) const { return Compare(other) <= 0; }
    bool operator>=(const T *other) const { return Compare(other) >= 0; }
    bool operator>=(const FixedString &other) const { return Compare(other) >= 0; }

    const T *c_str() const {
        return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer;
    }

    unsigned __int64 size() const { return m_length; }
    unsigned __int64 length() const { return m_length; }

    unsigned __int64 capacity() const {
        return IsUsingDynamicBuffer() ? m_dynamicBuffer.capacity() - 1 : CAPACITY;
    }

    FixedString &format(const T *format, ...);
    int vFormat(const T *format, va_list args);
    void resize(unsigned __int64 n);
    void reserve(unsigned __int64 n);

    void clear() {
        Reset();
    }

    const T *data() const { return c_str(); }

    T *data() {
        return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer;
    }

protected:
    void Reset() {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Move(FixedString &other) {
        if (other.IsUsingDynamicBuffer()) {
            m_dynamicBuffer = std::move(other.m_dynamicBuffer);
            m_length = other.m_length;
        } else {
            Append(other.m_buffer, other.m_length);
        }
        other.Reset();
    }

    bool IsUsingDynamicBuffer() const {
        return m_dynamicBuffer.capacity() > 0;
    }

    void Append(const T *pSrc) {
        if (!pSrc) {
            Assert(false, "Appending FixedString with nullptr");
            return;
        }
        Append(pSrc, StringUtil::CodePointLength(pSrc));
    }

    void Append(const T *pSrc, unsigned __int64 count) {
        if (pSrc) {
            if (count == 0)
                return;
            const unsigned __int64 newLength = m_length + count;
            const bool wasDynamic = IsUsingDynamicBuffer();
            if (IsOverflowEnabled() && (wasDynamic || newLength > capacity())) {
                m_dynamicBuffer.resize(newLength + 1);
                if (!wasDynamic) {
                    if (Warn)
                        Assert(false, "FixedString size exceeded original capacity, memory will be allocated");
                    memcpy(m_dynamicBuffer.data(), m_buffer, (m_length + 1) * sizeof(T));
                    m_buffer[0] = 0;
                }
                memcpy(m_dynamicBuffer.data() + m_length, pSrc, count * sizeof(T));
                m_dynamicBuffer[newLength] = 0;
                m_length = newLength;
            } else {
                if (Warn)
                    Assert(capacity() >= newLength, "Source is bigger than available space on buffer");
                const unsigned __int64 copied = std::min(capacity() - m_length, count);
                memcpy(m_buffer + m_length, pSrc, copied * sizeof(T));
                m_length += copied;
                m_buffer[m_length] = 0;
            }
        } else {
            Assert(count == 0, "Appending FixedString with nullptr");
        }
    }

    void Assert(bool condition, const char *msg) {
        if (!condition)
            BNET_LOG(BdkMemoryLogT, LoggerSeverity::Warning,
                     "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", msg);
    }

    int Compare(const T *other) const;
    int Compare(const FixedString &other) const;

    static bool IsOverflowEnabled() { return Overflow; }

    DynamicBufferT m_dynamicBuffer;
    unsigned __int64 m_length;
    T m_buffer[Size];
};

}  // namespace _detail

}  // namespace _impl

}  // namespace bnet
