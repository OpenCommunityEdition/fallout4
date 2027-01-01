#pragma once

inline signed char hkIArchive::read8() {
    signed char value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline unsigned char hkIArchive::read8u() {
    unsigned char value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline short hkIArchive::read16() {
    short value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline unsigned short hkIArchive::read16u() {
    unsigned short value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline int hkIArchive::read32() {
    int value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline unsigned int hkIArchive::read32u() {
    unsigned int value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline __int64 hkIArchive::read64() {
    __int64 value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline unsigned __int64 hkIArchive::read64u() {
    unsigned __int64 value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline float hkIArchive::readFloat32() {
    float value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

inline double hkIArchive::readDouble64() {
    double value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}
