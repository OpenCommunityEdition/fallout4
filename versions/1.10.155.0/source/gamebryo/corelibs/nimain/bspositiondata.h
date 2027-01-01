#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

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
        unsigned int VertexSize;  // 0x0
        unsigned int PositionOffset;  // 0x4
        unsigned int NormalOffset;  // 0x8
        unsigned int SkinDataOffset;  // 0xc
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(NiExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSPositionData(unsigned int auiSize, unsigned int auiSkinningDataSize);
    BSPositionData();
    virtual ~BSPositionData();
    const unsigned short * QData() const;
    unsigned short * QDataForWrite();
    unsigned int QSize() const;
    const void * QSkinningData() const;
    void * QSkinningDataForWrite();
    unsigned int QSkinningDataSize() const;
    static BSPositionData * CreateFromEarlyVersion(BSGeometry & arGeom, NiStream & arStream);
    static const BSPositionData * Find(const NiObjectNET * apObject);
    void RemoveFrom(NiObjectNET &);
    static const BSFixedString & Tag();
    static BSPositionData * CreateFromVertexIndexData(void * apVertexData, unsigned short * apIndexData, unsigned int aNumVertex, unsigned int aNumIndices, const BSPositionData::VertexDescInfo & arVertexDesc, bool aHasSkinData);
    virtual bool KeepForExport() const;
    void IncUsers();
    void DecUsers();
    unsigned int QUsers() const;
protected:
    void LoadData(NiStream & arStream, unsigned int auiSize);
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    unsigned short * pData;  // 0x18
    unsigned short * pSkinningData;  // 0x20
    unsigned int uiSize;  // 0x28
    unsigned int uiSkinningDataSize;  // 0x2c
    unsigned int uiUsers;  // 0x30
};
