#pragma once
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatcoverutilities.h"

template <class T, class U> struct BSTTuple;

namespace {

enum DIRECTION {
    LEFT,
    RIGHT,
    DIRECTION_COUNT,
    LEFT_DIRECTION = 1,
    RIGHT_DIRECTION,
};

class CoverSegment : public CombatCoverData {
public:
    CoverSegment(unsigned short, unsigned short, COVER_TYPE, unsigned char, unsigned char);
    CoverSegment();
    unsigned short QStartIndex() const;
    unsigned short QEndIndex() const;
protected:
    unsigned short usStartIndex;  // 0x8
    unsigned short usEndIndex;  // 0xa
};

class CoverHeightArray : public BSTSmallArray<BSTTuple<unsigned char, float>, 64> {
public:
    CoverHeightArray();
    void AddHeight(unsigned char, float);
    unsigned char QMinHeight() const;
    unsigned char QMaxHeight() const;
protected:
    unsigned char ucMinHeight;  // 0x210
    unsigned char ucMaxHeight;  // 0x211
};

template <class T>
struct GreaterOrEqualFunctor {
    GreaterOrEqualFunctor(T aValue) : Value(aValue) {}
    bool operator()(T aValue) const { return aValue >= Value; }
    bool TestRange(T aMinValue, T aMaxValue) const { return aMaxValue >= Value; }
    T Value;
};

template <class T>
struct EqualFunctor {
    EqualFunctor(T aValue) : Value(aValue) {}
    bool operator()(T aValue) const { return aValue == Value; }
    bool TestRange(T aMinValue, T aMaxValue) const { return aMinValue <= Value && Value <= aMaxValue; }
    T Value;
};

template <class T>
struct BetweenFunctor {
    BetweenFunctor(T, T);
    bool operator()(T) const;
    bool TestRange(T, T) const;
    T MinValue;
    T MaxValue;
};

}  // namespace
