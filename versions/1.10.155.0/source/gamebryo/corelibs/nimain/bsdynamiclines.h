#pragma once
#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/bslines.h"

class BSDynamicLines;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSDynamicLines : public BSLines {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSDynamicLines *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    BSDynamicLines();
    BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount, unsigned int auiDynamicBufferSize);
    virtual ~BSDynamicLines();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void *LockDynamicData();
    void UnlockDynamicData();
    void SetDynamicDataSize(unsigned int auiDynamicDataSize);
    unsigned int QDynamicDataSize() const { return uiDynamicDataSize; }
    void UpdateDynamicPositions(NiPoint3 *apPositions, bool abComputeBound);
    void UpdateDynamicColors(NiColorA *apColors);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int uiDynamicDataSize;
    BSSpinLock DynamicDataAccessSpinLock;
    void *pDynamicData;
};
