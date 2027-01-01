#pragma once

namespace Scaleform { class MemoryHeap; }

namespace Scaleform {

namespace Render {

namespace Text {

enum SGMLParserState {
    SGMLPS_NONE,
    SGMLPS_ERROR,
    SGMLPS_START_ELEMENT,
    SGMLPS_CONTENT,
    SGMLPS_END_ELEMENT,
    SGMLPS_EMPTY_ELEMENT,
    SGMLPS_EMPTY_ELEMENT_NAME_END,
    SGMLPS_START_ELEMENT_ATTR,
    SGMLPS_START_ELEMENT_ATTR_VALUE,
    SGMLPS_START_ELEMENT_END_OF_ATTRS,
    SGMLPS_FINISHED = 0x8000,
    SGMLPS_EMPTY_ELEMENT_FINISHED = 0x8005,
    SGMLPS_START_ELEMENT_FINISHED = 0x8002,
    SGMLPS_END_ELEMENT_FINISHED = 0x8004,
};

template <class T>
class SGMLCharIter {
    unsigned long DecodeCurrentChar();
    unsigned long DecodeEscapedChar();
public:
    SGMLCharIter(const T *, unsigned __int64);
    bool IsFinished() const;
    unsigned long operator*() const;
    void operator++();
    const T * GetCurCharPtr() const;
    unsigned int GetCurCharLength() const;
    bool IsEscapedChar() const;
    void StartContentParsing();
    void EndContentParsing();
    static int EncodeCharTo(unsigned long, T *);
    static bool IsSpace(unsigned long);
    static bool IsAlpha(unsigned long);
    static bool IsAlphaNum(unsigned long);
    static bool IsDigit(unsigned long);
    static bool IsXDigit(unsigned long);
    static unsigned long ToLower(unsigned long);
    static int StrCompare(const T *, unsigned __int64, const T *, unsigned __int64);
    static int StrCompare(const T *, const char *, unsigned __int64);
private:
    const T * pCurChar;
    const T * pNextChar;
    const T * pEnd;
    unsigned long CurChar;
    bool DoContentParsing;
};

template <class T>
class SGMLParser {
    // TODO SkipName: DEPENDENT SkipName()
    // TODO SkipSpaces: DEPENDENT SkipSpaces()
    // TODO SkipComment: DEPENDENT SkipComment()
    // TODO SkipAttribute: DEPENDENT SkipAttribute()
    // TODO ParseName: DEPENDENT ParseName(const T **, DEPENDENT *)
    // TODO SGMLParser: DEPENDENT SGMLParser(Scaleform::MemoryHeap *, const T *, DEPENDENT)
    // TODO ~SGMLParser: DEPENDENT ~SGMLParser()
    // TODO ResetBuf: DEPENDENT ResetBuf()
    // TODO AppendToBuf: DEPENDENT AppendToBuf(const T *, DEPENDENT)
    // TODO AppendCharToBuf: DEPENDENT AppendCharToBuf(DEPENDENT)
    // TODO GetNext: DEPENDENT GetNext()
    // TODO GetNextAttribute: DEPENDENT GetNextAttribute(const T **, DEPENDENT *)
    // TODO GetNextAttributeValue: DEPENDENT GetNextAttributeValue(const T **, DEPENDENT *)
    // TODO ParseStartElement: DEPENDENT ParseStartElement(const T **, DEPENDENT *)
    // TODO ParseEndElement: DEPENDENT ParseEndElement(const T **, DEPENDENT *)
    // TODO ParseContent: DEPENDENT ParseContent(const T **, DEPENDENT *)
    // TODO HasAttributes: DEPENDENT HasAttributes()
    // TODO SetCondenseWhite: DEPENDENT SetCondenseWhite()
    // TODO StrCompare: DEPENDENT StrCompare(const T *, DEPENDENT, const T *, DEPENDENT)
    // TODO StrCompare: DEPENDENT StrCompare(const T *, const DEPENDENT *, DEPENDENT)
    // TODO ParseInt: DEPENDENT ParseInt(DEPENDENT *, const T *, DEPENDENT)
    // TODO ParseHexInt: DEPENDENT ParseHexInt(DEPENDENT *, const T *, DEPENDENT)
    // TODO ParseFloat: DEPENDENT ParseFloat(DEPENDENT *, const T *, DEPENDENT)
    // TODO CurState: its type differs between instantiations, such as int
    // TODO BufSize: its type differs between instantiations, such as unsigned __int64
    // TODO BufPos: its type differs between instantiations, such as unsigned __int64
    // TODO CondenseWhite: its type differs between instantiations, such as bool
protected:
    Scaleform::MemoryHeap * pHeap;
    Scaleform::Render::Text::SGMLCharIter<T> Iter;
    T * pBuffer;
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
