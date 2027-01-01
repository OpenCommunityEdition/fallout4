#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>

// @f4 0x1422d0bd0
// Scaleform::Ptr<Scaleform::Render::ImageBase>::Ptr<Scaleform::Render::ImageBase><Scaleform::Render::ImageBase>   sf_refcount.h:409
namespace f4m_1422d0be0 {
struct RefObject_1422d0be0 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_1422d0be0 {
    RefObject_1422d0be0* ref;
};

struct Holder_1422d0be0 {
    RefObject_1422d0be0* ref;
};

Holder_1422d0be0* Scaleform_Ptr_ctor(Holder_1422d0be0* holder, Source_1422d0be0* source)
{
    RefObject_1422d0be0* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_1422d0be0

// @f4 0x1422d0c40
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_ApplyFilter>   render_drawableimage_queue.h:320
namespace f4m_1422d0c50 {
namespace Scaleform {
namespace Render {

class Lock;

struct DICommand_SourceRect_2d0c50
{
    uint8_t pad00[0x30];
};

struct Filter;

template <class T>
struct Ptr_2d0c50
{
    T* pV;
};

struct DICommand_ApplyFilter
{
    DICommand_SourceRect_2d0c50 base;
    uint8_t pad30[0x18];
    Ptr_2d0c50<Filter> pFilter;
};

class DICommandQueue
{
public:
    bool AddCommand(const DICommand_ApplyFilter& src) throw();

private:
    uint8_t pad00[0x70];
    Lock* QueueLock;
    uint8_t pad78[0x68];
};

}
}

extern "C" void* Render_DICommandQueue_allocCommandFromPage(void* queue, unsigned int size, void* lock) throw();
extern "C" void Render_DICommand_SourceRect_ctor(void* command, const void* src) throw();
extern "C" void Scaleform_RefCountImpl_AddRef(void* obj) throw();

extern char DAT_142ee6d10;

// src: PC_PDB_2019 0x1422d0c50
bool Scaleform::Render::DICommandQueue::AddCommand(const Scaleform::Render::DICommand_ApplyFilter& src) throw()
{
    void* command = Render_DICommandQueue_allocCommandFromPage(this, 0x38, &QueueLock);
    if (command != 0) {
        Render_DICommand_SourceRect_ctor(command, &src);
        *(void**)command = &DAT_142ee6d10;
        void* filter = *(void**)((uint8_t*)&src + 0x30);
        if (filter != 0) {
            Scaleform_RefCountImpl_AddRef(filter);
        }
        *(void**)((uint8_t*)command + 0x30) = *(void**)((uint8_t*)&src + 0x30);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0c50

// @f4 0x1422d0cb0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Clear>   render_drawableimage_queue.h:320
namespace f4m_1422d0cc0 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6c10[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6c10;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0cc0
bool Render_DICommandQueue_AddCommand(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d0cc0

// @f4 0x1422d0d30
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Compare>   render_drawableimage_queue.h:320
namespace f4m_1422d0d40 {
// Stand-ins for the render module's own headers: the layouts this function depends on.
// src: PC_PDB_2019 (class layouts from the symbols of the 2019 development build)

namespace Scaleform {

// The platform mutex the queue guards its command sets with.
class Mutex
{
public:
    Mutex();
    ~Mutex();
    void DoLock();
    void Unlock();
private:
    void*    OSMutex[5];
};

class WaitCondition
{
public:
    WaitCondition();
    ~WaitCondition();
    void Wait();
    void NotifyAll();
private:
    void*    Handle;
};

// A lock that keeps its own mutex, for the fine-grained guards around the queue's page list.
class Lock
{
public:
    Lock();
    ~Lock();
    void DoLock();
    void Unlock();
private:
    Mutex    MutexObject;
    unsigned int  LockCount;
    unsigned int  ThreadId;
    void*    pContext;
    void*    pEvent;
};

template<class T>
class ListNode
{
public:
    ListNode*   pPrev;
    ListNode*   pNext;
};

// The reference count every render object starts with.
template<class T, int StatType = 2>
class RefCountBase
{
public:
    RefCountBase();
    virtual ~RefCountBase();
    void AddRef();
    void Release();
private:
    int     RefCount;
};

namespace Render {

class DICommandSet;
class ThreadCommandQueue;

class DrawableImage
{
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Rect  { public: T x1, y1, x2, y2; };
template<class T> class Point { public: T x, y; };

// A counted pointer: taking it on adds a reference to the object it points at.
template<class T>
class Ptr
{
public:
    Ptr() {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
        return *this;
    }
    T* GetPtr() const { return pObject; }
private:
    T*      pObject;
};

// The virtual table the render module publishes for a compare command.
extern const void* const DAT_142ee70c0[];

// A queued image command: its virtual table, the images and the rectangle it reads.
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* const*   pVftable;              // 0x00
    Ptr<DrawableImage>   pSourceImage1;         // 0x08
    Ptr<DrawableImage>   pSourceImage2;         // 0x10
    Rect<int>            SourceRect;            // 0x18
    Point<int>           SourcePoint;           // 0x28
};

// Compares two images against each other and writes the result into the destination.
struct DICommand_Compare : public DICommand_SourceRect
{
    DICommand_Compare(const DICommand_Compare& src) throw()
        : DICommand_SourceRect(src)
    {
        pVftable = DAT_142ee70c0;
        pImageCompare1 = src.pImageCompare1;
    }

    Ptr<DrawableImage>   pImageCompare1;        // 0x30
};

class DICommandQueue : public RefCountBase<DICommandQueue>, public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* plock);

private:
    Mutex                CommandSetMutex;          // 0x20
    WaitCondition        CommandSetWC;             // 0x48
    DICommandSet*        pRTCommands;              // 0x50
    Ptr<DrawableImage>   pCPUModifiedImageList;    // 0x58
    Ptr<DrawableImage>   pGPUModifiedImageList;    // 0x60
    ThreadCommandQueue*  pRTCommandQueue;          // 0x68
public:
    Lock                 QueueLock;                // 0x70
};

// Allocates room for one more command in the current page of the queue and copies the given
// command into it. The page is owned by the queue, so the command is built in place and nothing
// is freed when the queue runs dry.
// src: PC_PDB_2019 0x1422d0d40
template<class C>
bool DICommandQueue::AddCommand(const C& src)
{
    C* pcmd = (C*)allocCommandFromPage(sizeof(C), &QueueLock);
    if (pcmd)
    {
        new (pcmd) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand<DICommand_Compare>(const DICommand_Compare& src);

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d0d40

// @f4 0x1422d0da0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_CopyChannel>   render_drawableimage_queue.h:320
namespace f4m_1422d0db0 {
struct AllocContext_1422d0db0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d0db0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d0db0
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee6e70;
void* Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Render_DICommand_SourceRect_ctor(Result_1422d0db0* result, Source_1422d0db0* source);

bool Render_DICommandQueue_AddCommand_2(AllocContext_1422d0db0* context, Source_1422d0db0* source)
{
    Result_1422d0db0* result = reinterpret_cast<Result_1422d0db0*>(Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Render_DICommand_SourceRect_ctor(result, source);
        result->vtable = &DAT_142ee6e70;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0db0

// @f4 0x1422d0e10
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_CreateTexture>   render_drawableimage_queue.h:320
namespace f4m_1422d0e20 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6b70[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6b70;
    }
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0e20
bool Render_DICommandQueue_AddCommand_3(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d0e20

// @f4 0x1422d0e80
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Draw>   render_drawableimage_queue.h:320
namespace f4m_1422d0e90 {
void* Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Render_DICommand_Draw_ctor(void* object, void* arg);

struct Creator_1422d0e90
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool Render_DICommandQueue_AddCommand_4(Creator_1422d0e90* creator, void* arg)
{
    void* created = Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Render_DICommand_Draw_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0e90

// @f4 0x1422d0ec0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_FillRect>   render_drawableimage_queue.h:320
namespace f4m_1422d0ed0 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_FillRect_ctor(void* entry, void* value);

struct Object_1422d0ed0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_5(Object_1422d0ed0* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_FillRect_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0ed0

// @f4 0x1422d0f10
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_GetColorBoundsRect>   render_drawableimage_queue.h:320
namespace f4m_1422d0f20 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_GetColorBoundsRect_ctor(void* entry, void* value);

struct Object_1422d0f20
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_6(Object_1422d0f20* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_GetColorBoundsRect_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0f20

// @f4 0x1422d0f60
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_GetPixels>   render_drawableimage_queue.h:320
namespace f4m_1422d0f70 {
void* Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Render_DICommand_GetPixels_ctor(void* object, void* arg);

struct Creator_1422d0f70
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool Render_DICommandQueue_AddCommand_7(Creator_1422d0f70* creator, void* arg)
{
    void* created = Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Render_DICommand_GetPixels_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0f70

// @f4 0x1422d0fa0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Histogram>   render_drawableimage_queue.h:320
namespace f4m_1422d0fb0 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_Histogram_ctor(void* entry, void* value);

struct Object_1422d0fb0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_8(Object_1422d0fb0* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_Histogram_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0fb0

// @f4 0x1422d0fe0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_HitTest>   render_drawableimage_queue.h:320
namespace f4m_1422d0ff0 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Render_DICommandQueue_AddCommand_9(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d0ff0

// @f4 0x1422d1020
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Merge>   render_drawableimage_queue.h:320
namespace f4m_1422d1030 {
struct DICommandQueue;
struct DICommand;
struct DICommand_SourceRect;
struct Lock;

struct DICommandQueue
{
    uint8_t pad0[0x70];
    void* m70;
};

struct DICommand
{
    unsigned char* m0;
    uint8_t pad8[0x28];
    int m30;
    int m34;
    int m38;
    int m3c;
};

struct DICommand_SourceRect
{
    uint8_t pad0[0x30];
    int m30;
    int m34;
    int m38;
    int m3c;
};

extern unsigned char DAT_142ee75e0[];

void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);
void Render_DICommand_SourceRect_ctor(void*, void*);

bool Render_DICommandQueue_AddCommand_10(DICommandQueue* apArg1, DICommand_SourceRect* apArg2)
{
    void* result = Render_DICommandQueue_allocCommandFromPage(apArg1, 0x40, &apArg1->m70);
    if (result != 0)
    {
        Render_DICommand_SourceRect_ctor(result, apArg2);
        ((DICommand*)result)->m0 = DAT_142ee75e0;
        ((DICommand*)result)->m30 = apArg2->m30;
        ((DICommand*)result)->m34 = apArg2->m34;
        ((DICommand*)result)->m38 = apArg2->m38;
        ((DICommand*)result)->m3c = apArg2->m3c;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1030

// @f4 0x1422d1090
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Noise>   render_drawableimage_queue.h:320
namespace f4m_1422d10a0 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_Noise_ctor(void* entry, void* value);

struct Object_1422d10a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_11(Object_1422d10a0* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_Noise_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d10a0

// @f4 0x1422d10d0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_PaletteMap>   render_drawableimage_queue.h:320
namespace f4m_1422d10e0 {
struct Object_1422d10e0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint8_t unk70;                       
};
void* Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Render_DICommand_PaletteMap_ctor(void* result, void* arg);

bool Render_DICommandQueue_AddCommand_12(Object_1422d10e0* obj, void* arg)
{
    void* result = Render_DICommandQueue_allocCommandFromPage((void*)obj, 0x40, &obj->unk70);
    if (result != 0)
    {
        Render_DICommand_PaletteMap_ctor(result, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d10e0

// @f4 0x1422d1110
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_PerlinNoise>   render_drawableimage_queue.h:320
namespace f4m_1422d1120 {
struct AllocSite_1422d1120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void* Render_DICommandQueue_allocCommandFromPage(void* site, uint32_t size, void* storage);
void Render_DICommand_PerlinNoise_ctor(void* item, void* value);

bool Render_DICommandQueue_AddCommand_13(AllocSite_1422d1120* site, void* value)
{
    void* item = Render_DICommandQueue_allocCommandFromPage(site, 0xb0, &site->unk70);
    if (item != 0)
    {
        Render_DICommand_PerlinNoise_ctor(item, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1120

// @f4 0x1422d1150
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_PixelDissolve>   render_drawableimage_queue.h:320
namespace f4m_1422d1160 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70;
};

void Render_DICommand_PixelDissolve_ctor(void*, void*);
void* Render_DICommandQueue_allocCommandFromPage(Object*, int, void*);

bool Render_DICommandQueue_AddCommand_14(Object* apArg1, void* apArg2)
{
    void* result = Render_DICommandQueue_allocCommandFromPage(apArg1, 0x48, &apArg1->m70);
    if (result != 0)
    {
        Render_DICommand_PixelDissolve_ctor(result, apArg2);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1160

// @f4 0x1422d1190
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Scroll>   render_drawableimage_queue.h:320
namespace f4m_1422d11a0 {
struct Result_1422d0db0;
struct Source_1422d0db0;

struct AllocContext_1422d11a0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d11a0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d11a0
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee7a80;
void* Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Render_DICommand_SourceRect_ctor(Result_1422d0db0*, Source_1422d0db0*);

bool Render_DICommandQueue_AddCommand_15(AllocContext_1422d11a0* context, Source_1422d11a0* source)
{
    Result_1422d11a0* result = reinterpret_cast<Result_1422d11a0*>(Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Render_DICommand_SourceRect_ctor(reinterpret_cast<Result_1422d0db0*>(result), reinterpret_cast<Source_1422d0db0*>(source));
        result->vtable = &DAT_142ee7a80;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d11a0

// @f4 0x1422d11f0
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_SetPixel32>   render_drawableimage_queue.h:320
namespace f4m_1422d1200 {
struct LookupContext_1422d1200
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    void* unk70;    
};
void* Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Render_DICommand_SetPixel32_ctor(void* entry, void* value);

bool Render_DICommandQueue_AddCommand_16(LookupContext_1422d1200* context, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(context, 0x20, (void*)&context->unk70);
    if (entry != 0) {
        Render_DICommand_SetPixel32_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1200

// @f4 0x1422d1230
// Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_SetPixels>   render_drawableimage_queue.h:320
namespace f4m_1422d1240 {
void* Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Render_DICommand_SetPixels_ctor(void* object, void* arg);

struct Creator_1422d1240
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool Render_DICommandQueue_AddCommand_17(Creator_1422d1240* creator, void* arg)
{
    void* created = Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Render_DICommand_SetPixels_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1240

// @f4 0x1422d1280
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_ApplyFilter>   render_drawableimage_queue.h:307
namespace f4m_1422d1290 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char DAT_142ee6d10[];
void Scaleform_RefCountImpl_AddRef(void*);
void Render_DICommand_SourceRect_ctor(void*, void*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

bool Render_DICommandQueue_AddCommand_NTS(Object* apArg1, Object3* apArg2)
{
    Object2* result = (Object2*)(Render_DICommandQueue_allocCommandFromPage(apArg1, 0x38, &apArg1->m70));
    if (result != 0)
    {
        Render_DICommand_SourceRect_ctor(result, apArg2);
        result->m0 = DAT_142ee6d10;
        if (apArg2->m30 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg2->m30);
        }
        result->m30 = apArg2->m30;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1290

// @f4 0x1422d12f0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Clear>   render_drawableimage_queue.h:307
namespace f4m_1422d1300 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6c10[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6c10;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1300
bool Render_DICommandQueue_AddCommand_NTS_2(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1300

// @f4 0x1422d1360
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_ColorTransform>   render_drawableimage_queue.h:307
namespace f4m_1422d1370 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char DAT_142ee7000[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_ColorTransform : DICommand_SourceRect {
    struct CxT { unsigned long long a[4]; } Cx;
    DICommand_ColorTransform(const DICommand_ColorTransform& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = DAT_142ee7000;
        Cx = src.Cx;
    }
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1370
bool Render_DICommandQueue_AddCommand_NTS_3(Render::DICommandQueue* queue, const Render::DICommand_ColorTransform& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_ColorTransform), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_ColorTransform(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1370

// @f4 0x1422d1440
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_CopyChannel>   render_drawableimage_queue.h:307
namespace f4m_1422d1450 {
struct Result_1422d0db0;
struct Source_1422d0db0;

struct AllocContext_1422d1450
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d1450
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d1450
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee6e70;
void* Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Render_DICommand_SourceRect_ctor(Result_1422d0db0*, Source_1422d0db0*);

bool Render_DICommandQueue_AddCommand_NTS_4(AllocContext_1422d1450* context, Source_1422d1450* source)
{
    Result_1422d1450* result = reinterpret_cast<Result_1422d1450*>(Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Render_DICommand_SourceRect_ctor(reinterpret_cast<Result_1422d0db0*>(result), reinterpret_cast<Source_1422d0db0*>(source));
        result->vtable = &DAT_142ee6e70;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1450

// @f4 0x1422d1520
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_CreateTexture>   render_drawableimage_queue.h:307
namespace f4m_1422d1530 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6b70[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6b70;
    }
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1530
bool Render_DICommandQueue_AddCommand_NTS_5(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1530

// @f4 0x1422d1590
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Draw>   render_drawableimage_queue.h:307
namespace f4m_1422d15a0 {
void* Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Render_DICommand_Draw_ctor(void* object, void* arg);

struct Creator_1422d15a0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool Render_DICommandQueue_AddCommand_NTS_6(Creator_1422d15a0* creator, void* arg)
{
    void* created = Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Render_DICommand_Draw_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d15a0

// @f4 0x1422d1610
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_FloodFill>   render_drawableimage_queue.h:307
namespace f4m_1422d1620 {
struct Source_1422d1620
{
    uint64_t unk00;
    void* object;      
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Result_1422d1620
{
    void* vtable;      
    void* object;      
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern uint8_t DAT_142ee6ad0;
extern "C" uint8_t DAT_142ee7210;

void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t size, void* allocator);

bool Render_DICommandQueue_AddCommand_NTS_7(char* owner, Source_1422d1620* source)
{
    Result_1422d1620* result = (Result_1422d1620*)Render_DICommandQueue_allocCommandFromPage(owner, 0x20, owner + 0x70);
    if (result)
    {
        result->vtable = &DAT_142ee6ad0;

        void* object = source->object;
        if (object)
        {
            void** vtbl = *(void***)object;
            ((void (*)(void*))vtbl[1])(object);
        }

        result->object = source->object;
        result->vtable = &DAT_142ee7210;

        uint32_t field10 = source->unk10;
        uint32_t field14 = source->unk14;
        result->unk10 = field10;
        result->unk14 = field14;
        result->unk18 = source->unk18;

        return true;
    }
    return false;
}
}   // namespace f4m_1422d1620

// @f4 0x1422d1690
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_GetColorBoundsRect>   render_drawableimage_queue.h:307
namespace f4m_1422d16a0 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_GetColorBoundsRect_ctor(void* entry, void* value);

struct Object_1422d16a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_NTS_8(Object_1422d16a0* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_GetColorBoundsRect_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d16a0

// @f4 0x1422d16d0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_GetPixel32>   render_drawableimage_queue.h:307
namespace f4m_1422d16e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class Lock
{
public:
    virtual void unknown000();
    virtual void unknown008();
};

namespace Render {

struct DICommand_GetPixel32
{
    void* unknown000;
    Lock* lock;
    uint32_t unknown010;
    uint32_t unknown014;
    uint64_t unknown018;
};

class DICommandQueue
{
    uint8_t unknown000[0x70];
    Lock queueLock;
protected:
    void* allocCommandFromPage(uint32_t size, Lock* lock);
public:
    bool Render_DICommandQueue_AddCommand_NTS_9(const DICommand_GetPixel32& command);
};

}
}

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7350[];

bool Scaleform::Render::DICommandQueue::Render_DICommandQueue_AddCommand_NTS_9(const DICommand_GetPixel32& command)
{
    void* memory = allocCommandFromPage(0x20, &queueLock);
    if (memory != NULL)
    {
        DICommand_GetPixel32* target = (DICommand_GetPixel32*)memory;
        target->unknown000 = DAT_142ee6ad0;
        if (command.lock != NULL)
            command.lock->unknown008();
        target->lock = command.lock;
        target->unknown000 = DAT_142ee7350;
        target->unknown010 = command.unknown010;
        target->unknown014 = command.unknown014;
        target->unknown018 = command.unknown018;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d16e0

// @f4 0x1422d1750
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_GetPixels>   render_drawableimage_queue.h:307
namespace f4m_1422d1760 {
void* Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Render_DICommand_GetPixels_ctor(void* object, void* arg);

struct Creator_1422d1760
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool Render_DICommandQueue_AddCommand_NTS_10(Creator_1422d1760* creator, void* arg)
{
    void* created = Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Render_DICommand_GetPixels_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1760

// @f4 0x1422d1790
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Histogram>   render_drawableimage_queue.h:307
namespace f4m_1422d17a0 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_Histogram_ctor(void* entry, void* value);

struct Object_1422d17a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_NTS_11(Object_1422d17a0* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_Histogram_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d17a0

// @f4 0x1422d17d0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_HitTest>   render_drawableimage_queue.h:307
namespace f4m_1422d17e0 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Render_DICommandQueue_AddCommand_NTS_12(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d17e0

// @f4 0x1422d1810
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Merge>   render_drawableimage_queue.h:307
namespace f4m_1422d1820 {
// src: PC_PDB_2019 0x1422d1820 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee75e0[];
uint8_t* Render_DICommandQueue_allocCommandFromPage(uint8_t*, uint32_t, uint8_t*);
void Render_DICommand_SourceRect_ctor(uint8_t*, uint8_t*);

bool Render_DICommandQueue_AddCommand_NTS_13(uint8_t* self, uint8_t* a1)
{
    uint8_t* r0 = Render_DICommandQueue_allocCommandFromPage(self, 0x40, (self + 0x70));
    if (((uint64_t)r0 != (uint64_t)0)) {
        Render_DICommand_SourceRect_ctor(r0, a1);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ee75e0;
        *(uint32_t*)(r0 + 0x30) = *(uint32_t*)(a1 + 0x30);
        *(uint32_t*)(r0 + 0x34) = *(uint32_t*)(a1 + 0x34);
        *(uint32_t*)(r0 + 0x38) = *(uint32_t*)(a1 + 0x38);
        *(uint32_t*)(r0 + 0x3c) = *(uint32_t*)(a1 + 0x3c);
        return (uint8_t)0x1 != 0;
    } else {
        return r0 != 0;
    }
}
}   // namespace f4m_1422d1820

// @f4 0x1422d1880
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Noise>   render_drawableimage_queue.h:307
namespace f4m_1422d1890 {
void* Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Render_DICommand_Noise_ctor(void* entry, void* value);

struct Object_1422d1890
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool Render_DICommandQueue_AddCommand_NTS_14(Object_1422d1890* object, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(object, 0x28, &object->storage);
    if (entry != 0) {
        Render_DICommand_Noise_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1890

// @f4 0x1422d18c0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_PaletteMap>   render_drawableimage_queue.h:307
namespace f4m_1422d18d0 {
struct Object_1422d18d0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint8_t unk70;                       
};
void* Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Render_DICommand_PaletteMap_ctor(void* result, void* arg);

bool Render_DICommandQueue_AddCommand_NTS_15(Object_1422d18d0* obj, void* arg)
{
    void* result = Render_DICommandQueue_allocCommandFromPage((void*)obj, 0x40, &obj->unk70);
    if (result != 0)
    {
        Render_DICommand_PaletteMap_ctor(result, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d18d0

// @f4 0x1422d1900
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_PerlinNoise>   render_drawableimage_queue.h:307
namespace f4m_1422d1910 {
struct AllocSite_1422d1910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void* Render_DICommandQueue_allocCommandFromPage(void* site, uint32_t size, void* storage);
void Render_DICommand_PerlinNoise_ctor(void* item, void* value);

bool Render_DICommandQueue_AddCommand_NTS_16(AllocSite_1422d1910* site, void* value)
{
    void* item = Render_DICommandQueue_allocCommandFromPage(site, 0xb0, &site->unk70);
    if (item != 0)
    {
        Render_DICommand_PerlinNoise_ctor(item, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1910

// @f4 0x1422d1940
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_PixelDissolve>   render_drawableimage_queue.h:307
namespace f4m_1422d1950 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_PixelDissolve {
    DICommand_PixelDissolve(const DICommand_PixelDissolve& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Render_DICommandQueue_AddCommand_NTS_17(Render::DICommandQueue* queue, const Render::DICommand_PixelDissolve& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_PixelDissolve), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_PixelDissolve(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1950

// @f4 0x1422d1980
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Scroll>   render_drawableimage_queue.h:307
namespace f4m_1422d1990 {
struct Result_1422d0db0;
struct Source_1422d0db0;

struct AllocContext_1422d1990
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d1990
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d1990
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee7a80;
void* Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Render_DICommand_SourceRect_ctor(Result_1422d0db0*, Source_1422d0db0*);

bool Render_DICommandQueue_AddCommand_NTS_18(AllocContext_1422d1990* context, Source_1422d1990* source)
{
    Result_1422d1990* result = reinterpret_cast<Result_1422d1990*>(Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Render_DICommand_SourceRect_ctor(reinterpret_cast<Result_1422d0db0*>(result), reinterpret_cast<Source_1422d0db0*>(source));
        result->vtable = &DAT_142ee7a80;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1990

// @f4 0x1422d19e0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_SetPixel32>   render_drawableimage_queue.h:307
namespace f4m_1422d19f0 {
struct LookupContext_1422d19f0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    void* unk70;    
};
void* Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Render_DICommand_SetPixel32_ctor(void* entry, void* value);

bool Render_DICommandQueue_AddCommand_NTS_19(LookupContext_1422d19f0* context, void* value)
{
    void* entry = Render_DICommandQueue_allocCommandFromPage(context, 0x20, (void*)&context->unk70);
    if (entry != 0) {
        Render_DICommand_SetPixel32_ctor(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d19f0

// @f4 0x1422d1a20
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_SetPixels>   render_drawableimage_queue.h:307
namespace f4m_1422d1a30 {
void* Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Render_DICommand_SetPixels_ctor(void* object, void* arg);

struct Creator_1422d1a30
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool Render_DICommandQueue_AddCommand_NTS_20(Creator_1422d1a30* creator, void* arg)
{
    void* created = Render_DICommandQueue_allocCommandFromPage(creator, 0x30, &creator->unk70);
    if (created != 0) {
        Render_DICommand_SetPixels_ctor(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1a30

// @f4 0x1422d1a60
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Threshold>   render_drawableimage_queue.h:307
namespace f4m_1422d1a70 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char DAT_142ee7b40[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_Fill : DICommand_SourceRect {
    unsigned a, b, c, d;
    unsigned char e;
    DICommand_Fill(const DICommand_Fill& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = DAT_142ee7b40;
        a = src.a;
        b = src.b;
        c = src.c;
        d = src.d;
        e = src.e;
    }
};

class DICommandQueue {
public:
    void* Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1a70
bool Render_DICommandQueue_AddCommand_NTS_21(Render::DICommandQueue* queue, const Render::DICommand_Fill& src)
{
    void* mem = queue->Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Fill), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Fill(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1a70

// @f4 0x1422d1ad0
// Scaleform::Construct<Scaleform::Render::DICommand_ApplyFilter>   sf_allocator.h:73
namespace f4m_1422d1ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee6d10[];
void Scaleform_RefCountImpl_AddRef(void*);
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee6d10;
        if (apArg2->m30 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg2->m30);
        }
        apArg1->m30 = apArg2->m30;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1ae0

// @f4 0x1422d1b30
// Scaleform::Construct<Scaleform::Render::DICommand_Clear>   sf_allocator.h:73
namespace f4m_1422d1b40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c10[];

void* Scaleform_Construct_2(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee6c10;
        apArg1->m10 = apArg2->m10;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1b40

// @f4 0x1422d1ba0
// Scaleform::Construct<Scaleform::Render::DICommand_ColorTransform>   sf_allocator.h:73
namespace f4m_1422d1bb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142ee7000[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_3(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee7000;
        apArg1->m30 = apArg2->m30;
        apArg1->m38 = apArg2->m38;
        apArg1->m40 = apArg2->m40;
        apArg1->m48 = apArg2->m48;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1bb0

// @f4 0x1422d1c00
// Scaleform::Construct<Scaleform::Render::DICommand_Compare>   sf_allocator.h:73
namespace f4m_1422d1c10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee70c0[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_4(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee70c0;
        if (apArg2->m30 != 0)
        {
            apArg2->m30->vf1();
        }
        apArg1->m30 = apArg2->m30;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1c10

// @f4 0x1422d1c60
// Scaleform::Construct<Scaleform::Render::DICommand_CopyChannel>   sf_allocator.h:73
namespace f4m_1422d1c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee6e70[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_5(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee6e70;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1c70

// @f4 0x1422d1cb0
// Scaleform::Construct<Scaleform::Render::DICommand_CopyPixels>   sf_allocator.h:73
namespace f4m_1422d1cc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee6f30[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_6(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee6f30;
        if (apArg2->m30 != 0)
        {
            apArg2->m30->vf1();
        }
        apArg1->m30 = apArg2->m30;
        int value = apArg2->m3c;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = value;
        apArg1->m40 = apArg2->m40;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1cc0

// @f4 0x1422d1d20
// Scaleform::Construct<Scaleform::Render::DICommand_CreateTexture>   sf_allocator.h:73
namespace f4m_1422d1d30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6b70[];

void* Scaleform_Construct_7(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee6b70;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1d30

// @f4 0x1422d1da0
// Scaleform::Construct<Scaleform::Render::DICommand_FloodFill>   sf_allocator.h:73
namespace f4m_1422d1db0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7210[];

void* Scaleform_Construct_8(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee7210;
        int value = apArg2->m14;
        apArg1->m10 = apArg2->m10;
        apArg1->m14 = value;
        apArg1->m18 = apArg2->m18;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1db0

// @f4 0x1422d1e20
// Scaleform::Construct<Scaleform::Render::DICommand_GetPixel32>   sf_allocator.h:73
namespace f4m_1422d1e30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7350[];

void* Scaleform_Construct_9(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee7350;
        apArg1->m10 = apArg2->m10;
        apArg1->m14 = apArg2->m14;
        apArg1->m18 = apArg2->m18;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1e30

// @f4 0x1422d1ec0
// Scaleform::Construct<Scaleform::Render::DICommand_Merge>   sf_allocator.h:73
namespace f4m_1422d1ed0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char DAT_142ee75e0[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_10(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee75e0;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = apArg2->m3c;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1ed0

// @f4 0x1422d1f60
// Scaleform::Construct<Scaleform::Render::DICommand_Scroll>   sf_allocator.h:73
namespace f4m_1422d1f70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee7a80[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_11(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee7a80;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1f70

// @f4 0x1422d1fd0
// Scaleform::Construct<Scaleform::Render::DICommand_Threshold>   sf_allocator.h:73
namespace f4m_1422d1fe0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ee7b40[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Scaleform_Construct_12(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        Render_DICommand_SourceRect_ctor(apArg1, apArg2);
        apArg1->m0 = DAT_142ee7b40;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = apArg2->m3c;
        apArg1->m40 = apArg2->m40;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1fe0

// @f4 0x1422d2060
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_ApplyFilter>   render_drawableimage.cpp:605
namespace f4m_1422d2070 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_18(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_18(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2070

// @f4 0x1422d20d0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Clear>   render_drawableimage.cpp:605
namespace f4m_1422d20e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_2(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d20e0

// @f4 0x1422d2140
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_ColorTransform>   render_drawableimage.cpp:605
namespace f4m_1422d2150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_NTS_3(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_3(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_NTS_3(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2150

// @f4 0x1422d21b0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Compare>   render_drawableimage.cpp:605
namespace f4m_1422d21c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_19(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_4(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_19(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d21c0

// @f4 0x1422d2220
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_CopyChannel>   render_drawableimage.cpp:605
namespace f4m_1422d2230 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee6e70[];
void Render_DICommand_SourceRect_ctor(Object5*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
Object5* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_5(Object* apArg1, Object6* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        Object5* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x38, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_SourceRect_ctor(result2, apArg2);
            result2->m0 = DAT_142ee6e70;
            result2->m30 = apArg2->m30;
            result2->m34 = apArg2->m34;
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2230

// @f4 0x1422d22d0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_CopyPixels>   render_drawableimage.cpp:605
namespace f4m_1422d22e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_NTS_22(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_6(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_NTS_22(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d22e0

// @f4 0x1422d2340
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_CreateTexture>   render_drawableimage.cpp:605
namespace f4m_1422d2350 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_3(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_7(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_3(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2350

// @f4 0x1422d23b0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Draw>   render_drawableimage.cpp:605
namespace f4m_1422d23c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_Draw_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_8(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_Draw_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d23c0

// @f4 0x1422d2440
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_FillRect>   render_drawableimage.cpp:605
namespace f4m_1422d2450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_FillRect_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_9(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_FillRect_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2450

// @f4 0x1422d24d0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_FloodFill>   render_drawableimage.cpp:605
namespace f4m_1422d24e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_NTS_7(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_10(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_NTS_7(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d24e0

// @f4 0x1422d2540
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_GetColorBoundsRect>   render_drawableimage.cpp:605
namespace f4m_1422d2550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_GetColorBoundsRect_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_11(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_GetColorBoundsRect_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2550

// @f4 0x1422d25d0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_GetPixel32>   render_drawableimage.cpp:605
namespace f4m_1422d25e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_NTS_9(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_12(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_NTS_9(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d25e0

// @f4 0x1422d2640
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_GetPixels>   render_drawableimage.cpp:605
namespace f4m_1422d2650 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_GetPixels_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_13(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_GetPixels_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2650

// @f4 0x1422d26d0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Histogram>   render_drawableimage.cpp:605
namespace f4m_1422d26e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_Histogram_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_14(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_Histogram_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d26e0

// @f4 0x1422d2760
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_HitTest>   render_drawableimage.cpp:605
namespace f4m_1422d2770 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_HitTest_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_15(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x48, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_HitTest_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2770

// @f4 0x1422d27f0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Merge>   render_drawableimage.cpp:605
namespace f4m_1422d2800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_10(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_16(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_10(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2800

// @f4 0x1422d2860
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Noise>   render_drawableimage.cpp:605
namespace f4m_1422d2870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_Noise_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_17(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_Noise_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2870

// @f4 0x1422d28f0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_PaletteMap>   render_drawableimage.cpp:605
namespace f4m_1422d2900 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_PaletteMap_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_18(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x40, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_PaletteMap_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2900

// @f4 0x1422d2980
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_PerlinNoise>   render_drawableimage.cpp:605
namespace f4m_1422d2990 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_PerlinNoise_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_19(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0xb0, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_PerlinNoise_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2990

// @f4 0x1422d2a10
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_PixelDissolve>   render_drawableimage.cpp:605
namespace f4m_1422d2a20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_PixelDissolve_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_20(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x48, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_PixelDissolve_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2a20

// @f4 0x1422d2aa0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Scroll>   render_drawableimage.cpp:605
namespace f4m_1422d2ab0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee7a80[];
void Render_DICommand_SourceRect_ctor(Object5*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
Object5* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_21(Object* apArg1, Object6* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        Object5* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x38, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_SourceRect_ctor(result2, apArg2);
            result2->m0 = DAT_142ee7a80;
            result2->m30 = apArg2->m30;
            result2->m34 = apArg2->m34;
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2ab0

// @f4 0x1422d2b50
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_SetPixel32>   render_drawableimage.cpp:605
namespace f4m_1422d2b60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_SetPixel32_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_22(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x20, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_SetPixel32_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2b60

// @f4 0x1422d2be0
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_SetPixels>   render_drawableimage.cpp:605
namespace f4m_1422d2bf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommand_SetPixels_ctor(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);
void* Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void Render_DrawableImage_addCommand_23(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = Render_DICommandQueue_allocCommandFromPage(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            Render_DICommand_SetPixels_ctor(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2bf0

// @f4 0x1422d2c70
// Scaleform::Render::DrawableImage::addCommand<Scaleform::Render::DICommand_Threshold>   render_drawableimage.cpp:605
namespace f4m_1422d2c80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Render_DICommandQueue_AddCommand_NTS_21(void*, void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Render_DICommand_ExecuteSWOnAddCommand(void*, Object*);

void Render_DrawableImage_addCommand_24(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((Render_DICommand_ExecuteSWOnAddCommand(apArg2, apArg1)) == 0)
    {
        Render_DICommandQueue_AddCommand_NTS_21(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            Render_DICommandQueue_ExecuteCommandsAndWait(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2c80

// @f4 0x1422d2d60
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>
namespace f4m_1422d2d70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6bc0[];

void* Render_DICommandImpl_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6bc0;
    return apArg1;
}
}   // namespace f4m_1422d2d70

// @f4 0x1422d2db0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d2dc0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6bc0[];

uint64_t * Render_DICommandImpl_ctor_2(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6bc0);
  return argument1;
}
}   // namespace f4m_1422d2dc0

// @f4 0x1422d2e00
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_CreateTexture,Scaleform::Render::DICommand>
namespace f4m_1422d2e10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6b20[];

void* Render_DICommandImpl_ctor_3(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6b20;
    return apArg1;
}
}   // namespace f4m_1422d2e10

// @f4 0x1422d2e50
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_CreateTexture,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d2e60 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6b20[];

uint64_t * Render_DICommandImpl_ctor_4(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6b20);
  return argument1;
}
}   // namespace f4m_1422d2e60

// @f4 0x1422d2ea0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Draw,Scaleform::Render::DICommand>
namespace f4m_1422d2eb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6d70[];

void* Render_DICommandImpl_ctor_5(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6d70;
    return apArg1;
}
}   // namespace f4m_1422d2eb0

// @f4 0x1422d2ef0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Draw,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d2f00 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6d70[];

uint64_t * Render_DICommandImpl_ctor_6(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6d70);
  return argument1;
}
}   // namespace f4m_1422d2f00

// @f4 0x1422d2f40
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_FillRect,Scaleform::Render::DICommand>
namespace f4m_1422d2f50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7120[];

void* Render_DICommandImpl_ctor_7(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7120;
    return apArg1;
}
}   // namespace f4m_1422d2f50

// @f4 0x1422d2f90
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_FillRect,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d2fa0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7120[];

uint64_t * Render_DICommandImpl_ctor_8(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7120);
  return argument1;
}
}   // namespace f4m_1422d2fa0

// @f4 0x1422d2fe0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>
namespace f4m_1422d2ff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee71c0[];

void* Render_DICommandImpl_ctor_9(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee71c0;
    return apArg1;
}
}   // namespace f4m_1422d2ff0

// @f4 0x1422d3030
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3040 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee71c0[];

uint64_t * Render_DICommandImpl_ctor_10(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee71c0);
  return argument1;
}
}   // namespace f4m_1422d3040

// @f4 0x1422d3080
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect,Scaleform::Render::DIComma
namespace f4m_1422d3090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7260[];

void* Render_DICommandImpl_ctor_11(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7260;
    return apArg1;
}
}   // namespace f4m_1422d3090

// @f4 0x1422d30d0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect,Scaleform::Render::DIComma   render_drawableimage_queue.h:181
namespace f4m_1422d30e0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7260[];

uint64_t * Render_DICommandImpl_ctor_12(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7260);
  return argument1;
}
}   // namespace f4m_1422d30e0

// @f4 0x1422d3120
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_GetPixel32,Scaleform::Render::DICommand>
namespace f4m_1422d3130 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7300[];

void* Render_DICommandImpl_ctor_13(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7300;
    return apArg1;
}
}   // namespace f4m_1422d3130

// @f4 0x1422d3170
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_GetPixel32,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3180 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7300[];

uint64_t * Render_DICommandImpl_ctor_14(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7300);
  return argument1;
}
}   // namespace f4m_1422d3180

// @f4 0x1422d31c0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_GetPixels,Scaleform::Render::DICommand>
namespace f4m_1422d31d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee73a0[];

void* Render_DICommandImpl_ctor_15(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee73a0;
    return apArg1;
}
}   // namespace f4m_1422d31d0

// @f4 0x1422d3210
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_GetPixels,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3220 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee73a0[];

uint64_t * Render_DICommandImpl_ctor_16(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee73a0);
  return argument1;
}
}   // namespace f4m_1422d3220

// @f4 0x1422d3260
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Histogram,Scaleform::Render::DICommand>
namespace f4m_1422d3270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7440[];

void* Render_DICommandImpl_ctor_17(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7440;
    return apArg1;
}
}   // namespace f4m_1422d3270

// @f4 0x1422d32b0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Histogram,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d32c0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7440[];

uint64_t * Render_DICommandImpl_ctor_18(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7440);
  return argument1;
}
}   // namespace f4m_1422d32c0

// @f4 0x1422d3300
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_HitTest,Scaleform::Render::DICommand>
namespace f4m_1422d3310 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee74e0[];

void* Render_DICommandImpl_ctor_19(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee74e0;
    return apArg1;
}
}   // namespace f4m_1422d3310

// @f4 0x1422d3350
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_HitTest,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3360 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee74e0[];

uint64_t * Render_DICommandImpl_ctor_20(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee74e0);
  return argument1;
}
}   // namespace f4m_1422d3360

// @f4 0x1422d33a0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Noise,Scaleform::Render::DICommand>
namespace f4m_1422d33b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7640[];

void* Render_DICommandImpl_ctor_21(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7640;
    return apArg1;
}
}   // namespace f4m_1422d33b0

// @f4 0x1422d33f0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Noise,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3400 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7640[];

uint64_t * Render_DICommandImpl_ctor_22(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7640);
  return argument1;
}
}   // namespace f4m_1422d3400

// @f4 0x1422d3440
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>
namespace f4m_1422d3450 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee77a0[];

void* Render_DICommandImpl_ctor_23(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee77a0;
    return apArg1;
}
}   // namespace f4m_1422d3450

// @f4 0x1422d3490
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d34a0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee77a0[];

uint64_t * Render_DICommandImpl_ctor_24(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee77a0);
  return argument1;
}
}   // namespace f4m_1422d34a0

// @f4 0x1422d34e0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve,Scaleform::Render::DICommand>
namespace f4m_1422d34f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7840[];

void* Render_DICommandImpl_ctor_25(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7840;
    return apArg1;
}
}   // namespace f4m_1422d34f0

// @f4 0x1422d3530
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3540 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7840[];

uint64_t * Render_DICommandImpl_ctor_26(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7840);
  return argument1;
}
}   // namespace f4m_1422d3540

// @f4 0x1422d3580
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>
namespace f4m_1422d3590 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee78e0[];

void* Render_DICommandImpl_ctor_27(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee78e0;
    return apArg1;
}
}   // namespace f4m_1422d3590

// @f4 0x1422d35d0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d35e0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee78e0[];

uint64_t * Render_DICommandImpl_ctor_28(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee78e0);
  return argument1;
}
}   // namespace f4m_1422d35e0

// @f4 0x1422d3620
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_SetPixels,Scaleform::Render::DICommand>
namespace f4m_1422d3630 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7980[];

void* Render_DICommandImpl_ctor_29(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7980;
    return apArg1;
}
}   // namespace f4m_1422d3630

// @f4 0x1422d3670
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_SetPixels,Scaleform::Render::DICommand>   render_drawableimage_queue.h:181
namespace f4m_1422d3680 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7980[];

uint64_t * Render_DICommandImpl_ctor_30(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7980);
  return argument1;
}
}   // namespace f4m_1422d3680

// @f4 0x1422d36c0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>
namespace f4m_1422d36d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6cb0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee6cb0;
    return apArg1;
}
}   // namespace f4m_1422d36d0

// @f4 0x1422d36f0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>   render_drawableimage_queue.h:469
namespace f4m_1422d3700 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_ApplyFilter>'s vtable (no symbol either)
extern const void* const DAT_142ee6cb0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;

// src: PC_PDB_2019 0x1422d3700
template <>
DICommand_SourceRectImpl<DICommand_ApplyFilter>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6cb0;
}
}
}
}   // namespace f4m_1422d3700

// @f4 0x1422d3720
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>
namespace f4m_1422d3730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6fa0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_2(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee6fa0;
    return apArg1;
}
}   // namespace f4m_1422d3730

// @f4 0x1422d3750
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>   render_drawableimage_queue.h:469
namespace f4m_1422d3760 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_ColorTransform>'s vtable (no symbol either)
extern const void* const DAT_142ee6fa0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d3760
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6fa0;
}
}
}
}   // namespace f4m_1422d3760

// @f4 0x1422d3780
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>
namespace f4m_1422d3790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7060[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_3(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee7060;
    return apArg1;
}
}   // namespace f4m_1422d3790

// @f4 0x1422d37b0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>   render_drawableimage_queue.h:469
namespace f4m_1422d37c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_Compare>'s vtable (no symbol either)
extern const void* const DAT_142ee7060[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;

// src: PC_PDB_2019 0x1422d37c0
template <>
DICommand_SourceRectImpl<DICommand_Compare>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee7060;
}
}
}
}   // namespace f4m_1422d37c0

// @f4 0x1422d37e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>
namespace f4m_1422d37f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6e10[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_4(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee6e10;
    return apArg1;
}
}   // namespace f4m_1422d37f0

// @f4 0x1422d3810
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>   render_drawableimage_queue.h:469
namespace f4m_1422d3820 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_CopyChannel>'s vtable (no symbol either)
extern const void* const DAT_142ee6e10[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d3820
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6e10;
}
}
}
}   // namespace f4m_1422d3820

// @f4 0x1422d3840
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>
namespace f4m_1422d3850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6ed0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_5(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee6ed0;
    return apArg1;
}
}   // namespace f4m_1422d3850

// @f4 0x1422d3870
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>   render_drawableimage_queue.h:469
namespace f4m_1422d3880 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_CopyPixels>'s vtable (no symbol either)
extern const void* const DAT_142ee6ed0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;

// src: PC_PDB_2019 0x1422d3880
template <>
DICommand_SourceRectImpl<DICommand_CopyPixels>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6ed0;
}
}
}
}   // namespace f4m_1422d3880

// @f4 0x1422d38a0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>
namespace f4m_1422d38b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7580[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_6(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee7580;
    return apArg1;
}
}   // namespace f4m_1422d38b0

// @f4 0x1422d38d0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>   render_drawableimage_queue.h:469
namespace f4m_1422d38e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7580[];
void Render_DICommand_SourceRect_ctor_2(void*, void*, void*, void*, void*);

void* Render_DICommand_SourceRectImpl_ctor_7(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    Render_DICommand_SourceRect_ctor_2(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142ee7580;
    return apArg1;
}
}   // namespace f4m_1422d38e0

// @f4 0x1422d3900
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>
namespace f4m_1422d3910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee76e0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_8(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee76e0;
    return apArg1;
}
}   // namespace f4m_1422d3910

// @f4 0x1422d3930
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>   render_drawableimage_queue.h:469
namespace f4m_1422d3940 {
// src: PC_PDB_2019 0x1422d3940

namespace Scaleform
{
namespace Render
{

class DrawableImage
{
};

template <typename T>
class Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Point
{
    T x;
    T y;
};

class DICommand_SourceRect
{
public:
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

extern void* DAT_142ee76e0;

template <typename T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

template <typename T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    *reinterpret_cast<void**>(this) = &DAT_142ee76e0;
}

template class DICommand_SourceRectImpl<int>;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d3940

// @f4 0x1422d3960
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>
namespace f4m_1422d3970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7a20[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_9(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee7a20;
    return apArg1;
}
}   // namespace f4m_1422d3970

// @f4 0x1422d3990
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>   render_drawableimage_queue.h:469
namespace f4m_1422d39a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_Scroll>'s vtable (no symbol either)
extern const void* const DAT_142ee7a20[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d39a0
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee7a20;
}
}
}
}   // namespace f4m_1422d39a0

// @f4 0x1422d39c0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>
namespace f4m_1422d39d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7ae0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_10(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee7ae0;
    return apArg1;
}
}   // namespace f4m_1422d39d0

// @f4 0x1422d39f0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>   render_drawableimage_queue.h:469
namespace f4m_1422d3a00 {
// src: PC_PDB_2019 0x1422d3a00

namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

class DrawableImage {};

template<class T> class Point {
public:
    T x;
    T y;
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
};

template<class T> class Rect : public RectData<T> {};

class DICommand_SourceRect {
public:
    void* vptr;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

extern void* DAT_142ee7ae0;

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect {
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

template<class T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    this->vptr = &DAT_142ee7ae0;
}

template class DICommand_SourceRectImpl<DICommand_Threshold>;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d3a00

// @f4 0x1422d3a40
// Scaleform::Ptr<Scaleform::Render::DICommandQueue>::Ptr<Scaleform::Render::DICommandQueue>   sf_refcount.h:397
namespace f4m_1422d3a50 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422d3a50

// @f4 0x1422d3aa0
// Scaleform::Ptr<Scaleform::Render::DrawableImage>::Ptr<Scaleform::Render::DrawableImage>   sf_refcount.h:402
namespace f4m_1422d3ab0 {
struct RefObject_1422d3ab0 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_1422d3ab0 {
    RefObject_1422d3ab0* ref;
};

struct Holder_1422d3ab0 {
    RefObject_1422d3ab0* ref;
};

Holder_1422d3ab0* Scaleform_Ptr_ctor_3(Holder_1422d3ab0* holder, Source_1422d3ab0* source)
{
    RefObject_1422d3ab0* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_1422d3ab0

// @f4 0x1422d3ae0
// Scaleform::Ptr<Scaleform::Render::DrawableImage>::Ptr<Scaleform::Render::DrawableImage>   sf_refcount.h:397
namespace f4m_1422d3af0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor_4(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1422d3af0

// @f4 0x1422d3b50
// Scaleform::Ptr<Scaleform::Render::Filter>::Ptr<Scaleform::Render::Filter>   sf_refcount.h:402
namespace f4m_1422d3b60 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_5(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422d3b60

// @f4 0x1422d3b90
// Scaleform::Ptr<Scaleform::Render::Filter>::Ptr<Scaleform::Render::Filter>   sf_refcount.h:397
namespace f4m_1422d3ba0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_6(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422d3ba0

// @f4 0x1422d3bd0
// Scaleform::Ptr<Scaleform::Render::ImageBase>::Ptr<Scaleform::Render::ImageBase>   sf_refcount.h:397
namespace f4m_1422d3be0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor_7(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1422d3be0

// @f4 0x1422d3cf0
// Scaleform::Render::DICommand::DICommand
namespace f4m_1422d3d00 {
extern uint8_t DAT_142ee6ad0;

struct RefCounted_1422d3d00
{
    virtual void unk00();
    virtual void unk08();
};

struct Source_1422d3d00
{
    uint64_t unk00;
    RefCounted_1422d3d00* object;
};

struct Target_1422d3d00
{
    void* vtable;
    RefCounted_1422d3d00* object;
};

Target_1422d3d00* Render_DICommand_ctor(Target_1422d3d00* self, Source_1422d3d00* source)
{
    self->vtable = &DAT_142ee6ad0;

    RefCounted_1422d3d00* object = source->object;
    if (object != 0)
        object->unk08();

    self->object = source->object;
    return self;
}
}   // namespace f4m_1422d3d00

// @f4 0x1422d3d30
// Scaleform::Render::DICommand::DICommand   render_drawableimage_queue.h:135
namespace f4m_1422d3d40 {
struct RefCounted_1422d3d40
{
    virtual void unk00();
    virtual void unk08();
};

struct Holder_1422d3d40
{
    void* vtable;                 
    RefCounted_1422d3d40* object; 
};

extern uint8_t DAT_142ee6ad0;

Holder_1422d3d40* Render_DICommand_ctor_2(Holder_1422d3d40* self, RefCounted_1422d3d40* object)
{
    self->vtable = &DAT_142ee6ad0;

    if (object != 0)
        object->unk08();

    self->object = object;
    return self;
}
}   // namespace f4m_1422d3d40

// @f4 0x1422d3d80
// Scaleform::Render::DICommand_ApplyFilter::DICommand_ApplyFilter
namespace f4m_1422d3d90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee6d10[];
void Scaleform_RefCountImpl_AddRef(void*);
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_ApplyFilter_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee6d10;
    if (apArg2->m30 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m30);
    }
    apArg1->m30 = apArg2->m30;
    return apArg1;
}
}   // namespace f4m_1422d3d90

// @f4 0x1422d3dd0
// Scaleform::Render::DICommand_ApplyFilter::DICommand_ApplyFilter   render_drawableimage_queue.h:511
namespace f4m_1422d3de0 {
extern uint8_t DAT_142ee6d10;

void Render_DICommand_SourceRect_ctor_2(void* self, void* arg2, void* arg3, void* arg4, void* arg5);
void Scaleform_RefCountImpl_AddRef(void* object);

struct Object_1422d3de0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
};

Object_1422d3de0* Render_DICommand_ApplyFilter_ctor_2(Object_1422d3de0* self, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    Render_DICommand_SourceRect_ctor_2(self, arg2, arg3, arg4, arg5);
    self->unk00 = &DAT_142ee6d10;
    if (arg6 != 0)
        Scaleform_RefCountImpl_AddRef(arg6);
    self->unk30 = arg6;
    return self;
}
}   // namespace f4m_1422d3de0

// @f4 0x1422d3e20
// Scaleform::Render::DICommand_Clear::DICommand_Clear
namespace f4m_1422d3e30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c10[];

void* Render_DICommand_Clear_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6c10;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1422d3e30

// @f4 0x1422d3e70
// Scaleform::Render::DICommand_Clear::DICommand_Clear   render_drawableimage_queue.h:421
namespace f4m_1422d3e80 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6c10[];

uint64_t * Render_DICommand_Clear_ctor_2(uint64_t *argument1,int64_t *argument2,uint32_t *argument3)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6c10);
  *(uint32_t *)(argument1 + 2) = *argument3;
  return argument1;
}
}   // namespace f4m_1422d3e80

// @f4 0x1422d3ed0
// Scaleform::Render::DICommand_ColorTransform::DICommand_ColorTransform
namespace f4m_1422d3ee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142ee7000[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_ColorTransform_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee7000;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace f4m_1422d3ee0

// @f4 0x1422d3f20
// Scaleform::Render::DICommand_ColorTransform::DICommand_ColorTransform   render_drawableimage_queue.h:626
namespace f4m_1422d3f30 {
typedef void (*Callback)(__int64);
extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c60[];
extern unsigned char DAT_142ee7000[];

__int64 Render_DICommand_ColorTransform_ctor_2(__int64 obj, __int64 obj2, __int64 obj3, __int64 obj4)
{
    unsigned int value = *(int*)obj3;
    unsigned int value2 = *(int*)((char*)obj3 + 4);
    *(__int64*)obj = (__int64)DAT_142ee6ad0;
    if (obj2 != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2);
    }
    *(__int64*)((char*)obj + 8) = obj2;
    *(__int64*)obj = (__int64)DAT_142ee6c60;
    if (obj2 != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2);
    }
    *(__int64*)((char*)obj + 0x10) = obj2;
    unsigned int value3 = *(int*)obj3;
    unsigned int value4 = *(int*)((char*)obj3 + 0xc);
    unsigned int value5 = *(int*)((char*)obj3 + 8);
    unsigned int value6 = *(int*)((char*)obj3 + 4);
    *(int*)((char*)obj + 0x18) = value3;
    *(int*)((char*)obj + 0x1c) = value6;
    *(int*)((char*)obj + 0x20) = value5;
    *(int*)((char*)obj + 0x24) = value4;
    *(int*)((char*)obj + 0x28) = value;
    *(int*)((char*)obj + 0x2c) = value2;
    *(__int64*)obj = (__int64)DAT_142ee7000;
    _mm_storeu_ps((float*)((char*)obj + 0x30), *(__m128*)obj4);
    _mm_storeu_ps((float*)((char*)obj + 0x40), *(__m128*)((char*)obj4 + 0x10));
    return obj;
}
}   // namespace f4m_1422d3f30

// @f4 0x1422d3fe0
// Scaleform::Render::DICommand_Compare::DICommand_Compare
namespace f4m_1422d3ff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee70c0[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_Compare_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee70c0;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->vf1();
    }
    apArg1->m30 = apArg2->m30;
    return apArg1;
}
}   // namespace f4m_1422d3ff0

// @f4 0x1422d4030
// Scaleform::Render::DICommand_Compare::DICommand_Compare   render_drawableimage_queue.h:642
namespace f4m_1422d4040 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object2
{
    int m0;
    int m4;
};

struct Object
{
    virtual void vf0();
    virtual void vf1() throw();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual Object2* vf5(Object2*, Object4*, Object5*) throw();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1() throw();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1() throw();
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c60[];
extern unsigned char DAT_142ee70c0[];

struct Object3
{
    void* volatile m0;
    void* volatile m8;
    void* volatile m10;
    void* volatile m18;
    volatile int m20;
    volatile int m24;
    void* volatile m28;
    void* volatile m30;

    Object3* Render_DICommand_Compare_ctor_2(Object* apArg2, Object4* apArg3, Object5* apArg4);
};

static __forceinline Object4* addref4(Object4* p)
{
    if (p != 0)
    {
        p->vf1();
    }
    return p;
}

Object3* Object3::Render_DICommand_Compare_ctor_2(Object* apArg2, Object4* apArg3, Object5* apArg4)
{
    Object2 tmp;
    Object2* result = apArg2->vf5(&tmp, apArg3, apArg4);
    int value2 = result->m0;
    int value3 = result->m4;
    this->m0 = DAT_142ee6ad0;
    apArg2->vf1();
    this->m8 = apArg2;
    this->m0 = DAT_142ee6c60;
    this->m10 = addref4(apArg3);
    this->m20 = value2;
    this->m18 = 0;
    this->m24 = value3;
    this->m28 = 0;
    this->m0 = DAT_142ee70c0;
    if (apArg4 != 0)
    {
        apArg4->vf1();
    }
    this->m30 = apArg4;
    return this;
}
}   // namespace f4m_1422d4040

// @f4 0x1422d40f0
// Scaleform::Render::DICommand_CopyChannel::DICommand_CopyChannel
namespace f4m_1422d4100 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee6e70[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_CopyChannel_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee6e70;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace f4m_1422d4100

// @f4 0x1422d4130
// Scaleform::Render::DICommand_CopyChannel::DICommand_CopyChannel   render_drawableimage_queue.h:561
namespace f4m_1422d4140 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_CopyChannel's vtable (no symbol either)
extern const void* const DAT_142ee6e70[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
public:
    enum ChannelBits
    {
        Channel_Red = 1,
        Channel_Green = 2,
        Channel_Blue = 4,
        Channel_Alpha = 8
    };
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
        : DICommand_SourceRect(image, source, sr, dp)
    {
    }
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
    DICommand_CopyChannel(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp, DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel);
    DrawableImage::ChannelBits SourceChannel;
    DrawableImage::ChannelBits DestChannel;
};

// src: PC_PDB_2019 0x1422d4140
DICommand_CopyChannel::DICommand_CopyChannel(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp, DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel)
    : DICommand_SourceRectImpl<DICommand_CopyChannel>(image, source, sr, dp)
{
    vtable = DAT_142ee6e70;
    SourceChannel = sourceChannel;
    DestChannel = destChannel;
}
}
}
}   // namespace f4m_1422d4140

// @f4 0x1422d4170
// Scaleform::Render::DICommand_CopyPixels::DICommand_CopyPixels
namespace f4m_1422d4180 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee6f30[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_CopyPixels_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee6f30;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->vf1();
    }
    apArg1->m30 = apArg2->m30;
    int value = apArg2->m3c;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = value;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace f4m_1422d4180

// @f4 0x1422d41d0
// Scaleform::Render::DICommand_CopyPixels::DICommand_CopyPixels   render_drawableimage_queue.h:590
namespace f4m_1422d41e0 {
extern const void* const DAT_142ee6f30[];

namespace Scaleform {

template <class T>
class Ptr
{
public:
    explicit Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

private:
    T* pObject;
};

namespace Render {

class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

template <class T>
class Point
{
public:
    Point(T xValue, T yValue) : x(xValue), y(yValue) {}
    Point(const Point& other) : x(other.x), y(other.y) {}
    T x;
    T y;
};

template <class T>
class RectData
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T>
{
};

struct DICommand_SourceRect
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint);

    const void* const* commandOperations;
    DrawableImage* pImage;
    DrawableImage* pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint)
        : DICommand_SourceRect(image, source, sourceRect, destPoint)
    {
        commandOperations = DAT_142ee6f30;
    }
};

struct DICommand_CopyPixels : DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint,
        DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha);

    Ptr<DrawableImage> pAlphaSource;
    Point<long> AlphaPoint;
    bool MergeAlpha;
};

// src: PC_PDB_2019 0x1422d41e0
DICommand_CopyPixels::DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
    const Rect<long>& sourceRect, const Point<long>& destPoint,
    DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha)
    : DICommand_SourceRectImpl<DICommand_CopyPixels>(image, source, sourceRect, destPoint),
      pAlphaSource(alphaSource), AlphaPoint(alphaPoint ? *alphaPoint : Point<long>(0, 0)),
      MergeAlpha(mergeAlpha)
{
}

}
}
}   // namespace f4m_1422d41e0

// @f4 0x1422d4260
// Scaleform::Render::DICommand_CreateTexture::DICommand_CreateTexture
namespace f4m_1422d4270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6b70[];

void* Render_DICommand_CreateTexture_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6b70;
    return apArg1;
}
}   // namespace f4m_1422d4270

// @f4 0x1422d42b0
// Scaleform::Render::DICommand_CreateTexture::DICommand_CreateTexture   render_drawableimage_queue.h:404
namespace f4m_1422d42c0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6b70[];

uint64_t * Render_DICommand_CreateTexture_ctor_2(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6b70);
  return argument1;
}
}   // namespace f4m_1422d42c0

// @f4 0x1422d4380
// Scaleform::Render::DICommand_Draw::DICommand_Draw   render_drawableimage_queue.h:532
namespace f4m_1422d4390 {
// Render::DICommandImpl<DICommand_Draw, DICommand> vftable
extern const void* const DAT_142ee6dc0[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        class TreeRoot;

        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_Draw, DICommand> vftable (DAT_142ee6dc0) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_Draw : public DICommandImpl<DICommand_Draw, DICommand>
        {
            DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<long>* clipRect);

            TreeRoot* pRoot;
            Rect<long> ClipRect;
            bool HasClipRect;
        };

        // src: PC_PDB_2019 0x1422d4390
        DICommand_Draw::DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<long>* clipRect)
            : DICommandImpl<DICommand_Draw, DICommand>(image), pRoot((*reinterpret_cast<const void* const**>(this) = DAT_142ee6dc0, root)), HasClipRect(clipRect != 0)
        {
            if (clipRect)
                ClipRect.SetRect(clipRect->x1, clipRect->y1, clipRect->x2, clipRect->y2);
        }
    }
}
}   // namespace f4m_1422d4390

// @f4 0x1422d4420
// Scaleform::Render::DICommand_FillRect::DICommand_FillRect
namespace f4m_1422d4430 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7170[];

void* Render_DICommand_FillRect_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7170;
    int value = apArg2->m1c;
    int value2 = apArg2->m18;
    int value3 = apArg2->m14;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = value3;
    apArg1->m18 = value2;
    apArg1->m1c = value;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1422d4430

// @f4 0x1422d4490
// Scaleform::Render::DICommand_FillRect::DICommand_FillRect   render_drawableimage_queue.h:665
namespace f4m_1422d44a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7170[];

void* Render_DICommand_FillRect_ctor_2(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142ee7170;
    int value = apArg3->mc;
    int value2 = apArg3->m8;
    int value3 = apArg3->m4;
    apArg1->m10 = apArg3->m0;
    apArg1->m14 = value3;
    apArg1->m18 = value2;
    apArg1->m1c = value;
    apArg1->m20 = apArg4->m0;
    return apArg1;
}
}   // namespace f4m_1422d44a0

// @f4 0x1422d4510
// Scaleform::Render::DICommand_FloodFill::DICommand_FloodFill
namespace f4m_1422d4520 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7210[];

void* Render_DICommand_FloodFill_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7210;
    int value = apArg2->m14;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = value;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_1422d4520

// @f4 0x1422d4570
// Scaleform::Render::DICommand_FloodFill::DICommand_FloodFill   render_drawableimage_queue.h:684
namespace f4m_1422d4580 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7210[];

void* Render_DICommand_FloodFill_ctor_2(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142ee7210;
    int value = apArg3->m4;
    apArg1->m10 = apArg3->m0;
    apArg1->m14 = value;
    apArg1->m18 = apArg4->m0;
    return apArg1;
}
}   // namespace f4m_1422d4580

// @f4 0x1422d45f0
// Scaleform::Render::DICommand_GetColorBoundsRect::DICommand_GetColorBoundsRect
namespace f4m_1422d4600 {
struct UnknownBase
{
    virtual void unknown000();
    virtual void unknown008();
};

struct Source
{
    uint8_t unknown000[8];
    UnknownBase* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019[7];
    void* unknown020;
};

struct Target
{
    unsigned char* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019[7];
    void* unknown020;
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee72b0[];

Target* Render_DICommand_GetColorBoundsRect_ctor(Target* object, const Source& source)
{
    object->unknown000 = DAT_142ee6ad0;
    UnknownBase* base = source.unknown008;
    if (base != NULL)
    {
        base->unknown008();
    }
    object->unknown008 = source.unknown008;
    object->unknown000 = DAT_142ee72b0;
    object->unknown010 = source.unknown010;
    object->unknown014 = source.unknown014;
    object->unknown018 = source.unknown018;
    object->unknown020 = source.unknown020;
    return object;
}
}   // namespace f4m_1422d4600

// @f4 0x1422d4660
// Scaleform::Render::DICommand_GetColorBoundsRect::DICommand_GetColorBoundsRect   render_drawableimage_queue.h:703
namespace f4m_1422d4670 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee72b0[];

uint64_t * Render_DICommand_GetColorBoundsRect_ctor_2(uint64_t *argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4, uint8_t argument5,uint64_t argument6)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *(uint32_t *)(argument1 + 2) = argument3;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee72b0);
  *(uint32_t *)((int64_t)argument1 + 0x14) = argument4;
  *(uint8_t *)(argument1 + 3) = argument5;
  argument1[4] = argument6;
  if ((char)argument2[9] == '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x13) = 0;
  }
  return argument1;
}
}   // namespace f4m_1422d4670

// @f4 0x1422d46e0
// Scaleform::Render::DICommand_GetPixel32::DICommand_GetPixel32
namespace f4m_1422d46f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7350[];

void* Render_DICommand_GetPixel32_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7350;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_1422d46f0

// @f4 0x1422d4740
// Scaleform::Render::DICommand_GetPixel32::DICommand_GetPixel32   render_drawableimage_queue.h:725
namespace f4m_1422d4750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, int, int);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7350[];

void* Render_DICommand_GetPixel32_ctor_2(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, void* apArg5)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m0 = DAT_142ee7350;
    apArg1->m18 = apArg5;
    apArg1->m14 = apArg4;
    return apArg1;
}
}   // namespace f4m_1422d4750

// @f4 0x1422d47b0
// Scaleform::Render::DICommand_GetPixels::DICommand_GetPixels
namespace f4m_1422d47c0 {
struct RefCounted {
    virtual void vf0();
    virtual void vf1();
};

struct DICommand_GetPixels {
    void* m0;
    RefCounted* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    void* m20;
    bool* m28;

    void* Render_DICommand_GetPixels_ctor(const DICommand_GetPixels& that);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee73f0[];

void* DICommand_GetPixels::Render_DICommand_GetPixels_ctor(const DICommand_GetPixels& that) {
    m0 = DAT_142ee6ad0;
    if (that.m8) {
        that.m8->vf1();
    }
    m8 = that.m8;
    m0 = DAT_142ee73f0;
    int t10 = that.m10;
    int t1c = that.m1c;
    int t18 = that.m18;
    int t14 = that.m14;
    m10 = t10;
    m14 = t14;
    m18 = t18;
    m1c = t1c;
    m20 = that.m20;
    m28 = that.m28;
    return this;
}
}   // namespace f4m_1422d47c0

// @f4 0x1422d4830
// Scaleform::Render::DICommand_GetPixels::DICommand_GetPixels   render_drawableimage_queue.h:744
namespace f4m_1422d4840 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee73f0[];

uint64_t * Render_DICommand_GetPixels_ctor_2(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee73f0);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[5] = argument5;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace f4m_1422d4840

// @f4 0x1422d48c0
// Scaleform::Render::DICommand_Histogram::DICommand_Histogram
namespace f4m_1422d48d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7490[];

void* Render_DICommand_Histogram_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7490;
    int value = apArg2->m1c;
    int value2 = apArg2->m18;
    int value3 = apArg2->m14;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = value3;
    apArg1->m18 = value2;
    apArg1->m1c = value;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1422d48d0

// @f4 0x1422d4930
// Scaleform::Render::DICommand_Histogram::DICommand_Histogram   render_drawableimage_queue.h:770
namespace f4m_1422d4940 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7490[];

uint64_t * Render_DICommand_Histogram_ctor_2(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7490);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace f4m_1422d4940

// @f4 0x1422d49b0
// Scaleform::Render::DICommand_HitTest::DICommand_HitTest
namespace f4m_1422d49c0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee7530;

uint8_t * Render_DICommand_HitTest_ctor(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee7530);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    v1 = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = v1;
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint32_t *)(self + 0x3c) = *(uint32_t *)(a1 + 0x3c);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace f4m_1422d49c0

// @f4 0x1422d4a60
// Scaleform::Render::DICommand_HitTest::DICommand_HitTest   render_drawableimage_queue.h:794
namespace f4m_1422d4a70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int32_t m18; // +0x18
    unsigned int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    uint8_t pad30[0x8];
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    void* Render_DICommand_HitTest_ctor_2(Object2* apArg2, Object4* apArg3, Object3* apArg4, int apArg5, void* apArg6);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    int m0; // +0x0
    int m4; // +0x4
};

extern unsigned char DAT_142ee6ad0[];
extern bool DAT_142ee7530[];

void* Object::Render_DICommand_HitTest_ctor_2(Object2* apArg2, Object4* apArg3, Object3* apArg4, int apArg5, void* __restrict apArg6)
{
    this->m0 = DAT_142ee6ad0;
    if (0 != apArg2)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    this->m8 = apArg2;
    this->m0 = DAT_142ee7530;
    this->m10 = 0;
    int value2;
    int value3 = apArg4->mc;
    value2 = apArg4->m4;
    int value4 = apArg4->m8;
    this->m18 = apArg4->m0;
    this->m1c = value2;
    this->m20 = value4;
    this->m24 = value3;
    int value6 = apArg3->m4;
    this->m28 = apArg3->m0;
    this->m2c = value6;
    this->m38 = apArg5;
    this->m40 = apArg6;
    this->m3c = 0;
    return this;
}
}   // namespace f4m_1422d4a70

// @f4 0x1422d4b10
// Scaleform::Render::DICommand_HitTest::DICommand_HitTest   render_drawableimage_queue.h:800
namespace f4m_1422d4b20 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7530[];

uint64_t * Render_DICommand_HitTest_ctor_3(uint64_t *argument1,int64_t *argument2,int64_t *argument3,uint32_t *argument4, uint32_t *argument5,uint32_t argument6,uint32_t argument7,uint64_t argument8)
{
  uint32_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7530);
  if (argument3 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument3 + 8)))((uint64_t)(argument3));
  }
  argument1[2] = (uint64_t)argument3;
  argument1[3] = 0;
  argument1[4] = 0;
  value1 = argument4[1];
  *(uint32_t *)(argument1 + 5) = *argument4;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = value1;
  value1 = argument5[1];
  *(uint32_t *)(argument1 + 6) = *argument5;
  *(uint32_t *)((int64_t)argument1 + 0x34) = value1;
  *(uint32_t *)(argument1 + 7) = argument6;
  *(uint32_t *)((int64_t)argument1 + 0x3c) = argument7;
  argument1[8] = argument8;
  return argument1;
}
}   // namespace f4m_1422d4b20

// @f4 0x1422d4bc0
// Scaleform::Render::DICommand_Merge::DICommand_Merge
namespace f4m_1422d4bd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char DAT_142ee75e0[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_Merge_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee75e0;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    return apArg1;
}
}   // namespace f4m_1422d4bd0

// @f4 0x1422d4c10
// Scaleform::Render::DICommand_Merge::DICommand_Merge   render_drawableimage_queue.h:833
namespace f4m_1422d4c20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char DAT_142ee75e0[];
void Render_DICommand_SourceRect_ctor_2(void*, void*, void*, void*, void*);

void* Render_DICommand_Merge_ctor_2(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8, int apArg9)
{
    Render_DICommand_SourceRect_ctor_2(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142ee75e0;
    apArg1->m30 = apArg6;
    apArg1->m34 = apArg7;
    apArg1->m38 = apArg8;
    apArg1->m3c = apArg9;
    return apArg1;
}
}   // namespace f4m_1422d4c20

// @f4 0x1422d4c60
// Scaleform::Render::DICommand_Noise::DICommand_Noise
namespace f4m_1422d4c70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7690[];

void* Render_DICommand_Noise_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7690;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1422d4c70

// @f4 0x1422d4cd0
// Scaleform::Render::DICommand_Noise::DICommand_Noise   render_drawableimage_queue.h:854
namespace f4m_1422d4ce0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7690[];

uint64_t * Render_DICommand_Noise_ctor_2(uint64_t *argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4, uint32_t argument5,uint32_t argument6,uint8_t argument7)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *(uint32_t *)(argument1 + 2) = argument3;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7690);
  *(uint32_t *)(argument1 + 3) = argument5;
  *(uint32_t *)((int64_t)argument1 + 0x14) = argument4;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = argument6;
  *(uint8_t *)(argument1 + 4) = argument7;
  return argument1;
}
}   // namespace f4m_1422d4ce0

// @f4 0x1422d4d50
// Scaleform::Render::DICommand_PaletteMap::DICommand_PaletteMap   render_drawableimage_queue.h:893
namespace f4m_1422d4d60 {
// src: PC_PDB_2019 0x1422d4d60

extern "C" char DAT_142ee7740[];

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(unsigned size, unsigned flags);
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

struct DICommand_SourceRect {
    void* vptr;                  // +0x00
    void* pImage;                // +0x08
    void* pSource;               // +0x10
    int rect[4];                 // +0x18
    int pt[2];                   // +0x28
    unsigned long* Channels;     // +0x30
    unsigned int ChannelMask;    // +0x38

    DICommand_SourceRect(DICommand_SourceRect const& other);
};

struct DICommand_PaletteMap : DICommand_SourceRect {
    DICommand_PaletteMap(DICommand_PaletteMap const& other);
};

DICommand_PaletteMap::DICommand_PaletteMap(DICommand_PaletteMap const& other)
    : DICommand_SourceRect(other)
{
    vptr = DAT_142ee7740;
    ChannelMask = other.ChannelMask;
    Channels = (unsigned long*)Scaleform_Memory_pGlobalHeap->Alloc(0x1000, 0);
    memcpy(Channels, other.Channels, 0x1000);
}

}
}
}   // namespace f4m_1422d4d60

// @f4 0x1422d4e20
// Scaleform::Render::DICommand_PaletteMap::DICommand_PaletteMap   render_drawableimage_queue.h:877
namespace f4m_1422d4e30 {
namespace Scaleform {
class MemoryHeap {
    struct Operations {
        void *beforeAlloc[10];
        void *(*Alloc)(MemoryHeap *, size_t, const void *);
    } *operations;
public:
    void *Alloc(size_t bytes) { return operations->Alloc(this, bytes, 0); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Render {
class DrawableImage;
template<class T> class Rect { T x1,y1,x2,y2; };
template<class T> class Point { T x,y; };
struct DICommand_SourceRect {
    const void *operations;
    DrawableImage *pImage, *pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage *, DrawableImage *, const Rect<long>&, const Point<long>&);
};
template<class Command> struct DICommand_SourceRectImpl : DICommand_SourceRect {
    DICommand_SourceRectImpl(DrawableImage *image, DrawableImage *source, const Rect<long>& sr, const Point<long>& dp)
        : DICommand_SourceRect(image,source,sr,dp) {}
};
extern const void *const DAT_142ee7740[];
struct DICommand_PaletteMap : DICommand_SourceRectImpl<DICommand_PaletteMap> {
    unsigned long *Channels;
    unsigned ChannelMask;
    DICommand_PaletteMap(DrawableImage *,DrawableImage *,const Rect<long>&,const Point<long>&,unsigned long **);
};
// src: PC_PDB_2019 0x1422d4e30
DICommand_PaletteMap::DICommand_PaletteMap(DrawableImage *image, DrawableImage *source, const Rect<long>& sr,
                                           const Point<long>& dp, unsigned long **channels)
    : DICommand_SourceRectImpl<DICommand_PaletteMap>(image,source,sr,dp), ChannelMask(0) {
    operations = DAT_142ee7740;
    Channels = static_cast<unsigned long *>(Scaleform_Memory_pGlobalHeap->Alloc(4096));
    memset(Channels,0,4096);
    for (unsigned i=0;i<4;++i) {
        if (channels[i]) {
            ChannelMask |= 1u << i;
            memcpy(Channels + 256*i, channels[i], 256*sizeof(unsigned long));
        }
    }
}
}
}
}   // namespace f4m_1422d4e30

// @f4 0x1422d50e0
// Scaleform::Render::DICommand_PerlinNoise::DICommand_PerlinNoise   render_drawableimage_queue.h:945
namespace f4m_1422d50f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern "C" void* DAT_142ee6ad0;
extern "C" void* DAT_142ee77f0;

void* Render_DICommand_PerlinNoise_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = &DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = &DAT_142ee77f0;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m21 = apArg2->m21;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->mac = apArg2->mac;
    if (apArg2->mac != 0)
    {
        uint64_t size = (uint64_t)apArg2->mac << 2;
        if (size > 0x80)
            size = 0x80;
        memcpy(apArg1->m2c, apArg2->m2c, size);
    }
    return apArg1;
}
}   // namespace f4m_1422d50f0

// @f4 0x1422d51a0
// Scaleform::Render::DICommand_PerlinNoise::DICommand_PerlinNoise   render_drawableimage_queue.h:935
namespace f4m_1422d51b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    unsigned char m2c; // +0x2c
    uint8_t pad2d[0x7f];
    int mac; // +0xac
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee77f0[];
void* memcpy_f(void*, void*, unsigned __int64);

void* Render_DICommand_PerlinNoise_ctor_2(Object* apArg1, Object2* apArg2, float apArg3, float apArg4, int apArg5, int apArg6, unsigned char apArg7, unsigned char apArg8, int apArg9, unsigned char apArg10, void* apArg11, int apArg12)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1();
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m0 = DAT_142ee77f0;
    apArg1->m18 = apArg5;
    apArg1->m1c = apArg6;
    apArg1->m20 = apArg7;
    apArg1->m21 = apArg8;
    apArg1->m24 = apArg9;
    apArg1->m28 = apArg10;
    apArg1->mac = ((unsigned int)apArg12 < 0x10 ? apArg12 : 0x10);
    if (apArg12 != 0)
    {
        memcpy_f(&apArg1->m2c, apArg11, ((unsigned __int64)(unsigned int)apArg12) << 2);
    }
    return apArg1;
}
}   // namespace f4m_1422d51b0

// @f4 0x1422d5280
// Scaleform::Render::DICommand_PixelDissolve::DICommand_PixelDissolve
namespace f4m_1422d5290 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee7890;

uint8_t * Render_DICommand_PixelDissolve_ctor(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee7890);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace f4m_1422d5290

// @f4 0x1422d53e0
// Scaleform::Render::DICommand_Scroll::DICommand_Scroll
namespace f4m_1422d53f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee7a80[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_Scroll_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee7a80;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace f4m_1422d53f0

// @f4 0x1422d54d0
// Scaleform::Render::DICommand_SetPixel32::DICommand_SetPixel32
namespace f4m_1422d54e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7930[];

void* Render_DICommand_SetPixel32_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7930;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1d = apArg2->m1d;
    return apArg1;
}
}   // namespace f4m_1422d54e0

// @f4 0x1422d5540
// Scaleform::Render::DICommand_SetPixel32::DICommand_SetPixel32   render_drawableimage_queue.h:1000
namespace f4m_1422d5550 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, int, int);
};

struct Object3
{
    int m0; // +0x0
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7930[];

void* Render_DICommand_SetPixel32_ctor_2(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, Object3* apArg5, unsigned char apArg6)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m0 = DAT_142ee7930;
    (&apArg1->m18)[0] = apArg5->m0;
    apArg1->m1c = apArg6;
    return apArg1;
}
}   // namespace f4m_1422d5550

// @f4 0x1422d55c0
// Scaleform::Render::DICommand_SetPixels::DICommand_SetPixels
namespace f4m_1422d55d0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee79d0;

uint8_t * Render_DICommand_SetPixels_ctor(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee79d0);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v2 = *(uint32_t *)(a1 + 0x18);
    v3 = *(uint32_t *)(a1 + 0x14);
    *(uint32_t *)(self + 0x10) = *(uint32_t *)(a1 + 0x10);
    *(uint32_t *)(self + 0x14) = v3;
    *(uint32_t *)(self + 0x18) = v2;
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint64_t *)(self + 0x20) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x28) = *(uint64_t *)(a1 + 0x28);
    return self;
}
}   // namespace f4m_1422d55d0

// @f4 0x1422d5640
// Scaleform::Render::DICommand_SetPixels::DICommand_SetPixels   render_drawableimage_queue.h:1019
namespace f4m_1422d5650 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee79d0[];

uint64_t * Render_DICommand_SetPixels_ctor_2(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee79d0);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[5] = argument5;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace f4m_1422d5650

// @f4 0x1422d56d0
// Scaleform::Render::DICommand_SourceRect::DICommand_SourceRect
namespace f4m_1422d56e0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee6c60;

uint8_t * Render_DICommand_SourceRect_ctor(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6c60);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    return self;
}
}   // namespace f4m_1422d56e0

// @f4 0x1422d5760
// Scaleform::Render::DICommand_SourceRect::DICommand_SourceRect   render_drawableimage_queue.h:443
namespace f4m_1422d5770 {
namespace Scaleform {
namespace Render {

extern void* DAT_142ee6ad0;
extern void* DAT_142ee6c60;

class DrawableImage {
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
};

template<class T> class Point {
public:
    T x;
    T y;
    Point(T px, T py) : x(px), y(py) {}
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
    RectData(T l, T t, T r, T b) : Left(l), Top(t), Right(r), Bottom(b) {}
};

template<class T> class Rect : public RectData<T> {
public:
    Rect(T l, T t, T r, T b) : RectData<T>(l, t, r, b) {}
};

class DICommandBase {
public:
    void* vptr;
    DICommandBase() : vptr(&DAT_142ee6ad0) {}
};

class DICommand : public DICommandBase {
public:
    Ptr<DrawableImage> pImage;
    DICommand(DrawableImage* image, void* vt) : pImage(image) { vptr = vt; }
};

class DICommand_SourceRect : public DICommand {
public:
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

// src: PC_PDB_2019 0x1422d5770
DICommand_SourceRect::DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand(image, &DAT_142ee6c60), pSource(source),
      SourceRect(sr.Left, sr.Top, sr.Right, sr.Bottom),
      DestPoint(dp.x, dp.y)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d5770

// @f4 0x1422d5800
// Scaleform::Render::DICommand_Threshold::DICommand_Threshold
namespace f4m_1422d5810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ee7b40[];
void Render_DICommand_SourceRect_ctor(void*, void*);

void* Render_DICommand_Threshold_ctor(Object* apArg1, Object2* apArg2)
{
    Render_DICommand_SourceRect_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ee7b40;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace f4m_1422d5810

// @f4 0x1422d5850
// Scaleform::Render::DICommand_Threshold::DICommand_Threshold   render_drawableimage_queue.h:1069
namespace f4m_1422d5860 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ee7b40[];
void Render_DICommand_SourceRect_ctor_2(void*, void*, void*, void*, void*);

void* Render_DICommand_Threshold_ctor_2(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8, int apArg9, unsigned char apArg10)
{
    Render_DICommand_SourceRect_ctor_2(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142ee7b40;
    apArg1->m30 = apArg6;
    apArg1->m34 = apArg7;
    apArg1->m38 = apArg8;
    apArg1->m3c = apArg9;
    apArg1->m40 = apArg10;
    return apArg1;
}
}   // namespace f4m_1422d5860

// @f4 0x1422d5bb0
// Scaleform::Render::DrawableImageContext::DrawableImageContext   render_drawableimage.cpp:37
namespace f4m_1422d5bc0 {
// src: PC_PDB_2019 0x1422d5bc0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ee69c0[];
extern uint8_t DAT_142ee69d0[];
uint8_t* Scaleform_Lock_ctor(uint8_t*, uint32_t);
uint8_t* ContextImpl_Context_ctor(uint8_t*, uint8_t*);
uint8_t* Render_DICommandQueue_ctor(uint8_t*, uint8_t*);
void Scaleform_RefCountImpl_Release(uint8_t*);
void ContextImpl_Context_AddCaptureNotify(uint8_t*, uint8_t*);

struct Vol1422d5bc0_148_uint64_t
{
    uint8_t pad0[0x148];
    uint64_t volatile f;
};

struct Vol1422d5bc0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Render_DrawableImageContext_ctor(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint8_t* t8;
    uint8_t* r9;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol1422d5bc0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    ((Vol1422d5bc0_148_uint64_t*)(a0))->f = a1;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ee69c0;
    *(uint64_t*)(a0 + 0x150) = a2;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142ee69d0;
    Scaleform_Lock_ctor((a0 + 0x158), 0);
    *(uint64_t*)(a0 + 0x180) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x188) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x190) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x198) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x1a0) = *(uint64_t*)((uint8_t*)(uint8_t*)a3);
    *(uint64_t*)(a0 + 0x1a8) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x8);
    *(uint64_t*)(a0 + 0x1b0) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x10);
    *(uint64_t*)(a0 + 0x1b8) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x18);
    if (((uint64_t)(a0 + 0x38) != (uint64_t)0)) {
        t0 = Scaleform_Memory_pGlobalHeap;
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78))(t0, a0);
        t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78);
        r4 = ContextImpl_Context_ctor((a0 + 0x38), (uint8_t*)r2);
        v0 = (a0 + 0x38);
        v1 = r4;
    } else {
        v0 = 0;
        v1 = 0;
    }
    *(uint64_t*)(a0 + 0x30) = (uint64_t)v1;
    t5 = Scaleform_Memory_pGlobalHeap;
    h8 = 2;
    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
    r7 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70))(t5, a0, 0xf0, (uint8_t*)&h8);
    t8 = *(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70);
    if ((r7 != (uint64_t)0)) {
        r9 = Render_DICommandQueue_ctor((uint8_t*)r7, a0);
        v2 = r9;
        v3 = r9;
    } else {
        v2 = 0;
        v3 = 0;
    }
    if ((*(uint64_t*)(a0 + 0x198) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(a0 + 0x198));
    }
    *(uint64_t*)(a0 + 0x198) = (uint64_t)v2;
    if ((((uint64_t*)(a0 + 0x148))[0] != (uint64_t)0)) {
        ContextImpl_Context_AddCaptureNotify((uint8_t*)*(uint64_t*)(a0 + 0x148), (a0 + 0x10));
    }
    return (uint64_t)a0;
}
}   // namespace f4m_1422d5bc0

// @f4 0x1422d62c0
// Scaleform::Render::DICommand_ApplyFilter::~DICommand_ApplyFilter
namespace f4m_1422d62d0 {
extern uint8_t DAT_142ee6ad0;

struct VirtualItem_1422d62d0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

void Scaleform_RefCountImpl_Release(void* item);

struct ResettableObject_1422d62d0 {
    void* vtable;                      
    VirtualItem_1422d62d0* item08;     
    VirtualItem_1422d62d0* item10;     
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    void* item30;                      
};

void Render_DICommand_ApplyFilter_dtor(ResettableObject_1422d62d0* self)
{
    if (self->item30)
        Scaleform_RefCountImpl_Release(self->item30);

    if (self->item10)
        self->item10->unk10();

    void** slot = &self->vtable;
    *slot++ = &DAT_142ee6ad0;
    VirtualItem_1422d62d0* item = (VirtualItem_1422d62d0*)*slot;
    if (item)
        item->unk10();
}
}   // namespace f4m_1422d62d0

// @f4 0x1422d6370
// Scaleform::Render::DICommand_Compare::~DICommand_Compare
namespace f4m_1422d6380 {
struct Interface_1422d6380
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Owner_1422d6380
{
    void* vtable;                       
    Interface_1422d6380* field08;       
    Interface_1422d6380* field10;       
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    Interface_1422d6380* field30;       
};

extern uint8_t DAT_142ee6ad0;

void Render_DICommand_Compare_dtor(Owner_1422d6380* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &DAT_142ee6ad0;
    Interface_1422d6380* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace f4m_1422d6380

// @f4 0x1422d6400
// Scaleform::Render::DICommand_CopyPixels::~DICommand_CopyPixels
namespace f4m_1422d6410 {
struct Interface_1422d6410
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Owner_1422d6410
{
    void* vtable;                       
    Interface_1422d6410* field08;       
    Interface_1422d6410* field10;       
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    Interface_1422d6410* field30;       
};

extern uint8_t DAT_142ee6ad0;

void Render_DICommand_CopyPixels_dtor(Owner_1422d6410* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &DAT_142ee6ad0;
    Interface_1422d6410* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace f4m_1422d6410

// @f4 0x1422d65f0
// Scaleform::Render::DICommand_PaletteMap::~DICommand_PaletteMap   render_drawableimage_queue.h:899
namespace f4m_1422d6600 {
// src: PC_PDB_2019 0x1422d6600

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" char DAT_142ee7740[];
extern "C" char DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {

class RefCountImpl {
public:
    virtual void dtor();
    virtual void AddRef();
    virtual void Release();
};

struct Ptr {
    RefCountImpl* pObject;
    void Release() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct DICommand {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38
};

struct DICommand_PaletteMap {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38

    ~DICommand_PaletteMap();
};

}
}

// src: PC_PDB_2019 0x1422d6600
Scaleform::Render::DICommand_PaletteMap::~DICommand_PaletteMap() {
    unsigned long* ch = Channels;
    vptr = DAT_142ee7740;
    if (ch) {
        Scaleform_Memory_pGlobalHeap->Free(ch);
    }
    Channels = 0;
    pSource.Release();
    vptr = DAT_142ee6ad0;
    pImage.Release();
}
}   // namespace f4m_1422d6600

// @f4 0x1422d69b0
// Scaleform::Render::DrawableImageContext::~DrawableImageContext   render_drawableimage.cpp:45
namespace f4m_1422d69c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
    uint8_t pad38[0x110];
    void* m148; // +0x148
    uint8_t pad150[0x8];
    unsigned char m158; // +0x158
    uint8_t pad159[0x27];
    void* m180; // +0x180
    uint8_t pad188[0x10];
    void* m198; // +0x198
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee69c0[];
extern unsigned char DAT_142ee69d0[];
void Scaleform_RefCountImplCore_dtor(Object*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Lock_dtor(void*);
void ContextImpl_Context_dtor(void*);
void ContextImpl_ContextCaptureNotify_dtor(void*);
void ContextImpl_Context_RemoveCaptureNotify(void*, void*);
void Render_DrawableImageContext_processTreeRootKillList(Object*);

void Render_DrawableImageContext_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ee69c0;
    apArg1->m10 = DAT_142ee69d0;
    if (apArg1->m30 != 0)
    {
        Render_DrawableImageContext_processTreeRootKillList(apArg1);
        ContextImpl_Context_dtor(apArg1->m30);
        apArg1->m30 = 0;
    }
    if (apArg1->m148 != 0)
    {
        ContextImpl_Context_RemoveCaptureNotify(apArg1->m148, &apArg1->m10);
    }
    if (apArg1->m198 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m198);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m180);
    Scaleform_Lock_dtor(&apArg1->m158);
    ContextImpl_ContextCaptureNotify_dtor(&apArg1->m10);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1422d69c0

// @f4 0x1422d6a70
// Scaleform::Ptr<Scaleform::Render::DICommandQueue>::operator=   sf_refcount.h:462
namespace f4m_1422d6a80 {
// src: PC_PDB_2019 0x1422d6a80
namespace Scaleform
{
	namespace Render
	{
		class DICommandQueue;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::DICommandQueue>;
}
}   // namespace f4m_1422d6a80

// @f4 0x1422d6ab0
// Scaleform::Ptr<Scaleform::Render::DICommandQueue>::operator=   sf_refcount.h:447
namespace f4m_1422d6ac0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422d6ac0

// @f4 0x1422d6af0
// Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator=   sf_refcount.h:447
namespace f4m_1422d6b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void* Scaleform_Ptr_op_assign_2(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422d6b00

// @f4 0x1422d6b30
// Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator=   sf_refcount.h:455
namespace f4m_1422d6b40 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_3(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1422d6b40

// @f4 0x1422d6b70
// Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::operator=   sf_refcount.h:455
namespace f4m_1422d6b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_4(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422d6b80

// @f4 0x1422d6ca0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6cb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6cb0

// @f4 0x1422d6cf0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6d00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6d00

// @f4 0x1422d6d40
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6d50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6d50

// @f4 0x1422d6d90
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_4(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6da0

// @f4 0x1422d6de0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6df0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_5(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6df0

// @f4 0x1422d6e30
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6e40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_6(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6e40

// @f4 0x1422d6e80
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6e90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_7(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6e90

// @f4 0x1422d6ed0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6ee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_8(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6ee0

// @f4 0x1422d6f20
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6f30 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_9(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6f30

// @f4 0x1422d6f70
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6f80

// @f4 0x1422d6fc0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d6fd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_11(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6fd0

// @f4 0x1422d7010
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d7020 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_12(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7020

// @f4 0x1422d7060
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d7070 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_13(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7070

// @f4 0x1422d70b0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d70c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_14(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d70c0

// @f4 0x1422d7100
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,Scaleform::Render::DICommand>::`scalar deleting destructor'
namespace f4m_1422d7110 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommandImpl_scalar_deleting_destructor_15(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7110

// @f4 0x1422d74b0
// Scaleform::RefCountBase<Scaleform::Render::DrawableImageContext,2>::`scalar deleting destructor'
namespace f4m_1422d74c0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d74c0

// @f4 0x1422d74f0
// Scaleform::Render::ContextImpl::Context::`scalar deleting destructor'
namespace f4m_1422d7500 {
void op_delete(void*);
void ContextImpl_Context_dtor(void*, int);

void* ContextImpl_Context_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ContextImpl_Context_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7500

// @f4 0x1422d7520
// Scaleform::Render::DICommand::`scalar deleting destructor'
namespace f4m_1422d7530 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7530

// @f4 0x1422d7570
// Scaleform::Render::DICommand_ApplyFilter::`scalar deleting destructor'
namespace f4m_1422d7580 {
struct Filter;

struct RefCounted
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void Release() = 0;
};

struct DICommand_ApplyFilter
{
    void* vftable;
    RefCounted* pImage;
    RefCounted* pSource;
    uint8_t pad18[0x18];
    Filter* pFilter;

    void* Render_DICommand_ApplyFilter_scalar_deleting_destructor(uint32_t flags);
};

extern void* DAT_142ee6ad0[];
void Scaleform_RefCountImpl_Release(Filter*);
void op_delete(void*);

void* DICommand_ApplyFilter::Render_DICommand_ApplyFilter_scalar_deleting_destructor(uint32_t flags)
{
    if (pFilter != 0)
        Scaleform_RefCountImpl_Release(pFilter);
    if (pSource != 0)
        pSource->Release();
    ((void**)this)[0] = DAT_142ee6ad0;
    if (pImage != 0)
        pImage->Release();
    if ((flags & 1u) != 0u)
        op_delete(this);
    return this;
}
}   // namespace f4m_1422d7580

// @f4 0x1422d75e0
// Scaleform::Render::DICommand_Clear::`scalar deleting destructor'
namespace f4m_1422d75f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_Clear_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d75f0

// @f4 0x1422d7690
// Scaleform::Render::DICommand_Compare::`scalar deleting destructor'
namespace f4m_1422d76a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    Object4* m8;
    Object3* m10;
    uint8_t pad18[0x18];
    Object2* m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ee6ad0[];
extern "C" void op_delete(void*);

void* Render_DICommand_Compare_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf2(apArg2);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    (&apArg1->m0)[0] = &DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2();
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d76a0

// @f4 0x1422d7760
// Scaleform::Render::DICommand_CopyPixels::`scalar deleting destructor'
namespace f4m_1422d7770 {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform {
namespace Render {

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// Holder that releases its image when cleared.
struct DrawableImagePtr {
    DrawableImage* pObject;

    void Clear()
    {
        if (pObject)
            pObject->Release();
    }
};

// Vtable of DICommand.
extern const void* DAT_142ee6ad0[];

struct DICommand_CopyPixels {
    const void* const* vtable;
    DrawableImagePtr pImage;        // 08
    DrawableImagePtr pSource;       // 10
    int32_t SourceRect[4];          // 18
    int32_t DestPoint[2];           // 28
    DrawableImagePtr pAlphaSource;  // 30
    int32_t AlphaPoint[2];          // 38
    bool MergeAlpha;                // 40

    void* Render_DICommand_CopyPixels_scalar_deleting_destructor(unsigned int flags);
};

// Scalar deleting destructor: releases the alpha source, the source and the target image, then frees the command.
void* DICommand_CopyPixels::Render_DICommand_CopyPixels_scalar_deleting_destructor(unsigned int flags)
{
    pAlphaSource.Clear();
    pSource.Clear();
    vtable = DAT_142ee6ad0;
    pImage.Clear();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}

}
}
}   // namespace f4m_1422d7770

// @f4 0x1422d77d0
// Scaleform::Render::DICommand_CreateTexture::`scalar deleting destructor'
namespace f4m_1422d77e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_CreateTexture_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d77e0

// @f4 0x1422d7820
// Scaleform::Render::DICommand_Draw::`scalar deleting destructor'
namespace f4m_1422d7830 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_Draw_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7830

// @f4 0x1422d7870
// Scaleform::Render::DICommand_FillRect::`scalar deleting destructor'
namespace f4m_1422d7880 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_FillRect_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7880

// @f4 0x1422d78c0
// Scaleform::Render::DICommand_FloodFill::`scalar deleting destructor'
namespace f4m_1422d78d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_FloodFill_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d78d0

// @f4 0x1422d7910
// Scaleform::Render::DICommand_GetColorBoundsRect::`scalar deleting destructor'
namespace f4m_1422d7920 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_GetColorBoundsRect_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7920

// @f4 0x1422d7960
// Scaleform::Render::DICommand_GetPixel32::`scalar deleting destructor'
namespace f4m_1422d7970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_GetPixel32_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7970

// @f4 0x1422d79b0
// Scaleform::Render::DICommand_GetPixels::`scalar deleting destructor'
namespace f4m_1422d79c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_GetPixels_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d79c0

// @f4 0x1422d7a00
// Scaleform::Render::DICommand_Histogram::`scalar deleting destructor'
namespace f4m_1422d7a10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_Histogram_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7a10

// @f4 0x1422d7b10
// Scaleform::Render::DICommand_Noise::`scalar deleting destructor'
namespace f4m_1422d7b20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_Noise_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7b20

// @f4 0x1422d7b60
// Scaleform::Render::DICommand_PaletteMap::`scalar deleting destructor'
namespace f4m_1422d7b70 {
void op_delete(void*);
void Render_DICommand_PaletteMap_dtor(void*, int);

void* Render_DICommand_PaletteMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_DICommand_PaletteMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7b70

// @f4 0x1422d7b90
// Scaleform::Render::DICommand_PerlinNoise::`scalar deleting destructor'
namespace f4m_1422d7ba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_PerlinNoise_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7ba0

// @f4 0x1422d7ca0
// Scaleform::Render::DICommand_SetPixel32::`scalar deleting destructor'
namespace f4m_1422d7cb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_SetPixel32_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7cb0

// @f4 0x1422d7cf0
// Scaleform::Render::DICommand_SetPixels::`scalar deleting destructor'
namespace f4m_1422d7d00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void op_delete(void*);

void* Render_DICommand_SetPixels_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7d00

// @f4 0x1422d7e00
// Scaleform::Render::DestroyDrawableImageThreadCommand::`scalar deleting destructor'
namespace f4m_1422d7e10 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Render_DestroyDrawableImageThreadCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7e10

// @f4 0x1422d7e40
// Scaleform::Render::DrawableImage::`scalar deleting destructor'
namespace f4m_1422d7e50 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Render_DrawableImage_dtor(void*, int);

void* Render_DrawableImage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_DrawableImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7e50

// @f4 0x1422d7e80
// Scaleform::Render::DrawableImageContext::`scalar deleting destructor'
namespace f4m_1422d7e90 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Render_DrawableImageContext_dtor(void*, int);

void* Render_DrawableImageContext_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_DrawableImageContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7e90

// @f4 0x1422d7ec0
// Scaleform::Render::ShapeDataFloatMP::AddFillStyle   render_shapedatafloatmp.h:31
namespace f4m_1422d7ed0 {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + Size - 1) T(val);
    }

    T* Data;
    size_t Size;
    Policy policy;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill)
            Scaleform_RefCountImpl_AddRef(src.pFill);
        pFill = src.pFill;
    }

    uint32_t Color;
    RefCountVImpl* pFill;
};

struct ShapeDataFloat
{
    char pad00[0x18];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x18
};

class ShapeDataFloatMP
{
public:
    unsigned int AddFillStyle(const FillStyleType& fill);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422d7ed0
unsigned int ShapeDataFloatMP::AddFillStyle(const FillStyleType& fill)
{
    ShapeDataFloat* d = pData;
    d->FillStyles.PushBack(fill);
    return (unsigned int)d->FillStyles.Size;
}

}}
}   // namespace f4m_1422d7ed0

// @f4 0x1422d8260
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1422d8270 {
struct Manager
{
    virtual void unknown000();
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422d8270

// @f4 0x1422d82c0
// Scaleform::Ptr<Scaleform::Render::DICommandQueue>::Clear   sf_refcount.h:521
namespace f4m_1422d82d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1422d82d0

// @f4 0x1422d82f0
// Scaleform::Ptr<Scaleform::Render::ImageBase>::Clear   sf_refcount.h:521
namespace f4m_1422d8300 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Scaleform_Ptr_Clear_2(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1422d8300

// @f4 0x1422d8a50
// Scaleform::Render::DrawableImage::Decode   render_drawableimage.cpp:431
namespace f4m_1422d8a60 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DrawableImage_Decode()
{
    return false;
}
}   // namespace f4m_1422d8a60

// @f4 0x1422d8a60
// Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::Destruct   sf_allocator.h:359
namespace f4m_1422d8a70 {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Destruct() {
}
}   // namespace f4m_1422d8a70

// @f4 0x1422d8a70
// Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::DestructArray   sf_allocator.h:365
namespace f4m_1422d8a80 {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_DestructArray() {
}
}   // namespace f4m_1422d8a80

// @f4 0x1422d9180
// Scaleform::Render::DICommand_CopyPixels::Execute   render_drawableimage_queue.h:595
namespace f4m_1422d9190 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_CopyPixels_Execute() {
}
}   // namespace f4m_1422d9190

// @f4 0x1422d9190
// Scaleform::Render::DestroyDrawableImageThreadCommand::Execute   render_drawableimage.cpp:200
namespace f4m_1422d91a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{

struct DrawableImage
{
    virtual void unknown000(int);
};

struct DestroyDrawableImageThreadCommand
{
    uint8_t unknown000[0x10];
    DrawableImage* unknown010;
};

}
}

void Render_DestroyDrawableImageThreadCommand_Execute(Scaleform::Render::DestroyDrawableImageThreadCommand* object)
{
    Scaleform::Render::DrawableImage* image = object->unknown010;
    if (image != NULL)
        image->unknown000(1);
}
}   // namespace f4m_1422d91a0

// @f4 0x1422d91b0
// Scaleform::Render::DICommand::ExecuteDiscard   render_drawableimage_queue.h:163
namespace f4m_1422d91c0 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_ExecuteDiscard() {
}
}   // namespace f4m_1422d91c0

// @f4 0x1422d91c0
// Scaleform::Render::DICommand::ExecuteHW   render_drawableimage_queue.h:156
namespace f4m_1422d91d0 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_ExecuteHW() {
}
}   // namespace f4m_1422d91d0

// @f4 0x1422d91d0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d91e0 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction() {
}
}   // namespace f4m_1422d91e0

// @f4 0x1422d91e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d91f0 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_2() {
}
}   // namespace f4m_1422d91f0

// @f4 0x1422d91f0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9200 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_3() {
}
}   // namespace f4m_1422d9200

// @f4 0x1422d9200
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9210 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_4() {
}
}   // namespace f4m_1422d9210

// @f4 0x1422d9210
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9220 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_5() {
}
}   // namespace f4m_1422d9220

// @f4 0x1422d9220
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9230 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_6() {
}
}   // namespace f4m_1422d9230

// @f4 0x1422d9230
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9240 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_7() {
}
}   // namespace f4m_1422d9240

// @f4 0x1422d9240
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9250 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_8() {
}
}   // namespace f4m_1422d9250

// @f4 0x1422d9250
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::ExecuteHWCopyAction   render_drawableimage_queue.h:494
namespace f4m_1422d9260 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_9() {
}
}   // namespace f4m_1422d9260

// @f4 0x1422d9260
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d9270 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9270
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ApplyFilter;
        template void DICommand_SourceRectImpl<DICommand_ApplyFilter>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9270

// @f4 0x1422d92f0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d9300 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9300
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ColorTransform;
        template void DICommand_SourceRectImpl<DICommand_ColorTransform>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9300

// @f4 0x1422d9380
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d9390 {
namespace Scaleform { namespace Render {

class DrawableImage;

// Width/Height pair as used for image sizes.
template<class T>
class Size
{
public:
    T Width;
    T Height;
};

// Command base: the interface slots the derived drawable-image commands are
// entered through. Only the query slot used below is called from this file.
class DICommand
{
public:
    virtual ~DICommand();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    // True when the command holds two source rectangles instead of one.
    virtual bool HasSecondSourceRect() const;
};

// A source-rectangle drawable-image command: the two images it draws from and
// the size each of them is read back as.
class DICommand_SourceRect : public DICommand
{
public:
    DrawableImage* pImageFirst;   // 0x08
    DrawableImage* pImageSecond;  // 0x10
    Size<int>      SecondSize;    // 0x18
    int            Reserved0;     // 0x20
    int            Reserved1;     // 0x24
    Size<int>      FirstSize;     // 0x28
};

struct DICommand_Compare
{
};

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
};

// src: PC_PDB_2019 0x1422d9390
template<class T>
void DICommand_SourceRectImpl<T>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
{
    Size<float>* __restrict offsets = readOffsets;
    unsigned index = 0;

    // A command with two source rectangles yields its first image first.
    if (HasSecondSourceRect())
    {
        images[0] = pImageFirst;
        offsets[0].Width = (float)FirstSize.Width;
        offsets[0].Height = (float)FirstSize.Height;
        index = 1;
    }
    images[index] = pImageSecond;
    offsets[index].Width = (float)SecondSize.Width;
    offsets[index].Height = (float)SecondSize.Height;
}

template class DICommand_SourceRectImpl<DICommand_Compare>;

}}
}   // namespace f4m_1422d9390

// @f4 0x1422d9410
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d9420 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9420
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyChannel;
        template void DICommand_SourceRectImpl<DICommand_CopyChannel>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9420

// @f4 0x1422d94a0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d94b0 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d94b0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyPixels;
        template void DICommand_SourceRectImpl<DICommand_CopyPixels>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d94b0

// @f4 0x1422d9530
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d9540 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9540
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Merge;
        template void DICommand_SourceRectImpl<DICommand_Merge>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9540

// @f4 0x1422d95c0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d95d0 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d95d0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_PaletteMap;
        template void DICommand_SourceRectImpl<DICommand_PaletteMap>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d95d0

// @f4 0x1422d9650
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d9660 {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}
            Size& operator=(const Size& other)
            {
                Width = other.Width;
                Height = other.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual bool RequiresSourceImage() const;
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;

            Ptr<DrawableImage> pImage;  // +0x08
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;  // +0x10
            Rect<int> SourceRect;        // +0x18
            Point<int> DestPoint;        // +0x28
        };

        struct DICommand_Scroll;

        template <class T>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // src: PC_PDB_2019 0x1422d9660
        template <>
        void DICommand_SourceRectImpl<DICommand_Scroll>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned int index = 0;
            if (RequiresSourceImage())
            {
                images[0] = pImage.GetPtr();
                readOffsets[0] = Size<float>(static_cast<float>(DestPoint.x), static_cast<float>(DestPoint.y));
                index = 1;
            }
            images[index] = pSource.GetPtr();
            readOffsets[index] = Size<float>(static_cast<float>(SourceRect.x1), static_cast<float>(SourceRect.y1));
        }
    }
}
}   // namespace f4m_1422d9660

// @f4 0x1422d96e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::ExecuteHWGetImages   render_drawableimage_queue.h:478
namespace f4m_1422d96f0 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d96f0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Threshold;
        template void DICommand_SourceRectImpl<DICommand_Threshold>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d96f0

// @f4 0x1422d9770
// Scaleform::Render::DrawableImageContext::ExecuteNextCapture   render_drawableimage.cpp:125
namespace f4m_1422d9780 {
struct Holder_1422d9780
{
    uint8_t unk00[0x30];
    void* ptr;
};

void ContextImpl_Context_NextCapture(void* ptr, void* arg, int flags);

void Render_DrawableImageContext_ExecuteNextCapture(Holder_1422d9780* holder, void* arg)
{
    void* ptr = holder->ptr;
    if (ptr != 0)
        ContextImpl_Context_NextCapture(ptr, arg, 0);
}
}   // namespace f4m_1422d9780

// @f4 0x1422d9790
// Scaleform::Render::DICommand::ExecuteSW   render_drawableimage_queue.h:159
namespace f4m_1422d97a0 {
// Empty stub: returns immediately without touching any state.
void Render_DICommand_ExecuteSW() {
}
}   // namespace f4m_1422d97a0

// @f4 0x1422d9a20
// Scaleform::Render::DrawableImage::GetAsImage   render_drawableimage.h:317
namespace f4m_1422d9a30 {
void* Render_DrawableImage_GetAsImage(void* value)
{
    return value;
}
}   // namespace f4m_1422d9a30

// @f4 0x1422d9a30
// Scaleform::Render::DICommand_ApplyFilter::GetCPUCaps   render_drawableimage_queue.h:514
namespace f4m_1422d9a40 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_DICommand_ApplyFilter_GetCPUCaps();
};

int BGSActionData::Render_DICommand_ApplyFilter_GetCPUCaps() {
    return 0;
}
}   // namespace f4m_1422d9a40

// @f4 0x1422d9a40
// Scaleform::Render::DICommand_Clear::GetCPUCaps   render_drawableimage_queue.h:424
namespace f4m_1422d9a50 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_Clear_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9a50

// @f4 0x1422d9a50
// Scaleform::Render::DICommand_ColorTransform::GetCPUCaps   render_drawableimage_queue.h:629
namespace f4m_1422d9a60 {
namespace Scaleform { namespace Render {
struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetCPUCaps() const;
};
template <class T>
struct DICommand_SourceRectImpl : public DICommand {
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
struct DICommand_ColorTransform : public DICommand_SourceRectImpl<DICommand_ColorTransform> {
    virtual unsigned GetCPUCaps() const;
};
}}

// src: PC_PDB_2019 0x1422d9a60
unsigned Scaleform::Render::DICommand_ColorTransform::GetCPUCaps() const {
    return 1;
}
}   // namespace f4m_1422d9a60

// @f4 0x1422d9a60
// Scaleform::Render::DICommand_Compare::GetCPUCaps   render_drawableimage_queue.h:651
namespace f4m_1422d9a70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_Compare_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9a70

// @f4 0x1422d9a70
// Scaleform::Render::DICommand_CopyChannel::GetCPUCaps   render_drawableimage_queue.h:566
namespace f4m_1422d9a80 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_CopyChannel_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9a80

// @f4 0x1422d9a80
// Scaleform::Render::DICommand_CopyPixels::GetCPUCaps   render_drawableimage_queue.h:593
namespace f4m_1422d9a90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_CopyPixels_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9a90

// @f4 0x1422d9a90
// Scaleform::Render::DICommand_CreateTexture::GetCPUCaps   render_drawableimage_queue.h:407
namespace f4m_1422d9aa0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_DICommand_CreateTexture_GetCPUCaps();
};

int BGSActionData::Render_DICommand_CreateTexture_GetCPUCaps() {
    return 0;
}
}   // namespace f4m_1422d9aa0

// @f4 0x1422d9aa0
// Scaleform::Render::DICommand_Draw::GetCPUCaps   render_drawableimage_queue.h:538
namespace f4m_1422d9ab0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_DICommand_Draw_GetCPUCaps();
};

int BGSActionData::Render_DICommand_Draw_GetCPUCaps() {
    return 0;
}
}   // namespace f4m_1422d9ab0

// @f4 0x1422d9ab0
// Scaleform::Render::DICommand_FillRect::GetCPUCaps   render_drawableimage_queue.h:668
namespace f4m_1422d9ac0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_FillRect_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9ac0

// @f4 0x1422d9ac0
// Scaleform::Render::DICommand_FloodFill::GetCPUCaps   render_drawableimage_queue.h:687
namespace f4m_1422d9ad0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_FloodFill_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9ad0

// @f4 0x1422d9ad0
// Scaleform::Render::DICommand_GetColorBoundsRect::GetCPUCaps   render_drawableimage_queue.h:710
namespace f4m_1422d9ae0 {
namespace Scaleform { namespace Render {
class DICommand_GetPixels { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9ae0
unsigned int DICommand_GetPixels::GetCPUCaps() const { return 0x31; }
} }
}   // namespace f4m_1422d9ae0

// @f4 0x1422d9ae0
// Scaleform::Render::DICommand_GetPixel32::GetCPUCaps   render_drawableimage_queue.h:729
namespace f4m_1422d9af0 {
namespace Scaleform { namespace Render {
class DICommand_GetPixel32 { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9af0
unsigned int DICommand_GetPixel32::GetCPUCaps() const { return 0x31; }
} }
}   // namespace f4m_1422d9af0

// @f4 0x1422d9af0
// Scaleform::Render::DICommand_GetPixels::GetCPUCaps   render_drawableimage_queue.h:756
namespace f4m_1422d9b00 {
namespace Scaleform
{
namespace Render
{

// Hit-test command of the drawable-image command queue; declares only what this file needs.
struct DICommand_HitTest
{
    virtual unsigned int GetCPUCaps() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422d9b00
unsigned int Scaleform::Render::DICommand_HitTest::GetCPUCaps() const
{
    return 0x31;
}
}   // namespace f4m_1422d9b00

// @f4 0x1422d9b00
// Scaleform::Render::DICommand_Histogram::GetCPUCaps   render_drawableimage_queue.h:774
namespace f4m_1422d9b10 {
// src: PC_PDB_2019 0x1422d9b10
// Returns the CPU capability mask (constant for this build).
unsigned int Render_DICommand_Histogram_GetCPUCaps()
{
    return 0x31u;
}
}   // namespace f4m_1422d9b10

// @f4 0x1422d9b10
// Scaleform::Render::DICommand_HitTest::GetCPUCaps   render_drawableimage_queue.h:814
namespace f4m_1422d9b20 {
// src: PC_PDB_2019 0x1422d9b20
// Scaleform::Render::DICommand_Noise::GetCPUCaps() const
unsigned int Render_DICommand_HitTest_GetCPUCaps()
{
    return 0x31u;
}
}   // namespace f4m_1422d9b20

// @f4 0x1422d9b20
// Scaleform::Render::DICommand_Merge::GetCPUCaps   render_drawableimage_queue.h:836
namespace f4m_1422d9b30 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_Merge_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9b30

// @f4 0x1422d9b30
// Scaleform::Render::DICommand_Noise::GetCPUCaps   render_drawableimage_queue.h:857
namespace f4m_1422d9b40 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_Noise_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9b40

// @f4 0x1422d9b40
// Scaleform::Render::DICommand_PaletteMap::GetCPUCaps   render_drawableimage_queue.h:906
namespace f4m_1422d9b50 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_PaletteMap_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9b50

// @f4 0x1422d9b50
// Scaleform::Render::DICommand_PerlinNoise::GetCPUCaps   render_drawableimage_queue.h:951
namespace f4m_1422d9b60 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_PerlinNoise_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9b60

// @f4 0x1422d9b60
// Scaleform::Render::DICommand_PixelDissolve::GetCPUCaps   render_drawableimage_queue.h:983
namespace f4m_1422d9b70 {
// src: PC_PDB_2019 0x1422d9b70
// Returns the CPU capability mask reported by the pixel-dissolve draw command.
unsigned int Render_DICommand_PixelDissolve_GetCPUCaps()
{
    return 0x11u;
}
}   // namespace f4m_1422d9b70

// @f4 0x1422d9b70
// Scaleform::Render::DICommand_Scroll::GetCPUCaps   render_drawableimage_queue.h:1049
namespace f4m_1422d9b80 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_Scroll_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9b80

// @f4 0x1422d9b80
// Scaleform::Render::DICommand_SetPixel32::GetCPUCaps   render_drawableimage_queue.h:1004
namespace f4m_1422d9b90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_SetPixel32_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9b90

// @f4 0x1422d9b90
// Scaleform::Render::DICommand_SetPixels::GetCPUCaps   render_drawableimage_queue.h:1030
namespace f4m_1422d9ba0 {
// Scaleform::Render::DICommand_Threshold::GetCPUCaps
// Returns the CPU capability mask reported to the Scaleform renderer.
unsigned int Render_DICommand_SetPixels_GetCPUCaps() // src: PC_PDB_2019 0x1422d9ba0
{
    return 0x11;
}
}   // namespace f4m_1422d9ba0

// @f4 0x1422d9ba0
// Scaleform::Render::DICommand_Threshold::GetCPUCaps   render_drawableimage_queue.h:1072
namespace f4m_1422d9bb0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DICommand_Threshold_GetCPUCaps()
{
    return 1;
}
}   // namespace f4m_1422d9bb0

// @f4 0x1422d9bb0
// Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422d9bc0 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422d9bc0

// @f4 0x1422d9d30
// Scaleform::Render::DrawableImage::GetFormat   render_drawableimage.h:306
namespace f4m_1422d9d40 {
struct Record_1422d9d40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int Render_DrawableImage_GetFormat(const Record_1422d9d40* record)
{
    return record->value;
}
}   // namespace f4m_1422d9d40

// @f4 0x1422d9d40
// Scaleform::Render::HAL::GetHALState   render_hal.h:693
namespace f4m_1422d9d50 {
// src: PC_PDB_2019 0x1422d9d50
namespace Scaleform {
namespace Render {
class HAL {
public:
    unsigned int GetHALState() const;
};
}
}

unsigned int Scaleform::Render::HAL::GetHALState() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x10);
}
}   // namespace f4m_1422d9d50

// @f4 0x1422d9d50
// Scaleform::Render::DrawableImage::GetImageType   render_drawableimage.h:305
namespace f4m_1422d9d60 {
namespace Scaleform {
namespace Render {

class DrawableImage
{
public:
    virtual unsigned int GetMipmapCount() const;
};

// src: PC_PDB_2019 0x1422d9d60
unsigned int DrawableImage::GetMipmapCount() const
{
    return 6;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d9d60

// @f4 0x1422d9d60
// Scaleform::Render::DrawableImage::GetMipmapCount   render_drawableimage.h:309
namespace f4m_1422d9d70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_DrawableImage_GetMipmapCount()
{
    return 1;
}
}   // namespace f4m_1422d9d70

// @f4 0x1422d9ee0
// Scaleform::Render::DrawableImage::GetPixel   render_drawableimage.cpp:832
namespace f4m_1422d9ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};

void Render_DrawableImage_GetPixel32(void*, void*);

void* Render_DrawableImage_GetPixel(void* apArg1, Object* apArg2)
{
    Render_DrawableImage_GetPixel32(apArg1, apArg2);
    apArg2->m3 = 0;
    return apArg2;
}
}   // namespace f4m_1422d9ef0

// @f4 0x1422da0c0
// Scaleform::Render::DrawableImageContext::GetRenderInterfacesRT   render_drawableimage.cpp:59
namespace f4m_1422da0d0 {
struct SubObject_1422da0d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Source_1422da0d0 {
    uint8_t unk000[0x150];
    SubObject_1422da0d0* sub;   
    uint8_t unk158[0x48];
    void* field1a0;             
    void* field1a8;             
    void* field1b0;             
    void* field1b8;             
};

struct Dest_1422da0d0 {
    void* field00;              
    void* field08;              
    void* field10;              
    void* field18;              
};

void Render_DrawableImageContext_GetRenderInterfacesRT(Source_1422da0d0* source, Dest_1422da0d0* dest)
{
    source->sub->unk10();

    if (source->field1a0 != 0)
        dest->field00 = source->field1a0;
    if (source->field1a8 != 0)
        dest->field08 = source->field1a8;
    if (source->field1b0 != 0)
        dest->field10 = source->field1b0;
    if (source->field1b8 != 0)
        dest->field18 = source->field1b8;
}
}   // namespace f4m_1422da0d0

// @f4 0x1422da130
// Scaleform::Render::DrawableImage::GetRenderTarget   render_drawableimage.h:171
namespace f4m_1422da140 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void* Render_DrawableImage_GetRenderTarget(Object* apArg1)
{
    return apArg1->mb8;
}
}   // namespace f4m_1422da140

// @f4 0x1422da140
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da150 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead()
{
    return false;
}
}   // namespace f4m_1422da150

// @f4 0x1422da150
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da160 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_2()
{
    return false;
}
}   // namespace f4m_1422da160

// @f4 0x1422da160
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da170 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_3()
{
    return false;
}
}   // namespace f4m_1422da170

// @f4 0x1422da170
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da180 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_4()
{
    return false;
}
}   // namespace f4m_1422da180

// @f4 0x1422da180
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da190 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_5()
{
    return false;
}
}   // namespace f4m_1422da190

// @f4 0x1422da190
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da1a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_6()
{
    return false;
}
}   // namespace f4m_1422da1a0

// @f4 0x1422da1a0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da1b0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_7()
{
    return false;
}
}   // namespace f4m_1422da1b0

// @f4 0x1422da1b0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da1c0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_8()
{
    return false;
}
}   // namespace f4m_1422da1c0

// @f4 0x1422da1c0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::GetRequireSourceRead   render_drawableimage_queue.h:500
namespace f4m_1422da1d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_SourceRectImpl_GetRequireSourceRead_9()
{
    return false;
}
}   // namespace f4m_1422da1d0

// @f4 0x1422da1d0
// Scaleform::Render::DICommand_ApplyFilter::GetRequireSourceRead   render_drawableimage_queue.h:520
namespace f4m_1422da1e0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_DICommand_ApplyFilter_GetRequireSourceRead()
{
    return false;
}
}   // namespace f4m_1422da1e0

// @f4 0x1422da1e0
// Scaleform::Render::DICommand_ColorTransform::GetRequireSourceRead   render_drawableimage_queue.h:631
namespace f4m_1422da1f0 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_DICommand_ColorTransform_GetRequireSourceRead()
{
    return true;
}
}   // namespace f4m_1422da1f0

// @f4 0x1422da1f0
// Scaleform::Render::DICommand_Compare::GetRequireSourceRead   render_drawableimage_queue.h:653
namespace f4m_1422da200 {
// src: PC_PDB_2019 0x1422da200
// A compare command needs its source image read for the blend stage when the
// image it samples is one of the two images taking part in the comparison.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

class DICommand_SourceRectImpl
{
public:
    DrawableImage* pSource;              // 0x08
    DrawableImage* pImage;               // 0x10
    int            iRectLeft;            // 0x18
    int            iRectTop;             // 0x1c
    int            iRectRight;           // 0x20
    int            iRectBottom;          // 0x24
    int            iUnknown28;           // 0x28
    int            iUnknown2c;           // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual bool GetRequireSourceRead() const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

bool DICommand_Compare::GetRequireSourceRead() const
{
    return pImage == pSource || pImageCompare1 == pSource;
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422da200

// @f4 0x1422da210
// Scaleform::Render::DICommand_CopyChannel::GetRequireSourceRead   render_drawableimage_queue.h:569
namespace f4m_1422da220 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_DICommand_CopyChannel_GetRequireSourceRead()
{
    return true;
}
}   // namespace f4m_1422da220

// @f4 0x1422da220
// Scaleform::Render::DICommand_CopyPixels::GetRequireSourceRead   render_drawableimage_queue.h:600
namespace f4m_1422da230 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_DICommand_CopyPixels_GetRequireSourceRead()
{
    return true;
}
}   // namespace f4m_1422da230

// @f4 0x1422da230
// Scaleform::Render::DICommand_Merge::GetRequireSourceRead   render_drawableimage_queue.h:838
namespace f4m_1422da240 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_DICommand_Merge_GetRequireSourceRead()
{
    return true;
}
}   // namespace f4m_1422da240

// @f4 0x1422da240
// Scaleform::Render::DICommand_PaletteMap::GetRequireSourceRead   render_drawableimage_queue.h:908
namespace f4m_1422da250 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};


bool Render_DICommand_PaletteMap_GetRequireSourceRead(Object* apArg1)
{
    return (apArg1->m8 == apArg1->m10);
}
}   // namespace f4m_1422da250

// @f4 0x1422da250
// Scaleform::Render::DICommand_Scroll::GetRequireSourceRead   render_drawableimage_queue.h:1052
namespace f4m_1422da260 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_DICommand_Scroll_GetRequireSourceRead()
{
    return true;
}
}   // namespace f4m_1422da260

// @f4 0x1422da260
// Scaleform::Render::DICommand_Threshold::GetRequireSourceRead   render_drawableimage_queue.h:1074
namespace f4m_1422da270 {
struct Obj_1422da270
{
    char pad[64];
    unsigned char f;
};

unsigned char Render_DICommand_Threshold_GetRequireSourceRead(Obj_1422da270* p)
{
    return p->f;
}
}   // namespace f4m_1422da270

// @f4 0x1422da270
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_1422da280 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize()
{
    return form;
}
}   // namespace f4m_1422da280

// @f4 0x1422da280
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da290 {
namespace Scaleform { namespace Render {
class DICommand_Draw; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da290
template<> unsigned int DICommandImpl<DICommand_Draw,DICommand>::GetSize() const { return 24; }
} }
}   // namespace f4m_1422da290

// @f4 0x1422da290
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da2a0 {
namespace Scaleform { namespace Render {

struct DICommand_CreateTexture {};

struct DICommand
{
    virtual ~DICommand() {}
    virtual unsigned int GetSize() const = 0;
};

template <typename T, typename Base>
class DICommandImpl : public Base
{
public:
    // src: PC_PDB_2019 0x1422da2a0
    virtual unsigned int GetSize() const;
};

template <typename T, typename Base>
unsigned int DICommandImpl<T, Base>::GetSize() const
{
    return 16u;
}

template class DICommandImpl<DICommand_CreateTexture, DICommand>;

} }
}   // namespace f4m_1422da2a0

// @f4 0x1422da2a0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da2b0 {
namespace Scaleform {
namespace Render {

struct DICommand
{
    virtual unsigned int GetSize() const = 0;
};

struct DICommand_FloodFill : DICommand
{
};

template <typename T, typename Base>
struct DICommandImpl : Base
{
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da2b0
unsigned int DICommandImpl<DICommand_FloodFill, DICommand>::GetSize() const
{
    return 0x30;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da2b0

// @f4 0x1422da2b0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da2c0 {
namespace Scaleform { namespace Render {
class DICommand_FillRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2c0
template<> unsigned int DICommandImpl<DICommand_FillRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace f4m_1422da2c0

// @f4 0x1422da2c0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da2d0 {
// Size in bytes of a DICommand_GetPixel32 command record.
unsigned int Render_DICommandImpl_GetSize()
{
    return 0x20u;
}
}   // namespace f4m_1422da2d0

// @f4 0x1422da2d0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da2e0 {
namespace Scaleform { namespace Render {
class DICommand_GetColorBoundsRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2e0
template<> unsigned int DICommandImpl<DICommand_GetColorBoundsRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace f4m_1422da2e0

// @f4 0x1422da2e0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da2f0 {
// Render_DICommandImpl_GetSize_2: returns the fixed size of the command record.
// src: PC_PDB_2019 0x1422da2f0
unsigned int Render_DICommandImpl_GetSize_2()
{
    return 0x20;
}
}   // namespace f4m_1422da2f0

// @f4 0x1422da2f0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da300 {
unsigned int Render_DICommandImpl_GetSize_3()
{
    return 0x30u;
}
}   // namespace f4m_1422da300

// @f4 0x1422da300
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da310 {
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,
// Scaleform::Render::DICommand>::GetSize() const
// Returns the fixed command size (0x28 bytes).
// src: PC_PDB_2019 0x1422da310
unsigned int Render_DICommandImpl_GetSize_4()
{
    return 40u;
}
}   // namespace f4m_1422da310

// @f4 0x1422da310
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da320 {
unsigned int Render_DICommandImpl_GetSize_5()
{
    return 0x48u;
}
}   // namespace f4m_1422da320

// @f4 0x1422da320
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da330 {
// 6 bytes: mov eax, 0x28; ret. Returns the fixed command size.
unsigned int Render_DICommandImpl_GetSize_6()
{
    return 40u;
}
}   // namespace f4m_1422da330

// @f4 0x1422da330
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da340 {
namespace Scaleform { namespace Render {
class DICommand_PerlinNoise; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da340
template<> unsigned int DICommandImpl<DICommand_PerlinNoise,DICommand>::GetSize() const { return 176; }
} }
}   // namespace f4m_1422da340

// @f4 0x1422da340
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da350 {
namespace Scaleform {
namespace Render {

struct DICommand {
    virtual ~DICommand();
};

struct DICommand_SetPixels : DICommand {
};

template <typename T, typename B>
class DICommandImpl : public B {
public:
    virtual unsigned int GetSize() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da350
unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,
                                              Scaleform::Render::DICommand>::GetSize() const
{
    return 0x48u;
}
}   // namespace f4m_1422da350

// @f4 0x1422da350
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da360 {
// src: PC_PDB_2019 0x1422da360
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::GetSize() const
unsigned int Render_DICommandImpl_GetSize_7()
{
    return 32u;
}
}   // namespace f4m_1422da360

// @f4 0x1422da360
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,Scaleform::Render::DICommand>::GetSize   render_drawableimage_queue.h:183
namespace f4m_1422da370 {
namespace Scaleform { namespace Render {
class DICommand_ColorTransform;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da370
template<> unsigned int DICommand_SourceRectImpl<DICommand_ColorTransform>::GetSize() const { return 48; }
} }
}   // namespace f4m_1422da370

// @f4 0x1422da370
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da380 {
// Returns the size reported by the source-rectangle command.
unsigned int Render_DICommand_SourceRectImpl_GetSize()
{
    return 0x38;
}
}   // namespace f4m_1422da380

// @f4 0x1422da380
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da390 {
namespace Scaleform {
namespace Render {

struct DICommand_CopyChannel {};

template <class Channel>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da390
unsigned int DICommand_SourceRectImpl<DICommand_CopyChannel>::GetSize() const {
    return 0x50;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da390

// @f4 0x1422da390
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da3a0 {
// Render_DICommand_SourceRectImpl_GetSize_2: returns the size of a DICommand_SourceRectImpl draw command.
// src: PC_PDB_2019 0x1422da3a0
unsigned int Render_DICommand_SourceRectImpl_GetSize_2()
{
    return 0x38;
}
}   // namespace f4m_1422da3a0

// @f4 0x1422da3a0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da3b0 {
namespace Scaleform { namespace Render {
class DICommand_Merge;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3b0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Merge>::GetSize() const { return 56; }
} }
}   // namespace f4m_1422da3b0

// @f4 0x1422da3b0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da3c0 {
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetSize
// Returns the fixed byte size of this draw-image command (0x48).
// src: PC_PDB_2019 0x1422da3c0
unsigned int Render_DICommand_SourceRectImpl_GetSize_3()
{
    return 0x48u;
}
}   // namespace f4m_1422da3c0

// @f4 0x1422da3c0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da3d0 {
namespace Scaleform {
namespace Render {

struct DICommand_Scroll {
    uint8_t data[0x40];
};

template <typename T>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da3d0
template <typename T>
unsigned int DICommand_SourceRectImpl<T>::GetSize() const {
    return sizeof(T);
}

template unsigned int DICommand_SourceRectImpl<DICommand_Scroll>::GetSize() const;

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1422da3d0

// @f4 0x1422da3d0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da3e0 {
// src: PC_PDB_2019 0x1422da3e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetSize() const
// Virtual accessor returning the (constant) command size.
unsigned int Render_DICommand_SourceRectImpl_GetSize_4()
{
    return 0x40;
}
}   // namespace f4m_1422da3e0

// @f4 0x1422da3e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da3f0 {
namespace Scaleform { namespace Render {
class DICommand_Threshold;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3f0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const { return 56; }
} }
}   // namespace f4m_1422da3f0

// @f4 0x1422da3f0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::GetSize   render_drawableimage_queue.h:471
namespace f4m_1422da400 {
namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

struct DICommand_SourceRect {
    unsigned char data[48];
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da400
unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const {
    return 72u;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da400

// @f4 0x1422da400
// Scaleform::Render::DrawableImage::GetSize   render_drawableimage.h:308
namespace f4m_1422da410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x3c];
    int m3c; // +0x3c
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Render_DrawableImage_GetSize(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m3c;
    apArg2->m4 = apArg1->m40;
    return apArg2;
}
}   // namespace f4m_1422da410

// @f4 0x1422da410
// Scaleform::Render::DICommand::GetSourceImages   render_drawableimage_queue.h:145
namespace f4m_1422da420 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_DICommand_GetSourceImages();
};

int BGSActionData::Render_DICommand_GetSourceImages() {
    return 0;
}
}   // namespace f4m_1422da420

// @f4 0x1422da420
// Scaleform::Render::DICommand_Compare::GetSourceImages   render_drawableimage_queue.h:645
namespace f4m_1422da430 {
// src: PC_PDB_2019 0x1422da430
// Reports the source images of a drawable-image compare command: the image
// being compared and the image it is compared against, in that order.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

// The source images of one command, filled in by GetSourceImages.
struct DISourceImages
{
    Image* pImages[2];                   // 0x00
};

class DICommand_SourceRectImpl
{
public:
    int    iCommand;                     // 0x08
    int    iFlags;                       // 0x0c
    Ptr<Image> pImage;                   // 0x10
    int    iRectLeft;                    // 0x18
    int    iRectTop;                     // 0x1c
    int    iRectRight;                   // 0x20
    int    iRectBottom;                  // 0x24
    int    iUnknown28;                   // 0x28
    int    iUnknown2c;                   // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual unsigned int GetSourceImages(DISourceImages* ps) const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

unsigned int DICommand_Compare::GetSourceImages(DISourceImages* ps) const
{
    ps->pImages[0] = pImage;
    ps->pImages[1] = pImageCompare1;
    return 2;
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422da430

// @f4 0x1422da440
// Scaleform::Render::DICommand_CopyPixels::GetSourceImages   render_drawableimage_queue.h:606
namespace f4m_1422da450 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


int Render_DICommand_CopyPixels_GetSourceImages(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    if (apArg1->m30 != 0)
    {
        apArg2->m8 = apArg1->m30;
        return 2;
    }
    return 1;
}
}   // namespace f4m_1422da450

// @f4 0x1422da460
// Scaleform::Render::DICommand_HitTest::GetSourceImages   render_drawableimage_queue.h:804
namespace f4m_1422da470 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct Image;

struct DISourceImages
{
    Image* unknown000;
};

struct DICommand_HitTest
{
    uint8_t unknown000[0x10];
    Image* SecondImage;

    unsigned int Render_DICommand_HitTest_GetSourceImages(DISourceImages* ps) const;
};

unsigned int DICommand_HitTest::Render_DICommand_HitTest_GetSourceImages(DISourceImages* ps) const
{
    if (SecondImage != nullptr)
    {
        ps->unknown000 = SecondImage;
        return 1;
    }
    return 0;
}

}
}
}   // namespace f4m_1422da470

// @f4 0x1422da480
// Scaleform::Render::DICommand_PixelDissolve::GetSourceImages   render_drawableimage_queue.h:977
namespace f4m_1422da490 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


int Render_DICommand_PixelDissolve_GetSourceImages(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    return 1;
}
}   // namespace f4m_1422da490

// @f4 0x1422da490
// Scaleform::Render::DICommand_SourceRect::GetSourceImages   render_drawableimage_queue.h:447
namespace f4m_1422da4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


int Render_DICommand_SourceRect_GetSourceImages(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    return 1;
}
}   // namespace f4m_1422da4a0

// @f4 0x1422da4a0
// Scaleform::Render::DrawableImage::GetTexture   render_drawableimage.cpp:417
namespace f4m_1422da4b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class Texture;
class TextureManager;

class Image
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int unknown018();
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
    virtual Texture* unknown0a8(TextureManager* manager);
};

class DrawableImage
{
public:
    uint8_t unknown000[0x10];
    Texture* texture;
    uint8_t unknown018[0x90];
    Image* image;
};

}
}

Scaleform::Render::Texture* Render_DrawableImage_GetTexture(Scaleform::Render::DrawableImage* object, Scaleform::Render::TextureManager* manager)
{
    if (object->image != NULL && object->image->unknown018() != 0 && object->image->unknown018() != 7)
        return object->image->unknown0a8(manager);
    return object->texture;
}
}   // namespace f4m_1422da4b0

// @f4 0x1422da510
// Scaleform::Render::DICommand_ApplyFilter::GetType   render_drawableimage_queue.h:513
namespace f4m_1422da520 {
// Fixed result: always reports four.
int Render_DICommand_ApplyFilter_GetType()
{
    return 4;
}
}   // namespace f4m_1422da520

// @f4 0x1422da520
// Scaleform::Render::DICommand_Clear::GetType   render_drawableimage_queue.h:423
namespace f4m_1422da530 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Render_DICommand_Clear_GetType()
{
    return 3;
}
}   // namespace f4m_1422da530

// @f4 0x1422da530
// Scaleform::Render::DICommand_ColorTransform::GetType   render_drawableimage_queue.h:628
namespace f4m_1422da540 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int Render_DICommand_ColorTransform_GetType()
{
    return 8;
}
}   // namespace f4m_1422da540

// @f4 0x1422da540
// Scaleform::Render::DICommand_Compare::GetType   render_drawableimage_queue.h:650
namespace f4m_1422da550 {
// Returns the command type of a compare command.
int Render_DICommand_Compare_GetType()
{
    return 9;
}
}   // namespace f4m_1422da550

// @f4 0x1422da550
// Scaleform::Render::DICommand_CopyChannel::GetType   render_drawableimage_queue.h:565
namespace f4m_1422da560 {
// src: PC_PDB_2019 0x1422da560
// Scaleform::Render::DICommand_CreateTexture::GetType() const
// Returns the DICommandType constant for a texture-creation command.
unsigned int Render_DICommand_CopyChannel_GetType()
{
    return 6u;
}
}   // namespace f4m_1422da560

// @f4 0x1422da560
// Scaleform::Render::DICommand_CopyPixels::GetType   render_drawableimage_queue.h:592
namespace f4m_1422da570 {
namespace Scaleform { namespace Render {
enum DICommandType { CopyPixels = 7 };
class DICommand_CopyPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da570
DICommandType DICommand_CopyPixels::GetType() const { return CopyPixels; }
} }
}   // namespace f4m_1422da570

// @f4 0x1422da570
// Scaleform::Render::DICommand_CreateTexture::GetType   render_drawableimage_queue.h:406
namespace f4m_1422da580 {
// Render_DICommand_CreateTexture_GetType: 6 bytes, original name
// Scaleform::Render::DICommand_FillRect::GetType (PC_PDB_2019 0x1422da580).
// Returns the DICommandType enum value for a filled-rectangle command.
int Render_DICommand_CreateTexture_GetType()
{
    return 2;
}
}   // namespace f4m_1422da580

// @f4 0x1422da580
// Scaleform::Render::DICommand_Draw::GetType   render_drawableimage_queue.h:537
namespace f4m_1422da590 {
// The command type ids used by the display-list command enum.
enum DICommandType {
    DICT_Draw = 5
};

// Render_DICommand_Draw_GetType: return the command-type id for a draw command.
int Render_DICommand_Draw_GetType()
{
    return DICT_Draw;
}
}   // namespace f4m_1422da590

// @f4 0x1422da590
// Scaleform::Render::DICommand_FillRect::GetType   render_drawableimage_queue.h:667
namespace f4m_1422da5a0 {
// src: PC_PDB_2019 0x1422da5a0

namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_GetColorBoundsRect = 10
};

struct DICommand {
    virtual ~DICommand() {}
    virtual DICommandType GetType() const = 0;
};

struct DICommand_GetColorBoundsRect : DICommand {
    unsigned long Mask;
    unsigned long SearchColor;
    bool FindColor;
    void* Result;

    virtual DICommandType GetType() const;
};

DICommandType DICommand_GetColorBoundsRect::GetType() const
{
    return DICT_GetColorBoundsRect;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da5a0

// @f4 0x1422da5a0
// Scaleform::Render::DICommand_FloodFill::GetType   render_drawableimage_queue.h:686
namespace f4m_1422da5b0 {
// Render_DICommand_FloodFill_GetType: virtual getter returning the FloodFill command type constant.
// src: PC_PDB_2019 0x1422da5b0
int Render_DICommand_FloodFill_GetType()
{
    return 0xb;
}
}   // namespace f4m_1422da5b0

// @f4 0x1422da5b0
// Scaleform::Render::DICommand_GetColorBoundsRect::GetType   render_drawableimage_queue.h:709
namespace f4m_1422da5c0 {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixels = 12 };
class DICommand_GetPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5c0
DICommandType DICommand_GetPixels::GetType() const { return GetPixels; }
} }
}   // namespace f4m_1422da5c0

// @f4 0x1422da5c0
// Scaleform::Render::DICommand_GetPixel32::GetType   render_drawableimage_queue.h:728
namespace f4m_1422da5d0 {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixel32 = 13 };
class DICommand_GetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5d0
DICommandType DICommand_GetPixel32::GetType() const { return GetPixel32; }
} }
}   // namespace f4m_1422da5d0

// @f4 0x1422da5d0
// Scaleform::Render::DICommand_GetPixels::GetType   render_drawableimage_queue.h:755
namespace f4m_1422da5e0 {
// Returns the DICommandType value 14 (DICommand_HitTest's command type).
int Render_DICommand_GetPixels_GetType()
{
    return 14;
}
}   // namespace f4m_1422da5e0

// @f4 0x1422da5e0
// Scaleform::Render::DICommand_Histogram::GetType   render_drawableimage_queue.h:773
namespace f4m_1422da5f0 {
// Scaleform::Render::DICommand_Histogram::GetType
// Returns the Histogram command type (DICommandType value 15).
// src: PC_PDB_2019 0x1422da5f0
int Render_DICommand_Histogram_GetType()
{
    return 15;
}
}   // namespace f4m_1422da5f0

// @f4 0x1422da5f0
// Scaleform::Render::DICommand_HitTest::GetType   render_drawableimage_queue.h:813
namespace f4m_1422da600 {
// Scaleform::Render::DICommand_Noise::GetType returns the DICommandType
// constant for the noise draw command (value 0x10).
int Render_DICommand_HitTest_GetType()
{
    return 0x10;
}
}   // namespace f4m_1422da600

// @f4 0x1422da600
// Scaleform::Render::DICommand_Merge::GetType   render_drawableimage_queue.h:835
namespace f4m_1422da610 {
// src: PC_PDB_2019 0x1422da610
// Scaleform::Render::DICommand_Merge::GetType
enum DICommandType {
    DICT_Merge = 0x11
};

DICommandType Render_DICommand_Merge_GetType()
{
    return DICT_Merge;
}
}   // namespace f4m_1422da610

// @f4 0x1422da610
// Scaleform::Render::DICommand_Noise::GetType   render_drawableimage_queue.h:856
namespace f4m_1422da620 {
// src: PC_PDB_2019 0x1422da620
// Scaleform::Render::DICommand_PerlinNoise::GetType
enum DICommandType {
    DICT_PerlinNoise = 0x12
};

DICommandType Render_DICommand_Noise_GetType()
{
    return DICT_PerlinNoise;
}
}   // namespace f4m_1422da620

// @f4 0x1422da620
// Scaleform::Render::DICommand_PaletteMap::GetType   render_drawableimage_queue.h:905
namespace f4m_1422da630 {
namespace Scaleform { namespace Render {
enum DICommandType { PaletteMap = 19 };
class DICommand_PaletteMap { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da630
DICommandType DICommand_PaletteMap::GetType() const { return PaletteMap; }
} }
}   // namespace f4m_1422da630

// @f4 0x1422da630
// Scaleform::Render::DICommand_PerlinNoise::GetType   render_drawableimage_queue.h:950
namespace f4m_1422da640 {
// src: PC_PDB_2019 0x1422da640

namespace Scaleform
{
namespace Render
{

enum class DICommandType
{
    Scroll = 0x14,
};

class DICommand_Scroll
{
public:
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

Scaleform::Render::DICommandType Scaleform::Render::DICommand_Scroll::GetType() const
{
    return Scaleform::Render::DICommandType::Scroll;
}
}   // namespace f4m_1422da640

// @f4 0x1422da640
// Scaleform::Render::DICommand_PixelDissolve::GetType   render_drawableimage_queue.h:982
namespace f4m_1422da650 {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_PixelDissolve = 0x15
};

struct DICommand_PixelDissolve {
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da650
Scaleform::Render::DICommandType Scaleform::Render::DICommand_PixelDissolve::GetType() const
{
    return DICT_PixelDissolve;
}
}   // namespace f4m_1422da650

// @f4 0x1422da650
// Scaleform::Render::DICommand_Scroll::GetType   render_drawableimage_queue.h:1048
namespace f4m_1422da660 {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_SetPixels = 0x18
};

class DICommand_SetPixels {
public:
    virtual DICommandType GetType() const;
};

// src: PC_PDB_2019 0x1422da660
DICommandType DICommand_SetPixels::GetType() const
{
    return DICommandType_SetPixels;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da660

// @f4 0x1422da660
// Scaleform::Render::DICommand_SetPixel32::GetType   render_drawableimage_queue.h:1003
namespace f4m_1422da670 {
namespace Scaleform { namespace Render {
enum DICommandType { SetPixel32 = 22 };
class DICommand_SetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da670
DICommandType DICommand_SetPixel32::GetType() const { return SetPixel32; }
} }
}   // namespace f4m_1422da670

// @f4 0x1422da670
// Scaleform::Render::DICommand_SetPixels::GetType   render_drawableimage_queue.h:1029
namespace f4m_1422da680 {
namespace Scaleform { namespace Render {
enum DICommandType { Threshold = 23 };
class DICommand_Threshold { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da680
DICommandType DICommand_Threshold::GetType() const { return Threshold; }
} }
}   // namespace f4m_1422da680

// @f4 0x1422da680
// Scaleform::Render::DICommand_Threshold::GetType   render_drawableimage_queue.h:1071
namespace f4m_1422da690 {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_Threshold = 0x19
};

class DICommand_Threshold {
public:
    virtual DICommandType Render_DICommand_Threshold_GetType() const;
};

// src: PC_PDB_2019 0x1422da690
DICommandType DICommand_Threshold::Render_DICommand_Threshold_GetType() const
{
    return DICommandType_Threshold;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da690

// @f4 0x1422da690
// Scaleform::Render::DrawableImage::GetUse   render_drawableimage.h:307
namespace f4m_1422da6a0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_DrawableImage_GetUse();
};

int BGSActionData::Render_DrawableImage_GetUse() {
    return 0;
}
}   // namespace f4m_1422da6a0

// @f4 0x1422daf10
// Scaleform::Render::DrawableImage::Noise   render_drawableimage.cpp:925
namespace f4m_1422daf20 {
struct Context_1422daf20;

struct ContextVtable_1422daf20
{
    void* unk00;                                          
    void* unk08;                                          
    void* unk10;                                          
    uint8_t (*unk18)(Context_1422daf20* context);         
};

struct AllocBlock_1422daf20
{
    uint8_t unk00[0x70];                                  
    uint8_t unk70;                                        
};

struct InnerC_1422daf20
{
    uint8_t unk00[0x93];                                  
    uint8_t flag;                                         
};

struct InnerB_1422daf20
{
    uint8_t unk00[0x148];                                 
    InnerC_1422daf20* innerC;                             
};

struct MainObj_1422daf20
{
    virtual void unk00();                                 
    virtual void unk08();                                 
    virtual void unk10();                                 
    virtual void unk18();                                 
    uint8_t unk20[0x48];                                  
    AllocBlock_1422daf20* allocator;                      
    uint8_t unk58[0x58];                                  
    InnerB_1422daf20* inner;                              
};

struct Context_1422daf20
{
    const ContextVtable_1422daf20* header;                
    MainObj_1422daf20* obj;                               
    uint32_t a2;                                          
    uint32_t a3;                                          
    uint32_t a4;                                          
    uint32_t a5;                                          
    uint8_t a6;                                           
};

extern uint8_t DAT_142ee6ad0;
extern "C" const ContextVtable_1422daf20 DAT_142ee7690;

extern bool Render_DICommand_ExecuteSWOnAddCommand(Context_1422daf20* context, MainObj_1422daf20* obj);
void* Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Render_DICommandQueue_ExecuteCommandsAndWait(void*);

void Render_DrawableImage_Noise(MainObj_1422daf20* obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint8_t a6)
{
    Context_1422daf20 context;
    context.header = reinterpret_cast<const ContextVtable_1422daf20*>(&DAT_142ee6ad0);
    if (obj != 0)
        obj->unk08();
    context.obj = obj;
    context.a5 = a5;
    context.header = &DAT_142ee7690;
    context.a6 = a6;
    context.a2 = a2;
    context.a3 = a3;
    context.a4 = a4;

    InnerB_1422daf20* inner = obj->inner;
    if (inner != 0 && inner->innerC != 0)
        inner->innerC->flag = 1;

    if (!Render_DICommand_ExecuteSWOnAddCommand(&context, obj))
    {
        AllocBlock_1422daf20* alloc = obj->allocator;
        Context_1422daf20* entry = (Context_1422daf20*)Render_DICommandQueue_allocCommandFromPage((void*)alloc, 0x28, (void*)&alloc->unk70);
        if (entry != 0)
        {
            entry->header = reinterpret_cast<const ContextVtable_1422daf20*>(&DAT_142ee6ad0);
            if (context.obj != 0)
                context.obj->unk08();
            entry->obj = context.obj;
            entry->header = &DAT_142ee7690;
            entry->a2 = context.a2;
            entry->a3 = context.a3;
            entry->a4 = context.a4;
            entry->a5 = context.a5;
            entry->a6 = context.a6;
        }
        uint8_t flags = context.header->unk18(&context);
        if ((flags & 0x10) != 0)
            Render_DICommandQueue_ExecuteCommandsAndWait((void*)obj->allocator);
    }

    MainObj_1422daf20* toRelease = context.obj;
    context.header = reinterpret_cast<const ContextVtable_1422daf20*>(&DAT_142ee6ad0);
    if (toRelease != 0)
        toRelease->unk10();
}
}   // namespace f4m_1422daf20

// @f4 0x1422db060
// Scaleform::Render::DrawableImageContext::OnCapture   render_drawableimage.cpp:74
namespace f4m_1422db070 {
void ContextImpl_Context_Capture(void* ptr);
void Render_DICommandQueue_OnCapture(void* ptr);
void* Render_DrawableImageContext_processTreeRootKillList(void* ptr);

struct Owner_1422db070
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* first;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    void* second;
};

void* Render_DrawableImageContext_OnCapture(Owner_1422db070* owner)
{
    if (owner->first)
        ContextImpl_Context_Capture(owner->first);

    if (owner->second)
        Render_DICommandQueue_OnCapture(owner->second);

    return Render_DrawableImageContext_processTreeRootKillList(reinterpret_cast<char*>(owner) - 0x10);
}
}   // namespace f4m_1422db070

// @f4 0x1422db0a0
// Scaleform::Render::DrawableImageContext::OnNextCapture   render_drawableimage.cpp:83
namespace f4m_1422db0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x160];
    void* m188; // +0x188
};

void ContextImpl_Context_NextCapture(void*, void*, int);
void Render_DICommandQueue_OnNextCapture(void*, void*);

void Render_DrawableImageContext_OnNextCapture(Object* apArg1, void* apArg2)
{
    if (apArg1->m20 != 0)
    {
        ContextImpl_Context_NextCapture(apArg1->m20, apArg2, 0);
    }
    if (apArg1->m188 != 0)
    {
        Render_DICommandQueue_OnNextCapture(apArg1->m188, apArg2);
    }
}
}   // namespace f4m_1422db0b0

// @f4 0x1422db0e0
// Scaleform::Render::DrawableImageContext::OnShutdown   render_drawableimage.cpp:91
namespace f4m_1422db0f0 {
struct Owner_1422db0f0;

void Render_DICommandQueue_ExecuteCommandsAndWait(void* resource);
void Render_DICommandQueue_DiscardCommands(void* resource);
void Scaleform_RefCountImpl_Release(void* resource);
void* Render_DrawableImageContext_processTreeRootKillList(void*);
void ContextImpl_Context_dtor(void* handle);
void ContextImpl_Context_Shutdown(void* handle, uint32_t flags);

struct Owner_1422db0f0 {
    uint8_t unk00[0x20];
    void* handle;             
    uint8_t unk28[0x110];
    void* unk138;             
    uint8_t unk140[0x48];
    void* resource;           
};

void Render_DrawableImageContext_OnShutdown(Owner_1422db0f0* owner, bool release)
{
    void* resource = owner->resource;
    bool doRelease = release;
    if (resource) {
        if (release)
            Render_DICommandQueue_ExecuteCommandsAndWait(resource);
        else
            Render_DICommandQueue_DiscardCommands(resource);
        resource = owner->resource;
        if (resource)
            Scaleform_RefCountImpl_Release(resource);
        owner->resource = 0;
    }

    owner->unk138 = 0;
    if (owner->handle) {
        Render_DrawableImageContext_processTreeRootKillList((void*)((Owner_1422db0f0*)((uint8_t*)owner - 0x10)));
        void* handle = owner->handle;
        if (doRelease) {
            ContextImpl_Context_dtor(handle);
            owner->handle = 0;
        } else {
            ContextImpl_Context_Shutdown(handle, 0);
        }
    }
}
}   // namespace f4m_1422db0f0

// @f4 0x1422db5d0
// Scaleform::ArrayData<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1422db5e0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422db5e0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::PushBack(Render::TreeRoot* const& val);
}
}   // namespace f4m_1422db5e0

// @f4 0x1422db650
// Scaleform::Render::ShapeDataFloatMP::RectanglePath   render_shapedatafloatmp.h:70
namespace f4m_1422db660 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Stat, class Policy> class Array;

namespace Render {

template <class Container>
class ShapeDataFloatTempl
{
public:
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void EndPath();
    void ClosePath()
    {
        if (LastX != StartX || LastY != StartY)
            LineTo(StartX, StartY);
    }

    char pad00[0x54];
    float StartX;       // 0x54
    float StartY;       // 0x58
    float LastX;        // 0x5c
    float LastY;        // 0x60
};

typedef ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> > ShapeDataFloat;

class ShapeDataFloatMP
{
public:
    void RectanglePath(float x1, float y1, float x2, float y2);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422db660
void ShapeDataFloatMP::RectanglePath(float x1, float y1, float x2, float y2)
{
    pData->MoveTo(x1, y1);
    pData->LineTo(x2, y1);
    pData->LineTo(x2, y2);
    pData->LineTo(x1, y2);
    pData->ClosePath();
    pData->EndPath();
}

}}
}   // namespace f4m_1422db660

// @f4 0x1422db880
// Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422db890 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
class TreeRoot;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422db890
template <>
void ArrayDataBase<Scaleform::Render::TreeRoot*, AllocatorLH<Scaleform::Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::TreeRoot*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::TreeRoot**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TreeRoot**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422db890

// @f4 0x1422db920
// Scaleform::ArrayData<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1422db930 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422db930
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1422db930

// @f4 0x1422db9a0
// Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *,Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422db9b0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_1422db9b0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422db9b0

// @f4 0x1422dc0e0
// Scaleform::Render::DrawableImage::TextureLost   render_drawableimage.cpp:440
namespace f4m_1422dc0f0 {
struct Owner_1422dc0f0
{
    uint8_t unk00[0xb8];
    void* unkB8;
};

struct Handler_1422dc0f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

void Render_DrawableImage_TextureLost(Owner_1422dc0f0* owner, int mode)
{
    if (mode == 1)
    {
        Handler_1422dc0f0* handler = (Handler_1422dc0f0*)owner->unkB8;
        if (handler != 0)
            handler->unk10();
        owner->unkB8 = 0;
    }
}
}   // namespace f4m_1422dc0f0

// @f4 0x1422dc4c0
// Scaleform::Render::DrawableImage::createTextureFromManager   render_drawableimage.cpp:380
namespace f4m_1422dc4d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::createTextureFromManager
//      Kernel/SF_Alg.h (Max, UpperPowerOfTwo)
// src: PC_PDB_2019 0x1422dc4d0

namespace Scaleform {

typedef unsigned int   UInt32;
typedef unsigned short UInt16;

namespace Alg
{
    template<typename T> inline const T Max(const T a, const T b) { return (a < b) ? b : a; }
    template<typename T> inline const T UpperPowerOfTwo(T val)
    {
        T n(1);
        while (n < val)
            n *= T(2);
        return n;
    }
    template<> inline const UInt32 UpperPowerOfTwo(UInt32 val)
    {
        val--;
        val |= val >> 1;
        val |= val >> 2;
        val |= val >> 4;
        val |= val >> 8;
        val |= val >> 16;
        val++;
        return val;
    }
}

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
};

namespace Render {

typedef int ImageFormat;

enum ImageUse
{
    ImageUse_RenderTarget    = 0x0080,
    ImageUse_MapRenderThread = 0x0400
};

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    void SetWidth(T w) { Width = w; }
    void SetHeight(T h) { Height = h; }
};
typedef Size<UInt32> ImageSize;

class RenderTarget { public: virtual void r0(); virtual void r1(); virtual void Release(); };
class Image;
class ImageBase;
class Texture;

class TextureManager
{
public:
    virtual void t0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size,
                                   unsigned use, ImageBase* pimage, Image* image = 0);
    virtual void t2(); virtual void t3();
    virtual bool IsNonPow2Supported(ImageFormat format, UInt16 use);
    virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9();
    virtual void t10(); virtual void t11(); virtual void t12();
    virtual ImageFormat GetDrawableImageFormat();
};

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil);
};

class ImageBase { public: virtual ~ImageBase(); };

class Image : public ImageBase
{
public:
    char pad[0x20];
    void initTexture_NoAddRef(Texture* ptexture);
};

class DrawableImage : public Image
{
public:
    char        listNode[16];
    ImageFormat Format;
    ImageSize   ISize;
    char        pad1[0xa8 - 0x44];
    Ptr<ImageBase>   pDelegateImage;
    char        pad2[8];
    Ptr<RenderTarget> pRT;
    char        pad3[16];
    bool createTextureFromManager(HAL* phal, TextureManager* tmanager);
};

bool DrawableImage::createTextureFromManager(HAL* phal, TextureManager* tmanager)
{
    ImageSize texSize = ImageSize(Alg::Max<unsigned>(ISize.Width, 1u), Alg::Max<unsigned>(ISize.Height, 1u));

    bool forcePOT = !tmanager->IsNonPow2Supported(tmanager->GetDrawableImageFormat(), ImageUse_RenderTarget|ImageUse_MapRenderThread);

    if (forcePOT)
    {
        texSize.SetWidth(Alg::UpperPowerOfTwo(texSize.Width));
        texSize.SetHeight(Alg::UpperPowerOfTwo(texSize.Height));
    }

    Texture* texture =
        tmanager->CreateTexture(Format, 1, texSize,
                                ImageUse_RenderTarget|ImageUse_MapRenderThread,
                                pDelegateImage ? pDelegateImage.GetPtr() : this);
    if (!texture)
        return false;
    initTexture_NoAddRef(texture);

    pRT = *phal->CreateRenderTarget(texture, false);
    if (!pRT)
        return false;

    return true;
}

}}
}   // namespace f4m_1422dc4d0

// @f4 0x1422dcac0
// Scaleform::Render::DrawableImage::getMappedData   render_drawableimage.cpp:623
namespace f4m_1422dcad0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x67];
    Object2* mc0; // +0xc0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned char ma; // +0xa
};

unsigned char Render_FenceImpl_IsPending(void*, int);
void Render_Fence_Release(void*);
void Render_FenceImpl_WaitFence(void*, int);

void* Render_DrawableImage_getMappedData(Object* apArg1)
{
    if (apArg1->mc0 != 0)
    {
        if (apArg1->mc0->ma != 0)
        {
            if (apArg1->mc0->m0 != 0)
            {
                if ((Render_FenceImpl_IsPending(apArg1->mc0->m0, 1)) != 0)
                {
                    if (apArg1->mc0->ma != 0)
                    {
                        if (apArg1->mc0->m0 != 0)
                        {
                            Render_FenceImpl_WaitFence(apArg1->mc0->m0, 1);
                        }
                    }
                }
            }
        }
    }
    if (apArg1->mc0 != 0)
    {
        Render_Fence_Release(apArg1->mc0);
    }
    apArg1->mc0 = 0;
    return &apArg1->m58;
}
}   // namespace f4m_1422dcad0

// @f4 0x1422dcdc0
// Scaleform::Render::DrawableImage::isMapped   render_drawableimage.cpp:333
namespace f4m_1422dcdd0 {
// src: PC_PDB_2019 0x1422dcdd0
// Scaleform::Render::DrawableImage::isMapped
// Tells whether the image currently holds mapped system memory.

namespace Scaleform
{
namespace Render
{
    class DrawableImage
    {
    protected:
        bool isMapped() const;

    private:
        // The Render::Image base and the DrawableImage list node that precede the
        // state word in the object; this accessor reads only the state word.
        unsigned char m_inheritedState[0x44];
        volatile unsigned int DrawableImageState;   // 0x44
    };
}
}

bool Scaleform::Render::DrawableImage::isMapped() const
{
    return (DrawableImageState & 3) != 0;
}
}   // namespace f4m_1422dcdd0

// @f4 0x1422dd200
// Scaleform::Render::DrawableImage::updateRenderTargetRT   render_drawableimage.cpp:576
namespace f4m_1422dd210 {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

// Stand-in for the render manager. The two virtual functions used here occupy
// vftable slots 14 (0x70) and 15 (0x78).
struct RenderManager {
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void invalidateSurfaces() {}
    virtual void updateRenderTargetSurface(void* surface, void* info) {}
};

struct CommandQueue {
    char reserved[0x70];
    char lock[0x28];
};

// Object at DrawableImageContext + 0x150; slot 2 fills in the render info.
struct RenderInfoProvider {
    virtual void p00() {}
    virtual void p01() {}
    virtual void getRenderInfo(void* rifs) {}
};

struct DrawableImageContext {
    char reserved0[0x150];
    RenderInfoProvider* provider;
    char reserved1[0x48];
    void* override0;
    void* override1;
    void* override2;
    void* override3;
};

struct RenderTarget {
    char reserved[0x20];
    void* surface;
};

struct RenderInfo {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
};

namespace Scaleform { namespace Render {

struct DrawableImage {
    char reserved0[0x10];
    RenderManager* volatile pManager;         // 0x10
    char reserved1[0x2c];
    volatile uint32_t DrawableImageState;     // 0x44
    char reserved2[0x8];
    CommandQueue* pQueue;                     // 0x50
    char reserved3[0x58];
    DrawableImageContext* pContext;           // 0xb0
    RenderTarget* pRT;                        // 0xb8
    char reserved4[0x40];

    // src: PC_PDB_2019 0x1422dd210
protected: void updateRenderTargetRT();
};

void DrawableImage::updateRenderTargetRT()
{
    if (!this->pManager)
        return;

    CommandQueue* queue = this->pQueue;
    EnterCriticalSection(&queue->lock);
    if (this->DrawableImageState & 3u) {
        if (this->pManager) {
            this->pManager->invalidateSurfaces();
            this->DrawableImageState &= ~3u;
        }
    }
    LeaveCriticalSection(&queue->lock);

    DrawableImageContext* context = this->pContext;
    RenderInfo rifs = {};
    RenderInfo* info = &rifs;
    context->provider->getRenderInfo(info);
    if (context->override0)
        info->f0 = context->override0;
    if (context->override1)
        info->f1 = context->override1;
    if (context->override2)
        info->f2 = context->override2;
    if (context->override3)
        info->f3 = context->override3;

    this->pManager->updateRenderTargetSurface(this->pRT->surface, info->f1);
}

} }
}   // namespace f4m_1422dd210

// @f4 0x142b24120
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b24130 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24130

// @f4 0x142b24160
// `dynamic initializer for 'Scaleform::Render::Matrix4x4<float>::Identity''   sf_array.h:100
namespace f4m_142b24170 {
struct Matrix_142b24170 {
    float m[4][4];
};
extern Matrix_142b24170 Render_Matrix4x4_Identity;

// Sets the global matrix at 0x1465819b0 to the identity.
void init_Identity_2()
{
    memset(&Render_Matrix4x4_Identity, 0, sizeof(Render_Matrix4x4_Identity));
    Render_Matrix4x4_Identity.m[0][0] = 1.0f;
    Render_Matrix4x4_Identity.m[1][1] = 1.0f;
    Render_Matrix4x4_Identity.m[2][2] = 1.0f;
    Render_Matrix4x4_Identity.m[3][3] = 1.0f;
}
}   // namespace f4m_142b24170
