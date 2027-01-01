#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <string.h>

// @f4 0x14214b310
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawProcessedPrimitive   render_shaderhal.h:750
namespace f4m_14214b320 {
// src: PC_PDB_2019 0x14214b320 (function name, parameter names, local name fillFlags)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String: the constructors stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference, assigned from a pointer it takes one, assigned from a reference it keeps that one)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
        ~Ptr() { if (pObject) pObject->Release(); }

        Ptr& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct template ListNode and class template List: the intrusive doubly linked list, the node pointers first; ListNode::RemoveNode, List::GetFirst, List::PushFront)
    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(~(size_t)0);
            pNext = reinterpret_cast<T*>(~(size_t)0);
        }

        T* pPrev;
        T* pNext;
    };

    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        void PushFront(T* p)
        {
            p->pNext = Root.pNext;
            p->pPrev = (T*)&Root;
            Root.pNext->pPrev = p;
            Root.pNext = p;
        }

        ListNode<T> Root;
    };

    // src: PDB 1.10.155 (struct templates ArrayData, ArrayDataBase, ArrayDefaultPolicy and class template ArrayBase: only the element access the meshes need)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        DataT Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DrawPrimitive = 9
        };

        // src: PDB 1.10.155 (class RenderEvent: Begin at slot 2, the event name travels as a String)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent: begins an event for the lifetime of the object, written after the Scaleform GFx 4.3 source)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent()
            {
                EventObj.End();
            }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class template Matrix2x4: only the type is named here)
        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (class Color: the raw value; the copy constructor is user-declared)
        class Color
        {
        public:
            Color() : Raw(0) {}
            Color(unsigned long c) : Raw(c) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        class Primitive;
        class PrimitiveBatch;
        class PrimitiveFill;
        class HAL;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (class Fence: the reference count is a 16-bit field; Release stays in the library)
        class Fence
        {
        public:
            void AddRef() { RefCount++; }
            void Release();

            void* Data;
            unsigned short RefCount;
            unsigned char HasData;
        };

        // src: PDB 1.10.155 (class RenderSync: InsertFence)
        class RenderSync
        {
        public:
            Fence* InsertFence();
        };

        // src: PDB 1.10.155 (class RenderQueueItem::Interface: the polymorphic interface a queued primitive offers; only its vptr matters here)
        class RenderQueueItem
        {
        public:
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        // src: PDB 1.10.155 (class MatrixState: only named)
        class MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            virtual void unknown008();
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl::DataHeader, EntryHandle and HMatrix: the format bits sit in the header's last byte)
        namespace MatrixPoolImpl
        {
            struct DataHeader
            {
                void* pHandle;
                unsigned long RefCount;
                short DataPageOffset;
                unsigned char UnitSize;
                unsigned char Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                bool Has3D() const { return (pHandle->pHeader->Format & 0x10) != 0; }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (enum MeshCacheListType)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        class MeshCacheItem;

        // src: PDB 1.10.155 (class MeshCacheListSet: the six cache lists with the byte size each holds)
        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            void PushFront(MeshCacheListType type, MeshCacheItem* p);
            void RemoveNode(MeshCacheItem* p);

            void* pCache;
            ListSlot Slots[6];
        };

        // src: PDB 1.10.155 (class MeshCacheItem: the base the D3D1x item derives from)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            void MoveToCacheListFront(MeshCacheListType list)
            {
                pCacheList->RemoveNode(this);
                pCacheList->PushFront(list, this);
            }

            MeshCacheListSet* pCacheList;               // +0x10
            MeshCacheListType ListType;                 // +0x18
            unsigned char unknown01c[0x18];
            unsigned MeshCount;                         // +0x34
            unsigned char unknown038[8];
            unsigned __int64 AllocSize;                 // +0x40
            unsigned VertexCount;                       // +0x48
            unsigned IndexCount;                        // +0x4c
            Ptr<Fence> GPUFence;                        // +0x50
        };

        inline void MeshCacheListSet::PushFront(MeshCacheListType type, MeshCacheItem* p)
        {
            p->ListType = type;
            Slots[type].PushFront(p);
            Slots[type].Size += p->AllocSize;
        }

        inline void MeshCacheListSet::RemoveNode(MeshCacheItem* p)
        {
            p->RemoveNode();
            Slots[p->ListType].Size -= p->AllocSize;
        }

        // src: PDB 1.10.155 (struct MeshCacheItemUseNode: the batch's link to its cache item)
        struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
        {
            MeshCacheItem* pMeshItem;
        };

        // src: PDB 1.10.155 (class PrimitiveBatch: a list node with the batch type, vertex format and the mesh range)
        class PrimitiveBatch : public ListNode<PrimitiveBatch>
        {
        public:
            enum BatchType
            {
                DP_Single = 0,
                DP_Batch = 1,
                DP_Instanced = 2
            };

            unsigned GetMeshIndex() const { return MeshIndex; }
            unsigned GetMeshCount() const { return MeshCount; }
            MeshCacheItem* GetCacheItem() const { return MeshNode.pMeshItem; }
            PrimitiveBatch* GetNext() { return pNext; }

            MeshCacheItemUseNode MeshNode;              // +0x10
            BatchType Type;                             // +0x28
            const VertexFormat* pFormat;                // +0x30
            bool LargeMesh;
            Primitive* pPrimitive;                      // +0x40
            unsigned MeshCount;                         // +0x48
            unsigned MeshIndex;                         // +0x4c
        };

        // src: PDB 1.10.155 (class Primitive: the fill, the batch list and the mesh entries)
        class Primitive : public RefCountBase<Primitive, 67>, public RenderQueueItem::Interface
        {
        public:
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;
                void* pMesh;
            };

            unsigned GetMeshCount() const { return (unsigned)Meshes.Data.Size; }

            HAL* pHAL;                                  // +0x18
            Ptr<PrimitiveFill> pFill;                   // +0x20
            List<PrimitiveBatch> Batches;               // +0x28
            const unsigned char MatricesPerMesh;        // +0x38
            ArrayBase<ArrayDataBase<MeshEntry, AllocatorLH<MeshEntry, 2>, ArrayDefaultPolicy> > Meshes;   // +0x40
            unsigned ModifyIndex;                       // +0x58
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; SetBatch is the slot at +0x78, the others by their offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void SetBatch(HAL* phal, Primitive* pprimitive, unsigned batchIndex);

            unsigned char unknown008x[0x28];
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl element size table is not touched here)

        namespace D3D1x
        {
            class Texture;
            struct Uniform;
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct FragShaderDesc;

            // src: PDB 1.10.155 (struct VertexShader and FragShader: the description and the program)
            struct VertexShader
            {
                const VertexShaderDesc* pDesc;
                Ptr<ID3D11VertexShader> pProg;
            };

            struct FragShader
            {
                const FragShaderDesc* pDesc;
                Ptr<ID3D11PixelShader> pProg;
            };

            // src: PDB 1.10.155 (struct ShaderPair, written after the Scaleform GFx 4.3 source: the pair of current shaders, true when both programs and the vertex format are set)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;

                operator bool() const { return pVS && pFS && pVS->pProg && pFS->pProg && pVFormat; }
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void Finish(unsigned meshCount);

                void* pHal;                     // +0x1148
                ShaderPair CurShaders;          // +0x1150
                unsigned char unknown1178[0x18];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the shader tables and the fill setup)
        template <class ShaderDescT, class VShaderDescT, class UniformT, class SInterfaceT, class TextureT>
        class StaticShaderManager
        {
        public:
            const D3D1x::ShaderPair& SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType,
                const VertexFormat* pvf, unsigned batchMeshCount, const MatrixState* pmatrices,
                const Primitive::MeshEntry* pmeshes, SInterfaceT* psi);

            unsigned char unknown000[0x38];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class ShaderManager: the static shader tables follow the base)
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                unsigned char unknown038[0x37138];
            };
        }

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x00008,
                HS_ViewValid = 0x00020
            };

            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend);
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void applyBlendModeEnable(bool enable);
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual RenderSync* GetRenderSync();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();

            // src: PDB 1.10.155 (HAL::checkState_EmitWarnings; the shared map has no name at this address)
            void Render_HAL_checkState_EmitWarnings(unsigned stateFlags, const char* funcName);

            bool checkState(unsigned stateFlags, const char* funcName)
            {
                if ((HALState & stateFlags) != stateFlags)
                {
                    Render_HAL_checkState_EmitWarnings(stateFlags, funcName);
                    return false;
                }
                return true;
            }

            unsigned HALState;                          // +0x10
            unsigned char gap014[0x14];
            Ptr<MatrixState> Matrices;                  // +0x28
            ProfileViews Profiler;                      // +0x30
            unsigned char gap060[4];
            unsigned long FillFlags;                    // +0x64
            unsigned char gap068[0x2c8];
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state; the stream and draw entry points sit in the virtual table)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual unsigned __int64 setVertexArray(PrimitiveBatch* pbatch, MeshCacheItem* pmesh);
            virtual void setLinearStreamSource(PrimitiveBatch::BatchType type);
            virtual void setInstancedStreamSource(unsigned __int64 meshCount, unsigned __int64 indexCount);
            virtual void unknown2e8();
            virtual void drawIndexedPrimitive(unsigned indexCount, unsigned vertexCount, unsigned meshCount, unsigned __int64 indexOffset, unsigned __int64 baseVertex);
            virtual void drawIndexedInstanced(unsigned indexCount, unsigned vertexCount, unsigned instanceCount, unsigned __int64 indexOffset, unsigned __int64 baseVertex);

        public:
            virtual void DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend);

            unsigned char unknown330[0x28];
            SManagerT SManager;                         // +0x358
            SInterfaceT ShaderData;                     // +0x374c8
        };

        // src: PC_PDB_2019 0x14214b320 (function name, parameter names)
        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend)
        {
            if (!checkState(HS_InDisplay, "HAL::DrawProcessedPrimitive") || !pprimitive->GetMeshCount())
                return;

            ScopedRenderEvent GPUEvent(GetEvent(Event_DrawPrimitive), "HAL::DrawProcessedPrimitive");

            PrimitiveBatch* pbatch = pstart ? pstart : pprimitive->Batches.GetFirst();

            unsigned bidx = 0;
            while (pbatch != pend)
            {
                MeshCacheItem* pmesh = pbatch->GetCacheItem();
                unsigned meshIndex = pbatch->GetMeshIndex();
                unsigned batchMeshCount = pbatch->GetMeshCount();

                if (pmesh)
                {
                    unsigned fillFlags = FillFlags;
                    if (batchMeshCount > 0)
                        fillFlags |= pprimitive->Meshes[0].M.Has3D() ? 0x10 : 0;   // the library's FF_3DProjection

                    ShaderData.BeginPrimitive();

                    Profiler.SetBatch(this, pprimitive, bidx);

                    const D3D1x::ShaderPair& pShader = SManager.SetPrimitiveFill(pprimitive->pFill, fillFlags, pbatch->Type,
                        pbatch->pFormat, batchMeshCount, Matrices, &pprimitive->Meshes[meshIndex], &ShaderData);

                    if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                        setLinearStreamSource(pbatch->Type);
                    else
                        setInstancedStreamSource(pbatch->GetMeshCount(), pmesh->IndexCount);

                    ShaderData.Finish(batchMeshCount);

                    if ((HALState & HS_ViewValid) && pShader)
                    {
                        bool blend = (fillFlags & 0x20) != 0;   // the library's FF_Blending
                        applyBlendModeEnable(blend);

                        unsigned __int64 indexOffset = setVertexArray(pbatch, pmesh);

                        if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                            drawIndexedPrimitive(pmesh->IndexCount, pmesh->VertexCount, pmesh->MeshCount, indexOffset, 0);
                        else
                            drawIndexedInstanced(pmesh->IndexCount, pmesh->VertexCount, pbatch->GetMeshCount(), indexOffset, 0);
                    }

                    if (GetRenderSync())
                        pmesh->GPUFence = GetRenderSync()->InsertFence();
                    pmesh->MoveToCacheListFront(MCL_ThisFrame);
                }

                pbatch = pbatch->GetNext();
                bidx++;
            }
        }
    }
}
}   // namespace f4m_14214b320
