#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

LoadedReferenceMap::LoadedReferenceMap() {}

BGSLoadedReferenceCollection::~BGSLoadedReferenceCollection() {}

namespace {

RunEnumRefsFunc::RunEnumRefsFunc(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                 bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) : Point1(aPoint1),
                                 fRadius1(afRadius1), Point2(aPoint2), fRadius2(afRadius2), pfnFunc(apfnEnumFunc), iData(aiEnumData) {}

RunEnumRefsFunc::~RunEnumRefsFunc() {}

RunEnumRefsSimplifiedFunc::RunEnumRefsSimplifiedFunc(const NiPoint3 &aPoint, float afRadius,
                                                     bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) : Point(aPoint),
                                                     fRadius(afRadius), pfnFunc(apfnEnumFunc), iData(aiEnumData) {}

RunEnumRefsSimplifiedFunc::~RunEnumRefsSimplifiedFunc() {}

}  // namespace
