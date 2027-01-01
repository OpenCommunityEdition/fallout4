#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class BSDistantObjectInstanceDataBlock;
class NiCloningProcess;
class NiRTTI;
class NiStream;

class BSDistantObjectInstanceDataBlock : public NiObject {
public:
    struct Instance {
        float pos[3];  // 0x0
        float scale;  // 0xc
        float orientation[4];  // 0x10
    };
private:
    BSDistantObjectInstanceDataBlock(const BSDistantObjectInstanceDataBlock &);
public:
    BSDistantObjectInstanceDataBlock();
    BSDistantObjectInstanceDataBlock(unsigned int auiObject, unsigned int auiInstanceCount);
    virtual ~BSDistantObjectInstanceDataBlock();
    void SetInstance(unsigned int auiIndex, const BSDistantObjectInstanceDataBlock::Instance & aData, unsigned int auiID);
    unsigned int QObject() const { return uiObject; }
    unsigned int QInstanceCount() const { return uiInstanceCount; }
    unsigned short * QInstanceData();
    unsigned int * QIDs() { return pIDs; }
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSDistantObjectInstanceDataBlock * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
private:
    BSDistantObjectInstanceDataBlock & operator=(const BSDistantObjectInstanceDataBlock &);
public:
    static const NiRTTI ms_RTTI;
private:
    BSDistantObjectInstanceDataBlock::Instance * pData;  // 0x10
    unsigned int * pIDs;  // 0x18
    unsigned int uiInstanceCount;  // 0x20
    unsigned int uiObject;  // 0x24
};
