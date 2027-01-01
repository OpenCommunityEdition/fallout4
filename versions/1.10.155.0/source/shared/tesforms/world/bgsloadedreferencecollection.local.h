#pragma once
#include "bscore/bscoretypes.h"

class NiPoint3;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct RunEnumRefsFunc {
private:
    RunEnumRefsFunc(const RunEnumRefsFunc &);
    RunEnumRefsFunc();
public:
    RunEnumRefsFunc(const NiPoint3 &, float, const NiPoint3 &, float, bool (*)(TESObjectREFR *, __int64), __int64);
    ~RunEnumRefsFunc();
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    const RunEnumRefsFunc &operator=(const RunEnumRefsFunc &);
    const NiPoint3 &Point1;
    float fRadius1;
    const NiPoint3 &Point2;
    float fRadius2;
    bool (*pfnFunc)(TESObjectREFR *, __int64);
    __int64 iData;
};

struct RunEnumRefsSimplifiedFunc {
private:
    RunEnumRefsSimplifiedFunc(const RunEnumRefsFunc &);
    RunEnumRefsSimplifiedFunc();
public:
    RunEnumRefsSimplifiedFunc(const NiPoint3 &, float, bool (*)(TESObjectREFR *, __int64), __int64);
    ~RunEnumRefsSimplifiedFunc();
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    const RunEnumRefsSimplifiedFunc &operator=(const RunEnumRefsSimplifiedFunc &);
    const NiPoint3 &Point;
    float fRadius;
    bool (*pfnFunc)(TESObjectREFR *, __int64);
    __int64 iData;
};

}
