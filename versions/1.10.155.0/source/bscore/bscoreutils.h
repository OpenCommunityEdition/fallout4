#pragma once
#include "bscore/bscoretypes.h"

// A static_cast where the type is known. (The beta checks it.)
template <class To, class From>
inline To BSBetaDyncast(From apObject) {
    return static_cast<To>(apObject);
}

template <class T>
inline void BSSwap(T &a, T &b) {
    T temp = b;
    b = a;
    a = temp;
}

namespace BSCoreUtils {

struct StackTrace {
    StackTrace() : uiNumFrames(0) {}
    void Reset();
    void AddFrame(unsigned __int64);
    static void SetCaptureDepth(unsigned int aDepth);
    static unsigned int GetCaptureDepth() { return uiFramesS; }
    static const unsigned int uiMaxFramesSC;
private:
    static unsigned int uiFramesS;
public:
    unsigned int uiNumFrames;
    unsigned __int64 FramesA[64];
};

}  // namespace BSCoreUtils

struct BSProcessModuleSectionInfo {
    unsigned int uiInitSize;
    unsigned int uiTextSize;
    unsigned int uiFiniSize;
    unsigned int uiRoDataSize;
    unsigned int uiSpuImageSize;
    unsigned int uiSysProcParamSize;
    unsigned int uiSysProcPrxParamSize;
    unsigned int uiCtorsSize;
    unsigned int uiDtorsSize;
    unsigned int uiJcrSize;
    unsigned int uiOpdSize;
    unsigned int uiGotSize;
    unsigned int uiTDataSize;
    unsigned int uiTBssSize;
    unsigned int uiDataSize;
    unsigned int uiBssSize;
    unsigned int uiPPUDataSize;
};
