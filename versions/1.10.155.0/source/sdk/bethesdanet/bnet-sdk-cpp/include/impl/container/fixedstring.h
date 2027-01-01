#pragma once
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"

namespace bnet {

namespace _impl {

// A FixedString of char that also takes wide strings, as UTF-8.
template <int Size, int Overflow = true, int Warn = true, class Allocator = StdAllocator<char> >
class FixedString : public _detail::FixedString<char, Size, Overflow, Warn, Allocator> {
public:
    typedef _detail::FixedString<char, Size, Overflow, Warn, Allocator> Base;

    FixedString() {}
    FixedString(const char *ptr) : Base(ptr) {}
    FixedString(const char *ptr, unsigned __int64 count) : Base(ptr, count) {}
    FixedString(const FixedString &other) : Base(other) {}
    FixedString(FixedString &&other) : Base(std::move(other)) {}
    FixedString(const wchar_t *ptr);
    FixedString(const wchar_t *ptr, unsigned __int64 count);

    FixedString &operator=(const char *ptr) {
        Base::operator=(ptr);
        return *this;
    }

    FixedString &operator=(const FixedString &other) {
        Base::operator=(other);
        return *this;
    }

    FixedString &operator=(FixedString &&other) {
        Base::operator=(std::move(other));
        return *this;
    }

    FixedString &operator=(const wchar_t *ptr);

    void Set(const char *other) { *this = other; }

    void Set(const char *other, unsigned __int64 count) {
        this->Reset();
        this->append(other, count);
    }

    void Set(const wchar_t *other);
    void Set(const wchar_t *other, unsigned __int64 count);
};

// A FixedString of wchar_t that also takes UTF-8.
template <int Size, int Overflow = true, int Warn = true, class Allocator = StdAllocator<wchar_t> >
class FixedWString : public _detail::FixedString<wchar_t, Size, Overflow, Warn, Allocator> {
public:
    typedef _detail::FixedString<wchar_t, Size, Overflow, Warn, Allocator> Base;

    FixedWString() {}
    FixedWString(const char *ptr) { Set(ptr); }
    FixedWString(const FixedWString &other) : Base(other) {}
    FixedWString(FixedWString &&other) : Base(std::move(other)) {}

    FixedWString &operator=(const char *ptr) {
        Set(ptr);
        return *this;
    }

    void Set(const char *other, unsigned __int64 count) {
        this->Reset();
        if (count > 0) {
            const _impl::FixedString<Size, Overflow, Warn> copyStr(other, count);
            const unsigned __int64 charCount = StringUtil::CharToWChar(nullptr, 0, copyStr.c_str(), count);
            if (charCount == static_cast<unsigned __int64>(-1)) {
                BNET_LOG_DUMP(BdkMemoryLogT, LoggerSeverity::Error, "FixedString Error: StringUtil::CharToWChar() count failed",
                              "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", copyStr.c_str());
            } else {
                this->resize(charCount);
                const unsigned __int64 converted = StringUtil::CharToWChar(this->data(), charCount + 1, copyStr.c_str(), count);
                if (converted == static_cast<unsigned __int64>(-1))
                    BNET_LOG_DUMP(BdkMemoryLogT, LoggerSeverity::Error, "FixedString Error: StringUtil::CharToWChar() failed",
                                  "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", copyStr.c_str());
            }
        }
    }

    void Set(const char *other) {
        const unsigned __int64 strSize = StringUtil::CodePointLength(other) + 1;
        Set(other, strSize);
    }
};

}  // namespace _impl

}  // namespace bnet
