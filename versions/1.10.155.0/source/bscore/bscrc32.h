#pragma once
#include "bscore/bscoretypes.h"

namespace BSCRC32 {

enum ForceCaseMode {
    FORCE_CASE_NONE,
    FORCE_CASE_LOWER,
    FORCE_CASE_UPPER,
};

unsigned int GenerateCRC(unsigned int &aiCRC, const char *__restrict apString, ForceCaseMode aeForceCase, unsigned int auiInitialValue);
unsigned int GenerateCRC(unsigned int &aiCRC, const char *__restrict apString, unsigned __int64 auiNBytes, ForceCaseMode aeForceCase,
                         unsigned int auiInitialValue);
unsigned int GenerateCRC(unsigned int &aiCRC, const char *__restrict apString, unsigned __int64 auiNBytes,
                         const char *__restrict apCharRemapping, unsigned int auiInitialValue);
void GenerateCRC(unsigned int &aiCRC, const void *__restrict apData, unsigned int auiNBytes, unsigned int auiInitialValue);
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int auiInitialValue);
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);

inline unsigned int GenerateCRC(unsigned int &aiCRC, const char *__restrict apString, ForceCaseMode aeForceCase = FORCE_CASE_NONE) {
    return GenerateCRC(aiCRC, apString, aeForceCase, 0);
}

inline unsigned int GenerateCRC(unsigned int &aiCRC, const char *__restrict apString, unsigned __int64 auiNBytes,
                                ForceCaseMode aeForceCase) {
    return GenerateCRC(aiCRC, apString, auiNBytes, aeForceCase, 0);
}

inline unsigned int GenerateCRC(unsigned int &aiCRC, const char *__restrict apString, unsigned __int64 auiNBytes,
                                const char *__restrict apCharRemapping) {
    return GenerateCRC(aiCRC, apString, auiNBytes, apCharRemapping, 0);
}

inline void GenerateCRC(unsigned int &aiCRC, const void *__restrict apData, unsigned int auiNBytes) {
    GenerateCRC(aiCRC, apData, auiNBytes, 0);
}

inline void GenerateCRC(unsigned int &aiCRC, unsigned int auiData) {
    GenerateCRC(aiCRC, auiData, 0u);
}

inline unsigned int CRC(const char *apString, unsigned int auiInitialValue) {
    unsigned int uiCRC;
    GenerateCRC(uiCRC, apString, FORCE_CASE_NONE, auiInitialValue);
    return uiCRC;
}

inline unsigned int CRC(const char *apString) {
    return CRC(apString, 0);
}

template <class T, class SizeType>
inline unsigned int CRC(const T &aValue, unsigned int auiInitialValue, SizeType) {
    unsigned int uiCRC;
    GenerateCRC(uiCRC, &aValue, sizeof(T), auiInitialValue);
    return uiCRC;
}

template <class T>
inline unsigned int CRC(const T &aValue, unsigned int auiInitialValue, BSIntToType<2>) {
    unsigned int uiCRC;
    GenerateCRC(uiCRC, static_cast<unsigned int>(reinterpret_cast<const unsigned short &>(aValue)), auiInitialValue);
    return uiCRC;
}

template <class T>
inline unsigned int CRC(const T &aValue, unsigned int auiInitialValue, BSIntToType<4>) {
    unsigned int uiCRC;
    GenerateCRC(uiCRC, reinterpret_cast<const unsigned int &>(aValue), auiInitialValue);
    return uiCRC;
}

template <class T>
inline unsigned int CRC(const T &aValue, unsigned int auiInitialValue, BSIntToType<8>) {
    unsigned int uiCRC;
    GenerateCRC(uiCRC, reinterpret_cast<const unsigned __int64 &>(aValue), auiInitialValue);
    return uiCRC;
}

template <class T>
inline unsigned int CRC(const T &aValue, unsigned int auiInitialValue) {
    return CRC(aValue, auiInitialValue, BSIntToType<sizeof(T)>());
}

}  // namespace BSCRC32
