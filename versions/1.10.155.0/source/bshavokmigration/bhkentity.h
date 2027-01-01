#pragma once
#include "bshavokmigration/bhkworldobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/common/hkpmaterial.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"

class NiRTTI;
class NiStream;
class hkpContactListener;
class hkpEntityActivationListener;
class hkpEntityListener;
class hkpMaterial;
class hkpSimulationIsland;
class hkpWorldObject;
template <class T> class NiTPrimitiveArray;

struct hkEntityCinfo : public hkWorldObjectCinfo {
    hkEntityCinfo() : m_collisionResponse(hkpMaterial::RESPONSE_SIMPLE_CONTACT), m_processContactCallbackDelay(0xffff) {}
    void WriteCInfo(NiStream &arStream) const;
    hkEnum<hkpMaterial::ResponseType, signed char> m_collisionResponse;
    unsigned short m_processContactCallbackDelay;
};

class bhkEntity : public bhkWorldObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkEntity() {}
    hkpEntity *Gethk() const { return static_cast<hkpEntity *>(phkObject); }
    hkpEntity *operator*() const { return Gethk(); }
    virtual ~bhkEntity();
    hkEntityCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkEntityCinfo &>(CreateCinfo(bc));
    }
    void AddEntityListener(hkpEntityListener *);
    void RemoveEntityListener(hkpEntityListener *);
    void AddEntityActivationListener(hkpEntityActivationListener *);
    void RemoveEntityActivationListener(hkpEntityActivationListener *);
    void AddContactListener(hkpContactListener *);
    void RemoveContactListener(hkpContactListener *);
    unsigned short GetContactPointCallbackDelay();
    void SetContactPointCallbackDelay(unsigned short);
    hkpSimulationIsland *GetSimulationIsland();
    hkpMaterial &GetMaterial();
    bool IsFixed();
    bool IsActive();
    void Deactivate();
    void ForceActivate();
    static bhkEntity *Getbhk(const hkpWorldObject *apEnt);
    virtual void Kill();
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool Remove();
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
