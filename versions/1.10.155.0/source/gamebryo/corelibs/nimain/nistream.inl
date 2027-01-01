#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"

template <class T>
inline void NiStreamLoadBinary(NiStream &stream, T &value) {
    NiBinaryStreamLoad(stream.Istr(), &value, 1);
}

template <class T>
inline void NiStreamLoadBinary(NiStream &stream, T *value, unsigned int uiNumEls) {
    NiBinaryStreamLoad(stream.Istr(), value, uiNumEls);
}

template <class T>
inline void NiStreamLoadBinary(NiStream &stream, T *pvValue, unsigned int uiTotalElements, unsigned int *puiComponentSizes,
                               unsigned int uiNumComponents) {
    NiBinaryStreamLoad(stream.Istr(), pvValue, uiTotalElements, puiComponentSizes, uiNumComponents);
}

template <class T>
inline void NiStreamLoadEnum(NiStream &stream, T &value) {
    NiBinaryStreamLoadEnum(stream.Istr(), &value);
}

template <class T>
inline void NiStreamSaveBinary(NiStream &stream, const T &value) {
    NiBinaryStreamSave(stream.Ostr(), &value, 1);
}

template <class T>
inline void NiStreamSaveBinary(NiStream &stream, const T *value, unsigned int uiNumEls) {
    NiBinaryStreamSave(stream.Ostr(), value, uiNumEls);
}

inline void NiStreamSaveBinary(NiStream &stream, const void *pvValue, unsigned int uiTotalElements, unsigned int *puiComponentSizes,
                               unsigned int uiNumComponents) {
    NiBinaryStreamSave(stream.Ostr(), pvValue, uiTotalElements, puiComponentSizes, uiNumComponents);
}

template <class T>
inline void NiStreamSaveEnum(NiStream &stream, const T &value) {
    NiBinaryStreamSaveEnum(stream.Ostr(), value);
}

inline unsigned int NiStream::GetObjectCount() const {
    return m_kTopObjects.GetSize();
}

inline NiObject *NiStream::GetObjectAt(unsigned int i) const {
    return m_kTopObjects.GetAt(i);
}

inline unsigned int NiStream::GetFileVersion() const {
    return m_uiNifFileVersion;
}

inline unsigned int NiStream::GetFileUserDefinedVersion() const {
    return m_uiNifFileUserDefinedVersion;
}

inline unsigned int NiStream::GetLastError() const {
    return m_uiLastError;
}

inline const char *NiStream::GetLastErrorMessage() const {
    return m_acLastErrorMessage;
}

inline void NiStream::ResetLastErrorInfo() {
    m_uiLastError = 0;
    m_acLastErrorMessage[0] = 0;
}

inline void NiStream::SaveLinkID(const NiObject *pkObject) {
    unsigned int uiLinkID = GetLinkIDFromObject(pkObject);
    NiStreamSaveBinary(*this, uiLinkID);
}

inline NiBinaryStream &NiStream::Istr() {
    return *m_pkIstr;
}

inline NiBinaryStream &NiStream::Ostr() {
    return *m_pkOstr;
}

inline unsigned int NiStream::GetVersion(unsigned int uiMajor, unsigned int uiMinor, unsigned int uiPatch, unsigned int uiInternal) {
    return (((((uiMajor << 8) | uiMinor) << 8) | uiPatch) << 8) | uiInternal;
}
