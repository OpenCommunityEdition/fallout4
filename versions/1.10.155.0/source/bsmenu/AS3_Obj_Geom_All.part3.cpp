#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <new>

// @f4 0x1423c8e10
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::AS3Constructor   as3_obj_geom_matrix3d.cpp:564
namespace f4m_1423c8e20 {
// src: PC_PDB_2019 0x1423c8e20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <class Element>
        class Matrix3x4Data
        {
        public:
            Element M[3][4];
        };

        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, the no-initialization constructor and its enumeration, the constructor from twelve
        // values, the copy constructor, assignment and Set overloads): a 3D transform, three rows
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}

            Matrix3x4(Element m00, Element m01, Element m02, Element m03,
                      Element m10, Element m11, Element m12, Element m13,
                      Element m20, Element m21, Element m22, Element m23)
            {
                this->M[0][0] = m00;
                this->M[0][1] = m01;
                this->M[0][2] = m02;
                this->M[0][3] = m03;
                this->M[1][0] = m10;
                this->M[1][1] = m11;
                this->M[1][2] = m12;
                this->M[1][3] = m13;
                this->M[2][0] = m20;
                this->M[2][1] = m21;
                this->M[2][2] = m22;
                this->M[2][3] = m23;
            }

            Matrix3x4(const Matrix3x4& other) { *this = other; }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, Data, Transpose, the conversion to a float Matrix3x4): a 3D transform, four rows
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Element* Data() { return &this->M[0][0]; }
            void Transpose();

            // the first three rows, each value narrowed to a float
            operator Matrix3x4<float>()
            {
                return Matrix3x4<float>(static_cast<float>(this->M[0][0]), static_cast<float>(this->M[0][1]),
                                        static_cast<float>(this->M[0][2]), static_cast<float>(this->M[0][3]),
                                        static_cast<float>(this->M[1][0]), static_cast<float>(this->M[1][1]),
                                        static_cast<float>(this->M[1][2]), static_cast<float>(this->M[1][3]),
                                        static_cast<float>(this->M[2][0]), static_cast<float>(this->M[2][1]),
                                        static_cast<float>(this->M[2][2]), static_cast<float>(this->M[2][3]));
            }
        };
    }

    class MemoryHeap;

    template <class Element, int Id> class AllocatorDH;
    template <class Element, class Store, class Policy> struct ArrayDataBase;
    template <class Element, class Store, class Policy> struct ArrayDataDH;
    template <class Contents> class ArrayBase;
    template <class Element, int Id, class Policy> class ArrayDH;

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members)
    template <>
    struct ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
    {
        double* Data;
        unsigned __int64 Size;
        ArrayDefaultPolicy Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <>
    struct ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
        : public ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member, GetSize, the element access)
    template <>
    class ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const double& operator[](unsigned __int64 index) const { return Data.Data[index]; }

    private:
        ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> Data;
    };

    // src: PDB 1.10.155 (base)
    template <>
    class ArrayDH<double, 2, ArrayDefaultPolicy>
        : public ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >
    {
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        class ASStringNodeHolder
        {
        public:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor, the comparison with a C string)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }
        };

        // src: PDB 1.10.155 (virtual slots 0 and 5 with their names); the slots this function does not call are named
        // by their vtable offsets
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, IsObject,
            // GetObject, Assign, SetKind, the conversions to a number, Release and the helpers it calls): an
            // ActionScript value; of its value union only the number and the object are used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    operator double&() { return VNumber; }
                    operator double() const { return VNumber; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                Object* GetObject() const { return value.VS._1.VObj; }

                void Assign(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                operator double&() { return value; }
                operator double() const { return value; }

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
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, virtual slot 4 with its name); the other slots this function does not call are
            // named by their vtable offsets
            class Traits : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual ASString GetName() const = 0;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetName)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                ASString GetName() const { return GetTraits().GetName(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (slot 0, members)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

            private:
                uint8_t unknown008[0x10];
            };

            template <class Element> class VectorBase;

            // src: PDB 1.10.155 (base, member, GetSize, Get)
            template <>
            class VectorBase<double> : public ArrayBase
            {
            public:
                unsigned int GetSize() const { return static_cast<unsigned int>(ValueA.GetSize()); }

                void Get(unsigned int ind, Value& v) const
                {
                    if (ind < GetSize())
                    {
                        v.Assign(ValueA[ind]);
                    }
                }

            private:
                ArrayDH<double, 2, ArrayDefaultPolicy> ValueA;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member, Get)
                    class Vector_double : public fl::Object
                    {
                    public:
                        void Get(unsigned int ind, Value& v) const { V.Get(ind, v); }

                    private:
                        VectorBase<double> V;
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void AS3Constructor(unsigned int argc, const Value* argv);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D constructor: sixteen numbers are taken as they are; a single Vector of
                    // numbers is read element by element (an element past its end leaves its value as it was) and
                    // transposed, and the display object, if any, gets the result as its 3D matrix.
                    void Matrix3D::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        if (argc == 16)
                        {
                            for (int i = 0; i < 16; i++)
                            {
                                mat4.Data()[i] = argv[i];
                            }
                        }
                        else if (argc == 1)
                        {
                            if (!argv[0].IsObject() || !(argv[0].GetObject()->GetName() == "Vector$double"))
                            {
                                return;
                            }

                            fl_vec::Vector_double* vec = static_cast<fl_vec::Vector_double*>(argv[0].GetObject());
                            for (int i = 0; i < 16; i++)
                            {
                                Value v;
                                vec->Get(i, v);
                                mat4.Data()[i] = v;
                            }
                            mat4.Transpose();

                            if (pDispObj)
                            {
                                Render::Matrix3x4<float> m(mat4);
                                pDispObj->SetMatrix3D(m);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423c8e20

// @f4 0x1423cc970
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::append   as3_obj_geom_matrix3d.cpp:216
namespace f4m_1423cc980 {
// src: PC_PDB_2019 0x1423cc980 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, Set, assignment)
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            explicit Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            void Set(const T* values, int length) { memcpy(this->M, values, length * sizeof(T)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }
        };

        typedef Matrix3x4<float> Matrix3F;

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (base, Append, conversion to the float 3x4 form)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            void Append(const Matrix4x4& other);

            // the top three rows, narrowed to float
            operator Matrix3F()
            {
                Matrix3F narrow(Matrix3F::NoInit);
                narrow.M[0][0] = static_cast<float>(this->M[0][0]);
                narrow.M[0][1] = static_cast<float>(this->M[0][1]);
                narrow.M[0][2] = static_cast<float>(this->M[0][2]);
                narrow.M[0][3] = static_cast<float>(this->M[0][3]);
                narrow.M[1][0] = static_cast<float>(this->M[1][0]);
                narrow.M[1][1] = static_cast<float>(this->M[1][1]);
                narrow.M[1][2] = static_cast<float>(this->M[1][2]);
                narrow.M[1][3] = static_cast<float>(this->M[1][3]);
                narrow.M[2][0] = static_cast<float>(this->M[2][0]);
                narrow.M[2][1] = static_cast<float>(this->M[2][1]);
                narrow.M[2][2] = static_cast<float>(this->M[2][2]);
                narrow.M[2][3] = static_cast<float>(this->M[2][3]);
                return narrow;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (virtual slot SetMatrix3D)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3F& matrix);
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (ErrorID value, Error with members and constructor)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID code, VM& machine);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& error);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, GetMatrix3D, append)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<double>& GetMatrix3D() { return mat4; }
                        void append(const Value& result, Matrix3D* lhs);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::append(const Value& result, Matrix3D* lhs)
                    {
                        if (!lhs)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }

                        // fold the other matrix in, then hand the new one to a display object bound to us
                        mat4.Append(lhs->GetMatrix3D());
                        if (pDispObj)
                        {
                            Render::Matrix3F m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cc980

// @f4 0x1423cd530
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::clone   as3_obj_geom_matrix3d.cpp:281
namespace f4m_1423cd540 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
extern "C" void AS3_Value_ReleaseInternal(Value* value);

class Value {
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kLastPrimitive = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };
    union Payload {
        double Number;
        struct {
            void* First;
            void* Second;
        } Closure;
        Payload() {}
        explicit Payload(double number) : Number(number) {}
    };
    unsigned Flags;
    void* pWeakProxy;
    Payload Data;

    void ReleaseWeakRef();
    void ReleaseRef()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            const unsigned char refFlags = static_cast<unsigned char>(flags >> WeakRefShift);
            if (refFlags & 1)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

public:
    Value() : Flags(kUndefined), pWeakProxy(nullptr) {}
    ~Value() { ReleaseRef(); }
    void SetNumber(double number)
    {
        ReleaseRef();
        Flags &= ~KindMask;
        Flags |= kNumber;
        Data = Payload(number);
    }
};

class Object;
template <class T> class SPtr {
    T* pObject;
};
class CheckResult {
    bool Result;

public:
    ~CheckResult() {}
};
class VM {
    CheckResult constructBuiltinObject(SPtr<Object>& result, const char* name, unsigned argc, const Value* argv);

public:
    template <class T> CheckResult ConstructBuiltinObject(SPtr<T>& result, const char* name, unsigned argc, const Value* argv)
    {
        return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(result), name, argc, argv);
    }
};

namespace InstanceTraits {
class Traits {
    char unidentifiedTraits[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};
}

namespace Instances {
namespace fl_geom {
class Matrix3D {
    char unidentifiedObjectPrefix[0x28];
    InstanceTraits::Traits* pTraits;
    char unidentifiedObjectSuffix[0x10];
    double Matrix[16];

public:
    void clone(SPtr<Matrix3D>& result);
};

// src: PC_PDB_2019 0x1423cd540
void Matrix3D::clone(SPtr<Matrix3D>& result)
{
    Value args[16];
    for (unsigned i = 0; i < 16; ++i)
        args[i].SetNumber(Matrix[i]);

    pTraits->GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix3D", 16, args);
}
}
}
}
}
}
}   // namespace f4m_1423cd540

// @f4 0x1423cd680
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::clone   as3_obj_geom_matrix.cpp:126
namespace f4m_1423cd690 {
// src: PC_PDB_2019 0x1423cd690 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Matrix : public fl::Object
                    {
                    public:
                        void clone(SPtr<Matrix>& result);

                        uint8_t unknown030[0x10];
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    void Matrix::clone(SPtr<Matrix>& result)
                    {
                        // the VM builds a new matrix from this one's six entries
                        Value args[] = {Value(a), Value(b), Value(c), Value(d), Value(tx), Value(ty)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix", 6, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd690

// @f4 0x1423cd890
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::clone   as3_obj_geom_rectangle.cpp:221
namespace f4m_1423cd8a0 {
// src: PC_PDB_2019 0x1423cd8a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Rectangle : public fl::Object
                    {
                    public:
                        void clone(SPtr<Rectangle>& result);

                        uint8_t unknown030[0x10];
                        double height;
                        double width;
                        double x;
                        double y;
                    };

                    void Rectangle::clone(SPtr<Rectangle>& result)
                    {
                        // a new rectangle built by the VM from this one's position and size
                        Value args[] = {Value(x), Value(y), Value(width), Value(height)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd8a0

// @f4 0x1423cd9a0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::clone   as3_obj_geom_vector3d.cpp:183
namespace f4m_1423cd9b0 {
// src: PC_PDB_2019 0x1423cd9b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void clone(SPtr<Vector3D>& result);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    void Vector3D::clone(SPtr<Vector3D>& result)
                    {
                        // a new vector built by the VM from this one's four components
                        Value args[] = {Value(x), Value(y), Value(z), Value(w)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Vector3D", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd9b0

// @f4 0x1423cdb60
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::colorTransformGet   as3_obj_geom_transform.cpp:76
namespace f4m_1423cdb70 {
// src: PC_PDB_2019 0x1423cdb70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member): a colour transform, the multiplying row first, then the adding row. The rows
        // start on a 16-byte boundary, as the library declares them for its SIMD builds.
        class Cxform
        {
        public:
            __declspec(align(16)) float M[2][4];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GetCxform)
        class DisplayObjectBase
        {
        public:
            const Render::Cxform& GetCxform() const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator=, Set, the conversion to a pointer,
            // AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* pointer = 0) : pObject(pointer) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& source) { return Set(source); }

                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }

                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class Object;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructors, destructor, SetNumber, SetKind,
            // Release and the helpers it calls): an ActionScript value; of its value union only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, ConstructInstance, _constructInstance and their parameters): only the
            // colour transform class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x300];
                SPtr<Class> ColorTransformClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class ColorTransform : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, colorTransformGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void colorTransformGet(SPtr<ColorTransform>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.colorTransform: the display object's own colour transform as a new
                    // ColorTransform. Its offsets are scaled from 0..1 to 0..255.
                    void Transform::colorTransformGet(SPtr<ColorTransform>& result)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        SPtr<ColorTransform> pcolorTransform;
                        Value argv[8];
                        const Render::Cxform& objectCxform = pDispObj->GetCxform();

                        argv[0].SetNumber(objectCxform.M[0][0]);
                        argv[1].SetNumber(objectCxform.M[0][1]);
                        argv[2].SetNumber(objectCxform.M[0][2]);
                        argv[3].SetNumber(objectCxform.M[0][3]);
                        argv[4].SetNumber(objectCxform.M[1][0] * 255);
                        argv[5].SetNumber(objectCxform.M[1][1] * 255);
                        argv[6].SetNumber(objectCxform.M[1][2] * 255);
                        argv[7].SetNumber(objectCxform.M[1][3] * 255);

                        machine.ConstructInstance(pcolorTransform, machine.ColorTransformClass, 8, argv);

                        result = pcolorTransform;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cdb70

// @f4 0x1423ce2a0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::concatenatedColorTransformGet   as3_obj_geom_transform.cpp:110
namespace f4m_1423ce2b0 {
// src: PC_PDB_2019 0x1423ce2b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member, constructor, Append): a colour transform, the multiplying row first, then the
        // adding row. The rows start on a 16-byte boundary, as the library declares them for its SIMD builds.
        class Cxform
        {
        public:
            Cxform();

            void Append(const Cxform& c);

            __declspec(align(16)) float M[2][4];
        };
    }

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (member, GetCxform, GetParent): only the parent link is used here
        class DisplayObjectBase
        {
        public:
            const Render::Cxform& GetCxform() const;
            InteractiveObject* GetParent() const { return pParent; }

        private:
            uint8_t unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        };

        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator=, Set, the conversion to a pointer,
            // AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* pointer = 0) : pObject(pointer) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& source) { return Set(source); }

                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }

                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class Object;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructors, destructor, SetNumber, SetKind,
            // Release and the helpers it calls): an ActionScript value; of its value union only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, ConstructInstance, _constructInstance and their parameters): only the
            // colour transform class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x300];
                SPtr<Class> ColorTransformClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class ColorTransform : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, concatenatedColorTransformGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void concatenatedColorTransformGet(SPtr<ColorTransform>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.concatenatedColorTransform: the colour transforms of the display object
                    // and of every parent above it, combined, as a new ColorTransform. Its offsets are scaled from
                    // 0..1 to 0..255.
                    void Transform::concatenatedColorTransformGet(SPtr<ColorTransform>& result)
                    {
                        SPtr<ColorTransform> pcolorTransform;
                        Render::Cxform cform;
                        Value argv[8];

                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        DisplayObject* object = pDispObj;

                        while (object)
                        {
                            cform.Append(object->GetCxform());
                            object = object->GetParent();
                        }

                        argv[0].SetNumber(cform.M[0][0]);
                        argv[1].SetNumber(cform.M[0][1]);
                        argv[2].SetNumber(cform.M[0][2]);
                        argv[3].SetNumber(cform.M[0][3]);
                        argv[4].SetNumber(cform.M[1][0] * 255);
                        argv[5].SetNumber(cform.M[1][1] * 255);
                        argv[6].SetNumber(cform.M[1][2] * 255);
                        argv[7].SetNumber(cform.M[1][3] * 255);

                        machine.ConstructInstance(pcolorTransform, machine.ColorTransformClass, 8, argv);

                        result = pcolorTransform;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ce2b0

// @f4 0x1423ce6e0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::concatenatedMatrixGet   as3_obj_geom_transform.cpp:143
namespace f4m_1423ce6f0 {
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
    char vmState[744];
    Object *matrixClass;
};
struct Traits { char state[128]; ASVM* pVM; };
struct __declspec(align(16)) Matrix2F {
    float M[2][4];
    Matrix2F() {
        extern const __m128 DAT_142c68f30, DAT_142c4c7e0;
        _mm_store_ps(M[0], DAT_142c68f30);
        _mm_store_ps(M[1], DAT_142c4c7e0);
    }
};
extern void *Render_Matrix2x4_Append(Matrix2F *, const Matrix2F &);
class DisplayObject {
public:
    virtual ~DisplayObject();
    virtual void reserved();
    virtual const Matrix2F& getMatrix() const;
    char displayState[0x30];
    DisplayObject *pParent;
};
namespace Instances { namespace fl_geom {
class Matrix : public Object {};
class Transform {
    char objectState[40];
    Traits* pTraits;
    char transformState[16];
    DisplayObject* pDispObj;
public:
    void concatenatedMatrixGet(SPtr<Matrix>& result);
};
// src: PC_PDB_2019 0x1423ce6f0
void Transform::concatenatedMatrixGet(SPtr<Matrix>& result) {
    SPtr<Matrix> pmatrix;
    Matrix2F gmatrix;
    Value argv[6];
    ASVM *vm = pTraits->pVM;
    for (DisplayObject *object = pDispObj; object; object = object->pParent)
        Render_Matrix2x4_Append(&gmatrix, object->getMatrix());
    argv[0].setNumber(gmatrix.M[0][0]);
    argv[1].setNumber(gmatrix.M[1][0]);
    argv[2].setNumber(gmatrix.M[0][1]);
    argv[3].setNumber(gmatrix.M[1][1]);
    argv[4].setNumber(gmatrix.M[0][3] * 0.05f);
    argv[5].setNumber(gmatrix.M[1][3] * 0.05f);
    AS3_ASVM_constructInstance(vm,&pmatrix,vm->matrixClass,6,argv);
    result.assign(pmatrix);
}
} } } } }
}   // namespace f4m_1423ce6f0

// @f4 0x1423d08e0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::matrix3DGet   as3_obj_geom_transform.cpp:228
namespace f4m_1423d08f0 {
extern const __m128 DAT_142de1f50;

extern void AS3_Value_ReleaseInternal(void *);
extern void AS3_Value_ReleaseWeakRef(void *);
extern void AS3_RefCountBaseGC_ReleaseInternal(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value {
  unsigned Flags;
  void *Bonus;
  union NumberData {
    double number;
    void *objectAndClosure[2];
  } data;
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
  void setNumber(const float &n) {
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
  void addRef() {
    ++RefCount;
    RefCount &= 0x8fbfffff;
  }
  void release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      AS3_RefCountBaseGC_ReleaseInternal(this);
    }
  }
};
template <class T> class SPtr {
public:
  T *pObject;
  SPtr() : pObject(0) {}
  void release() {
    if (pObject) {
      if (reinterpret_cast<uintptr_t>(pObject) & 1)
        pObject =
            reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(pObject) - 1);
      else
        pObject->release();
    }
  }
  ~SPtr() { release(); }
  void assign(const SPtr &rhs) {
    if (&rhs != this) {
      if (rhs.pObject)
        rhs.pObject->addRef();
      release();
      pObject = rhs.pObject;
    }
  }
};
extern bool AS3_ASVM_constructInstance(void *, void *, void *, unsigned, const void *);
class ASVM {
public:
  char vmState[752];
  Object *matrixClass;
};
struct Traits {
  char state[128];
  ASVM *pVM;
};
struct Matrix3F {
  float M[3][4];
  Matrix3F(const Matrix3F &rhs) { memcpy(M, rhs.M, sizeof(M)); }
};
struct Matrix4F {
  float elements[16];
  Matrix4F(float a0, float a1, float a2, float a3, float a4, float a5, float a6,
           float a7, float a8, float a9, float a10, float a11) {
    elements[0] = a0;
    elements[1] = a1;
    elements[2] = a2;
    elements[3] = a3;
    elements[4] = a4;
    elements[5] = a5;
    elements[6] = a6;
    elements[7] = a7;
    elements[8] = a8;
    elements[9] = a9;
    elements[10] = a10;
    elements[11] = a11;
    memcpy(elements + 12, &DAT_142de1f50, 16);
  }
};
class DisplayObject {
public:
  virtual ~DisplayObject();
  virtual void reserved();
  virtual void getMatrix();
  virtual void setMatrix();
  virtual const Matrix3F &getMatrix3D() const;
};
namespace Instances {
namespace fl_geom {
class Matrix3D : public Object {
public:
  char matrixState[156];
  DisplayObject *pDispObj;
};
class Transform {
  char objectState[40];
  Traits *pTraits;
  char transformState[16];
  DisplayObject *pDispObj;

public:
  void matrix3DGet(SPtr<Matrix3D> &result);
};
// src: PC_PDB_2019 0x1423d08f0
void Transform::matrix3DGet(SPtr<Matrix3D> &result) {
  if (!pDispObj)
    return;
  ASVM *vm = pTraits->pVM;
  SPtr<Matrix3D> pmatrix3D;
  Value argv[16];
  const Matrix3F source = pDispObj->getMatrix3D();
  Matrix4F mat4(source.M[0][0], source.M[0][1], source.M[0][2], source.M[0][3],
                source.M[1][0], source.M[1][1], source.M[1][2], source.M[1][3],
                source.M[2][0], source.M[2][1], source.M[2][2], source.M[2][3]);
  for (int i = 0; i < 16; ++i)
    argv[i].setNumber(mat4.elements[i]);
  if (AS3_ASVM_constructInstance(vm, &pmatrix3D, vm->matrixClass, 16, argv))
    pmatrix3D.pObject->pDispObj = pDispObj;
  result.assign(pmatrix3D);
}
} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423d08f0

// @f4 0x1423d0eb0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::matrixGet   as3_obj_geom_transform.cpp:173
namespace f4m_1423d0ec0 {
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
    char vmState[744];
    Object *matrixClass;
};
struct Traits { char state[128]; ASVM* pVM; };
struct Matrix2F { float M[2][4]; };
class DisplayObject {
public:
    virtual ~DisplayObject();
    virtual void reserved();
    virtual const Matrix2F& getMatrix() const;
};
namespace Instances { namespace fl_geom {
class Matrix : public Object {};
class Transform {
    char objectState[40];
    Traits* pTraits;
    char transformState[16];
    DisplayObject* pDispObj;
public:
    void matrixGet(SPtr<Matrix>& result);
};
// src: PC_PDB_2019 0x1423d0ec0
void Transform::matrixGet(SPtr<Matrix>& result) {
    ASVM* vm = pTraits->pVM;
    SPtr<Matrix> instance;
    Value argv[6];
    const Matrix2F& pmatrix = pDispObj->getMatrix();
    const float a = pmatrix.M[0][0], c = pmatrix.M[0][1], tx = pmatrix.M[0][3];
    const float b = pmatrix.M[1][0], d = pmatrix.M[1][1], ty = pmatrix.M[1][3];
    argv[0].setNumber(a);
    argv[1].setNumber(b);
    argv[2].setNumber(c);
    argv[3].setNumber(d);
    argv[4].setNumber(tx * 0.05f);
    argv[5].setNumber(ty * 0.05f);
    AS3_ASVM_constructInstance(vm,&instance,vm->matrixClass,6,argv);
    result.assign(instance);
}
} } } } }
}   // namespace f4m_1423d0ec0

// @f4 0x1423d1d60
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::pixelBoundsGet   as3_obj_geom_transform.cpp:354
namespace f4m_1423d1d70 {
// src: PC_PDB_2019 0x1423d1d70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name): rounds to the nearest whole number, halves away from zero
    namespace Alg
    {
        template <class Number>
        inline int IRound(const Number value)
        {
            return (value > 0.0) ? (int)(value + 0.5) : (int)(value - 0.5);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): 20 twips make a pixel; the float form multiplies
        template <class Amount>
        Amount TwipsToPixels(Amount x)
        {
            return Amount(x / Amount(20.));
        }

        template <>
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        // src: PDB 1.10.155 (members)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
        };

        template <class Element>
        class RectData;

        // src: PDB 1.10.155 (members). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, TopLeft, Width, Height)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            Point<Element> TopLeft() const { return Point<Element>(this->x1, this->y1); }
            Element Width() const { return this->x2 - this->x1; }
            Element Height() const { return this->y2 - this->y1; }
        };

        template <class Element>
        class Matrix2x4;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0, 2 and 61 with their names); the slots this function does not call are named
        // by their vtable offsets
        class DisplayObjectBase
        {
        public:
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
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;
        };


        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator=, Set, the conversion to a pointer,
            // AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* pointer = 0) : pObject(pointer) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& source) { return Set(source); }

                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }

                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class Object;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructors, destructor, SetNumber, SetKind,
            // Release and the helpers it calls): an ActionScript value; of its value union only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, ConstructInstance, _constructInstance and their parameters): only the
            // rectangle class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x398];
                SPtr<Class> RectangleClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class Rectangle : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, pixelBoundsGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void pixelBoundsGet(SPtr<Rectangle>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.pixelBounds: the display object's bounds under its own matrix, as a
                    // new Rectangle in whole pixels (the corner, the width and the height, each rounded). Nothing
                    // without a display object.
                    void Transform::pixelBoundsGet(SPtr<Rectangle>& result)
                    {
                        if (pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            SPtr<Rectangle> prectangle;
                            Value argv[4];

                            Render::Rect<float> bounds = pDispObj->GetBounds(pDispObj->GetMatrix());

                            argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.TopLeft().x)));
                            argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.TopLeft().y)));
                            argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Width())));
                            argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Height())));

                            machine.ConstructInstance(prectangle, machine.RectangleClass, 4, argv);

                            result = prectangle;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d1d70

// @f4 0x1423d25b0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::positionGet   as3_obj_geom_matrix3d.cpp:128
namespace f4m_1423d25c0 {
namespace Scaleform {
class StringDataPtr {
    const char* pData;
    size_t Size;

public:
    template <size_t N> StringDataPtr(const char (&string)[N]) : pData(string), Size(N - 1) {}
};

namespace GFx {
namespace AS3 {
class Value;
extern "C" void AS3_Value_ReleaseInternal(Value* value);

class Value {
    enum KindType {
        kNumber = 4,
        kLastPrimitive = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };
    union Payload {
        double Number;
        struct {
            void* First;
            void* Second;
        } Closure;
        explicit Payload(double number) : Number(number) {}
    };
    unsigned Flags;
    void* pWeakProxy;
    Payload Data;

    void ReleaseWeakRef();

public:
    Value(double number) : Flags(kNumber), pWeakProxy(nullptr), Data(number) {}
    ~Value()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            const unsigned char refFlags = static_cast<unsigned char>(flags >> WeakRefShift);
            if (refFlags & 1)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

class Object;
class Class;
class VMAppDomain;
template <class T> class SPtr {
    T* pObject;
};
class ASVM {
    bool _constructInstance(SPtr<Object>& result, Object* type, unsigned argc, const Value* argv);

public:
    template <class T> bool ConstructInstance(SPtr<T>& result, Class* type, unsigned argc, const Value* argv)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), reinterpret_cast<Object*>(type), argc, argv);
    }
};
class VM : public ASVM {
    char unidentifiedVMState[0x1a0];
    VMAppDomain* pCurrentAppDomain;

public:
    Class* GetClass(const StringDataPtr& name, VMAppDomain& domain);
    VMAppDomain& GetCurrentAppDomain() const { return *pCurrentAppDomain; }
};

namespace InstanceTraits {
class Traits {
    char unidentifiedTraits[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};
}

namespace Instances {
namespace fl_geom {
class Vector3D;
class Matrix3D {
    char unidentifiedObjectPrefix[0x28];
    InstanceTraits::Traits* pTraits;
    char unidentifiedObjectSuffix[0x10];
    double Matrix[4][4];

public:
    void positionGet(SPtr<Vector3D>& result);
};

// src: PC_PDB_2019 0x1423d25c0
void Matrix3D::positionGet(SPtr<Vector3D>& result)
{
    const double pixelsPerTwip = 0.05;
    Value args[4] = {
        Matrix[0][3] * pixelsPerTwip,
        Matrix[1][3] * pixelsPerTwip,
        Matrix[2][3] * pixelsPerTwip,
        0.0
    };
    VM& vm = pTraits->GetVM();
    Class* vectorType = vm.GetClass("flash.geom.Vector3D", vm.GetCurrentAppDomain());
    vm.ConstructInstance(result, vectorType, 4, args);
}
}
}
}
}
}
}   // namespace f4m_1423d25c0

// @f4 0x1423d28a0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::prepend   as3_obj_geom_matrix3d.cpp:383
namespace f4m_1423d28b0 {
// src: PC_PDB_2019 0x1423d28b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, Set, assignment)
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            explicit Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            void Set(const T* values, int length) { memcpy(this->M, values, length * sizeof(T)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }
        };

        typedef Matrix3x4<float> Matrix3F;

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (base, Append, conversion to the float 3x4 form)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            void Prepend(const Matrix4x4& other);

            // the top three rows, narrowed to float
            operator Matrix3F()
            {
                Matrix3F narrow(Matrix3F::NoInit);
                narrow.M[0][0] = static_cast<float>(this->M[0][0]);
                narrow.M[0][1] = static_cast<float>(this->M[0][1]);
                narrow.M[0][2] = static_cast<float>(this->M[0][2]);
                narrow.M[0][3] = static_cast<float>(this->M[0][3]);
                narrow.M[1][0] = static_cast<float>(this->M[1][0]);
                narrow.M[1][1] = static_cast<float>(this->M[1][1]);
                narrow.M[1][2] = static_cast<float>(this->M[1][2]);
                narrow.M[1][3] = static_cast<float>(this->M[1][3]);
                narrow.M[2][0] = static_cast<float>(this->M[2][0]);
                narrow.M[2][1] = static_cast<float>(this->M[2][1]);
                narrow.M[2][2] = static_cast<float>(this->M[2][2]);
                narrow.M[2][3] = static_cast<float>(this->M[2][3]);
                return narrow;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (virtual slot SetMatrix3D)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3F& matrix);
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (ErrorID value, Error with members and constructor)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID code, VM& machine);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& error);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, GetMatrix3D, prepend)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<double>& GetMatrix3D() { return mat4; }
                        void prepend(const Value& result, Matrix3D* lhs);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::prepend(const Value& result, Matrix3D* lhs)
                    {
                        if (!lhs)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }

                        // fold the other matrix in, then hand the new one to a display object bound to us
                        mat4.Prepend(lhs->GetMatrix3D());
                        if (pDispObj)
                        {
                            Render::Matrix3F m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d28b0

// @f4 0x1423d33c0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::rawDataGet   as3_obj_geom_matrix3d.cpp:161
namespace f4m_1423d33d0 {
extern void *AS3_VM_GetClassVectorNumber(void *);
extern bool AS3_ASVM_constructInstance(void *, void *, void *, unsigned, const void *);
extern void Scaleform_ArrayDataDH_Resize(void *, size_t);
extern void AS3_Value_ReleaseWeakRef(void *);
extern void AS3_Value_ReleaseInternal(void *);
extern void GFx_ASStringNode_ReleaseNode(void *);
namespace Scaleform {
namespace Render {
template <class T> class Matrix4x4Data {
public:
  T M[4][4];
};
template <class T> class Matrix4x4 : public Matrix4x4Data<T> {
public:
  Matrix4x4(const Matrix4x4 &other) {
    for (unsigned row = 0; row < 4; ++row) {
      const T *src = other.M[row];
      T *dest = M[row];
      const T x = src[0], y = src[1], z = src[2], w = src[3];
      dest[0] = x;
      dest[1] = y;
      dest[2] = z;
      dest[3] = w;
    }
  }
  void Transpose();
};
} // namespace Render
namespace GFx {
namespace AS3 {
struct StringNode {
  char stringData[24];
  unsigned RefCount;
};
namespace ClassTraits {
class Traits;
}
class VM {
public:
  char vmData[0x1f8];
  const ClassTraits::Traits *numberTraits;
  enum ErrorID { OutOfRange = 1125 };
  class Error {
  public:
    int Code;
    StringNode *Message;
    Error(ErrorID id, VM &vm);
    ~Error() {
      StringNode *node = Message;
      if (!--node->RefCount)
        GFx_ASStringNode_ReleaseNode(node);
    }
  };
  void ThrowSecurityError(const Error &);
};
struct Traits {
  char traitData[128];
  VM *pVM;
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  union {
    double number;
    struct {
      void *V1;
      void *V2;
    } VS;
  } Data;
  Value() : Flags(0), Bonus(0) {}
  explicit Value(double n) : Flags(4), Bonus(0) { Data.number = n; }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AS3_Value_ReleaseWeakRef(this);
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
};
class CheckResult {
  bool Result;

public:
  CheckResult(bool b) : Result(b) {}
  operator bool() const { return Result; }
};

struct ArrayBase {
  void *methods;
  bool Fixed;
  VM *pVM;
  CheckResult CheckFixed() const;
  CheckResult CheckCoerce(const ClassTraits::Traits &, const Value &,
                          Value &) const;
  struct ArrayData {
    double *Data;
    size_t Size, Capacity;
  } Values;
};
template <class T> class VectorBase : public ArrayBase {
public:
  __forceinline CheckResult Set(unsigned i, const Value &v,
                                const ClassTraits::Traits &tr) {
    if (Fixed && unsigned(i) >= unsigned(Values.Size)) {
      VM &avm = *pVM;
      avm.ThrowSecurityError(VM::Error(VM::OutOfRange, avm));
      return false;
    }
    if (unsigned(i) > unsigned(Values.Size)) {
      VM &avm = *pVM;
      avm.ThrowSecurityError(VM::Error(VM::OutOfRange, avm));
      return false;
    }
    if (unsigned(i) == unsigned(Values.Size)) {
      size_t next = i + 1;
      if (!CheckFixed())
        return false;
      size_t old = Values.Size;
      Scaleform_ArrayDataDH_Resize(&Values, next);
      for (; old < next; ++old)
        Values.Data[old] = 0.0;
    }
    Value coerced;
    if (!CheckCoerce(tr, v, coerced))
      return false;
    Values.Data[i] = coerced.Data.number;
    return true;
  }
};
template <class T> class SPtr {
public:
  T *pObject;
};
namespace Instances {
namespace fl_vec {
class Vector_double {
public:
  char objectState[40];
  Traits *pTraits;
  char objectTail[16];
  VectorBase<double> V;
};
} // namespace fl_vec
namespace fl_geom {
class Matrix3D {
public:
  char objectState[40];
  Traits *pTraits;
  char objectTail[16];
  Scaleform::Render::Matrix4x4<double> mat4;
  void rawDataGet(SPtr<fl_vec::Vector_double> &result);
};
// src: PC_PDB_2019 0x1423d33d0
void Matrix3D::rawDataGet(SPtr<fl_vec::Vector_double> &result) {
  Render::Matrix4x4<double> m4d(mat4);
  m4d.M[0][3] *= 0.05;
  m4d.M[1][3] *= 0.05;
  m4d.M[2][3] *= 0.05;
  m4d.Transpose();
  Value params(0.0);
  VM *vm = pTraits->pVM;
  void *vectorClass = AS3_VM_GetClassVectorNumber(vm);
  AS3_ASVM_constructInstance(vm, &result, vectorClass, 1, &params);
  for (int i = 0; i < 16; ++i) {
    Value v(reinterpret_cast<double *>(m4d.M)[i]);
    fl_vec::Vector_double *vector = result.pObject;
    if (!vector->V.Set(i, v, *vector->pTraits->pVM->numberTraits))
      return;
  }
}
} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423d33d0

