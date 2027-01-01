#pragma once

class hkHalf;

struct hkSpuDmaUtils {
    static int incrementInt32InMainMemory(int *, int, int);
    static void setInt32InMainMemory(int *, int, int);
    static int getInt32FromMainMemory(const int *, int);
    static void * getPntrFromMainMemory(void **, int);
    static void setFloat32InMainMemory(float *, float, int);
    static void setFloat16InMainMemory(hkHalf *, float, int);
    static hkHalf getFloat16FromMainMemory(const hkHalf *, int);
    static void setChar8InMainMemory(signed char *, signed char, int);
    static void setUint8InMainMemory(unsigned char *, unsigned char, int);
    static void setUint16InMainMemory(unsigned short *, unsigned short, int);
    static void setPntrInMainMemory(void **, void *, int);
    static void putToMainMemory32(unsigned int *, const unsigned int *, int, int);
};
