#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkunaryaction.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
class hkpMouseSpringAction;
template <class T> class NiTPrimitiveArray;

struct hkMouseSpringActionCinfo : public hkUnaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkMouseSpringActionCinfo();
    void WriteCInfo(NiStream &arStream) const;
    bhkVector4 m_positionInRbLocal;
    bhkVector4 m_mousePositionInWorld;
    float m_springDamping;
    float m_springElasticity;
    float m_maxRelativeForce;
    float m_objectDamping;
};

class bhkMouseSpringAction : public bhkUnaryAction {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkMouseSpringAction(const hkMouseSpringActionCinfo &arInfo);
    bhkMouseSpringAction();
    virtual ~bhkMouseSpringAction();
    hkpMouseSpringAction *Gethk() const;
    hkpMouseSpringAction *operator*() const;
    hkMouseSpringActionCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    void SetMousePosition(const hkVector4f &);
    void SetMousePosition(const NiPoint3 &);
    void GetMousePositionInWorld(NiPoint3 &);
    void GetMousePositionInWorld(hkVector4f &);
    void GetMousePositionInRBLocal(NiPoint3 &);
    void GetMousePositionInRBLocal(hkVector4f &);
    void SetMaxRelativeForce(float);
    void SetDamping(float);
    void SetElasticity(float);
    void SetObjectDamping(float);
    float GetDamping();
    float GetElasticity();
    float GetObjectDamping();
    static bhkMouseSpringAction *Getbhk(const hkpAction *);
protected:
    void CopyCinfo(hkMouseSpringActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
