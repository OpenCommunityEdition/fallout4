#pragma once
#include "bsanimation/bshkbgraphinspection.h"

class BSFixedString;
class hkbClipGenerator;
class hkbContext;
class hkbGenerator;
class hkbModifier;
class hkbStateMachine;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
namespace BShkbUtils { struct DataToLoad; struct RecursionParameters; struct StateRecursionData; }

namespace `anonymous-namespace' {

class SaveDataRestoreFunctor : public BShkbUtils::GraphInspectionFunctor {
    SaveDataRestoreFunctor(const `anonymous-namespace'::SaveDataRestoreFunctor &);
public:
    SaveDataRestoreFunctor(const BShkbUtils::DataToLoad &, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &, unsigned char);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, hkbModifier &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, float, hkbClipGenerator &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
private:
    `anonymous-namespace'::SaveDataRestoreFunctor & operator=(const `anonymous-namespace'::SaveDataRestoreFunctor &);
protected:
    const BShkbUtils::DataToLoad & rDataToLoadC;  // 0x8
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> & rEventToIDC;  // 0x10
    const unsigned char SaveVersionC;  // 0x18
};

}  // namespace `anonymous-namespace'
