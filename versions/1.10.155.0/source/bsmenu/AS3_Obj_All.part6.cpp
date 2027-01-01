#include "f4_common.h"
#include <string.h>

// @f4 0x1421a6750
// Scaleform::GFx::AS3::Classes::fl::Math::min   as3_obj_math.cpp:200
namespace f4m_1421a6760 {
// src: PC_PDB_2019 0x1421a6760 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (POSITIVE_INFINITY)
        class NumberUtil
        {
        public:
            static double POSITIVE_INFINITY();
        };

        double GFx_NumberUtil_NaN();   // NumberUtil::NaN (src: PDB 1.10.155; the map gives this address another name)

        namespace AS3
        {
            // src: PDB 1.10.155 (enum values)
            enum Boolean3
            {
                undefined3 = 0,
                true3 = 1,
                false3 = 2
            };

            // src: PDB 1.10.155 (member, constructors, destructor, conversion, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, release helpers, Assign, operator=, SetNumber, ToNumberValue)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType kind) { Flags = (Flags & ~0x1fu) | kind; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = v;
                }

                CheckResult ToNumberValue();

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                uint8_t unknown008[0x8];
                VU value;

            private:
                void ReleaseWeakRef();
            };

            CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);

            namespace Classes
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (min)
                    class Math
                    {
                    public:
                        void min(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void Math::min(Value& result, unsigned int argc, const Value* const argv)
                    {
                        // no arguments give +Infinity; any pair that does not compare gives NaN
                        if (argc > 0)
                        {
                            Boolean3 lt;
                            result = argv[0];
                            for (unsigned int i = 1; i < argc; ++i)
                            {
                                const Value& item = argv[i];
                                if (!AbstractLessThan(lt, result, item))
                                {
                                    return;
                                }
                                if (lt == undefined3)
                                {
                                    return result.SetNumber(GFx_NumberUtil_NaN());
                                }
                                else if (lt == false3)
                                {
                                    result = item;
                                }
                            }
                            result.ToNumberValue().DoNotCheck();
                        }
                        else
                        {
                            result.SetNumber(NumberUtil::POSITIVE_INFINITY());
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a6760
