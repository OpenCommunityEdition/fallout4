#include "f4_common.h"
#include <windows.h>

// @f4 0x1422f5800
// Scaleform::HeapPT::AllocEngine::allocSegment   heappt_allocengine.cpp:177
namespace f4m_1422f5810 {
// src: PC_PDB_2019 0x1422f5810 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (UpperBit)
        unsigned char UpperBit(unsigned __int64 val);
    }

    // src: PDB 1.10.155 (member, DoLock, Unlock)
    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, TmpUnlocker)
    class LockSafe
    {
    public:
        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        // lets the lock go for as long as it lives
        class TmpUnlocker
        {
        public:
            TmpUnlocker(LockSafe* lock)
            {
                pLock = lock;
                pLock->Unlock();
            }
            ~TmpUnlocker() { pLock->DoLock(); }

            LockSafe* pLock;
        };

        Lock mLock;
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (member, PushFront)
    template <class T, class B>
    class List
    {
    public:
        void PushFront(T* p)
        {
            p->pNext = Root.pNext;
            p->pPrev = reinterpret_cast<T*>(&Root);
            Root.pNext->pPrev = p;
            Root.pNext = p;
        }

        ListNode<B> Root;
    };

    // src: PDB 1.10.155 (LimitHandler with its member and slots)
    class MemoryHeap
    {
    public:
        class LimitHandler
        {
        public:
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit) = 0;

            int AllocCount;
        };
    };

    class MemoryHeapPT : public MemoryHeap
    {
    };

    // src: PDB 1.10.155 (slots)
    class SysAllocPaged
    {
    public:
        virtual ~SysAllocPaged();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align) = 0;
        virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align) = 0;
    };

    namespace Heap
    {
        // src: PDB 1.10.155 (base, members)
        struct HeapSegment : public ListNode<HeapSegment>
        {
            unsigned __int64 SelfSize;
            unsigned long SegType;
            unsigned long Alignment;
            unsigned __int64 UseCount;
            MemoryHeapPT* pHeap;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };
    }

    namespace HeapPT
    {
        // src: PDB 1.10.155 (member, GetLock)
        class HeapRoot
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            uint8_t unknown000[0x888];
            LockSafe RootLock;
        };

        // src: PDB 1.10.155 (Alloc, Free)
        class Bookkeeper
        {
        public:
            void* Alloc(unsigned __int64 size);
            void Free(void* p, unsigned __int64 size);
        };

        // src: PDB 1.10.155 (MapRange, SetSegmentInRange)
        class PageTable
        {
        public:
            bool MapRange(void* p, unsigned __int64 size);
            void SetSegmentInRange(unsigned __int64 address, unsigned __int64 size, Heap::HeapSegment* seg);
        };

        extern HeapRoot* Scaleform_HeapPT_GlobalRoot;    // HeapPT::GlobalRoot (src: PDB 1.10.155)
        extern PageTable* Scaleform_HeapPT_GlobalPageTable;   // HeapPT::GlobalPageTable (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members, allocSegment)
        class AllocEngine
        {
        public:
            MemoryHeapPT* pHeap;
            SysAllocPaged* pSysAlloc;
            Bookkeeper* pBookkeeper;
            uint8_t unknown018[0x640];
            List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
            uint8_t unknown668[0xb0];
            unsigned __int64 Footprint;
            uint8_t unknown720[0x20];
            unsigned __int64 Limit;
            void* pLimHandler;

        private:
            Heap::HeapSegment* allocSegment(unsigned int segType, unsigned __int64 dataSize, unsigned __int64 alignSize,
                                            unsigned __int64 bookkeepingSize, bool* limHandlerOK);
        };

        Heap::HeapSegment* AllocEngine::allocSegment(unsigned int segType, unsigned __int64 dataSize, unsigned __int64 alignSize,
                                                     unsigned __int64 bookkeepingSize, bool* limHandlerOK)
        {
            // the caller holds the root lock; the limit handler runs without it
            if (Limit && Footprint + dataSize > Limit && pLimHandler)
            {
                LockSafe::TmpUnlocker unlock(Scaleform_HeapPT_GlobalRoot->GetLock());
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(pHeap, Footprint + dataSize - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;

            // the segment header and its bookkeeping, rounded up to 32 bytes
            unsigned __int64 segmentSize = (sizeof(Heap::HeapSegment) + bookkeepingSize + 31) & ~static_cast<unsigned __int64>(31);

            Heap::HeapSegment* segment = static_cast<Heap::HeapSegment*>(pBookkeeper->Alloc(segmentSize));
            if (segment)
            {
                segment->SelfSize = segmentSize;
                segment->SegType = segType;
                segment->Alignment = Alg::UpperBit(static_cast<unsigned long>(alignSize));
                segment->UseCount = 0;
                segment->pHeap = pHeap;
                segment->DataSize = dataSize;
                segment->pData = 0;
                if (dataSize)
                {
                    // the data is aligned to at least a page; the segment keeps the alignment asked for
                    if (alignSize < 0x1000)
                    {
                        alignSize = 0x1000;
                    }

                    segment->pData = static_cast<unsigned char*>(pSysAlloc->Alloc(dataSize, alignSize));
                    if (segment->pData == 0)
                    {
                        pBookkeeper->Free(segment, segmentSize);
                        return 0;
                    }
                    if (!Scaleform_HeapPT_GlobalPageTable->MapRange(segment->pData, segment->DataSize))
                    {
                        pSysAlloc->Free(segment->pData, dataSize, alignSize);
                        pBookkeeper->Free(segment, segmentSize);
                        return 0;
                    }
                    Scaleform_HeapPT_GlobalPageTable->SetSegmentInRange(reinterpret_cast<unsigned __int64>(segment->pData), segment->DataSize, segment);
                }
                SegmentList.PushFront(segment);
                Footprint += segment->DataSize;
                *limHandlerOK = true;
                return segment;
            }
            return 0;
        }
    }
}
}   // namespace f4m_1422f5810

