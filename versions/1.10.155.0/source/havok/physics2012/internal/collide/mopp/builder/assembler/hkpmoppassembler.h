#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcode.h"

class hkpMoppNodeMgr;
class hkpMoppTreeNode;
struct hkpMoppSplittingPlaneDirection;

class hkpMoppAssembler : public hkReferencedObject {
public:
    struct hkpMoppAssemblerParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAssemblerParams);
        hkpMoppAssemblerParams();
        float m_relativeFitToleranceOfInternalNodes;
        float m_absoluteFitToleranceOfInternalNodes;
        float m_absoluteFitToleranceOfTriangles;
        hkVector4f m_absoluteFitToleranceOfAxisAlignedTriangles;
        int m_groupLevels;
        hkBool m_interleavedBuildingEnabled;
    };
    virtual int getNumSplittingPlaneDirections() const = 0;
    virtual const hkpMoppSplittingPlaneDirection *getSplittingPlaneDirections() const = 0;
    virtual void assemble(hkpMoppTreeNode *, hkpMoppNodeMgr *, int) = 0;
    virtual void getScaleInfo(hkpMoppTreeNode *, hkpMoppCode::CodeInfo *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppAssembler);
    hkpMoppAssembler() {}
    virtual ~hkpMoppAssembler() {}
};
