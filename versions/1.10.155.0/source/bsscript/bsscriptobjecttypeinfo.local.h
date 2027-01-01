#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"

class BSFixedString;
template <class T, class U> class BSTScrapHashMap;
namespace BSScript { class TypeInfo; class Variable; }

namespace BSScript {

namespace `anonymous-namespace' {

class InitObjectMembersFunctor {
    InitObjectMembersFunctor(const BSScript::`anonymous-namespace'::InitObjectMembersFunctor &);
public:
    InitObjectMembersFunctor(BSScript::Variable *);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::TypeInfo &, unsigned int, bool);
private:
    BSScript::`anonymous-namespace'::InitObjectMembersFunctor & operator=(BSScript::`anonymous-namespace'::InitObjectMembersFunctor &);
    BSScript::Variable * pNextMember;  // 0x0
};

class MemberHashBuilderFunctor {
    MemberHashBuilderFunctor(const BSScript::`anonymous-namespace'::MemberHashBuilderFunctor &);
public:
    MemberHashBuilderFunctor(unsigned int, BSTScrapHashMap<BSFixedString, unsigned int> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::TypeInfo &, unsigned int, bool);
private:
    BSScript::`anonymous-namespace'::MemberHashBuilderFunctor & operator=(const BSScript::`anonymous-namespace'::MemberHashBuilderFunctor &);
    BSTScrapHashMap<BSFixedString, unsigned int> & rMemberVariableHash;  // 0x0
    unsigned int uiNextIndex;  // 0x8
};

class MemberArrayBuilderFunctor {
    MemberArrayBuilderFunctor(const BSScript::`anonymous-namespace'::MemberArrayBuilderFunctor &);
public:
    MemberArrayBuilderFunctor(unsigned int);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::TypeInfo &, unsigned int, bool);
    void SwapOutput(BSScrapArray<BSFixedString> &);
private:
    BSScript::`anonymous-namespace'::MemberArrayBuilderFunctor & operator=(const BSScript::`anonymous-namespace'::MemberArrayBuilderFunctor &);
    BSScrapArray<BSFixedString> MemberVariableArray;  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace BSScript
