#pragma once

class hkVector4f;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
template <class T, class U> class hkArray;

class hknpWorldShiftUtil {
public:
    static void shiftWorld(hknpWorld *, const hkVector4f &);
    static void shiftBroadPhase(hknpWorld *, const hkVector4f &, hkVector4f &, hkArray<hknpBodyId, hkContainerHeapAllocator> *);
};
