#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkStreamWriter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkOArchive : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkOArchive(hkArray<char, hkContainerHeapAllocator> &, hkBool);
    hkOArchive(void *, int, hkBool);
    hkOArchive(const char *, hkBool);
    hkOArchive(hkStreamWriter *, hkBool);
    virtual ~hkOArchive();
    void write8(signed char);
    void write8u(unsigned char);
    void write16(short);
    void write16u(unsigned short);
    void write32(int);
    void write32u(unsigned int);
    void write64(__int64);
    void write64u(unsigned __int64);
    void writeFloat32(float);
    void writeDouble64(double);
    void writeArray8(const signed char *, int);
    void writeArray8u(const unsigned char *, int);
    void writeArray16(const short *, int);
    void writeArray16u(const unsigned short *, int);
    void writeArray32(const int *, int);
    void writeArray32u(const unsigned int *, int);
    void writeArray64(const __int64 *, int);
    void writeArray64u(const unsigned __int64 *, int);
    void writeArrayFloat32(const double *, int);
    void writeArrayFloat32(const float *, int);
    void writeArrayDouble64(const double *, int);
    void writeArrayGeneric(const void *, int, int);
    int writeRaw(const void *, int);
    void setByteSwap(hkBool);
    hkBool getByteSwap() const;
    hkBool isOk() const;
    hkStreamWriter * getStreamWriter();
    void setStreamWriter(hkStreamWriter *);
protected:
    hkRefPtr<hkStreamWriter> m_writer;  // 0x10
    hkBool m_byteSwap;  // 0x18
};
