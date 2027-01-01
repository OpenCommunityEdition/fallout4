#pragma once
#include "bscore/bsassert.h"

class BSBitReader;

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSMain/BSBitStream.h"

// Reads numbers of any count of bits out of memory, the lowest bits first.
class BSBitReader {
public:
    BSBitReader(const void *apStreamStart, unsigned __int64 aiStartBitOffset = 0)
        : pPtr(const_cast<unsigned __int64 *>(static_cast<const unsigned __int64 *>(apStreamStart)) + (aiStartBitOffset >> uiWordSizeShiftC)),
          uiBitOffset(aiStartBitOffset & uiWordBitMaskC) {}

    __int64 GetBitOffset(const void *apStreamStart, __int64 aiStartBitOffset) const {
        return (reinterpret_cast<const char *>(pPtr) - static_cast<const char *>(apStreamStart)) * 8 + uiBitOffset - aiStartBitOffset;
    }

    __int64 GetByteOffset(const void *) const;

    unsigned __int64 Read(unsigned __int64 auiBitCount) {
        BSASSERT(73, auiBitCount > 0 && auiBitCount < uiWordBitSizeC, "Invalid bit count in BSBitReader::Read");
        unsigned __int64 uinewOffset = uiBitOffset + auiBitCount;
        unsigned __int64 uiresult = *pPtr >> uiBitOffset;
        if (uinewOffset > uiWordBitSizeC) {
            unsigned __int64 uibitsRead = uiWordBitSizeC - uiBitOffset;
            uiresult += pPtr[1] << uibitsRead;
        }
        uiBitOffset = uinewOffset & uiWordBitMaskC;
        pPtr += uinewOffset >> uiWordSizeShiftC;
        return uiresult & ((1ULL << auiBitCount) - 1);
    }

    unsigned __int64 Peek(unsigned __int64 auiBitCount) {
        BSASSERT(92, auiBitCount > 0 && auiBitCount < uiWordBitSizeC, "Invalid bit count in BSBitReader::Peek");
        unsigned __int64 uiresult = *pPtr >> uiBitOffset;
        if (uiBitOffset + auiBitCount > uiWordBitSizeC)
            uiresult += pPtr[1] << (uiWordBitSizeC - uiBitOffset);
        return uiresult & ((1ULL << auiBitCount) - 1);
    }

    unsigned int Read32() { return static_cast<unsigned int>(Read(32)); }
    unsigned __int64 PeekWord();

    void Skip(__int64 iBitCount) {
        __int64 inewOffset = uiBitOffset + iBitCount;
        pPtr += inewOffset >> uiWordSizeShiftC;
        uiBitOffset = inewOffset & uiWordBitMaskC;
    }

    void SkipToAlignment(__int64);
    __int64 operator-(const BSBitReader &arRHS) const { return (pPtr - arRHS.pPtr) * uiWordBitSizeC + uiBitOffset - arRHS.uiBitOffset; }
    bool operator==(const BSBitReader &arRHS) const { return pPtr == arRHS.pPtr && uiBitOffset == arRHS.uiBitOffset; }
    bool operator!=(const BSBitReader &) const;
    bool operator<(const BSBitReader &) const;
    bool operator<=(const BSBitReader &) const;
    bool operator>(const BSBitReader &) const;
    bool operator>=(const BSBitReader &) const;
    static const unsigned __int64 uiWordBitSizeC = 64;
    static const unsigned __int64 uiWordBitMaskC = 63;
    static const unsigned __int64 uiWordSizeShiftC = 6;
protected:
    unsigned __int64 *pPtr;
    unsigned __int64 uiBitOffset;
};

class BSBitWriter : public BSBitReader {
public:
    BSBitWriter(void *apStream, unsigned __int64 aiStartBitOffset = 0) : BSBitReader(apStream, aiStartBitOffset) {}

    void Write(unsigned __int64 auiValue, unsigned __int64 auiBitCount) {
        BSASSERT(216, auiBitCount > 0 && auiBitCount < uiWordBitSizeC, "Invalid bit count for BSBitWriter::Write");
        unsigned __int64 uinewOffset = uiBitOffset + auiBitCount;
        unsigned __int64 uimask = (1ULL << auiBitCount) - 1;
        auiValue &= uimask;
        *pPtr = (*pPtr & ~(uimask << uiBitOffset)) | (auiValue << uiBitOffset);
        if (uinewOffset > uiWordBitSizeC) {
            unsigned __int64 uibitsWritten = uiWordBitSizeC - uiBitOffset;
            pPtr[1] = (pPtr[1] & ~(uimask >> uibitsWritten)) | (auiValue >> uibitsWritten);
        }
        uiBitOffset = uinewOffset & uiWordBitMaskC;
        pPtr += uinewOffset >> uiWordSizeShiftC;
    }

    void Poke(unsigned __int64 auiValue, unsigned __int64 auiBitCount) {
        BSASSERT(235, auiBitCount > 0 && auiBitCount < uiWordBitSizeC, "Invalid bit count for BSBitWriter::Poke");
        unsigned __int64 uimask = (1ULL << auiBitCount) - 1;
        auiValue &= uimask;
        *pPtr = (*pPtr & ~(uimask << uiBitOffset)) | (auiValue << uiBitOffset);
        if (uiBitOffset + auiBitCount > uiWordBitSizeC) {
            unsigned __int64 uibitsWritten = uiWordBitSizeC - uiBitOffset;
            pPtr[1] = (pPtr[1] & ~(uimask >> uibitsWritten)) | (auiValue >> uibitsWritten);
        }
    }

    void Write32(unsigned int auiValue) { Write(auiValue, 32); }
    void PokeWord(unsigned __int64);

    void ZeroToAlignment(unsigned __int64 auiBitAlign) {
        BSASSERT(279, (auiBitAlign & (auiBitAlign - 1)) == 0, "Alignment must be power of two");
        unsigned __int64 uiunalignedBits = uiBitOffset & (auiBitAlign - 1);
        if (uiunalignedBits != 0)
            Write(0, auiBitAlign - uiunalignedBits);
    }
};
