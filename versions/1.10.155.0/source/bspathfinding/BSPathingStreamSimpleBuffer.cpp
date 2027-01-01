#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamsimplebuffer.h"
#include "bspathfinding/imovementselectidle.h"
#include "bssystem/bstsmartpointer.h"

bool BSPathingStreamRead::DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool BSPathingStreamRead::DoReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool BSPathingStreamRead::DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult,
                                               BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool BSPathingStreamWrite::DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest,
                                                 BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool BSPathingStreamWrite::DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution,
                                                  BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool BSPathingStreamWrite::DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult,
                                                 BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return false;
}

bool BSPathingStreamSimpleBufferRead::DoReadNumericID(unsigned int &arValue, bool &arValue2) {
    return DoReadNumericID(arValue);
}

unsigned int BSPathingStreamSimpleBufferRead::GetStaticDataVersionNumber() const {
    return 0;
}

unsigned int BSPathingStreamSimpleBufferRead::GetDynamicDataVersionNumber() const {
    return 0;
}
