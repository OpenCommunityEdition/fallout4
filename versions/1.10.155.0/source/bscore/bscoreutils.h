#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include <utility>

#undef BS_FILE
#ifdef BS_ALT_BSCOREUTILS   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSCoreUtils.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSCoreUtils.h"
#endif

// A static_cast where the type is known. The beta checks it with a dynamic_cast.
template <class To, class From>
inline To BSBetaDyncast(From apObject) {
#ifdef BETAVERSION
    To result = dynamic_cast<To>(apObject);
    BSASSERT(54, !apObject || result, "A dynamic cast failed; this would become a static cast and badness in release!");
    return result;
#else
    return static_cast<To>(apObject);
#endif
}

template <class T>
inline void BSSwap(T &a, T &b) {
    T temp(std::move(b));
    b = std::move(a);
    a = std::move(temp);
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
