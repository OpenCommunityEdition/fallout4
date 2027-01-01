#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf3970
// NiOBBRoot::NiOBBRoot   niobbroot.cpp:26
namespace f4m_141bf3980 {
class MemoryManager {
public:
    void* Allocate(uint64_t aSize, uint32_t aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState) throw();
    friend struct MemoryAccess;
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

struct MemoryAccess : MemoryManager {
    static void Init() throw() { UpdateInitState(DAT_1438cc980, &DAT_1438cce00); }
};

static inline MemoryManager& GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2)
        MemoryAccess::Init();
    return *(MemoryManager*)DAT_1438cc980;
}

extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

class __declspec(align(16)) NiTransform {
public:
    NiTransform() throw() { m_fScale = 1.0f; }
    void MakeIdentity() throw();
    char m_rotateAndTranslate[0x3c];
    float m_fScale;
};

class NiOBBRoot;
class NiOBBTree { public: char base[0xa0]; };
class NiOBBNode : public NiOBBTree {
public:
    NiOBBNode(NiOBBRoot* pRoot, unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize);
};
class NiOBBLeaf : public NiOBBTree {
public:
    NiOBBLeaf(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, unsigned short usTriangles) throw();
    char pad[0x18];
};

class NiOBBRoot {
public:
    NiOBBRoot(unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize) throw();
    virtual ~NiOBBRoot() throw();

    unsigned int m_fDeltaTime;
    NiOBBTree* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141bf3980
NiOBBRoot::NiOBBRoot(unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize) throw()
{
    if (usTriangles > 1) {
        void* pMem = GetMemoryManager().Allocate(sizeof(NiOBBNode), 0, false);
        m_pTree = pMem ? new (pMem) NiOBBNode(this, usTriangles, pTriList, pVertex, pWVertex, iBinSize) : 0;
    } else {
        void* pMem = GetMemoryManager().Allocate(sizeof(NiOBBLeaf), 0, false);
        m_pTree = pMem ? new (pMem) NiOBBLeaf(this, pTriList, pVertex, pWVertex, 0) : 0;
    }
    m_fDeltaTime = 0;
    m_velocity.x = NiPoint3_ZERO;
    m_velocity.y = DAT_145c08da4;
    m_velocity.z = DAT_145c08da8;
    m_xform.MakeIdentity();
    m_uiChangeStamp = 0;
    m_bTransformChanged = false;
}
}   // namespace f4m_141bf3980

// @f4 0x141bf3b10
// NiOBBRoot::Transform   niobbroot.cpp:53
namespace f4m_141bf3b20 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    bool operator!=(const NiTransform& xform) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiOBBNode;

class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();

    void Transform(const NiTransform& xform);

    float m_fDeltaTime;
    NiOBBNode* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141bf3b20
void NiOBBRoot::Transform(const NiTransform& xform)
{
    if (m_xform != xform)
    {
        m_xform = xform;
        m_uiChangeStamp++;
        m_bTransformChanged = true;
    }
}
}   // namespace f4m_141bf3b20

// @f4 0x141bf3ce0
// NiOBBRoot::`scalar deleting destructor'
namespace f4m_141bf3cf0 {
// src: FNV NiOBBRoot ownership reference; target vtable and child offset.
extern const unsigned char DAT_142e1c188[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);struct Child{virtual void Delete(unsigned);};
struct Owner{const void* vptr;void* field8;Child* child;Owner* NiOBBRoot_scalar_deleting_destructor(unsigned);};Owner* Owner::NiOBBRoot_scalar_deleting_destructor(unsigned flags){vptr=DAT_142e1c188;if(child)child->Delete(1);if(flags&1){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141bf3cf0
