#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSTArrayHeapAllocator;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTimeController;
class bhkExtraData;

class bhkExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkExtraData *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkExtraData();
    virtual ~bhkExtraData();
    virtual void ProcessClone(NiCloningProcess &arCloneData);
    void PrependController(NiTimeController *apController);
    void SetControllers(NiTimeController *apController);
    void RemoveController(NiTimeController *apController);
    void Update(float afTime);
    unsigned int GetNumControllers() const;
    void RemoveAllControllers();
    NiTimeController *GetController(unsigned int aiIndex) const;
    static const char *Tag();
    static void FindAndUpdate(NiObjectNET *, float);
    static bhkExtraData *Find(NiObjectNET *apObject);
    static const NiRTTI ms_RTTI;
    static const char pTag[0];
protected:
    BSTArray<NiPointer<NiTimeController> > pControllerA;
};
