#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkSubString;

class hkParserBuffer : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkParserBuffer(hkStreamReader *);
    virtual ~hkParserBuffer();
    hkBool match(const char *, int);
    hkBool match(const char *);
    hkBool matchAndConsume(const char *);
    int getRow() const;
    int getColumn() const;
    char getChar();
    char getCharAt(int) const;
    const char * getLexemeStart() const;
    const char * getLexemeEnd() const;
    const char * getCurrentPosition() const;
    int getLexemeStartIndex() const;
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
    int m_bufferStart;  // 0x10
    int m_lexemeStart;  // 0x14
    char * m_pos;  // 0x18
    hkArray<char, hkContainerHeapAllocator> m_buffer;  // 0x20
    hkStreamReader * m_reader;  // 0x30
    int m_row;  // 0x38
    int m_col;  // 0x3c
};
