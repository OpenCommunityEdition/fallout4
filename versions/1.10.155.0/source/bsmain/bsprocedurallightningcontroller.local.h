#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bssystem/bstaskjobber.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDynamicTriShape;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSProceduralLightningTasklet : public BSTaskJobber::Task {
public:
    BSProceduralLightningTasklet(const BSProceduralGeometry::Lightning::GenerationParams & arGenParams, const BSProceduralGeometry::Lightning::ProcessParams & arProcParams);
    unsigned int IncRef();
    void DecRef();
    virtual void Process();
    void GetShape(NiPointer<BSDynamicTriShape> & aspShape) const;
    const BSProceduralGeometry::Lightning::Instance & QInstance() const;
    bool QComplete() const;
private:
    BSProceduralGeometry::Lightning::Instance LightningInstance;  // 0x20
    NiPointer<BSDynamicTriShape> spShape;  // 0x90
    BSProceduralGeometry::Lightning::GenerationParams GenParams;  // 0x98
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;  // 0xa0
    unsigned int uiRefCount;  // 0xbc
    bool bComplete;  // 0xc0
};

namespace `anonymous-namespace' {

class Jobber : public BSTaskJobber, public BSTSingletonSDM<Jobber, BSTSingletonSDMOpStaticBuffer> {
public:
    Jobber();
};

}  // namespace `anonymous-namespace'
