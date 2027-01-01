#include "f4_common.h"
#include <d3d11.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0ba20
// BSGraphics::Renderer::CreateTriShape   bsgraphicsrenderer.cpp:3458
namespace f4m_141d0ba30 {
class NiBinaryStream
{
public:
    class BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t) = 0;
    virtual size_t GetPosition() const = 0;
    virtual void GetBufferInfo(BufferInfo&) = 0;
    virtual size_t DoRead(void*, size_t) = 0;
    size_t absoluteCurrentPos;
    void Read(void* dest, size_t bytes) { absoluteCurrentPos += DoRead(dest, bytes); }
};

class NiStream
{
public:
    virtual ~NiStream();
    struct {
        unsigned int version;
        char author[64], processScript[64], exportScript[64], maxFilePath[260];
    } m_BSStreamHeader;
    unsigned char m_kGroups[48];
    unsigned int m_uiNifFileVersion, m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian, m_bSourceIsLittleEndian;
    void* m_pkSearchPath;
    unsigned char m_kObjects[32], m_kObjectSizes[32], m_kTopObjects[32], m_kFixedStrings[32];
    NiBinaryStream* m_pkIstr;
};

class ScrapHeap
{
public:
    void* Allocate(size_t, size_t);
    void Deallocate(void*);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t, size_t);
        ~AutoScrapBuffer();
        void* data;
    };
    ScrapHeap* GetThreadScrapHeap();
    void* Allocate(size_t, unsigned int, bool);
    static MemoryManager* Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }
};
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* DAT_1461e2f40;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        TriShape* CreateTriShape(NiStream&, unsigned __int64, unsigned int, unsigned int, char*&);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0ba30
BSGraphics::TriShape* BSGraphics::Renderer::CreateTriShape(NiStream& kStream, unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned int auiIndexCount,
                                                          char*& apDynData)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    const unsigned int vertexBytes = stride * auiVertexCount;
    unsigned int uidatasize = vertexBytes;
    const unsigned int indexBytes = auiIndexCount * 2;
    ScrapHeap* heap = MemoryManager::Get()->GetThreadScrapHeap();
    void* vertexData = heap->Allocate(vertexBytes * 2, 8);
    MemoryManager::AutoScrapBuffer ibbuf(indexBytes * 2, 8);
    kStream.m_pkIstr->Read(vertexData, vertexBytes);
    kStream.m_pkIstr->Read(ibbuf.data, indexBytes);
    TriShape* shape = new (DAT_1461e2f40->Allocate()) TriShape;
    shape->pVB = CreateVertexBuffer(uidatasize, vertexData, stride, auiVertexDesc);

    if (uidatasize && !apDynData) {
        const size_t bytes = uidatasize;
        char* copy = static_cast<char*>(MemoryManager::Get()->Allocate(bytes, 0, false));
        memcpy_s(copy, bytes, vertexData, bytes);
        apDynData = copy;
    }
    MemoryManager::Get()->GetThreadScrapHeap()->Deallocate(vertexData);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = indexBytes;
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, ibbuf.data));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    return shape;
}
}   // namespace f4m_141d0ba30
