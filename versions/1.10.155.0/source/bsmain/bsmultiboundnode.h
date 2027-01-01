#pragma once
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSMultiBound;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSOcclusionShape;
class NiAVObject;
class NiBound;
class NiCloningProcess;
class NiCullingProcess;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSMultiBoundNode : public BSNiNode {
public:
    virtual BSMultiBoundRoom *GetMultiBoundRoom();
    virtual bool QPointWithin(const NiPoint3 &aPoint);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound &aTargetBound);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound &aTargetBound);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSMultiBoundNode *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSMultiBoundNode(NiNode *apNode);
    BSMultiBoundNode();
    virtual ~BSMultiBoundNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual void OnVisible(NiCullingProcess &kCuller);
    BSMultiBound *QMultiBound() { return spMultiBound; }
    void SetMultiBound(BSMultiBound *apMultiBound);
    BSCullingProcess::BSCPCullingType QCullingMode() { return CullingMode; }
    void SetCullingMode(BSCullingProcess::BSCPCullingType aCullingMode) { CullingMode = aCullingMode; }
    bool VisibleAgainstActiveOccluders(NiPoint3 &akViewPoint, NiCullingProcess &akCuller, BSOcclusionShape *apOccluder);
    virtual void UpdateWorldBound();
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateUpwardPass(NiUpdateData &arData);
    BSMultiBoundShape::BSMBCullResult QCullResult() {
        if (spMultiBound)
            return spMultiBound->QCullResult();
        return BSMultiBoundShape::BS_CULL_UNTESTED;
    }
    static BSMultiBoundNode *FindMultiboundNode(NiAVObject *apObject);
    float QLastAccumTime();
    void SetLastAccumTime(float afTime) { fLastAccumTime = afTime; }
    static const NiRTTI ms_RTTI;
#ifdef BETAVERSION
    static bool bOverrideMultibounds;
#endif
protected:
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};
