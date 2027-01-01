#pragma once
#include "bsmain/bspointerhandle.h"

class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

class ASpaceRefData {
public:
    ASpaceRefData(BSPointerHandle<TESObjectREFR>);
    BSPointerHandle<TESObjectREFR> QRef() const;
    bool QCountingDown() const;
    void StartCountdown();
    void CancelCountdown();
    bool AdvanceCountdown();
    bool operator==(const BSPointerHandle<TESObjectREFR>) const;
private:
    static const unsigned char NotCountingC;
    static const unsigned char iRemovalBufferFramesC;
    BSPointerHandle<TESObjectREFR> hRef;
    unsigned char CountdownFrames;
};

}  // namespace
