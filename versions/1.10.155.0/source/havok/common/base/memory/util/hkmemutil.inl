#pragma once

namespace hkMemUtil {

template <int SIZE, int ALIGNMENT>
inline void memCpyOneAligned(void *dst, const void *src) {
    typedef typename TypeFromAlign<ALIGNMENT>::Type Word;
    for (int i = 0; i < SIZE; i += static_cast<int>(sizeof(Word))) {
        *reinterpret_cast<Word *>(static_cast<char *>(dst) + i) = *reinterpret_cast<const Word *>(static_cast<const char *>(src) + i);
    }
}

template <int ALIGNMENT>
inline void memCpy(void *dst, const void *src, int numBytes) {
    typedef typename TypeFromAlign<ALIGNMENT>::Type Word;
    Word *d = static_cast<Word *>(dst);
    const Word *s = static_cast<const Word *>(src);
    for (int i = 0, n = 0; i < numBytes; i += static_cast<int>(sizeof(Word)), ++n) {
        d[n] = s[n];
    }
}

}  // namespace hkMemUtil
