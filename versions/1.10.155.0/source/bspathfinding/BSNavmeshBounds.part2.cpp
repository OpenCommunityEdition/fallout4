#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x142511540
// EditorNavMeshBounds::~EditorNavMeshBounds   bsnavmeshbounds.cpp:446
namespace f4m_142511550 {
struct ScrapHeap;

// Block header of an array whose storage comes from the thread's scrap heap.
// src: PDB 1.10.155
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;  // 00
    void* pBuffer;          // 08
    uint32_t uiAllocSize;   // 10
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);

// A growable array of pointers backed by the scrap heap.
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;  // 18

    ~BSScrapArray()
    {
        if (pBuffer != nullptr) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

// Vertices and triangles of a navigation mesh in editor form.
// src: PDB 1.10.155
struct EditorNavMeshBounds {
    void Clear();

    BSScrapArray Vertices;   // 00
    BSScrapArray Triangles;  // 20

    // Releases both arrays after dropping their elements.
    ~EditorNavMeshBounds();
};

void EditorNavMeshBounds_Clear(EditorNavMeshBounds* self);

void EditorNavMeshBounds::Clear()
{
    EditorNavMeshBounds_Clear(this);
}

EditorNavMeshBounds::~EditorNavMeshBounds()
{
    Clear();
}
}   // namespace f4m_142511550

// @f4 0x1425116f0
// EditorNavMeshBounds::MakeConvex   bsnavmeshbounds.cpp:474
namespace f4m_142511700 {
// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct EditorNavMeshBoundsVertex;
struct EditorNavMeshBoundsTriangle;

// src: PC_PDB_2019 (class name)
class EditorNavMeshBounds {
public:
    // src: PC_PDB_2019 0x142511700
    void MakeConvex(const BSScrapArray<EditorNavMeshBounds*>& otherBounds);

private:
    // src: PC_PDB_2019 0x142512950
    void GetAdjacentVerts(const EditorNavMeshBoundsVertex* vertex, BSScrapArray<EditorNavMeshBoundsVertex*>* adjacent);
    // src: PC_PDB_2019 0x142512c50
    bool CanMakeTriangle(const EditorNavMeshBoundsVertex* a, const EditorNavMeshBoundsVertex* b,
                         const EditorNavMeshBoundsVertex* c, const BSScrapArray<EditorNavMeshBounds*>& otherBounds) const;
    // src: PC_PDB_2019 0x142513240
    EditorNavMeshBoundsTriangle* AddNewTri(EditorNavMeshBoundsVertex* a, EditorNavMeshBoundsVertex* b, EditorNavMeshBoundsVertex* c);

    uint64_t unk00;
    BSTArray<EditorNavMeshBoundsVertex*, BSTArrayHeapAllocator> vertices;
};

// Keeps closing triangles over vertices with exactly two neighbours until none can be added.
void EditorNavMeshBounds::MakeConvex(const BSScrapArray<EditorNavMeshBounds*>& otherBounds)
{
    bool added;
    do {
        added = false;
        uint32_t count = vertices.size;
        for (uint32_t i = 0; i < count; ++i) {
            EditorNavMeshBoundsVertex* vertex = vertices[i];
            BSScrapArray<EditorNavMeshBoundsVertex*> adjacent;
            GetAdjacentVerts(vertex, &adjacent);
            if (adjacent.size == 2 && CanMakeTriangle(adjacent[0], vertex, adjacent[1], otherBounds)) {
                AddNewTri(adjacent[0], vertex, adjacent[1]);
                added = true;
            }
        }
    } while (added);
}
}   // namespace f4m_142511700

// @f4 0x142511a00
// EditorNavMeshBounds::FromNavMeshBounds   bsnavmeshbounds.cpp:712
namespace f4m_142511a10 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    bool Allocate(uint32_t auiCount, uint32_t auiItemSize);
    bool Reallocate(uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount,
                    uint32_t auiItemSize);

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// BSTArrayBase's constructor (0x141b10d00).
void BSTArrayBase_ctor(uint32_t* apSize);

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayAllocatorFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(&size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
    uint32_t GetSize() const { return size; }

    void Clear()
    {
        if (this->pData)
        {
            size = 0;
        }
    }

    bool SetSize(uint32_t auiNewSize)
    {
        bool bResult = true;
        if (auiNewSize == 0)
        {
            Clear();
        }
        else if (auiNewSize != size)
        {
            if (auiNewSize > this->uiCapacity)
            {
                if (this->uiCapacity == 0)
                {
                    bResult = Allocator::Allocate(auiNewSize, sizeof(T));
                }
                else
                {
                    bResult = Allocator::Reallocate(auiNewSize, size, 0, 0, sizeof(T));
                }
            }
        }
        if (bResult)
        {
            size = auiNewSize;
        }
        return bResult;
    }

    uint32_t Add(const T& aItem)
    {
        ScrapArrayAllocatorFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                            this->uiCapacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (uiIndex != (uint32_t)-1)
        {
            new (&static_cast<T*>(this->pData)[uiIndex]) T(aItem);
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& aItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (arArray[i] == aItem)
        {
            uiIndex = i;
        }
    }
    if (uiIndex == (uint32_t)-1)
    {
        uiIndex = arArray.Add(aItem);
    }
    return uiIndex;
}

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex
{
    static void* operator new(size_t stSize)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(stSize, 8);
    }

    NiPoint3 kPosition;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    void* pUnknown30;
};

struct EditorNavMeshBoundsTriangle
{
    static void* operator new(size_t stSize)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(stSize, 8);
    }

    EditorNavMeshBoundsVertex* pVertices[3];
};

// The vertex array's SetSize is out of line in the game (0x142513f20); the triangle array's is inlined.
template <>
bool BSTArray<EditorNavMeshBoundsVertex*, BSScrapArrayAllocator>::SetSize(uint32_t auiNewSize);

struct BSNavmeshBoundsTriangle
{
    uint16_t usVertices[3];
};

class BSNavmeshBounds
{
public:
    char pad00[0x18];
    BSNavmeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    uint16_t usTriangleCount;
    uint16_t usVertexCount;
};

class EditorNavMeshBounds
{
public:
    void FromNavMeshBounds(const BSNavmeshBounds* apBounds);

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// Builds the editable vertex and triangle lists from a navmesh's bounds: one scrap-heap vertex per bounds vertex,
// one triangle per bounds triangle, and each triangle registered once with each of its three vertices.
// src: PC_PDB_2019 0x142511a10
void EditorNavMeshBounds::FromNavMeshBounds(const BSNavmeshBounds* apBounds)
{
    uint16_t usVertexCount = apBounds->usVertexCount;
    Vertices.SetSize(usVertexCount);
    for (uint16_t i = 0; i < usVertexCount; ++i)
    {
        EditorNavMeshBoundsVertex* pVertex = new EditorNavMeshBoundsVertex;
        pVertex->kPosition = apBounds->pVertices[i];
        Vertices[i] = pVertex;
    }

    uint32_t uiTriangleCount = apBounds->usTriangleCount;
    Triangles.SetSize(uiTriangleCount);
    for (uint16_t j = 0; j < uiTriangleCount; ++j)
    {
        EditorNavMeshBoundsTriangle* pTriangle = new EditorNavMeshBoundsTriangle;
        for (uint32_t k = 0; k < 3; ++k)
        {
            EditorNavMeshBoundsVertex* pVertex = Vertices[apBounds->pTriangles[j].usVertices[k]];
            pTriangle->pVertices[k] = pVertex;
            AddUnique(pVertex->Triangles, pTriangle);
        }
        Triangles[j] = pTriangle;
    }
}
}   // namespace f4m_142511a10

// @f4 0x142512510
// EditorNavMeshBounds::VertCollapse   bsnavmeshbounds.cpp:615
namespace f4m_142512520 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142512520Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void ScrapFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void MemoryManager::ScrapFree(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.GetThreadScrapHeap()->Deallocate(apMemory);
}

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

// A BSScrapArray<EditorNavMeshBoundsTriangle*>.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown142513470Array {
public:
    Unknown142513470Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown142513470Array()
    {
        Free();
        BSTArrayBase_dtor(&base);
    }

    EditorNavMeshBoundsTriangle** Data() const { return static_cast<EditorNavMeshBoundsTriangle**>(allocator.data); }

    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(EditorNavMeshBoundsTriangle* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = base.size - index - 1;
        if (count < moved) {
            moved = count;
        }
        base.MoveItems(Data(), index, base.size - moved, moved, sizeof(EditorNavMeshBoundsTriangle*));
        --base.size;
    }

    void Add(EditorNavMeshBoundsTriangle* const& item)
    {
        Unknown142512520Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(EditorNavMeshBoundsTriangle*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) EditorNavMeshBoundsTriangle*(item);
        }
    }

    // BSTArray::CopyTo.  src: f4decomp_symbols.json
    bool CopyTo(Unknown142513470Array& other) const;

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 (EditorNavMeshBoundsVertex)
struct EditorNavMeshBoundsVertex {
    float Location[3];
    Unknown142513470Array Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 (EditorNavMeshBoundsTriangle)
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// The editor's navmesh bounds.  src: PC_PDB_2019 (EditorNavMeshBounds)
class EditorNavMeshBounds {
private:
    void RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle);
    void VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo);

public:
    Unknown142513470Array Vertices;
    Unknown142513470Array Triangles;
};

// Merges one vertex into another: drops the triangles the two share and moves the others to the kept vertex.
// src: PC_PDB_2019 0x142512520
void EditorNavMeshBounds::VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo)
{
    Unknown142513470Array modifiedTris;
    apVertToCollapse->Triangles.CopyTo(modifiedTris);
    Unknown142513470Array trianglesToDelete;

    for (uint32_t i = 0; i < apVertToCollapseTo->Triangles.base.size; ++i) {
        uint32_t index = modifiedTris.GetItemIndex(apVertToCollapseTo->Triangles.Data()[i]);
        if (index != 0xffffffff) {
            modifiedTris.RemoveFast(index);
            trianglesToDelete.Add(apVertToCollapseTo->Triangles.Data()[i]);
        }
    }

    for (uint32_t i = 0; i < trianglesToDelete.base.size; ++i) {
        EditorNavMeshBoundsTriangle* triangle = trianglesToDelete.Data()[i];
        RemoveTriangle(triangle);
        MemoryManager::ScrapFree(triangle);
    }

    for (uint32_t i = 0; i < modifiedTris.base.size; ++i) {
        for (uint32_t j = 0; j < 3; ++j) {
            if (modifiedTris.Data()[i]->Vertices[j] == apVertToCollapse) {
                modifiedTris.Data()[i]->Vertices[j] = apVertToCollapseTo;
                apVertToCollapseTo->Triangles.Add(modifiedTris.Data()[i]);
            }
        }
    }

    apVertToCollapse->Triangles.Free();
}
}   // namespace f4m_142512520
