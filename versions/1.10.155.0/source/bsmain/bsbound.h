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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSBound * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSBound(const NiPoint3 &, const NiPoint3 &);
    BSBound();
    void SetCenter(const NiPoint3 & arCenter);
    void SetExtents(const NiPoint3 & arExtents);
    const NiPoint3 & GetCenter() const;
    const NiPoint3 & GetExtents() const;
    void GetBoundMin(NiPoint3 & arPoint) const;
    void GetBoundMax(NiPoint3 & arPoint) const;
    NiPoint3 & GetPoint(unsigned int, NiPoint3 &) const;
    NiPoint3 operator[](unsigned int);
    static BSBound * Find(const NiObjectNET * apObject);
    static const BSFixedString & Tag();
    virtual bool KeepForExport() const;
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    NiPoint3 Center;  // 0x18
    NiPoint3 Extents;  // 0x24
};
