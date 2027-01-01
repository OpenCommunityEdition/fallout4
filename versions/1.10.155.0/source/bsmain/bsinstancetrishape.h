#pragma once
#include "gamebryo/corelibs/nimain/bstrishape.h"

class BSTArrayHeapAllocator;
class NiRTTI;
template <class T, class U> class BSTArray;

class BSInstanceTriShape : public BSTriShape {
public:
    virtual void BeginAddingInstances(unsigned int) = 0;
    virtual void AddInstances(unsigned int, unsigned short *) = 0;
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator> &) = 0;
    virtual bool GetIsAddingInstances() const = 0;
    virtual unsigned int AddGroup(unsigned int, unsigned short *, unsigned int, float) = 0;
    virtual void RemoveGroup(unsigned int) = 0;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    BSInstanceTriShape() {}
    BSInstanceTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount) :
        BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount) {
    }
    static const NiRTTI ms_RTTI;
};
