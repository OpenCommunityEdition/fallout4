#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class BSGeometrySegmentData;
class BSSegmentDataStorage;
class BSSubIndexTriShape;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSSegmentDataStorage : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(BSSegmentDataStorage *, NiCloningProcess &);
    BSSegmentDataStorage(BSGeometrySegmentData *apData);
    virtual ~BSSegmentDataStorage();
    const NiPointer<BSGeometrySegmentData> & QSegmentData() const { return spSegmentData; }
    void ApplyTo(BSSubIndexTriShape *apTarget) const;
    static void Restore(BSSubIndexTriShape *apObject);
    static bool HasExtra(BSSubIndexTriShape *apObject);
    static const BSSegmentDataStorage *Get(BSSubIndexTriShape *apObject);
    static const BSFixedString & Tag() { return TagS; }
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString TagS;
    NiPointer<BSGeometrySegmentData> spSegmentData;
};
