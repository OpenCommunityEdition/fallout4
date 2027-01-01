#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyvalue.h"

PipboyArray::PipboyArray(PipboyValue *apParent) : PipboyValue(apParent) {
    bNewlyCreated = true;
}

unsigned int PipboyArray::GetSize() const {
    return Elements.QSize();
}
