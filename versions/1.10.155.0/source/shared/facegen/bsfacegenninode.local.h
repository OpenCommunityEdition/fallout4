#pragma once
#include "gamebryo/corelibs/nimain/nigeometrydataiterators.h"
#include "gamebryo/gamebryoenums.h"

class BSFaceGenMorphDataHead;
class BSGeometry;
class BSTriShape;
class DoClearMorphingData;

struct FaceGenUpdateData {
    BSTriShape * ptri;  // 0x0
    NiGeometryDataIteratorNiPoint3 iter;  // 0x8
    BSFaceGenMorphDataHead * pmorph;  // 0x20
    unsigned int ivertCount;  // 0x28
    bool bbaseApplied;  // 0x2c
};

class DoClearMorphingData {
public:
    DoClearMorphingData();
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    DoClearMorphingData & operator=(const DoClearMorphingData &);
};
