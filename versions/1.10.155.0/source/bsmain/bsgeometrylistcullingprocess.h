#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"

class BSGeometry;
class BSGeometryListCullingProcess;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiAccumulator;
class NiBound;
class NiRTTI;
class NiVisibleArray;

class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    virtual const NiRTTI * GetRTTI() const;
    BSGeometryListCullingProcess(NiVisibleArray * apVisibleSet);
    virtual ~BSGeometryListCullingProcess();
    virtual void AppendVirtual(BSGeometry & arVisible);
    virtual void AppendNonAccum(NiAVObject & arVisible);
    void ClearCollectedGeometry();
    void RegisterCollectedGeometry(NiAccumulator * apAccumulator) const;
    void CullCollectedGeometry(BSCullingProcess * apCuller) const;
    void ResetCollectedGeometryArray();
    unsigned int QObjectCount() const;
    unsigned int QObjectArraySize() const;
    void StartGroupingAlphas(const NiBound & aBound, bool abZPrePass);
    void StopGroupingAlphas();
protected:
    const BSGeometryListCullingProcess & operator=(const BSGeometryListCullingProcess &);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> pObjectA;  // 0x1a0
    BSTArray<unsigned int, BSTArrayHeapAllocator> AlphaGroupStartIndexA;  // 0x1b8
    BSTArray<unsigned int, BSTArrayHeapAllocator> AlphaGroupStopIndexA;  // 0x1d0
    BSTArray<const NiBound *, BSTArrayHeapAllocator> AlphaGroupBoundA;  // 0x1e8
    BSTArray<bool, BSTArrayHeapAllocator> AlphaGroupZPrePassA;  // 0x200
    const NiBound * pAlphaGroupBound;  // 0x218
    int uiAlphaGroupIndex;  // 0x220
    bool bAlphaGroupZPrePass;  // 0x224
    bool bGroupingAlphas;  // 0x225
};
