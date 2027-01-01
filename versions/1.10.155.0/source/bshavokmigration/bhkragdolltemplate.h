#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
struct hkConstraintCinfo;
template <class T> class NiPointer;

class bhkRagdollTemplateData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    bhkRagdollTemplateData(const BSFixedString &, const unsigned int);
    bhkRagdollTemplateData() {}
    virtual ~bhkRagdollTemplateData();
    const BSFixedString &QObjectName() const { return ObjectName; }
    const unsigned int QNumConstraints() const { return ConstraintsA.QSize(); }
    const float QRBMass();
    const float QRBRestitution();
    const float QRBFriction();
    const float QRBRadius();
    const unsigned int QRBMaterial();
    void SetObjectName(const BSFixedString &arObjectName);
    void SetRBMass(float afRBMass) { fRBMass = afRBMass; }
    void SetRBRestitution(float afRBRestitution) { fRBRestitution = afRBRestitution; }
    void SetRBFriction(float afRBFriction) { fRBFriction = afRBFriction; }
    void SetRBRadius(float afRBRadius) { fRBRadius = afRBRadius; }
    void SetRBMaterial(unsigned int auiRBMaterial) { uiRBMaterial = auiRBMaterial; }
    void AddConstraint(hkConstraintCinfo *apConstraint);
    void AddConstraintType(hkpConstraintData::ConstraintType aeConstraintType);
    void ReplaceRagdollData(NiAVObject *apObj, float afScale);
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString ObjectName;
    BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator> ConstraintsA;
    BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator> ConstraintTypeA;
    float fRBMass;
    float fRBRestitution;
    float fRBFriction;
    float fRBRadius;
    unsigned int uiRBMaterial;
};

class bhkRagdollTemplate : public NiExtraData {
public:
    virtual void CopyMembers(bhkRagdollTemplate *pDest, NiCloningProcess &arCloneData);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiExtraData *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    bhkRagdollTemplate();
    virtual ~bhkRagdollTemplate();
    bhkRagdollTemplateData *GetRagdollTemplateData(unsigned int) const;
    unsigned int QNumTemplates() { return RagdollTemplateA.QSize(); }
    bool ExtractRagdollTemplate(NiAVObject *apObj);
    static const NiRTTI ms_RTTI;
    static const char pTag[0];
protected:
    BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator> RagdollTemplateA;
};
