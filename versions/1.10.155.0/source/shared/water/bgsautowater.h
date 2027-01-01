#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSAutoWater;
class BSMultiBoundAABB;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class TESObjectCELL;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSAutoWater : public BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer> {
public:
    BGSAutoWater();
    ~BGSAutoWater();
    void GeneratePlaceableWaterForCell(TESObjectCELL * apCell);
    static BSTriShape * CreateQuad(float afMeshSizeWidth, float afMeshSizeHeight, unsigned int auiTile, bool abNormals, bool abColors);
    NiAVObject * CloneWaterRipples();
private:
    void GenerateMultibounds(TESObjectCELL * apCell);
    void GeneratePlaceableWater(TESObjectCELL * apCell, NiAVObject * apWater);
    BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> MultiBoundsA;  // 0x8
    NiPointer<NiAVObject> spDefaultCellWaterObject;  // 0x20
    NiPointer<NiAVObject> spDefaultCellWaterRipplesObject;  // 0x28
};
