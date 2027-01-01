#pragma once
#include "bscore/bscorememory.h"
#include "bscore/bscoreutils.h"
#include "bscore/memorydefs.h"
#include "bsresource/bsresourceid.h"

class BSSystemMonitorMessage;
class BSSystemMonitorStackTrace;
template <class T> class BSScrapArray;

class BSSystemMonitorStackTrace {
public:
    BSSystemMonitorStackTrace();
    void EndianConvert();
    unsigned int QNumFrames() const;
    unsigned int QFrame(unsigned int) const;
    void ExecuteTrace(unsigned __int64 auiThreadID);
    void ExecuteTrace();
private:
    static const unsigned int uiMaxFramesS;
    unsigned int uiNumFrames;  // 0x0
    unsigned int FramesA[48];  // 0x4
};

class BSSystemMonitorMessage {
public:
    enum TYPE {
        TYPE_NONE,
        TYPE_TARGET_INFO,
        TYPE_SESSION_NEW,
        TYPE_REQUEST_FPS,
        TYPE_REQUEST_MEMORY_STATS,
        TYPE_REQUEST_SCREEN_SHOT,
        TYPE_REQUEST_MEMORY_CAPTURE,
        TYPE_REPLY_FPS,
        TYPE_REPLY_MEMORY_STATS,
        TYPE_REPLY_MEMORY_CAPTURE_BEGIN,
        TYPE_REPLY_MEMORY_CAPTURE_CONTAINER,
        TYPE_REPLY_MEMORY_CAPTURE_MODULE,
        TYPE_REPLY_MEMORY_CAPTURE_MISC,
        TYPE_REPLY_MEMORY_CAPTURE_ADDRESS_SPACE,
        TYPE_REPLY_MEMORY_CAPTURE_ADDRESS_SPACE_PAGE_STATES,
        TYPE_REPLY_MEMORY_CAPTURE_RESERVE,
        TYPE_REPLY_MEMORY_CAPTURE_POOL,
        TYPE_REPLY_MEMORY_CAPTURE_WALKING_BLOCKS,
        TYPE_REPLY_MEMORY_CAPTURE_OVERLAY_BLOCKS,
        TYPE_REPLY_MEMORY_CAPTURE_END,
        TYPE_VRAM_HEAP_STATS,
        TYPE_VRAM_OBJECT_ALLOCATION,
        TYPE_VRAM_OBJECT_FREE,
        TYPE_VRAM_OBJECT_WRITE,
        TYPE_VRAM_OBJECT_DEFRAGMENT,
        TYPE_VRAM_OBJECT_DEGRADE,
        TYPE_FILE_OP_CAPTURE_BEGIN,
        TYPE_FILE_OP,
        TYPE_FILE_OP_CAPTURE_END,
        TYPE_PAGE_FAULT,
        TYPE_TOGGLE_MEM_OPS,
        TYPE_MEM_OPS,
        TYPE_TEXTURE_INFO_REQUEST,
        TYPE_TEXTURE_INFO_SEND_BEGIN,
        TYPE_TEXTURE_INFO_SEND_END,
        TYPE_TEXTURE_INFO_SEND_PACKET,
        TYPE_MODEL_INFO_REQUEST,
        TYPE_MODEL_INFO_SEND_BEGIN,
        TYPE_MODEL_INFO_SEND_END,
        TYPE_MODEL_INFO_SEND_PACKET,
        TYPE_SCREENSHOT_REQUEST,
        TYPE_SCREENSHOT_SIZE,
        TYPE_SCREENSHOT_DATA,
        TYPE_TOGGLE_CELL_INFO,
        TYPE_CELL_INFO,
        TYPE_FORCE_CRASH,
        TYPE_FORCE_REQUEST_MEM_CAPTURE,
        TYPE_FORCE_REQUEST_MEMALLOC_CAPTURE,
        NUM_TYPES,
    };
    BSSystemMonitorMessage(unsigned int auiMsgSize, BSSystemMonitorMessage::TYPE aeType) {
        uiMsgSize = auiMsgSize;
        eType = aeType;
        uiEndianFlag = 1;
    }
    unsigned int QMsgSize() const { return uiMsgSize; }
    BSSystemMonitorMessage::TYPE QType() const { return eType; }
    static void EndianConvert(BSSystemMonitorMessage & aMessage);
protected:
    void DoEndianConvert();
    unsigned int uiEndianFlag;  // 0x0
    unsigned int uiMsgSize;  // 0x4
    BSSystemMonitorMessage::TYPE eType;  // 0x8
};

class BSSystemMonitorMessageTargetInfo : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageTargetInfo(const char * apcVersionString);
    const char * QVersionString();
protected:
    void DoEndianConvert();
    char cVersionString[32];  // 0xc
};

class BSSystemMonitorMessageNewSession : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageNewSession();
protected:
    void DoEndianConvert();
};

class BSSystemMonitorMessageRequest : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageRequest(BSSystemMonitorMessage::TYPE, unsigned int);
    unsigned int QRequest();
protected:
    void DoEndianConvert();
    unsigned int iRequest;  // 0xc
};

class BSSystemMonitorMessageRequestScreenShot : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageRequestScreenShot(const char *);
    const char * QFilename();
protected:
    void DoEndianConvert();
    char cFilename[512];  // 0xc
};

class BSSystemMonitorMessageReplyFPS : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageReplyFPS(float);
    float QFPS();
protected:
    void DoEndianConvert();
    float fFPS;  // 0xc
};

class BSSystemMonitorMessageReplyMemoryStats : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageReplyMemoryStats(unsigned int, unsigned int);
    unsigned int QTotalSystemMemory();
    unsigned int QTotalSystemMemoryUsed();
protected:
    void DoEndianConvert();
    unsigned int uiTotalSystemMemory;  // 0xc
    unsigned int uiTotalSystemMemoryUsed;  // 0x10
};

class BSSystemMonitorMessageVRAMHeapStats : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageVRAMHeapStats(unsigned int, unsigned int);
    unsigned int QHeapSize();
    unsigned int QHeapStartAddress();
protected:
    void DoEndianConvert();
    unsigned int uiHeapSize;  // 0xc
    unsigned int uiHeapStartAddress;  // 0x10
};

class BSSystemMonitorMessageVRAMAllocation : public BSSystemMonitorMessage {
public:
    enum OBJECT_TYPE {
        OBJECT_TYPE_FRAME_BUFFER,
        OBJECT_TYPE_MICROCODE,
        OBJECT_TYPE_TEXTURE,
        OBJECT_TYPE_VERTEX_BUFFER,
        OBJECT_TYPE_INDEX_BUFFER,
        NUM_OBJECT_TYPES,
    };
    BSSystemMonitorMessageVRAMAllocation(const char *, BSSystemMonitorMessageVRAMAllocation::OBJECT_TYPE, unsigned int, unsigned int, unsigned int, unsigned int);
    const char * QObjectName();
    BSSystemMonitorMessageVRAMAllocation::OBJECT_TYPE QObjectType();
    unsigned int QObjectEffectiveAddress();
    unsigned int QObjectOffsetAddress();
    unsigned int QObjectAlignment();
    unsigned int QObjectSize();
    static const char * QObjectTypeString(BSSystemMonitorMessageVRAMAllocation::OBJECT_TYPE);
protected:
    void DoEndianConvert();
    static const char * stObjectTypeStrings[5];
    char cObjectName[64];  // 0xc
    BSSystemMonitorMessageVRAMAllocation::OBJECT_TYPE eObjectType;  // 0x4c
    unsigned int uiObjectEffectiveAddress;  // 0x50
    unsigned int uiObjectOffsetAddress;  // 0x54
    unsigned int uiObjectAlignment;  // 0x58
    unsigned int uiObjectSize;  // 0x5c
};

class BSSystemMonitorMessageVRAMFree : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageVRAMFree(unsigned int);
    unsigned int QObjectEffectiveAddress();
protected:
    void DoEndianConvert();
    unsigned int uiObjectEffectiveAddress;  // 0xc
};

class BSSystemMonitorMessageVRAMWrite : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageVRAMWrite(unsigned int, unsigned int);
    unsigned int QObjectEffectiveAddress();
    unsigned int QObjectWriteSize();
protected:
    void DoEndianConvert();
    unsigned int uiObjectEffectiveAddress;  // 0xc
    unsigned int uiObjectWriteSize;  // 0x10
};

class BSSystemMonitorMessageVRAMDefragment : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageVRAMDefragment(unsigned int, unsigned int, unsigned int);
    unsigned int QObjectOldEffectiveAddress();
    unsigned int QObjectNewEffectiveAddress();
    unsigned int QObjectNewOffsetAddress();
protected:
    void DoEndianConvert();
    unsigned int uiObjectOldEffectiveAddress;  // 0xc
    unsigned int uiObjectNewEffectiveAddress;  // 0x10
    unsigned int uiObjectNewOffsetAddress;  // 0x14
};

class BSSystemMonitorMessageVRAMDegrade : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageVRAMDegrade(unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int QObjectOldEffectiveAddress();
    unsigned int QObjectNewEffectiveAddress();
    unsigned int QObjectNewOffsetAddress();
    unsigned int QObjectNewSize();
protected:
    void DoEndianConvert();
    unsigned int uiObjectOldEffectiveAddress;  // 0xc
    unsigned int uiObjectNewEffectiveAddress;  // 0x10
    unsigned int uiObjectNewOffsetAddress;  // 0x14
    unsigned int uiObjectNewSize;  // 0x18
};

class BSSystemMonitorMessageFileOpCaptureBegin : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageFileOpCaptureBegin();
};

class BSSystemMonitorMessageFileOpCaptureEnd : public BSSystemMonitorMessage {
public:
    class ThreadInfo {
    public:
        ThreadInfo(unsigned __int64, const char *);
        ThreadInfo();
        unsigned __int64 QId() const;
        const char * QName() const;
    private:
        static const unsigned __int64 uiMaxNameLenSC;
        unsigned __int64 uiId;  // 0x0
        char NameA[32];  // 0x8
    };
    BSSystemMonitorMessageFileOpCaptureEnd();
    unsigned int QNumThreadInfo() const;
    const BSSystemMonitorMessageFileOpCaptureEnd::ThreadInfo & QThreadInfo(unsigned int) const;
    void AddThreadInfo(const BSSystemMonitorMessageFileOpCaptureEnd::ThreadInfo &);
private:
    static const unsigned __int64 uiMaxThreadInfoSC;
    unsigned int uiNumThreadInfo;  // 0xc
    BSSystemMonitorMessageFileOpCaptureEnd::ThreadInfo ThreadInfoA[256];  // 0x10
};

class BSSystemMonitorMessageFileOp : public BSSystemMonitorMessage {
public:
    enum OP_TYPE {
        OP_TYPE_OPEN,
        OP_TYPE_CLOSE,
        OP_TYPE_READ,
        OP_TYPE_WRITE,
        OP_TYPE_SEEK,
        OP_TYPE_DECOMPRESS,
        OP_TYPE_INFO,
        NUM_OP_TYPES,
    };
    BSSystemMonitorMessageFileOp(const char *, BSSystemMonitorMessageFileOp::OP_TYPE, unsigned __int64, unsigned __int64, __int64, unsigned __int64);
    const char * QFileName() const;
    BSSystemMonitorMessageFileOp::OP_TYPE QOpType() const;
    unsigned __int64 QStartTime() const;
    unsigned __int64 QStopTime() const;
    __int64 QOpSize() const;
    unsigned __int64 QThreadID() const;
    const BSCoreUtils::StackTrace & QStackTrace() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxFileName;
    char cFileNameA[256];  // 0xc
    BSSystemMonitorMessageFileOp::OP_TYPE eOpType;  // 0x10c
    unsigned __int64 uiStartTime;  // 0x110
    unsigned __int64 uiStopTime;  // 0x118
    __int64 iOpSize;  // 0x120
    unsigned __int64 uiThreadID;  // 0x128
    BSCoreUtils::StackTrace StackTrace;  // 0x130
};

class BSSystemMonitorMessageRequestMemoryCapture : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageRequestMemoryCapture();
protected:
    void DoEndianConvert();
};

class BSSystemMonitorMessageMemoryCaptureBegin : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureBegin(unsigned __int64 auiSysReportTotal, unsigned __int64 auiSysReportMemUsed, unsigned __int64 auiMallocSize) :
        BSSystemMonitorMessage(40, BSSystemMonitorMessage::TYPE_REPLY_MEMORY_CAPTURE_BEGIN),
        uiSysReportTotal(auiSysReportTotal),
        uiSysReportMemUsed(auiSysReportMemUsed),
        uiMallocSize(auiMallocSize) {
    }
    unsigned __int64 QSysReportMemTotal() const;
    unsigned __int64 QSysReportMemUsed() const;
    unsigned __int64 QMallocSize() const;
protected:
    void DoEndianConvert();
    unsigned __int64 uiSysReportTotal;  // 0x10
    unsigned __int64 uiSysReportMemUsed;  // 0x18
    unsigned __int64 uiMallocSize;  // 0x20
};

class BSSystemMonitorMessageMemoryCaptureContainer : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureContainer(const char *, unsigned int, unsigned int);
    const char * QName() const;
    unsigned int QTotalSize() const;
    unsigned int QUsedSize() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxNameS;
    char cNameA[64];  // 0xc
    unsigned int uiTotalSize;  // 0x4c
    unsigned int uiUsedSize;  // 0x50
};

class BSSystemMonitorMessageMemoryCaptureModule : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureModule(const char *, unsigned int);
    const char * QName() const;
    unsigned int QSize() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxNameS;
    char cNameA[256];  // 0xc
    unsigned int uiSize;  // 0x10c
};

class BSSystemMonitorMessageMemoryCaptureMisc : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureMisc(const char *, unsigned int);
    const char * QName() const;
    unsigned int QSize() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxNameS;
    char cNameA[256];  // 0xc
    unsigned int uiSize;  // 0x10c
};

class BSSystemMonitorMessageMemoryCaptureAddressSpace : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureAddressSpace(unsigned __int64 auiAddress, const char * apNameC, AddressSpaceInfo::TYPE aeType, unsigned __int64 auiPageSize, unsigned __int64 auiNumPages, bool abPagingEnabled);
    unsigned __int64 QAddress() const;
    const char * QName() const;
    AddressSpaceInfo::TYPE QType() const;
    unsigned __int64 QPageSize() const;
    unsigned __int64 QNumPages() const;
    bool QPagingEnabled() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxNameS;
    unsigned __int64 uiAddress;  // 0x10
    char NameA[128];  // 0x18
    AddressSpaceInfo::TYPE eType;  // 0x98
    unsigned __int64 uiPageSize;  // 0xa0
    unsigned __int64 uiNumPages;  // 0xa8
    bool bPagingEnabled;  // 0xb0
};

class BSSystemMonitorMessageMemoryCaptureAddressSpacePageStates : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureAddressSpacePageStates(unsigned __int64 auiOwningAddressSpace, unsigned __int64 auiPageIndex, unsigned __int64 auiNumPages, const AddressSpaceInfo::PAGE_STATE * apPageStateFlagsA);
    unsigned __int64 QOwningAddressSpace() const;
    unsigned __int64 QPageIndex() const;
    unsigned __int64 QNumPages() const;
    const AddressSpaceInfo::PAGE_STATE * QPageStateFlags() const;
    static const unsigned int uiMaxPagesSC;
private:
    unsigned __int64 uiOwningAddressSpace;  // 0x10
    unsigned __int64 uiPageIndex;  // 0x18
    unsigned __int64 uiNumPages;  // 0x20
    AddressSpaceInfo::PAGE_STATE ePageStateFlagsA[4096];  // 0x28
};

class BSSystemMonitorMessageMemoryCaptureReserve : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureReserve(unsigned __int64 auiAddress, unsigned __int64 auiReserved, const char * apcName);
    unsigned __int64 QAddress() const;
    unsigned __int64 QReserved() const;
    const char * QName() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxNameS;
    unsigned __int64 uiAddress;  // 0x10
    unsigned __int64 uiReserved;  // 0x18
    char cNameA[128];  // 0x20
};

class BSSystemMonitorMessageMemoryCapturePool : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCapturePool(unsigned __int64, unsigned __int64, const char *, unsigned __int64);
    unsigned __int64 QAddress() const;
    unsigned __int64 QReserved() const;
    const char * QName() const;
    unsigned __int64 QBlockSize() const;
protected:
    void DoEndianConvert();
    static const unsigned __int64 uiMaxNameS;
    unsigned __int64 uiAddress;  // 0x10
    unsigned __int64 uiReserved;  // 0x18
    char cNameA[128];  // 0x20
    unsigned __int64 uiBlockSize;  // 0xa0
};

class BSSystemMonitorMessageMemoryCaptureWalkingBlocks : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureWalkingBlocks(unsigned __int64, unsigned __int64);
    unsigned __int64 QStartAddr() const;
    unsigned __int64 QEndAddr() const;
protected:
    void DoEndianConvert();
    unsigned __int64 uiStartAddr;  // 0x10
    unsigned __int64 uiEndAddr;  // 0x18
};

class BSSystemMonitorMessageMemoryCaptureOverlayBlocks : public BSSystemMonitorMessage {
public:
    class Block {
    public:
        Block(unsigned __int64, unsigned __int64, unsigned __int64, bool);
        Block();
        void EndianConvert();
        unsigned __int64 uiAddress;  // 0x0
        unsigned __int64 uiHeaderSize;  // 0x8
        unsigned __int64 uiSize;  // 0x10
        bool bFree;  // 0x18
    };
    BSSystemMonitorMessageMemoryCaptureOverlayBlocks();
    static unsigned int QMaxBlocks();
    unsigned int QNumBlocks() const;
    void AddBlock(const BSSystemMonitorMessageMemoryCaptureOverlayBlocks::Block &);
    const BSSystemMonitorMessageMemoryCaptureOverlayBlocks::Block & QBlock(unsigned int) const;
    void ResetBlocks();
protected:
    void DoEndianConvert();
    static const unsigned int uiMaxBlocksSC;
    unsigned int uiNumBlocks;  // 0xc
    BSSystemMonitorMessageMemoryCaptureOverlayBlocks::Block BlocksA[1024];  // 0x10
};

class BSSystemMonitorMessageMemoryCaptureEnd : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageMemoryCaptureEnd() : BSSystemMonitorMessage(sizeof(*this), TYPE_REPLY_MEMORY_CAPTURE_END) {}
protected:
    void DoEndianConvert();
};

class BSSystemMonitorMessagePageFault : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessagePageFault(unsigned __int64 auiThreadID, unsigned __int64 auiAddress, unsigned __int64 auiAddressSpaceStart);
    unsigned __int64 QThreadID() const;
    unsigned __int64 QAddress() const;
    unsigned __int64 QAddressSpaceStart() const;
    const BSSystemMonitorStackTrace & QStackTrace() const;
protected:
    void DoEndianConvert();
    unsigned __int64 uiThreadID;  // 0x10
    unsigned __int64 uiAddress;  // 0x18
    unsigned __int64 uiAddressSpaceStart;  // 0x20
    BSSystemMonitorStackTrace StackTrace;  // 0x28
};

class BSSystemMonitorMessageToggleMemOps : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageToggleMemOps(bool);
    bool QAllow() const { return bAllow; }
private:
    bool bAllow;  // 0xc
};

class BSSystemMonitorMessageMemOps : public BSSystemMonitorMessage {
public:
    class MemOp {
    public:
        enum TYPE {
            TYPE_ALLOC,
            TYPE_DEALLOC,
        };
        MemOp(const BSSystemMonitorMessageMemOps::MemOp &);
        MemOp(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext);
        MemOp() {
            StackTrace.uiNumFrames = 0;
            uiAddress = 0;
            uiSize = 0;
            eType = TYPE_ALLOC;
            eContext = MC_CORE_UNKNOWN;
        }
        const BSCoreUtils::StackTrace & QStackTrace() const;
        unsigned __int64 QAddress() const;
        unsigned __int64 QSize() const;
        BSSystemMonitorMessageMemOps::MemOp::TYPE QType() const;
        MEM_CONTEXT QContext() const;
    private:
        BSCoreUtils::StackTrace StackTrace;  // 0x0
        unsigned __int64 uiAddress;  // 0x208
        unsigned __int64 uiSize;  // 0x210
        BSSystemMonitorMessageMemOps::MemOp::TYPE eType;  // 0x218
        MEM_CONTEXT eContext;  // 0x21c
    };
    BSSystemMonitorMessageMemOps() : BSSystemMonitorMessage(sizeof(*this), TYPE_MEM_OPS), uiNumMemOps(0) {}
    unsigned int QNumMemOps() const { return uiNumMemOps; }
    const BSSystemMonitorMessageMemOps::MemOp & QMemOp(unsigned int) const;
    void AddMemOp(const BSSystemMonitorMessageMemOps::MemOp & arMemOpC);
    static const unsigned int uiMaxMemOpsSC;
private:
    unsigned int uiNumMemOps;  // 0xc
    BSSystemMonitorMessageMemOps::MemOp MemOpsA[256];  // 0x10
};

class BSSystemMonitorMessageTextureInfoRequest : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageTextureInfoRequest();
};

class BSSystemMonitorMessageTextureInfoSendBegin : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageTextureInfoSendBegin() : BSSystemMonitorMessage(sizeof(*this), TYPE_TEXTURE_INFO_SEND_BEGIN) {}
};

class BSSystemMonitorMessageTextureInfoSendEnd : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageTextureInfoSendEnd() : BSSystemMonitorMessage(sizeof(*this), TYPE_TEXTURE_INFO_SEND_END) {}
};

class BSSystemMonitorMessageTextureInfoSendPacket : public BSSystemMonitorMessage {
public:
    struct TextureInfo {
        TextureInfo(const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo &);
        TextureInfo() :
            MemorySize(0),
            TotalSize(0),
            Height(0),
            Width(0),
            ArrayCount(0),
            MipCount(0),
            MinLOD(0),
            RefCount(0) {
            Format[0] = 0;
            Format[1] = 0;
            Format[2] = 0;
            Format[3] = 0;
            Format[4] = 0;
            Format[5] = 0;
            Format[6] = 0;
            Format[7] = 0;
            memset(this, 0, 256);
        }
        const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo & operator=(const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo & arOther);
        static const unsigned int NameSizeC;
        static const unsigned int FormatSizeC;
        char Name[256];  // 0x0
        char Format[8];  // 0x100
        BSResource::ID ResourceId;  // 0x108
        __int64 MemorySize;  // 0x118
        __int64 TotalSize;  // 0x120
        unsigned int Height;  // 0x128
        unsigned int Width;  // 0x12c
        unsigned int ArrayCount;  // 0x130
        unsigned int MipCount;  // 0x134
        unsigned short MinLOD;  // 0x138
        __int64 RefCount;  // 0x140
    };
    BSSystemMonitorMessageTextureInfoSendPacket();
    unsigned int QNumInfo() const { return NumInfo; }
    void ClearInfo() { NumInfo = 0; }
    void AddInfo(const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo & arInfo) {
        InfoA[NumInfo] = arInfo;
        ++NumInfo;
    }
    const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo & GetInfo(unsigned int) const;
    static const unsigned int MaxInfoSC;
private:
    unsigned int NumInfo;  // 0xc
    BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo InfoA[64];  // 0x10
};

class BSSystemMonitorMessageModelInfoRequest : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageModelInfoRequest();
};

class BSSystemMonitorMessageModelInfoSendBegin : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageModelInfoSendBegin() : BSSystemMonitorMessage(sizeof(*this), TYPE_MODEL_INFO_SEND_BEGIN) {}
};

class BSSystemMonitorMessageModelInfoSendEnd : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageModelInfoSendEnd() : BSSystemMonitorMessage(sizeof(*this), TYPE_MODEL_INFO_SEND_END) {}
};

class BSSystemMonitorMessageModelInfoSendPacket : public BSSystemMonitorMessage {
public:
    struct ModelInfo {
        ModelInfo(const BSSystemMonitorMessageModelInfoSendPacket::ModelInfo &);
        ModelInfo() : VertexCount(0), TriangleCount(0), GeometryCount(0), Scale(0.0f), RefCount(0) { memset(this, 0, 256); }
        const BSSystemMonitorMessageModelInfoSendPacket::ModelInfo & operator=(const BSSystemMonitorMessageModelInfoSendPacket::ModelInfo & arOther);
        static const unsigned int NameSizeC;
        char Name[256];  // 0x0
        BSResource::ID ResourceId;  // 0x100
        unsigned __int64 VertexCount;  // 0x110
        unsigned __int64 TriangleCount;  // 0x118
        unsigned int GeometryCount;  // 0x120
        float Scale;  // 0x124
        unsigned int RefCount;  // 0x128
    };
    BSSystemMonitorMessageModelInfoSendPacket();
    unsigned int QNumInfo() const { return NumInfo; }
    void ClearInfo() { NumInfo = 0; }
    void AddInfo(const BSSystemMonitorMessageModelInfoSendPacket::ModelInfo & arInfo) {
        InfoA[NumInfo] = arInfo;
        ++NumInfo;
    }
    const BSSystemMonitorMessageModelInfoSendPacket::ModelInfo & GetInfo(unsigned int) const;
    static const unsigned int MaxInfoSC;
private:
    unsigned int NumInfo;  // 0xc
    BSSystemMonitorMessageModelInfoSendPacket::ModelInfo InfoA[64];  // 0x10
};

class BSSystemMonitorMessageScreenshotRequest : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageScreenshotRequest();
};

class BSSystemMonitorMessageScreenshotSize : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageScreenshotSize(unsigned int aWidth, unsigned int aHeight) :
        BSSystemMonitorMessage(sizeof(*this), TYPE_SCREENSHOT_SIZE), Width(aWidth), Height(aHeight) {}
    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
protected:
    unsigned int Width;  // 0xc
    unsigned int Height;  // 0x10
};

class BSSystemMonitorMessageScreenshotData : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageScreenshotData(unsigned __int64 aOffset, void * apData, unsigned __int64 aSize);
    unsigned __int64 GetOffset() const;
    unsigned __int64 GetSize() const;
    void * GetData() const;
    static const unsigned int MaxDataSC;
protected:
    unsigned __int64 Offset;  // 0x10
    unsigned __int64 Size;  // 0x18
    char DataA[4096];  // 0x20
};

class BSSystemMonitorMessageForceCrash : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageForceCrash();
};

class BSSystemMonitorMessageForceRequestMemCapture : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageForceRequestMemCapture();
};

class BSSystemMonitorMessageForceRequestMemAllocCapture : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageForceRequestMemAllocCapture() :
        BSSystemMonitorMessage(12, BSSystemMonitorMessage::TYPE_FORCE_REQUEST_MEMALLOC_CAPTURE) {
    }
};

class BSSystemMonitorMessageToggleCellInfo : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageToggleCellInfo(bool);
    bool QAllow() const { return Allow; }
private:
    bool Allow;  // 0xc
};

class BSSystemMonitorMessageCellsInfo : public BSSystemMonitorMessage {
public:
    struct CellInfo {
        enum TYPE {
            TYPE_EXTERIOR,
            TYPE_INTERIOR,
            TYPE_TRANSITION,
        };
        CellInfo(BSSystemMonitorMessageCellsInfo::CellInfo::TYPE, const char *, int, int, unsigned int, unsigned int, unsigned int, unsigned int, bool, bool, unsigned int);
        CellInfo();
        static const unsigned __int64 MaxNameLenC;
        BSSystemMonitorMessageCellsInfo::CellInfo::TYPE Type;  // 0x0
        char NameA[32];  // 0x4
        int XCoord;  // 0x24
        int YCoord;  // 0x28
        unsigned int State;  // 0x2c
        unsigned int ReferenceCount;  // 0x30
        unsigned int QueuedReferenceCount;  // 0x34
        unsigned int CombinedObjectRootCount;  // 0x38
        bool HasCombinedObjects;  // 0x3c
        bool HasVisData;  // 0x3d
        unsigned int Priority;  // 0x40
    };
    BSSystemMonitorMessageCellsInfo(BSScrapArray<BSSystemMonitorMessageCellsInfo::CellInfo> &, bool, unsigned int, unsigned int, float, float, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int QNumCellInfos() const;
    const BSSystemMonitorMessageCellsInfo::CellInfo & QCellInfo(unsigned int) const;
    bool QInInterior() const;
    unsigned int QCurrentExtCellIndex() const;
    unsigned int QLoadedAreaDimension() const;
    float QGridCellUpdateCoordX() const;
    float QGridCellUpdateCoordY() const;
    unsigned int QIOManagerQueueCapacity() const;
    unsigned int QIOManagerQueuedCount() const;
    unsigned int QIOManagerPPQueueNumElements() const;
    unsigned int QIOTaskCount() const;
    unsigned int QBackgroundProcessTaskQueueCount() const;
    unsigned int QBackgroundProcessTaskRunningCount() const;
    unsigned int QTextureStreamerRequestQueueCapacity() const;
    unsigned int QNumTextureStreamerRequests() const;
protected:
    static const unsigned int MaxCellInfosC;
    BSSystemMonitorMessageCellsInfo::CellInfo CellInfoA[72];  // 0xc
    unsigned int NumCellInfos;  // 0x132c
    bool InInterior;  // 0x1330
    unsigned int CurrentExtCellIndex;  // 0x1334
    unsigned int LoadedAreaDimension;  // 0x1338
    float GridCellUpdateCoordX;  // 0x133c
    float GridCellUpdateCoordY;  // 0x1340
    unsigned int IOManagerQueueCapacity;  // 0x1344
    unsigned int IOManagerQueuedCount;  // 0x1348
    unsigned int IOManagerPPQueueNumElements;  // 0x134c
    unsigned int IOTaskCount;  // 0x1350
    unsigned int BackgroundProcessTaskQueueCount;  // 0x1354
    unsigned int BackgroundProcessTaskRunningCount;  // 0x1358
    unsigned int TextureStreamerRequestQueueCapacity;  // 0x135c
    unsigned int NumTextureStreamerRequests;  // 0x1360
};
