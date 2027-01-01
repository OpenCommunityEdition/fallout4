#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkIstream;
class hkMemoryTrack;
class hkStreamReader;
class hkStringBuf;
class hkStringPtr;

class hkIstream : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkIstream(const hkMemoryTrack *);
    hkIstream(const void *, int);
    hkIstream(const char *);
    hkIstream(hkStreamReader *);
    virtual ~hkIstream();
    hkBool isOk() const;
    hkIstream & operator>>(hkStringPtr &);
    hkIstream & operator>>(hkStringBuf &);
    hkIstream & operator>>(unsigned __int64 &);
    hkIstream & operator>>(__int64 &);
    hkIstream & operator>>(double &);
    hkIstream & operator>>(float &);
    hkIstream & operator>>(unsigned int &);
    hkIstream & operator>>(int &);
    hkIstream & operator>>(unsigned short &);
    hkIstream & operator>>(short &);
    hkIstream & operator>>(unsigned char &);
    hkIstream & operator>>(signed char &);
    hkIstream & operator>>(char &);
    hkIstream & operator>>(hkBool &);
    int getline(char *, int, char);
    hkIstream & get(char &);
    int read(void *, int);
    hkStreamReader * getStreamReader();
    void setStreamReader(hkStreamReader *);
protected:
    hkRefPtr<hkStreamReader> m_streamReader;  // 0x10
};
