#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
class TESObjectREFR;
class bhkNPCollisionObject;
template <int T, int U> class BSUntypedPointerHandle;
namespace TESObjectREFRSync { class REFRSyncController; }

namespace TESObjectREFRSync {

class REFRSyncController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(TESObjectREFRSync::REFRSyncController *pDest, NiCloningProcess &arCloneData);
private:
    REFRSyncController();
public:
    REFRSyncController(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahSource, NiAVObject *apSourceObject, bhkNPCollisionObject *apSource, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, NiAVObject *apTarget, const NiTransform &arTrans, bool abSyncTranslation);
    virtual ~REFRSyncController();
    virtual void Update(NiUpdateData &arUpdateData);
    virtual bool TargetIsRequiredType() const;
    NiAVObject *GetAVTarget() const;
    static TESObjectREFRSync::REFRSyncController *Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, NiAVObject *apTarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahSource, NiAVObject *apSource, const NiTransform &arOffsetC, bool abSyncRigidBody, bool abSyncTranslation);
    static bool Remove(NiAVObject *apTarget);
    static const NiRTTI ms_RTTI;
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSource;
    NiPointer<NiAVObject> spSourceObject;
    NiPointer<bhkNPCollisionObject> spSource;
    NiTransform ExtraTrans;
    bool bSyncTranslation;
};

}  // namespace TESObjectREFRSync
