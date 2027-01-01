#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiAdditionalGeometryData.inl"

class NiRTTI;
class NiStream;

class NiAdditionalGeometryData : public NiObject {
public:
    class NiAGDDataStream {
    protected:
        enum {
            KEEP_MASK = 0x1,
            CONSISTENCY_MASK = 0x6,
            CONSISTENCY_MUTABLE = 0x2,
            CONSISTENCY_STATIC = 0x3,
        };

        void SetField(unsigned char uVal, unsigned char uMask, unsigned char uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
        unsigned char GetField(unsigned char uMask, unsigned char uPos) const { return m_uFlags.GetField(uMask, uPos); }
        void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }
        bool GetBit(unsigned char uMask) const { return m_uFlags.GetBit(uMask); }
    public:
        NiAGDDataStream() : m_uFlags(0), m_uiType(0), m_uiUnitSize(0), m_uiStride(0), m_uiTotalSize(0), m_uiBlockOffset(0) {
            SetConsistency(NiGeometryData::MUTABLE);
        }
        void SetConsistency(NiGeometryData::Consistency eConsistency) {
            SetField(ConvertFromConsistency(eConsistency), CONSISTENCY_MASK, 0);
        }
        NiGeometryData::Consistency GetConsistency() const { return ConvertToConsistency(GetField(CONSISTENCY_MASK, 0)); }
        void SetKeep(bool bKeep) { SetBit(bKeep, KEEP_MASK); }
        bool GetKeep() const { return GetBit(KEEP_MASK); }
        void LoadBinary(NiStream &kStream);
        void SaveBinary(NiStream &kStream);
        bool IsEqual(const NiAGDDataStream *pkOther);
        void FillInByteSizeArray(unsigned int *pauiDataArray, unsigned int &uiIndex, unsigned int uiArraySize);
    protected:
        NiGeometryData::Consistency ConvertToConsistency(unsigned char ucFlags) const {
            switch (ucFlags) {
            case CONSISTENCY_MUTABLE:
                return NiGeometryData::MUTABLE;
            case CONSISTENCY_STATIC:
                return NiGeometryData::STATIC;
            default:
                BSASSERT(70, false, "Invalid consistency found!");
                return NiGeometryData::STATIC;
            }
        }
        unsigned char ConvertFromConsistency(NiGeometryData::Consistency eConsistency) const {
            switch (eConsistency) {
            case NiGeometryData::MUTABLE:
                return CONSISTENCY_MUTABLE;
            case NiGeometryData::STATIC:
                return CONSISTENCY_STATIC;
            default:
                BSASSERT(86, false, "Invalid consistency found!");
                return CONSISTENCY_STATIC;
            }
        }
        NiTFlags<unsigned char, NiAGDDataStream> m_uFlags;
    public:
        unsigned char m_uiType;
        unsigned char m_uiUnitSize;
        unsigned char m_uiStride;
        unsigned int m_uiTotalSize;
        unsigned int m_uiBlockOffset;
#ifdef BETAVERSION
    public:
        void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    };
    class NiAGDDataBlock {
    public:
        NiAGDDataBlock() : m_uiDataBlockSize(0), m_pucDataBlock(nullptr), m_bOwnData(false), m_bBSHeap(false), m_bIsTempData(false) {}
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
#ifdef BETAVERSION
    public:
        void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiAdditionalGeometryData() {
        m_uiRevID = 0;
        m_usVertexCount = 0;
        m_uiDataStreamCount = 0;
        bIsBSPackedAGD = false;
        m_pkDataStreamEntries = nullptr;
    }
public:
    NiAdditionalGeometryData(unsigned short, unsigned int);
    NiAdditionalGeometryData(unsigned short);
    virtual ~NiAdditionalGeometryData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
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
