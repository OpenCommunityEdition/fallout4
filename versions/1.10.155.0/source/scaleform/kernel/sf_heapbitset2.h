#pragma once

namespace Scaleform {

namespace Heap {

class BitSet2 {
public:
    static unsigned __int64 GetBitSetSize(unsigned __int64, unsigned __int64);
    static void Clear(unsigned long *, unsigned __int64);
    static unsigned int GetValue(const unsigned long *apValue, unsigned __int64 aiValue) {
        return (apValue[aiValue >> 4] >> (aiValue * 2 & 0x1E)) & 3;
    }
    static void ClearValue(unsigned long *apValue, unsigned __int64 aiValue) { apValue[aiValue >> 4] &= ~(3 << (aiValue * 2 & 0x1E)); }
    static void SetValue(unsigned long *, unsigned __int64, unsigned int);
    static void MarkFree(unsigned long *, unsigned __int64, unsigned __int64);
    static void MarkBusy(unsigned long *, unsigned __int64, unsigned __int64, unsigned __int64);
    static void MarkBusy(unsigned long *, unsigned __int64, unsigned __int64);
    static unsigned __int64 GetBlockSize(const unsigned long *, unsigned __int64);
    static unsigned int GetAlignShift(const unsigned long *, unsigned __int64, unsigned __int64);
};

}  // namespace Heap

}  // namespace Scaleform
