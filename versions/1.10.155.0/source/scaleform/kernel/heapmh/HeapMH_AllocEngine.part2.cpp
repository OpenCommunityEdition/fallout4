#include "f4_common.h"
#include <windows.h>

// @f4 0x14211ed30
// Scaleform::HeapMH::AllocEngineMH::Alloc   heapmh_allocengine.cpp:399
namespace f4m_14211ed40 {
// src: PC_PDB_2019 0x14211ed40 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, helpers)
namespace Scaleform
{
    class SysAlloc;

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, Locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    namespace HeapMH
    {
        struct PageInfoMH;

        // src: PDB 1.10.155 (members, GetLock)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        extern RootMH* Scaleform_HeapMH_GlobalRootMH;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (Alloc, allocFromPage, allocDirect)
        class AllocEngineMH
        {
        public:
            void* Alloc(unsigned __int64 size, unsigned __int64 alignSize, PageInfoMH* info, bool globalLocked);

        private:
            void* allocFromPage(unsigned __int64 size, unsigned __int64 alignSize, PageInfoMH* info, bool globalLocked);
            void* allocDirect(unsigned __int64 size, unsigned __int64 alignSize, bool* limHandlerOK, PageInfoMH* info);
        };

        void* AllocEngineMH::Alloc(unsigned __int64 size, unsigned __int64 alignSize, PageInfoMH* info,
                                   bool globalLocked)
        {
            // Small blocks come from pages in 16-byte units.
            if (size <= 0x200)
            {
                if (alignSize < 0x10)
                {
                    alignSize = 0x10;
                }
                size = (size + 0xf) & ~unsigned __int64(0xf);
                return allocFromPage(size, alignSize, info, globalLocked);
            }

            void* ptr = 0;
            {
                if (alignSize < sizeof(void*))
                {
                    alignSize = sizeof(void*);
                }
                if (size < alignSize)
                {
                    size = alignSize;
                }
                size = (size + sizeof(void*) - 1) & ~unsigned __int64(sizeof(void*) - 1);

                void* block = 0;
                {
                    if (globalLocked)
                    {
                        bool limHandlerOK = false;
                        do
                        {
                            block = allocDirect(size, alignSize, &limHandlerOK, info);
                            if (block)
                            {
                                return block;
                            }
                        } while (limHandlerOK);
                    }
                    else
                    {
                        LockSafe::Locker locker(Scaleform_HeapMH_GlobalRootMH->GetLock());
                        bool limHandlerOK = false;
                        do
                        {
                            block = allocDirect(size, alignSize, &limHandlerOK, info);
                            if (block)
                            {
                                return block;
                            }
                        } while (limHandlerOK);
                    }
                }
            }
            return ptr;
        }
    }
}
}   // namespace f4m_14211ed40

// @f4 0x14211f2a0
// Scaleform::HeapMH::AllocEngineMH::GetUsableSize   heapmh_allocengine.cpp:578
namespace f4m_14211f2b0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
namespace Scaleform {
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    struct Locker { Lock* pLock; Locker(Lock* p) : pLock(p) { pLock->DoLock(); } ~Locker() { pLock->Unlock(); } };
    uint64_t cs[5];
};
namespace HeapMH {
struct PageMH;
struct NodeMH;
struct TreeNodeAccessor;
}
template <class T, class A>
class RadixTree { public: const T* FindGrEq(size_t key) const; };
namespace HeapMH {
class RootMH {
public:
    PageMH* ResolveAddress(size_t addr) const;
    uint64_t unk00;
    Lock RootLock;                                  // 08
    uint64_t unk30, unk38, unk40;
    RadixTree<NodeMH, TreeNodeAccessor> HeapTree;   // 48
};
class AllocBitSet2MH { public: size_t GetUsableSize(const PageMH* page, const void* ptr) const; };
class AllocEngineMH {
public:
    size_t GetUsableSize(void* ptr);
    uint64_t pSysAlloc, pHeap, unk10;
    AllocBitSet2MH Allocator;   // 18
};
}}
extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;   // GlobalRootMH

// src: PC_PDB_2019 0x14211f2b0
size_t Scaleform::HeapMH::AllocEngineMH::GetUsableSize(void* ptr) {
    PageMH* page = Scaleform_HeapMH_GlobalRootMH->ResolveAddress(reinterpret_cast<size_t>(ptr));
    if (page)
        return Allocator.GetUsableSize(page, ptr);
    Lock::Locker lock(&Scaleform_HeapMH_GlobalRootMH->RootLock);
    const NodeMH* node = Scaleform_HeapMH_GlobalRootMH->HeapTree.FindGrEq(reinterpret_cast<size_t>(ptr));
    return reinterpret_cast<const char*>(node) - static_cast<const char*>(ptr);
}
}   // namespace f4m_14211f2b0

// @f4 0x14211f850
// Scaleform::HeapMH::AllocEngineMH::allocDirect   heapmh_allocengine.cpp:320
namespace f4m_14211f860 {
// src: PC_PDB_2019 0x14211f860 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (virtual slots)
    class SysAlloc
    {
    public:
        virtual ~SysAlloc();
        virtual bool initHeapEngine(const void* config);
        virtual bool shutdownHeapEngine();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align) = 0;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, TmpUnlocker)
    class LockSafe
    {
    public:
        class TmpUnlocker
        {
        public:
            TmpUnlocker(LockSafe* lock) : pLock(lock) { pLock->Unlock(); }
            ~TmpUnlocker() { pLock->DoLock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    // src: PDB 1.10.155 (nested handler: member, virtual slots)
    class MemoryHeap
    {
    public:
        struct LimitHandler
        {
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit) = 0;

            int AllocCount;
        };
    };

    // src: PDB 1.10.155 (base class)
    class MemoryHeapMH : public MemoryHeap
    {
    };

    namespace HeapMH
    {
        struct PageMH;

        // src: PDB 1.10.155 (members, GetNodeSize)
        struct NodeMH
        {
            static unsigned __int64 GetNodeSize(unsigned __int64 align)
            {
                unsigned __int64 bytes = 4 * sizeof(void*);
                return (align <= 16) ? bytes : bytes + sizeof(unsigned __int64);
            }

            NodeMH* Parent;
            NodeMH* Child[2];
            unsigned __int64 pHeap;
            unsigned __int64 Align;
        };

        // src: PDB 1.10.155 (members)
        struct PageInfoMH
        {
            PageMH* Page;
            NodeMH* Node;
            unsigned __int64 UsableSize;
        };

        // src: PDB 1.10.155 (members, GetLock, AddToGlobalTree)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }
            NodeMH* AddToGlobalTree(uint8_t* ptr, unsigned __int64 size, unsigned __int64 align, MemoryHeapMH* heap);

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        extern RootMH* Scaleform_HeapMH_GlobalRootMH;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members, allocDirect)
        class AllocEngineMH
        {
        private:
            void* allocDirect(unsigned __int64 size, unsigned __int64 alignSize, bool* limHandlerOK, PageInfoMH* info);

            SysAlloc* pSysAlloc;
            MemoryHeapMH* pHeap;
            uint8_t unknown010[0x220];
            unsigned __int64 Footprint;
            unsigned __int64 UsedSpace;
            unsigned __int64 Limit;
            void* pLimHandler;
            unsigned __int64 UseCount;
        };

        void* AllocEngineMH::allocDirect(unsigned __int64 size, unsigned __int64 alignSize, bool* limHandlerOK,
                                         PageInfoMH* info)
        {
            const unsigned __int64 wordMask = 7;
            size = (size + wordMask) & ~wordMask;
            unsigned __int64 headerSize = NodeMH::GetNodeSize(alignSize);

            // Over the limit: ask the handler, with the global lock released meanwhile.
            if (Limit && Footprint + size + headerSize > Limit && pLimHandler)
            {
                LockSafe::TmpUnlocker unlock(Scaleform_HeapMH_GlobalRootMH->GetLock());
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(
                    pHeap, Footprint + size + headerSize - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;
            void* block = pSysAlloc->Alloc(size + headerSize, alignSize);
            if (block)
            {
                NodeMH* treeNode = Scaleform_HeapMH_GlobalRootMH->AddToGlobalTree(static_cast<uint8_t*>(block), size, alignSize, pHeap);
                info->UsableSize = size;
                info->Page = 0;
                info->Node = treeNode;
                ++UseCount;
                Footprint += size + headerSize;
                UsedSpace += size;
                *limHandlerOK = true;
            }
            return block;
        }
    }
}
}   // namespace f4m_14211f860

// @f4 0x14211fb40
// Scaleform::HeapMH::AllocEngineMH::allocPageLocked   heapmh_allocengine.cpp:81
namespace f4m_14211fb50 {
// src: PC_PDB_2019 0x14211fb50 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class SysAlloc;

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, TmpUnlocker)
    class LockSafe
    {
    public:
        class TmpUnlocker
        {
        public:
            TmpUnlocker(LockSafe* lock) : pLock(lock) { pLock->Unlock(); }
            ~TmpUnlocker() { pLock->DoLock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    // src: PDB 1.10.155 (LimitHandler's slots and member)
    class MemoryHeap
    {
    public:
        class LimitHandler
        {
        public:
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 excess) = 0;
            virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 size) = 0;

            int AllocCount;
        };
    };

    class MemoryHeapMH : public MemoryHeap
    {
    };

    namespace HeapMH
    {
        struct PageMH;
    }

    template <class> struct ListNode;

    template <>
    struct ListNode<HeapMH::PageMH>
    {
        HeapMH::PageMH* pPrev;
        HeapMH::PageMH* pNext;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (base, members)
        struct PageMH : public ListNode<PageMH>
        {
            MemoryHeapMH* pHeap;
            unsigned char* Start;
        };
    }

    template <class, class> class List;

    template <>
    class List<HeapMH::PageMH, HeapMH::PageMH>
    {
    public:
        void PushFront(HeapMH::PageMH* e)
        {
            e->pNext = Root.pNext;
            e->pPrev = static_cast<HeapMH::PageMH*>(&Root);
            Root.pNext->pPrev = e;
            Root.pNext = e;
        }

        ListNode<HeapMH::PageMH> Root;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (members, GetLock)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }
            PageMH* AllocPage(MemoryHeapMH* heap);
            unsigned long GetPageIndex(const PageMH* page) const;

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        class AllocBitSet2MH
        {
        public:
            void InitPage(PageMH* page, unsigned long index);

            uint8_t unknown000[0x208];
        };

        extern RootMH* Scaleform_HeapMH_GlobalRootMH;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members)
        class AllocEngineMH
        {
        private:
            PageMH* allocPageLocked(bool* limHandlerOK);

            SysAlloc* pSysAlloc;
            MemoryHeapMH* pHeap;
            uint8_t unknown010[0x8];
            AllocBitSet2MH Allocator;
            List<PageMH, PageMH> Pages;
            unsigned __int64 Footprint;
            uint8_t unknown238[0x8];
            unsigned __int64 Limit;
            void* pLimHandler;
        };

        PageMH* AllocEngineMH::allocPageLocked(bool* limHandlerOK)
        {
            if (Limit && Footprint + 0x1000 > Limit && pLimHandler)
            {
                LockSafe::TmpUnlocker unlock(Scaleform_HeapMH_GlobalRootMH->GetLock());
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(
                    pHeap, Footprint + 0x1000 - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;
            PageMH* page = Scaleform_HeapMH_GlobalRootMH->AllocPage(pHeap);
            if (page)
            {
                unsigned long index = Scaleform_HeapMH_GlobalRootMH->GetPageIndex(page);
                Allocator.InitPage(page, index);
                Footprint += 0x1000;
                Pages.PushFront(page);
                *limHandlerOK = true;
            }
            return page;
        }
    }
}
}   // namespace f4m_14211fb50

// @f4 0x14211fc50
// Scaleform::HeapMH::AllocEngineMH::allocPageUnlocked   heapmh_allocengine.cpp:53
namespace f4m_14211fc60 {
// src: PC_PDB_2019 0x14211fc60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class SysAlloc;

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, Locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    // src: PDB 1.10.155 (LimitHandler's slots and member)
    class MemoryHeap
    {
    public:
        class LimitHandler
        {
        public:
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 excess) = 0;
            virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 size) = 0;

            int AllocCount;
        };
    };

    class MemoryHeapMH : public MemoryHeap
    {
    };

    namespace HeapMH
    {
        struct PageMH;
    }

    template <class> struct ListNode;

    template <>
    struct ListNode<HeapMH::PageMH>
    {
        HeapMH::PageMH* pPrev;
        HeapMH::PageMH* pNext;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (base, members)
        struct PageMH : public ListNode<PageMH>
        {
            MemoryHeapMH* pHeap;
            unsigned char* Start;
        };
    }

    template <class, class> class List;

    template <>
    class List<HeapMH::PageMH, HeapMH::PageMH>
    {
    public:
        void PushFront(HeapMH::PageMH* e)
        {
            e->pNext = Root.pNext;
            e->pPrev = static_cast<HeapMH::PageMH*>(&Root);
            Root.pNext->pPrev = e;
            Root.pNext = e;
        }

        ListNode<HeapMH::PageMH> Root;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (members, GetLock)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }
            PageMH* AllocPage(MemoryHeapMH* heap);
            unsigned long GetPageIndex(const PageMH* page) const;

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        class AllocBitSet2MH
        {
        public:
            void InitPage(PageMH* page, unsigned long index);

            uint8_t unknown000[0x208];
        };

        extern RootMH* Scaleform_HeapMH_GlobalRootMH;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members)
        class AllocEngineMH
        {
        private:
            PageMH* allocPageUnlocked(bool* limHandlerOK);

            SysAlloc* pSysAlloc;
            MemoryHeapMH* pHeap;
            uint8_t unknown010[0x8];
            AllocBitSet2MH Allocator;
            List<PageMH, PageMH> Pages;
            unsigned __int64 Footprint;
            uint8_t unknown238[0x8];
            unsigned __int64 Limit;
            void* pLimHandler;
        };

        PageMH* AllocEngineMH::allocPageUnlocked(bool* limHandlerOK)
        {
            if (Limit && Footprint + 0x1000 > Limit && pLimHandler)
            {
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(
                    pHeap, Footprint + 0x1000 - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;

            LockSafe::Locker locker(Scaleform_HeapMH_GlobalRootMH->GetLock());
            PageMH* page = Scaleform_HeapMH_GlobalRootMH->AllocPage(pHeap);
            if (page)
            {
                unsigned long index = Scaleform_HeapMH_GlobalRootMH->GetPageIndex(page);
                Allocator.InitPage(page, index);
                Footprint += 0x1000;
                Pages.PushFront(page);
                *limHandlerOK = true;
            }
            return page;
        }
    }
}
}   // namespace f4m_14211fc60

