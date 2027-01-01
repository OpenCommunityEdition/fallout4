#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"

class BSFixedString;
template <class T, class U> class BSTScrapHashMap;

namespace BSScript {
class TypeInfo;
class Variable;
}

namespace BSScript {

namespace {

class InitObjectMembersFunctor {
    InitObjectMembersFunctor(const InitObjectMembersFunctor &);
public:
    InitObjectMembersFunctor(Variable *);
    BSContainer::ForEachResult operator()(const BSFixedString &, const TypeInfo &, unsigned int, bool);
private:
    InitObjectMembersFunctor &operator=(InitObjectMembersFunctor &);
    Variable *pNextMember;
};

class MemberHashBuilderFunctor {
    MemberHashBuilderFunctor(const MemberHashBuilderFunctor &);
public:
    MemberHashBuilderFunctor(unsigned int, BSTScrapHashMap<BSFixedString, unsigned int> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const TypeInfo &, unsigned int, bool);
private:
    MemberHashBuilderFunctor &operator=(const MemberHashBuilderFunctor &);
    BSTScrapHashMap<BSFixedString, unsigned int> &rMemberVariableHash;
    unsigned int uiNextIndex;
};

class MemberArrayBuilderFunctor {
    MemberArrayBuilderFunctor(const MemberArrayBuilderFunctor &);
public:
    MemberArrayBuilderFunctor(unsigned int);
    BSContainer::ForEachResult operator()(const BSFixedString &, const TypeInfo &, unsigned int, bool);
    void SwapOutput(BSScrapArray<BSFixedString> &);
private:
    MemberArrayBuilderFunctor &operator=(const MemberArrayBuilderFunctor &);
    BSScrapArray<BSFixedString> MemberVariableArray;
};

}  // namespace

}  // namespace BSScript
