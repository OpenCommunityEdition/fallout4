#pragma once
#include <functional>
#include "bssystem/bsfixedstring.h"

class BSByteBuffer {
public:
    virtual ~BSByteBuffer();
    BSByteBuffer(unsigned __int64 aCapacity, float aExpansionFactor, const BSFixedString & arName);
    unsigned __int64 QCapacity() const { return Capacity; }
    unsigned __int64 QLength() const { return Offset; }
    unsigned __int64 QRemaining() const { return Capacity - Offset; }
    const unsigned char * QData() const { return pData; }
    void Write(const void * aSource, unsigned __int64 aSize);
    bool Write(std::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)> aSource, unsigned __int64 aSize);
    void Clear();
    void CopyDataTo(unsigned char * aBuffer, unsigned __int64 aSize) const;
private:
    void Initialize(unsigned __int64, const BSFixedString &);
    void HandleExpansion(unsigned __int64 aRequiredSize);
    void ExpandBy(unsigned __int64 aAmount);
public:
    static const float EXPAND_BY_MIN_REQUIRED;
private:
    static const BSFixedString DEFAULT_NAME;
    BSFixedString Name;  // 0x8
    float ExpansionFactor;  // 0x10
    unsigned char * pData;  // 0x18
    unsigned __int64 Capacity;  // 0x20
    unsigned __int64 Offset;  // 0x28
};
