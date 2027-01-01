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
        NiPoint3 Scale;  // 0x0
        NiPoint3 Translation;  // 0xc
        NiPoint2 Width;  // 0x18
        const float * pfHeightData;  // 0x20
        const unsigned short * pShapeTagData;  // 0x28
        BSGeometry ** ppGeometry;  // 0x30
        unsigned int iGeometryCount;  // 0x38
        float fOffset;  // 0x3c
        int iBlockSize;  // 0x40
        float fFriction;  // 0x44
        CFilter CollisionFilter;  // 0x48
    };
    CellHfCollision();
    virtual ~CellHfCollision();
    bool Create(const CellHfCollision::CreateData & arData, hknpBSMaterialProperties * apMaterialProperties);
    void Kill();
    bool Add(bhkWorld * apWorld);
    void Remove();
    void CalcAabb(hkAabb & arAabb) const;
    void AddCollisionObjForShape(BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> & arspShapeA, const CellHfCollision::CreateData & arData);
    static void LoadChunkData(TESFile & arFile, BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> & arLoadHfDataA);
protected:
    BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionA;  // 0x10
};
