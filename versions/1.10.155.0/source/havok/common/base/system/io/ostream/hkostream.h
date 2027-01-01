#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3d;
class hkMatrix3f;
class hkMemoryTrack;
class hkOstream;
class hkQuaterniond;
class hkQuaternionf;
class hkSimdDouble64;
class hkSimdFloat32;
class hkStreamWriter;
class hkStringBuf;
class hkStringPtr;
class hkTransformd;
class hkTransformf;
class hkVector4d;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkOstream : public hkReferencedObject {
public:
    struct CustomFormater {
        virtual ~CustomFormater();
        virtual void writeTo(hkOstream &) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkOstream(hkFinishLoadedObjectFlag);
    hkOstream(hkMemoryTrack *);
    hkOstream(hkArray<char, hkContainerHeapAllocator> &);
    hkOstream(void *, int, hkBool);
    hkOstream(const char *);
    hkOstream(hkStreamWriter *);
    virtual ~hkOstream();
    hkBool isOk() const;
    hkOstream & operator<<(const hkOstream::CustomFormater &);
    hkOstream & operator<<(const hkStringBuf &);
    hkOstream & operator<<(const hkStringPtr &);
    hkOstream & operator<<(unsigned __int64);
    hkOstream & operator<<(__int64);
    hkOstream & operator<<(const hkTransformd &);
    hkOstream & operator<<(const hkMatrix3d &);
    hkOstream & operator<<(const hkQuaterniond &);
    hkOstream & operator<<(const hkVector4d &);
    hkOstream & operator<<(const hkSimdDouble64 &);
    hkOstream & operator<<(const hkTransformf &);
    hkOstream & operator<<(const hkMatrix3f &);
    hkOstream & operator<<(const hkQuaternionf &);
    hkOstream & operator<<(const hkVector4f &);
    hkOstream & operator<<(const hkSimdFloat32 &);
    hkOstream & operator<<(double);
    hkOstream & operator<<(float);
    hkOstream & operator<<(unsigned int);
    hkOstream & operator<<(int);
    hkOstream & operator<<(unsigned short);
    hkOstream & operator<<(short);
    hkOstream & operator<<(const unsigned char *);
    hkOstream & operator<<(const signed char *);
    hkOstream & operator<<(const char *);
    hkOstream & operator<<(unsigned char);
    hkOstream & operator<<(signed char);
    hkOstream & operator<<(char);
    hkOstream & operator<<(hkBool);
    hkOstream & operator<<(const void *);
    int write(const char *, int);
    void printf(const char *, ...);
    void flush();
    hkStreamWriter * getStreamWriter();
    void setStreamWriter(hkStreamWriter *);
    virtual const hkClass * getClassType() const;
protected:
    hkRefPtr<hkStreamWriter> m_writer;  // 0x10
};
