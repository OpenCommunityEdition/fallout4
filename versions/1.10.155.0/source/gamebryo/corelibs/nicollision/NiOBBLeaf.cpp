#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x141c05b40
// NiOBBLeaf::TestCollision   niobbleaf.cpp:563
namespace f4m_141c05b50 {
struct Bounds
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int NiOBBox_TestIntersection(Bounds* other);
    void NiOBBox_Transform(void* p);
};

struct CollisionNode
{
    virtual bool vfn0();
    virtual bool vfn1();
    virtual bool vfn2(void* a, void* b, void* c, unsigned d, unsigned e, int f, int g);
    Bounds sub;
    void* unk80;
    void* unk84;
    int unk88;
    bool S_try(void* p, void* a2, void* a3, unsigned a4, unsigned n, int k1, int k2)
    {
        return vfn2(p, a2, a3, a4, n, k1, k2);
    }
    bool NiOBBLeaf_TestCollision(CollisionNode* other, unsigned char* a2, unsigned char* a3, unsigned a4, unsigned count, int k1,
                      int k2);
};

bool CollisionNode::NiOBBLeaf_TestCollision(CollisionNode* other, unsigned char* pDataA, unsigned char* pDataB, unsigned a4,

                                  unsigned count, int k1, int k2)

{

    if (k1 != unk88)

    {

        sub.NiOBBox_Transform(pDataA + 0x70);

        unk88 = k1;

    }

    if (k2 != other->unk88)

    {

        other->sub.NiOBBox_Transform(pDataB + 0x70);

        other->unk88 = k2;

    }

    if (!sub.NiOBBox_TestIntersection(&other->sub))

        return false;

    if (other->vfn1() || count == 0 || (!other->unk80 && !other->unk84))

        return true;

    return S_try(other->unk80, pDataA, pDataB, a4, count - 1, k1, k2) ||

           S_try(other->unk84, pDataA, pDataB, a4, count - 1, k1, k2);

}
}   // namespace f4m_141c05b50

// @f4 0x141c05c90
// NiOBBLeaf::FindCollisions   niobbleaf.cpp:601
namespace f4m_141c05ca0 {
struct Transform;
struct Body {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    Transform* unused;
};
struct Bounds {
    float field00;
    float field04;
    float field08;
    float field0c;
    float field10;
    float field14;
    float field18;
    float field1c;
    float field20;
    float field24;
    float field28;
    float field2c;
    float field30;
    float field34;
    float field38;
    float field3c;
    float field40;
    float field44;
    float field48;
    float field4c;
    float field50;
    float field54;
    float field58;
    float field5c;
    float field60;
    float field64;
    float field68;
    float field6c;
    float field70;
    float field74;
    float field78;
    float field7c;
    void NiOBBox_Transform(const Transform& transform);
    int NiOBBox_TestIntersection(const Bounds& other);
};
struct Node {
    virtual void slot0();
    virtual bool isLeaf();
    virtual void slot2();
    virtual int NiOBBLeaf_FindCollisions(Node* other,void* a1,void* a2,Body* bodyA,Body* bodyB,int a5,int depth,int stampA,int stampB,void* a9);
    int NiOBBLeaf_FaceFaceCollision(Node*,void*,void*,Body*,Body*,void*);
    int NiOBBNode_BoxBoxCollision(Node*,void*,void*,Body*,Body*,void*);
    Bounds bounds;
    Node* childA;
    Node* childB;
    int stamp;
};
int Node::NiOBBLeaf_FindCollisions(Node* other,void* a1,void* a2,Body* bodyA,Body* bodyB,int a5,int depth,int stampA,int stampB,void* a9)
{
    if(stampA!=stamp) {bounds.NiOBBox_Transform(*reinterpret_cast<Transform*>(&bodyA->unused));stamp=stampA;}
    if(stampB!=other->stamp) {other->bounds.NiOBBox_Transform(*reinterpret_cast<Transform*>(&bodyB->unused));other->stamp=stampB;}
    if(!bounds.NiOBBox_TestIntersection(other->bounds))return 0;
    if(!other->isLeaf()) {
        if(depth && (other->childA || other->childB)) {
            int result=NiOBBLeaf_FindCollisions(other->childA,a1,a2,bodyA,bodyB,a5,depth-1,stampA,stampB,a9);
            if(result>=1)return result;
            result=NiOBBLeaf_FindCollisions(other->childB,a1,a2,bodyA,bodyB,a5,depth-1,stampA,stampB,a9);
            if(result>=1)return result;
            return 0;
        }
        return NiOBBNode_BoxBoxCollision(other,a1,a2,bodyA,bodyB,a9);
    }
    if(a5<0 && depth<0)return NiOBBLeaf_FaceFaceCollision(other,a1,a2,bodyA,bodyB,a9);
    return NiOBBNode_BoxBoxCollision(other,a1,a2,bodyA,bodyB,a9);
}
}   // namespace f4m_141c05ca0

// @f4 0x141c060e0
// NiOBBLeaf::ComputeBarycenter   niobbleaf.cpp:153
namespace f4m_141c060f0 {
// src: PC_PDB_2019 0x141c060f0 (function name)
// src: PDB 1.10.155 (class, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, the difference, operator-=, the dot product)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (ComputeBarycenter and its parameters)
class NiOBBLeaf
{
public:
    static void ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter);
};

// The barycentric coordinates of p, a point in the plane of the triangle v0 v1 v2: the least-squares solution over the
// two edges from v2, with the third weight completing the sum to one.
void NiOBBLeaf::ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter)
{
    NiPoint3 firstEdge = v0 - v2;
    NiPoint3 secondEdge = v1 - v2;
    NiPoint3 toPoint = p - v2;

    float firstSquared = firstEdge * firstEdge;
    float edgeProduct = firstEdge * secondEdge;
    float secondSquared = secondEdge * secondEdge;
    float alongFirst = toPoint * firstEdge;
    float alongSecond = toPoint * secondEdge;
    float inverseDeterminant = 1.0f / (firstSquared * secondSquared - edgeProduct * edgeProduct);

    pCenter[0] = inverseDeterminant * (secondSquared * alongFirst - edgeProduct * alongSecond);
    pCenter[1] = inverseDeterminant * (firstSquared * alongSecond - edgeProduct * alongFirst);
    pCenter[2] = 1.0f - pCenter[0] - pCenter[1];
}
}   // namespace f4m_141c060f0

// @f4 0x141c07040
// NiOBBLeaf::FindIntersection   niobbleaf.cpp:448
namespace f4m_141c07050 {
// src: PC_PDB_2019 0x141c07050 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment, the difference, operator-=, the dot product, Cross)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (FindIntersection, TestEdgeTri and their parameters)
class NiOBBLeaf
{
protected:
    static int FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin);
    static int TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1, const NiPoint3* pVer[3], const NiPoint3& N,
                           float fC, const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);
};

// Whether an edge of the triangle pVer0, moving at V over fDT, meets the triangle pVer1: each of its three edges is
// tested against pVer1's plane (normal N, constant fC), keeping the earliest contact in fTMin and pmin.
int NiOBBLeaf::FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin)
{
    NiPoint3 firstSide = *pVer1[1] - *pVer1[0];
    NiPoint3 secondSide = *pVer1[2] - *pVer1[0];
    NiPoint3 N = firstSide.Cross(secondSide);
    float constant = N * *pVer1[0];

    int result = 0;
    result |= TestEdgeTri(*pVer0[0], *pVer0[1], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[0], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[1], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);

    return result;
}
}   // namespace f4m_141c07050

// @f4 0x141c07450
// NiOBBLeaf::FaceFaceCollision   niobbleaf.cpp:534
namespace f4m_141c07460 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class NiPoint3 {
public:
    NiPoint3() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class NiAVObject;

class NiCollisionGroup {
public:
    class Intersect {
    public:
        Intersect() : fTime(0.0f), appkTri1(nullptr), appkTri2(nullptr) {}

        NiAVObject* pkRoot0;
        NiAVObject* pkRoot1;
        NiAVObject* pkObj0;
        NiAVObject* pkObj1;
        float fTime;
        NiPoint3 kPoint;
        NiPoint3 kNormal0;
        NiPoint3 kNormal1;
        const NiPoint3** appkTri1;
        const NiPoint3** appkTri2;
    };
};

class NiOBBox {
public:
    void ComputeNormal(const NiPoint3& kPoint, NiPoint3& kNormal) const;
    uint8_t pad00[160 - 8];
};

class NiOBBNode {
protected:
    int CollisionCallback(NiCollisionGroup::Intersect& kIntersect);

public:
    uint8_t pad00[8];
    NiOBBox m_kBox;
};

class NiOBBLeaf : public NiOBBNode {
protected:
    static int FindIntersection(NiOBBLeaf* pTestLeaf0, NiOBBLeaf* pTestLeaf1, float& fTime, NiPoint3& kPoint);

    // src: PC_PDB_2019 0x141c07460
    int FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision);

public:
    const NiPoint3* m_pWorldVertex[3];
};

int NiOBBLeaf::FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision) {
    NiCollisionGroup::Intersect intr;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;

    if (FindIntersection(this, pTestLeaf, intr.fTime, intr.kPoint)) {
        bCollision = true;
        intr.appkTri1 = m_pWorldVertex;
        intr.appkTri2 = pTestLeaf->m_pWorldVertex;
        m_kBox.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestLeaf->m_kBox.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    return 0;
}
}   // namespace f4m_141c07460

// @f4 0x141c07560
// NiOBBLeaf::`scalar deleting destructor'
namespace f4m_141c07570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiOBBNode_dtor(void*, int);

void* NiOBBLeaf_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiOBBNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c07570

// @f4 0x141c07620
// NiOBBLeaf::IsLeaf   niobbleaf.inl:19
namespace f4m_141c07630 {
class NiOBBLeaf;

bool NiOBBLeaf_IsLeaf(const NiOBBLeaf*)
{
    return true;
}
}   // namespace f4m_141c07630

// @f4 0x141c07630
// NiPick::Record::SetNormal   nipick.inl:285
namespace f4m_141c07640 {
struct Components
{
    float first;
    float second;
    float third;
};

struct ParameterBlock
{
    unsigned char header[0x14];
    Components components;
};

void NiPick_Record_SetNormal(ParameterBlock* block, const Components& components)
{
    block->components = components;
}
}   // namespace f4m_141c07640
