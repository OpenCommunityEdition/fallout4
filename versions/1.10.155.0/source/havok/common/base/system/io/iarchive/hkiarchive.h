#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hkStreamReader;

class hkIArchive : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkIArchive);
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
    void readArray8u(unsigned char *array, int arraySize) { readArrayGeneric(array, 1, arraySize); }
    void readArray16(short *, int);
    void readArray16u(unsigned short *, int);
    void readArray32(int *, int);
    void readArray32u(unsigned int *, int);
    void readArray64(__int64 *, int);
    void readArray64u(unsigned __int64 *, int);
    void readArrayFloat32(double *, int);
    void readArrayFloat32(float *array, int arraySize) { readArrayGeneric(array, 4, arraySize); }
    void readArrayDouble32u(double *, int);
    void readArrayGeneric(void *array, int elementSize, int arraySize);
    int readRaw(void *, int);
    void setByteSwap(hkBool);
    hkBool getByteSwap() const;
    hkBool isOk() const;
    hkStreamReader *getStreamReader();
    void setStreamReader(hkStreamReader *);
protected:
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

#include "havok/common/base/system/io/iarchive/hkiarchive.inl"
