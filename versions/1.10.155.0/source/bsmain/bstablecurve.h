#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSTArrayHeapAllocator;
class NiPoint2;
class NiStream;
template <class T, class U> class BSTArray;

class BSTableCurve : public NiRefObject {
public:
    BSTableCurve();
    BSTableCurve(const BSTArray<NiPoint2, BSTArrayHeapAllocator> & aControlPointsA, unsigned int auiTableSize);
    virtual ~BSTableCurve();
    float GetSample(float afWeight) const;
    void LoadBinary(NiStream & stream);
    void SaveBinary(NiStream & stream);
private:
    float * pfTableA;  // 0x10
    unsigned int uiTableSize;  // 0x18
};
