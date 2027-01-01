#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

class BSFixedString;
class BSPSysArrayEmitter;
class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;
class PArrayPoint;
template <class T> class NiPointer;

class PArrayPoint : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(PArrayPoint *pDest, NiCloningProcess &arCloneData);
    PArrayPoint() : NiExtraData(TagS) {}
    static NiObject *CreateObject();
    static const BSFixedString &Tag() { return TagS; }
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
};

class BSPSysArrayEmitter : public NiPSysVolumeEmitter {
public:
    enum PARTICLEARRAYTYPE {
        PAT_VERTICES,
        PAT_SPECIFICOBJS,
        PAT_NODES,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSPSysArrayEmitter *apDest, NiCloningProcess &arCloneData);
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
    BSPSysArrayEmitter();
public:
    BSPSysArrayEmitter(const char *apName, NiAVObject *apEmitter, BSPSysArrayEmitter::PARTICLEARRAYTYPE aeType, float afSpeed, float afSpeedV, float afDeclination, float afDeclinationV, float afPlanarAngle, float afPlanarAngleV, NiColorA aInitialColor, float afInitialRadius, float afLifeSpan, float afLifeSpanV, float afRadiusV);
    void SetArrayType(BSPSysArrayEmitter::PARTICLEARRAYTYPE);
    BSPSysArrayEmitter::PARTICLEARRAYTYPE GetArrayType() { return eType; }
    virtual void SetEmitterObj(NiAVObject *apEmitter);
    virtual void ProcessClone(NiCloningProcess &arCloneData);
    void SetupArray();
    NiNode *Add(NiAVObject *apObject);
    void ClearAll();
protected:
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform &, NiPoint3 &, NiPoint3 &);
    virtual void PostLinkObject(NiStream &arStream);
    void SetObjectPointers(NiAVObject *apObject);
    void GetAPoint(NiPoint3 &arPos, NiPoint3 &arVel);
    void GetPointFromObject(NiAVObject *pObject, NiPoint3 &arPos, NiPoint3 &arVel);
    void GetPointFromGeometry(NiAVObject *pObject, NiPoint3 &arPos, NiPoint3 &arVel);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSPSysArrayEmitter::PARTICLEARRAYTYPE eType;
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;
#ifdef BETAVERSION
protected:
    char *GetViewerString(const char *apPrefix, BSPSysArrayEmitter::PARTICLEARRAYTYPE aeType);
#endif
};
