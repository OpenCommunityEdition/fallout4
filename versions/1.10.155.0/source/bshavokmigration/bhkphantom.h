#pragma once
#include "bshavokmigration/bhkworldobject.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"

class NiRTTI;
class NiStream;
class hkAabb;
class hkpPhantomListener;
class hkpPhantomOverlapListener;
template <class T> class NiTPrimitiveArray;

class hkPhantomCinfo : public hkWorldObjectCinfo {
public:
    hkPhantomCinfo() {}
    void WriteCInfo(NiStream &arStream) const { hkWorldObjectCinfo::WriteCInfo(arStream); }
};

class bhkPhantom : public bhkWorldObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkPhantom() { ++iCount; }
    hkpPhantom *Gethk() const { return static_cast<hkpPhantom *>(phkObject); }
    hkpPhantom *operator*() const { return Gethk(); }
    virtual ~bhkPhantom();
    hkPhantomCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkPhantomCinfo &>(CreateCinfo(bc));
    }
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
