#pragma once
#include "bshavokmigration/bhkworldobject.h"

class NiRTTI;
class NiStream;
class hkAabb;
class hkpPhantom;
class hkpPhantomListener;
class hkpPhantomOverlapListener;
template <class T> class NiTPrimitiveArray;

class hkPhantomCinfo : public hkWorldObjectCinfo {
public:
    hkPhantomCinfo();
    void WriteCInfo(NiStream &arStream) const;
};

class bhkPhantom : public bhkWorldObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkPhantom();
    hkpPhantom *Gethk() const;
    hkpPhantom *operator*() const;
    virtual ~bhkPhantom();
    hkPhantomCinfo &GetCinfo();
    void AddPhantomListener(hkpPhantomListener *);
    void RemovePhantomListener(hkpPhantomListener *);
    void AddPhantomOverlapListener(hkpPhantomOverlapListener *);
    void RemovePhantomOverlapListener(hkpPhantomOverlapListener *);
    void CalcAabb(hkAabb &arAabb);
    static bhkPhantom *Getbhk(const hkpPhantom *apPhantom);
    virtual bool Remove();
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
