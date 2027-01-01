#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "NiObject.h"
#include <xmmintrin.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cf06e0
// BSCompoundFrustum::BSCompoundFrustum   bscompoundfrustum.cpp:43
namespace f4m_141cf06f0 {
class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane();
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBaseActivePlanes;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBaseActivePlanes(63) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 NiPoint3_ZERO;

namespace BSCoreUtils { struct BSCPUFeatures; }
extern const BSCoreUtils::BSCPUFeatures *BSGetCPUFeatures_f();
class NiCamera;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned, unsigned, unsigned);

struct HeapAllocator : BSTArrayHeapAllocator {
    HeapAllocator() { BSTArrayHeapAllocator_ctor(this); }
};
struct ArrayBase : BSTArrayBase {
    ArrayBase() { BSTArrayBase_ctor(this); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public ArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
public:
    void SetSize(unsigned count) {
        if (count != size) {
            bool resized = true;
            if (count > capacity) {
                if (capacity == 0)
                    resized = BSTArrayHeapAllocator_Allocate(this, count, sizeof(T));
                else
                    resized = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
                if (!resized)
                    return;
                ConstructDefaultItems(size, count - size);
            } else if (count >= size) {
                ConstructDefaultItems(size, count - size);
            }
        }
        size = count;
    }
};

class BSCompoundFrustum {
public:
    struct FunctionOp {
        int eOp, iPass, iFail;
    };
    BSCompoundFrustum();

    BSTArray<NiFrustumPlanes, HeapAllocator> kPlanes;
    BSTArray<FunctionOp, HeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera *pCamera;
    const BSCoreUtils::BSCPUFeatures *pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

extern void BSTArray_ConstructDefaultItems(void *self, unsigned aiStartIndex, unsigned aiCount);
template <>
inline void BSTArray<NiFrustumPlanes, HeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSTArray_ConstructDefaultItems(this, aiStartIndex, aiCount);
}
template <>
inline void BSTArray<BSCompoundFrustum::FunctionOp, HeapAllocator>::ConstructDefaultItems(unsigned, unsigned) {}

// src: PC_PDB_2019 0x141cf06f0
BSCompoundFrustum::BSCompoundFrustum() {
    pCPUFeatures = BSGetCPUFeatures_f();
    iFreePlane = 0;
    iFreeOp = 0;
    kViewPosition = NiPoint3_ZERO;
    kPlanes.SetSize(4);
    kFunctionOperators.SetSize(10);
    bSkipViewFrustum = false;
    bPrethreaded = false;
    iFirstOp = 0;
    pCamera = 0;
}
}   // namespace f4m_141cf06f0

// @f4 0x141cf0890
// BSCompoundFrustum::~BSCompoundFrustum   bscompoundfrustum.cpp:73
namespace f4m_141cf08a0 {
struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Pair
{
    Array first;
    Array second;
};

void BSTArrayBase_dtor(BSTArrayBase *base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *allocator);

void BSCompoundFrustum_dtor(Pair *pair)
{
    if (pair->first.allocator.data) {
        pair->first.allocator.Deallocate();
        pair->first.base.size = 0;
    }
    if (pair->second.allocator.data) {
        pair->second.allocator.Deallocate();
        pair->second.base.size = 0;
    }
    if (pair->second.allocator.data) {
        pair->second.allocator.Deallocate();
        pair->second.base.size = 0;
    }
    BSTArrayBase_dtor(&pair->second.base);
    BSTArrayHeapAllocator_dtor(&pair->second.allocator);
    if (pair->first.allocator.data) {
        pair->first.allocator.Deallocate();
        pair->first.base.size = 0;
    }
    BSTArrayBase_dtor(&pair->first.base);
    BSTArrayHeapAllocator_dtor(&pair->first.allocator);
}
}   // namespace f4m_141cf08a0

// @f4 0x141cf0920
// BSCompoundFrustum::Allocate   bscompoundfrustum.cpp:2065
namespace f4m_141cf0930 {
// src: PC_PDB_2019 0x141cf0930
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(thread) unsigned int etMemContextS;

struct ContextGuard {
    unsigned int uiPrevious;
    ContextGuard() throw() : uiPrevious(etMemContextS) { etMemContextS = 0x18; }
    ~ContextGuard() throw() { etMemContextS = uiPrevious; }
};
struct SpinCount { unsigned int ui; };

extern volatile long DAT_14609a294;   // BSCompoundFrustum::CacheLock
extern bool BSCompoundFrustum_bAllocateFromCache;
extern unsigned int BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags;

struct MemoryManager {
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
public:
    static MemoryManager& GetSingleton();
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSCompoundFrustum;
extern BSCompoundFrustum BSCompoundFrustum_CompoundFrustumCache[];

class BSCompoundFrustum {
public:
    BSCompoundFrustum();
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static BSCompoundFrustum* Allocate() throw();
    unsigned char data[0xd0];
};

BSCompoundFrustum* BSCompoundFrustum::Allocate() throw()
{
    ContextGuard guard;
    SpinCount kSpin = { 0 };
    while (_InterlockedCompareExchange(&DAT_14609a294, 1, 0) != 0)
    {
        if (kSpin.ui < 10000)
        {
            ++kSpin.ui;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    _mm_mfence();

    BSCompoundFrustum* pResult;
    if (BSCompoundFrustum_bAllocateFromCache && BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags)
    {
        unsigned long uiindex = 0;
        _BitScanReverse(&uiindex, BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags);
        BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags &= ~(1u << uiindex);
        pResult = &BSCompoundFrustum_CompoundFrustumCache[uiindex];
    }
    else
        pResult = new BSCompoundFrustum;

    _mm_mfence();
    _InterlockedExchange(&DAT_14609a294, 0);
    return pResult;
}
}   // namespace f4m_141cf0930

// @f4 0x141cf0a40
// BSCompoundFrustum::Free   bscompoundfrustum.cpp:2095
namespace f4m_141cf0a50 {
extern "C" volatile long DAT_14609a294;
extern "C" unsigned char BSCompoundFrustum_CompoundFrustumCache[];
extern "C" uint32_t BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags;
extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void BSCompoundFrustum_dtor(void* block);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void (__stdcall* imp_Sleep)(uint32_t milliseconds);
struct PoolBlock { unsigned char bytes[0xd0]; };
extern "C" void BSCompoundFrustum_Free(PoolBlock* block)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&DAT_14609a294, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            imp_Sleep(0);
        }
        else
        {
            imp_Sleep(1);
        }
    }
    _mm_mfence();

    uintptr_t difference = (uintptr_t)block - (uintptr_t)BSCompoundFrustum_CompoundFrustumCache;
    uintptr_t index = difference / sizeof(PoolBlock);
    if (index < 0x20)
    {
        BSCompoundFrustum_uiCompoundFrustumCacheFreeFlags |= 1u << index;
    }
    else if (block != 0)
    {
        BSCompoundFrustum_dtor(block);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }

    _mm_mfence();
    _InterlockedExchange(&DAT_14609a294, 0);
}
}   // namespace f4m_141cf0a50

// @f4 0x141cf0b30
// BSCompoundFrustum::CopyMembers   bscompoundfrustum.cpp:79
namespace f4m_141cf0b40 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint& operator=(const FrustumPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct FrustumPlane {
    FrustumPoint normal;
    float constant;
};
struct FrustumPlaneSet {
    FrustumPlane planes[6];
    unsigned activePlanes, state[3];
    FrustumPlaneSet& operator=(const FrustumPlaneSet& other) {
        for (unsigned i = 0; i < 6; ++i) planes[i] = other.planes[i];
        activePlanes = other.activePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct FrustumOp {
    int operation, onPass, onFail;
};
struct FrustumPlaneArray {
    FrustumPlaneSet* entries;
    unsigned capacity, growth, size;
};
struct FrustumOpArray {
    FrustumOp* entries;
    unsigned capacity, growth, size;
};
struct CompoundFrustum {
    FrustumPlaneArray planeSets;
    FrustumOpArray ops;
    FrustumPlaneSet viewPlanes;
    FrustumPoint viewPosition;
    float cache[5];
    unsigned freePlane, freeOp, initialOp;
    bool viewEnabled, prethreaded;
};
extern void BSTArray_SetSize(FrustumOpArray*, unsigned);
extern void BSTArray_SetSize_2(FrustumPlaneArray*, unsigned);

void BSCompoundFrustum_CopyMembers(const CompoundFrustum* src, CompoundFrustum* dest) {
    dest->freeOp = src->freeOp;
    dest->freePlane = src->freePlane;
    dest->initialOp = src->initialOp;
    dest->viewPosition = src->viewPosition;
    dest->viewPlanes = src->viewPlanes;
    dest->prethreaded = src->prethreaded;
    BSTArray_SetSize(&dest->ops, src->ops.size);
    for (unsigned i = 0; i < src->ops.size; ++i) {
        dest->ops.entries[i].operation = src->ops.entries[i].operation;
        dest->ops.entries[i].onPass = src->ops.entries[i].onPass;
        dest->ops.entries[i].onFail = src->ops.entries[i].onFail;
    }
    BSTArray_SetSize_2(&dest->planeSets, src->planeSets.size);
    for (unsigned i = 0; i < src->planeSets.size; ++i)
        dest->planeSets.entries[i] = src->planeSets.entries[i];
}
}   // namespace f4m_141cf0b40

// @f4 0x141cf0e30
// BSCompoundFrustum::Reset   bscompoundfrustum.cpp:58
namespace f4m_141cf0e40 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Object_141cf0e40
{
    void* unk00;             
    uint64_t unk08;          
    uint32_t unk10;          
    uint32_t unk14;          
    void* unk18;             
    uint64_t unk20;          
    uint32_t unk28;          
    uint32_t unk2c;          
    uint8_t unk30[0x70];     
    float unkA0;             
    float unkA4;             
    float unkA8;             
    uint8_t unkAC[4];        
    void* unkB0;             
    uint8_t unkB8[8];        
    void* unkC0;             
    uint32_t unkC8;          
    uint16_t unkCC;          
};

void BSCompoundFrustum_Reset(Object_141cf0e40* object)
{
    object->unkC0 = 0;
    object->unkA0 = NiPoint3_ZERO;
    object->unkA4 = DAT_145c08da4;
    object->unkA8 = DAT_145c08da8;
    if (object->unk00 != 0)
        object->unk10 = 0;
    if (object->unk18 != 0)
        object->unk28 = 0;
    object->unkCC = 0;
    object->unkC8 = 0;
    object->unkB0 = 0;
}
}   // namespace f4m_141cf0e40

// @f4 0x141cf0ea0
// BSCompoundFrustum::Process   bscompoundfrustum.cpp:1999
namespace f4m_141cf0eb0 {
bool BSCompoundFrustum_Process(void* a, void* part);

struct Object_141cf0eb0 {
    char unk00[0xb0];
    char part[0xc];   // b0
    int count;        // bc
};

// src: reasoned; BSCompoundFrustum_Process on the +0xb0 part when the count is set, else false. Name unknown.
bool BSCompoundFrustum_Process_2(void* a, Object_141cf0eb0* object)
{
    if (object->count) {
        return BSCompoundFrustum_Process(a, object->part);
    }
    return false;
}
}   // namespace f4m_141cf0eb0

// @f4 0x141cf0ec0
// BSCompoundFrustum::Process   bscompoundfrustum.cpp:2017
namespace f4m_141cf0ed0 {
// src: PC_PDB_2019
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019, with plane storage and active mask inferred from their use
class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiPlane m_akPlanes[6];
    uint32_t m_uiActivePlanes;
};

// src: PC_PDB_2019 (array type and allocator)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Items() { return static_cast<T*>(this->data); }
};

class NiCamera;
namespace BSCoreUtils
{
struct BSCPUFeatures;
}

// src: PC_PDB_2019
class BSCompoundFrustum
{
public:
    bool Process(const NiBound& aBound);

protected:
    // src: PC_PDB_2019 0x141cf34e0
    bool TestNotContained(const NiBound& aBound, NiFrustumPlanes& aPlanes);

    // src: PC_PDB_2019 (type), reasoned names for the opcode and branch destinations
    struct FunctionOp
    {
        int opcode;
        uint32_t onTrue;
        uint32_t onFalse;
    };

    // src: reasoned names for the terminal and plane-test operations
    enum
    {
        Accept = 2,
        Reject = 3,
        TestOverlap = 7,
        TestContainment = 8
    };

    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> kPlanes;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;
};

// src: reasoned name for testing a bound against the frustum's active planes
static inline bool OverlapsActivePlanes(const NiBound& aBound, const NiFrustumPlanes& planes)
{
    bool passed = true;
    if (planes.m_uiActivePlanes)
    {
        const NiPlane* plane = planes.m_akPlanes;
        int planeIndex = 0;
        uint32_t planeBit = 1;
        do
        {
            if (planeBit & planes.m_uiActivePlanes)
            {
                const NiPoint3& center = aBound.m_kCenter;
                const NiPoint3& normal = plane->m_kNormal;
                const float distance = normal.x * center.x + normal.y * center.y +
                                       normal.z * center.z - plane->m_fConstant;
                if (!(distance > -aBound.m_fRadius))
                    break;
            }
            planeBit = _rotl(planeBit, 1);
            ++planeIndex;
            ++plane;
        } while (planeIndex < 6);
        passed = planeIndex == 6;
    }
    return passed;
}

// src: PC_PDB_2019 0x141cf0ed0
bool BSCompoundFrustum::Process(const NiBound& aBound)
{
    bool passed = true;
    if (iFreeOp > 0)
    {
        uint32_t opIndex = iFirstOp;
        const FunctionOp* ops = kFunctionOperators.Items();
        const FunctionOp* op = &ops[opIndex];
        int opcode = op->opcode;
        while (opcode != Accept)
        {
            if (opcode == Reject)
                break;

            switch (opcode)
            {
            case TestContainment:
                passed = TestNotContained(aBound, kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)]);
                break;
            case TestOverlap:
            {
                const NiFrustumPlanes& planes = kPlanes.Items()[static_cast<uint32_t>(ops[opIndex + 1].opcode)];
                passed = OverlapsActivePlanes(aBound, planes);
                break;
            }
            default:
                passed = false;
                break;
            }

            if (passed)
                opIndex = op->onTrue;
            else
                opIndex = op->onFalse;

            op = &ops[opIndex];
            opcode = op->opcode;
        }
        passed = ops[opIndex].opcode == Accept;
    }
    return passed;
}
}   // namespace f4m_141cf0ed0

// @f4 0x141cf1030
// BSCompoundFrustum::ProcessPlane   bscompoundfrustum.cpp:919
namespace f4m_141cf1040 {
struct Plane{float x,y,z,w;};struct Frustum{Plane planes[6];unsigned active,unk64;unsigned long long unk68;};struct Node{unsigned type,yes,no;};struct Point{float x,y,z;};
extern const char NiPoint3_ZERO[];
class BSOcclusionPlane{public:bool BSOcclusionPlane_WithinFrustum(Frustum*,int,const char*);bool BSOcclusionPlane_CompletelyWithinFrustum(Frustum*);};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{};class BSCompoundFrustum{public:Array planes;Array nodes;Frustum view;Point pos;void* camera;void* features;int freePlane,count,root;bool skip,prethreaded;bool ProcessPlane(BSOcclusionPlane*);};
// src: PC_PDB_2019 0x141cf1040
bool BSCompoundFrustum::ProcessPlane(BSOcclusionPlane* query){Frustum* result=0;bool success=true;if(count>0){unsigned index=root;while(static_cast<Node*>(nodes.data)[index].type!=2&&static_cast<Node*>(nodes.data)[index].type!=3){bool passed=false;switch(static_cast<Node*>(nodes.data)[index].type){case 7:result=&static_cast<Frustum*>(planes.data)[static_cast<Node*>(nodes.data)[index+1].type];passed=query->BSOcclusionPlane_WithinFrustum(result,0,NiPoint3_ZERO);break;case 8:result=&static_cast<Frustum*>(planes.data)[static_cast<Node*>(nodes.data)[index+1].type];passed=!query->BSOcclusionPlane_CompletelyWithinFrustum(result);break;}index=passed?static_cast<Node*>(nodes.data)[index].yes:static_cast<Node*>(nodes.data)[index].no;}success=static_cast<Node*>(nodes.data)[index].type==2;}return success;}
}   // namespace f4m_141cf1040

// @f4 0x141cf1140
// BSCompoundFrustum::ProcessMultiBound   bscompoundfrustum.cpp:851
namespace f4m_141cf1150 {
// One node of the condition tree: a type and the next node for each outcome.
struct TreeNode
{
	unsigned int type;   // 2 = pass leaf, 3 = fail leaf, 7/8 = test nodes
	unsigned int onTrue; // also the operand index when this is the node after a test
	unsigned int onFalse;
};

struct TreeOperand
{
	char data[0x70];
};

class TreeContext
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
	virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
	virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
	virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
	virtual bool TestA(TreeOperand* op);  // slot 0x160
	virtual bool TestB(TreeOperand* op);  // slot 0x168
};

struct ConditionTree
{
	TreeOperand* operands;   // 0x00
	char pad08[0x10];
	TreeNode* nodes;         // 0x18
	char pad20[0xa4];
	int nodeCount;           // 0xc4
	unsigned int rootIndex;  // 0xc8

	bool WalkToLeaf(TreeContext* context);
};

// Walks the tree from its root until a leaf; true when it ends on a pass leaf (an empty tree passes).
// src: reasoned name (walks typed test nodes down to a pass or fail leaf)
bool ConditionTree::WalkToLeaf(TreeContext* context)
{
	if (nodeCount > 0)
	{
		unsigned int index = rootIndex;
		while (nodes[index].type != 2 && nodes[index].type != 3)
		{
			bool result;
			switch (nodes[index].type)
			{
			case 7:
				{
					TreeOperand* operand = &operands[nodes[index + 1].type];
					result = context->TestA(operand);
				}
				break;
			case 8:
				{
					TreeOperand* operand = &operands[nodes[index + 1].type];
					result = !context->TestB(operand);
				}
				break;
			default:
				result = false;
				break;
			}
			if (result)
				index = nodes[index].onTrue;
			else
				index = nodes[index].onFalse;
		}
		return nodes[index].type == 2 ? true : false;
	}
	return true;
}
}   // namespace f4m_141cf1150

// @f4 0x141cf1250
// BSCompoundFrustum::ProcessOcclusionShape   bscompoundfrustum.cpp:895
namespace f4m_141cf1260 {
class DispatchInterface141cf1260_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSOcclusionBox_UpdateVertices(uint64_t);
uint64_t BSCompoundFrustum_ProcessMultiBound(uint64_t, uint64_t);
uint64_t BSCompoundFrustum_ProcessPlane(uint64_t, uint64_t);

uint64_t BSCompoundFrustum_ProcessOcclusionShape(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cf1260_16*>(arg2)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        return BSCompoundFrustum_ProcessPlane(arg1, arg2);
    }
    BSOcclusionBox_UpdateVertices(arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x1d0);
    return BSCompoundFrustum_ProcessMultiBound(arg1, value4);
}
}   // namespace f4m_141cf1260

// @f4 0x141cf12b0
// BSCompoundFrustum::SetCamera   bscompoundfrustum.cpp:107
namespace f4m_141cf12c0 {
struct Arg1;
struct Object;

struct Member70_Arg1
{
	char data[0x30];
};

struct Member160_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x70];
	Member70_Arg1 k70;
	unsigned int ua0;
	unsigned int ua4;
	unsigned int ua8;
	char padac[0xb4];
	Member160_Arg1 k160;
};

struct Member30_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	unsigned int ua0;
	unsigned int ua4;
	unsigned int ua8;
	char padac[0x4];
	Arg1* pb0;
	char padb8[0x8];
	unsigned __int64 uc0;
	unsigned int uc8;
	unsigned short ucc;
};

void NiFrustumPlanes_Set(void*, void*, void*);

void BSCompoundFrustum_SetCamera(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	NiFrustumPlanes_Set(&apThis->k30, &apArg1->k160, &apArg1->k70);
	apThis->ua0 = apArg1->ua0;
	apThis->ua4 = apArg1->ua4;
	unsigned int v0 = apArg1->ua8;
	apThis->ua8 = v0;
	}
	apThis->pb0 = apArg1;
	apThis->uc0 = 0;
	apThis->ucc = 0;
	apThis->uc8 = 0;
}
}   // namespace f4m_141cf12c0

// @f4 0x141cf1330
// BSCompoundFrustum::StartGroupIntersection   bscompoundfrustum.cpp:131
namespace f4m_141cf1340 {
extern "C" void BSTArray_SetSize(void* self, int count);

struct FUN_141cf1340_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    int unk28;
    uint32_t unk2c;
    uint8_t unk30[0x94];
    int unkC4;
};

extern "C" void BSCompoundFrustum_StartGroupIntersection(FUN_141cf1340_Struct* self)
{
    int count = self->unkC4 + 1;
    if (count < self->unk28) {
    } else {
        BSTArray_SetSize(reinterpret_cast<uint8_t*>(self) + 0x18, self->unk28 + 0xA);
    }
    uint32_t index = static_cast<uint32_t>(self->unkC4);
    uint64_t offset = static_cast<uint64_t>(index) * 3;
    int* data = reinterpret_cast<int*>(self->unk18);
    data[offset] = 4;
    ++self->unkC4;
}
}   // namespace f4m_141cf1340

// @f4 0x141cf1380
// BSCompoundFrustum::StartGroupUnion   bscompoundfrustum.cpp:142
namespace f4m_141cf1390 {
extern "C" void BSTArray_SetSize(void* self, int count);

struct Cls_141cf1390 {
    uint8_t unk00[0x18];
    int* data;
    uint8_t unk20[0x8];
    int capacity;
    uint8_t unk2c[0x98];
    int count;
    uint8_t unkc8[0x5];
    uint8_t flagcd;
};

extern "C" void BSCompoundFrustum_StartGroupUnion(Cls_141cf1390* self)
{
    int next = self->count + 1;
    if (next < self->capacity) {
        goto skip;
    }
    BSTArray_SetSize(&self->data, self->capacity + 10);
skip:
    uint64_t idx = static_cast<uint32_t>(self->count);
    self->flagcd = 0;
    self->data[idx * 3] = 5;
    self->count = self->count + 1;
}
}   // namespace f4m_141cf1390

// @f4 0x141cf13e0
// BSCompoundFrustum::EndGroup   bscompoundfrustum.cpp:156
namespace f4m_141cf13f0 {
// A 12-byte record whose first dword is its kind.
struct Record {
    uint32_t kind;
    uint32_t unk04;
    uint32_t unk08;
};

// BSTArray<Record> with its resize member.
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    Record& operator[](uint32_t index) { return static_cast<Record*>(data)[index]; }
    bool BSTArray_SetSize(uint32_t newSize);
};

struct RecordList {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordArray records;   // +0x18
    uint8_t unk30[0x94];
    int32_t count;         // +0xc4
    uint32_t unkc8;
    uint8_t unkcc;
    uint8_t pending;       // +0xcd

    void BSCompoundFrustum_EndGroup();
};

// Appends a record of kind 6, growing the array by ten when it is full.
void RecordList::BSCompoundFrustum_EndGroup()
{
    if (count + 1 >= static_cast<int32_t>(records.size))
        records.BSTArray_SetSize(records.size + 10);
    pending = 0;
    records[count].kind = 6;
    ++count;
}
}   // namespace f4m_141cf13f0

// @f4 0x141cf1590
// BSCompoundFrustum::AddOcclusionShapeIfVisible   bscompoundfrustum.cpp:211
namespace f4m_141cf15a0 {
// src: reasoned (an object with a ready check in virtual slot 40)
class Object_141cf15a0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();

    virtual bool IsReady(); // slot 40

    uint8_t  unk008[0x48];
    int32_t  state;   // 0x50: 1 accepted, 2 rejected
    uint8_t  unk054[0x17C];
    void*    owner;   // 0x1D0
};

// src: reasoned
struct Filter_141cf15a0
{
    bool BSCompoundFrustum_ProcessPlane(Object_141cf15a0* object);
    bool BSCompoundFrustum_ProcessMultiBound(void* owner);
};

void BSOcclusionBox_UpdateVertices(Object_141cf15a0* object);

// src: reasoned
struct Manager_141cf15a0
{
    void BSCompoundFrustum_AddOcclusionShapeIfVisible(Object_141cf15a0* object, Filter_141cf15a0* filter);
    void BSCompoundFrustum_AddOcclusionPlane(Object_141cf15a0* object);
    bool BSCompoundFrustum_AddOcclusionBox(Object_141cf15a0* object);
};

// Handles an object: a ready, accepted object that passes the filter is processed; otherwise it is prepared and
// its state set to accepted (1) or rejected (2).
void Manager_141cf15a0::BSCompoundFrustum_AddOcclusionShapeIfVisible(Object_141cf15a0* object, Filter_141cf15a0* filter)
{
    if (object->IsReady())
    {
        if (object->state == 1 && (!filter || filter->BSCompoundFrustum_ProcessPlane(object)))
        {
            BSCompoundFrustum_AddOcclusionPlane(object);
        }
        return;
    }
    bool accepted = false;
    BSOcclusionBox_UpdateVertices(object);
    if (!filter || filter->BSCompoundFrustum_ProcessMultiBound(object->owner))
    {
        accepted = BSCompoundFrustum_AddOcclusionBox(object);
    }
    object->state = accepted ? 1 : 2;
}
}   // namespace f4m_141cf15a0

// @f4 0x141cf1650
// BSCompoundFrustum::AddOcclusionShapeIfBaseVisible   bscompoundfrustum.cpp:242
namespace f4m_141cf1660 {
class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiCamera {
    unsigned char spatialState[0xa0];
public:
    NiPoint3 worldTranslation;
};

class NiPlane {
    __m128 equation;
};

class NiFrustumPlanes {
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int planeMask;
};

class BSOcclusionShape : public NiObject {
    unsigned char shapeState[0x50 - sizeof(NiObject)];

public:
    enum Visibility { Untested, Visible, Hidden };
    virtual bool IsPlane() const = 0;
    Visibility visibility;
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
    bool WithinFrustumDistFirst(const NiFrustumPlanes& planes, const NiPoint3& position);
};

class BSOcclusionBox : public BSOcclusionShape {
public:
    bool WithinFrustum(const NiCamera& camera, const NiFrustumPlanes& planes);
};

namespace BSCoreUtils { struct BSCPUFeatures; }

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

class BSCompoundFrustum {
public:
    void AddOcclusionShapeIfBaseVisible(BSOcclusionShape* shape, const NiFrustumPlanes& baseFrustum, bool& startGroup);
    void StartGroupIntersection();
    void AddOcclusionPlane(BSOcclusionPlane* plane);
    bool AddOcclusionBox(BSOcclusionBox* box);

private:
    struct FunctionOp;
    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> planeSets;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> operations;
    NiFrustumPlanes cameraPlanes;
    NiPoint3 cameraPosition;
    const NiCamera* camera;
    const BSCoreUtils::BSCPUFeatures* cpuFeatures;
    unsigned int planeSetCount;
    unsigned int operationCount;
};

// src: PC_PDB_2019 0x141cf1660
void BSCompoundFrustum::AddOcclusionShapeIfBaseVisible(BSOcclusionShape* shape, const NiFrustumPlanes& baseFrustum, bool& startGroup)
{
    if (shape->IsPlane()) {
        BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(shape);
        if (plane->visibility == BSOcclusionShape::Visible ||
            (plane->visibility == BSOcclusionShape::Untested && plane->WithinFrustumDistFirst(baseFrustum, camera->worldTranslation))) {
            if (startGroup) {
                StartGroupIntersection();
                startGroup = false;
            }
            AddOcclusionPlane(plane);
        }
    } else {
        BSOcclusionBox* box = static_cast<BSOcclusionBox*>(shape);
        bool visible = false;
        if (box->visibility == BSOcclusionShape::Visible ||
            (box->visibility == BSOcclusionShape::Untested && box->WithinFrustum(*camera, baseFrustum))) {
            if (startGroup)
                StartGroupIntersection();
            const unsigned int operationsBeforeBox = operationCount;
            visible = AddOcclusionBox(box);
            if (startGroup) {
                if (operationsBeforeBox == operationCount)
                    --operationCount;
                else
                    startGroup = false;
            }
        }
        box->visibility = visible ? BSOcclusionShape::Visible : BSOcclusionShape::Hidden;
    }
}
}   // namespace f4m_141cf1660

// @f4 0x141cf1d50
// BSCompoundFrustum::AddOcclusionBox   bscompoundfrustum.cpp:452
namespace f4m_141cf1d60 {
// src: PC_PDB_2019 0x141cf1d60

struct FrustumPlane {
    uint8_t unk00[0x70];
};

struct FrustumOp {
    int op;
    uint32_t unk04;
    uint32_t unk08;
};

struct FrustumOpArray {
    FrustumOp* data; // +0x00 (+0x18)
    uint64_t unk08;  // +0x08 (+0x20)
    int capacity;    // +0x10 (+0x28)
    int unk14;       // +0x14 (+0x2c)
};

struct BSOcclusionBox;

struct BSCompoundFrustum {
    FrustumPlane* planes;   // +0x00
    uint64_t unk08;         // +0x08
    int planesCapacity;     // +0x10
    uint32_t unk14;         // +0x14
    FrustumOpArray ops;     // +0x18
    uint8_t unk30[0x80];    // +0x30..+0xaf
    void* unkB0;            // +0xb0
    uint64_t unkB8;         // +0xb8
    uint32_t numPlanes;     // +0xc0
    uint32_t numOps;        // +0xc4
    bool BSCompoundFrustum_AddOcclusionBox(BSOcclusionBox* box);
};

extern "C" {
    __declspec(thread) extern uint32_t etMemContextS;
    void BSTArray_SetSize_2(BSCompoundFrustum* self, int newCap);
    bool BSOcclusionBox_GetFrustumPlanes(BSOcclusionBox* box, void* arg2, FrustumPlane* p0, FrustumPlane* p1);
    void BSTArray_SetSize(FrustumOpArray* ops, int newCap);
}

struct ScopedMemTag {
    uint32_t old;
    ScopedMemTag(uint32_t tag) {
        old = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedMemTag() {
        etMemContextS = old;
    }
};

bool BSCompoundFrustum::BSCompoundFrustum_AddOcclusionBox(BSOcclusionBox* box) {
    ScopedMemTag memTag(0x18);

    if ((int)numPlanes + 2 >= planesCapacity) {
        BSTArray_SetSize_2(this, planesCapacity + 4);
    }
    bool ok = BSOcclusionBox_GetFrustumPlanes(box, unkB0, &planes[numPlanes], &planes[numPlanes + 1]);
    if (ok) {
        if ((int)numOps + 6 >= ops.capacity) {
            BSTArray_SetSize(&ops, ops.capacity + 10);
        }
        ops.data[numOps++].op = 5;
        ops.data[numOps++].op = 8;
        ops.data[numOps++].op = numPlanes;
        ops.data[numOps++].op = 8;
        ops.data[numOps++].op = numPlanes + 1;
        ops.data[numOps++].op = 6;
        numPlanes += 2;
    }

    return ok;
}
}   // namespace f4m_141cf1d60

// @f4 0x141cf1ed0
// BSCompoundFrustum::AddCompoundFrustum   bscompoundfrustum.cpp:499
namespace f4m_141cf1ee0 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint& operator=(const FrustumPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct FrustumPlane {
    FrustumPoint normal;
    float constant;
};
struct FrustumPlaneSet {
    FrustumPlane planes[6];
    unsigned activePlanes, state[3];
    FrustumPlaneSet& operator=(const FrustumPlaneSet& other) {
        for (unsigned i = 0; i < 6; ++i) planes[i] = other.planes[i];
        activePlanes = other.activePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct FrustumOp {
    int operation, onPass, onFail;
};
template<class T> struct FrustumArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
typedef FrustumArray<FrustumPlaneSet> FrustumPlaneArray;
typedef FrustumArray<FrustumOp> FrustumOpArray;
struct BSCompoundFrustum {
    enum { Portal = 7, Occlusion = 8 };
    void Append(const BSCompoundFrustum* src);
    FrustumPlaneArray planeSets;
    FrustumOpArray ops;
    FrustumPlaneSet viewPlanes;
    FrustumPoint viewPosition;
    const struct NiCamera* camera;
    const struct BSCPUFeatures* cpuFeatures;
    int freePlane, freeOp, initialOp;
    bool viewEnabled, prethreaded;
};
extern void BSTArray_SetSize(FrustumOpArray*, unsigned);
extern void BSTArray_SetSize_2(FrustumPlaneArray*, unsigned);

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() { etMemContextS = previous; }
};
// src: reasoned from the compound frustum plane and operator arrays
void BSCompoundFrustum::Append(const BSCompoundFrustum* src) {
    MemoryContext context(24);
    if (freeOp + src->freeOp + 1 >= static_cast<int>(ops.size)) {
        int needed = src->freeOp + 1;
        BSTArray_SetSize(&ops, ops.size + (needed > 10 ? needed : 10));
    }
    if (freePlane + src->freePlane + 1 >= static_cast<int>(planeSets.size)) {
        int needed = src->freePlane + 1;
        BSTArray_SetSize_2(&planeSets, planeSets.size + (needed > 4 ? needed : 4));
    }
    prethreaded = false;
    for (int i = 0; i < src->freeOp; ++i)
        ops[static_cast<unsigned>(freeOp + i)].operation = src->ops[static_cast<unsigned>(i)].operation;
    for (int i = 0; i < src->freePlane; ++i)
        planeSets[static_cast<unsigned>(freePlane + i)] = src->planeSets[static_cast<unsigned>(i)];
    if (freePlane) {
        for (int i = freeOp; i < freeOp + src->freeOp; ++i) {
            int op = ops[static_cast<unsigned>(i)].operation;
            if (op == Portal || op == Occlusion) {
                ops[static_cast<unsigned>(i + 1)].operation += freePlane;
                ++i;
            }
        }
    }
    freeOp += src->freeOp;
    freePlane += src->freePlane;
    context.restore();
}
}   // namespace f4m_141cf1ee0

// @f4 0x141cf2140
// BSCompoundFrustum::ShiftOps   bscompoundfrustum.cpp:555
namespace f4m_141cf2150 {
// src: PC_PDB_2019 0x141cf2150
struct BSCompoundFrustum_FunctionOp {
    int op;
    int jp;
    int jf;
};

struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(unsigned int aiNewSize);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int i) { return static_cast<BSCompoundFrustum_FunctionOp*>(data)[i]; }
};

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};

struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_uiPad0;
    unsigned int m_uiPad1;
};

struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSCompoundFrustum {
    NiFrustumPlanesArray kPlanes;
    BSCompoundFrustum_FunctionOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    void* pCamera;
    void* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;

    void ShiftOps(int aiShift, bool abFillNoop);
};

void BSCompoundFrustum::ShiftOps(int aiShift, bool abFillNoop)
{
    if (aiShift > 0) {
        if (iFreeOp + aiShift >= static_cast<int>(kFunctionOperators.size)) {
            int grow = aiShift > 10 ? aiShift : 10;
            kFunctionOperators.SetSize(kFunctionOperators.size + grow);
        }
        int i = iFreeOp + aiShift - 1;
        for (; i >= aiShift; --i)
            kFunctionOperators[i].op = kFunctionOperators[i - aiShift].op;
        if (abFillNoop) {
            for (; i > 0; --i)
                kFunctionOperators[i].op = 0;
        }
        iFreeOp += aiShift;
    } else if (aiShift < 0) {
        aiShift = -aiShift;
        if (iFreeOp > aiShift) {
            for (int j = 0; j < iFreeOp - aiShift; ++j)
                kFunctionOperators[j].op = kFunctionOperators[j + aiShift].op;
            iFreeOp -= aiShift;
        } else {
            iFreeOp = 0;
        }
    }
}
}   // namespace f4m_141cf2150

// @f4 0x141cf2290
// BSCompoundFrustum::MakeIntoUnion   bscompoundfrustum.cpp:602
namespace f4m_141cf22a0 {
class NiPlane {
    __m128 equation;
};

class NiFrustumPlanes {
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int planeMask;
};

class NiCamera;
namespace BSCoreUtils { struct BSCPUFeatures; }

class NiFrustumPlanesArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct BSCompoundFrustum_FunctionOp {
    enum Code { GroupIntersection = 4, GroupUnion, EndGroup };
    Code code;
    unsigned int argument1;
    unsigned int argument2;
};

class BSCompoundFrustum_FunctionOpArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int index) {
        return static_cast<BSCompoundFrustum_FunctionOp*>(data)[index];
    }
};

struct BSCompoundFrustum {
    void MakeIntoUnion();
    void ShiftOps(int shift, bool clearNew);

private:
    typedef BSCompoundFrustum_FunctionOp FunctionOp;

    void EnsureOperationSpace() {
        if (operationCount + 1 >= static_cast<int>(operations.size))
            operations.SetSize(operations.size + 10);
    }
    NiFrustumPlanesArray planeSets;
    BSCompoundFrustum_FunctionOpArray operations;
    NiFrustumPlanes cameraPlanes;
    NiPoint3 cameraPosition;
    const NiCamera* camera;
    const BSCoreUtils::BSCPUFeatures* cpuFeatures;
    int planeSetCount;
    int operationCount;
};

inline void BSCompoundFrustum::ShiftOps(int shift, bool clearNew) {
    if (shift > 0) {
        if (operationCount + shift >= static_cast<int>(operations.size)) {
            const int growth = shift > 10 ? shift : 10;
            operations.SetSize(operations.size + growth);
        }

        int index = operationCount + shift - 1;
        for (; index >= shift; --index)
            operations[index].code = operations[index - shift].code;
        if (clearNew) {
            for (; index > 0; --index)
                operations[index].code = static_cast<FunctionOp::Code>(0);
        }
        operationCount += shift;
    } else if (shift < 0) {
        const int removed = -shift;
        if (operationCount <= removed) {
            operationCount = 0;
        } else {
            for (int index = 0; index < operationCount - removed; ++index)
                operations[index].code = operations[index + removed].code;
            operationCount -= removed;
        }
    }
}

// src: PC_PDB_2019 0x141cf22a0
void BSCompoundFrustum::MakeIntoUnion() {
    if (operations[0].code == FunctionOp::GroupUnion) {
        int depth = 1;
        int index = 1;
        while (depth > 0 && index < operationCount) {
            switch (operations[index].code) {
            case FunctionOp::GroupIntersection:
            case FunctionOp::GroupUnion:
                ++depth;
                break;
            case FunctionOp::EndGroup:
                --depth;
                break;
            }
            ++index;
        }
        if (index == operationCount && depth == 0) {
            --operationCount;
            return;
        }
    }

    EnsureOperationSpace();
    ShiftOps(1, false);
    operations[0].code = FunctionOp::GroupUnion;
}
}   // namespace f4m_141cf22a0

// @f4 0x141cf23a0
// BSCompoundFrustum::MakeIntoIntersection   bscompoundfrustum.cpp:656
namespace f4m_141cf23b0 {
// One entry of the type sequence.  src: reasoned name
struct Elem {
    int32_t type;   // +0x00
    int32_t f1;     // +0x04
    int32_t f2;     // +0x08
};

// The object owning the type sequence.  src: reasoned name
struct Obj {
    uint8_t pad0[0x18];
    Elem* data;        // +0x18
    uint8_t pad20[0x08];
    int32_t capacity;  // +0x28
    uint8_t pad2c[0xc4 - 0x2c];
    int32_t count;     // +0xc4
};

extern "C" void BSTArray_SetSize(Elem** dataSlot, uint32_t newCapacity);

// Consumes a balanced type run from the front or pushes a new run start.  src: reasoned name
void BSCompoundFrustum_MakeIntoIntersection(Obj* self)
{
    Elem* data = self->data;
    if (data->type == 4) {
        int32_t depth = 1;
        int32_t i;
        for (i = 1; depth > 0 && i < self->count; ++i) {
            int32_t v = data[(uint32_t)i].type;
            if (v >= 4) {
                if (v > 5) {
                    if (v == 6)
                        --depth;
                } else
                    ++depth;
            }
        }
        if (i == self->count && depth == 0) {
            self->count = self->count - 1;
            return;
        }
    }
    if (self->count + 1 >= self->capacity)
        BSTArray_SetSize(&self->data, self->capacity + 0xa);
    if (self->count + 1 >= self->capacity)
        BSTArray_SetSize(&self->data, self->capacity + 0xa);
    for (int32_t j = self->count; j >= 1; --j)
        self->data[(uint32_t)j].type = self->data[(uint32_t)(j - 1)].type;
    Elem* d = self->data;
    ++self->count;
    d->type = 4;
}
}   // namespace f4m_141cf23b0

// @f4 0x141cf24b0
// BSCompoundFrustum::BuildForPortal   bscompoundfrustum.cpp:713
namespace f4m_141cf24c0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPlane {
  NiPoint3 normal;
  float constant;
};
struct Frustum {
  NiPlane planes[6];
  unsigned active;
  float frustumState[3];
};
struct Operator {
  unsigned value, pass, fail;
};
struct BSPortal {
  char geometry[0x108];
  bool clippedEdges[4];
  bool BSOcclusionPlane_WithinFrustumFullTest(const Frustum &);
  unsigned openEdges() const {
    return (((((!clippedEdges[3] * 2u) | !clippedEdges[2]) * 2u) |
             !clippedEdges[1]) *
            2u) |
           !clippedEdges[0];
  }
};
struct OperatorArray {
  Operator *data;
  unsigned size, capacity;
  void *allocator;
  void BSTArray_SetSize(unsigned);
};
struct BSCompoundFrustum {
  Frustum *planes;
  unsigned capacity, allocation;
  void *planeStorage;
  OperatorArray ops;
  char frustumState[0x90];
  unsigned numFrusta;
  int numOps;
  void BSTArray_SetSize_2(unsigned);
  void BSCompoundFrustum_RemoveEmptyGroups();
  // src: FNV twin BSCompoundFrustum::BuildForPortal.
  void BuildForPortal(const BSCompoundFrustum &source, BSPortal *portal);
};
void BSCompoundFrustum::BuildForPortal(const BSCompoundFrustum &source,
                                       BSPortal *portal) {
  int opOffset = 0, frustumOffset = 0;
  int count = source.numOps;
  ops.BSTArray_SetSize(count);
  BSTArray_SetSize_2(source.numFrusta);
  for (int i = 0; i < count; ++i) {
    switch (source.ops.data[unsigned(i)].value) {
    case 7:
    case 8: {
      bool intersect = portal->BSOcclusionPlane_WithinFrustumFullTest(
          source.planes[source.ops.data[unsigned(i + 1)].value]);
      ops.data[unsigned(i - opOffset)].value =
          source.ops.data[unsigned(i)].value;
      ++numOps;
      ops.data[unsigned(i - opOffset + 1)].value = numFrusta;
      ++numOps;
      const Frustum &original =
          source.planes[source.ops.data[unsigned(i + 1)].value];
      planes[unsigned(source.ops.data[unsigned(i + 1)].value - frustumOffset)] =
          original;
      ++numFrusta;
      if (intersect && portal->openEdges() == 15)
        planes[unsigned(source.ops.data[unsigned(i + 1)].value - frustumOffset)]
            .active = 0;
      ++i;
      break;
    }
    default:
      ops.data[unsigned(i - opOffset)].value =
          source.ops.data[unsigned(i)].value;
      ++numOps;
      break;
    }
  }
  numOps = count - opOffset;
  BSCompoundFrustum_RemoveEmptyGroups();
}
}   // namespace f4m_141cf24c0

// @f4 0x141cf2760
// BSCompoundFrustum::GetActivePlaneState   bscompoundfrustum.cpp:795
namespace f4m_141cf2770 {
struct BoneEntry_141cf2770
{
    uint8_t unk00[0x60];
    uint32_t value;
    uint8_t unk64[0x0c];
};

struct Skeleton_141cf2770
{
    BoneEntry_141cf2770* bones;
    uint8_t unk08[0x08];
    uint32_t count;
    uint8_t unk14[0x7c];
    uint32_t unk90;
    uint8_t unk94[0x2c];
    uint32_t unkC0;
};

void BSCompoundFrustum_GetActivePlaneState(Skeleton_141cf2770* skeleton, uint32_t* __restrict values)
{
    uint32_t limit = skeleton->unkC0;
    values[0] = skeleton->unk90;
    if (skeleton->count < limit)
        limit = skeleton->count;

    BoneEntry_141cf2770* bone = skeleton->bones;
    uint32_t* end = values + limit;
    if (values != end)
    {
        do
        {
            uint32_t boneValue = bone->value;
            ++values;
            ++bone;
            *values = boneValue;
        } while (values != end);
    }
}
}   // namespace f4m_141cf2770

// @f4 0x141cf27b0
// BSCompoundFrustum::SetActivePlaneState   bscompoundfrustum.cpp:825
namespace f4m_141cf27c0 {
struct BoneEntry_141cf27c0
{
    uint8_t unk00[0x60];
    uint32_t value;                 
    uint8_t unk64[0x0c];
};

struct Skeleton_141cf27c0
{
    BoneEntry_141cf27c0* bones;     
    uint8_t unk08[0x08];
    uint32_t count;                 
    uint8_t unk14[0x7c];
    uint32_t unk90;                 
    uint8_t unk94[0x2c];
    uint32_t unkC0;                 
};

void BSCompoundFrustum_SetActivePlaneState(Skeleton_141cf27c0* skeleton, uint32_t* values)
{
    uint32_t limit = skeleton->unkC0;
    skeleton->unk90 = values[0];
    if (skeleton->count < limit)
        limit = skeleton->count;

    BoneEntry_141cf27c0* bone = skeleton->bones;
    uint32_t* end = values + limit;
    if (values != end)
    {
        do
        {
            ++values;
            bone->value = *values;
            ++bone;
        } while (values != end);
    }
}
}   // namespace f4m_141cf27c0

// @f4 0x141cf2800
// BSCompoundFrustum::RemoveEmptyGroups   bscompoundfrustum.cpp:970
namespace f4m_141cf2810 {
struct Entry_FUN_141cf2810 {int type;int a,b;};
struct Object_FUN_141cf2810 {char first[0x18];Entry_FUN_141cf2810* data;char unknown20[0xa4];int count;void BSCompoundFrustum_RemoveEmptyGroups();};
void Object_FUN_141cf2810::BSCompoundFrustum_RemoveEmptyGroups() {
 int original = 0;
 int removed = count;
 for (int i = 0; i < count; i++) {
  while (i < count && count > 0 && (data[(unsigned)(i + original)].type == 4 || data[(unsigned)(i + original)].type == 5) && data[(unsigned)(i + original + 1)].type == 6) {
   original += 2;
   count -= 2;
  }
  if (i + original < removed) {
   int* source = &data[(unsigned)(i + original)].type;
   data[(unsigned)(i)].type = *source;
   if (data[(unsigned)(i)].type == 7 || data[(unsigned)(i)].type == 8) {
    int* next = &data[(unsigned)(i + original + 1)].type;
    data[(unsigned)(i + 1)].type = *next;
    i++;
   }
  }
 }
}
}   // namespace f4m_141cf2810

// @f4 0x141cf2da0
// BSCompoundFrustum::VerifyGroups   bscompoundfrustum.cpp:1273
namespace f4m_141cf2db0 {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();

void BSCompoundFrustum_VerifyGroups(int64_t a1)
{
    int op;
    int balance;
    uint32_t index;

    balance = 0;
    index = 0;
    if (0 < *(int*)(a1 + 0xc4)) {
        do {
            op = *(int*)(*(int64_t*)(a1 + 0x18) + (uint64_t)index * 0xc);
            if ((unsigned int)(op - 4) > 1) {
                if (op == 6) {
                    balance = balance - 1;
                }
                else if ((unsigned int)(op - 7) <= 1) {
                    index = index + 1;
                }
            }
            else {
                balance = balance + 1;
            }
            if (balance < 0) {
                DebugBreak();
            }
            index = index + 1;
        } while ((int)index < *(int*)(a1 + 0xc4));
        if (balance != 0) {
            DebugBreak();
        }
    }
}
}   // namespace f4m_141cf2db0

// @f4 0x141cf2e20
// BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>::BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141cf2e30 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141cf2e30

// @f4 0x141cf2e40
// BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>::BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141cf2e50 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf2e50

// @f4 0x141cf2e60
// BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>::~BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141cf2e70 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141cf2e70

// @f4 0x141cf2ea0
// BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>::~BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141cf2eb0 {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiFrustumPlanesArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141cf2eb0

// @f4 0x141cf2f00
// BSCompoundFrustum::`scalar deleting destructor'
namespace f4m_141cf2f10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCompoundFrustum_dtor(void*, int);

void* BSCompoundFrustum_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSCompoundFrustum_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cf2f10

// @f4 0x141cf2f60
// BSGetCPUFeatures   bscoreutils_win32.inl:1321
#pragma push_macro("BIT")
namespace f4m_141cf2f70 {
namespace BSCoreUtils {
struct BSCPUFeatures {
  bool bLongMode;
  bool bFPU;
  bool bMMX;
  bool bMMXExt;
  bool bSSE;
  bool bSSE2;
  bool bSSE3;
  bool bSSSE3;
  bool bSSE41;
  bool bSSE42;
  bool bSSE4a;
  bool bAVX;
  bool bAVX2;
  bool bAVX512F;
  bool bAVX512DQ;
  bool bAVX512PF;
  bool bAVX512ER;
  bool bAVX512CD;
  bool bAVX512BW;
  bool bAVX512VL;
  bool bAES;
  bool bADX;
  bool bSHA;
  bool bXOP;
  bool bFMA;
  bool bFMA4;
};
}
extern BSCoreUtils::BSCPUFeatures pCPUFeatures_f;
extern bool bBSCPUFeaturesInitialized;
#define BIT(x, n) (((x) & (1 << (n))) != 0)

// src: PC_PDB_2019 0x141cf2f70
const BSCoreUtils::BSCPUFeatures *const BSGetCPUFeatures() {
  if (!bBSCPUFeaturesInitialized) {
    BSCoreUtils::BSCPUFeatures &f = pCPUFeatures_f;
    int info[4];
    __cpuid(info, 0);
    int maxLeaf = info[0];
    if (maxLeaf >= 1) {
      __cpuid(info, 1);
      f.bSSE3 = BIT(info[2], 0);
      f.bSSSE3 = BIT(info[2], 9);
      f.bFMA = BIT(info[2], 12);
      f.bSSE41 = BIT(info[2], 19);
      f.bSSE42 = BIT(info[2], 20);
      f.bAES = BIT(info[2], 25);
      f.bAVX = BIT(info[2], 28);
      f.bMMX = BIT(info[3], 23);
      f.bSSE = BIT(info[3], 25);
      f.bSSE2 = BIT(info[3], 26);
    }
    if (maxLeaf >= 7) {
      __cpuid(info, 7);
      f.bAVX2 = BIT(info[1], 5);
      f.bAVX512F = BIT(info[1], 16);
      f.bAVX512DQ = BIT(info[1], 17);
      f.bADX = BIT(info[1], 19);
      f.bAVX512PF = BIT(info[1], 26);
      f.bAVX512ER = BIT(info[1], 27);
      f.bAVX512CD = BIT(info[1], 28);
      f.bSHA = BIT(info[1], 29);
      f.bAVX512BW = BIT(info[1], 30);
      f.bAVX512VL = BIT(info[1], 31);
    }
    __cpuid(info, 0x80000000);
    if ((unsigned)info[0] >= 0x80000001) {
      __cpuid(info, 0x80000001);
      f.bSSE4a = BIT(info[2], 6);
      f.bXOP = BIT(info[2], 11);
      f.bFMA4 = BIT(info[2], 16);
      f.bFPU = BIT(info[3], 0);
      f.bMMXExt = BIT(info[3], 22);
      f.bLongMode = BIT(info[3], 29);
    }
    bBSCPUFeaturesInitialized = true;
  }
  return &pCPUFeatures_f;
}
}   // namespace f4m_141cf2f70
#pragma pop_macro("BIT")

// @f4 0x141cf3160
// BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cf3170 {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCompoundFrustum_FunctionOpArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf3170

// @f4 0x141cf3190
// BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cf31a0 {
struct NiFrustumPlanes;  // NiFrustumPlanes

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiFrustumPlanesArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf31a0

// @f4 0x141cf31d0
// BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141cf31e0 {
class NiPlane;
extern NiPlane* NiPlane_ctor(NiPlane*) throw();

class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane() { NiPlane_ctor(this); }
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBaseActivePlanes;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBaseActivePlanes(63) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141cf31e0
void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    NiFrustumPlanes* next = static_cast<NiFrustumPlanes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiFrustumPlanes;
}
}   // namespace f4m_141cf31e0

// @f4 0x141cf3240
// BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cf3250 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141cf3250

// @f4 0x141cf3250
// BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cf3260 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141cf3260

// @f4 0x141cf3260
// BSOcclusionPlane::GetChildSide   bsocclusionplane.h:124
namespace f4m_141cf3270 {
struct FUN_141cf3270_Struct
{
    uint8_t unk00[0x118];
    uint64_t unk118;
};

extern "C" uint32_t BSOcclusionPlane_GetChildSide(FUN_141cf3270_Struct* self)
{
    uint32_t result = 3;
    if (self->unk118 != 0)
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141cf3270

// @f4 0x141cf3280
// BSOcclusionPlane::GetLinkedPlane   bsocclusionplane.h:118
namespace f4m_141cf3290 {
struct Object_141cf3290
{
    void* BSOcclusionPlane_GetLinkedPlane(int32_t index) const;

    uint8_t unk00[0x110];
    void* items[1]; // 0x110
};

// Returns the item at the index.
void* Object_141cf3290::BSOcclusionPlane_GetLinkedPlane(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_141cf3290

// @f4 0x141cf3290
// BSOcclusionPlane::GetParentSide   bsocclusionplane.h:128
namespace f4m_141cf32a0 {
// Reasoned: 2 while the object at 0x110 is missing, else 0.
struct FUN_141cf32a0_Object
{
    uint32_t BSOcclusionPlane_GetParentSide() const;

    uint8_t unk000[0x110];
    void*   object; // 0x110
};

uint32_t FUN_141cf32a0_Object::BSOcclusionPlane_GetParentSide() const
{
    return object ? 0 : 2;
}
}   // namespace f4m_141cf32a0

// @f4 0x141cf32b0
// BSOcclusionPlane::QEdgeVisibleState   bsocclusionplane.h:134
namespace f4m_141cf32c0 {
struct FlagsObject {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100;
    uint8_t f108;
    uint8_t f109;
    uint8_t f10a;
    uint8_t f10b;

    int GetMask() const;
};

// src: reasoned name - packs four zero-tests into a four-bit mask
int FlagsObject::GetMask() const {
    int mask = (f10b == 0);
    mask = (mask << 1) | (f10a == 0);
    mask = (mask << 1) | (f109 == 0);
    mask = (mask << 1) | (f108 == 0);
    return mask;
}
}   // namespace f4m_141cf32c0

// @f4 0x141cf3300
// BSOcclusionBox::QMBShape   bsocclusionbox.h:89
namespace f4m_141cf3310 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* BSOcclusionBox_QMBShape(Obj* self) { return self->m_value; }
}   // namespace f4m_141cf3310

// @f4 0x141cf3310
// BSCompoundFrustum::QOpCount   bscompoundfrustum.h:127
namespace f4m_141cf3320 {
struct Obj {
    char m_pad[0xc4];
    int m_value;
};

int BSCompoundFrustum_QOpCount(Obj* self) { return self->m_value; }
}   // namespace f4m_141cf3320

// @f4 0x141cf3320
// BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141cf3330 {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSCompoundFrustum_FunctionOpArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cf3330

// @f4 0x141cf33b0
// BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141cf33c0 {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NiFrustumPlanesArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 112  /* sizeof(NiFrustumPlanes) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 112  /* sizeof(NiFrustumPlanes) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cf33c0

// @f4 0x142af5470
// `dynamic initializer for 'BSCompoundFrustum::CompoundFrustumCache''   bscompoundfrustum.cpp:2055
namespace f4m_142af5480 {
extern "C" void BSCompoundFrustum_ctor(void* self);
extern "C" void atexit_f(void* fn);
extern "C" void destroy_CompoundFrustumCache();
extern "C" uint8_t BSCompoundFrustum_CompoundFrustumCache;

extern "C" void init_CompoundFrustumCache()
{
    uint8_t* p = &BSCompoundFrustum_CompoundFrustumCache;
    int32_t count = 0x1F;
    do {
        BSCompoundFrustum_ctor(p);
        p += 0xD0;
        --count;
    } while (count >= 0);
    atexit_f(reinterpret_cast<void*>(&destroy_CompoundFrustumCache));
}
}   // namespace f4m_142af5480

// @f4 0x142af54b0
// `anonymous namespace'::`dynamic initializer for 'CacheLock''   bscompoundfrustum.cpp:2060
namespace f4m_142af54c0 {
void destroy_CacheLock();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CacheLock()
{
    atexit_f(destroy_CacheLock);
}
}   // namespace f4m_142af54c0

// @f4 0x142bfeab0
// `dynamic atexit destructor for 'BSCompoundFrustum::CompoundFrustumCache''
namespace f4m_142bfeac0 {
// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<T>::DestroyItems for the two element types (trivial element destructors).
void BSTArray_DestructItems_2(void* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems(void* array, uint32_t first, uint32_t count);

struct FirstArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~FirstArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear()
    {
        if (data)
        {
            BSTArray_DestructItems_2(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

struct SecondArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~SecondArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear()
    {
        if (data)
        {
            BSTArray_DestructItems(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

// One 0xD0-byte entry of the table; only the two arrays need cleanup.
struct TableEntry
{
    FirstArray first;    // 00
    SecondArray second;  // 18
    float values[40];    // 30
};

extern TableEntry BSCompoundFrustum_CompoundFrustumCache[32];

// Destroys the 32-entry table at exit.
void destroy_CompoundFrustumCache()
{
    TableEntry* entry = BSCompoundFrustum_CompoundFrustumCache + 32;
    int count = 32;
    while (--count >= 0)
    {
        --entry;
        entry->first.Clear();
        entry->second.Clear();
        entry->second.~SecondArray();
        entry->first.~FirstArray();
    }
}
}   // namespace f4m_142bfeac0

// @f4 0x142bfeba0
// `anonymous namespace'::`dynamic atexit destructor for 'CacheLock''
namespace f4m_142bfebb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_CacheLock()
{
}
}   // namespace f4m_142bfebb0
