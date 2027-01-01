#pragma once

namespace Scaleform {

namespace HeapPT {

class BitSet1 {
public:
    static void Clear(unsigned long *, unsigned __int64);
    static unsigned int GetValue(const unsigned long *apValue, unsigned __int64 aiValue) {
        return (apValue[aiValue >> 5] >> (aiValue & 0x1F)) & 1;
    }
    static unsigned int SetBit(unsigned long *, unsigned __int64);
    static unsigned int ClrBit(unsigned long *, unsigned __int64);
    static void SetUsed(unsigned long *, unsigned __int64, unsigned __int64);
    static void SetFree(unsigned long *, unsigned __int64, unsigned __int64);
    static unsigned __int64 FindLastUsedInWord(unsigned long);
    static unsigned __int64 FindLastFreeInWord(unsigned long);
    static unsigned __int64 FindUsedSize(const unsigned long *, unsigned __int64, unsigned __int64);
    static unsigned __int64 FindFreeSize(const unsigned long *, unsigned __int64);
private:
    static const unsigned long HeadUsedTable[32];
    static const unsigned long TailUsedTable[32];
    static const unsigned long HeadFreeTable[32];
    static const unsigned long TailFreeTable[32];
    static const unsigned char LastFreeBlock[256];
    static const unsigned char LastUsedBlock[256];
};

}  // namespace HeapPT

}  // namespace Scaleform
