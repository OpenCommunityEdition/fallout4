#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/gamebryoenums.h"

class BSFixedString;
class NiAVObject;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

namespace {

class FillBoneMapFunctor {
    FillBoneMapFunctor(const FillBoneMapFunctor &, bool);
public:
    FillBoneMapFunctor(BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> &, bool);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    FillBoneMapFunctor & operator=(const FillBoneMapFunctor &);
    BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> & rBoneMap;  // 0x0
    bool bTest;  // 0x8
};

class BoneMapCompareFunc {
    BoneMapCompareFunc(const BoneMapCompareFunc &);
public:
    BoneMapCompareFunc(const BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> &);
    bool QIsEqual() const;
    BSContainer::ForEachResult operator()(const BSFixedString &, NiAVObject *);
private:
    BoneMapCompareFunc & operator=(const BoneMapCompareFunc &);
    const BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> & rmBoneNames;  // 0x0
    bool bIsEqual;  // 0x8
};

}  // namespace
