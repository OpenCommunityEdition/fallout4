#pragma once

class BSStreamParserData;
class NiBinaryStream;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class BSStreamParserData {
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
    virtual void End() = 0;
    virtual NiBinaryStream *GetStream() const = 0;
};

template <class T>
class BSStreamParser {
public:
    BSStreamParser(BSStreamParserData *apParserData);
    ~BSStreamParser();
    bool BeginParse() {
        pReadPosition = pReadBufferA;
        return pData->Begin();
    }
    void EndParse() {
        pData->End();
        pReadPosition = nullptr;
    }
    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol> &arToken, const T *apDelimiters);
    const T &Peek();
private:
    bool BufferStream();
    unsigned int GetDelimiterBit(unsigned int auiCharValue);
    void ClearDelimiterBit(unsigned int auiCharValue);
    void SetDelimiterBit(unsigned int auiCharValue);
    static const unsigned int uiReadBufferSizeC;
    static const T NullValueC;
    static const unsigned int uiDelimiterTableSizeC;
    static const unsigned int uiMatchIndexMaskC;
    T pReadBufferA[256];
    T *pReadPosition;
    BSStreamParserData *pData;
    unsigned __int64 StreamSizeInBytes;
};
