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

