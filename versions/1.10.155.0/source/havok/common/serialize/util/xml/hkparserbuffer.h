#pragma once
#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkSubString;

class hkParserBuffer : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkParserBuffer);
    hkParserBuffer(hkStreamReader *);
    virtual ~hkParserBuffer();
    hkBool match(const char *, int);
    hkBool match(const char *);
    hkBool matchAndConsume(const char *);
    int getRow() const;
    int getColumn() const;
    char getChar() {
        char *pPos = m_pos;
        if (*pPos == 0) {
            read(256);
            return *m_pos;
        }
        return *pPos;
    }
    char getCharAt(int) const;
    const char *getLexemeStart() const { return m_buffer.begin() + m_lexemeStart; }
    const char *getLexemeEnd() const { return m_pos; }
    const char *getCurrentPosition() const { return m_pos; }
    int getLexemeStartIndex() const { return m_lexemeStart - m_bufferStart; }
    int getLexemeEndIndex() const { return static_cast<int>(m_pos - m_buffer.begin()) - m_bufferStart; }
    hkSubString getLexeme(int start, int end) const {
        const char *begin = m_buffer.begin() + m_bufferStart;
        return hkSubString(begin + start, begin + end);
    }

    char nextChar() {
        if (m_pos >= m_buffer.begin() + m_buffer.getSize()) {
            read(256);
            if (m_pos >= m_buffer.begin() + m_buffer.getSize()) {
                return 0;
            }
        }
        return *m_pos++;
    }

    void advance(int num) {
        if (num <= getPostSize()) {
            m_pos += num;
        }
    }

    void rewindChar() {
        if (m_pos > getLexemeStart()) {
            m_pos--;
        }
    }

    void setLexemePosition(int);
    int getLexemePosition() const;
    int getBufferSize() const;
    int getPostSize() const { return static_cast<int>(m_buffer.getSize() - (m_pos - m_buffer.begin())); }
    int requirePostSize(int size) {
        const int postSize = getPostSize();
        if (size > postSize) {
            read(size - postSize);
            return getPostSize();
        }
        return postSize;
    }

    int getPreSize() const;
    int ensureNumChars(int);
    int read(int);
    void lexemeCommit();
    void bufferCommit();
protected:
    int m_bufferStart;
    int m_lexemeStart;
    char *m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader *m_reader;
    int m_row;
    int m_col;
};
