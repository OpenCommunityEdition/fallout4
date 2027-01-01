#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142209350
// Scaleform::GFx::DisplayObjContainer::GetTopMostMouseEntity   gfx_displayobjcontainer.cpp:336
namespace f4m_142209360 {
// src: PC_PDB_2019 0x142209360 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;
};

// src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

// src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

// src: PDB 1.10.155 (class, the reference count base)
class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

// src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
};

// src: PDB 1.10.155 (class template, the reference counted base)
template <class OwnerT, int Tag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
{
public:
    virtual ~RefCountBase();
};

// src: PDB 1.10.155 (struct, the allocation statistics tag)
struct AllocInfo
{
    AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

    unsigned int StatId;
};

// src: PDB 1.10.155 (class, the heap interface: the virtual Free slot at 0x60; the earlier slots are the heap's own)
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
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Realloc(void* p, size_t newSize) = 0;
    virtual void Free(void* p) = 0;
};

// The library's global heap pointer has no name in the shared map.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The library's Memory class wraps the global heap; its pointer has no name in the shared map.
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template, the smart pointer)
template <class ObjT>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(ObjT* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    ObjT* GetPtr() const { return pObject; }
    operator ObjT*() const { return pObject; }
    ObjT* operator->() const { return pObject; }

    ObjT* pObject;
};

// src: PDB 1.10.155 (struct, the array policy: the capacity member)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the local-heap allocator base: Free goes to the global heap)
template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheap, size_t size, const char*, unsigned);

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }

    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(static_cast<ElemT*>(p) + i);
    }

    static void Destruct(ElemT* p) { p->~ElemT(); }

    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }

    static void CopyArrayBackward(ElemT* dst, const ElemT* src, size_t count)
    {
        memmove(dst, src, count * sizeof(ElemT));
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ArrayDataBase() : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    size_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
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

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the general array data: Resize constructs the new elements)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;
    typedef typename ArrayDataT::AllocatorType AllocatorType;

    ArrayBase() : Data() {}

    size_t GetSize() const { return Data.Size; }

    void Resize(size_t newSize) { Data.Resize(newSize); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ValueType& operator[](size_t index) { return Data.Data[index]; }

    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    void InsertAt(size_t index, const ValueType& val = ValueType())
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        AllocatorType::Construct(Data.Data + index, val);
    }

    ArrayDataT Data;
};

// src: PDB 1.10.155 (class, the base of classes that only overload operator new)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class template, the global-heap allocator base: Free goes to the global heap, null allowed)
template <int Tag>
class AllocatorBaseGH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void*, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap(Scaleform_Memory_pGlobalHeap, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p)
    {
        if (p)
            Memory::Free(p);
    }
};

// src: PDB 1.10.155 (struct template, the global-heap allocator of movable objects)
template <class ElemT, int Tag>
struct AllocatorGH : AllocatorBaseGH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, the local-heap array)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, the global-heap array)
template <class ElemT, int Tag, class PolicyT>
class Array : public ArrayBase<ArrayData<ElemT, AllocatorGH<ElemT, Tag>, PolicyT> >
{
};

namespace Render
{
// src: PDB 1.10.155 (class template, the 2D point)
template <class T>
class Point
{
public:
    Point() {}
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point& pt) { SetPoint(pt); }

    void SetPoint(T x2, T y2)
    {
        x = x2;
        y = y2;
    }

    void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

    const Point& operator=(const Point& pt)
    {
        SetPoint(pt);
        return *this;
    }

    T x;
    T y;
};

// src: PDB 1.10.155 (class template, the rectangle data: its four edges)
template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PDB 1.10.155 (class template, the rectangle over its data: only returned here)
template <class T>
class Rect : public RectData<T>
{
};

// src: PDB 1.10.155 (class template, the matrix data base: 16-byte aligned for float)
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

// src: PDB 1.10.155 (class template, the 2x4 matrix: copy, SetInverse, Prepend, Transform, TransformByInverse)
template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    Matrix2x4() { SetIdentity(); }

    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    const Matrix2x4& operator=(const Matrix2x4& m)
    {
        SetMatrix(m);
        return *this;
    }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }

    void SetInverse(const Matrix2x4& m);

    Matrix2x4& Invert()
    {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }

    // Concatenates m before this matrix: when transforming points m acts first.
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    const Matrix2x4& operator*=(const Matrix2x4& m) { return Prepend(m); }

    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }

    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }

    void TransformByInverse(Point<T>* result, const Point<T>& p) const;

    Point<T> TransformByInverse(const Point<T>& p) const
    {
        Point<T> pt;
        TransformByInverse(&pt, p);
        return pt;
    }
};

template <class T>
void Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T invDet = 1.0f / det;
        M[0][0] = m.M[1][1] * invDet;
        M[1][1] = m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;

        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}

template <class T>
void Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}

// src: PDB 1.10.155 (class template, the 3x4 matrix data base: 16-byte aligned for float)
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (class template, the 3x4 matrix: identity construction and Set)
template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4() { SetIdentity(); }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    const Matrix3x4& operator=(const Matrix3x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = m.M[2][0];
        M[2][1] = m.M[2][1];
        M[2][2] = m.M[2][2];
        M[2][3] = m.M[2][3];
        return *this;
    }

    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }

    void Clear() { memset(M, 0, sizeof(M)); }
};

// src: PDB 1.10.155 (class template, the 4x4 matrix data base: 16-byte aligned for float)
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    __declspec(align(16)) float M[4][4];
};

// src: PDB 1.10.155 (class template, the 4x4 matrix: identity construction and Set)
template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    Matrix4x4() { SetIdentity(); }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    const Matrix4x4& operator=(const Matrix4x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = m.M[2][0];
        M[2][1] = m.M[2][1];
        M[2][2] = m.M[2][2];
        M[2][3] = m.M[2][3];
        M[3][0] = m.M[3][0];
        M[3][1] = m.M[3][1];
        M[3][2] = m.M[3][2];
        M[3][3] = m.M[3][3];
        return *this;
    }

    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }

    void Clear() { memset(M, 0, sizeof(M)); }
};

// src: PDB 1.10.155 (class, the screen to world helper: the three matrices are stored by assignment)
class ScreenToWorld
{
public:
    void SetView(const Matrix3x4<float>& mView) { MatView = mView; }
    void SetProjection(const Matrix4x4<float>& mProj) { MatProj = mProj; }
    void SetWorld(const Matrix3x4<float>& mWorld) { MatWorld = mWorld; }

    void GetWorldPoint(Point<float>* ptOut);

    float Sx;
    float Sy;
    float LastX;
    float LastY;
    Matrix4x4<float> MatProj;
    Matrix3x4<float> MatView;
    Matrix3x4<float> MatWorld;
    Matrix4x4<float> MatInvProj;
};

class TreeNode;
}

namespace GFx
{
class MovieImpl;
class ASSupport;
class Sprite;
class CharacterHandle;
class MovieDefImpl;
class MovieDefRootNode;
class InteractiveObject;
class DisplayObject;

// src: PDB 1.10.155 (class, the resource id: one 32-bit value)
class ResourceId
{
public:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the script root base: the movie at 0x10 and the script version at 0x20)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    // The library declares these two accessors force-inline.
    __forceinline int GetAVMVersion() const { return AVMVersion; }
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class template, the log base: the log interface pointer slot)
template <class OwnerT>
class LogBase
{
public:
    virtual ~LogBase();
};

class AvmDisplayObjBase;

// src: PDB 1.10.155 (class, the display object base: clip depth at 0x68, Flags at 0x6a; virtual slots by offset)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    // The flag bits this code tests (PDB values).
    enum
    {
        Mask_Scale9GridExists = 0x01,
        Mask_TopmostLevel = 0x02,
        Mask_Unloaded = 0x10,
        Mask_InteractiveObject = 0x80
    };

    enum HitTestMask
    {
        HitTest_TestShape = 1,
        HitTest_IgnoreInvisible = 2
    };

    enum TopMostResult
    {
        TopMost_Found = 1,
        TopMost_FoundNothing = 2,
        TopMost_Continue = 3
    };

    // src: PDB 1.10.155 (struct, the descriptor of a top-most search)
    struct TopMostDescr
    {
        InteractiveObject* pResult;
        Render::Point<float> LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObject* pHitArea;
        unsigned int ControllerIdx;
        bool TestAll;

        TopMostDescr() : pIgnoreMC(0), pHitArea(0), ControllerIdx(0), TestAll(false) {}
    };

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const;
    virtual void unknown038();
    virtual void unknown040();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const;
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
    virtual bool GetVisible() const;
    virtual void unknown1e0();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& matrix) const;
    virtual void unknown1f0();
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
    virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);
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
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsUsedAsMask() const;

    int GetDepth() const { return Depth; }
    unsigned short GetClipDepth() const { return ClipDepth; }
    bool DoesScale9GridExist() const { return (Flags & Mask_Scale9GridExists) != 0; }
    bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
    bool IsTopmostLevelFlagSet() const { return (Flags & Mask_TopmostLevel) != 0; }
    bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
    bool HasAvmObject() const { return AvmObjOffset != 0; }

    // The library declares GetAvmObjImpl force-inline: the script object lies AvmObjOffset 32-bit words into this one.
    __forceinline const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const unsigned int*>(this) + AvmObjOffset);
    }
    InteractiveObject* GetParent() const { return pParent; }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    int GetAVMVersion() const { return pASRoot->GetAVMVersion(); }
    bool IsAVM1() const { return GetAVMVersion() == 1; }

    bool Is3D() const;

    void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

    Render::Matrix2x4<float> GetWorldMatrix() const
    {
        Render::Matrix2x4<float> m;
        GetWorldMatrix(&m);
        return m;
    }

    void GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const;

    Render::Matrix3x4<float> GetWorldMatrix3D() const
    {
        Render::Matrix3x4<float> m;
        GetWorldMatrix3D(&m);
        return m;
    }

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, the display object: GetMask is a plain member)
class DisplayObject : public DisplayObjectBase
{
public:
    struct ScrollRectInfo;

    virtual ~DisplayObject();

    bool TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt, bool bPtInParentSpace = true, const Render::Matrix2x4<float>* mat = 0) const;

    Ptr<CharacterHandle> pNameHandle;
    DisplayObject* pMaskCharacter;
    ScrollRectInfo* pScrollRect;
    unsigned short Flags;
};

// src: PDB 1.10.155 (class, the script side of an interactive object: the button test at 0x60)
class AvmInteractiveObjBase;

// src: PDB 1.10.155 (class, the script side of a display object: the conversion slot at 0x8)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
};

class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual bool ActsAsButton() const = 0;
};

// src: PDB 1.10.155 (class, the interactive object: Flags at 0xb8)
class InteractiveObject : public DisplayObject
{
public:
    enum
    {
        Mask_HitTestDisable = 0x000800,
        Mask_MouseDisabled = 0x001000,
        Mask_MouseChildrenDisabled = 0x002000
    };

    virtual ~InteractiveObject();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx);
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();

    bool IsHitTestDisableFlagSet() const { return (Flags & Mask_HitTestDisable) != 0; }
    bool IsMouseDisabledFlagSet() const { return (Flags & Mask_MouseDisabled) != 0; }
    bool IsMouseChildrenDisabledFlagSet() const { return (Flags & Mask_MouseChildrenDisabled) != 0; }

    // The library declares ActsAsButton and GetAvmIntObj force-inline.
    __forceinline bool ActsAsButton() const
    {
        if (HasAvmObject())
            return GetAvmIntObj()->ActsAsButton();
        return false;
    }

    __forceinline const AvmInteractiveObjBase* GetAvmIntObj() const
    {
        return const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmInteractiveObjBase();
    }

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pPlayPrevOpt;
    Ptr<MovieDefImpl> pDefImpl;
    unsigned long Flags;
    short TabIndex;
    unsigned short FocusGroupMask;
    unsigned char RollOverCnt;
    void (*pDisplayCallback)(void*);
    void* DisplayCallbackUserPtr;
};

// src: PDB 1.10.155 (class, the display list of a container: the entry array and its bookkeeping)
class DisplayList : public NewOverrideBase<322>
{
public:
    struct DepthToIndexContainer;

    // src: PDB 1.10.155 (struct, one display list entry: 16 bytes)
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    size_t GetCount() const { return DisplayObjectArray.GetSize(); }

    DisplayObjectBase* GetDisplayObject(size_t index) const { return DisplayObjectArray[index].pCharacter; }

    ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, the movie implementation: the screen to world helper at 0x130)
class MovieImpl
{
public:
    unsigned char unknown000[0x130];
    Render::ScreenToWorld ScreenToWorld;
};

// src: PDB 1.10.155 (class, the container display object)
class DisplayObjContainer : public InteractiveObject
{
public:
    virtual ~DisplayObjContainer();
    virtual Sprite* GetHitArea() const;
    virtual Sprite* GetHitAreaHolder() const;
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& matrix) const;
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
    virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

    void CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest, const Render::Point<float>& pt, bool testShape) const;

    DisplayList mDisplayList;
    MovieDefRootNode* pRootNode;
};

// src: PDB 1.10.155 (class, the sprite: only its place in the hierarchy is used here)
class Sprite : public DisplayObjContainer
{
public:
    virtual ~Sprite();
};

// The library's GetMask is out of line and has no name in the shared map.
// src: PC_PDB_2019 GFx_DisplayObject_GetMask (no map name; PDB 1.10.155: DisplayObject::GetMask() const)
DisplayObject* GFx_DisplayObject_GetMask(const DisplayObject* self);

// src: PC_PDB_2019 0x142208bd0 (function name, parameter names, local names m and p)
// @f4-second-body 0x142208bd0
void DisplayObjContainer::CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest, const Render::Point<float>& pt, bool testShape) const
{
    size_t i, count = mDisplayList.GetCount();

    // Each clipping child decides the hit test of the children it clips.
    for (i = 0; i < count; i++)
    {
        DisplayObjectBase* clipper = mDisplayList.GetDisplayObject(i);

        if (clipper->GetClipDepth() > 0)
        {
            if (phitTest->GetSize() == 0)
            {
                phitTest->Resize(count);
                memset(&(*phitTest)[0], 1, count);
            }

            Render::Matrix2x4<float> m = clipper->GetMatrix();
            Render::Point<float> p = m.TransformByInverse(pt);

            (*phitTest)[i] = clipper->PointTestLocal(p, HitTest_TestShape);

            size_t k = i + 1;
            while (k < count)
            {
                DisplayObjectBase* other = mDisplayList.GetDisplayObject(k);
                if (other && (other->GetDepth() > clipper->GetClipDepth()))
                    break;
                (*phitTest)[k] = (*phitTest)[i];
                k++;
            }
            i = k - 1;
        }
    }
}

// src: PC_PDB_2019 0x142209360 (function name, parameter names, the names of its eight stack locals)
DisplayObjectBase::TopMostResult DisplayObjContainer::GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr)
{
    Sprite* holder = GetHitAreaHolder();

    // Disabled, invisible (unless it holds a hit area) and mask objects take no mouse events.
    if (IsHitTestDisableFlagSet() || (!GetVisible() && !holder) || IsUsedAsMask())
    {
        pdescr->pResult = 0;
        return TopMost_FoundNothing;
    }

    if (pdescr->pIgnoreMC == this || !IsFocusAllowed(GetMovieImpl(), pdescr->ControllerIdx))
    {
        pdescr->pResult = 0;
        return TopMost_FoundNothing;
    }

    Render::Point<float> localPt;
    if (!TransformPointToLocalAndCheckBounds(&localPt, pt))
        return TopMost_FoundNothing;

    DisplayObject* mask = GFx_DisplayObject_GetMask(this);
    if (mask)
    {
        if (mask->IsUsedAsMask() && !mask->IsUnloaded())
        {
            Render::Point<float> pp;
            if (!mask->Is3D())
            {
                Render::Matrix2x4<float> matrix;
                matrix.SetInverse(mask->GetWorldMatrix());
                matrix *= GetWorldMatrix();
                pp = matrix.Transform(localPt);
            }
            else
            {
                Render::Matrix3x4<float> view;
                Render::Matrix4x4<float> proj;
                Render::Matrix3x4<float> world = mask->GetWorldMatrix3D();
                Render::ScreenToWorld& screenToWorld = GetMovieImpl()->ScreenToWorld;

                if (mask->GetProjectionMatrix3D(&proj, false))
                    screenToWorld.SetProjection(proj);

                if (mask->GetViewMatrix3D(&view, false))
                    screenToWorld.SetView(view);

                screenToWorld.SetWorld(world);
                screenToWorld.GetWorldPoint(&pp);
            }

            if (!mask->PointTestLocal(pp, HitTest_TestShape))
            {
                pdescr->pResult = 0;
                return TopMost_FoundNothing;
            }
        }
    }

    Array<unsigned char, 2, ArrayDefaultPolicy> hitTest;
    CalcDisplayListHitTestMaskArray(&hitTest, localPt, true);

    TopMostDescr savedDescr;
    TopMostResult savedResult = TopMost_FoundNothing;
    bool foundDisabled = false;
    Sprite* area = GetHitArea();

    // The children are tested from the top of the display list down.
    for (__int64 i = (__int64)mDisplayList.GetCount() - 1; i >= 0; i--)
    {
        DisplayObjectBase* child = mDisplayList.GetDisplayObject(i);

        if (hitTest.GetSize() && (!hitTest[i] || child->GetClipDepth() > 0))
            continue;

        if (child->IsTopmostLevelFlagSet())
            continue;

        TopMostResult result = child->GetTopMostMouseEntity(localPt, pdescr);

        if (result == TopMost_Found)
        {
            if (IsMouseChildrenDisabledFlagSet())
                pdescr->pResult = this;

            if (pdescr->pResult && pdescr->pResult->IsMouseDisabledFlagSet())
            {
                pdescr->pResult = this;
                foundDisabled = true;
                continue;
            }

            if (pdescr->TestAll)
                result = TopMost_Found;
        }
        else if (result == TopMost_Continue && pdescr->pResult)
        {
            savedResult = TopMost_Found;
            savedDescr = *pdescr;
        }

        if (ActsAsButton() || (holder && (pdescr->TestAll || holder->ActsAsButton())))
        {
            if (result == TopMost_Found || savedResult == TopMost_Found)
            {
                if (holder && (pdescr->TestAll || holder->ActsAsButton()))
                {
                    pdescr->pResult = holder;
                    pdescr->pHitArea = this;
                    return TopMost_Found;
                }
                else if (IsAVM1())
                {
                    if (area)
                    {
                        // The hit area must be one of our descendants.
                        InteractiveObject* ancestor = area;
                        do
                        {
                            ancestor = ancestor->GetParent();
                        } while (ancestor && ancestor != this);

                        if (!ancestor)
                        {
                            pdescr->pResult = 0;
                            return TopMost_FoundNothing;
                        }

                        if (area == pdescr->pHitArea)
                        {
                            pdescr->pResult = this;
                            return TopMost_Found;
                        }
                        else
                        {
                            pdescr->pResult = 0;
                            savedResult = TopMost_FoundNothing;
                            continue;
                        }
                    }
                    else
                    {
                        pdescr->pResult = this;
                        return TopMost_Found;
                    }
                }
                else if (area)
                {
                    if (!pdescr->pResult || pdescr->pResult == this || !pdescr->pResult->IsInteractiveObject())
                    {
                        if (area == pdescr->pHitArea)
                        {
                            pdescr->pResult = this;
                            return TopMost_Found;
                        }
                        else
                        {
                            pdescr->pResult = 0;
                            savedResult = TopMost_FoundNothing;
                            continue;
                        }
                    }
                }
            }

            if (result == TopMost_Found && pdescr->TestAll)
                return result;
        }
        else
        {
            if (result == TopMost_Found && pdescr->TestAll)
                return result;

            if (result == TopMost_Found && pdescr->pResult != this)
            {
                if (pdescr->pResult->GetParent() && pdescr->pResult->GetParent()->GetVisible())
                    return result;
                else
                {
                    pdescr->pResult = 0;
                    return TopMost_FoundNothing;
                }
            }
        }
    }

    // Nothing was found below: a hit area, when present, decides.
    if (area)
    {
        if (!pdescr->pResult || pdescr->pResult == this || !pdescr->pResult->IsInteractiveObject())
        {
            if (area == pdescr->pHitArea)
            {
                pdescr->pResult = this;
                return TopMost_Found;
            }
            else
            {
                pdescr->pResult = 0;
                return TopMost_FoundNothing;
            }
        }
    }

    if (savedResult == TopMost_Found)
    {
        *pdescr = savedDescr;
        return TopMost_Found;
    }

    pdescr->LocalPt = localPt;
    if (foundDisabled)
    {
        pdescr->pResult = this;
        return TopMost_Found;
    }
    else
        pdescr->pResult = 0;

    return TopMost_Continue;
}
}
}
}   // namespace f4m_142209360

// @f4 0x142209eb0
// Scaleform::GFx::DisplayObjContainer::PointTestLocal   gfx_displayobjcontainer.cpp:604
namespace f4m_142209ec0 {
// src: PC_PDB_2019 0x142209ec0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts and template arguments of the stand-in types; unnamed virtual slots by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    unsigned int StatId;

    AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}
};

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

// src: PDB 1.10.155 (class, Alloc, Realloc, Free)
class Memory
{
public:
    static void* Alloc(unsigned __int64 bytes, const AllocInfo& tag) { return Scaleform_Memory_pGlobalHeap->Alloc(bytes, &tag); }
    static void* Realloc(void* block, unsigned __int64 bytes) { return Scaleform_Memory_pGlobalHeap->Realloc(block, bytes); }
    static void Free(void* block) { return Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class template, member pObject)
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;
};

// src: PDB 1.10.155 (class, member RefCount, the virtual destructor)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base)
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy, the virtual destructor)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, member Capacity, the constructors, the capacity rules)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    unsigned __int64 GetMinCapacity() const { return 0; }
    unsigned __int64 GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    unsigned __int64 GetCapacity() const { return Capacity; }
    void SetCapacity(unsigned __int64 room) { Capacity = room; }

private:
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (class template)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, Alloc, Realloc, Free); Free lets a null block through
template <int StatTag>
class AllocatorBaseGH
{
public:
    enum { StatId = StatTag };

    static void* Alloc(const void*, unsigned __int64 bytes, const char*, unsigned)
    {
        return Memory::Alloc(bytes, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* block, unsigned __int64 bytes, const char*, unsigned)
    {
        return Memory::Realloc(block, bytes);
    }

    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, Construct, ConstructArray, Destruct, DestructArray, IsMovable)
template <class Elem>
class ConstructorMov
{
public:
    static void Construct(void* at) { ::new (at) Elem; }

    static void Construct(void* at, const Elem& from) { ::new (at) Elem(from); }

    static void ConstructArray(void* at, unsigned __int64 howMany)
    {
        Elem* item = static_cast<Elem*>(at);
        for (unsigned __int64 done = 0; done < howMany; ++done, ++item)
            Construct(item);
    }

    static void Destruct(Elem* at) { at->~Elem(); }

    static void DestructArray(Elem* at, unsigned __int64 howMany)
    {
        at += howMany - 1;
        for (unsigned __int64 done = 0; done < howMany; ++done, --at)
            at->~Elem();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, GetCapacity,
// Reserve, ResizeNoConstruct); the element type's name is our own word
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

    unsigned __int64 GetCapacity() const
    {
        return Policy.GetCapacity();
    }

    void Reserve(const void* heapHint, unsigned __int64 wanted)
    {
        if (Policy.NeverShrinking() && wanted < GetCapacity())
            return;

        if (wanted < Policy.GetMinCapacity())
            wanted = Policy.GetMinCapacity();

        if (wanted == 0)
        {
            if (Data)
            {
                MemoryOps::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            unsigned __int64 step = Policy.GetGranularity();
            wanted = (wanted + step - 1) / step * step;
            if (Data)
            {
                if (MemoryOps::IsMovable())
                {
                    Data = (Elem*)MemoryOps::Realloc(Data, sizeof(Elem) * wanted, "", 0);
                }
                else
                {
                    Elem* fresh = (Elem*)MemoryOps::Alloc(heapHint, sizeof(Elem) * wanted, "", 0);
                    unsigned __int64 at, kept;
                    kept = (Size < wanted) ? Size : wanted;
                    for (at = 0; at < kept; ++at)
                    {
                        MemoryOps::Construct(&fresh[at], Data[at]);
                        MemoryOps::Destruct(&Data[at]);
                    }
                    for (at = kept; at < Size; ++at)
                    {
                        MemoryOps::Destruct(&Data[at]);
                    }
                    MemoryOps::Free(Data);
                    Data = fresh;
                }
            }
            else
            {
                Data = (Elem*)MemoryOps::Alloc(heapHint, sizeof(Elem) * wanted, "", 0);
            }
            Policy.SetCapacity(wanted);
        }
    }

    void ResizeNoConstruct(const void* heapHint, unsigned __int64 length)
    {
        unsigned __int64 before = Size;

        if (length < before)
        {
            MemoryOps::DestructArray(Data + length, before - length);
            if (length < (Policy.GetCapacity() >> 1))
            {
                Reserve(heapHint, length);
            }
        }
        else if (length > Policy.GetCapacity())
        {
            Reserve(heapHint, length + (length >> 2));
        }
        Size = length;
    }

    Elem* Data;
    unsigned __int64 Size;
    GrowthPolicy Policy;
};

// src: PDB 1.10.155 (struct template, base, the constructor, Resize)
template <class Elem, class MemoryOps, class GrowthPolicy>
struct ArrayData : ArrayDataBase<Elem, MemoryOps, GrowthPolicy>
{
    ArrayData()
        : ArrayDataBase<Elem, MemoryOps, GrowthPolicy>() {}

    void Resize(unsigned __int64 length)
    {
        unsigned __int64 before = this->Size;
        ArrayDataBase<Elem, MemoryOps, GrowthPolicy>::ResizeNoConstruct(this, length);
        if (length > before)
            MemoryOps::ConstructArray(this->Data + before, length - before);
    }
};

// src: PDB 1.10.155 (class template, member Data, the constructor, GetSize, Resize, operator[] in both forms)
template <class Storage>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

    unsigned __int64 GetSize() const { return Data.Size; }

    void Resize(unsigned __int64 length) { Data.Resize(length); }

    typename Storage::ItemType& operator[](unsigned __int64 position)
    {
        return Data.Data[position];
    }
    const typename Storage::ItemType& operator[](unsigned __int64 position) const
    {
        return Data.Data[position];
    }

protected:
    Storage Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class Elem, int StatTag, class GrowthPolicy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, GrowthPolicy> >
{
public:
    Array()
        : ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, GrowthPolicy> >() {}
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class GrowthPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, GrowthPolicy> >
{
};

namespace Render
{
class TreeNode;

// src: PDB 1.10.155 (class template, members, the constructors, SetPoint in both forms, the assignment)
template <class Coord>
class Point
{
public:
    Coord x;
    Coord y;

    Point() {}
    Point(Coord nx, Coord ny) { SetPoint(nx, ny); }
    Point(const Point<Coord>& other) { SetPoint(other); }

    void SetPoint(Coord nx, Coord ny)
    {
        x = nx;
        y = ny;
    }
    void SetPoint(const Point<Coord>& other) { SetPoint(other.x, other.y); }

    const Point<Coord>& operator=(const Point<Coord>& other)
    {
        SetPoint(other);
        return *this;
    }
};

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

// src: PDB 1.10.155 (class template, base, Contains with a point)
template <class Coord>
class Rect : public RectData<Coord>
{
public:
    using RectData<Coord>::x1;
    using RectData<Coord>::y1;
    using RectData<Coord>::x2;
    using RectData<Coord>::y2;

    inline bool Contains(const Point<Coord>& where) const { return ((where.x <= x2) && (where.x >= x1) && (where.y <= y2) && (where.y >= y1)); }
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
// SetInverse, Prepend, Invert, both Transform and both TransformByInverse forms, the assignment, operator*=)
template <class Coord>
class Matrix2x4 : public Matrix2x4Data<Coord>
{
public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4& source);

    inline void SetMatrix(const Matrix2x4& source);
    void SetIdentity();
    void SetInverse(const Matrix2x4& source);

    Matrix2x4& Prepend(const Matrix2x4& first);
    inline Matrix2x4& Invert();

    void Transform(Point<Coord>* out, const Point<Coord>& from) const;
    inline Point<Coord> Transform(const Point<Coord>& from) const;

    void TransformByInverse(Point<Coord>* out, const Point<Coord>& from) const;
    inline Point<Coord> TransformByInverse(const Point<Coord>& from) const;

    inline const Matrix2x4& operator=(const Matrix2x4& source)
    {
        SetMatrix(source);
        return *this;
    }
    inline const Matrix2x4& operator*=(const Matrix2x4& first)
    {
        return Prepend(first);
    }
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

// src: PC_PDB_2019 0x1420b1650 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::Invert()
{
    SetInverse(Matrix2x4<Coord>(*this));
    return *this;
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline Point<Coord> Matrix2x4<Coord>::Transform(const Point<Coord>& from) const
{
    Point<Coord> to;
    Transform(&to, from);
    return to;
}

// src: PC_PDB_2019 0x1420d9c30 (function name)
template <class Coord>
inline Point<Coord> Matrix2x4<Coord>::TransformByInverse(const Point<Coord>& from) const
{
    Point<Coord> to;
    TransformByInverse(&to, from);
    return to;
}

// src: PDB 1.10.155 (function name)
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

// src: PC_PDB_2019 0x14204f140 (function name)
// first acts before this matrix when points are transformed
template <class Coord>
Matrix2x4<Coord>& Matrix2x4<Coord>::Prepend(const Matrix2x4<Coord>& first)
{
    Matrix2x4<Coord> was = *this;
    this->M[0][0] = was.M[0][0] * first.M[0][0] + was.M[0][1] * first.M[1][0];
    this->M[1][0] = was.M[1][0] * first.M[0][0] + was.M[1][1] * first.M[1][0];
    this->M[0][1] = was.M[0][0] * first.M[0][1] + was.M[0][1] * first.M[1][1];
    this->M[1][1] = was.M[1][0] * first.M[0][1] + was.M[1][1] * first.M[1][1];
    this->M[0][2] = this->M[1][2] = 0;
    this->M[0][3] = was.M[0][0] * first.M[0][3] + was.M[0][1] * first.M[1][3] + was.M[0][3];
    this->M[1][3] = was.M[1][0] * first.M[0][3] + was.M[1][1] * first.M[1][3] + was.M[1][3];
    return *this;
}

// src: PDB 1.10.155 (function name)
// the point through the matrix
template <class Coord>
void Matrix2x4<Coord>::Transform(Point<Coord>* out, const Point<Coord>& from) const
{
    out->x = this->M[0][0] * from.x + this->M[0][1] * from.y + this->M[0][3];
    out->y = this->M[1][0] * from.x + this->M[1][1] * from.y + this->M[1][3];
}

// src: PC_PDB_2019 0x1420d9c50 (function name)
template <class Coord>
void Matrix2x4<Coord>::TransformByInverse(Point<Coord>* out, const Point<Coord>& from) const
{
    Matrix2x4<Coord>(*this).Invert().Transform(out, from);
}

// src: PC_PDB_2019 0x1420cfec0 (function name)
template <class Coord>
void Matrix2x4<Coord>::SetInverse(const Matrix2x4& source)
{
    Coord cross = source.M[0][0] * source.M[1][1] - source.M[0][1] * source.M[1][0];
    if (cross == 0.0f)
    {
        // not invertible: the identity with the translation negated
        SetIdentity();
        this->M[0][3] = -source.M[0][3];
        this->M[1][3] = -source.M[1][3];
    }
    else
    {
        Coord inverse = 1.0f / cross;
        this->M[0][0] = source.M[1][1] * inverse;
        this->M[1][1] = source.M[0][0] * inverse;
        this->M[0][1] = -source.M[0][1] * inverse;
        this->M[1][0] = -source.M[1][0] * inverse;

        this->M[0][3] = -(this->M[0][0] * source.M[0][3] + this->M[0][1] * source.M[1][3]);
        this->M[1][3] = -(this->M[1][0] * source.M[0][3] + this->M[1][1] * source.M[1][3]);
    }
}
}

namespace GFx
{
class ASMovieRootBase;
class CharacterHandle;
class MovieDefImpl;
class MovieDefRootNode;
class InteractiveObject;
class DisplayObject;

// src: PDB 1.10.155 (class, member Id)
class ResourceId
{
    unsigned long Id;
};

// src: PDB 1.10.155 (class template, the virtual destructor)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase() {}
};

// src: PDB 1.10.155 (class, bases, members, the flag and hit-test enumerators this text uses, the slots this text
// calls, GetDepth, GetClipDepth, DoesScale9GridExist, IsUnloaded, GetWorldMatrix in both forms)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    enum HitTestMask
    {
        HitTest_TestShape = 1,
        HitTest_IgnoreInvisible = 2
    };

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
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
    virtual bool GetVisible() const;
    virtual void unknown1e0();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>&) const;
    virtual void unknown1f0();
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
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
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsUsedAsMask() const;

    int GetDepth() const { return Depth; }
    unsigned short GetClipDepth() const { return ClipDepth; }
    bool DoesScale9GridExist() const { return (Flags & Mask_Scale9GridExists) != 0; }
    bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }

    void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
    Render::Matrix2x4<float> GetWorldMatrix() const
    {
        Render::Matrix2x4<float> world;
        GetWorldMatrix(&world);
        return world;
    }

protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists = 0x01,
        Mask_Unloaded = 0x10
    };

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    mutable float LastHitTestX;
    mutable float LastHitTestY;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    mutable unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, base, members)
class DisplayObject : public DisplayObjectBase
{
protected:
    struct ScrollRectInfo;

    mutable Ptr<CharacterHandle> pNameHandle;
    DisplayObject* pMaskCharacter;
    ScrollRectInfo* pScrollRect;
    unsigned short Flags;

public:
    // The library's GetMask is out of line and has no name in the shared map.
    // src: PC_PDB_2019 GFx_DisplayObject_GetMask (no map name; PDB 1.10.155: DisplayObject::GetMask() const)
    DisplayObject* GFx_DisplayObject_GetMask() const;
};

// src: PDB 1.10.155 (class, base, members, the hit-test flag, IsHitTestDisableFlagSet)
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pPlayPrevOpt;

protected:
    Ptr<MovieDefImpl> pDefImpl;

    enum FlagMasks
    {
        Mask_HitTestDisable = 0x000800
    };

    unsigned long Flags;
    short TabIndex;
    unsigned short FocusGroupMask;
    unsigned char RollOverCnt;
    void (*pDisplayCallback)(void*);
    void* DisplayCallbackUserPtr;

public:
    bool IsHitTestDisableFlagSet() const { return (Flags & Mask_HitTestDisable) != 0; }
};

// src: PDB 1.10.155 (class, base, the entry class, members, GetCount, GetDisplayObject)
class DisplayList : public NewOverrideBase<322>
{
public:
    // src: PDB 1.10.155 (class, members, GetDisplayObject)
    class DisplayEntry
    {
    private:
        DisplayObjectBase* pCharacter;

    public:
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;

        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
    };

    unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

private:
    ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;

    struct DepthToIndexContainer;

    mutable DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, base, members, the slots this text defines, CalcDisplayListHitTestMaskArray)
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList mDisplayList;
    MovieDefRootNode* pRootNode;

public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    void CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest, const Render::Point<float>& pt, bool testShape) const;
};

// src: PC_PDB_2019 0x142208bd0 (function name, parameter names, local names m and p)
// @f4-second-body 0x142208bd0
void DisplayObjContainer::CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest, const Render::Point<float>& pt, bool testShape) const
{
    size_t pos, count = mDisplayList.GetCount();

    // Each clipping child decides the hit test of the children it clips.
    for (pos = 0; pos < count; pos++)
    {
        DisplayObjectBase* clipper = mDisplayList.GetDisplayObject(pos);

        if (clipper->GetClipDepth() > 0)
        {
            if (phitTest->GetSize() == 0)
            {
                phitTest->Resize(count);
                memset(&(*phitTest)[0], 1, count);
            }

            Render::Matrix2x4<float> m = clipper->GetMatrix();
            Render::Point<float> p = m.TransformByInverse(pt);

            (*phitTest)[pos] = clipper->PointTestLocal(p, HitTest_TestShape);

            size_t next = pos + 1;
            while (next < count)
            {
                DisplayObjectBase* other = mDisplayList.GetDisplayObject(next);
                if (other && (other->GetDepth() > clipper->GetClipDepth()))
                    break;
                (*phitTest)[next] = (*phitTest)[pos];
                next++;
            }
            pos = next - 1;
        }
    }
}

// src: PC_PDB_2019 0x142209ec0 (function name, parameter names, the locals m, hitTest, p and matrix)
bool DisplayObjContainer::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (IsHitTestDisableFlagSet())
        return false;

    if (!DoesScale9GridExist() && !GetBounds(Render::Matrix2x4<float>()).Contains(pt))
        return false;

    if ((hitTestMask & HitTest_IgnoreInvisible) && !GetVisible())
        return false;

    ptrdiff_t slot, count = (ptrdiff_t)mDisplayList.GetCount();

    DisplayObject* maskObj = GFx_DisplayObject_GetMask();
    if (maskObj)
    {
        if (maskObj->IsUsedAsMask() && !maskObj->IsUnloaded())
        {
            Render::Matrix2x4<float> matrix;
            matrix.SetInverse(maskObj->GetWorldMatrix());
            matrix *= GetWorldMatrix();
            Render::Point<float> p = matrix.Transform(pt);

            if (!maskObj->PointTestLocal(p, hitTestMask))
                return false;
        }
    }

    Array<unsigned char, 2, ArrayDefaultPolicy> hitTest;
    CalcDisplayListHitTestMaskArray(&hitTest, pt, hitTestMask & HitTest_TestShape);

    Render::Matrix2x4<float> m;
    Render::Point<float> p = pt;

    // Backwards: the children drawn on top are tested first.
    for (slot = count - 1; slot >= 0; slot--)
    {
        DisplayObjectBase* child = mDisplayList.GetDisplayObject(slot);

        if ((hitTestMask & HitTest_IgnoreInvisible) && !child->GetVisible())
            continue;

        if (hitTest.GetSize() && (!hitTest[slot] || child->GetClipDepth() > 0))
            continue;

        m = child->GetMatrix();
        p = m.TransformByInverse(pt);

        if (child->PointTestLocal(p, hitTestMask))
            return true;
    }

    return false;
}
}
}
}   // namespace f4m_142209ec0
