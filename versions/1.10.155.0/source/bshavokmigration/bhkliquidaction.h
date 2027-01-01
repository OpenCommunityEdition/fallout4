#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkLiquidAction;
class hkSerializableCinfo;
class hkpAction;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTList;
template <class T> class BSTListHeapAllocator;
template <class T> class NiTPrimitiveArray;

struct hkLiquidActionCinfo : public hkUnaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkLiquidActionCinfo();
    void WriteCInfo(NiStream &arStream) const;
    float fInitialStickForce;
    float fStickStrength;
    float fNeighborDistance;
    float fNeighborStrength;
};

class bhkLiquidAction : public bhkUnaryAction {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkLiquidAction(const hkLiquidActionCinfo &);
    bhkLiquidAction();
    virtual ~bhkLiquidAction();
    void SetTargetObject(NiAVObject *apObject);
    NiAVObject *GetTargetObject();
    virtual void Update(float afDelta);
    hkLiquidAction *Gethk() const;
    hkLiquidAction *operator*() const;
    hkLiquidActionCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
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
