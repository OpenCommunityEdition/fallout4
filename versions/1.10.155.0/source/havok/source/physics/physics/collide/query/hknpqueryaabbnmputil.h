#pragma once

class hkAabb;
class hkSimdFloat32;

class hknpQueryAabbNmpUtil {
public:
    struct Buffer {
        unsigned char m_buffer[32];  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void resetNmp(hkAabb * nmp);
    static bool checkNmpStillValid(unsigned char *);
    static bool checkNmpStillValid(const hkAabb & aabb, const hkAabb & nmp, unsigned char * nmpTimeToLive);
    static unsigned int checkOverlapWithNmp(const hkAabb & queryAabb, const hkAabb & targetAabb, hkAabb * nmpInOut);
protected:
    static void clearNmp(hkAabb * nmp);
    static hkSimdFloat32 calcTIMWithNmp(const hkAabb & innerAabb, const hkAabb & nmpOuterAabb);
};
