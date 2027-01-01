#pragma once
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
    char getChar();
    char getCharAt(int) const;
    const char *getLexemeStart() const;
    const char *getLexemeEnd() const { return m_pos; }
    const char *getCurrentPosition() const { return m_pos; }
    int getLexemeStartIndex() const { return m_lexemeStart - m_bufferStart; }
    int getLexemeEndIndex() const;
    hkSubString getLexeme(int, int) const;
    char nextChar();
    void advance(int);
    void rewindChar();
    void setLexemePosition(int);
    int getLexemePosition() const;
    int getBufferSize() const;
    int getPostSize() const;
    int requirePostSize(int);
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
