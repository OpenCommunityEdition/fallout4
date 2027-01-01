#pragma once

inline hkSubString::hkSubString(const char *string) {
    m_start = string;
    m_end = string + hkString::strLen(string);
}

inline hkSubString::hkSubString(const char *start, const char *end) : m_start(start), m_end(end) {}

inline hkSubString::hkSubString(const char *start, int length) : m_start(start), m_end(start + length) {}

inline hkSubString::hkSubString(const hkSubString &other) : m_start(other.m_start), m_end(other.m_end) {}

inline hkSubString::hkSubString() : m_start(0), m_end(0) {}

inline void hkSubString::set(const char *start, const char *end) {
    m_start = start;
    m_end = end;
}

inline void hkSubString::set(const char *start, int length) {
    m_start = start;
    m_end = start + length;
}

inline void hkSubString::operator=(const hkSubString &other) {
    m_start = other.m_start;
    m_end = other.m_end;
}

inline void hkSubString::operator=(const char *string) {
    m_start = string;
    m_end = string + hkString::strLen(string);
}
