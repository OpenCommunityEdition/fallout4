#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14223fa50
// Scaleform::Alg::QuickSortSliced<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr *,bool (__cdecl*)(Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr co   sf_alg.h:171
namespace f4m_14223fa60 {
// src: PC_PDB_2019 0x14223fa60 (function name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds and masks, the copy constructor, destructor, assignment,
            // AddRef / Release and the helpers they call): an ActionScript value; kinds above kClassTraits hold a
            // counted reference, strong or weak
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
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            AddRefWeakRef();
                        }
                        else
                        {
                            AddRefInternal();
                        }
                    }
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class)
                    class MovieClip
                    {
                    public:
                        // src: PDB 1.10.155 (class)
                        class FrameScript
                        {
                        public:
                            // src: PDB 1.10.155 (struct, members, copy constructor and its parameter): a frame
                            // number and the method to run on it
                            struct Descr
                            {
                                Descr(const Descr& other) : Method(other.Method), Frame(other.Frame) {}

                                Value Method;
                                unsigned Frame;
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (function name and parameters); forced inline, as the library declares it
        template <class Element>
        __forceinline void Swap(Element& a, Element& b)
        {
            Element held(a);
            a = b;
            b = held;
        }

        template <class Sequence, class Ordering>
        void QuickSortSliced(Sequence& arr, unsigned __int64 start, unsigned __int64 end, Ordering less);

        typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameDescr;

        // Sorts the elements start .. end - 1 of arr (end is exclusive) by quicksort without recursion: the larger
        // part of each split is kept on stack while the smaller is sorted, and parts of up to nine elements are
        // finished by insertion.
        template <>
        void QuickSortSliced<FrameDescr*, bool (*)(const FrameDescr&, const FrameDescr&)>(
            FrameDescr*& arr, unsigned __int64 start, unsigned __int64 end,
            bool (*less)(const FrameDescr&, const FrameDescr&))
        {
            enum
            {
                InsertionLimit = 9
            };

            if (end - start < 2)
            {
                return;
            }

            __int64 stack[80];
            __int64* pending = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 span = high - low;
                __int64 left;
                __int64 right;
                __int64 centre;

                if (span > InsertionLimit)
                {
                    // the middle element is the pivot, kept at low while the part is split
                    centre = low + span / 2;
                    Swap(arr[low], arr[centre]);

                    left = low + 1;
                    right = high - 1;

                    // order the first, the pivot and the last
                    if (less(arr[right], arr[left]))
                    {
                        Swap(arr[right], arr[left]);
                    }
                    if (less(arr[low], arr[left]))
                    {
                        Swap(arr[low], arr[left]);
                    }
                    if (less(arr[right], arr[low]))
                    {
                        Swap(arr[right], arr[low]);
                    }

                    for (;;)
                    {
                        do
                        {
                            left++;
                        } while (less(arr[left], arr[low]));
                        do
                        {
                            right--;
                        } while (less(arr[low], arr[right]));

                        if (left > right)
                        {
                            break;
                        }

                        Swap(arr[left], arr[right]);
                    }

                    Swap(arr[low], arr[right]);

                    // keep the larger part for later
                    if (right - low > high - left)
                    {
                        pending[0] = low;
                        pending[1] = right;
                        low = left;
                    }
                    else
                    {
                        pending[0] = left;
                        pending[1] = high;
                        high = right;
                    }
                    pending += 2;
                }
                else
                {
                    right = low;
                    left = right + 1;

                    for (; left < high; right = left, left++)
                    {
                        for (; less(arr[right + 1], arr[right]); right--)
                        {
                            Swap(arr[right + 1], arr[right]);
                            if (right == low)
                            {
                                break;
                            }
                        }
                    }

                    if (pending > stack)
                    {
                        pending -= 2;
                        low = pending[0];
                        high = pending[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14223fa60

// @f4 0x14224f790
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::CreateGradientHelper   as3_obj_display_graphics.cpp:749
namespace f4m_14224f7a0 {
// src: PC_PDB_2019 0x14224f7a0 (function name, parameter names, the locals matrix, matF, r, color and a)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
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
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Alloc)
class Memory
{
public:
    static void* Alloc(size_t byteCount) { return Scaleform_Memory_pGlobalHeap->Alloc(byteCount); }
};

// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class template, member pObject, the assignment from a new object, the accessors); the library
// declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, Release, out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

// src: PDB 1.10.155 (class template, base, the allocating operator new)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    // from the global heap, as the library's class allocation does it
    static void* operator new(size_t byteCount)
    {
        void* block = Memory::Alloc(byteCount);
        return block;
    }
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

namespace Alg
{
// src: PDB 1.10.155 (function templates Min, Max and Clamp); the library forces them inline
template <class Num>
__forceinline const Num Min(const Num first, const Num second)
{
    return (first < second) ? first : second;
}

// src: PDB 1.10.155 (function name)
template <class Num>
__forceinline const Num Max(const Num first, const Num second)
{
    return (second < first) ? first : second;
}

// src: PDB 1.10.155 (function name)
template <class Num>
__forceinline const Num Clamp(const Num value, const Num low, const Num high)
{
    return Max<Num>(low, Min<Num>(value, high));
}
}

namespace Render
{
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

// src: PDB 1.10.155 (class template, base, the identity constructor, the element accessors, SetMatrix, SetIdentity,
// SetInverse, GetInverse, operator=, Prepend, AppendScaling, AppendTranslation)
template <class Coord>
class Matrix2x4 : public Matrix2x4Data<Coord>
{
public:
    inline Matrix2x4();

    Coord& Sx() { return this->M[0][0]; }
    Coord& Shx() { return this->M[0][1]; }
    Coord& Tx() { return this->M[0][3]; }
    Coord& Shy() { return this->M[1][0]; }
    Coord& Sy() { return this->M[1][1]; }
    Coord& Ty() { return this->M[1][3]; }

    const Coord& Sx() const { return this->M[0][0]; }
    const Coord& Shx() const { return this->M[0][1]; }
    const Coord& Tx() const { return this->M[0][3]; }
    const Coord& Shy() const { return this->M[1][0]; }
    const Coord& Sy() const { return this->M[1][1]; }
    const Coord& Ty() const { return this->M[1][3]; }

    inline void SetMatrix(const Matrix2x4& source);
    void SetIdentity();
    void SetInverse(const Matrix2x4& source);
    inline Matrix2x4 GetInverse() const;

    inline const Matrix2x4& operator=(const Matrix2x4& source)
    {
        SetMatrix(source);
        return *this;
    }

    Matrix2x4& Prepend(const Matrix2x4& source);
    inline Matrix2x4& AppendScaling(Coord scaleX, Coord scaleY);
    inline Matrix2x4& AppendScaling(Coord factor);
    inline Matrix2x4& AppendTranslation(Coord offsetX, Coord offsetY);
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

// src: PC_PDB_2019 0x1421d7b60 (function name)
template <class Coord>
inline Matrix2x4<Coord> Matrix2x4<Coord>::GetInverse() const
{
    Matrix2x4<Coord> inverse;
    inverse.SetInverse(*this);
    return inverse;
}

// src: PC_PDB_2019 0x142080610 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::AppendScaling(Coord scaleX, Coord scaleY)
{
    this->M[0][0] *= scaleX;
    this->M[0][1] *= scaleX;
    this->M[0][2] *= scaleX;
    this->M[0][3] *= scaleX;
    this->M[1][0] *= scaleY;
    this->M[1][1] *= scaleY;
    this->M[1][2] *= scaleY;
    this->M[1][3] *= scaleY;
    return *this;
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::AppendScaling(Coord factor)
{
    return AppendScaling(factor, factor);
}

// src: PC_PDB_2019 0x142080680 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::AppendTranslation(Coord offsetX, Coord offsetY)
{
    this->M[0][3] += offsetX;
    this->M[1][3] += offsetY;
    return *this;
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


// src: PC_PDB_2019 0x1420cfec0 (function name)
// a matrix that cannot be inverted gives the identity with the translation negated
template <class Coord>
void Matrix2x4<Coord>::SetInverse(const Matrix2x4& source)
{
    // the rotation and scale part first
    Coord determinant = source.M[0][0] * source.M[1][1] - source.M[0][1] * source.M[1][0];
    if (determinant == 0.0f)
    {
        SetIdentity();
        this->M[0][3] = -source.M[0][3];
        this->M[1][3] = -source.M[1][3];
    }
    else
    {
        Coord inverseDet = 1.0f / determinant;
        this->M[0][0] = source.M[1][1] * inverseDet;
        this->M[1][1] = source.M[0][0] * inverseDet;
        this->M[0][1] = -source.M[0][1] * inverseDet;
        this->M[1][0] = -source.M[1][0] * inverseDet;

        this->M[0][3] = -(this->M[0][0] * source.M[0][3] + this->M[0][1] * source.M[1][3]);
        this->M[1][3] = -(this->M[1][0] * source.M[0][3] + this->M[1][1] * source.M[1][3]);
    }
}

// src: PDB 1.10.155 (function template): twenty twips to a pixel
template <class Num>
Num PixelsToTwips(Num pixels)
{
    return Num((pixels) * Num(20.));
}

// src: PDB 1.10.155 (enumeration)
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};

// src: PDB 1.10.155 (class, the channel struct and the raw value in their union, the constructor from a raw value,
// SetColor, operator=)
class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };

    inline Color(unsigned long bits) { SetColor(bits); }
    inline void SetColor(unsigned long bits) { Raw = bits; }
    inline const Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
};

// src: PDB 1.10.155 (class, members)
class GradientRecord
{
public:
    unsigned char Ratio;
    Color ColorV;
};

// src: PDB 1.10.155 (class, base, members, the constructor, SetFocalRatio, At)
class GradientData : public RefCountBase<GradientData, 257>
{
public:
    GradientData(GradientType, unsigned short, bool);

    void SetFocalRatio(float focal) { FocalRatio = focal; }

    GradientRecord& At(unsigned int position) { return pRecords[position]; }

private:
    bool LinearRGB;
    unsigned char Type;
    unsigned short RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    const GradientData* pMorphTo;
};

class Image;

// src: PDB 1.10.155 (struct, base, members pImage, pGradient and ImageMatrix); the members after the matrix are left
// out
struct ComplexFill : public RefCountBase<ComplexFill, 71>
{
    Ptr<Image> pImage;
    Ptr<GradientData> pGradient;
    Matrix2x4<float> ImageMatrix;
};
}

namespace GFx
{
namespace NumberUtil
{
bool IsNaN(double);
}

class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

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
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, the constructor from a node)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor, operator== and operator!= with a C
// string)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }
    bool operator!=(const char* text) const { return !operator==(text); }
};

namespace AS3
{
class Value;
class Object;
class Traits;
class VM;
class VMAppDomain;
class WeakProxy;
class ASRefCountCollector;
class STPtr;

template <int Id>
class RefCountCollector;

template <class Pointee>
class APtr;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

// src: PDB 1.10.155 (class template, member pObject, operator*)
template <class Pointee>
class SPtr
{
public:
    Pointee& operator*() const { return *pObject; }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots); the collector links before the count
// are one gap; the access and friend lines are the library's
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
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, IsObject, AsNumber,
// GetObjectA, AsString, Convert2Number, Convert2UInt32)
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
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    double AsNumber() const { return value; }
    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }

    CheckResult Convert2Number(double& converted) const;
    CheckResult Convert2UInt32(unsigned long& converted) const;

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversions)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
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
        operator ASStringNode*() const { return VS._1.VStr; }
        operator double() const { return VNumber; }

        double VNumber;
        VStruct VS;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (enumeration and the enumerator of the array type)
enum BuiltinTraitsType
{
    Traits_Array = 7
};

// src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsClassTraits, GetVM); the members
// between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
class Traits : public GASRefCountBase
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
    VM& GetVM() const { return *pVM; }

    unsigned char unknown028[0x48];
    mutable __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[4];
    VM* pVM;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits in both forms, GetVM, GetTraitsType); the members after
// pTraits are one gap
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    VM& GetVM() const;
    BuiltinTraitsType GetTraitsType() const;

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// the library defines these after the traits class
// src: PDB 1.10.155 (function name)
inline BuiltinTraitsType Object::GetTraitsType() const
{
    return GetTraits().GetTraitsType();
}

// src: PDB 1.10.155 (function name)
inline VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, member CurrentDomain, the ErrorID enumerator, Error with its members and constructor,
// IsOfType, ThrowArgumentError, GetCurrentAppDomain); the members before CurrentDomain are one gap
class VM
{
public:
    enum ErrorID
    {
        eInvalidEnumError = 2008
    };

    class Error
    {
    public:
        Error(ErrorID, VM&);

    private:
        ErrorID ID;
        ASString Message;
    };

    bool IsOfType(const Value&, const char*, VMAppDomain&);

    void AS3_VM_ThrowArgumentError(const Error&);   // VM::ThrowArgumentError (src: PDB 1.10.155)

    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

private:
    unsigned char unknown000[0x1a0];
    SPtr<VMAppDomain> CurrentDomain;
};

namespace Impl
{
// src: PDB 1.10.155 (class, member Length, At, GetSize); the members after the length are left out
class SparseArray
{
public:
    const Value& At(unsigned __int64 position) const;
    unsigned __int64 GetSize() const { return Length; }

private:
    unsigned __int64 Length;
};
}

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};

// src: PDB 1.10.155 (class, base, member SA, At, GetSize); the library forces both accessors inline
class Array : public Object
{
public:
    __forceinline const Value& At(unsigned __int64 position) const { return SA.At(position); }
    __forceinline unsigned __int64 GetSize() const { return SA.GetSize(); }

private:
    Impl::SparseArray SA;
};
}

namespace fl_geom
{
// src: PDB 1.10.155 (class, base, GetMatrix)
class Matrix : public fl::Object
{
public:
    Render::Matrix2x4<double> GetMatrix() const;
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, AcquirePath, CreateGradientHelper); its members are left out
class Graphics : public fl::Object
{
protected:
    void AcquirePath(bool);
    void CreateGradientHelper(unsigned int argc, const Value* const argv, Render::ComplexFill* complexFill);
};

// src: PC_PDB_2019 0x14224f7a0
// ActionScript's gradient fill set-up, shared by beginGradientFill and lineGradientStyle: the type ("linear" or
// "radial"), the colors, alphas and ratios arrays, then the optional matrix, spread method, interpolation method and
// focal point ratio. It builds the fill's gradient data from the global heap, one record per color, and sets the
// fill's image matrix to the inverse of the gradient box in twips over the 32768-unit gradient square.
void Graphics::CreateGradientHelper(unsigned int argc, const Value* const argv, Render::ComplexFill* complexFill)
{
    if (argc < 4)
        return;
    // the type: a String
    ASString fillKind(argv[0].AsString());
    if (fillKind != "linear" && fillKind != "radial")
    {
        GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidEnumError, GetVM()));
        return;
    }
    // the colors: an Array
    if (!argv[1].IsObject() ||
        argv[1].GetObjectA()->GetTraitsType() != Traits_Array ||
        argv[1].GetObjectA()->GetTraits().IsClassTraits())
        return;
    Instances::fl::Array* colorList = static_cast<Instances::fl::Array*>(argv[1].GetObjectA());
    // the alphas: an Array
    if (!argv[2].IsObject() ||
        argv[2].GetObjectA()->GetTraitsType() != Traits_Array ||
        argv[2].GetObjectA()->GetTraits().IsClassTraits())
        return;
    Instances::fl::Array* alphaList = static_cast<Instances::fl::Array*>(argv[2].GetObjectA());
    // the ratios: an Array
    if (!argv[3].IsObject() ||
        argv[3].GetObjectA()->GetTraitsType() != Traits_Array ||
        argv[3].GetObjectA()->GetTraits().IsClassTraits())
        return;
    Instances::fl::Array* ratioList = static_cast<Instances::fl::Array*>(argv[3].GetObjectA());
    // the matrix: a Matrix, else the identity
    Render::Matrix2x4<double> matrix;
    if (argc > 4 && GetVM().IsOfType(argv[4], "flash.geom.Matrix", GetVM().GetCurrentAppDomain()))
    {
        matrix = static_cast<Instances::fl_geom::Matrix*>(argv[4].GetObjectA())->GetMatrix();
    }

    bool useLinearRGB = false;
    float focalRatio = 0;
    if (argc > 5)
    {
        // the spread method: a String, read and not used
        ASString spreadName(argv[5].AsString());
        if (argc > 6)
        {
            // the interpolation method: a String
            useLinearRGB = argv[6].AsString() == "linearRGB";
            if (argc > 7)
            {
                // the focal point ratio: a Number, kept within -1 and 1
                focalRatio = (float)argv[7].AsNumber();
                if (NumberUtil::IsNaN(focalRatio))
                    focalRatio = 0;
                else if (focalRatio < -1) focalRatio = -1;
                else if (focalRatio > 1) focalRatio = 1;
            }
        }
    }

    // the gradient itself
    Render::GradientType gradientKind = Render::GradientLinear;
    if (fillKind == "radial")
    {
        gradientKind = Render::GradientRadial;
        if (focalRatio != 0)
            gradientKind = Render::GradientFocalPoint;
    }
    // from the global heap: the gradient data is a key in the resource library
    complexFill->pGradient = *new Render::GradientData(gradientKind, (unsigned short)colorList->GetSize(), useLinearRGB);

    if (complexFill->pGradient)
    {
        complexFill->pGradient->SetFocalRatio(focalRatio);

        for (unsigned __int64 index = 0; index < colorList->GetSize(); index++)
        {
            unsigned long color;
            colorList->At(index).Convert2UInt32(color).DoNotCheck();
            unsigned int packed = (unsigned int)(color | 0xFF000000);

            double a;
            alphaList->At(index).Convert2Number(a).DoNotCheck();
            unsigned int alphaBits = Alg::Clamp<unsigned int>((unsigned int)(a * 255.0), 0, 255);
            packed &= 0xFFFFFF;
            packed |= alphaBits << 24;

            double r;
            ratioList->At(index).Convert2Number(r).DoNotCheck();
            float ratioValue = (float)r;
            ratioValue = Alg::Clamp(ratioValue, 0.0f, 255.0f);

            Render::GradientRecord& entry = complexFill->pGradient->At(static_cast<unsigned int>(index));
            entry.Ratio = (unsigned char)ratioValue;
            entry.ColorV = packed;
        }

        AcquirePath(true);
        Render::Matrix2x4<float> matF;
        matF.Sx() = (float)matrix.Sx();
        matF.Shy() = (float)matrix.Shy();
        matF.Shx() = (float)matrix.Shx();
        matF.Sy() = (float)matrix.Sy();
        matF.Tx() = (float)Render::PixelsToTwips(matrix.Tx());
        matF.Ty() = (float)Render::PixelsToTwips(matrix.Ty());
        complexFill->ImageMatrix.SetIdentity();

        if (gradientKind == Render::GradientLinear)
        {
            complexFill->ImageMatrix.AppendScaling(1.0f / 32768.F);
            complexFill->ImageMatrix.AppendTranslation(0.5F, 0.F);
        }
        else
        {
            complexFill->ImageMatrix.AppendScaling(1.0f / 32768.F);
            complexFill->ImageMatrix.AppendTranslation(0.5F, 0.5F);
            // the gradient square is 32768 units on a side, centred on the origin
        }
        complexFill->ImageMatrix.Prepend(matF.GetInverse());
    }
}
}
}
}
}
}
}   // namespace f4m_14224f7a0

// @f4 0x142257ba0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::compare   as3_obj_display_bitmapdata.cpp:373
namespace f4m_142257bb0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            DIPixelProvider() {}
            DIPixelProvider(const void* const* vt) : vfptr(vt) {}
            const void* const* vfptr;
        };

        class ImageBase
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual Rect<long> GetRect() const;
        };

        class DrawableImage
        {
        public:
            void Compare(DrawableImage* i0, DrawableImage* i1);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInt = 2
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                void SetKind(KindType k) { Flags = (Flags & ~0x1F) | k; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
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
                void SetSInt32Unsafe(long v)
                {
                    SetKind(kInt);
                    value = VU(v);
                }
                void SetSInt32(long v);
                void Assign(Object* v);
                Value& operator=(Object* v)
                {
                    Assign(v);
                    return *this;
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(long v) : VInt(v) {}

                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    long VInt;
                };

                VU value;
            };

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                virtual ~RefCountBaseGC();

            private:
                void ReleaseInternal() const;

            public:
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }
                operator T*() const { return pObject; }
                __forceinline SPtr& operator=(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object : public RefCountBaseGC<328>
            {
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* name, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* name, unsigned argc, const Value* argv);

            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    public:
                        Object(Traits& t);

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    class BitmapData : public fl::Object
                    {
                    public:
                        void compare(Value& result, BitmapData* otherBitmapData);
                        BitmapData(Traits& t)
                            : fl::Object(t), pImageResource(0), pImage(0), pDefImpl(0), Width(0), Height(0), Transparent(true), ClearColor(0)
                        {
                        }

                        void clone(SPtr<BitmapData>& result)
                        {
                            Traits& itr = GetTraits();
                            result = new (itr.Alloc()) BitmapData(itr);
                            result->Width = Width;
                            result->Height = Height;
                            result->Transparent = Transparent;
                            result->ClearColor = ClearColor;
                        }
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

                        unsigned getWidth() const { return pImage ? pImage->GetRect().Width() : Width; }
                        unsigned getHeight() const { return pImage ? pImage->GetRect().Height() : Height; }

                        void* pImageResource;
                        Render::ImageBase* pImage;
                        void* pDefImpl;
                        unsigned Width;
                        unsigned Height;
                        bool Transparent;
                        unsigned ClearColor;
                    };

                    // src: PC_PDB_2019 0x142257bb0
                    void BitmapData::compare(Value& result, BitmapData* otherBitmapData)
                    {
                        if (!otherBitmapData)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        unsigned ow = otherBitmapData->getWidth();
                        unsigned oh = otherBitmapData->getHeight();
                        unsigned w = getWidth();
                        unsigned h = getHeight();
                        if (w != ow)
                        {
                            result.Release();
                            result.SetSInt32Unsafe(-3);
                            return;
                        }
                        if (h != oh)
                            return result.SetSInt32(-4);
                        Render::DrawableImage* otherImage = getDrawableImageFromBitmapData(otherBitmapData);
                        SPtr<BitmapData> resultBitmap;
                        clone(resultBitmap);
                        BitmapData* bd = resultBitmap;
                        Render::DrawableImage* resultImage = getDrawableImageFromBitmapData(bd);
                        Render::DrawableImage* thisImage = getDrawableImageFromBitmapData(this);
                        if (!otherImage || !resultImage || !thisImage)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        resultImage->Compare(thisImage, otherImage);
                        result = bd;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142257bb0

// @f4 0x1422583d0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::copyPixels   as3_obj_display_bitmapdata.cpp:436
namespace f4m_1422583e0 {
// src: PC_PDB_2019 0x1422583e0
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp

namespace Scaleform {

namespace Render {

template<class T> class Point
{
public:
    T x, y;
    Point() {}
    Point(T x0, T y0) : x(x0), y(y0) {}
    void SetPoint(T x0, T y0) { x = x0; y = y0; }
};

template<class T> class Rect
{
public:
    T v[4];  // x1, y1, x2, y2
    Rect(T l, T t, T r, T b) { v[0] = l; v[1] = t; v[2] = r; v[3] = b; }
};

class DrawableImage
{
public:
    void CopyPixels(DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                    DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha);
};

} // namespace Render

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    const char*   pData;      // 0x00
    void*         pManager;   // 0x08
    ASStringNode* pNextAlloc; // 0x10
    unsigned int  RefCount;   // 0x18

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID
    {
        eNullPointerError    = 2007,
        eInvalidBitmapData   = 2015
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;       // 0x00
        ASString Message;  // 0x08
    };

};

// Unbound in the symbol set: Scaleform::GFx::AS3::VM::ThrowError.
void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);

class Traits
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    VM*   pVM;             // 0x80
};

namespace Instances {

namespace fl {

class Object
{
public:
    void*   pVTable;     // 0x00
    void*   pRCC;        // 0x08
    void*   pNext;       // 0x10
    void*   pPrev;       // 0x18
    unsigned int RefCount; // 0x20
    Traits* pTraits;     // 0x28
    void*   pUnknown30;  // 0x30
    void*   pUnknown38;  // 0x38

    VM& GetVM() const { return *pTraits->pVM; }
};

} // namespace fl

namespace fl_geom {

class Rectangle : public fl::Object
{
public:
    double height;  // 0x40
    double width;   // 0x48
    double x;       // 0x50
    double y;       // 0x58
};

class Point : public fl::Object
{
public:
    double x;  // 0x40
    double y;  // 0x48
};

} // namespace fl_geom

namespace fl_display {

class BitmapData : public fl::Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

    void copyPixels(const Value& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                    fl_geom::Point* destPoint, BitmapData* alphaBitmapData, fl_geom::Point* alphaPoint,
                    bool mergeAlpha);

    void* pImageResource;  // 0x40
    void* pImage;          // 0x48
    void* pDefImpl;        // 0x50
    unsigned int Width;    // 0x58
    unsigned int Height;   // 0x5C
    bool Transparent;      // 0x60
    unsigned int ClearColor; // 0x64
};

void BitmapData::copyPixels(const Value& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                            fl_geom::Point* destPoint, BitmapData* alphaBitmapData, fl_geom::Point* alphaPoint,
                            bool mergeAlpha)
{
    if (!sourceBitmapData)
    {
        VM& vm = GetVM();
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }
    if (!sourceRect)
    {
        VM& vm = GetVM();
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }
    if (!destPoint)
    {
        VM& vm = GetVM();
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }

    Render::DrawableImage* dest = getDrawableImageFromBitmapData(this);
    Render::DrawableImage* alpha = getDrawableImageFromBitmapData(alphaBitmapData);
    Render::DrawableImage* source = getDrawableImageFromBitmapData(sourceBitmapData);
    if (!source || !dest)
    {
        VM& vm = GetVM();
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eInvalidBitmapData, vm));
        return;
    }

    Render::Point<long> alphaPt;
    if (alphaPoint)
        alphaPt.SetPoint((long)alphaPoint->x, (long)alphaPoint->y);

    dest->CopyPixels(source,
                     Render::Rect<long>((long)sourceRect->x, (long)sourceRect->y,
                                        (long)(sourceRect->x + sourceRect->width),
                                        (long)(sourceRect->y + sourceRect->height)),
                     Render::Point<long>((long)destPoint->x, (long)destPoint->y),
                     alpha, &alphaPt, mergeAlpha);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422583e0

// @f4 0x142258ff0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::draw   as3_obj_display_bitmapdata.cpp:475
namespace f4m_142259000 {
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::draw
// src: PC_PDB_2019 0x142259000
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:474 (function body)

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef long             SInt32;

namespace GFx {

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h
class ASStringManager;
class ASStringNode
{
public:
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    ASStringNode* pNode;
    ~ASString() { pNode->Release(); }
};

} // namespace GFx

namespace Render {

// src: Scaleform GFx 4.3.28 Src/Render/Render_Types2D.h (Rect)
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
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect()                                 { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

    inline void SetRect(T l, T t, T r, T b)       { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)        { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

    inline const Rect<T>& operator = (const Rect<T> &r) { SetRect(r); return *this; }
};

// src: Scaleform GFx 4.3.28 Src/Render/Render_Twips.h:28
inline float TwipsToPixels(float x) { return x * 0.05f; }

// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};

template <>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    inline Matrix2x4() { SetIdentity(); }
    inline Matrix2x4(const Matrix2x4 &m) { SetMatrix(m); }
    inline Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
    }

    inline void SetMatrix(const Matrix2x4 &m)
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

    inline void SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
    {
        M[0][0] = v0_Sx;
        M[0][1] = v1_ShX;
        M[0][2] = v2_0;
        M[0][3] = v3_Tx;
        M[1][0] = v4_Shy;
        M[1][1] = v5_Sy;
        M[1][2] = v6_0;
        M[1][3] = v7_Ty;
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

    Matrix2x4& Append(const Matrix2x4& m);

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    static Matrix2x4 Scaling(T sx, T sy)
    {
        return Matrix2x4(sx,  0.0, 0.0, 0.0,
                         0.0, sy,  0.0, 0.0);
    }

    Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
    Matrix2x4& PrependScaling(T scale)    { return PrependScaling(scale, scale); }
};

typedef Matrix2x4<float> Matrix2F;

// src: Scaleform GFx 4.3.28 Src/Render/Render_CxForm.h
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    Cxform();
};

enum BlendMode
{
    Blend_None
};

class Image
{
};
class TreeNode;

// src: Scaleform GFx 4.3.28 Src/Render/Render_DrawableImage.h
class DrawableImage : public Image
{
public:
    void Draw(Image* source, const Matrix2F& matrix, const Cxform& cform, BlendMode blendMode,
              const Rect<SInt32>* clipRect, bool smoothing);
    void Draw(TreeNode* source, const Matrix2F& matrix, const Cxform& cform, BlendMode blendMode,
              const Rect<SInt32>* clipRect);
};

} // namespace Render

namespace GFx {

class MovieImpl
{
public:
    void UpdateAllRenderNodes();
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASMovieRootBase.h:57
class ASMovieRootBase
{
    UPInt       Unknown00[2];   // +0x00 (fields this function does not use)
    MovieImpl*  pMovieImpl;     // +0x10
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};

class DisplayObject : public DisplayObjectBase
{
};

namespace AS3 {

class VM;
class VMAppDomain;
class Object;
class Class;
class Traits;
class MovieRoot;

namespace ClassTraits { class Traits; }

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits
    };

    ~Value()
    {
        Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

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

    UInt32  Flags;
    void*   Bonus;
    void*   value[2];
};

// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eInvalidArgumentError = 1508,
        eArgumentError        = 2015
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID      ID;
        GFx::ASString Message;
    };

    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

private:
    char            Unknown00[0x1a0];   // +0x00 (fields this function does not use)
    VMAppDomain*    CurrentDomain;      // +0x1a0
};

// VM::ThrowArgumentError (called by address)
void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_MovieRoot.h
class ASVM : public VM
{
    char            Unknown1a8[0x2d0 - 0x1a8];  // (fields this function does not use)
    MovieRoot*      pMovieRoot;                 // +0x2d0
public:
    inline GFx::MovieImpl* GetMovieImpl() const;
};

class MovieRoot : public GFx::ASMovieRootBase
{
};

inline GFx::MovieImpl* ASVM::GetMovieImpl() const
{
    return pMovieRoot->GetMovieImpl();
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h
class Traits
{
    char    Unknown00[0x80];    // +0x00 (fields this function does not use)
    VM*     pVM;                // +0x80
public:
    VM& GetVM() const { return *pVM; }
};

// Traits::GetConstructor (called by address)
Class& AS3_Traits_GetConstructor(Traits* traits);

namespace ClassTraits {
class Traits : public AS3::Traits
{
};
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object
{
    char            Unknown00[0x28];    // +0x00 (fields this function does not use)
protected:
    AS3::Traits*    pTraits;            // +0x28
public:
    AS3::Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return pTraits->GetVM(); }
    Class& GetClass() const { return AS3_Traits_GetConstructor(pTraits); }
};

class Class : public Object
{
public:
    const ClassTraits::Traits& GetClassTraits() const { return static_cast<const ClassTraits::Traits&>(GetTraits()); }
};

namespace Instances {
namespace fl { class Object : public AS3::Object { }; }

namespace fl_geom {
class Matrix
{
public:
    Render::Matrix2F GetMatrixF() const;
};

class ColorTransform;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Geom/AS3_Obj_Geom_Rectangle.h
class Rectangle : public fl::Object
{
    char            Unknown30[0x10];    // +0x30 (fields this function does not use)
public:
    double GetX() const      { return x; }
    double GetY() const      { return y; }
    double GetWidth() const  { return width; }
    double GetHeight() const { return height; }
    double height;  // +0x40
    double width;   // +0x48
    double x;       // +0x50
    double y;       // +0x58
};
}

namespace fl_display {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObject.h
class DisplayObject : public fl::Object
{
    char                    Unknown30[0x30];    // +0x30 (fields this function does not use)
public:
    bool HasDisplayObject() const { return pDispObj != 0; }
    GFx::DisplayObject*     pDispObj;           // +0x60
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.h
class BitmapData : public fl::Object
{
public:
    void draw(const Value& result, Instances::fl::Object* source, Instances::fl_geom::Matrix* matrix,
              Instances::fl_geom::ColorTransform* colorTransform, const ASString& blendMode,
              Instances::fl_geom::Rectangle* clipRect, bool smoothing);
    Render::DrawableImage* getDrawableImageFromBitmapData(Instances::fl_display::BitmapData* sourceBitmapData);
    Render::Rect<SInt32> RectangleToRect(const Instances::fl_geom::Rectangle& rect)
    {
        return Render::Rect<SInt32>((SInt32)rect.GetX(), (SInt32)rect.GetY(),
            (SInt32)(rect.GetX() + rect.GetWidth()),
            (SInt32)(rect.GetY() + rect.GetHeight()));
    }
};
}
} // namespace Instances

namespace ClassTraits { namespace fl_geom {
class ColorTransform
{
public:
    static Render::Cxform GetCxformFromColorTransform(Instances::fl_geom::ColorTransform* value);
};
}}

namespace Classes { namespace fl_display {
class BlendMode
{
public:
    static Render::BlendMode GetBlendMode(const ASString& mode);
};
}}

namespace Instances { namespace fl_display {

using Render::Rect;
using Render::Matrix2F;
using Render::Cxform;
using Render::DrawableImage;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:474
void BitmapData::draw(const Value& result, Instances::fl::Object* source, Instances::fl_geom::Matrix* matrix, Instances::fl_geom::ColorTransform* colorTransform, const ASString& blendMode, Instances::fl_geom::Rectangle* clipRect, bool smoothing)
{
    if ( !source )
        return AS3_VM_ThrowArgumentError(&GetVM(), VM::Error(VM::eInvalidArgumentError, GetVM()));

    // Convert given parameters.
    Matrix2F mtx;
    if ( matrix )
        mtx.Append(matrix->GetMatrixF());

    Cxform cx;
    if ( colorTransform )
        cx = ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform(colorTransform);

    Render::BlendMode blend = Classes::fl_display::BlendMode::GetBlendMode(blendMode);

    Rect<SInt32> clip;
    if ( clipRect )
        clip = RectangleToRect(*clipRect);

    DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image)
        return AS3_VM_ThrowArgumentError(&GetVM(), VM::Error(VM::eArgumentError, GetVM()));

    if ( GetVM().IsOfType(AS3_Value_ctor(source), GetClass().GetClassTraits()))
    {
        Instances::fl_display::BitmapData* sourceBitmapData = static_cast<Instances::fl_display::BitmapData*>(source);
        DrawableImage* sourceImage = getDrawableImageFromBitmapData(sourceBitmapData);
        image->Draw(sourceImage, mtx, cx, blend, clipRect ? &clip : 0, smoothing);
    }
    else if ( GetVM().IsOfType(AS3_Value_ctor(source), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
    {
        // In the case we are drawing a DisplayObject, make sure to convert Twips -> Pixels.
        mtx.PrependScaling(Render::TwipsToPixels(1.0f));

        Instances::fl_display::DisplayObject* displayObject = static_cast<Instances::fl_display::DisplayObject*>(source);
        if (!displayObject->HasDisplayObject())
            return;
        Render::TreeNode* node = displayObject->pDispObj->GetRenderNode();

        // Force any active Shape drawing to be pushed into a TreeShape tree
        ASVM& asvm = static_cast<ASVM&>(GetVM());
        asvm.GetMovieImpl()->UpdateAllRenderNodes();

        image->Draw(node, mtx, cx, blend, clipRect ? &clip : 0);
    }
    else
    {
        AS3_VM_ThrowArgumentError(&GetVM(), VM::Error(VM::eInvalidArgumentError, GetVM()));
    }
}

}} // namespace Instances::fl_display

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142259000

// @f4 0x14225b0e0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::fillRect   as3_obj_display_bitmapdata.cpp:530
namespace f4m_14225b0f0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DrawableImage
        {
        public:
            void FillRect(const Rect<long>& rect, Color color);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    class BitmapData : public fl::Object
                    {
                    public:
                        void fillRect(const Value& result, fl_geom::Rectangle* rect, unsigned long color);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x14225b0f0
                    void BitmapData::fillRect(const Value& result, fl_geom::Rectangle* rect, unsigned long color)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        image->FillRect(Render::Rect<long>((long)rect->x, (long)rect->y, (long)(rect->x + rect->width), (long)(rect->y + rect->height)), color);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225b0f0

// @f4 0x14225bcf0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::generateFilterRect   as3_obj_display_bitmapdata.cpp:555
namespace f4m_14225bd00 {
// src: PC_PDB_2019 0x14225bd00 (function name, parameter names, locals bounds and argv)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (the rounding helper of the algorithm namespace)
    namespace Alg
    {
        template <typename T>
        inline int IRound(const T a)
        {
            return (a > 0.0) ? static_cast<int>(a + 0.5) : static_cast<int>(a - 0.5);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (class template Rect, its data base, the constructors, SetRect, the conversion to another element type, Width, Height)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect& rc) { SetRect(rc); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            template <class Other>
            operator Rect<Other>() const
            {
                return Rect<Other>(static_cast<Other>(x1), static_cast<Other>(y1), static_cast<Other>(x2), static_cast<Other>(y2));
            }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (twips and pixels, float and rectangle forms)
        inline float TwipsToPixels(float x) { return x * 0.05f; }
        inline float PixelsToTwips(float x) { return x * 20.0f; }

        inline RectF PixelsToTwips(const RectF& x)
        {
            return RectF(PixelsToTwips(x.x1), PixelsToTwips(x.y1), PixelsToTwips(x.x2), PixelsToTwips(x.y2));
        }

        // src: PDB 1.10.155 (class, the filter data)
        class Filter;

        // src: PDB 1.10.155 (class, CalcFilterRect)
        class DrawableImage
        {
        public:
            static void CalcFilterRect(RectF* result, const Rect<long>& sourceRect, Filter* filter);
        };
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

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
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
            // enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, SetNumber)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void SetNumber(double v);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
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

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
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

            // src: PDB 1.10.155 (class, ThrowArgumentError (called as AS3_VM_ThrowArgumentError, the map has no name for it)); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the null pointer and invalid argument errors)
                enum ErrorID
                {
                    eNullPointerError = 0x7d7,
                    eArgumentError = 0x7df
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& e);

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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, the members after the base are one gap)
            class Class : public Object
            {
            private:
                unsigned char unknown040[0x10];
            };

            // src: PDB 1.10.155 (class, base, members RectangleClass, _constructInstance, ConstructInstance); the members between the base and
            // RectangleClass are one gap (ConstructInstance is the library's template wrapper, the PDB lists _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                unsigned char unknown2d0[0xc8];
                SPtr<Class> RectangleClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members height, width, x, y, GetX, GetY, GetWidth, GetHeight)
                    class Rectangle : public fl::Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetWidth() const { return width; }
                        double GetHeight() const { return height; }

                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_filters
                {
                    // src: PDB 1.10.155 (class, base, member FilterData, GetFilterData)
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Render::Filter* GetFilterData() const { return FilterData; }

                        Render::Filter* FilterData;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, RectangleToRect, getDrawableImageFromBitmapData, generateFilterRect)
                    class BitmapData : public fl::Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.GetX()), static_cast<long>(rect.GetY()),
                                                      static_cast<long>(rect.GetX() + rect.GetWidth()),
                                                      static_cast<long>(rect.GetY() + rect.GetHeight()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
                        void generateFilterRect(SPtr<fl_geom::Rectangle>& result, fl_geom::Rectangle* sourceRect, fl_filters::BitmapFilter* filter);
                    };

                    // written after the Scaleform GFx 4.3 source: a missing source rectangle, filter or drawable image is an argument error; the
                    // source rectangle (whole pixels) is taken in twips to the drawable image's filter-rectangle calculation, and the resulting
                    // rectangle comes back in rounded pixels as x, y, width and height into a new flash.geom.Rectangle built through the
                    // VM's Rectangle class
                    void BitmapData::generateFilterRect(SPtr<fl_geom::Rectangle>& result, fl_geom::Rectangle* sourceRect, fl_filters::BitmapFilter* filter)
                    {
                        if (!sourceRect)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (!filter)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        Render::RectF bounds;
                        Render::RectF inputBounds = RectangleToRect(*sourceRect);
                        image->CalcFilterRect(&bounds, Render::PixelsToTwips(inputBounds), filter->GetFilterData());

                        Value argv[4];
                        argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.x1)));
                        argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.y1)));
                        argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Width())));
                        argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Height())));

                        ASVM& asvm = static_cast<ASVM&>(GetVM());
                        asvm.ConstructInstance(result, asvm.RectangleClass, 4, argv);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225bd00

// @f4 0x14225c030
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::getBounds   as3_obj_display_displayobject.cpp:892
namespace f4m_14225c040 {
// src: PC_PDB_2019 0x14225c040 (function name, parameter names, locals matrix, r, b and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template Rect and its data base: the four edges, the constructors, SetRect, the assignment, Width, Height)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            explicit Rect(T side) { SetRect(side, side); }
            Rect(const Rect& other) { SetRect(other); }
            Rect(T first, T second, T third, T fourth) { SetRect(first, second, third, fourth); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }

            void SetRect(T first, T second, T third, T fourth)
            {
                x1 = first;
                y1 = second;
                x2 = third;
                y2 = fourth;
            }
            void SetRect(T across, T down) { SetRect(0, 0, across, down); }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Prepend,
        // EncloseTransform, operator*=)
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

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }

            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }

            const Matrix2x4& operator*=(const Matrix2x4& other) { return Prepend(other); }

            void SetMatrix(const Matrix2x4& other)
            {
                M[0][0] = other.M[0][0];
                M[0][1] = other.M[0][1];
                M[0][2] = other.M[0][2];
                M[0][3] = other.M[0][3];
                M[1][0] = other.M[1][0];
                M[1][1] = other.M[1][1];
                M[1][2] = other.M[1][2];
                M[1][3] = other.M[1][3];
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

            void SetInverse(const Matrix2x4& other);

            Matrix2x4& Prepend(const Matrix2x4& other)
            {
                Matrix2x4 before = *this;
                M[0][0] = before.M[0][0] * other.M[0][0] + before.M[0][1] * other.M[1][0];
                M[1][0] = before.M[1][0] * other.M[0][0] + before.M[1][1] * other.M[1][0];
                M[0][1] = before.M[0][0] * other.M[0][1] + before.M[0][1] * other.M[1][1];
                M[1][1] = before.M[1][0] * other.M[0][1] + before.M[1][1] * other.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = before.M[0][0] * other.M[0][3] + before.M[0][1] * other.M[1][3] + before.M[0][3];
                M[1][3] = before.M[1][0] * other.M[0][3] + before.M[1][1] * other.M[1][3] + before.M[1][3];
                return *this;
            }

            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (twips to pixels, float and rectangle forms)
        inline float TwipsToPixels(float x) { return x * 0.05f; }

        inline RectF TwipsToPixels(const RectF& x)
        {
            return RectF(TwipsToPixels(x.x1), TwipsToPixels(x.y1), TwipsToPixels(x.x2), TwipsToPixels(x.y2));
        }

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        template <class T>
        void Matrix2x4<T>::SetInverse(const Matrix2x4& other)
        {
            T determinant = other.M[0][0] * other.M[1][1] - other.M[0][1] * other.M[1][0];
            if (determinant == 0.0f)
            {
                SetIdentity();
                M[0][3] = -other.M[0][3];
                M[1][3] = -other.M[1][3];
            }
            else
            {
                T inverseDeterminant = 1.0f / determinant;
                M[0][0] = other.M[1][1] * inverseDeterminant;
                M[1][1] = other.M[0][0] * inverseDeterminant;
                M[0][1] = -other.M[0][1] * inverseDeterminant;
                M[1][0] = -other.M[1][0] * inverseDeterminant;

                M[0][3] = -(M[0][0] * other.M[0][3] + M[0][1] * other.M[1][3]);
                M[1][3] = -(M[1][0] * other.M[0][3] + M[1][1] * other.M[1][3]);
            }
        }
    }

    // src: PDB 1.10.155 (class template, member pObject, the pointer access)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the virtual slots up to GetRectBounds, GetWorldMatrix)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void CreateRenderNode() = 0;
            virtual const Render::Matrix2F& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2F&);
            virtual const void* GetMatrix3D() const;
            virtual void SetMatrix3D(const void*);
            virtual bool GetProjectionMatrix3D(void*, bool) const;
            virtual void SetProjectionMatrix3D(const void*);
            virtual void ClearProjectionMatrix3D();
            virtual bool GetViewMatrix3D(void*, bool) const;
            virtual void SetViewMatrix3D(const void*);
            virtual void ClearViewMatrix3D();
            virtual void UpdateViewAndPerspective();
            virtual void UpdateTransform3D();
            virtual bool Has3D();
            virtual int GetBlendMode() const;
            virtual void SetBlendMode(int);
            virtual float GetRatio() const;
            virtual void SetRatio(float);
            virtual void SetScale9Grid(const Render::RectF&);
            virtual void PropagateScale9GridExists();
            virtual void SetX(double);
            virtual double GetX() const;
            virtual void SetY(double);
            virtual double GetY() const;
            virtual void SetZ(double);
            virtual double GetZ() const;
            virtual void SetXScale(double);
            virtual double GetXScale() const;
            virtual void SetYScale(double);
            virtual double GetYScale() const;
            virtual void SetZScale(double);
            virtual double GetZScale() const;
            virtual void SetRotation(double);
            virtual double GetRotation() const;
            virtual void SetXRotation(double);
            virtual double GetXRotation() const;
            virtual void SetYRotation(double);
            virtual double GetYRotation() const;
            virtual void SetFOV(double);
            virtual double GetFOV() const;
            virtual void SetFocalLength(double);
            virtual double GetFocalLength() const;
            virtual void SetProjectionCenter(Render::Point<float>);
            virtual Render::Point<float> GetProjectionCenter() const;
            virtual void SetWidth(double);
            virtual double GetWidth() const;
            virtual void SetHeight(double);
            virtual double GetHeight() const;
            virtual double GetMouseX() const;
            virtual double GetMouseY() const;
            virtual bool GetAcceptAnimMoves() const;
            virtual bool GetContinueAnimationFlag() const;
            virtual void SetAcceptAnimMoves(bool);
            virtual bool GetCacheAsBitmap() const;
            virtual void SetCacheAsBitmap(bool);
            virtual void SetFilters(const void*);
            virtual const void* GetFilters() const;
            virtual void SetVisible(bool);
            virtual bool GetVisible() const;
            virtual void ForceShutdown();
            virtual Render::RectF GetBounds(const Render::Matrix2F&) const;
            virtual Render::RectF GetRectBounds(const Render::Matrix2F&) const;

            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F world;
                GetWorldMatrix(&world);
                return world;
            }
        };

        // src: PDB 1.10.155 (class, base); the members after the base are not used here
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;
            class Value;
            class Multiname;
            class AbsoluteIndex;
            class CheckResult;
            class ASStringNode;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, SetPtr, the assignment from a pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                SPtr& SetPtr(T* p);
                SPtr& operator=(T* p) { return SetPtr(p); }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from a number, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, GetObject)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(float number) : Flags(kNumber), Bonus() { value.VNumber = number; }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObject() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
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

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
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

            // src: PDB 1.10.155 (class, the member CurrentDomain is not used here); the members are one gap up to the end of the base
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

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 11, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);
                virtual void AS3Constructor(unsigned int, const Value*);

                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, the virtual slot Construct, the members after the base are one gap)
            class Class : public Object
            {
            public:
                virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);

            private:
                unsigned char unknown040[0x10];
            };

            // src: PDB 1.10.155 (class, base, member RectangleClass); the members between the base and it are one gap
            class ASVM : public VM
            {
            public:
                unsigned char unknown2d0[0xc8];
                SPtr<Class> RectangleClass;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members height, width, x, y)
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj, the method getBounds); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        void getBounds(SPtr<fl_geom::Rectangle>& result, DisplayObject* targetCoordinateSpace);

                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };

                    // written after the Scaleform GFx 4.3 source: the object's rectangle in the coordinates of another display object (or its
                    // own when none is given or it is the same one): the target's inverse world matrix applied after this object's world
                    // matrix, the display object's rectangle bounds (taken before the transform) enclosed through that matrix, the result in
                    // pixels, and a flash.geom.Rectangle built from x, y, width and height through the VM's Rectangle class
                    void DisplayObject::getBounds(SPtr<fl_geom::Rectangle>& result, DisplayObject* targetCoordinateSpace)
                    {
                        Render::RectF b(0);
                        Render::Matrix2F matrix;

                        if (targetCoordinateSpace && targetCoordinateSpace != this)
                        {
                            matrix.SetInverse(targetCoordinateSpace->pDispObj->GetWorldMatrix());
                            matrix *= pDispObj->GetWorldMatrix();
                        }

                        matrix.EncloseTransform(&b, pDispObj->GetBounds(Render::Matrix2F()));

                        b = Render::TwipsToPixels(b);

                        Value params[] = { Value(b.x1), Value(b.y1), Value(b.Width()), Value(b.Height()) };
                        Value r;
                        static_cast<ASVM&>(GetVM()).RectangleClass->Construct(r, 4, params, true);
                        result = static_cast<fl_geom::Rectangle*>(r.GetObject());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225c040

// @f4 0x14225c690
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getColorBoundsRect   as3_obj_display_bitmapdata.cpp:582
namespace f4m_14225c6a0 {
// src: PC_PDB_2019 0x14225c6a0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x1, y1, x2, y2, Width, Height)
        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (class, GetColorBoundsRect)
        class DrawableImage
        {
        public:
            Rect<long> GetColorBoundsRect(unsigned long mask, unsigned long color, bool findColor);
        };
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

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
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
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

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, GetPtr,
            // AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }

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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and an integer, the destructor, the kind enumerators, GetKind, the weak-reference and kind helpers, Release,
            // ReleaseInternal, ReleaseWeakRef)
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
                Value(long v) : Flags(kInt), Bonus(), value(v) {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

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
                    VU(long v) : VInt(v) {}

                    long VInt;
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

            class VM;

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            template <class T>
            class SPtr;

            class Object;

            // src: PDB 1.10.155 (class, ThrowArgumentError (called as AS3_VM_ThrowArgumentError, the map has no name for it),
            // ConstructBuiltinObject, constructBuiltinObject); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the invalid argument error)
                enum ErrorID
                {
                    eArgumentError = 2015
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& e);

                template <class ObjT>
                CheckResult ConstructBuiltinObject(SPtr<ObjT>& pobj, const char* gname, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned argc, const Value* argv);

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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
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

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, getDrawableImageFromBitmapData, getColorBoundsRect)
                    class BitmapData : public Object
                    {
                    public:
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
                        void getColorBoundsRect(SPtr<fl_geom::Rectangle>& result, unsigned long mask, unsigned long color, bool findColor);
                    };

                    // written after the Scaleform GFx 4.3 source: the bounds of the pixels that match the color under the
                    // mask are found in the drawable image and handed to the ActionScript Rectangle constructor as
                    // x, y, width and height
                    void BitmapData::getColorBoundsRect(SPtr<fl_geom::Rectangle>& result, unsigned long mask, unsigned long color, bool findColor)
                    {
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        Render::Rect<long> rect = image->GetColorBoundsRect(mask, color, findColor);

                        Value args[] = { Value(rect.x1), Value(rect.y1), Value(rect.Width()), Value(rect.Height()) };
                        if (!GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args))
                            return;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225c6a0

// @f4 0x14225c9e0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getObjectsUnderPoint   as3_obj_display_displayobjectcontainer.cpp:280
namespace f4m_14225c9f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14225c9f0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct Iterator : public ConstIterator
    {
    };
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
struct ASStringNode
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    ~SPtr()
    {
        Release();
    }
public:
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
public:
    SelfType& operator =(const SelfType& other)
    {
        return Set(other);
    }
public:
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType*  GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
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
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
    inline Point<T>    TransformByInverse(const Point<T>& p) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline Point<T> Matrix2x4<T>::TransformByInverse(const Point<T>& p) const
{
    Point<T> pt;
    TransformByInverse(&pt, p);
    return pt;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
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
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
protected:
    virtual void Finalize_GC() ;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array;
}}
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    Pickable<Instances::fl::Array>              MakeArray() const;
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
};
}}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
}}
namespace Scaleform {
namespace GFx {
class DisplayObject;
class DisplayObjContainer;
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() ;
    virtual class AvmInteractiveObjBase*    ToAvmInteractiveObjBase() =0;
    virtual class AvmSpriteBase*            ToAvmSpriteBase() =0;
    virtual class AvmButtonBase*            ToAvmButttonBase() =0;
    virtual class AvmTextFieldBase*         ToAvmTextFieldBase() =0;
    virtual class AvmDisplayObjContainerBase* ToAvmDispContainerBase() =0;
    virtual const char*                     GetAbsolutePath(String *ppath) const =0;
    virtual bool                            HasEventHandler(const EventId& id) const =0;
    virtual bool                            OnEvent(const EventId& id) =0;
    virtual void                            OnEventLoad()   =0;
    virtual void                            OnEventUnload() =0;
    virtual bool                            OnUnloading(bool mayRemove)   =0;
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
public:
    AvmDisplayObjBase*      GetAvmObjImpl();
    void                    GetWorldMatrix(Matrix *pmat) const;
    Matrix                  GetWorldMatrix() const              { Matrix m; GetWorldMatrix(&m); return m; }
public:
    bool                        IsScriptableObject() const
    {
        return (Flags & Mask_ScriptableObject) != 0;
    }
    DisplayObject*              CharToScriptableObject_Unsafe();
    DisplayObjContainer*        CharToDisplayObjContainer_Unsafe();
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
    UInt8                   BlendMode;
    UInt8                   AvmObjOffset;
};
class DisplayObject : public DisplayObjectBase
{
};
inline
DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe()
{
    return static_cast<DisplayObject*>(this);
}
inline
AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances {
    namespace fl_events
    {
        class Event;
    }
}
namespace Instances { namespace fl_events
{
    class EventDispatcher : public Instances::fl::Object
    {
    public:
        struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem>
        {
        };
    public:
        AS3::VM&                        VMRef;
        AutoPtr<EventDispatcherImpl>    pImpl;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    namespace fl_display
    {
        class LoaderInfo;
    }
}
namespace Instances { namespace fl_display
{
    class DisplayObject : public Instances::fl_events::EventDispatcher
    {
    public:
        SPtr<LoaderInfo>        pLoaderInfo;
        Ptr<GFx::DisplayObject> pDispObj;
    };
}}
}}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
};
class DisplayObjContainer : public InteractiveObject
{
};
inline
DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
{
    return static_cast<DisplayObjContainer*>(this);
}
}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj :
    public NewOverrideBase<StatMV_ActionScript_Mem>,
    public AvmDisplayObjBase
{
private:
    SPtr<Instances::fl_display::DisplayObject>  pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
    DisplayObject*                  pDispObj;
    const char*                     pClassName;
    VMAppDomain*                    AppDomain;
    UByte                       Flags;
private:
    virtual void Bind(DisplayObject* po);
public:
    virtual void                            OnRemoved(bool byTimeline);
    virtual unsigned                        CreateASInstance(bool execute);
    virtual const char*                     GetDefaultASClassName() const ;
    virtual String&                         GetASClassName(String* className) const;
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    virtual void                            ForceShutdown();
    virtual void                            PropagateEvent(const Instances::fl_events::Event&, bool inclChildren = true);
    virtual void                            OnAdded(bool byTimeline);
    virtual bool                            GetObjectsUnderPoint
        (ArrayDH<Ptr<DisplayObjectBase> >* destArray, const PointF& pt) const;
};
inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}
inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        UPInt v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = (pAS3RawPtr)?pAS3RawPtr:pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void PushBack(const Value& v);
};
}
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        inline void PushBack(const Value& v) { SA.PushBack(v); }
    private:
        Impl::SparseArray SA;
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    class InteractiveObject : public Instances::fl_display::DisplayObject
    {
    };
}}
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmInteractiveObj :
    public AvmDisplayObj,
    public AvmInteractiveObjBase
{
    UInt8       MouseOverCnt;
};
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObjContainer :
    public AvmInteractiveObj,
    public AvmDisplayObjContainerBase
{
};
inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_geom
{
    class Point : public Instances::fl::Object
    {
    public:
        Value::Number x;
        Value::Number y;
    public:
        Value::Number GetX() const {return x;}
        Value::Number GetY() const {return y;}
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    class DisplayObjectContainer : public Instances::fl_display::InteractiveObject
    {
    public:
        void getObjectsUnderPoint(SPtr<Instances::fl::Array>& result, Instances::fl_geom::Point* point);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    void DisplayObjectContainer::getObjectsUnderPoint(SPtr<Instances::fl::Array>& result, Instances::fl_geom::Point* point)
    {
        (result);(point);
        GFx::DisplayObjContainer* container = pDispObj->CharToDisplayObjContainer_Unsafe();
        GFx::DisplayObject::Matrix m = container->GetWorldMatrix();
        PointF pt((float)PixelsToTwips(point->GetX()), (float)PixelsToTwips(point->GetY()));
        Render::PointF p = m.TransformByInverse(pt);
        ArrayDH<Ptr<DisplayObjectBase> > arr(GetVM().GetMemoryHeap());
        ToAvmDisplayObjContainer(container)->GetObjectsUnderPoint(&arr, p);
        SPtr<Instances::fl::Array> asArray = GetVM().MakeArray();
        for (UPInt i = 0, n = arr.GetSize(); i < n; ++i)
        {
            if (arr[i]->IsScriptableObject())
            {
                AvmDisplayObj* avobj = ToAvmDisplayObj(arr[i]->CharToScriptableObject_Unsafe());
                if (!avobj->GetAS3Obj())
                    avobj->CreateASInstance(true);
                asArray->PushBack(AS3_Value_ctor(avobj->GetAS3Obj()));
            }
        }
        result = asArray;
    }
}}
}}}
}   // namespace f4m_14225c9f0

// @f4 0x14225cec0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getPixels   as3_obj_display_bitmapdata.cpp:616
namespace f4m_14225ced0 {
// ByteArrayPixelProvider vftable (no symbol-map name)
extern const void* const DAT_142edba88[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            DIPixelProvider() {}
            DIPixelProvider(const void* const* vt) : vfptr(vt) {}
            const void* const* vfptr;
        };

        class DrawableImage
        {
        public:
            bool GetPixels(DIPixelProvider& provider, const Rect<long>& rect);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                static const Value& GetUndefined();
            };

            class Object;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                virtual ~RefCountBaseGC();

            private:
                void ReleaseInternal() const;

            public:
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                __forceinline SPtr& operator=(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* name, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* name, unsigned argc, const Value* argv);

            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public RefCountBaseGC<328>
                    {
                    public:

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_utils
                {
                    class ByteArray : public fl::Object
                    {
                    public:
                        unsigned GetLength() const { return Length; }
                        void lengthSet(const Value& result, unsigned long value);

                        unsigned Flags40;
                        unsigned long Position;
                        unsigned long Length;
                        void* Data[3];
                    };
                }

                namespace fl_display
                {
                    class ByteArrayPixelProvider : public Render::DIPixelProvider
                    {
                    public:
                        ByteArrayPixelProvider(fl_utils::ByteArray& ba) : DIPixelProvider(DAT_142edba88), BA(ba) {}

                        fl_utils::ByteArray& GetByteArray() const { return BA; }

                        fl_utils::ByteArray& BA;
                    };
                }

                namespace fl_display
                {
                    inline Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& r)
                    {
                        return Render::Rect<long>((long)r.x, (long)r.y, (long)(r.x + r.width), (long)(r.y + r.height));
                    }

                    class BitmapData : public fl::Object
                    {
                    public:
                        void getPixels(SPtr<fl_utils::ByteArray>& result, fl_geom::Rectangle* rect);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x14225ced0
                    void BitmapData::getPixels(SPtr<fl_utils::ByteArray>& result, fl_geom::Rectangle* rect)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        Render::Rect<long> r = RectangleToRect(*rect);
                        if (r.Width() == 0 || r.Height() == 0)
                            return;
                        if (!GetVM().ConstructBuiltinObject(result, "flash.utils.ByteArray"))
                        {
                            result = 0;
                            return;
                        }
                        fl_utils::ByteArray* ba = result.pObject;
                        ba->lengthSet(Value::GetUndefined(), r.Width() * r.Height() * 4);
                        ByteArrayPixelProvider provider(*result);
                        image->GetPixels(provider, r);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225ced0

// @f4 0x14225d0c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::getRect   as3_obj_display_displayobject.cpp:922
namespace f4m_14225d0d0 {
// src: PC_PDB_2019 0x14225d0d0 (function name, parameter names, locals matrix, r, b and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template Rect and its data base: the four edges, the constructors, SetRect, the assignment, Width, Height)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            explicit Rect(T val) { SetRect(val, val); }
            Rect(const Rect& rc) { SetRect(rc); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            const Rect& operator=(const Rect& r)
            {
                SetRect(r);
                return *this;
            }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(T w, T h) { SetRect(0, 0, w, h); }
            void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Prepend,
        // EncloseTransform, operator*=)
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

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            const Matrix2x4& operator*=(const Matrix2x4& m) { return Prepend(m); }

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

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t = *this;
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (twips to pixels, float and rectangle forms)
        inline float TwipsToPixels(float x) { return x * 0.05f; }

        inline RectF TwipsToPixels(const RectF& x)
        {
            return RectF(TwipsToPixels(x.x1), TwipsToPixels(x.y1), TwipsToPixels(x.x2), TwipsToPixels(x.y2));
        }

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    // src: PDB 1.10.155 (class template, member pObject, the pointer access)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the virtual slots up to GetRectBounds, GetWorldMatrix)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void CreateRenderNode() = 0;
            virtual const Render::Matrix2F& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2F&);
            virtual const void* GetMatrix3D() const;
            virtual void SetMatrix3D(const void*);
            virtual bool GetProjectionMatrix3D(void*, bool) const;
            virtual void SetProjectionMatrix3D(const void*);
            virtual void ClearProjectionMatrix3D();
            virtual bool GetViewMatrix3D(void*, bool) const;
            virtual void SetViewMatrix3D(const void*);
            virtual void ClearViewMatrix3D();
            virtual void UpdateViewAndPerspective();
            virtual void UpdateTransform3D();
            virtual bool Has3D();
            virtual int GetBlendMode() const;
            virtual void SetBlendMode(int);
            virtual float GetRatio() const;
            virtual void SetRatio(float);
            virtual void SetScale9Grid(const Render::RectF&);
            virtual void PropagateScale9GridExists();
            virtual void SetX(double);
            virtual double GetX() const;
            virtual void SetY(double);
            virtual double GetY() const;
            virtual void SetZ(double);
            virtual double GetZ() const;
            virtual void SetXScale(double);
            virtual double GetXScale() const;
            virtual void SetYScale(double);
            virtual double GetYScale() const;
            virtual void SetZScale(double);
            virtual double GetZScale() const;
            virtual void SetRotation(double);
            virtual double GetRotation() const;
            virtual void SetXRotation(double);
            virtual double GetXRotation() const;
            virtual void SetYRotation(double);
            virtual double GetYRotation() const;
            virtual void SetFOV(double);
            virtual double GetFOV() const;
            virtual void SetFocalLength(double);
            virtual double GetFocalLength() const;
            virtual void SetProjectionCenter(Render::Point<float>);
            virtual Render::Point<float> GetProjectionCenter() const;
            virtual void SetWidth(double);
            virtual double GetWidth() const;
            virtual void SetHeight(double);
            virtual double GetHeight() const;
            virtual double GetMouseX() const;
            virtual double GetMouseY() const;
            virtual bool GetAcceptAnimMoves() const;
            virtual bool GetContinueAnimationFlag() const;
            virtual void SetAcceptAnimMoves(bool);
            virtual bool GetCacheAsBitmap() const;
            virtual void SetCacheAsBitmap(bool);
            virtual void SetFilters(const void*);
            virtual const void* GetFilters() const;
            virtual void SetVisible(bool);
            virtual bool GetVisible() const;
            virtual void ForceShutdown();
            virtual Render::RectF GetBounds(const Render::Matrix2F&) const;
            virtual Render::RectF GetRectBounds(const Render::Matrix2F&) const;

            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }
        };

        // src: PDB 1.10.155 (class, base); the members after the base are not used here
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;
            class Value;
            class Multiname;
            class AbsoluteIndex;
            class CheckResult;
            class ASStringNode;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, SetPtr, the assignment from a pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                SPtr& SetPtr(T* p);
                SPtr& operator=(T* p) { return SetPtr(p); }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from a number, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, GetObject)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(float v) : Flags(kNumber), Bonus() { value.VNumber = v; }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObject() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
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

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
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

            // src: PDB 1.10.155 (class, the member CurrentDomain is not used here); the members are one gap up to the end of the base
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

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 11, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);
                virtual void AS3Constructor(unsigned int, const Value*);

                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, the virtual slot Construct, the members after the base are one gap)
            class Class : public Object
            {
            public:
                virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);

            private:
                unsigned char unknown040[0x10];
            };

            // src: PDB 1.10.155 (class, base, member RectangleClass); the members between the base and it are one gap
            class ASVM : public VM
            {
            public:
                unsigned char unknown2d0[0xc8];
                SPtr<Class> RectangleClass;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members height, width, x, y)
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj, the method getRect); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        void getRect(SPtr<fl_geom::Rectangle>& result, DisplayObject* targetCoordinateSpace);

                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };

                    // written after the Scaleform GFx 4.3 source: the object's rectangle in the coordinates of another display object (or its
                    // own when none is given or it is the same one): the target's inverse world matrix applied after this object's world
                    // matrix, the display object's rectangle bounds (taken before the transform) enclosed through that matrix, the result in
                    // pixels, and a flash.geom.Rectangle built from x, y, width and height through the VM's Rectangle class
                    void DisplayObject::getRect(SPtr<fl_geom::Rectangle>& result, DisplayObject* targetCoordinateSpace)
                    {
                        Render::RectF b(0);
                        Render::Matrix2F matrix;

                        if (targetCoordinateSpace && targetCoordinateSpace != this)
                        {
                            matrix.SetInverse(targetCoordinateSpace->pDispObj->GetWorldMatrix());
                            matrix *= pDispObj->GetWorldMatrix();
                        }

                        matrix.EncloseTransform(&b, pDispObj->GetRectBounds(Render::Matrix2F()));

                        b = Render::TwipsToPixels(b);

                        Value params[] = { Value(b.x1), Value(b.y1), Value(b.Width()), Value(b.Height()) };
                        Value r;
                        static_cast<ASVM&>(GetVM()).RectangleClass->Construct(r, 4, params, true);
                        result = static_cast<fl_geom::Rectangle*>(r.GetObject());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225d0d0

// @f4 0x14225d410
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getVector   as3_obj_display_bitmapdata.cpp:644
namespace f4m_14225d420 {
// VectorUIntPixelProvider vftable (no symbol-map name)
extern const void* const DAT_142edbaa8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            DIPixelProvider() {}
            DIPixelProvider(const void* const* vt) : vfptr(vt) {}
            const void* const* vfptr;
        };

        class DrawableImage
        {
        public:
            bool GetPixels(DIPixelProvider& provider, const Rect<long>& rect);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                static const Value& GetUndefined();
            };

            class Object;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                virtual ~RefCountBaseGC();

            private:
                void ReleaseInternal() const;

            public:
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                __forceinline SPtr& operator=(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* name, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* name, unsigned argc, const Value* argv);

            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public RefCountBaseGC<328>
                    {
                    public:

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_vec
                {
                    class Vector_uint : public fl::Object
                    {
                    public:
                        void lengthSet(const Value& result, unsigned long value);
                    };
                }

                namespace fl_display
                {
                    class VectorUIntPixelProvider : public Render::DIPixelProvider
                    {
                    public:
                        VectorUIntPixelProvider(fl_vec::Vector_uint& v) : DIPixelProvider(DAT_142edbaa8), Position(0), Vec(v) {}

                        unsigned Position;
                        fl_vec::Vector_uint& Vec;
                    };
                }

                namespace fl_display
                {
                    inline Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& r)
                    {
                        return Render::Rect<long>((long)r.x, (long)r.y, (long)(r.x + r.width), (long)(r.y + r.height));
                    }

                    class BitmapData : public fl::Object
                    {
                    public:
                        void getVector(SPtr<fl_vec::Vector_uint>& result, fl_geom::Rectangle* rect);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x14225d420
                    void BitmapData::getVector(SPtr<fl_vec::Vector_uint>& result, fl_geom::Rectangle* rect)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        Render::Rect<long> r = RectangleToRect(*rect);
                        if (r.Width() == 0 || r.Height() == 0)
                            return;
                        if (!GetVM().ConstructBuiltinObject(result, "Vector.<uint>"))
                        {
                            result = 0;
                            return;
                        }
                        fl_vec::Vector_uint* ba = result.pObject;
                        ba->lengthSet(Value::GetUndefined(), r.Width() * r.Height() * 4);
                        VectorUIntPixelProvider provider(*result);
                        image->GetPixels(provider, r);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225d420

// @f4 0x14225d630
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::globalToLocal3D   as3_obj_display_displayobject.cpp:964
namespace f4m_14225d640 {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
};

template <class T>
class Point3 {
public:
    T x;
    T y;
    T z;

    Point3() {}
    Point3(T px, T py, T pz) : x(px), y(py), z(pz) {}
};

} // namespace Render

template <class T>
class Ptr {
public:
    T* pObject;
};

namespace GFx {

class DisplayObjectBase {
public:
    Render::Point3<float> GlobalToLocal3D(const Render::Point<float>& pt) const;
};

class DisplayObject : public DisplayObjectBase {
};

namespace AS3 {

class Object;

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kThunk = 9
    };

    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    union {
        double VNumber;
        Object* VObject;
    } value;
    void* Pad18;

    Value() : Flags(0), Bonus(0) {}
    Value(double v) : Flags(4), Bonus(0) { value.VNumber = v; }

    ~Value() {
        if ((int)(Flags & 0x1F) > kThunk) {
            if ((uint8_t)(Flags >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr<T>& SetPtr(T* p);
};

class Class {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false) = 0;
};

class VM {
public:
    uint8_t pad00[0x3b0];
    Class* pVector3DClass;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

namespace Instances {

namespace fl {
class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x10];
};
} // namespace fl

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t pad40[0x18];
};
} // namespace fl_events

namespace fl_geom {
class Point : public fl::Object {
public:
    double x;
    double y;
};

class Vector3D : public fl::Object {
};
} // namespace fl_geom

namespace fl_display {
class LoaderInfo;

class DisplayObject : public fl_events::EventDispatcher {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    void* pReleaseProxy;

    void globalToLocal3D(SPtr<fl_geom::Vector3D>& result, fl_geom::Point* point);
};
} // namespace fl_display

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14225d640
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::globalToLocal3D(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* point)
{
    Render::Point<float> ptIn((float)(point->x * 20.0), (float)(point->y * 20.0));
    Render::Point3<float> r;
    r = pDispObj.pObject->GlobalToLocal3D(ptIn);

    Value params[3] = {
        Value((double)(r.x * 0.05f)),
        Value((double)(r.y * 0.05f)),
        Value((double)(r.z * 0.05f))
    };

    Value res;
    pTraits->pVM->pVector3DClass->Construct(res, 3, params, true);
    result.SetPtr((Instances::fl_geom::Vector3D*)res.value.VObject);
}
}   // namespace f4m_14225d640

// @f4 0x14225e0a0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::histogram   as3_obj_display_bitmapdata.cpp:726
namespace f4m_14225e0b0 {
// src: scaleform_gfx_4328/Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:723-764
// src: PC_PDB_2019 0x14225e0b0 (Scaleform::GFx::AS3::Instances::fl_display::BitmapData::histogram)

namespace Scaleform
{
    typedef long SInt32;
    typedef unsigned long UInt32;
    typedef size_t UPInt;
    typedef double Double;

    namespace Render
    {
        template <typename T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <typename T>
        class Rect : public RectData<T>
        {
        public:
            inline Rect() { SetRect(0, 0, 0, 0); }
            inline Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            inline void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            inline const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        class DrawableImage
        {
        public:
            void Histogram(Rect<SInt32>* rect, unsigned colors[4][256]);
        };
    }

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            UInt32 RefCount;
            UInt32 HashFlags;
            unsigned Size;

            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) {}
            ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}

            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            enum { Mem_Stat = 0x148 };

            class VM;
            class VMAppDomain;
            class Object;
            class Traits;
            class WeakProxy;
            class GASRefCountBase;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Object;
                    class Namespace;
                }
                namespace fl_geom
                {
                    class Rectangle;
                }
                namespace fl_vec
                {
                    class Vector_double;
                }
                namespace fl_display
                {
                    class BitmapData;
                }
            }

            template <int Stat>
            class RefCountCollector;

            template <int Stat = Mem_Stat>
            class RefCountBaseGC
            {
            public:
                typedef class RefCountCollector<Stat> Collector;
                typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);

            private:
                enum
                {
                    Mask_RefCount = 0x03FFFFF,
                    Shift_State = 28,
                    Mask_State = 0x7,
                    Flag_ToBeFinalized = 0x0400000
                };

                enum States
                {
                    State_InUse = 0
                };

                union
                {
                    mutable Collector* _pRCC;
                    mutable UPInt pRCCRaw;
                };
                mutable const RefCountBaseGC* pNext;
                mutable const RefCountBaseGC* pPrev;
                mutable UInt32 RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
                bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
                void SetState(States c) const
                {
                    RefCount = (RefCount & ~(Mask_State << Shift_State)) | (((UInt32)c & Mask_State) << Shift_State);
                }

                virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;

                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC() {}
                virtual void Finalize_GC() {}

            public:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~Flag_ToBeFinalized;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;
                    Decrement();
                    ReleaseInternal();
                }
            };

            class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
            {
            };

            template <typename T>
            class SPtr
            {
            public:
                typedef T ObjType;
                typedef SPtr<T> SelfType;

                SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
                SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SelfType& operator=(ObjType* p) { return SetPtr(p); }
                SelfType& SetPtr(ObjType* p);

                ObjType* operator->() const { return pObject; }
                ObjType& operator*() const { return *pObject; }
                ObjType* GetPtr() const { return pObject; }
                operator ObjType*() const { return pObject; }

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
                        if ((Scaleform::UPInt)pObject & 1)
                            pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable ObjType* pObject;
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                CheckResult& operator=(const CheckResult& other);
                bool Result;
            };

            class Value
            {
            public:
                typedef Double Number;

                enum KindType
                {
                    kUndefined = 0,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kMethodInd,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                Value() : Flags(kUndefined) {}
                explicit Value(UInt32 v) : Flags(kUInt), value(v) {}

                template <typename OT>
                explicit Value(const SPtr<OT>& v) : Flags(kUndefined)
                {
                    AssignUnsafe(v);
                }

                ~Value() { Release(); }

                template <typename OT>
                void AssignUnsafe(const SPtr<OT>& v)
                {
                    AssignUnsafe(v.GetPtr());
                }
                void AssignUnsafe(Object* v);

                Object* GetObject() const { return value.VS._1.VObj; }

                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsUndefined(const KindType k) { return k == kUndefined; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

            private:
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

                union Extra
                {
                    Extra() : pWeakProxy(NULL) {}
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    SInt32 VInt;
                    UInt32 VUInt;
                    ASStringNode* VStr;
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
                    VU(UInt32 v) { VS._1.VUInt = v; }
                    double VNumber;
                    VStruct VS;
                };

                UInt32 Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                enum MultinameKind
                {
                    MN_Invalid = 0
                };
            }

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t traitsData[0x58];
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
                uint8_t dynAttrsAndUserData[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public Instances::fl::Object
                    {
                    public:
                        Value::Number GetX() const { return x; }
                        Value::Number GetY() const { return y; }
                        Value::Number GetWidth() const { return width; }
                        Value::Number GetHeight() const { return height; }

                        Value::Number height;
                        Value::Number width;
                        Value::Number x;
                        Value::Number y;
                    };
                }

                namespace fl_vec
                {
                    class Vector_double : public Instances::fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class BitmapData : public Instances::fl::Object
                    {
                    public:
                        // Q14: listing-verified SDK inline helper from AS3_Obj_Display_BitmapData.cpp (0 calls in disasm)
                        Render::Rect<SInt32> RectangleToRect(const Instances::fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<SInt32>(
                                (SInt32)rect.GetX(), (SInt32)rect.GetY(),
                                (SInt32)(rect.GetX() + rect.GetWidth()),
                                (SInt32)(rect.GetY() + rect.GetHeight()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(Instances::fl_display::BitmapData* sourceBitmapData);
                        void histogram(SPtr<Instances::fl::Object>& result, Instances::fl_geom::Rectangle* hRect);
                    };
                }
            }
        }
    }
}

extern void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM*, const void*); // src: PC_PDB_2019 0x1420d83e0 (Scaleform::GFx::AS3::VM::ThrowArgumentError)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM
            {
            public:
                enum ErrorID
                {
                    eArgumentError = 2015
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                void ThrowArgumentError(const Error& e)
                {
                    AS3_VM_ThrowArgumentError(this, &e);
                }

                bool IsException() const { return HandleException; }

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                template <class C>
                CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname,
                                                   unsigned argc = 0, const Value* argv = NULL)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

                CheckResult ConstructBuiltinValue(Value& v, const char* gname,
                                                  unsigned argc = 0, const Value* argv = NULL)
                {
                    Construct(gname, GetCurrentAppDomain(), v, argc, argv);
                    return (!IsException() && !v.IsNullOrUndefined());
                }

            private:
                bool Construct(const char* gname, VMAppDomain& appDomain, Value& result,
                               unsigned argc = 0, const Value* argv = NULL, bool extCall = true);
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname,
                                                   unsigned argc, const Value* argv);

                uint8_t vmPrefix[0xA8];
                bool HandleException;
                uint8_t vmMid[0xF7];
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    void BitmapData::histogram(SPtr<Instances::fl::Object>& result, Instances::fl_geom::Rectangle* hRect)
                    {
                        Render::Rect<SInt32> hr;
                        Render::Rect<SInt32>* rect = 0;
                        if (hRect)
                        {
                            hr = RectangleToRect(*hRect);
                            rect = &hr;
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        unsigned colors[4][256];
                        image->Histogram(rect, colors);

                        // Now make the return value.
                        Value topargs[] = {Value((UInt32)4)};
                        Value resVal;
                        if (!GetVM().ConstructBuiltinValue(resVal, "Vector.<Vector.<Number>>", 1, topargs))
                            return;
                        result = (Instances::fl::Object*)resVal.GetObject();

                        SPtr<Instances::fl_vec::Vector_double> vectors[4];
                        for (unsigned i = 0; i < 4; ++i)
                        {
                            Value args[] = {Value((UInt32)256)};
                            if (!GetVM().ConstructBuiltinObject(vectors[i], "Vector.<Number>", 1, args))
                                return;
                            for (unsigned j = 0; j < 256; ++j)
                            {
                                Multiname mn(GetVM().GetPublicNamespace(), Value((UInt32)j));
                                if (!vectors[i]->SetProperty(mn, Value((UInt32)colors[i][j])))
                                    return;
                            }
                            Multiname topmn(GetVM().GetPublicNamespace(), Value((UInt32)i));
                            if (!result->SetProperty(topmn, Value(vectors[i])))
                                return;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225e0b0

// @f4 0x14225e7c0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::hitTest   as3_obj_display_bitmapdata.cpp:669
namespace f4m_14225e7d0 {
// src: PC_PDB_2019 0x14225e7d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (a > b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructors, SetPoint, the assignment)
        template <class T>
        class Point
        {
        public:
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

        // src: PDB 1.10.155 (class template, members Width and Height, the constructors, SetSize)
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) { SetSize(w, h); }
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h)
            {
                Width = w;
                Height = h;
            }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (struct template, members x1, y1, x2, y2)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (class template, base, the constructors, SetRect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl, sz); }
            Rect(const Rect& rc) { SetRect(rc); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(T left, T top, const Size<T>& sz) { SetRect(left, top, left + sz.Width, top + sz.Height); }
            void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, sz); }
        };

        // src: PDB 1.10.155 (class, the base of the images)
        class ImageBase
        {
        };

        // src: PDB 1.10.155 (class, base, both HitTest forms)
        class DrawableImage : public ImageBase
        {
        public:
            bool HitTest(const Point<long>& firstPoint, Rect<long>& rect, unsigned int alphaThreshold);
            bool HitTest(ImageBase* secondImage, const Point<long>& firstPoint, const Point<long>& secondPoint,
                         unsigned int firstAlphaThreshold, unsigned int secondAlphaThreshold);
        };
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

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
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, member pImage, GetImage); the members before it are one gap
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

        private:
            unsigned char unknown000[0x18];
            Render::ImageBase* pImage;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, GetObject)
            class Value
            {
            public:
                Object* GetObject() const { return value.VS._1.VObj; }

            private:
                union V1U
                {
                    ASStringNode* VStr;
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain, ThrowArgumentError (called as AS3_VM_ThrowArgumentError, the map has no name for it));
            // the members before the current domain are one gap, those after it another
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the argument errors)
                enum ErrorID
                {
                    eInvalidArgumentError = 0x5e4,
                    eArgumentError = 0x7df
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }
                void AS3_VM_ThrowArgumentError(const Error& e);

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members x and y, GetX, GetY): the ActionScript Point
                    class Point : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }

                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (class, base, members height, width, x and y, the getters): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetWidth() const { return width; }
                        double GetHeight() const { return height; }

                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    class BitmapData;

                    // src: PDB 1.10.155 (class, base, member pBitmapData, GetImageResource); the members of the display object between are one gap
                    class Bitmap : public Object
                    {
                    public:
                        ImageResource* GetImageResource() const;

                    private:
                        unsigned char unknown040[0x30];
                        SPtr<BitmapData> pBitmapData;
                    };

                    // src: PDB 1.10.155 (class, base, the members after the object are one gap, RectangleToRect, PointToPoint,
                    // getDrawableImageFromBitmapData, GetImageResource, hitTest)
                    class BitmapData : public Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.GetX()), static_cast<long>(rect.GetY()),
                                                      static_cast<long>(rect.GetX() + rect.GetWidth()),
                                                      static_cast<long>(rect.GetY() + rect.GetHeight()));
                        }

                        Render::Point<long> PointToPoint(const fl_geom::Point& pt)
                        {
                            return Render::Point<long>(static_cast<long>(pt.GetX()), static_cast<long>(pt.GetY()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
                        ImageResource* GetImageResource();

                        void hitTest(bool& result, fl_geom::Point* firstPoint, unsigned long firstAlphaThreshold, const Value& secondObject,
                                     fl_geom::Point* secondBitmapDataPoint, unsigned long secondAlphaThreshold);

                    private:
                        unsigned char unknown040[0x28];
                    };

                    inline ImageResource* Bitmap::GetImageResource() const
                    {
                        return pBitmapData ? pBitmapData->GetImageResource() : 0;
                    }

                    // written after the Scaleform GFx 4.3 source: the first bitmap's image is hit-tested at the first point against
                    // the second object, which may be a rectangle, a point (a one-pixel rectangle, with the alpha threshold at least 1),
                    // a bitmap (its image resource's image) or a bitmap data (its drawable image, at the second point); a bitmap
                    // without an image leaves the result alone and any other kind throws the invalid-argument error
                    void BitmapData::hitTest(bool& result, fl_geom::Point* firstPoint, unsigned long firstAlphaThreshold, const Value& secondObject,
                                             fl_geom::Point* secondBitmapDataPoint, unsigned long secondAlphaThreshold)
                    {
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        Render::Point<long> fp = PointToPoint(*firstPoint);

                        if (GetVM().IsOfType(secondObject, "flash.geom.Rectangle", GetVM().GetCurrentAppDomain()))
                        {
                            fl_geom::Rectangle* r = static_cast<fl_geom::Rectangle*>(secondObject.GetObject());
                            Render::Rect<long> rect = RectangleToRect(*r);
                            result = image->HitTest(fp, rect, firstAlphaThreshold);
                            return;
                        }
                        else if (GetVM().IsOfType(secondObject, "flash.geom.Point", GetVM().GetCurrentAppDomain()))
                        {
                            fl_geom::Point* pt = static_cast<fl_geom::Point*>(secondObject.GetObject());
                            Render::Rect<long> rect = Render::Rect<long>(PointToPoint(*pt), Render::Size<long>(1, 1));
                            // flash does not respect an alpha threshold of 0 for a point alone, so it is raised to 1
                            result = image->HitTest(fp, rect, Alg::Max<unsigned int>(1, firstAlphaThreshold));
                            return;
                        }

                        Render::ImageBase* secondImage = 0;
                        Render::Point<long> sp(0, 0);

                        if (GetVM().IsOfType(secondObject, "flash.display.Bitmap", GetVM().GetCurrentAppDomain()))
                        {
                            Bitmap* bitmap = static_cast<Bitmap*>(secondObject.GetObject());
                            ImageResource* imgres = bitmap->GetImageResource();
                            if (!imgres)
                                return;
                            secondImage = imgres->GetImage();
                            if (!secondImage)
                                return;
                        }
                        else if (GetVM().IsOfType(secondObject, "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
                        {
                            if (secondBitmapDataPoint)
                                sp = PointToPoint(*secondBitmapDataPoint);
                            BitmapData* secondBitmapData = static_cast<BitmapData*>(secondObject.GetObject());
                            secondImage = getDrawableImageFromBitmapData(secondBitmapData);
                        }
                        else
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }

                        result = image->HitTest(secondImage, fp, sp, firstAlphaThreshold, secondAlphaThreshold);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225e7d0

// @f4 0x142260610
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::merge   as3_obj_display_bitmapdata.cpp:774
namespace f4m_142260620 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        template <class T>
        class Point
        {
        public:
            Point(T x_, T y_) : x(x_), y(y_) {}

            T x, y;
        };

        class DrawableImage
        {
        public:
            void Merge(DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                       unsigned redMult, unsigned greenMult, unsigned blueMult, unsigned alphaMult);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                CheckResult Convert2UInt32(unsigned long& result) const;
                Object* GetObject() const { return value.VObj; }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    Object* VObj;
                    double VNumber;
                } value;
                void* value2;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_geom
                {
                    class Point : public fl::Object
                    {
                    public:
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    inline Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& r)
                    {
                        return Render::Rect<long>((long)r.x, (long)r.y, (long)(r.x + r.width), (long)(r.y + r.height));
                    }

                    class BitmapData : public fl::Object
                    {
                    public:
                        void merge(Value& result, unsigned argc, const Value* const argv);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x142260620
                    void BitmapData::merge(Value& result, unsigned argc, const Value* const argv)
                    {
                        if (argc != 7)
                            return;
                        BitmapData* sourceBitmapData = (BitmapData*)argv[0].GetObject();
                        fl_geom::Rectangle* sourceRect = (fl_geom::Rectangle*)argv[1].GetObject();
                        fl_geom::Point* destPoint = (fl_geom::Point*)argv[2].GetObject();
                        Render::DrawableImage* dst = getDrawableImageFromBitmapData(this);
                        Render::DrawableImage* src = getDrawableImageFromBitmapData(sourceBitmapData);
                        if (!src || !dst)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        unsigned long mult[4];
                        for (unsigned i = 0; i < 4; ++i)
                            argv[i + 3].Convert2UInt32(mult[i]);
                        dst->Merge(src, RectangleToRect(*sourceRect), Render::Point<long>((long)destPoint->x, (long)destPoint->y),
                                   mult[0], mult[1], mult[2], mult[3]);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142260620

// @f4 0x142261470
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::perlinNoise   as3_obj_display_bitmapdata.cpp:868
namespace f4m_142261480 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142261480
typedef __int64 ptrdiff_t;
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    typedef T                                                   ValueType;
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
private:
    ValueType DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    ~CheckResult()
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    Object* GetObjectA() const
    {
        return value.VS._1.VObj;
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool Convert2Boolean() const;
    CheckResult Convert2Number(Number& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);

template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
protected:
    virtual void Finalize_GC() ;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
private:
    bool                        ACopy;
    UPInt                       ScopeStackBaseInd;
    mutable Abc::TOpCodeVTP     CP;
    RegistersType*              pRegisterFile;
    MemoryHeap*                 pHeap;
    VMAbcFile*                  pFile;
    Abc::MbiInd                 MBIIndex;
    const ScopeStackType*       pSavedScope;
    const Traits*               OriginationTraits;
    ScopeStackType*             pScopeStack;
    Value*                      PrevInitialStackPos;
    SPtr<Instances::fl::Namespace>  DefXMLNamespace;
    Value*                          PrevFirstStackPos;
    Value                           Invoker;
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    void AS3_VM_ThrowArgumentError(const Error& e);
private:
    class GCGuard
    {
    };
public:
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
    Value               ExceptionObj;
    TGlobalObjects      GlobalObjects;
    CallStackType       CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum ChannelBits
    {
        Channel_Red     = 1,
        Channel_Green   = 2,
        Channel_Blue    = 4,
        Channel_Alpha   = 8,
        Channel_RGB     = Channel_Red | Channel_Green | Channel_Blue
    };
    void        PerlinNoise(float frequencyX, float frequencyY, unsigned numOctaves, unsigned randomSeed, bool stitch, bool fractal,
                            unsigned channelMask = Channel_RGB, bool grayScale = false, float* offsets = 0, unsigned offsetCount = 0);
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
}}
namespace Scaleform { namespace GFx {
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_events
{
    class EventDispatcher : public Instances::fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj :
    public NewOverrideBase<StatMV_ActionScript_Mem>,
    public AvmDisplayObjBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    const Value& At(UPInt ind) const;
};
}
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        inline const Value& At(UPInt ind) const { return SA.At(ind); }
    public:
        void lengthGet(UInt32& result);
        UInt32 lengthGet()
        {
            UInt32 result;
            lengthGet(result);
            return result;
        }
    private:
        Impl::SparseArray SA;
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    class BitmapData : public Instances::fl::Object
    {
    public:
        Render::DrawableImage* getDrawableImageFromBitmapData( Instances::fl_display::BitmapData* sourceBitmapData );
    public:
        void perlinNoise(Value& result, unsigned argc, const Value* const argv);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_geom
{
    class Point : public Instances::fl::Object
    {
    public:
        Value::Number x;
        Value::Number y;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    void BitmapData::perlinNoise(Value& result, unsigned argc, const Value* const argv)
    {
        (result);
        if (argc < 6 )
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM() ));
        Value::Number frequencyX(1), frequencyY(1);
        UInt32 octaves =1, seed =0;
        if (!argv[0].Convert2Number(frequencyX) ||
            !argv[1].Convert2Number(frequencyY) ||
            !argv[2].Convert2UInt32(octaves) ||
            !argv[3].Convert2UInt32(seed))
        {
            return;
        }
        bool stitch = argv[4].Convert2Boolean();
        bool fractal = argv[5].Convert2Boolean();
        UInt32 channels = 7;
        if ( argc >= 7 && !argv[6].Convert2UInt32(channels))
        {
            return;
        }
        bool grayScale = argc >= 8 ? argv[7].Convert2Boolean() : false;
        float* offsets = 0;
        unsigned offsetCount = 0;
        if ( argc >= 9 && argv[8].GetObjectA())
        {
            float offsetStorage[128];
            memset(offsetStorage, 0, sizeof(offsetStorage));
            offsets = offsetStorage;
            if (!GetVM().IsOfType(Value(argv[8]), "Array", GetVM().GetCurrentAppDomain()))
            {
                return;
            }
            Instances::fl::Array* offsetArray = static_cast<Instances::fl::Array*>(argv[8].GetObjectA());
            offsetCount = Alg::Min<unsigned>(128, offsetArray->lengthGet());
            for ( unsigned offset = 0; offset < offsetCount; ++offset)
            {
				offsetStorage[offset*2+0] = 0.0f;
				offsetStorage[offset*2+1] = 0.0f;
                Instances::fl::Object* pointObj = static_cast<Instances::fl::Object*>(offsetArray->At(offset).GetObjectA());
                if ( GetVM().IsOfType(AS3_Value_ctor(pointObj), "flash.geom.Point", GetVM().GetCurrentAppDomain()))
                {
                    Instances::fl_geom::Point* offsetPoint = static_cast<Instances::fl_geom::Point*>(pointObj);
                    offsetStorage[offset*2+0] = (float)offsetPoint->x;
                    offsetStorage[offset*2+1] = (float)offsetPoint->y;
                }
            }
        }
        DrawableImage* image = getDrawableImageFromBitmapData(this);
        if (!image)
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM() ));
        image->PerlinNoise((float)frequencyX, (float)frequencyY, octaves, seed, stitch,
            fractal, channels, grayScale, offsets, offsetCount);
    }
}}
}}}
}   // namespace f4m_142261480

// @f4 0x1422618c0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::pixelDissolve   as3_obj_display_bitmapdata.cpp:931
namespace f4m_1422618d0 {
// src: PC_PDB_2019 0x1422618d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (struct template, members x1, y1, x2, y2)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (class template, base, the constructor from four values)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T ax1, T ay1, T ax2, T ay2)
            {
                this->x1 = ax1;
                this->y1 = ay1;
                this->x2 = ax2;
                this->y2 = ay2;
            }
        };

        // src: PDB 1.10.155 (class, struct Rgb32, members Channels and Raw (one union), the constructors from a raw value and from another color)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color(unsigned long raw) : Raw(raw) {}
            Color(const Color& other) : Raw(other.Raw) {}

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        // src: PDB 1.10.155 (class, PixelDissolve)
        class DrawableImage
        {
        public:
            unsigned int PixelDissolve(DrawableImage* sourceImage, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                       unsigned int randomSeed, unsigned int numPixels, Color fillColor);
        };
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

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
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, ThrowArgumentError (called as AS3_VM_ThrowArgumentError, the map has no name for it)); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the argument errors)
                enum ErrorID
                {
                    eNullPointerError = 0x7d7,
                    eArgumentError = 0x7df,
                    eMustBeNonNegative = 0x7eb
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& e);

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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members x and y): the ActionScript Point
                    class Point : public Object
                    {
                    public:
                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (class, base, members height, width, x and y): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, the members after the object are one gap, RectangleToRect, PointToPoint,
                    // getDrawableImageFromBitmapData, pixelDissolve)
                    class BitmapData : public Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.x), static_cast<long>(rect.y),
                                                      static_cast<long>(rect.x + rect.width), static_cast<long>(rect.y + rect.height));
                        }

                        Render::Point<long> PointToPoint(const fl_geom::Point& pt)
                        {
                            return Render::Point<long>(static_cast<long>(pt.x), static_cast<long>(pt.y));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);

                        void pixelDissolve(long& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                                           fl_geom::Point* destPoint, long randomSeed, long numPixels, unsigned long fillColor);

                    private:
                        unsigned char unknown040[0x28];
                    };

                    // written after the Scaleform GFx 4.3 source: the three object arguments must not be null and the pixel count
                    // must not be negative; both bitmaps must have a drawable image; then the dissolve runs from the source image's
                    // rectangle to the destination point and its count of changed pixels is the result
                    void BitmapData::pixelDissolve(long& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                                                   fl_geom::Point* destPoint, long randomSeed, long numPixels, unsigned long fillColor)
                    {
                        if (!sourceBitmapData)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (!sourceRect)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (!destPoint)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (numPixels < 0)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eMustBeNonNegative, GetVM()));

                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        Render::DrawableImage* sourceImage = getDrawableImageFromBitmapData(sourceBitmapData);
                        if (!image || !sourceImage)
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        result = image->PixelDissolve(sourceImage, RectangleToRect(*sourceRect), PointToPoint(*destPoint),
                                                      static_cast<unsigned int>(randomSeed), static_cast<unsigned int>(numPixels),
                                                      Render::Color(fillColor));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422618d0

// @f4 0x142261d40
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::rectGet   as3_obj_display_bitmapdata.cpp:235
namespace f4m_142261d50 {
namespace Scaleform {

typedef double Double;
typedef int SInt32;
typedef unsigned int UInt32;

namespace Alg {

// Rounds to the nearest integer, halves away from zero.
inline SInt32 IRound(Double v)
{
    return (v > 0.0) ? SInt32(v + 0.5) : SInt32(v - 0.5);
}

}

namespace GFx {
namespace AS3 {

class Object;
class VM;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class Value
{
public:
    typedef Double Number;

    enum KindType
    {
        kUndefined = 0,
        kNumber = 4,
        kThunk = 9
    };

    enum
    {
        kKindMask = 0x1F,
        kWeakRef = 0x200
    };

    union V1U
    {
        Number VNumber;
        void* VPtr;
    };

    union V2U
    {
        void* VPtr;
    };

    struct VU
    {
        V1U _1;
        V2U _2;

        VU() {}
        VU(Number v) { _1.VNumber = v; }
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value() { Release(); }

    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void SetNumber(Number v)
    {
        Release();
        value = VU(v);
        SetKind(kNumber);
    }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunk; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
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

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    UInt32 Flags;
    void* Bonus;    // weak proxy
    VU value;
};

namespace Instances {
namespace fl { class Namespace; class GlobalObject; class GlobalObjectCPP; }
namespace fl_geom { class Rectangle; }
}

namespace InstanceTraits {
class Traits;
class Function;
namespace fl { class GlobalObject; }
}

namespace ClassTraits {
class ClassClass;
class Function;
namespace fl { class Object; class Namespace; class Boolean; class Number; class int_; class uint; class String; class Array; class QName; class Catch; class Domain; }
namespace fl_vec { class Vector; class Vector_int; class Vector_uint; class Vector_double; class Vector_String; }
namespace fl_system { class ApplicationDomain; }
}

template<int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

private:
    uintptr_t CollectorAndFlags; // Tagged collector pointer.
    RefCountBaseGC* Next;
    RefCountBaseGC* Prev;
    unsigned RefCount; // Count and collector flags share this word.
};

typedef RefCountBaseGC<328> GASRefCountBase;

class Slots
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class Class;

class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const { return *pVM; }

private:
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    UInt32 MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
};

class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits.pObject; }
    VM& GetVM() const { return GetTraits().GetVM(); }

private:
    SPtr<Traits> pTraits;
    void* DynAttrs;          // a HashLH: one pointer
    void* pUserDataHolder;
};

class Class : public Object
{
};

class MemoryHeap;
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
    T* Data;
    uint64_t Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
    T DefaultValue;
};

class VMAbcFile;
class VMAppDomain;
class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    uint64_t SavedScopeSize;
    uint64_t uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

class VM
{
public:
    virtual ~VM();

private:
    struct GCGuard { ASRefCountCollector* Collector; };
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
    SPtr<ClassTraits::fl::QName> TraitsQName;
    SPtr<ClassTraits::fl::Catch> TraitsCatch;
    SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
    SPtr<ClassTraits::fl::Domain> TraitsDomain;
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    SPtr<InstanceTraits::Function> NoFunctionTraits;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    Value GlobalObjectValue;
    ArrayLH_POD<VMAbcFile*, 329, ArrayDefaultPolicy> VMAbcFilesWeak;
};

class ASVM : public VM
{
public:
    // guessed name: public wrapper of the private _constructInstance
    template <class T>
    bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
    }

private:
    bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);

public:
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    uint64_t uiUnknown338;   // meaning unknown
    uint64_t uiUnknown340;   // meaning unknown
    uint64_t uiUnknown348;   // meaning unknown
    uint64_t uiUnknown350;   // meaning unknown
    uint64_t uiUnknown358;   // meaning unknown
    uint64_t uiUnknown360;   // meaning unknown
    uint64_t uiUnknown368;   // meaning unknown
    uint64_t uiUnknown370;   // meaning unknown
    uint64_t uiUnknown378;   // meaning unknown
    uint64_t uiUnknown380;   // meaning unknown
    uint64_t uiUnknown388;   // meaning unknown
    uint64_t uiUnknown390;   // meaning unknown
    SPtr<Class> RectangleClass;    // guessed name: the class used to build fl_geom::Rectangle
};

namespace Instances {

namespace fl {
class Object : public AS3::Object
{
};
}

namespace fl_display {

class BitmapData : public fl::Object
{
public:
    void rectGet(SPtr<fl_geom::Rectangle>& result);

    void* pImageResource;
    void* pImage;
    void* pDefImpl;
    UInt32 Width;
    UInt32 Height;
};

// src: PC_PDB_2019 0x142261d50
void BitmapData::rectGet(SPtr<fl_geom::Rectangle>& result)
{
    Value argv[4];
    argv[0].SetNumber(Alg::IRound(0));
    argv[1].SetNumber(Alg::IRound(0));
    argv[2].SetNumber(Alg::IRound(Width));
    argv[3].SetNumber(Alg::IRound(Height));
    ASVM& vm = static_cast<ASVM&>(GetVM());
    vm.ConstructInstance(result, vm.RectangleClass.pObject, 4, argv);
}

}
}
}
}
}
}   // namespace f4m_142261d50

// @f4 0x1422624b0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scale9GridGet   as3_obj_display_displayobject.cpp:627
namespace f4m_1422624c0 {
namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
    T x1, y1, x2, y2;

    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
};
}

namespace GFx {
class DisplayObjectBase {
public:
    Render::Rect<float> GetScale9Grid() const;
};

namespace AS3 {
class Class;
class CheckResult;
class Multiname;
class Object;
class Value;
class AbsoluteIndex;
namespace Instances { namespace fl { class XMLList; } }

extern "C" void AS3_Value_ReleaseInternal(Value* value);

class Value {
    enum KindType { kUndefined = 0, kNumber = 4, kLastPrimitive = 9, KindMask = 0x1f };
    enum { WeakRefShift = 9 };

    unsigned Flags;
    void* pWeakProxy;
    union Payload {
        double Number;
        Object* pObject;
        struct {
            void* pFunction;
            Object* pReceiver;
        } Closure;

        Payload() {}
        explicit Payload(double number) : Number(number) {}
    } Data;

    void ReleaseWeakRef();

public:
    Value() : Flags(kUndefined), pWeakProxy(nullptr) {}
    Value(double number) : Flags(kNumber), pWeakProxy(nullptr), Data(number) {}
    ~Value()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    Object* GetObject() const { return Data.pObject; }
};

template <int Stat> class RefCountCollector;
template <int Stat> class RefCountBaseGC {
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>* collector, VisitChild visit) const;
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual void Finalize_GC();

private:
    uintptr_t CollectorAndGeneration;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrevious;
    mutable unsigned RefCount;

    void ReleaseInternal() const;
};
typedef RefCountBaseGC<328> GASRefCountBase;

class VM {
    unsigned char vmState[0x398];
    Class* ClassRectangle;

public:
    Class& GetClassRectangle() const { return *ClassRectangle; }
};

class Traits {
    unsigned char traitState[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

class Object : public GASRefCountBase {
public:
    virtual CheckResult SetProperty(const Multiname& name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex index, Value& value);
    virtual bool HasProperty(const Multiname& name, bool checkPrototype);
    virtual void GetDescendants(Instances::fl::XMLList& result, const Multiname& name);
    virtual CheckResult DeleteProperty(const Multiname& name);
    virtual void Call(const Value& thisValue, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);

protected:
    VM& GetVM() const { return pTraits->GetVM(); }

private:
    struct DynAttrsTable;
    struct UserDataHolder;
    Traits* pTraits;
    DynAttrsTable* DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Class : public Object {
public:
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);
};

template <class T> class SPtr {
    T* pObject;

public:
    SPtr& SetPtr(T* object);

    void Clear()
    {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

namespace Instances {
namespace fl { class Object : public AS3::Object {}; }
namespace fl_geom { class Rectangle : public fl::Object {}; }
namespace fl_display {
class DisplayObject : public fl::Object {
    unsigned char instanceState[0x20];
    DisplayObjectBase* pDispObj;

public:
    void scale9GridGet(SPtr<fl_geom::Rectangle>& result);
};

// src: PC_PDB_2019 0x1422624c0
void DisplayObject::scale9GridGet(SPtr<fl_geom::Rectangle>& result)
{
    if (!pDispObj->GetScale9Grid().IsEmpty()) {
        const Render::Rect<float> grid = pDispObj->GetScale9Grid();
        const float pixelsPerTwip = 0.05f;
        Value args[4] = {
            grid.x1 * pixelsPerTwip,
            grid.y1 * pixelsPerTwip,
            grid.Width() * pixelsPerTwip,
            grid.Height() * pixelsPerTwip
        };
        Value rectangle;
        GetVM().GetClassRectangle().Construct(rectangle, 4, args, true);
        result.SetPtr(static_cast<fl_geom::Rectangle*>(rectangle.GetObject()));
    } else {
        result.Clear();
    }
}
}
}
}
}
}
}   // namespace f4m_1422624c0

// @f4 0x142262cf0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scrollRectGet   as3_obj_display_displayobject.cpp:718
namespace f4m_142262d00 {
extern void AS3_Value_ReleaseInternal(void*);
extern void AS3_Value_ReleaseWeakRef(void*);
extern void AS3_RefCountBaseGC_ReleaseInternal(void*);
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
    unsigned Flags;
    void *Bonus;
    union NumberData { double number; void* objectAndClosure[2]; } data;
    void release() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value() { release(); }
    void setNumber(const double& n) {
        release();
        NumberData value;
        value.number = n;
        Flags = (Flags & ~31u) | 4;
        data = value;
    }
};
class Object {
public:
    char gcState[32];
    unsigned RefCount;
    void addRef() { ++RefCount; RefCount &= 0x8fbfffff; }
    void release() {
        if (RefCount & 0x3fffff) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};
template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    void release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject)-1);
            else
                pObject->release();
        }
    }
    ~SPtr() { release(); }
    void assign(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.pObject) rhs.pObject->addRef();
            release();
            pObject = rhs.pObject;
        }
    }
};
extern bool AS3_ASVM_constructInstance(void*, void*, void*,unsigned,const void*);
class ASVM {
public:
    char vmState[920];
    Object *rectangleClass;
};
struct Traits { char state[128]; ASVM* pVM; };

struct RectD { double x1,y1,x2,y2; };
struct MovieDisplayObject { char state[128]; RectD* scrollRect; };
namespace Instances {
namespace fl_geom { class Rectangle : public Object {}; }
namespace fl_display {
class DisplayObject {
    char objectState[40];
    Traits* pTraits;
    char eventState[48];
    MovieDisplayObject* pDispObj;
public:
    void scrollRectGet(SPtr<fl_geom::Rectangle>&);
};
inline int pixels(double twips) {
    double value = twips * 0.05;
    return value > 0 ? int(value + 0.5) : int(value - 0.5);
}
// src: PC_PDB_2019 0x142262d00
void DisplayObject::scrollRectGet(SPtr<fl_geom::Rectangle>& result) {
    const RectD* r = pDispObj->scrollRect;
    if (r) {
        Value argv[4];
        argv[0].setNumber(pixels(r->x1));
        argv[1].setNumber(pixels(r->y1));
        argv[2].setNumber(pixels(r->x2-r->x1));
        argv[3].setNumber(pixels(r->y2-r->y1));
        ASVM* vm = pTraits->pVM;
        AS3_ASVM_constructInstance(vm, &result, vm->rectangleClass, 4, argv);
    } else if (result.pObject) {
        result.release();
        result.pObject = 0;
    }
}
}}}}}
}   // namespace f4m_142262d00

// @f4 0x1422631f0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::setPixels   as3_obj_display_bitmapdata.cpp:987
namespace f4m_142263200 {
// ByteArrayPixelProvider vftable (no symbol-map name)
extern const void* const DAT_142edba88[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            const void* const* vfptr;
        };

        class DrawableImage
        {
        public:
            bool SetPixels(const Rect<long>& rect, DIPixelProvider& provider);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_utils
                {
                    class ByteArray : public fl::Object
                    {
                    public:
                        unsigned GetLength() const { return Length; }

                        unsigned Flags40;
                        unsigned long Position;
                        unsigned long Length;
                        void* Data[3];
                    };
                }

                namespace fl_display
                {
                    class ByteArrayPixelProvider : public Render::DIPixelProvider
                    {
                    public:
                        ByteArrayPixelProvider(fl_utils::ByteArray& ba) : BA(ba) { vfptr = DAT_142edba88; }

                        fl_utils::ByteArray& GetByteArray() const { return BA; }

                        fl_utils::ByteArray& BA;
                    };
                }

                namespace fl_display
                {
                    inline Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& r)
                    {
                        return Render::Rect<long>((long)r.x, (long)r.y, (long)(r.x + r.width), (long)(r.y + r.height));
                    }

                    class BitmapData : public fl::Object
                    {
                    public:
                        void setPixels(const Value& result, fl_geom::Rectangle* rect, fl_utils::ByteArray* inputByteArray);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x142263200
                    void BitmapData::setPixels(const Value& result, fl_geom::Rectangle* rect, fl_utils::ByteArray* inputByteArray)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        if (!inputByteArray)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        ByteArrayPixelProvider provider(*inputByteArray);
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        if (!image->SetPixels(RectangleToRect(*rect), provider) && inputByteArray->GetLength() < provider.GetByteArray().GetLength())
                            return GetVM().ThrowEOFError(VM::Error(VM::eEOFError, GetVM()));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142263200

// @f4 0x142263330
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::setVector   as3_obj_display_bitmapdata.cpp:1009
namespace f4m_142263340 {
// VectorUIntPixelProvider vftable (no symbol-map name)
extern const void* const DAT_142edbaa8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            const void* const* vfptr;
        };

        class DrawableImage
        {
        public:
            bool SetPixels(const Rect<long>& rect, DIPixelProvider& provider);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eRangeError = 1506
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowRangeError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowRangeError(const Error& e) { AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_vec
                {
                    class Vector_uint : public fl::Object
                    {
                    public:
                        unsigned long GetLength();
                    };
                }

                namespace fl_vec
                {
                    // the game calls the Vector length getter at this (unnamed) address
                    void fl_vec_Vector_uint_lengthGet(Vector_uint* self, unsigned long& result);
                    inline unsigned long Vector_uint::GetLength() { unsigned long r; fl_vec_Vector_uint_lengthGet(this, r); return r; }
                }

                namespace fl_display
                {
                    class VectorUIntPixelProvider : public Render::DIPixelProvider
                    {
                    public:
                        VectorUIntPixelProvider(fl_vec::Vector_uint& v) : Position(0), Vec(v) { vfptr = DAT_142edbaa8; }

                        fl_vec::Vector_uint& GetVector() const { return Vec; }

                        unsigned Position;
                        fl_vec::Vector_uint& Vec;
                    };
                }

                namespace fl_display
                {
                    inline Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& r)
                    {
                        return Render::Rect<long>((long)r.x, (long)r.y, (long)(r.x + r.width), (long)(r.y + r.height));
                    }

                    class BitmapData : public fl::Object
                    {
                    public:
                        void setVector(const Value& result, fl_geom::Rectangle* rect, fl_vec::Vector_uint* inputVector);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x142263340
                    void BitmapData::setVector(const Value& result, fl_geom::Rectangle* rect, fl_vec::Vector_uint* inputVector)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        if (!inputVector)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        VectorUIntPixelProvider provider(*inputVector);
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        if (!image->SetPixels(RectangleToRect(*rect), provider))
                        {
                            if (inputVector->GetLength() < provider.GetVector().GetLength())
                                return GetVM().ThrowRangeError(VM::Error(VM::eRangeError, GetVM()));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142263340

// @f4 0x142264250
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::threshold   as3_obj_display_bitmapdata.cpp:1032
namespace f4m_142264260 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142264260
typedef __int64 ptrdiff_t;
extern "C" int strcmp(const char* a, const char* b);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    bool        operator == (const char* str) const
    {
        return SFstrcmp(pNode->pData, str) == 0;
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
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
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    ~CheckResult()
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    ASString AsString() const
    {
        return ASString(value);
    }
    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }
public:
    bool Convert2Boolean() const;
    CheckResult Convert2UInt32(UInt32& result) const;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
template <typename T>
struct BoxArgV1
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    void AS3_VM_ThrowArgumentError(const Error& e);
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum OperationType
    {
        Operator_LT,
        Operator_LE,
        Operator_GT,
        Operator_GE,
        Operator_EQ,
        Operator_NE
    };
    void        Threshold(DrawableImage* source,
                          const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                          OperationType op,
                          UInt32 threshold, UInt32 color, UInt32 mask, bool copySource);
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    namespace fl_geom
    {
        class Rectangle;
        class Point;
    }
}
}}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    class BitmapData : public Instances::fl::Object
    {
    public:
        Render::DrawableImage* getDrawableImageFromBitmapData( Instances::fl_display::BitmapData* sourceBitmapData );
        void threshold(Value& result, unsigned argc, const Value* const argv);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_geom
{
    class Rectangle : public Instances::fl::Object
    {
    public:
        Value::Number GetX() const { return x; }
        Value::Number GetY() const { return y; }
        Value::Number GetWidth() const { return width; }
        Value::Number GetHeight() const { return height; }
    public:
        Value::Number height;
        Value::Number width;
        Value::Number x;
        Value::Number y;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_geom
{
    class Point : public Instances::fl::Object
    {
    public:
        Value::Number x;
        Value::Number y;
    public:
        Value::Number GetX() const {return x;}
        Value::Number GetY() const {return y;}
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    void BitmapData::threshold(Value& result, unsigned argc, const Value* const argv)
    {
        if ( argc < 5 )
            return;
        Instances::fl_display::BitmapData* sourceBitmapData = static_cast<Instances::fl_display::BitmapData*>(argv[0].GetObject());
        Instances::fl_geom::Rectangle*  sourceRect = static_cast<Instances::fl_geom::Rectangle*>(argv[1].GetObject());
        Instances::fl_geom::Point*      destPoint = static_cast<Instances::fl_geom::Point*>(argv[2].GetObject());
        if ( !sourceBitmapData)
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM() ));
        if ( !sourceRect )
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM() ));
        if ( !destPoint)
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM() ));
        ASString operation = argv[3].AsString();
        DrawableImage::OperationType op;
        if      ( operation == "<=" )  op = DrawableImage::Operator_LE;
        else if ( operation == "<"  )  op = DrawableImage::Operator_LT;
        else if ( operation == ">"  )  op = DrawableImage::Operator_GT;
        else if ( operation == ">=" )  op = DrawableImage::Operator_GE;
        else if ( operation == "!=" )  op = DrawableImage::Operator_NE;
        else if ( operation == "==" )  op = DrawableImage::Operator_EQ;
        else
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM() ));
        UInt32 threshold, color = 0, mask = 0xFFFFFFFF;
        bool copySource = true;
        if (!argv[4].Convert2UInt32(threshold))
            return;
        if (argc >= 6 && !argv[5].Convert2UInt32(color))
            return;
        if (argc >= 7 && !argv[6].Convert2UInt32(mask))
            return;
        if (argc >= 8 )
            copySource = argv[7].Convert2Boolean();
        DrawableImage* image = getDrawableImageFromBitmapData(this);
        DrawableImage* srcImage = getDrawableImageFromBitmapData(sourceBitmapData);
        if (!image || !srcImage)
            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM() ));
        image->Threshold(srcImage,
            Render::Rect<SInt32>((SInt32)sourceRect->GetX(), (SInt32)sourceRect->GetY(),
                (SInt32)(sourceRect->GetX() + sourceRect->GetWidth()),
                (SInt32)(sourceRect->GetY() + sourceRect->GetHeight())),
            Render::Point<SInt32>((SInt32)destPoint->GetX(), (SInt32)destPoint->GetY()),
            op, threshold, color, mask, copySource);
    }
}}
}}}
}   // namespace f4m_142264260
