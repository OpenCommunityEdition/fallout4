#pragma once

class hkFinishLoadedObjectFlag;

struct hkBinaryReal {
    enum RoundMode {
        ROUND,
        CEILING,
        FLOOR,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBinaryReal(hkFinishLoadedObjectFlag);
    hkBinaryReal(float);
    hkBinaryReal(bool);
    hkBinaryReal();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
private:
    float m_storage;  // 0x0
};
