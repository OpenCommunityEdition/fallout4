#pragma once

class BSBitReader;

class BSBitReader {
public:
    BSBitReader(const void * apStreamStart, unsigned __int64 aiStartBitOffset);
    __int64 GetBitOffset(const void * apStreamStart, __int64 aiStartBitOffset) const;
    __int64 GetByteOffset(const void *) const;
    unsigned __int64 Read(unsigned __int64 auiBitCount);
    unsigned __int64 Peek(unsigned __int64 auiBitCount);
    unsigned int Read32();
    unsigned __int64 PeekWord();
    void Skip(__int64 iBitCount);
    void SkipToAlignment(__int64);
    __int64 operator-(const BSBitReader & arRHS) const;
    bool operator==(const BSBitReader & arRHS) const;
    bool operator!=(const BSBitReader &) const;
    bool operator<(const BSBitReader &) const;
    bool operator<=(const BSBitReader &) const;
    bool operator>(const BSBitReader &) const;
    bool operator>=(const BSBitReader &) const;
    static const unsigned __int64 uiWordBitSizeC;
    static const unsigned __int64 uiWordBitMaskC;
    static const unsigned __int64 uiWordSizeShiftC;
protected:
    unsigned __int64 * pPtr;  // 0x0
    unsigned __int64 uiBitOffset;  // 0x8
};

class BSBitWriter : public BSBitReader {
public:
    BSBitWriter(void * apStream, unsigned __int64 aiStartBitOffset);
    void Write(unsigned __int64 auiValue, unsigned __int64 auiBitCount);
    void Poke(unsigned __int64 auiValue, unsigned __int64 auiBitCount);
    void Write32(unsigned int auiValue) { Write(auiValue, 32); }
    void PokeWord(unsigned __int64);
    void ZeroToAlignment(unsigned __int64 auiBitAlign);
};
