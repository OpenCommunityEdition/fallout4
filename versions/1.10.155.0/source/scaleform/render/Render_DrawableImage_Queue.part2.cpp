#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <Windows.h>

// @f4 0x1423f49c0
// Scaleform::Render::DICommandQueue::~DICommandQueue   render_drawableimage_queue.cpp:217
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1423f49d0 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DICommandQueue vftable (unnamed in the symbol map)
extern const void* const DAT_142f0f908[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class Lock
    {
    public:
        ~Lock();
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock)
            {
                pLock = plock;
                pLock->DoLock();
            }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        virtual ~Mutex();

        void* unk08[4];
    };

    class WaitCondition
    {
    public:
        ~WaitCondition();

        void* pImpl;
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(UPInt)-1;
            pNext = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        T* GetFirst() const { return (T*)Root.pNext; }
        bool IsEmpty() const { return Root.pNext == (const T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class DICommandSet;
        class ThreadCommandQueue;

        class DrawableImage
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        struct DIQueuePage : public ListNode<DIQueuePage>
        {
        };

        // stand-in for RefCountBase<DICommandQueue,2>: its core destructor is out of line and unnamed
        class SF_NOVTABLE DICommandQueueBase
        {
        public:
            virtual ~DICommandQueueBase() { Scaleform_RefCountImplCore_dtor(this); }

            int RefCount;
        };

        class SF_NOVTABLE DICommandQueue : public DICommandQueueBase, public ListNode<DICommandQueue>
        {
        public:
            enum
            {
                DICQueue_Free = 3,
                DICQueue_Count = 4
            };

            class ExecuteCommand : public RefCountVImpl
            {
            };

            virtual ~DICommandQueue();

            Mutex CommandSetMutex;
            WaitCondition CommandSetWC;
            DICommandSet* pRTCommands;
            Ptr<DrawableImage> pCPUModifiedImageList;
            Ptr<DrawableImage> pGPUModifiedImageList;
            ThreadCommandQueue* pRTCommandQueue;
            Lock QueueLock;
            Ptr<ExecuteCommand> ExecuteCmd;
            List<DIQueuePage> Queues[DICQueue_Count];
            unsigned CaptureFrameId;
            unsigned FreePageCount;
            unsigned AllocPageCount;
        };

        // src: PC_PDB_2019 0x1423f49d0
        DICommandQueue::~DICommandQueue()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142f0f908;
            Lock::Locker lock(&QueueLock);
            while (!Queues[DICQueue_Free].IsEmpty())
            {
                DIQueuePage* page = Queues[DICQueue_Free].GetFirst();
                page->RemoveNode();
                Scaleform_Memory_pGlobalHeap->Free(page);
            }
        }
    }
}
}   // namespace f4m_1423f49d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423f4e30
// Scaleform::Render::DICommandQueue::ExecuteCommand::Execute   render_drawableimage_queue.cpp:476
namespace f4m_1423f4e40 {
namespace Scaleform
{

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };

private:
    char _pad[0x28];
};

class WaitCondition
{
public:
    void NotifyAll();

private:
    void* _pImpl;
};

class Event
{
public:
    void SetEvent();

private:
    char _pad[0x58];
};

struct ListNode
{
    ListNode* pPrev;
    ListNode* pNext;
};

class List
{
public:
    List() { Root.pNext = Root.pPrev = &Root; }

    bool IsEmpty() const { return Root.pNext == &Root; }

    ListNode* GetFirst() { return Root.pNext; }
    ListNode* GetLast() { return Root.pPrev; }

    void Clear() { Root.pNext = Root.pPrev = &Root; }

    void PushListToBack(List& src)
    {
        if (!src.IsEmpty())
        {
            ListNode* pfirst = src.GetFirst();
            ListNode* plast = src.GetLast();
            src.Clear();
            plast->pNext = &Root;
            pfirst->pPrev = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev = plast;
        }
    }

private:
    ListNode Root;
};

namespace Render
{

struct HAL { };
struct Renderer2D { };
struct TextureManager { };
typedef void* ThreadId;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL* pHAL;
    Renderer2D* pRenderer2D;
    ThreadId RenderThreadID;

    Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) { }
};

class ThreadCommand
{
public:
    virtual void Execute() = 0;

    int RefCount;
    char _pad00c[0x4];
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue() { }
    virtual void PushThreadCommand(ThreadCommand* command) { }
    virtual void GetRenderInterfaces(Interfaces* p) { }
};

struct DICommandContext
{
    Renderer2D* pR2D;
    HAL* pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if (!rtQueue)
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
    friend class DICommandQueue;

public:
    DICommandSet(DICommandQueue* queue) : pQueue(queue) { }

    void ExecuteCommandsRT(DICommandContext& context);

private:
    DICommandQueue* pQueue;
    List QueueList;
};

class DICommandQueue
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };

    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) : pQueue(queue) { }

        virtual void Execute();

    private:
        DICommandQueue* pQueue;
        Event ExecuteDone;
    };

private:
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
    {
        Mutex::Locker mlock(&CommandSetMutex);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
        if (type == DICommand_All)
        {
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
        }
    }

    char _pad000[0x20];
    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    char _pad058[0x10];
    ThreadCommandQueue* pRTCommandQueue;
    char _pad070[0x30];
    List Queues[DIQueue_Item_Count];
};

}

}

void Scaleform_RefCountImpl_Release(void* pRefCounted);  // Scaleform::RefCountVImpl::Release

// src: PC_PDB_2019 0x1423f4e40
void Scaleform::Render::DICommandQueue::ExecuteCommand::Execute()
{
    DICommandContext context(pQueue->pRTCommandQueue);
    DICommandSet cmdSet(pQueue);

    pQueue->popCommandSet(&cmdSet, DICommand_All);
    pQueue->pRTCommands = &cmdSet;
    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&pQueue->CommandSetMutex);
        pQueue->pRTCommands = 0;
        pQueue->CommandSetWC.NotifyAll();
    }

    Scaleform_RefCountImpl_Release(pQueue);
    ExecuteDone.SetEvent();
    Scaleform_RefCountImpl_Release(this);
}
}   // namespace f4m_1423f4e40

// @f4 0x1423f5a30
// Scaleform::Render::DICommand::ExecuteSWOnAddCommand   render_drawableimage_queue.cpp:68
namespace f4m_1423f5a40 {
// src: PC_PDB_2019 0x1423f5a40 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, arrow access)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    namespace Render
    {
        class TextureManager;
        class HAL;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor)
        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            void* RenderThreadID;
        };

        // src: PDB 1.10.155 (virtual slots)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command) = 0;
            virtual void GetRenderInterfaces(Interfaces* result);
        };

        // src: PDB 1.10.155 (members, constructor from a render-thread queue)
        struct DICommandContext
        {
            DICommandContext(ThreadCommandQueue* queue)
            {
                Interfaces found;
                if (!queue)
                    return;
                queue->GetRenderInterfaces(&found);
                pR2D = found.pRenderer2D;
                pHAL = found.pHAL;
            }

            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (enum values)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_DrawableImage = 6
            };
        };

        // src: PDB 1.10.155 (virtual slots, size)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
            virtual ImageBase::ImageType GetImageType() const;

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (member, constructor, operator[])
        struct DISourceImages
        {
            DISourceImages() { memset(pImages, 0, sizeof(pImages)); }

            Image* operator[](unsigned index) const { return pImages[index]; }

            Image* pImages[2];
        };

        // src: PDB 1.10.155 (member)
        class DICommandQueue
        {
        public:
            uint8_t unknown000[0x70];
            Lock QueueLock;
        };

        // src: PDB 1.10.155 (member, GetQueue)
        class DrawableImageContext
        {
        public:
            ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }

            uint8_t unknown000[0x150];
            ThreadCommandQueue* pRTCommandQueue;
        };

        // src: PDB 1.10.155 (members, base class, GetContext, isMappedWithEmptyQueue, addToCPUModifiedList)
        class DrawableImage : public Image
        {
        public:
            DrawableImageContext* GetContext() const { return pContext.pObject; }

        protected:
            friend class DICommand;
            bool isMappedWithEmptyQueue() const;
            void addToCPUModifiedList();

        public:

            uint8_t unknown028[0x28];
            Ptr<DICommandQueue> pQueue;
            uint8_t unknown058[0x58];
            Ptr<DrawableImageContext> pContext;
        };

        // src: PDB 1.10.155 (virtual slots, member, enum values, executeSWHelper)
        class DICommand
        {
        public:
            enum RenderCaps
            {
                RC_CPU_Return = 0x10,
                RC_CPU_NoModify = 0x20
            };

            virtual ~DICommand();
            virtual int GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* result) const;

            bool ExecuteSWOnAddCommand(DrawableImage* i) const;

        protected:
            bool executeSWHelper(DICommandContext& context, DrawableImage* i, DISourceImages& sources,
                                 unsigned count) const;

        public:
            Ptr<DrawableImage> pImage;
        };

        bool DICommand::ExecuteSWOnAddCommand(DrawableImage* i) const
        {
            unsigned renderFlags = GetRenderCaps();
            // Only a command that must hand back a value runs at once on this thread.
            if ((renderFlags & RC_CPU_Return) == 0)
                return false;

            DISourceImages sources;
            unsigned count = GetSourceImages(&sources);

            Lock::Locker guard(&i->pQueue->QueueLock);

            if (!i->isMappedWithEmptyQueue())
                return false;

            for (unsigned n = 0; n < 2; ++n)
            {
                if (sources[n] && sources[n]->GetImageType() == ImageBase::Type_DrawableImage)
                {
                    if (!static_cast<DrawableImage*>(sources[n])->isMappedWithEmptyQueue())
                        return false;
                }
            }

            DICommandContext context(i->GetContext()->GetQueue());
            executeSWHelper(context, i, sources, count);

            if ((renderFlags & RC_CPU_NoModify) == 0)
                i->addToCPUModifiedList();
            return true;
        }
    }
}
}   // namespace f4m_1423f5a40

// @f4 0x1423f63d0
// Scaleform::Render::DICommandQueue::notifyCommandSetFinished   render_drawableimage_queue.cpp:323
namespace f4m_1423f63e0 {
class Mutex {
public:
    struct Locker {
        Mutex* mutex;
        Locker(Mutex* m) : mutex(m) { mutex->Scaleform_Mutex_DoLock(); }
        ~Locker() { mutex->Scaleform_Mutex_Unlock(); }
    };

public:
    void Scaleform_Mutex_DoLock();
    void Scaleform_Mutex_Unlock();
};

struct ResourceHandle {
    void* object;

    void Scaleform_WaitCondition_NotifyAll();
};

struct ResourceSlot {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Mutex lock;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    ResourceHandle handle;

    void Render_DICommandQueue_notifyCommandSetFinished(void** result);
};

// Clears the result and releases the held resource under the slot lock.
void ResourceSlot::Render_DICommandQueue_notifyCommandSetFinished(void** result)
{
    Mutex::Locker locker(&lock);
    *result = 0;
    handle.Scaleform_WaitCondition_NotifyAll();
}
}   // namespace f4m_1423f63e0

// @f4 0x1423f6510
// Scaleform::Render::DICommandQueue::updateCPUModifiedImagesRT   render_drawableimage_queue.cpp:330
namespace f4m_1423f6520 {
namespace Scaleform {

class Lock {
    CRITICAL_SECTION Section;

public:
    class Locker {
        Lock* pLock;

    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&lock->Section); }
        ~Locker() { LeaveCriticalSection(&pLock->Section); }
    };
};

template <class T> class Ptr {
    T* pObject;

public:
    Ptr() : pObject(nullptr) {}
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = nullptr;
    }
};

namespace Render {
class DICommandQueue;

class DrawableImage {
    friend class DICommandQueue;
    unsigned char imageState[0x3c];
    unsigned State;
    unsigned char renderTargets[0x50];
    Ptr<DrawableImage> pNextCPUModified;
    enum StateFlags { CpuModified = 8 };

public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();

protected:
    void updateRenderTargetRT();
};

class DICommandQueue {
    unsigned char queueState[0x58];
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    void* pRenderThreadQueue;
    Lock QueueLock;

protected:
    void updateCPUModifiedImagesRT();
};

// src: PC_PDB_2019 0x1423f6520
void DICommandQueue::updateCPUModifiedImagesRT()
{
    Lock::Locker lock(&QueueLock);
    Ptr<DrawableImage> current;
    Ptr<DrawableImage> image(pCPUModifiedImageList);
    pCPUModifiedImageList.Clear();
    while (image) {
        current = image;
        image->updateRenderTargetRT();
        image = image->pNextCPUModified;
        current->pNextCPUModified.Clear();
        current->State &= ~DrawableImage::CpuModified;
    }
}

}
}
}   // namespace f4m_1423f6520

// @f4 0x1423f6600
// Scaleform::Render::DICommandQueue::updateGPUModifiedImagesRT   render_drawableimage_queue.cpp:352
namespace f4m_1423f6610 {
namespace Scaleform
{
	class Lock
	{
	public:
		CRITICAL_SECTION cs;

		void DoLock() { EnterCriticalSection(&cs); }
		void Unlock() { LeaveCriticalSection(&cs); }

		class Locker
		{
		public:
			Lock* pLock;

			Locker(Lock* lock)
			{
				pLock = lock;
				pLock->DoLock();
			}
			~Locker() { pLock->Unlock(); }
		};
	};

	class Mutex
	{
	public:
		CRITICAL_SECTION cs;
	};

	class WaitCondition
	{
	public:
		void* pImpl;
	};

	template <class C> class Ptr
	{
	public:
		C* pObject;

		Ptr() : pObject(0) {}
		Ptr(C* object)
		{
			if (object)
				object->AddRef();
			pObject = object;
		}
		Ptr(const Ptr& other)
		{
			if (other.pObject)
				other.pObject->AddRef();
			pObject = other.pObject;
		}
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		Ptr& operator=(const Ptr& other)
		{
			if (other.pObject)
				other.pObject->AddRef();
			if (pObject)
				pObject->Release();
			pObject = other.pObject;
			return *this;
		}
		Ptr& operator=(C* object)
		{
			if (object)
				object->AddRef();
			if (pObject)
				pObject->Release();
			pObject = object;
			return *this;
		}
		C* operator->() const { return pObject; }
		operator C*() const { return pObject; }
	};

	template <class C, int Stat> class RefCountBase
	{
	public:
		int RefCount;

		virtual ~RefCountBase() {}
		virtual void AddRef();
		virtual void Release();
	};

	template <class T> struct ListNode
	{
		T* pPrev;
		T* pNext;
	};

	namespace Render
	{
		class DICommandSet;
		class ThreadCommandQueue;

		class DrawableImage : public RefCountBase<DrawableImage, 2>
		{
		public:
			unsigned& ImageFlags() { return *(unsigned*)((char*)this + 0x44); }
			Ptr<DrawableImage>& GPUModifiedNext() { return *(Ptr<DrawableImage>*)((char*)this + 0xa0); }

			enum
			{
				Flag_GPUModified = 0x10
			};

		protected:
			friend class DICommandQueue;
			void updateStagingTargetRT();
		};

		class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
		{
		public:
			Mutex CommandSetMutex;
			WaitCondition CommandSetWC;
			DICommandSet* pRTCommands;
			Ptr<DrawableImage> pCPUModifiedImageList;
			Ptr<DrawableImage> pGPUModifiedImageList;
			ThreadCommandQueue* pRTCommandQueue;
			Lock QueueLock;

		protected:
			void updateGPUModifiedImagesRT();
		};

		// src: PC_PDB_2019 0x1423f6610
		void DICommandQueue::updateGPUModifiedImagesRT()
		{
			Lock::Locker scopeLock(&QueueLock);
			Ptr<DrawableImage> image;
			Ptr<DrawableImage> next = pGPUModifiedImageList;
			pGPUModifiedImageList = 0;
			while (next)
			{
				image = next;
				image->updateStagingTargetRT();
				next = image->GPUModifiedNext();
				image->GPUModifiedNext() = 0;
				image->ImageFlags() &= ~DrawableImage::Flag_GPUModified;
			}
		}
	}
}
}   // namespace f4m_1423f6610
