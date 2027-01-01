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
