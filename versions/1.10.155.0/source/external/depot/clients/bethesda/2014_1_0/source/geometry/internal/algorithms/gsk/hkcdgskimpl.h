#pragma once
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"

class hkVector4f;
template <class T> class hkPadSpu;
namespace hkcdGsk { struct GetClosestPointInput; struct GetClosestPointOutput; }

template <class T>
class hkcdGskImpl : public hkcdGskBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
protected:
    hkcdGsk::GetClosestPointStatus getClosestPointImpl(const T * shapeInterface, const void * shapeA, const void * shapeB, const hkcdGsk::GetClosestPointInput & input, const hkVector4f * vertsBinB, hkPadSpu<int> & dimAInout, hkPadSpu<int> & dimBInout, hkcdGsk::GetClosestPointOutput & output);
};
