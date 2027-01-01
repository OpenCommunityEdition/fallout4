#pragma once

template <class T>
class NiTMallocInterface {
public:
    static T * Allocate(unsigned int uiNumElements);
    static void Deallocate(T * pArray);
};

template <class T>
class NiTNewInterface {
public:
    static T * Allocate(unsigned int uiNumElements);
    static void Deallocate(T * pArray);
};

template <class T>
class NiTScrapHeapInterface {
public:
    static T * Allocate(unsigned int auiNumElements);
    static void Deallocate(T * apArray);
};
