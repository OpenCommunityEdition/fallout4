#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class BSDistantObjectInstanceDataBlock;
class NiCloningProcess;
class NiRTTI;
class NiStream;

class BSDistantObjectInstanceDataBlock : public NiObject {
public:
    struct Instance {
        float pos[3];
        float scale;
        float orientation[4];
    };
private:
    BSDistantObjectInstanceDataBlock(const BSDistantObjectInstanceDataBlock &);
public:
    BSDistantObjectInstanceDataBlock();
    BSDistantObjectInstanceDataBlock(unsigned int auiObject, unsigned int auiInstanceCount);
    virtual ~BSDistantObjectInstanceDataBlock();
    void SetInstance(unsigned int auiIndex, const BSDistantObjectInstanceDataBlock::Instance &aData, unsigned int auiID);
    unsigned int QObject() const { return uiObject; }
    unsigned int QInstanceCount() const { return uiInstanceCount; }
    unsigned short *QInstanceData() { return reinterpret_cast<unsigned short *>(pData); }
    unsigned int * QIDs() { return pIDs; }
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSDistantObjectInstanceDataBlock *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
private:
    BSDistantObjectInstanceDataBlock & operator=(const BSDistantObjectInstanceDataBlock &);
public:
    static const NiRTTI ms_RTTI;
private:
    BSDistantObjectInstanceDataBlock::Instance *pData;
    unsigned int *pIDs;
    unsigned int uiInstanceCount;
    unsigned int uiObject;
};
