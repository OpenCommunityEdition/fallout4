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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSSegmentDataStorage *, NiCloningProcess &);
    BSSegmentDataStorage(BSGeometrySegmentData * apData);
    virtual ~BSSegmentDataStorage();
    const NiPointer<BSGeometrySegmentData> & QSegmentData() const;
    void ApplyTo(BSSubIndexTriShape * apTarget) const;
    static void Restore(BSSubIndexTriShape * apObject);
    static bool HasExtra(BSSubIndexTriShape * apObject);
    static const BSSegmentDataStorage * Get(BSSubIndexTriShape * apObject);
    static const BSFixedString & Tag();
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString TagS;
    NiPointer<BSGeometrySegmentData> spSegmentData;  // 0x18
};
