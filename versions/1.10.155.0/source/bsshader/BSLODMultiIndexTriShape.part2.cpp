#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x1428dd160
// BSLODMultiIndexTriShape::CreateClone   bslodmultiindextrishape.cpp:31
namespace f4m_1428dd170 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiCloningProcess;

class BSGeometry : public NiObject
{
protected:
    unsigned char geometryData[344 - 16];
    unsigned char ucType;

private:
    unsigned char tail[352 - 345];
};

class BSMultiIndexTriShape : public BSGeometry
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) BSMultiIndexTriShape();
    void CopyMembers(BSMultiIndexTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char shapeData[496 - 352];
};

class __declspec(align(16)) BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    BSLODMultiIndexTriShape()
    {
        ucType = 6;
        memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    unsigned int uiNumPrimitivesA[3][2];
};

static_assert(sizeof(BSLODMultiIndexTriShape) == 528, "layout");

// src: PC_PDB_2019 0x1428dd170
NiObject* BSLODMultiIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSLODMultiIndexTriShape* clone = new BSLODMultiIndexTriShape;
    BSMultiIndexTriShape::CopyMembers(clone, kCloning);
    size_t level = 0;
    do
    {
        clone->uiNumPrimitivesA[0][level] = uiNumPrimitivesA[0][level];
        clone->uiNumPrimitivesA[1][level] = uiNumPrimitivesA[1][level];
        clone->uiNumPrimitivesA[2][level] = uiNumPrimitivesA[2][level];
    } while (++level != 2);
    return clone;
}
}   // namespace f4m_1428dd170

// @f4 0x1428dd470
// BSLODMultiIndexTriShape::OnVisible   bslodmultiindextrishape.cpp:99
namespace f4m_1428dd480 {
// src: PC_PDB_2019 0x1428dd480

extern __declspec(thread) uint32_t etMemContextS;

class NiCullingProcess {
    char data[288];
};

struct LodInfo {
    char pad[0x11d];
    unsigned char mode;
    unsigned char lod;
};

struct MeshData {
    char pad[0x48];
    LodInfo* info;
};

class BSGeometry {
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    char data[0x130];
};

class BSMultiIndexTriShape : public BSGeometry {
public:
    MeshData* mesh;
    char rest[0x3d0];
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape {
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int a, unsigned int b) const;
    char rest2[0xcc];
};

void BSLODMultiIndexTriShape::OnVisible(NiCullingProcess& kCuller)
{
    // Allocate under a short-lived memory context while this shape is tested.
    struct Guard {
        uint32_t saved;
        Guard() : saved(etMemContextS) { etMemContextS = 0x3f; }
        ~Guard() { etMemContextS = saved; }
    } guard;

    LodInfo* info = mesh->info;
    uint32_t lod = info->lod;
    uint32_t lodAlt = lod | 0x80;
    bool custom = info->mode != 2;

    // A primitive is visible if either the current lod or the alternate lod has one,
    // for both the primary and the secondary primitive sets.
    bool b = custom;
    bool a = GetNumPrimitivesAtLodMode(lod, 0) != 0;
    if (custom) b = GetNumPrimitivesAtLodMode(lodAlt, 0) != 0;
    if (a || b)
    {
        bool d = custom;
        bool c = GetNumPrimitivesAtLodMode(lod, 1) != 0;
        if (custom) d = GetNumPrimitivesAtLodMode(lodAlt, 1) != 0;
        if (c || d)
            BSGeometry::OnVisible(kCuller);
    }
}
}   // namespace f4m_1428dd480
