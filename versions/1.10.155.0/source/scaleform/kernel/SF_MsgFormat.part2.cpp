#include "f4_common.h"


// @f4 0x1421b6120
// Scaleform::MsgFormat::~MsgFormat   sf_msgformat.cpp:1541
namespace f4m_1421b6130 {
// Scaleform::MsgFormat vftable
extern const void* const DAT_142ec42b0[];
// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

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

namespace Scaleform
{
    class LocaleProvider;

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

    class MemPoolImmediateFree
    {
    public:
        void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

        MemoryHeap* pHeap;
    };

    template <UPInt N, UPInt Align, class Base>
    class StackMemPool : public Base
    {
    public:
        void Free(void* p)
        {
            if ((char*)p < Buff || (char*)p >= Buff + N)
                Base::Free(p);
        }

        char Buff[N];
        char* BuffPtr;
        UPInt BuffSize;
    };

    template <class T>
    class ArrayPOD
    {
    public:
        ~ArrayPOD()
        {
            if (Data)
                Scaleform_Memory_pGlobalHeap->Free(Data);
        }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
    };

    class MsgFormat : public String::InitStruct
    {
    public:
        class Sink
        {
        public:
            int Type;
            struct SinkDataType
            {
                void* p0;
                void* p1;
            } SinkData;
        };

        enum RecType
        {
            eStrType,
            eParamStrType,
            eFmtType
        };

        struct fmt_record
        {
            RecType RecType;
            union
            {
                struct
                {
                    Formatter* Formatter;
                    bool Allocated;
                } FormatterValue;
                void* unk[2];
            } RecValue;
        };

        template <class T, int N, class D>
        class StackArray
        {
        public:
            UPInt GetSize() const { return Size; }
            T& operator[](UPInt i) { return i < N ? Static[i] : Values.Data[i - N]; }

            UPInt Size;
            D Values;
            T Static[N];
        };

        ~MsgFormat();

        unsigned char EscapeChar;
        unsigned char FirstArgNum;
        unsigned short NonPosParamNum;
        unsigned short UnboundFmtrInd;
        UPInt StrSize;
        __int64 DataInd;
        const LocaleProvider* pLocaleProvider;
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record> > Data;
        StackMemPool<512, 8, MemPoolImmediateFree> MemPool;
    };

    // src: PC_PDB_2019 0x1421b6130
    MsgFormat::~MsgFormat()
    {
        vfptr = DAT_142ec42b0;
        const UPInt size = Data.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            fmt_record& r = Data[i];
            if (r.RecType == eFmtType && r.RecValue.FormatterValue.Allocated && r.RecValue.FormatterValue.Formatter)
            {
                Formatter* f = r.RecValue.FormatterValue.Formatter;
                f->~Formatter();
                MemPool.Free(f);
            }
        }
    }
}
}   // namespace f4m_1421b6130

