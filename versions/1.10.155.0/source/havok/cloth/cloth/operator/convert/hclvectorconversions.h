#pragma once
#include <xmmintrin.h>

class hkVector4f;

class hclConverterFloat4 {
public:
    static void timerBegin();
    static void timerEnd();
    static void read(const void *, hkVector4f &);
    static void write(const hkVector4f &, void *);
};

class hclConverterFloat3 {
public:
    static void timerBegin();
    static void timerEnd();
    static void read(const void *, hkVector4f &);
    static void write(const hkVector4f &, void *);
};

class hclConverterByte4 {
public:
    static void timerBegin();
    static void timerEnd();
    static void read(const void *, hkVector4f &);
    static void write(const hkVector4f &, void *);
    static __m128 s_q1over127p5;
    static __m128 s_q127p5;
};

class hclConverterShort3 {
public:
    static void timerBegin();
    static void timerEnd();
    static void read(const void *, hkVector4f &);
    static void write(const hkVector4f &, void *);
};

class hclConverterHalfFloat3 {
public:
    static void timerBegin();
    static void timerEnd();
    static void read(const void *, hkVector4f &);
    static void write(const hkVector4f &, void *);
};

class hclConverterAccurateHalfFloat3 {
public:
    static void timerBegin();
    static void timerEnd();
    static void read(const void *, hkVector4f &);
    static void write(const hkVector4f &, void *);
};
