#pragma once

namespace BSCoreUtils {

struct StackTrace {
    StackTrace();
    void Reset();
    void AddFrame(unsigned __int64);
    static void SetCaptureDepth(unsigned int aDepth);
    static unsigned int GetCaptureDepth();
    static const unsigned int uiMaxFramesSC;
private:
    static unsigned int uiFramesS;
public:
    unsigned int uiNumFrames;  // 0x0
    unsigned __int64 FramesA[64];  // 0x8
};

}  // namespace BSCoreUtils

struct BSProcessModuleSectionInfo {
    unsigned int uiInitSize;  // 0x0
    unsigned int uiTextSize;  // 0x4
    unsigned int uiFiniSize;  // 0x8
    unsigned int uiRoDataSize;  // 0xc
    unsigned int uiSpuImageSize;  // 0x10
    unsigned int uiSysProcParamSize;  // 0x14
    unsigned int uiSysProcPrxParamSize;  // 0x18
    unsigned int uiCtorsSize;  // 0x1c
    unsigned int uiDtorsSize;  // 0x20
    unsigned int uiJcrSize;  // 0x24
    unsigned int uiOpdSize;  // 0x28
    unsigned int uiGotSize;  // 0x2c
    unsigned int uiTDataSize;  // 0x30
    unsigned int uiTBssSize;  // 0x34
    unsigned int uiDataSize;  // 0x38
    unsigned int uiBssSize;  // 0x3c
    unsigned int uiPPUDataSize;  // 0x40
};
