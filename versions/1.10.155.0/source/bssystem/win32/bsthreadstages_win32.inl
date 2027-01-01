#pragma once
#include <windows.h>
#include "bscore/bsstaticarray.h"

namespace {

void CreateEventF(void *&arEvent) { arEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr); }
void CloseHandleF(void *&arEvent) { CloseHandle(arEvent); }
void ResetEventF(void *&arEvent) { ResetEvent(arEvent); }

}

// An event for each stage that a thread goes through in a frame. It is set when the thread has reached it.
class BSThreadStages : private BSStaticArray<void *> {
    BSThreadStages();
public:
    BSThreadStages(unsigned int auiCount) : BSStaticArray<void *>(auiCount) { ForEach(CreateEventF); }
    ~BSThreadStages() { ForEach(CloseHandleF); }

    template <class Functor>
    void ForEach(Functor aFunctor) {
        for (unsigned int i = 0; i < uiNumElements; ++i)
            aFunctor(pElements[i]);
    }

    void Reset() { ForEach(ResetEventF); }
    void Signal(unsigned int auiIndex) { SetEvent(pElements[auiIndex]); }
    bool Test(unsigned int auiIndex) const { return WaitForSingleObject(pElements[auiIndex], 0) == WAIT_OBJECT_0; }
    void Wait(unsigned int auiIndex) const { WaitForSingleObject(pElements[auiIndex], INFINITE); }
#ifdef BETAVERSION
private:
    unsigned int uiCurrent;
    unsigned int uiFlags;
public:
#endif
};
