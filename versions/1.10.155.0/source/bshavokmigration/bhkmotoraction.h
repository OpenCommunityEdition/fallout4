#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/utilities/actions/motor/hkpmotoraction.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
template <class T> class NiTPrimitiveArray;

struct hkMotorActionCinfo : public hkUnaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkMotorActionCinfo() : m_spinRate(0.0f), m_gain(2.0f), m_active(true) {}
    void WriteCInfo(NiStream &arStream) const;
    bhkVector4 m_axis;
    float m_spinRate;
    float m_gain;
    hkBool m_active;
};

class bhkMotorAction : public bhkUnaryAction {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkMotorAction(const hkMotorActionCinfo &);
    bhkMotorAction() { ++iCount; }
    virtual ~bhkMotorAction();
    hkpMotorAction *Gethk() const { return static_cast<hkpMotorAction *>(phkObject); }
    hkpMotorAction *operator*() const { return Gethk(); }
    hkMotorActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkMotorActionCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkMotorActionCinfo); }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    float GetSpinRate();
    float GetGain();
    const hkVector4f &GethkAxis();
    void SetSpinRate(float);
    void SetGain(float);
    void SetAxis(hkVector4f &);
    void SetActivation(bool);
    static bhkMotorAction *Getbhk(const hkpAction *);
protected:
    void CopyCinfo(hkMotorActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
