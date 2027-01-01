#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkStreamReader;

class hkIArchive : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkIArchive(const void *, int, hkBool);
    hkIArchive(const char *, hkBool);
    hkIArchive(hkStreamReader *, hkBool);
    virtual ~hkIArchive();
    signed char read8();
    unsigned char read8u();
    short read16();
    unsigned short read16u();
    int read32();
    unsigned int read32u();
    __int64 read64();
    unsigned __int64 read64u();
    float readFloat32();
    double readDouble64();
    void readArray8(signed char *, int);
    void readArray8u(unsigned char *, int);
    void readArray16(short *, int);
    void readArray16u(unsigned short *, int);
    void readArray32(int *, int);
    void readArray32u(unsigned int *, int);
    void readArray64(__int64 *, int);
    void readArray64u(unsigned __int64 *, int);
    void readArrayFloat32(double *, int);
    void readArrayFloat32(float *, int);
    void readArrayDouble32u(double *, int);
    void readArrayGeneric(void *, int, int);
    int readRaw(void *, int);
    void setByteSwap(hkBool);
    hkBool getByteSwap() const;
    hkBool isOk() const;
    hkStreamReader * getStreamReader();
    void setStreamReader(hkStreamReader *);
protected:
    hkRefPtr<hkStreamReader> m_streamReader;  // 0x10
    hkBool m_byteSwap;  // 0x18
};
