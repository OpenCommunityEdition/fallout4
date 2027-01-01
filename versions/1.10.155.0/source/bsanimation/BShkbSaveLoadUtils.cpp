#include "bsanimation/bshkbsaveloadutils.h"
#include "bsanimation/bshkbsaveloadutils.local.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"

namespace {

SaveDataRestoreFunctor::SaveDataRestoreFunctor(const BShkbUtils::DataToLoad &arDataToLoadC, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &arEventToIDC, unsigned char aSaveVersion) : rDataToLoadC(arDataToLoadC), rEventToIDC(arEventToIDC), SaveVersionC(aSaveVersion) {}

}  // namespace
