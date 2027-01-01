#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"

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
template <class T, class Allocator> class hkArray;

class hkOstream : public hkReferencedObject {
public:
    struct CustomFormater {
        virtual ~CustomFormater();
        virtual void writeTo(hkOstream &) const = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CustomFormater);
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkOstream);
    hkOstream(hkFinishLoadedObjectFlag);
    hkOstream(hkMemoryTrack *);
    hkOstream(hkArray<char, hkContainerHeapAllocator> &);
    hkOstream(void *, int, hkBool);
    hkOstream(const char *);
    hkOstream(hkStreamWriter *);
    virtual ~hkOstream();
    hkBool isOk() const;
    hkOstream &operator<<(const CustomFormater &);
    hkOstream &operator<<(const hkStringBuf &);
    hkOstream &operator<<(const hkStringPtr &);
    hkOstream &operator<<(unsigned __int64);
    hkOstream &operator<<(__int64);
    hkOstream &operator<<(const hkTransformd &);
    hkOstream &operator<<(const hkMatrix3d &);
    hkOstream &operator<<(const hkQuaterniond &);
    hkOstream &operator<<(const hkVector4d &);
    hkOstream &operator<<(const hkSimdDouble64 &);
    hkOstream &operator<<(const hkTransformf &);
    hkOstream &operator<<(const hkMatrix3f &);
    hkOstream &operator<<(const hkQuaternionf &);
    hkOstream &operator<<(const hkVector4f &);
    hkOstream &operator<<(const hkSimdFloat32 &);
    hkOstream &operator<<(double);
    hkOstream &operator<<(float);
    hkOstream &operator<<(unsigned int);
    hkOstream &operator<<(int);
    hkOstream &operator<<(unsigned short);
    hkOstream &operator<<(short);
    hkOstream &operator<<(const unsigned char *);
    hkOstream &operator<<(const signed char *);
    hkOstream &operator<<(const char *);
    hkOstream &operator<<(unsigned char);
    hkOstream &operator<<(signed char);
    hkOstream &operator<<(char);
    hkOstream &operator<<(hkBool);
    hkOstream &operator<<(const void *);
    int write(const char *, int);
    void printf(const char *, ...);
    void flush();
    hkStreamWriter *getStreamWriter() { return m_writer; }
    void setStreamWriter(hkStreamWriter *);
    virtual const hkClass *getClassType() const;
protected:
    hkRefPtr<hkStreamWriter> m_writer;
};
