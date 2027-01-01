#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"

class hkBool;
class hkIstream;
class hkMemoryTrack;
class hkStreamReader;
class hkStringBuf;
class hkStringPtr;

class hkIstream : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkIstream);
    hkIstream(const hkMemoryTrack *);
    hkIstream(const void *, int);
    hkIstream(const char *);
    hkIstream(hkStreamReader *);
    virtual ~hkIstream();
    hkBool isOk() const;
    hkIstream &operator>>(hkStringPtr &);
    hkIstream &operator>>(hkStringBuf &);
    hkIstream &operator>>(unsigned __int64 &);
    hkIstream &operator>>(__int64 &);
    hkIstream &operator>>(double &);
    hkIstream &operator>>(float &);
    hkIstream &operator>>(unsigned int &);
    hkIstream &operator>>(int &);
    hkIstream &operator>>(unsigned short &);
    hkIstream &operator>>(short &);
    hkIstream &operator>>(unsigned char &);
    hkIstream &operator>>(signed char &);
    hkIstream &operator>>(char &);
    hkIstream &operator>>(hkBool &);
    int getline(char *, int, char);
    hkIstream &get(char &);
    int read(void *, int);
    hkStreamReader *getStreamReader() { return m_streamReader; }
    void setStreamReader(hkStreamReader *);
protected:
    hkRefPtr<hkStreamReader> m_streamReader;
};
