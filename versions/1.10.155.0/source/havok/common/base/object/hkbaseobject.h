#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
protected:
    hkBaseObject();
public:
    hkBaseObject(hkFinishLoadedObjectFlag flag);
    static const hkInternalClassMember Members[0];
};
