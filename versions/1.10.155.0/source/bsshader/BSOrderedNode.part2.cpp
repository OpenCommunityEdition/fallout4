#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x1428be5b0
// BSOrderedNode::CreateClone   bsorderednode.cpp:130
namespace f4m_1428be5c0 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x1428be5c0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class __declspec(align(16)) BSNiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void CopyMembers(BSNiNode*,NiCloningProcess&);};class NiPoint3{public:float x,y,z;};class NiBound{public:NiPoint3 center;float radius;NiBound&operator=(const NiBound&o){float copyRadius=o.radius;center=o.center;radius=copyRadius;return*this;}};class BSOrderedNode:public BSNiNode{public:NiBound StaticBound;bool bHasStaticBound;BSOrderedNode();virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* BSOrderedNode::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(BSOrderedNode),0x10,true);BSOrderedNode*result=memory?new(memory)BSOrderedNode:0;CopyMembers(result,kCloning);result->StaticBound=StaticBound;result->bHasStaticBound=bHasStaticBound;return result;}
}   // namespace f4m_1428be5c0

// @f4 0x1428be900
// BSOrderedNode::CreateObject   bsorderednode.cpp:143
namespace f4m_1428be910 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class BSOrderedNode : public NiObject {
public:
    // BSOrderedNode::BSOrderedNode  // src: modding community (Buffout 4 PDB)
    BSOrderedNode* BSOrderedNode_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSOrderedNode::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x160, 0x10, true);  // sizeof(BSOrderedNode)
    if (memory) {
        return static_cast<BSOrderedNode*>(memory)->BSOrderedNode_ctor();
    }
    return 0;
}
}   // namespace f4m_1428be910

// @f4 0x1428be990
// BSOrderedNode::BSOrderedNode   bsorderednode.cpp:26
namespace f4m_1428be9a0 {
struct NiPoint3 {
    __forceinline void Assign(const float& newX, const float& newY, const float& newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    float x;
    float y;
    float z;
};
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct NiBound {
    __forceinline NiBound() {
        center.Assign(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
        radius = 0.0f;
    }

    NiPoint3 center;
    float radius;
};

class NiNode;
void BSNiNode_ctor(NiNode* node);

class __declspec(novtable) NiNode {
public:
    __forceinline NiNode() { BSNiNode_ctor(this); }
    virtual ~NiNode();

    uint8_t unk08[0x138];
};

class BSOrderedNode : public NiNode {
public:
    __forceinline BSOrderedNode() {
        bound.center.Assign(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
        bound.radius = 0.0f;
        staticBound = false;
    }
    virtual ~BSOrderedNode();

    NiBound bound;
    bool staticBound;
};

// src: RTTI (BSOrderedNode ctor)
BSOrderedNode BSOrderedNode_ctor() {
    return BSOrderedNode();
}
}   // namespace f4m_1428be9a0
