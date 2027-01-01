#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiRTTI;
class NiStream;

class NiAdditionalGeometryData : public NiObject {
public:
    class NiAGDDataStream {
    protected:
        void SetField(unsigned char, unsigned char, unsigned char);
        unsigned char GetField(unsigned char, unsigned char) const;
        void SetBit(bool bVal, unsigned char uMask);
        bool GetBit(unsigned char uMask) const;
    public:
        NiAGDDataStream();
        void SetConsistency(NiGeometryData::Consistency eConsistency);
        NiGeometryData::Consistency GetConsistency() const;
        void SetKeep(bool bKeep);
        bool GetKeep() const;
        void LoadBinary(NiStream &kStream);
        void SaveBinary(NiStream &kStream);
        bool IsEqual(const NiAGDDataStream *pkOther);
        void FillInByteSizeArray(unsigned int *pauiDataArray, unsigned int &uiIndex, unsigned int uiArraySize);
    protected:
        NiGeometryData::Consistency ConvertToConsistency(unsigned char ucFlags) const;
        unsigned char ConvertFromConsistency(NiGeometryData::Consistency eConsistency) const;
        NiTFlags<unsigned char, NiAGDDataStream> m_uFlags;
    public:
        unsigned char m_uiType;
        unsigned char m_uiUnitSize;
        unsigned char m_uiStride;
        unsigned int m_uiTotalSize;
        unsigned int m_uiBlockOffset;
    };
    class NiAGDDataBlock {
    public:
        NiAGDDataBlock();
        void LoadBinary(NiStream &kStream, NiAGDDataStream *pkDataStreams, unsigned int uiNumStreams, unsigned short usVertexCount);
        void SaveBinary(NiStream &kStream, NiAGDDataStream *pkDataStreams, unsigned int uiNumStreams, unsigned short usVertexCount);
        bool IsEqual(const NiAGDDataBlock *pkOther);
        unsigned char *AllocateBuffer(unsigned int uiBufferSize);
        void FreeBuffer();
        unsigned int m_uiDataBlockSize;
        unsigned char *m_pucDataBlock;
        bool m_bOwnData;
        bool m_bBSHeap;
        bool m_bIsTempData;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiAdditionalGeometryData();
public:
    NiAdditionalGeometryData(unsigned short, unsigned int);
    NiAdditionalGeometryData(unsigned short);
    virtual ~NiAdditionalGeometryData();
    unsigned short GetVertexCount();
    bool GetVBReady() const { return bIsBSPackedAGD; }
    bool SetDataBlock(unsigned char *pucData, unsigned int uiTotalSize, bool bCopyData);
    const unsigned char *GetDataBlock(unsigned int &uiBlockSize);
    unsigned char *LockDataBlock(unsigned int &uiBlockSize);
    void UnlockDataBlock();
    bool RemoveDataBlock(bool bRemoveAssociatedStreams);
    void SetDataStreamCount(unsigned int uiCount);
    unsigned int GetDataStreamCount();
    bool SetDataStream(unsigned int uiStreamIndex, unsigned int uiBlockOffset, unsigned int uiType, unsigned short usCount, unsigned int uiUnitSize, unsigned int uiStride);
    bool GetDataStream(unsigned int uiStreamIndex, unsigned char *&pucData, unsigned int &uiType, unsigned short &usCount, unsigned int &uiTotalSize, unsigned int &uiUnitSize, unsigned int &uiStride);
    bool RemoveDataStream(unsigned int uiStreamIndex);
    bool SetConsistency(unsigned int uiStreamIndex, NiGeometryData::Consistency eConsistency);
    bool GetConsistency(unsigned int uiStreamIndex, NiGeometryData::Consistency &eConsistency) const;
    bool SetKeep(unsigned int uiStreamIndex, bool bKeep);
    bool GetKeep(unsigned int uiStreamIndex, bool &bKeep) const;
    void IncRevisionID() { ++m_uiRevID; }
    unsigned int GetRevisionID() const;
    void SetRevisionID(unsigned int);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream *m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;
};
