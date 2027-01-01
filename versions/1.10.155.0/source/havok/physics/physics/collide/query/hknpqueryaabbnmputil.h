#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkAabb;
class hkSimdFloat32;

class hknpQueryAabbNmpUtil {
public:
    struct Buffer {
        unsigned char m_buffer[32];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpQueryAabbNmpUtil);
    static void resetNmp(hkAabb *nmp);
    static bool checkNmpStillValid(unsigned char *__restrict nmpTimeToLive) {
        if (*nmpTimeToLive) {
            return true;
        }
        *nmpTimeToLive = 0xFF;
        return false;
    }
    static bool checkNmpStillValid(const hkAabb &aabb, const hkAabb &nmp, unsigned char *nmpTimeToLive);
    static unsigned int checkOverlapWithNmp(const hkAabb &queryAabb, const hkAabb &targetAabb, hkAabb *nmpInOut);
protected:
    friend struct hknpCompositeCollisionCache;
    static void clearNmp(hkAabb *nmp);
    static hkSimdFloat32 calcTIMWithNmp(const hkAabb &innerAabb, const hkAabb &nmpOuterAabb);
};
