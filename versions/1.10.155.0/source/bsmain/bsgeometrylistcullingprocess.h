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
    virtual const NiRTTI *GetRTTI() const;
    BSGeometryListCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSGeometryListCullingProcess();
    virtual void AppendVirtual(BSGeometry &arVisible);
    virtual void AppendNonAccum(NiAVObject &arVisible);
    void ClearCollectedGeometry();
    void RegisterCollectedGeometry(NiAccumulator *apAccumulator) const;
    void CullCollectedGeometry(BSCullingProcess *apCuller) const;
    void ResetCollectedGeometryArray();
    unsigned int QObjectCount() const;
    unsigned int QObjectArraySize() const;
    void StartGroupingAlphas(const NiBound &aBound, bool abZPrePass);
    void StopGroupingAlphas() { bGroupingAlphas = false; }
protected:
    const BSGeometryListCullingProcess & operator=(const BSGeometryListCullingProcess &);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> pObjectA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AlphaGroupStartIndexA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AlphaGroupStopIndexA;
    BSTArray<const NiBound *, BSTArrayHeapAllocator> AlphaGroupBoundA;
    BSTArray<bool, BSTArrayHeapAllocator> AlphaGroupZPrePassA;
    const NiBound *pAlphaGroupBound;
    int uiAlphaGroupIndex;
    bool bAlphaGroupZPrePass;
    bool bGroupingAlphas;
};
