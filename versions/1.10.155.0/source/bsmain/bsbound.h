#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSBound;
class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class BSBound : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSBound *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSBound(const NiPoint3 &, const NiPoint3 &);
    BSBound() :
        NiExtraData(TagS) {
        Center.x = NiPoint3::ZERO.x;
        Center.y = NiPoint3::ZERO.y;
        Center.z = NiPoint3::ZERO.z;
        Extents.x = NiPoint3::ZERO.x;
        Extents.y = NiPoint3::ZERO.y;
        Extents.z = NiPoint3::ZERO.z;
    }
    void SetCenter(const NiPoint3 &arCenter) {
        Center.x = arCenter.x;
        Center.y = arCenter.y;
        Center.z = arCenter.z;
    }
    void SetExtents(const NiPoint3 &arExtents) {
        Extents.x = arExtents.x;
        Extents.y = arExtents.y;
        Extents.z = arExtents.z;
    }
    const NiPoint3 & GetCenter() const { return Center; }
    const NiPoint3 & GetExtents() const { return Extents; }
    void GetBoundMin(NiPoint3 &arPoint) const {
        arPoint.x = Center.x;
        arPoint.y = Center.y;
        arPoint.z = Center.z;
        arPoint.x = arPoint.x - Extents.x;
        arPoint.y = arPoint.y - Extents.y;
        arPoint.z = arPoint.z - Extents.z;
    }
    void GetBoundMax(NiPoint3 &arPoint) const {
        arPoint.x = Center.x;
        arPoint.y = Center.y;
        arPoint.z = Center.z;
        arPoint.x = Extents.x + arPoint.x;
        arPoint.y = Extents.y + arPoint.y;
        arPoint.z = Extents.z + arPoint.z;
    }
    NiPoint3 &GetPoint(unsigned int, NiPoint3 &) const;
    NiPoint3 operator[](unsigned int);
    static BSBound *Find(const NiObjectNET *apObject);
    static const BSFixedString & Tag() { return TagS; }
    virtual bool KeepForExport() const { return true; }
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    NiPoint3 Center;
    NiPoint3 Extents;
};
