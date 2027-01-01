#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

class hkpMoppAssembler;
class hkpMoppCostFunction;
class hkpMoppMediator;
class hkpMoppTreeInternalNode;
class hkpMoppTreeNode;
class hkpMoppTreeTerminal;
struct hkpMoppCompilerPrimitive;

class hkpMoppNodeMgr : public hkReferencedObject {
public:
    virtual void releaseNode(hkpMoppTreeNode *) = 0;
    virtual int getFreeNodes() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppNodeMgr);
};

class hkpMoppSplitter : public hkpMoppNodeMgr {
public:
    struct hkpMoppScratchArea {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppScratchArea);
        hkpMoppCompilerPrimitive *m_primitives;
        hkpMoppTreeInternalNode *m_nodes;
        hkpMoppTreeTerminal *m_terminals;
    };
    struct hkpMoppSplitParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppSplitParams);
        hkpMoppSplitParams(hkpMoppMeshType);
        float m_tolerance;
        int m_maxPrimitiveSplits;
        int m_maxPrimitiveSplitsPerNode;
        int m_minRangeMaxListCheck;
        int m_checkAllEveryN;
        hkBool m_interleavedBuildingEnabled;
    };
    virtual hkpMoppTreeNode *buildTree(hkpMoppMediator *, hkpMoppCostFunction *, hkpMoppAssembler *, const hkpMoppSplitParams &, hkpMoppScratchArea &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppSplitter);
    hkpMoppSplitter() {}
    virtual ~hkpMoppSplitter() {}
};
