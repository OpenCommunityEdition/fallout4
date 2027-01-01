#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppassembler.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcode.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcommands.h"

class hkBool;
class hkVector4f;
class hkpMoppAssemblerCutInfo;
class hkpMoppAssemblerNodeInfo;
class hkpMoppAssemblerRescaleCommand;
class hkpMoppCodeGenerator;
class hkpMoppMediator;
class hkpMoppNodeMgr;
class hkpMoppTreeInternalNode;
class hkpMoppTreeNode;
class hkpMoppTreeTerminal;
struct hkContainerHeapAllocator;
struct hkpMoppCompilerChunkInfo;
struct hkpMoppSplittingPlaneDirection;

class hkpMoppDefaultAssembler : public hkpMoppAssembler {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppDefaultAssembler);
    hkpMoppDefaultAssembler(const hkpMoppAssembler::hkpMoppAssemblerParams &, hkpMoppCodeGenerator *, hkpMoppMediator *);
    virtual ~hkpMoppDefaultAssembler();
    void updateParams(const hkpMoppAssembler::hkpMoppAssemblerParams &);
    virtual void assemble(hkpMoppTreeNode *, hkpMoppNodeMgr *, int);
    virtual void getScaleInfo(hkpMoppTreeNode *, hkpMoppCode::CodeInfo *);
    virtual int getNumSplittingPlaneDirections() const;
    virtual const hkpMoppSplittingPlaneDirection *getSplittingPlaneDirections() const;
protected:
    void initTopDown(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerRescaleCommand &);
    int assembleCutAndTerminalCommand(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    int assembleNonTerminalCommand(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerRescaleCommand &);
    int assembleJumpChunkCommand(hkpMoppTreeNode *);
public:
    int calcChunkPoints(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &, hkArray<unsigned int, hkContainerHeapAllocator> &);
    int calcTerminalIdsForChunks(hkpMoppTreeNode *, int, int);
    void assembleSubNodeIntoChunks(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &, int, hkArray<unsigned int, hkContainerHeapAllocator> &);
protected:
    void findPlanes(const hkpMoppTreeInternalNode *, const hkpMoppAssemblerNodeInfo &, int &, int &);
    int preCalcScale(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    int calcRescaleBits(const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    void recalcRescale(const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerRescaleCommand &);
    hkBool shouldRescale(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    void fixScale(hkpMoppTreeNode *);
    void calcCut(hkpMoppTreeNode *, hkpMoppAssemblerCutInfo &);
    void calcTermCut(hkpMoppTreeNode *, hkpMoppAssemblerCutInfo &);
    void calcReoffset(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    void preCalcCutPositions(hkpMoppTreeNode *, const hkpMoppAssemblerCutInfo &, hkpMoppAssemblerCutInfo &);
    hkBool shouldAssemble(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &);
    int assemblesubNode(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    void addRescale(const hkpMoppAssemblerRescaleCommand &);
    void addTermIdOffset(unsigned int);
    void checkAndAddProperties(hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &, hkpMoppAssemblerNodeInfo &);
    void updateMaxCutPlanePosition(hkpMoppTreeNode *, HK_MOPP_SPLIT_DIRECTIONS, int);
    void updateMinCutPlanePosition(hkpMoppTreeNode *, HK_MOPP_SPLIT_DIRECTIONS, int);
    HK_MOPP_SPLIT_DIRECTIONS getSplitCode(const hkVector4f &);
    void addSplit(int, int, HK_MOPP_SPLIT_DIRECTIONS, int, int);
    int addJumpChunk(int);
    int addDataOffset(int, int);
    int addTerminals(hkpMoppTreeTerminal *, const hkpMoppAssemblerNodeInfo &, const hkpMoppAssemblerNodeInfo &);
    void addProperty(int, int);
    void addJump(unsigned int);
    void addCut(const hkpMoppTreeNode *, const hkpMoppAssemblerNodeInfo &);
    void releaseNode(hkpMoppTreeNode *);
    hkpMoppMediator *m_mediator;
    hkpMoppNodeMgr *m_nodeMgr;
    hkpMoppCodeGenerator *m_code;
public:
    hkpMoppCompilerChunkInfo *m_chunkInfo;
    int m_minDepthToBuild;
    int m_halfTreeDepth;
    int m_depthTopDownScale;
    int m_minAssembledElems;
    int m_numNodesAssembled;
    hkpMoppCode::CodeInfo m_codeInfo;
    hkArray<hkpMoppSplittingPlaneDirection, hkContainerHeapAllocator> m_directions;
    hkpMoppAssembler::hkpMoppAssemblerParams m_params;
};
