#pragma once
#include "bshavokmigration/bhkbinaryaction.h"
#include "bshavokmigration/bhkmigrationconvert.h"

class NiCloningProcess;
class NiObject;
class NiQuaternion;
class NiRTTI;
class NiStream;
class hkQuaternionf;
class hkSerializableCinfo;
class hkpAction;
class hkpAngularDashpotAction;
template <class T> class NiTPrimitiveArray;

struct hkAngularDashpotActionCinfo : public hkBinaryActionCinfo {
    hkAngularDashpotActionCinfo();
    void WriteCInfo(NiStream &arStream) const;
    __declspec(align(16)) bhkVector4 m_rotation;
    float m_strength;
    float m_damping;
};

class bhkAngularDashpotAction : public bhkBinaryAction {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkAngularDashpotAction(const hkAngularDashpotActionCinfo &);
    bhkAngularDashpotAction();
    virtual ~bhkAngularDashpotAction();
    hkpAngularDashpotAction *Gethk() const;
    hkpAngularDashpotAction *operator*() const;
    hkAngularDashpotActionCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    static bhkAngularDashpotAction *Getbhk(const hkpAction *);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    const hkQuaternionf &GethkRotation();
    const void GetRotation(NiQuaternion &);
    void SetRotation(NiQuaternion &);
    void SetRotation(hkQuaternionf &);
    float GetStrength();
    void SetStrength(float);
    float GetDamping();
    void SetDamping(float);
protected:
    void CopyCinfo(hkAngularDashpotActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
