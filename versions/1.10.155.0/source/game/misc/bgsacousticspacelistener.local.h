#pragma once
#include "bsmain/bspointerhandle.h"

class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class ASpaceRefData {
public:
    ASpaceRefData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRef() const;
    bool QCountingDown() const;
    void StartCountdown();
    void CancelCountdown();
    bool AdvanceCountdown();
    bool operator==(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const;
private:
    static const unsigned char NotCountingC;
    static const unsigned char iRemovalBufferFramesC;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    unsigned char CountdownFrames;  // 0x4
};

}  // namespace `anonymous-namespace'
