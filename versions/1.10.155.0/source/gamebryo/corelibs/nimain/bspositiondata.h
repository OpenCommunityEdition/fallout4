#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"

class BSFixedString;
class BSGeometry;
class BSPositionData;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class BSPositionData : public NiExtraData {
public:
    struct VertexDescInfo {
        unsigned int VertexSize;
        unsigned int PositionOffset;
        unsigned int NormalOffset;
        unsigned int SkinDataOffset;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    BSPositionData(unsigned int auiSize, unsigned int auiSkinningDataSize);
    BSPositionData() : NiExtraData(TagS), pData(0), pSkinningData(0), uiSize(0), uiSkinningDataSize(0), uiUsers(1) {}
    virtual ~BSPositionData();
    const unsigned short *QData() const { return pData; }
    unsigned short *QDataForWrite() { return pData; }
    unsigned int QSize() const { return uiSize; }
    const void *QSkinningData() const { return pSkinningData; }
    void *QSkinningDataForWrite() { return pSkinningData; }
    unsigned int QSkinningDataSize() const { return uiSkinningDataSize; }
    static BSPositionData *CreateFromEarlyVersion(BSGeometry &arGeom, NiStream &arStream);
    static const BSPositionData *Find(const NiObjectNET *apObject) { return apObject ? (BSPositionData *)apObject->GetExtraData(TagS) : 0; }
    void RemoveFrom(NiObjectNET &);
    static const BSFixedString &Tag() { return TagS; }
    static BSPositionData *CreateFromVertexIndexData(void *apVertexData, unsigned short *apIndexData, unsigned int aNumVertex, unsigned int aNumIndices, const VertexDescInfo &arVertexDesc, bool aHasSkinData);
    virtual bool KeepForExport() const { return true; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void IncUsers() { ++uiUsers; }
    void DecUsers() { --uiUsers; }
    unsigned int QUsers() const { return uiUsers; }
protected:
    void LoadData(NiStream &arStream, unsigned int auiSize);
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    unsigned short *pData;
    unsigned short *pSkinningData;
    unsigned int uiSize;
    unsigned int uiSkinningDataSize;
    unsigned int uiUsers;
};
