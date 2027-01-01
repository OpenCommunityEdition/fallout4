#pragma once
#include "bscore/bsscraparray.h"
#include "bspathfinding/ipathfollowerstate.h"

struct ICheckEndReachedFunctor;

namespace {

struct CheckEndReachedFunctorMapper : public ICheckEndReachedFunctorMapper {
private:
    CheckEndReachedFunctorMapper(const CheckEndReachedFunctorMapper &);
public:
    CheckEndReachedFunctorMapper(const ICheckEndReachedFunctor *, const ICheckEndReachedFunctor *, const ICheckEndReachedFunctor *);
    virtual ~CheckEndReachedFunctorMapper();
    virtual unsigned int GetCheckEndReachedFunctorIndex(const ICheckEndReachedFunctor *) const;
    virtual const ICheckEndReachedFunctor * GetCheckEndReachedFunctorFromIndex(unsigned int) const;
private:
    CheckEndReachedFunctorMapper & operator=(const CheckEndReachedFunctorMapper &);
    BSScrapArray<const ICheckEndReachedFunctor *> FunctorsA;  // 0x8
};

}  // namespace
