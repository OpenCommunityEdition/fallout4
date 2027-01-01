#pragma once
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

// Reading and writing of arrays. The components of an element have the sizes in puiComponentSizes.
template <class T>
inline void NiBinaryStreamLoad(NiBinaryStream &is, T *pBuf, unsigned int uiNumEls = 1) {
    is.Read(pBuf, uiNumEls * sizeof(T));
}

inline void NiBinaryStreamLoad(NiBinaryStream &is, void *pvBuf, unsigned int uiTotalElements, unsigned int *puiComponentSizes,
                               unsigned int uiNumComponents = 1) {
    size_t stSize = 0;
    for (size_t i = 0; i < uiNumComponents; i++)
        stSize += puiComponentSizes[i];
    is.Read(pvBuf, stSize * uiTotalElements);
}

template <class T>
inline void NiBinaryStreamLoadEnum(NiBinaryStream &is, T *pValue) {
    is.Read(pValue, sizeof(T));
}

template <class T>
inline void NiBinaryStreamSave(NiBinaryStream &os, const T *pBuf, unsigned int uiNumEls = 1) {
    unsigned int uiBytes = uiNumEls * sizeof(T);
    os.Write(pBuf, uiBytes);
}

inline void NiBinaryStreamSave(NiBinaryStream &os, const void *pvBuf, unsigned int uiTotalElements, unsigned int *puiComponentSizes,
                               unsigned int uiNumComponents = 1) {
    size_t stSize = 0;
    for (size_t i = 0; i < uiNumComponents; i++)
        stSize += puiComponentSizes[i];
    os.Write(pvBuf, stSize * uiTotalElements);
}

template <class T>
inline void NiBinaryStreamSaveEnum(NiBinaryStream &os, const T &value) {
    os.Write(&value, sizeof(T));
}
