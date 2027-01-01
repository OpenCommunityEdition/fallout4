#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppcostfunction.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplitter.h"

class hkpMoppAssembler;
class hkpMoppBasicNode;
class hkpMoppMediator;
class hkpMoppTreeInternalNode;
class hkpMoppTreeNode;
class hkpMoppTreeTerminal;
struct hkpMoppCompilerPrimitive;
struct hkpMoppExtent;
struct hkpMoppSplittingPlaneDirection;

class hkpFreeListElem {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFreeListElem);
    hkpFreeListElem *m_next;
};

template <class T>
class hkpFreeList {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFreeList);
    hkpFreeList();
    void addElem(T);
    T getElem();
    void reset();
    int getNumFreeElems();
    hkpFreeListElem *m_elems;
    int m_freeElems;
};

class hkpMoppDefaultSplitter : public hkpMoppSplitter {
public:
    enum hkpMoppDsSide {
        HK_MOPP_DS_LEFT,
        HK_MOPP_DS_RIGHT,
    };
    struct hkpMoppPrimitiveArray {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppPrimitiveArray);
        hkpMoppCompilerPrimitive *m_primitives;
        int m_numPrimitives;
        int m_maxPrimitiveSplits;
    };
    class hkpMoppMaxList {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppMaxList);
        hkpMoppMaxList(int);
        ~hkpMoppMaxList();
        void addElement(hkpMoppCompilerPrimitive *);
        hkpMoppCompilerPrimitive *elementAt(int);
        hkpMoppCompilerPrimitive *getLastRemovedElement() { return lastRemovedElement; }
        int size() { return m_currentNumElements; }
        void removeElementsLessThan(float);
        void removeOverflowElements(int);
        void removeAllElements();
    protected:
        int m_currentNumElements;
        int m_sizeOfArray;
        hkpMoppCompilerPrimitive **buffer;
        hkpMoppCompilerPrimitive *lastRemovedElement;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppDefaultSplitter);
    hkpMoppDefaultSplitter();
    virtual ~hkpMoppDefaultSplitter();
    virtual hkpMoppTreeNode *buildTree(hkpMoppMediator *, hkpMoppCostFunction *, hkpMoppAssembler *, const hkpMoppSplitter::hkpMoppSplitParams &, hkpMoppSplitter::hkpMoppScratchArea &);
protected:
    virtual void releaseNode(hkpMoppTreeNode *);
    virtual int getFreeNodes();
private:
    hkpMoppTreeInternalNode *createNode();
    hkpMoppTreeTerminal *createTerminal(hkpMoppTreeInternalNode *, const hkpMoppPrimitiveArray &);
    void calculateMaxMinId(const hkpMoppPrimitiveArray &, hkpMoppTreeNode *);
    hkpMoppTreeNode *split(hkpMoppTreeInternalNode *, const hkpMoppPrimitiveArray &, hkpMoppDsSide, int);
    void resortAxis(const hkpMoppTreeInternalNode *, int *, float *);
    static float calcAxisLengthCost(float, float);
    void checkplaneLeftPos(int, hkpMoppBasicNode *, int &, hkpMoppCostFunction::hkpPlanesParams &, const hkpMoppPrimitiveArray &);
    void findSplittingPlanePositions(hkpMoppBasicNode *, const hkpMoppSplittingPlaneDirection *, const hkpMoppPrimitiveArray &, const hkpMoppExtent &, int);
    int findPosition(hkpMoppBasicNode *, hkpMoppCompilerPrimitive *);
    void sortLeftAndRight(int, hkpMoppBasicNode *, int, int &, int &, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&);
    void distributeMiddle(hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, hkpMoppCompilerPrimitive *&, const hkpMoppBasicNode *);
    void groupPrimitives(const hkpMoppPrimitiveArray &, hkpMoppBasicNode *, int, hkpMoppPrimitiveArray &, hkpMoppPrimitiveArray &);
    const hkpMoppSplitter::hkpMoppSplitParams *m_compileParams;
    hkpMoppMaxList *m_maxList;
    hkpFreeList<hkpMoppTreeInternalNode *> m_freeNodes;
    hkpFreeList<hkpMoppTreeTerminal *> m_freeTerminals;
    hkpMoppCostFunction *m_costFunction;
    hkpMoppAssembler *m_assembler;
    hkpMoppMediator *m_mediator;
    hkpMoppTreeInternalNode *m_rootNode;
    int m_numPlaneDirections;
    const hkpMoppSplittingPlaneDirection *m_planeDirections;
    int m_optimalDepth;
};
