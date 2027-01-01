#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x14283b690
// BSMeshCombiner::DoCombine   bsmeshcombiner.cpp:258
namespace f4m_14283b6a0 {
template<class T> struct ArrayIterator {
    T *p;
    ArrayIterator(T *value) : p(value) {}
    bool operator!=(const ArrayIterator &other) const { return p != other.p; }
    T &operator*() const { return *p; }
    void operator++() { ++p; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ArrayIterator<T> begin() const { return !size ? 0 : static_cast<T *>(data); }
    ArrayIterator<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
class BSTriShape {
public:
    char object[0x158];
    unsigned char type;
};
class NiNode;
struct NodeDispatch {
    void *inherited[58];
    void (*AttachChild)(NiNode *, BSTriShape *, bool);
};
class NiNode {
public:
    NodeDispatch *dispatch;
    char sceneObject[0x100];
    unsigned __int64 flags;
    NiNode(unsigned);
};
class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSMeshCombiner {
public:
    struct ShapeEntry;
    struct DescEntry {
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };
    BSTArray<DescEntry> entries;
    BSTArray<BSTriShape *> markers;
    bool bGenerateExtra;
    NiNode *DoCombine(const char *apDebugRefname);
private:
    BSTriShape *CombineSameFormatGPU(const DescEntry &);
    BSTriShape *CombineSameFormat(const DescEntry &);
};
extern unsigned __int64 appTimer, BSTimer_uiFrequency, DAT_146723158;
extern unsigned DAT_1438cce00, DAT_146723148, DAT_14672314c, DAT_146723150;
extern char DAT_1438cc980[];
extern const char DAT_143097ca0[], DAT_143097d18[], DAT_143097d60[];
extern __int64 BSTimer_GetHighPrecisionTime(const void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern bool BSMeshCombinerUtility_QComputeShaderEnabledS();
extern void NiAVObject_Update(NiNode *, NiUpdateData &);
extern void BSCoreMessage_DebugString(const char *, ...);
extern void BSCoreMessage_Warning(int, const char *, ...);

static inline unsigned Milliseconds() {
    return static_cast<unsigned>((BSTimer_GetHighPrecisionTime(&appTimer) - appTimer) * 1000 / BSTimer_uiFrequency);
}
// src: PC_PDB_2019 0x14283b6a0
NiNode *BSMeshCombiner::DoCombine(const char *apDebugRefname) {
    unsigned __int64 u0 = Milliseconds();
    unsigned inputCount = 0, outputCount = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    NiNode *root = new (MemoryManager_Allocate(DAT_1438cc980, 0x140, 16, true)) NiNode(0);
    if (entries.size) {
        for (const DescEntry &entry : entries) {
            BSTriShape *shape = BSMeshCombinerUtility_QComputeShaderEnabledS() ? CombineSameFormatGPU(entry) : CombineSameFormat(entry);
            if (shape) {
                if (shape->type == 5)
                    root->flags |= 0x1000;
                root->dispatch->AttachChild(root, shape, true);
                for (const auto &group : entry.shapes)
                    inputCount += group.size;
                ++outputCount;
            }
        }
        for (BSTriShape *marker : markers)
            root->dispatch->AttachChild(root, marker, true);
        NiUpdateData update;
        NiAVObject_Update(root, update);
        ++DAT_146723148;
        DAT_14672314c += inputCount;
        DAT_146723150 += outputCount;
        BSCoreMessage_DebugString(DAT_143097ca0, apDebugRefname ? apDebugRefname : "unnamed object", inputCount, outputCount, markers.size, DAT_14672314c, DAT_146723150, DAT_146723148);
    } else {
        BSCoreMessage_Warning(11, DAT_143097d18, apDebugRefname);
    }
    unsigned __int64 elapsed = static_cast<unsigned __int64>(Milliseconds()) - u0;
    DAT_146723158 += elapsed;
    BSCoreMessage_DebugString(DAT_143097d60, apDebugRefname, static_cast<unsigned>(elapsed), static_cast<unsigned>(DAT_146723158));
    return root;
}
}   // namespace f4m_14283b6a0

// @f4 0x142840d50
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142840d60 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&);
extern void BSTArrayBase_ctor(BSTArrayBase&);
template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(elements);
    }
    ~BSTArray();
private:
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

class BSMeshCombiner {
public:
    struct ShapeEntry;
    struct DescEntry {
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry, BSTArrayHeapAllocator> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;

        DescEntry() : uldesc(0), uiNumVerts(0), bHasExtraLeafAnimData(false) {
            fExtraLeafAnimData[0] = fExtraLeafAnimData[1] = 0.0f;
        }
    };
};

template<>
// src: PC_PDB_2019 0x142840d60
void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSMeshCombiner::DescEntry* next = static_cast<BSMeshCombiner::DescEntry*>(allocator.data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSMeshCombiner::DescEntry;
}
}   // namespace f4m_142840d60

// @f4 0x142b4beb0
// `dynamic initializer for 'bMeshCombinerMaterialComparison''   bsmeshcombiner.cpp:33
namespace f4m_142b4bec0 {
// src: PC_PDB_2019 0x142b4bec0: bMeshCombinerMaterialComparison. One definition, two functions: its dynamic initializer 0x142b4bec0 and its atexit
// destructor 0x142c094f0.
SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);
}   // namespace f4m_142b4bec0

// @f4 0x142c094e0
// `dynamic atexit destructor for 'bMeshCombinerMaterialComparison''
namespace f4m_142c094f0 {
// src: PC_PDB_2019 0x142b4bec0: bMeshCombinerMaterialComparison. One definition, two functions: its dynamic initializer 0x142b4bec0 and its atexit
// destructor 0x142c094f0.
SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);
}   // namespace f4m_142c094f0
