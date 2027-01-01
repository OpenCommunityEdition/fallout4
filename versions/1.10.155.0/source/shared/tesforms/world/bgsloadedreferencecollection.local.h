#pragma once
#include "bscore/bscoretypes.h"

class NiPoint3;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct RunEnumRefsFunc {
private:
    RunEnumRefsFunc(const `anonymous-namespace'::RunEnumRefsFunc &);
    RunEnumRefsFunc();
public:
    RunEnumRefsFunc(const NiPoint3 &, float, const NiPoint3 &, float, bool (*)(TESObjectREFR *, __int64), __int64);
    ~RunEnumRefsFunc();
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    const `anonymous-namespace'::RunEnumRefsFunc & operator=(const `anonymous-namespace'::RunEnumRefsFunc &);
    const NiPoint3 & Point1;  // 0x0
    float fRadius1;  // 0x8
    const NiPoint3 & Point2;  // 0x10
    float fRadius2;  // 0x18
    bool (*pfnFunc)(TESObjectREFR *, __int64);  // 0x20
    __int64 iData;  // 0x28
};

struct RunEnumRefsSimplifiedFunc {
private:
    RunEnumRefsSimplifiedFunc(const `anonymous-namespace'::RunEnumRefsFunc &);
    RunEnumRefsSimplifiedFunc();
public:
    RunEnumRefsSimplifiedFunc(const NiPoint3 &, float, bool (*)(TESObjectREFR *, __int64), __int64);
    ~RunEnumRefsSimplifiedFunc();
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    const `anonymous-namespace'::RunEnumRefsSimplifiedFunc & operator=(const `anonymous-namespace'::RunEnumRefsSimplifiedFunc &);
    const NiPoint3 & Point;  // 0x0
    float fRadius;  // 0x8
    bool (*pfnFunc)(TESObjectREFR *, __int64);  // 0x10
    __int64 iData;  // 0x18
};

}  // namespace `anonymous-namespace'
