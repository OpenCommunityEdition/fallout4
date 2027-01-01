#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSLeafAnimNode;
class BSMeshLODTriShape;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;

class BSMeshCombiner {
public:
    struct ShapeEntry {
        ShapeEntry() : uiOffset(0), uiPrimCount(0) {}
        NiPointer<BSTriShape> spShape;  // 0x0
        unsigned short uiOffset;  // 0x8
        unsigned int uiPrimCount;  // 0xc
    };
    struct DescEntry {
        DescEntry();
        unsigned __int64 uldesc;  // 0x0
        BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator> shapes[3];  // 0x8
        unsigned int uiNumVerts;  // 0x50
        float fExtraLeafAnimData[2];  // 0x54
        bool bHasExtraLeafAnimData;  // 0x5c
    };
    typedef BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator> ShapeArray;
    BSMeshCombiner() : bGenerateExtra(false) {}
    void AddTriShape(BSTriShape * apShape, bool abPreserveMarkers, unsigned short ausOffset, unsigned int auiPrimCount, unsigned int auiLOD, BSLeafAnimNode * apRootLeafAnim, unsigned int * apAddIndex);
    void AddLODTriShape(BSMeshLODTriShape * apShape, bool abPreserveMarkers, BSLeafAnimNode * apRootLeafAnim);
    unsigned int AddAllMeshes(NiAVObject * apObject, bool abPreserveMarkers);
    NiNode * DoCombine(const char * apDebugRefname);
    static bool CanCombine(BSLeafAnimNode * apNode, float afReferenceAmplitude, float afFrequency);
    static bool CanCombine(BSTriShape * apShape0, BSTriShape * apShape1);
    void SetGenerateExtra(bool);
    void RunTest();
private:
    BSTriShape * CombineSameFormat(const BSMeshCombiner::DescEntry & Entry);
    BSTriShape * CombineSameFormatGPU(const BSMeshCombiner::DescEntry & Entry);
    static bool MaterialsCompatible(const BSTriShape * apShape0, const BSTriShape * apShape1);
#ifdef BETAVERSION
public:
    static bool bSingleMaterial;
private:
#endif
    BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator> entries;  // 0x0
    BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator> markers;  // 0x18
    bool bGenerateExtra;  // 0x30
};
