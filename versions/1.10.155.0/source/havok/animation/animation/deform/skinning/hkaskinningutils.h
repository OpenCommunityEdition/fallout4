#pragma once

class hkBool;
class hkaMeshBinding;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkaSkinningUtils {
public:
    static hkBool limitMesh(hkaMeshBinding *, const hkArray<short, hkContainerHeapAllocator> &, int);
    static hkBool limitMesh(hkaMeshBinding *, int);
};
