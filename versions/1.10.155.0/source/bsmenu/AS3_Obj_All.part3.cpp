#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <math.h>
#include <windows.h>

// @f4 0x142160740
// Scaleform::Alg::QuickSortSlicedSafe<Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString,Scaleform::GFx::AS3::Value const *,unsigned long>,2,Scaleform::ArrayDefaultPolicy>,Sca   sf_alg.h:281
namespace f4m_142160750 {
// src: PC_PDB_2019 0x142160750 (function name, parameter names arr, start, end and less, local names stack and Threshold)
// src: PDB 1.10.155 (class, struct, member, method names, layouts and template arguments of the stand-in types)

namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template, the allocator with the heap of the address)
    template <class Elem, int StatTag>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, operator[])
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        ElemType& operator[](unsigned __int64 position) { return Data.Data[position]; }

    protected:
        Store Data;
    };

    // src: PDB 1.10.155 (class template, base: the array with its own heap; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    };

    // src: PDB 1.10.155 (struct template, members First and Second)
    template <class FirstT, class SecondT>
    struct Pair
    {
        FirstT First;
        SecondT Second;
    };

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

        // src: PDB 1.10.155 (struct, member pNode, the constructors from a node and from another holder)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
            ASStringNodeHolder(const ASStringNodeHolder& from) : pNode(from.pNode) {}

            ASStringNode* pNode;
        };

        class ASString;

        // src: PDB 1.10.155 (class, base, the constructors from a node, from a string and from another constant string,
        // GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
            explicit ASConstString(const ASString& from);
            ASConstString(const ASConstString& from) : ASStringNodeHolder(from) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& from) : ASConstString(from) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& from) { AssignNode(from.pNode); }

            // the library forces this one inline
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (the constructor from a string); defined after the string class, as the library's header does
        inline ASConstString::ASConstString(const ASString& from) : ASStringNodeHolder(from.GetNode()) {}

        namespace AS3
        {
            class Value;

            namespace Impl
            {
                // src: PDB 1.10.155 (struct template, base, member Third)
                template <class FirstT, class SecondT, class ThirdT>
                struct Triple : public Pair<FirstT, SecondT>
                {
                    ThirdT Third;
                };

                // src: PDB 1.10.155 (class, members Desc, CaseInsensitive and UseLocale, the constructor, operator(),
                // operator=, Compare)
                class CompareAsString
                {
                public:
                    CompareAsString(bool descending, bool caseless, bool localeAware)
                        : Desc(descending), CaseInsensitive(caseless), UseLocale(localeAware)
                    {
                    }

                    bool operator()(const Triple<ASString, const Value*, unsigned long>& left,
                                    const Triple<ASString, const Value*, unsigned long>& right) const
                    {
                        return Compare(left.First, right.First) < 0;
                    }

                private:
                    CompareAsString& operator=(const CompareAsString&);

                    int Compare(const ASString&, const ASString&) const;

                    const bool Desc;
                    const bool CaseInsensitive;
                    const bool UseLocale;
                };
            }
        }
    }

    namespace Alg
    {
        // src: PC_PDB_2019 0x142161530 (function name; kept copy of the string-key triple's instance)
        // the library forces this one inline: exchanges two values through a copy
        template <class Item>
        __forceinline void Swap(Item& one, Item& other)
        {
            Item held(one);
            one = other;
            other = held;
        }

        template <class Seq, class Before>
        bool QuickSortSlicedSafe(Seq& arr, unsigned __int64 start, unsigned __int64 end, Before less);

        // src: PC_PDB_2019 0x142160750
        // the safe sliced quick sort for the string keys of Array's sort: an explicit stack of sub-ranges, insertion
        // sort below the threshold, false when the comparison runs off either end
        template <>
        bool QuickSortSlicedSafe<ArrayDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >,
                                 GFx::AS3::Impl::CompareAsString>(
            ArrayDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >& arr,
            unsigned __int64 start, unsigned __int64 end, GFx::AS3::Impl::CompareAsString less)
        {
            enum
            {
                Threshold = 9
            };

            if (end - start < 2) return true;

            __int64 stack[80];
            __int64* next = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 count = high - low;
                __int64 up, down, middle;

                if (count > Threshold)
                {
                    // pivot on the middle element, moved to the front
                    middle = low + count / 2;
                    Swap(arr[low], arr[middle]);

                    up = low + 1;
                    down = high - 1;

                    // sort the front, the next and the last element among themselves
                    if (less(arr[down], arr[up])) Swap(arr[down], arr[up]);
                    if (less(arr[low], arr[up])) Swap(arr[low], arr[up]);
                    if (less(arr[down], arr[low])) Swap(arr[down], arr[low]);

                    for (;;)
                    {
                        do
                        {
                            up++;
                            if (up >= high)
                                return false;
                        } while (less(arr[up], arr[low]));
                        do
                        {
                            down--;
                            if (down < 0)
                                return false;
                        } while (less(arr[low], arr[down]));

                        if (up > down)
                        {
                            break;
                        }

                        Swap(arr[up], arr[down]);
                    }

                    Swap(arr[low], arr[down]);

                    // keep the bigger side for later, go on with the smaller
                    if (down - low > high - up)
                    {
                        next[0] = low;
                        next[1] = down;
                        low = up;
                    }
                    else
                    {
                        next[0] = up;
                        next[1] = high;
                        high = down;
                    }
                    next += 2;
                }
                else
                {
                    // few elements left: sort them by insertion, then take the next saved range
                    down = low;
                    up = down + 1;

                    for (; up < high; down = up, up++)
                    {
                        for (; less(arr[down + 1], arr[down]); down--)
                        {
                            Swap(arr[down + 1], arr[down]);
                            if (down == low)
                            {
                                break;
                            }
                        }
                    }
                    if (next > stack)
                    {
                        next -= 2;
                        low = next[0];
                        high = next[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
            return true;
        }
    }
}
}   // namespace f4m_142160750

// @f4 0x142193430
// Scaleform::GFx::AS3::Instances::fl::XMLList::GetNextPropertyName   as3_obj_xmllist.cpp:1761
namespace f4m_142193440 {
// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MsgFormat;

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Value
            {
            public:
                void Assign(const ASString& v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                } value;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned ind) : Index(ind) {}
                unsigned Get() const { return Index; }

            private:
                unsigned Index;
            };

            class Traits
            {
            public:
                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the fields reached here
                    class XMLList
                    {
                    public:
                        virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

                        VM& GetVM() const { return *pTraits->pVM; }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[5];
                        void* ListData;
                        UPInt ListSize;
                    };

                    // src: PC_PDB_2019 0x142193440
                    void XMLList::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
                    {
                        StringManager& sm = GetVM().GetStringManager();
                        if (ind.Get() <= (unsigned)ListSize)
                        {
                            LongFormatter f(ind.Get() - 1);
                            f.Convert();
                            const char* s = f.ToCStr();
                            name.Assign(sm.CreateString(s, f.Scaleform_LongFormatter_GetSize()));
                        }
                        else
                            name.Assign(sm.GetBuiltin(2));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142193440

// @f4 0x1421a4e90
// Scaleform::GFx::AS3::Instances::fl::Date::formatDateTimeString   as3_obj_date.cpp:1014
namespace f4m_1421a4ea0 {
extern const char *fl_Date_DayNames[];
extern const char *fl_Date_MonthNames[];
namespace Scaleform {
class MsgFormat {
public:
  class Sink {
  public:
    int Type;
    char *Buf;
    size_t Size;
    Sink(char *b, size_t n) {
      Type = 2;
      Buf = b;
      Size = n;
    }
    struct Buffer {
      char *ptr;
      size_t len;
      Buffer(char *p, size_t l) : ptr(p), len(l) {}
    };
    Sink(const Buffer &str) {
      Type = 2;
      Buf = str.ptr;
      Size = str.len;
    }
  };
  virtual ~MsgFormat();
  unsigned char EscapeChar, FirstArgNum;
  unsigned short NonPosParamNum, UnboundFmtrInd;
  size_t StrSize;
  __int64 DataInd;
  void *pLocaleProvider;
  Sink Result;
  char Data[416];
  char MemPool[536];
  MsgFormat(const Sink &);
  void Parse(const char *);
  template <class T> void FormatD1(const T &);
  void FinishFormatD();
};
template <class A0>
inline size_t Format(const MsgFormat::Sink &sink, const char *fmt,
                     const A0 &a0) {
  MsgFormat msg(sink);
  msg.Parse(fmt);
  msg.FormatD1(a0);
  msg.FinishFormatD();
  return msg.StrSize;
}
template <class A0, class A1, class A2, class A3, class A4>
inline size_t Format(const MsgFormat::Sink &sink, const char *fmt, const A0 &a0,
                     const A1 &a1, const A2 &a2, const A3 &a3, const A4 &a4) {
  MsgFormat msg(sink);
  msg.Parse(fmt);
  msg.FormatD1(a0);
  msg.FormatD1(a1);
  msg.FormatD1(a2);
  msg.FormatD1(a3);
  msg.FormatD1(a4);
  msg.FinishFormatD();
  return msg.StrSize;
}
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
  struct DateHolder {
    double Entries[3], TimeInDay, Day;
    DateHolder(double, double);
  };
  struct TimeHolder {
    double Entries[4], Day, TimeInDay;
    TimeHolder(double, double);
  };
  static size_t formatDateTimeString(char *, size_t, double, int, bool, bool,
                                     bool);
};
// src: PC_PDB_2019 0x1421a4ea0
size_t Date::formatDateTimeString(char *buffer, size_t bufferSize, double t,
                                  int tza, bool needDate, bool needTime,
                                  bool utc) {
  union {
    double Number;
    unsigned __int64 Bits;
  } n;
  n.Number = t;
  if ((n.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
      (n.Bits & 0xfffffffffffffULL)) {
    strcpy(buffer, "Invalid Date");
    return 12;
  }
  if (!utc)
    t += tza;
  size_t length = 0;
  DateHolder dh(t, 0);
  if (needDate) {
    int day = int(fmod(floor(t / 86400000.) + 4., 7.));
    if (day < 0)
      day += 7;
    int date = int(dh.Entries[2]);
    MsgFormat fmt(MsgFormat::Sink(buffer, bufferSize));
    fmt.Parse("{0} {1} {2} ");
    fmt.FormatD1(fl_Date_DayNames[day]);
    fmt.FormatD1(fl_Date_MonthNames[int(dh.Entries[1])]);
    fmt.FormatD1(date);
    fmt.FinishFormatD();
    length = fmt.StrSize;
  }
  if (needTime) {
    int hour, min, sec, tzaDelta;
    const char *gmtString;
    const char *format;
    {
      TimeHolder th(t, 0);
      int mins = tza / 60000;
      tzaDelta = mins + 40 * (mins / 60);
      gmtString = "GMT+";
      format = "{0:02}:{1:02}:{2:02}";
      if (!utc) {
        format = "{0:02}:{1:02}:{2:02} {3}{4:04}";
        if (tzaDelta < 0) {
          gmtString = "GMT-";
          tzaDelta = -tzaDelta;
        }
      }
      sec = int(th.Entries[2]);
      min = int(th.Entries[1]);
      hour = int(th.Entries[0]);
    }
    length +=
        Format(MsgFormat::Sink::Buffer(buffer + length, bufferSize - length),
               format, hour, min, sec, gmtString, tzaDelta);
  }
  if (needDate) {
    length += Format(MsgFormat::Sink(buffer + length, bufferSize - length),
                     needTime ? " {0}" : "{0}", int(dh.Entries[0]));
  }
  if (needTime && utc) {
    strcpy(buffer + length, " UTC");
    length += 4;
  }
  return length;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a4ea0
