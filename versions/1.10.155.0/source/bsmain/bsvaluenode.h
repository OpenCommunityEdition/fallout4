#pragma once
#include "bsmain/bsninode.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSValueNode;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSValueNode : public BSNiNode {
public:
    virtual bool ParseNameForValue();
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSValueNode *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
protected:
    void SetField(unsigned char, unsigned char, unsigned char);
    unsigned char GetField(unsigned char, unsigned char) const;
    void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned char uMask) const { return (m_uFlags.QFlags() & uMask) != 0; }
public:
    BSValueNode(NiNode *apNode);
    BSValueNode();
    int QValue() { return iValue; }
    void SetValue(int aiVal) { iValue = aiVal; }
    virtual void SetAppCulled(bool bAppCulled);
    void ReserveAssociatedObject(NiObject *apObject);
    void SetBillboardWorldZ(bool abBillboard) { m_uFlags.SetBit(abBillboard, 1); }
    bool GetBillboardWorldZ() { return (m_uFlags.QFlags() & 1) != 0; }
    void SetUsePlayerAdjust(bool abTF) { m_uFlags.SetBit(abTF, 2); }
    bool GetUsePlayerAdjust() { return ((static_cast<unsigned int>(m_uFlags) >> 1) & 1) != 0; }
protected:
    virtual void UpdateWorldData(NiUpdateData *apData);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned char, BSValueNode> m_uFlags;
    int iValue;
    NiPointer<NiObject> spReservedObject;
};
