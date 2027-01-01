#include "f4_common.h"
#include <string.h>

// @f4 0x142413e60
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::findFocus   as3_obj_gfx_focusmanager.cpp:149
namespace f4m_142413e70 {
// src: PC_PDB_2019 0x142413e70 (function name, parameter names and the locals focusInfo, ke, focusGroup, bRect and mb)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
struct AllocInfo;

// src: PDB 1.10.155 (class and its slots up to GetAllocHeap)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(unsigned __int64, void*) = 0;
    virtual void DestroyArena(unsigned __int64) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(unsigned __int64) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
    virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    virtual void* Realloc(void*, unsigned __int64) = 0;
    virtual void Free(void*) = 0;
    virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    virtual MemoryHeap* GetAllocHeap(const void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, Free, GetHeapByAddress)
class Memory
{
public:
    static void Free(void* block) { return Scaleform_Memory_pGlobalHeap->Free(block); }
    static MemoryHeap* GetHeapByAddress(const void* address) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(address); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* block) { Memory::Free(block); }
};

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the comparison, the assignments,
// Clear, GetPtr, operator->, the conversion to a pointer); the library forces every member inline
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;

public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    __forceinline Ptr(const Ptr<Elem>& peer)
    {
        if (peer.pObject)
            peer.pObject->AddRef();
        pObject = peer.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    __forceinline bool operator!=(const Ptr& peer) const { return pObject != peer.pObject; }

    __forceinline const Ptr<Elem>& operator=(Elem* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }
    __forceinline const Ptr<Elem>& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }

    __forceinline void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }

    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
};

// src: PDB 1.10.155 (class, member RefCount, the virtual destructor, GetRefCount)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();

    int GetRefCount() const { return RefCount; }
};

// src: PDB 1.10.155 (class, base, AddRef, Release); the library forces AddRef inline
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    __forceinline void AddRef() const { RefCount++; }
    void Release() const;
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy, the virtual destructor, CreateWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
    WeakPtrProxy* CreateWeakProxy() const;
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
protected:
    volatile int RefCount;

public:
    virtual ~RefCountImplCore();
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, IsAlive, GetObjectA, AddRef, Release); the library
// forces IsAlive, AddRef and Release inline
class WeakPtrProxy : public NewOverrideBase<2>
{
public:
    __forceinline bool IsAlive() const { return (pObject != 0); }

    RefCountWeakSupportImpl* GetObjectA() const { return pObject; }

    __forceinline void AddRef()
    {
        RefCount++;
    }

    __forceinline void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }

private:
    int RefCount;
    RefCountWeakSupportImpl* pObject;
};

// src: PDB 1.10.155 (class template, member pProxy, the assignments, the conversion to a strong pointer,
// GetObjectThroughProxy); the library forces the assignments and GetObjectThroughProxy inline
template <class Referent>
class WeakPtr
{
public:
    __forceinline void operator=(Referent* object)
    {
        if (object)
        {
            pProxy = *object->CreateWeakProxy();
        }
        else
        {
            pProxy.Clear();
        }
    }

    __forceinline void operator=(const Ptr<Referent>& strong)
    {
        operator=(strong.GetPtr());
    }

    inline operator Ptr<Referent>() const
    {
        return Ptr<Referent>(GetObjectThroughProxy());
    }

private:
    // an object that is still being destroyed reads as no object; a proxy whose object went away is dropped
    __forceinline Referent* GetObjectThroughProxy() const
    {
        Referent* alive = 0;

        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                alive = (Referent*)pProxy->GetObjectA();
                if (alive->GetRefCount() == 0)
                    alive = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return alive;
    }

    mutable Ptr<WeakPtrProxy> pProxy;
};

// src: PDB 1.10.155 (struct, member Capacity, the constructor)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

private:
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (class template, Free)
template <int StatTag>
class AllocatorBaseDH
{
public:
    static void Free(void* block)
    {
        Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, DestructArray with its parameter names); the last element is destroyed first
template <class Elem>
class ConstructorMov
{
public:
    static void DestructArray(Elem* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 done = 0; done < count; ++done, --p)
            p->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorDH : AllocatorBaseDH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor); the element
// type's name is our own word
template <class Elem, class MemoryOps, class GrowthPolicy>
struct ArrayDataBase
{
    typedef Elem ItemType;

    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        MemoryOps::DestructArray(Data, Size);
        MemoryOps::Free(Data);
    }

    Elem* Data;
    unsigned __int64 Size;
    GrowthPolicy Policy;
};

// src: PDB 1.10.155 (struct template, base, member pHeap, the constructor from a heap)
template <class Elem, class MemoryOps, class GrowthPolicy>
struct ArrayDataDH : ArrayDataBase<Elem, MemoryOps, GrowthPolicy>
{
    ArrayDataDH(MemoryHeap* arrayHeap)
        : ArrayDataBase<Elem, MemoryOps, GrowthPolicy>(), pHeap(arrayHeap) {}

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, member Data, the constructor from a heap, GetSize, operator[])
template <class Storage>
class ArrayBase
{
public:
    ArrayBase(MemoryHeap* arrayHeap)
        : Data(arrayHeap) {}

    unsigned __int64 GetSize() const { return Data.Size; }

    typename Storage::ItemType& operator[](unsigned __int64 position)
    {
        return Data.Data[position];
    }

protected:
    Storage Data;
};

// src: PDB 1.10.155 (class template, base, the constructor from a heap)
template <class Elem, int StatTag, class GrowthPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, GrowthPolicy> >
{
public:
    ArrayDH(MemoryHeap* arrayHeap)
        : ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, GrowthPolicy> >(arrayHeap) {}
};

// src: PDB 1.10.155 (class, member States, the constructor, IsShiftPressed, SetShiftPressed); the shift bit is 0x01
// (a literal, the PDB lacks the enumerator)
class KeyModifiers
{
public:
    unsigned char States;

    KeyModifiers() : States(0) {}

    bool IsShiftPressed() const { return (States & 0x01) != 0; }
    void SetShiftPressed(bool pressed = true) { (pressed) ? States |= 0x01 : States &= ~0x01; }
};

// src: PDB 1.10.155 (class, the key codes this text uses)
class Key
{
public:
    enum Code
    {
        Tab = 9,
        Left = 0x25,
        Up = 0x26,
        Right = 0x27,
        Down = 0x28
    };
};

// src: PDB 1.10.155 (function name, parameter names); the library's string compare forwards to the C library's
inline int SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}

namespace Render
{
// src: PDB 1.10.155 (class template, members)
template <class Coord>
class RectData
{
public:
    Coord x1, y1, x2, y2;
};

// src: PDB 1.10.155 (members; 16-byte alignment on the first member as the library declares it)
template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

// src: PDB 1.10.155 (class template, base, the no-init enumeration, the constructors, SetRect)
template <class Coord>
class Rect : public RectData<Coord>
{
public:
    using RectData<Coord>::x1;
    using RectData<Coord>::y1;
    using RectData<Coord>::x2;
    using RectData<Coord>::y2;

    enum NoInitType { NoInit };

    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(NoInitType) {}
    inline Rect(const Rect<Coord>& other) { SetRect(other); }

    inline void SetRect(Coord left, Coord top, Coord right, Coord bottom) { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Rect<Coord>& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }
};

// src: PDB 1.10.155 (class template, member)
template <class Coord>
class Matrix2x4Data
{
public:
    Coord M[2][4];
};

// src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

// src: PDB 1.10.155 (class template, base, the identity constructor, the copy constructor, SetMatrix, SetIdentity,
// both EncloseTransform forms)
template <class Coord>
class Matrix2x4 : public Matrix2x4Data<Coord>
{
public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4& source);

    inline void SetMatrix(const Matrix2x4& source);
    void SetIdentity();

    void EncloseTransform(Rect<Coord>*, const Rect<Coord>&) const;
    Rect<Coord> EncloseTransform(const Rect<Coord>& r) const;
};

// the library defines these after the class template
// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>::Matrix2x4()
{
    SetIdentity();
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>::Matrix2x4(const Matrix2x4<Coord>& source)
{
    SetMatrix(source);
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline void Matrix2x4<Coord>::SetMatrix(const Matrix2x4<Coord>& source)
{
    this->M[0][0] = source.M[0][0];
    this->M[0][1] = source.M[0][1];
    this->M[0][2] = source.M[0][2];
    this->M[0][3] = source.M[0][3];
    this->M[1][0] = source.M[1][0];
    this->M[1][1] = source.M[1][1];
    this->M[1][2] = source.M[1][2];
    this->M[1][3] = source.M[1][3];
}

// src: PC_PDB_2019 0x142093170 (function name, parameter name)
// the bounds of the transformed rectangle, through the out-of-line form
template <class Coord>
inline Rect<Coord> Matrix2x4<Coord>::EncloseTransform(const Rect<Coord>& r) const
{
    Rect<Coord> bounds(Rect<Coord>::NoInit);
    EncloseTransform(&bounds, r);
    return bounds;
}

// the identity: ones on the diagonal
template <class Coord>
void Matrix2x4<Coord>::SetIdentity()
{
    this->M[0][0] = 1.0f;
    this->M[0][1] = 0.0f;
    this->M[0][2] = 0.0f;
    this->M[0][3] = 0.0f;
    this->M[1][0] = 0.0f;
    this->M[1][1] = 1.0f;
    this->M[1][2] = 0.0f;
    this->M[1][3] = 0.0f;
}

namespace ContextImpl
{
class EntryChange;

// src: PDB 1.10.155 (class, the member unions of the list links and the reference count, Release, destroyHelper); the
// members after them are one gap
class Entry
{
protected:
    union
    {
        Entry* pPrev;
        EntryChange* pChange;
    };
    union
    {
        Entry* pNext;
        unsigned __int64 RefCount;
    };

    void destroyHelper();

public:
    inline void Release() { if (--RefCount == 0) destroyHelper(); }
};
}

// src: PDB 1.10.155 (class, base)
class TreeNode : public ContextImpl::Entry
{
};

// src: PDB 1.10.155 (class, base)
class TreeShape : public TreeNode
{
};
}

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members)
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base, operator== with a C string)
class ASString : public ASConstString
{
public:
    bool operator==(const char* text) const
    {
        return SFstrcmp(pNode->pData, text) == 0;
    }
};

class DisplayObject;
class InteractiveObject;
class Sprite;
class MovieImpl;
class AvmDisplayObjBase;
class AvmInteractiveObjBase;

// src: PDB 1.10.155 (class, base, members RefCount and pCharacter, the friends, the destructor, AddRef, Release); the
// library forces Release inline
class CharacterHandle : public NewOverrideBase<322>
{
    friend class DisplayObject;
    friend class InteractiveObject;
    friend class Sprite;

    int RefCount;
    DisplayObject* pCharacter;

public:
    ~CharacterHandle();

    void AddRef() { RefCount++; }
    __forceinline void Release(unsigned = 0)
    {
        RefCount--;
        if (RefCount <= 0)
            delete this;
    }
};

// src: PDB 1.10.155 (struct, members, the constructor from a heap with its parameter name, GetThis)
struct FocusGroupDescr
{
    Ptr<Render::TreeShape> FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, 327, ArrayDefaultPolicy> TabableArray;
    mutable WeakPtr<InteractiveObject> LastFocused;
    Ptr<CharacterHandle> ModalClip;
    unsigned long LastFocusKeyCode;
    Render::Rect<float> LastFocusedRect;
    bool FocusRectShown;
    unsigned char TabableArrayStatus;

    FocusGroupDescr(MemoryHeap* heap = NULL)
        : TabableArray((!heap) ? Memory::GetHeapByAddress(GetThis()) : heap),
          LastFocusKeyCode(0), FocusRectShown(false), TabableArrayStatus(0) {}

private:
    FocusGroupDescr* GetThis() { return this; }
};

// src: PDB 1.10.155 (struct, base, members, the constructor)
struct ProcessFocusKeyInfo : public NewOverrideBase<327>
{
    FocusGroupDescr* pFocusGroup;
    Ptr<InteractiveObject> CurFocused;
    int CurFocusIdx;
    Render::Rect<float> Prev_aRect;
    unsigned long PrevKeyCode;
    unsigned long KeyCode;
    unsigned char KeyboardIndex;
    unsigned char KeysState;
    bool ManualFocus;
    bool InclFocusEnabled;
    bool Initialized;

    ProcessFocusKeyInfo() : pFocusGroup(NULL), CurFocusIdx(-1), PrevKeyCode(0), KeyCode(0),
        KeyboardIndex(0), KeysState(0), ManualFocus(false), InclFocusEnabled(false),
        Initialized(false) {}
};

// src: PDB 1.10.155 (class, struct KeyEntry with its members)
class InputEventsQueueEntry
{
public:
    struct KeyEntry
    {
        unsigned long WcharCode;
        unsigned long Code;
        unsigned char AsciiCode;
        unsigned char KeysState;
        unsigned char KeyboardIndex;
        bool KeyIsDown;
    };
};

// src: PDB 1.10.155 (class, base, the event type this text uses)
class Event : public NewOverrideBase<2>
{
public:
    enum EventType
    {
        KeyDown = 5
    };
};

// src: PDB 1.10.155 (class, members pHeap, FocusGroups, FocusGroupsCnt and FocusGroupIndexes, GetMovieHeap,
// InitFocusKeyInfo, ProcessFocusKey, GetFocusGroup and GetFocusedCharacter with their parameter names, GetModalClip);
// the other members are gaps
class MovieImpl
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }

    void InitFocusKeyInfo(ProcessFocusKeyInfo*, const InputEventsQueueEntry::KeyEntry&, bool, FocusGroupDescr* = NULL);
    void ProcessFocusKey(Event::EventType, const InputEventsQueueEntry::KeyEntry&, ProcessFocusKeyInfo*);

protected:
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx)
    {
        return FocusGroups[FocusGroupIndexes[controllerIdx]];
    }

public:
    Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx)
    {
        return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
    }

    Sprite* GetModalClip(unsigned);

    unsigned char unknown000[0x40];
    MemoryHeap* pHeap;
    unsigned char unknown048[0x2908];
    FocusGroupDescr FocusGroups[16];
    unsigned FocusGroupsCnt;
    unsigned char FocusGroupIndexes[16];
};

// src: PDB 1.10.155 (class, base, member pMovieImpl, GetMovieImpl); the library forces the accessor inline
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
protected:
    MovieImpl* pMovieImpl;

public:
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

// src: PDB 1.10.155 (class template, the virtual destructor)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (class, bases, member AvmObjOffset, the slots up to OnEventUnload, GetLevelMatrix in both forms,
// GetAvmObjImpl); the slots are unnamed and the other members are one gap
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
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
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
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
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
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

    void GetLevelMatrix(Render::Matrix2x4<float>*) const;
    Render::Matrix2x4<float> GetLevelMatrix() const { Render::Matrix2x4<float> level; GetLevelMatrix(&level); return level; }

    AvmDisplayObjBase* GetAvmObjImpl();

protected:
    unsigned char unknown020[0x4d];
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, base, member pNameHandle, CreateCharacterHandle, GetCharacterHandle); the library forces
// GetCharacterHandle inline
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle> pNameHandle;

    CharacterHandle* CreateCharacterHandle() const;

public:
    __forceinline CharacterHandle* GetCharacterHandle() const
    {
        if (!pNameHandle)
            return CreateCharacterHandle();
        return pNameHandle;
    }
};

// src: PDB 1.10.155 (class, base, the slots up to GetFocusRect, IsFocusAllowed in both forms, IsTabable); the other
// slots are unnamed
class InteractiveObject : public DisplayObject
{
public:
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual bool IsFocusAllowed(MovieImpl*, unsigned) const;
    virtual bool IsFocusAllowed(MovieImpl*, unsigned);
    virtual bool IsTabable() const;
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual Render::Rect<float> GetFocusRect() const;
};

// src: PDB 1.10.155 (class, base)
class DisplayObjContainer : public InteractiveObject
{
};

// src: PDB 1.10.155 (class, base)
class Sprite : public DisplayObjContainer
{
};

// src: PDB 1.10.155 (function name)
// the library defines it after the classes, forced inline
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, the virtual destructor, ToAvmInteractiveObjBase)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};

namespace AS3
{
class Value;
class Traits;
class VM;
class ASRefCountCollector;
class STPtr;

template <int Id>
class RefCountCollector;

template <class Pointee>
class APtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the destructor, the assignment from a pointer, SetPtr with its
// parameter name, GetPtr, operator*, operator->, the conversion to a pointer); a pointer with its low bit set holds no
// reference
template <class Pointee>
class SPtr
{
public:
    ~SPtr() { Release(); }

    SPtr& operator=(Pointee* newObject)
    {
        return SetPtr(newObject);
    }

    SPtr& SetPtr(Pointee* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();

            pObject = p;
        }

        return *this;
    }

    Pointee* operator->() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    Pointee* GetPtr() const { return pObject; }
    operator Pointee*() const { return pObject; }

private:
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before pVM are one gap
class Traits : public GASRefCountBase
{
public:
    VM& GetVM() const { return *pVM; }

private:
    unsigned char unknown028[0x58];
    VM* pVM;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM); the members after pTraits are one gap
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }

    VM& GetVM() const;

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// the library defines this after the traits class
// src: PDB 1.10.155 (function name)
inline VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}

// src: PDB 1.10.155 (class); the members are one gap
class VM
{
    unsigned char unknown000[0x2d0];
};

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, base)
class Class : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, member pDispObj); the member before it is one gap
class DisplayObject : public fl_events::EventDispatcher
{
public:
    unsigned char unknown058[0x8];
    Ptr<GFx::DisplayObject> pDispObj;
};

// src: PDB 1.10.155 (class, base, GetIntObj)
class InteractiveObject : public DisplayObject
{
public:
    GFx::InteractiveObject* GetIntObj()
    {
        return static_cast<GFx::InteractiveObject*>(pDispObj.GetPtr());
    }
};

// src: PDB 1.10.155 (class, base)
class DisplayObjectContainer : public InteractiveObject
{
};
}
}

class MovieRoot;

// src: PDB 1.10.155 (class, base, members pMovieRoot and ExtensionsEnabled, GetMovieImpl, GetHeap); the members
// between are one gap
class ASVM : public VM
{
protected:
    MovieRoot* pMovieRoot;

public:
    unsigned char unknown2d8[0xe8];
    bool ExtensionsEnabled;

    inline GFx::MovieImpl* GetMovieImpl() const;
    inline MemoryHeap* GetHeap() const;
};

// src: PDB 1.10.155 (class, base, GetMovieHeap); the library forces GetMovieHeap inline
class MovieRoot : public ASMovieRootBase
{
public:
    __forceinline MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }
};

// the library defines these after the movie root class
// src: PDB 1.10.155 (function name)
GFx::MovieImpl* ASVM::GetMovieImpl() const
{
    return pMovieRoot->GetMovieImpl();
}

// src: PDB 1.10.155 (function name)
MemoryHeap* ASVM::GetHeap() const
{
    return pMovieRoot->GetMovieHeap();
}

class VMAppDomain;

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, GetAS3Obj)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;

public:
    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
};

// src: PDB 1.10.155 (GetAS3Obj); the library forces it inline and defines it after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;
    holder.ptr = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (holder.bits & 1)
        holder.bits -= 1;
    return holder.ptr;
}

// src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags, GetAS3IntObj)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
    unsigned char MouseOverCnt;
    unsigned char Flags;

public:
    Instances::fl_display::InteractiveObject* GetAS3IntObj() const
    {
        return static_cast<Instances::fl_display::InteractiveObject*>(GetAS3Obj());
    }
};

// src: PC_PDB_2019 0x1420d8a30 (function name, parameter name)
// the script interface of an interactive object; the library forces it inline
__forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (!po)
        return NULL;
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

namespace Classes
{
namespace fl_gfx
{
// src: PDB 1.10.155 (class, base, findFocus)
class FocusManager : public Class
{
public:
    void findFocus(SPtr<Instances::fl_display::InteractiveObject>& result, const ASString& keyToSimulate, Instances::fl_display::DisplayObjectContainer* parentMovie, bool loop, Instances::fl_display::InteractiveObject* startFromMovie, bool includeFocusEnabledChars, unsigned long controllerIdx);
};

// src: PC_PDB_2019 0x142413e70
// written after the Scaleform GFx 4.3 source (4.2 has the same text)
void FocusManager::findFocus(SPtr<Instances::fl_display::InteractiveObject>& result, const ASString& keyToSimulate, Instances::fl_display::DisplayObjectContainer* parentMovie, bool loop, Instances::fl_display::InteractiveObject* startFromMovie, bool includeFocusEnabledChars, unsigned long controllerIdx)
{
    ASVM& avm = static_cast<ASVM&>(GetVM());
    if (avm.ExtensionsEnabled)
    {
        MovieImpl* movie = avm.GetMovieImpl();
        Ptr<GFx::InteractiveObject> startObject;
        if (startFromMovie)
        {
            startObject = startFromMovie->GetIntObj();
        }
        else
            startObject = movie->GetFocusedCharacter(controllerIdx).GetPtr();

        short simulatedKey;
        KeyModifiers modifiers;
        if (keyToSimulate == "up")
            simulatedKey = Key::Up;
        else if (keyToSimulate == "down")
            simulatedKey = Key::Down;
        else if (keyToSimulate == "left")
            simulatedKey = Key::Left;
        else if (keyToSimulate == "right")
            simulatedKey = Key::Right;
        else if (keyToSimulate == "tab")
            simulatedKey = Key::Tab;
        else if (keyToSimulate == "shifttab")
        {
            simulatedKey = Key::Tab;
            modifiers.SetShiftPressed(true);
        }
        else
        {
            // an unknown key name is not reported: focus handlers pass every key they do not handle here
            return;
        }

        Ptr<GFx::InteractiveObject> panel;
        if (parentMovie)
        {
            panel = parentMovie->GetIntObj();
        }
        else
        {
            // no parent given: the modal clip bounds the search
            panel = movie->GetModalClip(controllerIdx);
        }

        ProcessFocusKeyInfo focusInfo;
        InputEventsQueueEntry::KeyEntry ke;
        ke.KeyboardIndex = (unsigned char)controllerIdx;
        ke.Code = simulatedKey;
        ke.KeysState = modifiers.States;
        FocusGroupDescr focusGroup(avm.GetHeap());
        focusGroup.ModalClip = (panel) ? panel->GetCharacterHandle() : NULL;
        focusGroup.LastFocused = startObject;
        movie->InitFocusKeyInfo(&focusInfo, ke, includeFocusEnabledChars, &focusGroup);
        focusInfo.ManualFocus = true;
        movie->ProcessFocusKey(Event::KeyDown, ke, &focusInfo);
        if (focusInfo.CurFocused && focusInfo.CurFocused != startObject)
        {
            result = ToAvmInteractiveObj(focusInfo.CurFocused)->GetAS3IntObj();
        }
        else
        {
            if (!loop || focusGroup.TabableArray.GetSize() == 0)
            {
                result = NULL;
            }
            else
            {
                if (simulatedKey == Key::Tab)
                {
                    if (!modifiers.IsShiftPressed())
                    {
                        result = ToAvmInteractiveObj(focusGroup.TabableArray[0])->GetAS3IntObj();
                    }
                    else
                    {
                        result = ToAvmInteractiveObj(focusGroup.TabableArray[focusGroup.TabableArray.GetSize() - 1])->GetAS3IntObj();
                    }
                }
                else
                {
                    // the smallest normal float marks "no edge found yet"
                    float bestEdge = 1.175494351e-38f;
                    unsigned __int64 bestIndex = 0;
                    for (unsigned __int64 slot = 0, total = focusGroup.TabableArray.GetSize(); slot < total; ++slot)
                    {
                        Ptr<GFx::InteractiveObject> candidate = focusGroup.TabableArray[slot];
                        if ((!focusInfo.InclFocusEnabled && !candidate->IsTabable()) ||
                            !candidate->IsFocusAllowed(movie, focusInfo.KeyboardIndex))
                        {
                            // neither tabable nor allowed focus: skipped
                            continue;
                        }
                        Render::Matrix2x4<float> mb = candidate->GetLevelMatrix();
                        Render::Rect<float> bRect = mb.EncloseTransform(candidate->GetFocusRect());
                        switch (simulatedKey)
                        {
                        case Key::Down:
                            // the topmost edge
                            if (bestEdge == 1.175494351e-38f || bRect.y1 < bestEdge)
                            {
                                bestEdge = bRect.y1;
                                bestIndex = slot;
                            }
                            break;
                        case Key::Up:
                            // the lowest edge
                            if (bestEdge == 1.175494351e-38f || bRect.y2 > bestEdge)
                            {
                                bestEdge = bRect.y2;
                                bestIndex = slot;
                            }
                            break;
                        case Key::Left:
                            // the rightmost edge
                            if (bestEdge == 1.175494351e-38f || bRect.x2 > bestEdge)
                            {
                                bestEdge = bRect.x2;
                                bestIndex = slot;
                            }
                            break;
                        case Key::Right:
                            // the leftmost edge
                            if (bestEdge == 1.175494351e-38f || bRect.x1 < bestEdge)
                            {
                                bestEdge = bRect.x1;
                                bestIndex = slot;
                            }
                            break;
                        default:
                            break;
                        }
                    }
                    result = ToAvmInteractiveObj(focusGroup.TabableArray[bestIndex])->GetAS3IntObj();
                }
            }
        }
    }
}
}
}
}
}
}
}   // namespace f4m_142413e70

// @f4 0x142415760
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::moveFocus   as3_obj_gfx_focusmanager.cpp:91
namespace f4m_142415770 {
// src: PC_PDB_2019 0x142415770 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset; the locals focusInfo and ke)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its slots up to Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class, member RefCount after the virtual table, AddRef, Release)
    class RefCountNTSImplCore
    {
    protected:
        mutable int RefCount;

    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (class template, member pObject, the reference-counting members, the constructor from a pointer, the destructor, GetPtr, operator->, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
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

        Ptr& operator=(T* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        Ptr& operator=(const Ptr& other) { return operator=(other.pObject); }

        T* GetPtr() const { return pObject; }

        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (class, members RefCount and pObject, IsAlive, GetObjectA, AddRef, Release)
    class RefCountWeakSupportImpl;

    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObjectA() const { return pObject; }
        void AddRef() { ++RefCount; }
        void Release()
        {
            --RefCount;
            if (RefCount == 0)
                delete this;
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (class, the reference count after the virtual table and the weak proxy pointer)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    protected:
        mutable WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, member pProxy, the conversion to Ptr, GetObjectThroughProxy)
    template <class T>
    class WeakPtr
    {
    public:
        operator Ptr<T>() const { return Ptr<T>(GetObjectThroughProxy()); }

        mutable Ptr<WeakPtrProxy> pProxy;

    private:
        T* GetObjectThroughProxy() const
        {
            T* target = 0;

            if (pProxy.GetPtr())
            {
                if (pProxy.GetPtr()->IsAlive())
                {
                    target = static_cast<T*>(pProxy.GetPtr()->GetObjectA());
                    if (target->GetRefCount() == 0)
                        target = 0;
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return target;
        }
    };

    // src: PDB 1.10.155 (class, member States)
    // src: PDB 1.10.155 (class, the warning member)
    class Log
    {
    public:
        void LogWarning(const char* fmt, ...);
    };

    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}
        void SetShiftPressed(bool on) { if (on) States |= 0x01; else States &= ~0x01; }

        unsigned char States;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template RectData, members x1, y1, x2, y2; the float specialization is aligned to 16)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        struct RectData<float>
        {
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (class template, base RectData, the default constructor)
        template <class T>
        struct Rect : public RectData<T>
        {
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
        };
    }
    namespace GFx
    {
        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            const char* pData;
        };

        // src: PDB 1.10.155 (class, member pNode)
        class ASString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }

            ASStringNode* pNode;
        };

        struct FocusGroupDescr;
        class DisplayObject;
        class InteractiveObject;

        // src: PDB 1.10.155 (class, the display object base with its reference count, the weak-proxy pointer and AvmObjOffset)
        class AvmInteractiveObjBase;
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        // src: PDB 1.10.155 (class, members up to InteractiveObject's sizes; AvmObjOffset)
        class DisplayObject : public RefCountWeakSupportImpl
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (struct, members, the constructor)
        struct ProcessFocusKeyInfo : public NewOverrideBase<327>
        {
            ProcessFocusKeyInfo()
                : pFocusGroup(0), CurFocusIdx(-1), PrevKeyCode(0), KeyCode(0), KeyboardIndex(0), KeysState(0),
                  ManualFocus(false), InclFocusEnabled(false), Initialized(false)
            {
            }

            FocusGroupDescr* pFocusGroup;
            Ptr<InteractiveObject> CurFocused;
            int CurFocusIdx;
            Render::Rect<float> Prev_aRect;
            unsigned long PrevKeyCode;
            unsigned long KeyCode;
            unsigned char KeyboardIndex;
            unsigned char KeysState;
            bool ManualFocus;
            bool InclFocusEnabled;
            bool Initialized;
        };

        // src: PDB 1.10.155 (struct InputEventsQueueEntry with its nested struct KeyEntry, members)
        struct InputEventsQueueEntry
        {
            struct KeyEntry
            {
                unsigned long WcharCode;
                unsigned long Code;
                unsigned char AsciiCode;
                unsigned char KeysState;
                unsigned char KeyboardIndex;
                bool KeyIsDown;
            };
        };

        typedef InputEventsQueueEntry::KeyEntry KeyEntry;

        // src: PDB 1.10.155 (class, the event type enumeration with its enumerator KeyDown)
        class Event
        {
        public:
            enum EventType
            {
                KeyDown = 5
            };
        };

        // src: PDB 1.10.155 (struct, members LastFocused, the stride of the focus groups is its size)
        struct FocusGroupDescr
        {
            unsigned char unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            unsigned char unknown030[0x30];
        };

        // src: PDB 1.10.155 (class, members FocusGroups and FocusGroupIndexes, the focus methods)
        class MovieImpl
        {
        public:
            void InitFocusKeyInfo(ProcessFocusKeyInfo* info, const KeyEntry& key, bool includeEnabled, FocusGroupDescr* group = 0);
            void ProcessFocusKey(Event::EventType kind, const KeyEntry& key, ProcessFocusKeyInfo* info);
            void FinalizeProcessFocusKey(ProcessFocusKeyInfo* info);

            Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx)
            {
                return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
            }

        private:
            FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }

            unsigned char unknown000[0x2950];
            FocusGroupDescr FocusGroups[16];
            unsigned char unknown2f50[4];
            unsigned char FocusGroupIndexes[16];
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr, GetPtr, the assignment from a pointer)
            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* object);
                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, members ParentClass and pPrototype)
            class Class : public Object
            {
            private:
                SPtr<Class> ParentClass;
                SPtr<Object> pPrototype;
            };

            // src: PDB 1.10.155 (class, base, members pMovieRoot and ExtensionsEnabled, the gap between them, GetMovieImpl, GetLog)
            class ASVM : public VM
            {
            public:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xe8];
                bool ExtensionsEnabled;

                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
                Log* GetLog() const;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, base, member pDispObj)
                    class DisplayObject : public Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::InteractiveObject* pDispObj;
                    };

                    class InteractiveObject : public DisplayObject
                    {
                    public:
                        GFx::InteractiveObject* GetIntObj() { return pDispObj; }
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                        u.v -= 1;
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                unsigned char unknown018[0x20];
            };

            // src: PDB 1.10.155 (class, bases, GetAS3IntObj)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                Instances::fl_display::InteractiveObject* GetAS3IntObj() const
                {
                    return static_cast<Instances::fl_display::InteractiveObject*>(GetAS3Obj());
                }

                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(GFx::InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, moveFocus)
                    class FocusManager : public Class
                    {
                    public:
                        void moveFocus(SPtr<Instances::fl_display::InteractiveObject>& result, const ASString& keyToSimulate, Instances::fl_display::InteractiveObject* startFromMovie, bool includeFocusEnabledChars, unsigned long controllerIdx);
                    };

                    // written after the Scaleform GFx 4.3 source's structure: the focus is moved one step by simulating the named key
                    // for the movie, starting from the given object or the controller's focused one; the object focused afterwards is the result
                    void FocusManager::moveFocus(SPtr<Instances::fl_display::InteractiveObject>& result, const ASString& keyToSimulate, Instances::fl_display::InteractiveObject* startFromMovie, bool includeFocusEnabledChars, unsigned long controllerIdx)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        if (machine.ExtensionsEnabled)
                        {
                            MovieImpl* movie = machine.GetMovieImpl();
                            Ptr<GFx::InteractiveObject> startObject;
                            if (startFromMovie)
                            {
                                startObject = startFromMovie->GetIntObj();
                            }
                            else
                                startObject = movie->GetFocusedCharacter(controllerIdx).GetPtr();

                            short keyValue;
                            KeyModifiers shiftState;
                            // the key values are the 0x26 (up), 0x28 (down), 0x25 (left), 0x27 (right) and 9 (tab) of the key code table
                            if (keyToSimulate == "up")
                                keyValue = 0x26;
                            else if (keyToSimulate == "down")
                                keyValue = 0x28;
                            else if (keyToSimulate == "left")
                                keyValue = 0x25;
                            else if (keyToSimulate == "right")
                                keyValue = 0x27;
                            else if (keyToSimulate == "tab")
                                keyValue = 9;
                            else if (keyToSimulate == "shifttab")
                            {
                                keyValue = 9;
                                shiftState.SetShiftPressed(true);
                            }
                            else
                            {
                                if (machine.GetLog())
                                    machine.GetLog()->LogWarning("moveFocus - invalid string id for key: '%s'",
                                        keyToSimulate.ToCStr());
                                return;
                            }
                            ProcessFocusKeyInfo focusInfo;
                            KeyEntry ke;
                            ke.KeyboardIndex = (unsigned char)controllerIdx;
                            ke.Code = keyValue;
                            ke.KeysState = shiftState.States;
                            movie->InitFocusKeyInfo(&focusInfo, ke, includeFocusEnabledChars);
                            focusInfo.CurFocused = startObject;
                            focusInfo.ManualFocus = true;
                            movie->ProcessFocusKey(Event::KeyDown, ke, &focusInfo);
                            movie->FinalizeProcessFocusKey(&focusInfo);

                            result = ToAvmInteractiveObj(focusInfo.CurFocused.GetPtr())->GetAS3IntObj();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142415770

// @f4 0x142416b80
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::toString   as3_obj_gfx_gamepadanalogevent.cpp:142
namespace f4m_142416b90 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_142416b90 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_142416b90 {
    uint8_t pad00[0x10];
    StringManager_142416b90* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_142416b90 {
    uint8_t pad00[0x80];
    VM_142416b90* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_142416b90* pTraits;
    uint8_t pad30[0x30];

    VM_142416b90& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl_events

namespace fl_gfx {

class GamePadAnalogEvent : public fl_events::Event {
public:
    void toString(ASString& result);
};

// Formats GamePadAnalogEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142416b90
void GamePadAnalogEvent::toString(ASString& result) {
    Value res;
    VM_142416b90& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GamePadAnalogEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("controllerIdx")),
        Value(vm.GetStringManager().CreateConstString("xvalue")),
        Value(vm.GetStringManager().CreateConstString("yvalue"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_gfx
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142416b90

// @f4 0x142417220
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::visibleRectGet   as3_obj_gfx_extensions.cpp:217
namespace f4m_142417230 {
// src: PC_PDB_2019 0x142417230 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x1, y1, x2, y2, X1, Y1, Width, Height)
        template <class T>
        struct Rect
        {
            T X1() const { return x1; }
            T Y1() const { return y1; }
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1;
            T y1;
            T x2;
            T y2;
        };

        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the virtual slot GetVisibleFrameRect; the slots before it are named by their offset)
        class MovieImpl
        {
        public:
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual Render::RectF GetVisibleFrameRect() const;
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // SetState, AddRef); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

            private:
                void Increment() const { ++RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, AddRef, Release); a pointer with its low bit set holds no
            // reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);
                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from a
            // number, the destructor, the kind enumerators, GetKind, GetObjectA, the weak-reference and kind helpers,
            // AddRef, Release, ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12
                };

                Value() : Flags(0), Bonus() {}
                Value(double v) : Flags(kNumber), Bonus(), value(v) {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots up to Construct's neighbours (named by
            // their offset), GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknownVirtual030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, members ParentClass and pPrototype, the virtual slot Construct)
            class Class : public Object
            {
            public:
                virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);

            private:
                SPtr<Class> ParentClass;
                SPtr<Object> pPrototype;
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pMovieRoot and RectangleClass, the gaps between them, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xc0];
                SPtr<Class> RectangleClass;

                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, visibleRectGet)
                    class Extensions : public Class
                    {
                    public:
                        void visibleRectGet(SPtr<Instances::fl_geom::Rectangle>& result);

                    private:
                        unsigned char unknown050[0x10];
                    };

                    // written after the Scaleform GFx 4.3 source: the visible frame rectangle of the movie is read and
                    // handed to the ActionScript Rectangle class as four numbers (x, y, width, height); the made object
                    // is the result
                    void Extensions::visibleRectGet(SPtr<Instances::fl_geom::Rectangle>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        MovieImpl* proot = vm.GetMovieImpl();
                        Render::RectF visibleRect = proot->GetVisibleFrameRect();

                        Value params[] = { Value(visibleRect.X1()),
                                           Value(visibleRect.Y1()),
                                           Value(visibleRect.Width()),
                                           Value(visibleRect.Height()) };
                        Value r;
                        static_cast<ASVM&>(GetVM()).RectangleClass->Construct(r, 4, params, true);
                        result = static_cast<Instances::fl_geom::Rectangle*>(r.GetObjectA());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142417230
