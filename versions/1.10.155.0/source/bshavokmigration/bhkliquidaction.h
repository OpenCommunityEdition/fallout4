#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "bshavokmigration/hkliquidaction.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkpAction;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTList;
template <class T> class BSTListHeapAllocator;
template <class T> class NiTPrimitiveArray;

struct hkLiquidActionCinfo : public hkUnaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkLiquidActionCinfo() :
        fInitialStickForce(5000.0f),
        fStickStrength(15.0f),
        fNeighborDistance(64.0f),
        fNeighborStrength(15.0f) {}
    void WriteCInfo(NiStream &arStream) const;
    float fInitialStickForce;
    float fStickStrength;
    float fNeighborDistance;
    float fNeighborStrength;
};

class bhkLiquidAction : public bhkUnaryAction {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkLiquidAction(const hkLiquidActionCinfo &);
    bhkLiquidAction() :
        pTargetObject(0),
        fNeighborDistance(0.0f),
        fNeighborStrength(0.0f),
        fInitialStickForce(0.0f),
        fStickStrength(0.0f),
        StickPoint(NiPoint3::ZERO),
        StickNormal(NiPoint3::ZERO),
        bFirstUpdate(true) {
        ++iCount;
    }
    virtual ~bhkLiquidAction();
    void SetTargetObject(NiAVObject *apObject);
    NiAVObject *GetTargetObject() { return pTargetObject; }
    virtual void Update(float afDelta);
    hkLiquidAction *Gethk() const { return static_cast<hkLiquidAction *>(phkObject); }
    hkLiquidAction *operator*() const { return Gethk(); }
    hkLiquidActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkLiquidActionCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkLiquidActionCinfo); }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    static bhkLiquidAction *Getbhk(const hkpAction *);
protected:
    void CopyCinfo(hkLiquidActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
    static BSTHashMap<NiAVObject *, BSTList<bhkLiquidAction *, BSTListHeapAllocator> *, BSTDefaultScatterTable> LiquidListMap;
    NiAVObject *pTargetObject;
    float fNeighborDistance;
    float fNeighborStrength;
    float fInitialStickForce;
    float fStickStrength;
    NiPoint3 StickPoint;
    NiPoint3 StickNormal;
    bool bFirstUpdate;
};
