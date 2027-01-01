#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "havok/physics2012/utilities/actions/mousespring/hkpmousespringaction.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
template <class T> class NiTPrimitiveArray;

struct hkMouseSpringActionCinfo : public hkUnaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkMouseSpringActionCinfo() :
        m_springDamping(0.5f),
        m_springElasticity(0.3f),
        m_maxRelativeForce(250.0f),
        m_objectDamping(0.95f) {}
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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkMouseSpringAction(const hkMouseSpringActionCinfo &arInfo);
    bhkMouseSpringAction() { ++iCount; }
    virtual ~bhkMouseSpringAction();
    hkpMouseSpringAction *Gethk() const { return static_cast<hkpMouseSpringAction *>(phkObject); }
    hkpMouseSpringAction *operator*() const { return Gethk(); }
    hkMouseSpringActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkMouseSpringActionCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkMouseSpringActionCinfo); }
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
