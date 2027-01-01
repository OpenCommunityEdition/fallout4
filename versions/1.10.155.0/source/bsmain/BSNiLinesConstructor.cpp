#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141d03500
// BSNiLinesConstructor::BSNiLinesConstructor   bsnilinesconstructor.cpp:25
namespace f4m_141d03510 {
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool zero);
    static void* AllocateChecked(size_t size);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern "C" {
extern MemoryManager DAT_1438cc980;  // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence
}

struct NiColorA {
    float r, g, b, a;
};

class NiNode {
public:
    void* vtable;
    volatile long uiRefCount;
};

struct NiPointerNode {
    NiNode* ptr;
    NiPointerNode(NiNode* node) : ptr(node) {
        if (node)
            _InterlockedIncrement(&node->uiRefCount);
    }
};

class BSNiLinesConstructor {
public:
    unsigned int uiVertexCount;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned char* pBoolArray;
    NiPointerNode spParentNode;

    BSNiLinesConstructor(NiNode* apParent);  // src: PC_PDB_2019 0x141d03510
};

void* MemoryManager::AllocateChecked(size_t size) {
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline NiColorA* InitColors(NiColorA* colors) {
    NiColorA* color = colors;
    for (int i = 0xfffe; i >= 0; --i) {
        color->r = 0.0f;
        color->g = 0.0f;
        color->b = 0.0f;
        color->a = 0.0f;
        ++color;
    }
    return colors;
}

BSNiLinesConstructor::BSNiLinesConstructor(NiNode* apParent)
    : uiVertexCount(0),
      pVertexArray(nullptr),
      pColorArray(nullptr),
      pBoolArray(nullptr),
      spParentNode(apParent) {
    pVertexArray = static_cast<NiPoint3*>(MemoryManager::AllocateChecked(0xbfff4));
    NiColorA* colors = static_cast<NiColorA*>(MemoryManager::AllocateChecked(0xffff0));
    pColorArray = colors ? InitColors(colors) : nullptr;
    pBoolArray = static_cast<unsigned char*>(MemoryManager::AllocateChecked(0xffff));
}
}   // namespace f4m_141d03510

// @f4 0x141d03620
// BSNiLinesConstructor::~BSNiLinesConstructor   bsnilinesconstructor.cpp:34
namespace f4m_141d03630 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSNiLinesConstructor_dtor(Object* apArg1)
{
    void* value3 = apArg1->m8;
    if (DAT_1438cce00 != 2)
    {
        void* value = apArg1->m8;
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value3 = value;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
    void* value7 = apArg1->m10;
    if (DAT_1438cce00 != 2)
    {
        void* value5 = apArg1->m10;
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value7 = value5;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value7, 0);
    void* value11 = apArg1->m18;
    if (DAT_1438cce00 != 2)
    {
        void* value9 = apArg1->m18;
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        value11 = value9;
    }
    MemoryManager_Deallocate(DAT_1438cc980, value11, 0);
    if (apArg1->m20 != 0)
    {
        Object2* value13 = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value13->vf1();
        }
    }
}
}   // namespace f4m_141d03630

// @f4 0x141d036f0
// BSNiLinesConstructor::AddLine   bsnilinesconstructor.cpp:46
namespace f4m_141d03700 {
// A line segment's endpoint color (RGBA).
struct NiColorA                         // src: PDB 1.10.155
{
    float r;
    float g;
    float b;
    float a;
};

// Accumulates line vertices, colors and flags before flushing them to a scene graph node.
struct BSNiLinesConstructor             // src: PDB 1.10.155
{
    unsigned int uiVertexCount;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned char* pBoolArray;
};

void BSNiLinesConstructor_Flush(BSNiLinesConstructor* aThis);  // src: PDB 1.10.155 (BSNiLinesConstructor::Flush)

// BSNiLinesConstructor::AddLine  // src: PDB 1.10.155
void BSNiLinesConstructor_AddLine(BSNiLinesConstructor* aThis, const NiPoint3* arStart, const NiPoint3* arEnd,
                   const NiColorA* arStartColor, const NiColorA* arEndColor)
{
    if (aThis->uiVertexCount + 2 > 0xFFFF)
        BSNiLinesConstructor_Flush(aThis);

    NiPoint3* vertexArray = aThis->pVertexArray;
    unsigned int vertexCount = aThis->uiVertexCount;
    vertexArray[vertexCount] = *arStart;

    NiPoint3* endVertexArray = aThis->pVertexArray;
    unsigned int endVertexIndex = aThis->uiVertexCount + 1;
    endVertexArray[endVertexIndex] = *arEnd;

    __int64 colorIndex = aThis->uiVertexCount;
    NiColorA* colorArray = aThis->pColorArray;
    colorArray[colorIndex].r = arStartColor->r;
    colorArray[colorIndex].g = arStartColor->g;
    colorArray[colorIndex].b = arStartColor->b;
    colorArray[colorIndex].a = arStartColor->a;

    aThis->pColorArray[aThis->uiVertexCount + 1] = *arEndColor;

    aThis->pBoolArray[aThis->uiVertexCount] = 1;
    aThis->pBoolArray[aThis->uiVertexCount + 1] = 0;

    aThis->uiVertexCount += 2;
}
}   // namespace f4m_141d03700

// @f4 0x141d037f0
// BSNiLinesConstructor::AddLines   bsnilinesconstructor.cpp:68
namespace f4m_141d03800 {
class NiColorA {
public:
    float r, g, b, a;
};

class NiNode;

class BSNiLinesConstructor {
public:
    void AddLines(unsigned int auiVertexCount, const NiPoint3* apVertexArray, const NiColorA* apColorArray, const unsigned char* apBoolArray);
    void Flush();

    unsigned int uiVertexCount;      // 00
    NiPoint3* pVertexArray;          // 08
    NiColorA* pColorArray;           // 10
    unsigned char* pBoolArray;       // 18
    NiNode* spParentNode;            // 20
};

// src: PC_PDB_2019 0x141d03800
void BSNiLinesConstructor::AddLines(unsigned int auiVertexCount, const NiPoint3* apVertexArray, const NiColorA* apColorArray, const unsigned char* apBoolArray) {
    if (uiVertexCount + auiVertexCount > 0xffff)
        Flush();
    memcpy(&pVertexArray[uiVertexCount], apVertexArray, auiVertexCount * sizeof(NiPoint3));
    memcpy(&pColorArray[uiVertexCount], apColorArray, auiVertexCount * sizeof(NiColorA));
    memcpy(&pBoolArray[uiVertexCount], apBoolArray, auiVertexCount * sizeof(unsigned char));
    uiVertexCount += auiVertexCount;
}
}   // namespace f4m_141d03800

// @f4 0x141d038a0
// BSNiLinesConstructor::AddLines   bsnilinesconstructor.cpp:89
namespace f4m_141d038b0 {
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

template <typename T>
struct BSScrapArray
{
    uint8_t pad0[8];
    T* data;
    uint8_t pad10[8];
    uint32_t count;
    uint32_t pad1c;
};

class BSNiLinesConstructor
{
public:
    uint32_t uiVertexCount;
    uint8_t pad04[4];
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    uint8_t* pBoolArray;
    uint64_t spParentNode;

    void AddLines(BSScrapArray<NiPoint3> const& arVertexArray, BSScrapArray<NiColorA> const& arColorArray, BSScrapArray<unsigned char> const& arBoolArray);
    void Flush();
};

// src: PC_PDB_2019 0x141d038b0
void BSNiLinesConstructor::AddLines(BSScrapArray<NiPoint3> const& arVertexArray, BSScrapArray<NiColorA> const& arColorArray, BSScrapArray<unsigned char> const& arBoolArray)
{
    uint32_t total = uiVertexCount + arVertexArray.count;
    if (total > 0xffff)
        Flush();

    uint32_t index = 0;
    if (index < arVertexArray.count)
    {
        do
        {
            NiPoint3 const& srcVertex = arVertexArray.data[index];
            NiPoint3& dstVertex = pVertexArray[uiVertexCount];
            dstVertex.x = srcVertex.x;
            dstVertex.y = srcVertex.y;
            dstVertex.z = srcVertex.z;

            NiColorA* srcColor = arColorArray.data;
            NiColorA* dstColor = pColorArray;
            uint64_t colorIndex = index;
            uint64_t dstColorIndex = uiVertexCount;
            dstColor[dstColorIndex] = srcColor[colorIndex];

            uint8_t flag = arBoolArray.data[index];
            pBoolArray[uiVertexCount] = flag;
            ++index;
            ++uiVertexCount;
        } while (index < arVertexArray.count);
    }
}
}   // namespace f4m_141d038b0

// @f4 0x141d03990
// BSNiLinesConstructor::Flush   bsnilinesconstructor.cpp:110
namespace f4m_141d039a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
    Object6* m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf18(unsigned int, void*, int, void*, __int64, __int64, __int64, __int64, __int64, void*, __int64, __int64, __int64, __int64, __int64);
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual Object3* vf42(unsigned char, int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(Object4*);
    int m8;
};

struct Object4
{
    uint8_t pad0[0x138];
    Object5* m138;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58(Object4*, unsigned char);
};

extern Object2* IRendererResourceManager_pInstance;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Allocate(void*, unsigned __int64, int);
void* ScrapHeap_Deallocate(void*, void*);

void BSNiLinesConstructor_Flush(Object* apArg1)
{
    if (apArg1->m0 > 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
        void* vertices = ScrapHeap_Allocate(heap, (((unsigned __int64)(unsigned int)apArg1->m0) * 3) << 2, 8);
        void* normals = ScrapHeap_Allocate(heap, ((unsigned __int64)(unsigned int)apArg1->m0) << 4, 8);
        void* indices = ScrapHeap_Allocate(heap, ((unsigned __int64)(unsigned int)(apArg1->m0 * 2 - 2)) + ((unsigned __int64)(unsigned int)(apArg1->m0 * 2 - 2)), 8);
        int indexCount = 0;
        int srcIndex = 0;
        if (apArg1->m0 > 0)
        {
            do
            {
                if (((unsigned char*)apArg1->m18)[(unsigned int)srcIndex] != 0)
                {
                    ((unsigned short*)indices)[(unsigned int)indexCount] = srcIndex;
                    ((unsigned short*)indices)[(unsigned int)(indexCount + 1)] = srcIndex + 1;
                    indexCount += 2;
                }
                srcIndex++;
            } while (((unsigned int)srcIndex) < apArg1->m0);
        }
        memcpy(vertices, apArg1->m8, (((unsigned __int64)(unsigned int)apArg1->m0) * 3) << 2);
        memcpy(normals, apArg1->m10, ((unsigned __int64)(unsigned int)apArg1->m0) << 4);
        Object4* meshData = (Object4*)IRendererResourceManager_pInstance->vf18((unsigned int)indexCount >> 1, indices, apArg1->m0, vertices, 0, 0, 0, 0, 0, normals, 0, 0, 0, 0, 0);
        Object3* mesh = (Object3*)(IRendererResourceManager_pInstance->vf42(1, 0));
        if (mesh != 0)
        {
            mesh->vf42(meshData);
        }
        if ((void*)meshData->m138 != (void*)mesh)
        {
            Object5* oldRef = meshData->m138;
            if (mesh != 0)
            {
                void* newRef = meshData->m138;
                _InterlockedIncrement((long*)&mesh->m8);
                oldRef = (Object5*)newRef;
            }
            meshData->m138 = (Object5*)mesh;
            if (oldRef != 0)
            {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & oldRef -> m8 ) ;
                if ( fc_t1 == 0 ) {
                    oldRef->vf1();
                }
            }
        }
        apArg1->m20->vf58(meshData, 1);
        apArg1->m0 = 0;
        ScrapHeap_Deallocate(heap, normals);
        ScrapHeap_Deallocate(heap, vertices);
        ScrapHeap_Deallocate(heap, indices);
    }
}
}   // namespace f4m_141d039a0
