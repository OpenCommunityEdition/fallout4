#pragma once
#include "bscore/bstarray.h"
#include "bshavok/bhkcollisionfilter.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class TESFile;
class bhkNPCollisionObject;
class bhkWorld;
class hkAabb;
class hknpShape;
struct hknpBSMaterialProperties;
template <class T> class NiPointer;
template <class T> class hkRefPtr;

class CellHfCollision : public NiRefObject {
public:
    struct CreateData {
        NiPoint3 Scale;
        NiPoint3 Translation;
        NiPoint2 Width;
        const float *pfHeightData;
        const unsigned short *pShapeTagData;
        BSGeometry **ppGeometry;
        unsigned int iGeometryCount;
        float fOffset;
        int iBlockSize;
        float fFriction;
        CFilter CollisionFilter;
    };
    CellHfCollision();
    virtual ~CellHfCollision();
    bool Create(const CreateData &arData, hknpBSMaterialProperties *apMaterialProperties);
    void Kill();
    bool Add(bhkWorld *apWorld);
    void Remove();
    void CalcAabb(hkAabb &arAabb) const;
    void AddCollisionObjForShape(BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> &arspShapeA, const CreateData &arData);
    static void LoadChunkData(TESFile &arFile, BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> &arLoadHfDataA);
protected:
    BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionA;
};
