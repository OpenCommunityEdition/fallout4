#pragma once
#include "gamebryo/corelibs/nimain/nifloatsextradata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSEyeCenterExtraData;
class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSEyeCenterExtraData : public NiFloatsExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSEyeCenterExtraData * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSEyeCenterExtraData(const NiPoint3 * apCenter0, const NiPoint3 * apCenter1);
    BSEyeCenterExtraData() {}
    const NiPoint3 * QData(unsigned int auiIndex) const { return &reinterpret_cast<const NiPoint3 *>(m_pfValue)[auiIndex]; }
    virtual bool KeepForExport() const { return true; }
    static const NiRTTI ms_RTTI;
    static BSFixedString Key;
};
