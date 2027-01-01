#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/builder/assembler/hkpmoppassembler.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppcostfunction.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplitter.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

class hkpMoppCode;
class hkpMoppCodeGenerator;
class hkpMoppMediator;
class hkpMoppTreeNode;
class hkpPrimitiveCompressor;
struct hkContainerHeapAllocator;
struct hkpMoppCodeReindexedTerminal;

struct hkpMoppCompilerChunkInfo {
    struct Chunk {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Chunk);
        hkpMoppCodeGenerator *m_code;
        int m_codeSize;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppCompilerChunkInfo);
    hkpMoppCompilerChunkInfo(int);
    int m_maxChunkSize;
    hkArray<hkpMoppCodeReindexedTerminal, hkContainerHeapAllocator> m_reindexInfo;
    hkArray<Chunk, hkContainerHeapAllocator> m_chunks;
    hkpPrimitiveCompressor *m_compressor;
    int m_safetySize;
};

class hkpMoppCompiler {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppCompiler);
    hkpMoppCompiler(hkpMoppMeshType);
    ~hkpMoppCompiler();
    void setSplitParams(const hkpMoppSplitter::hkpMoppSplitParams &);
    void setCostParams(const hkpMoppCostFunction::hkpMoppSplitCostParams &);
    void setAssemblerParams(const hkpMoppAssembler::hkpMoppAssemblerParams &);
    void enableInterleavedBuilding(bool);
    int calculateRequiredBufferSize(hkpMoppMediator *);
    hkpMoppCode *compile(hkpMoppMediator *, char *, int);
    hkpMoppTreeNode *m_debugRootNode;
    hkpMoppCompilerChunkInfo *m_chunkInfo;
protected:
    hkpMoppSplitter::hkpMoppSplitParams m_splitParams;
    hkpMoppCostFunction::hkpMoppSplitCostParams m_splitCostParams;
    hkpMoppAssembler::hkpMoppAssemblerParams m_assemblerParams;
};
