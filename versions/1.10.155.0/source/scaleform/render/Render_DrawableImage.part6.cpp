#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>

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
