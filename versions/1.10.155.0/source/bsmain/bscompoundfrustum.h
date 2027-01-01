#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSCompoundFrustum;
class BSMultiBoundShape;
class BSOcclusionBox;
class BSOcclusionPlane;
class BSOcclusionShape;
class BSPortal;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiBound;
class NiCamera;
namespace BSCoreUtils { struct BSCPUFeatures; }

class BSCompoundFrustum {
public:
    class AutoAllocateFromCache {
    public:
        AutoAllocateFromCache();
        ~AutoAllocateFromCache();
    };
    enum BSCFOperator {
        BSCF_OP_NOOP,
        BSCF_OP_EOL,
        BSCF_OP_EOLPASS,
        BSCF_OP_EOLFAIL,
        BSCF_OP_GROUPINTERSECTION,
        BSCF_OP_GROUPUNION,
        BSCF_OP_GROUPEND,
        BSCF_OP_PORTAL,
        BSCF_OP_OCCLUSION,
        BSCP_OP_OCCLUSIONBOX,
    };
    struct FunctionOp {
        int op;  // 0x0
        int jp;  // 0x4
        int jf;  // 0x8
    };
    typedef unsigned int CompoundFrustumCacheType;
    typedef BSTArrayHeapAllocator ArrayAllocType;
    BSCompoundFrustum();
    ~BSCompoundFrustum();
    static BSCompoundFrustum * Allocate();
    static void Free(BSCompoundFrustum * apFrustum);
    void CopyMembers(BSCompoundFrustum * apDest);
    void Reset();
    bool Process(const NiBound & apObject);
    bool Process(NiAVObject * apObject);
    bool ProcessPlane(BSOcclusionPlane * apPlane);
    bool ProcessMultiBound(BSMultiBoundShape * apBoundShape);
    bool ProcessOcclusionShape(BSOcclusionShape * apShape);
    void SetCamera(const NiCamera * apCamera);
    void StartGroupIntersection();
    void StartGroupUnion();
    void EndGroup();
    void AddPortal(BSPortal *, bool);
    void AddOcclusionShapeIfVisible(BSOcclusionShape * apShape, BSCompoundFrustum * apCompoundFrustum);
    void AddOcclusionShapeIfBaseVisible(BSOcclusionShape * apShape, const NiFrustumPlanes & aViewPlanes, bool & abAddIntersection);
    void AddOcclusionPlane(BSOcclusionPlane * apPlane);
    bool AddOcclusionBox(BSOcclusionBox * apBox);
    void AddCompoundFrustum(BSCompoundFrustum * apFrustum);
    void ShiftOps(int aiShift, bool abFillNoop);
    void MakeIntoUnion();
    void MakeIntoIntersection();
    void BuildForPortal(BSCompoundFrustum * apExistingFrustum, BSPortal * apPortal);
    bool QEmpty() { return iFreeOp == 0; }
    int QOpCount() { return iFreeOp; }
    int QFuncOpCount();
    void GetActivePlaneState(int * apPlaneState, unsigned int auiBufferSize);
    void SetActivePlaneState(int * apPlaneState, unsigned int auiBufferSize);
    void RemoveEmptyGroups();
    void PrethreadOpList();
    void SetSkipViewFrustum(bool abSkipViewFrustum) { bSkipViewFrustum = abSkipViewFrustum; }
    void VerifyGroups();
    bool QSkipViewFrustum() const { return bSkipViewFrustum; }
protected:
    bool ProcessNiBound(NiBound *);
    bool ProcessOcclusionPlane(BSOcclusionPlane *);
    bool TestIntersection(const NiBound & arBound, NiFrustumPlanes & apPlanes);
    bool TestNotContained(const NiBound & arBound, NiFrustumPlanes & apPlanes);
private:
    BSCompoundFrustum & operator=(const BSCompoundFrustum &);
protected:
    static const int CompoundFrustumCacheSize;
    static BSCompoundFrustum CompoundFrustumCache[32];
    static unsigned int uiCompoundFrustumCacheFreeFlags;
    static bool bAllocateFromCache;
    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> kPlanes;  // 0x0
    BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator> kFunctionOperators;  // 0x18
    NiFrustumPlanes kViewFrustum;  // 0x30
    NiPoint3 kViewPosition;  // 0xa0
    const NiCamera * pCamera;  // 0xb0
    const BSCoreUtils::BSCPUFeatures * const pCPUFeatures;  // 0xb8
    int iFreePlane;  // 0xc0
    int iFreeOp;  // 0xc4
    int iFirstOp;  // 0xc8
    bool bSkipViewFrustum;  // 0xcc
    bool bPrethreaded;  // 0xcd
};
