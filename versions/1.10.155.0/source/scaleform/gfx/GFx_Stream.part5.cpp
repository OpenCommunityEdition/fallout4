#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdarg.h>

// @f4 0x1422fa010
// Scaleform::GFx::Stream::`scalar deleting destructor'
namespace f4m_1422fa020 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
    virtual void* vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee9088[];
extern unsigned char DAT_142ee9098[];
void* op_delete(Object*);
void* Scaleform_RefCountImpl_Release(void*);

Object* GFx_Stream_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    unsigned __int64 value = ((unsigned __int64)apArg1->m30) & 0xfffffffffffffffc;
    apArg1->m0 = DAT_142ee9098;
    Object2* sub = (Object2*)value;
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m0 = DAT_142ee9088;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422fa020

// @f4 0x1422fa080
// `Scaleform::GFx::Stream::ReadStringWithLength'::`2'::StringReader::`scalar deleting destructor'
namespace f4m_1422fa090 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eaf310[];
void op_delete(Object*, unsigned char);

void* f_2_StringReader_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eaf310;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422fa090

// @f4 0x1422fa180
// `Scaleform::GFx::Stream::ReadStringWithLength'::`2'::StringReader::InitString   gfx_stream.cpp:317
namespace f4m_1422fa190 {
struct StreamState_1422fa190 {
    uint8_t unk00[0x29];           
    uint8_t flag;                  
    uint8_t unk2a[0x22];           
    uint32_t readPos;              
    uint32_t endPos;               
    uint8_t unk54[0x0c];           
    uint8_t* buffer;               
};

struct ReaderState_1422fa190 {
    uint8_t unk00[0x08];           
    StreamState_1422fa190* stream; 
};

void GFx_Stream_PopulateBuffer(void* stream, int amount);

void f_2_StringReader_InitString(ReaderState_1422fa190* reader, uint8_t* output, uint64_t count)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        StreamState_1422fa190* stream = reader->stream;
        uint32_t endPos = stream->endPos;
        stream->flag = 0;
        int available = (int)(endPos - stream->readPos);
        if (available < 1)
            GFx_Stream_PopulateBuffer(stream, 1);
        uint8_t value = stream->buffer[stream->readPos++];
        output[i] = value;
    }
}
}   // namespace f4m_1422fa190

// @f4 0x1422fae80
// Scaleform::GFx::Stream::ReadDouble   gfx_stream.cpp:717
namespace f4m_1422fae90 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef unsigned __int64 UInt64;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            double ReadDouble();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 64-bit double at the byte-aligned position.
// src: PC_PDB_2019 0x1422fae90
double Scaleform::GFx::Stream::ReadDouble()
{
    UnusedBits = 0;
    EnsureBufferSize(8);
    union
    {
        UInt64 I;
        double D;
    } u;
    u.I = UInt64(pBuffer[Pos++]);
    u.I |= UInt64(pBuffer[Pos++]) << 8;
    u.I |= UInt64(pBuffer[Pos++]) << 16;
    u.I |= UInt64(pBuffer[Pos++]) << 24;
    u.I |= UInt64(pBuffer[Pos++]) << 32;
    u.I |= UInt64(pBuffer[Pos++]) << 40;
    u.I |= UInt64(pBuffer[Pos++]) << 48;
    u.I |= UInt64(pBuffer[Pos++]) << 56;
    return u.D;
}
}   // namespace f4m_1422fae90

// @f4 0x1422faf50
// Scaleform::GFx::Stream::ReadMatrix   gfx_stream.cpp:552
namespace f4m_1422faf60 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadMatrix(Render::Matrix2x4<float>* pm);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// 1.0f / 65536.0f (16.16 fixed point)
extern const float DAT_142e3b4b0;

// Reads a SWF MATRIX record: optional 16.16 scale, optional 16.16 rotate/skew, then the translation in twips.
// src: PC_PDB_2019 0x1422faf60
void Scaleform::GFx::Stream::ReadMatrix(Render::Matrix2x4<float>* pm)
{
    Align();
    pm->SetIdentity();

    int hasScale = ReadUInt1();
    const float fixedToFloat = DAT_142e3b4b0;
    if (hasScale)
    {
        unsigned scaleNbits = ReadUInt(5);
        pm->Sx() = float(ReadSInt(scaleNbits)) * fixedToFloat;
        pm->Sy() = float(ReadSInt(scaleNbits)) * fixedToFloat;
    }

    int hasRotate = ReadUInt1();
    if (hasRotate)
    {
        unsigned rotateNbits = ReadUInt(5);
        pm->Shy() = float(ReadSInt(rotateNbits)) * fixedToFloat;
        pm->Shx() = float(ReadSInt(rotateNbits)) * fixedToFloat;
    }

    int translateNbits = ReadUInt(5);
    if (translateNbits > 0)
    {
        pm->Tx() = float(ReadSInt(translateNbits));
        pm->Ty() = float(ReadSInt(translateNbits));
    }
}
}   // namespace f4m_1422faf60

// @f4 0x1422fb530
// Scaleform::GFx::Stream::ReadS32   gfx_stream.h:325
namespace f4m_1422fb540 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            long ReadS32();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian signed 32-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x1422fb540
long Scaleform::GFx::Stream::ReadS32()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    UInt32 val = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return long(val);
}
}   // namespace f4m_1422fb540

// @f4 0x1422fb8f0
// Scaleform::GFx::Stream::ReadStringWithLength   gfx_stream.cpp:364
namespace f4m_1422fb900 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            char* ReadStringWithLength(MemoryHeap* pheap);

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a string preceded by its one-byte length into a new zero-terminated buffer from the given heap.
// src: PC_PDB_2019 0x1422fb900
char* Scaleform::GFx::Stream::ReadStringWithLength(MemoryHeap* pheap)
{
    int len = ReadU8();
    if (len <= 0)
        return 0;

    char* buffer = static_cast<char*>(pheap->Alloc(len + 1));
    int i;
    for (i = 0; i < len; i++)
        buffer[i] = ReadU8();
    buffer[i] = 0;
    return buffer;
}
}   // namespace f4m_1422fb900

// @f4 0x1422fb9e0
// Scaleform::GFx::Stream::ReadStringWithLength   gfx_stream.cpp:308
namespace f4m_1422fb9f0 {
extern void* DAT_142ee90a8;

namespace Scaleform
{
class String
{
public:
    struct InitStruct
    {
        void* vftable;
    };

    void Clear();
    void AssignString(const InitStruct& src, uint64_t size);

    uint64_t HeapTypeBits;
};

namespace GFx
{
class Stream
{
public:
    bool ReadStringWithLength(String* pstr);

private:
    bool PopulateBuffer(int size);

    inline uint8_t ReadU8()
    {
        Align();
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer(1);
        }
        return pBuffer[Pos++];
    }

    inline void Align()
    {
        UnusedBits = 0;
    }

    uint64_t unk00[5];
    uint8_t CurrentByte;
    uint8_t UnusedBits;
    uint8_t unk2a[0x22];
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t FilePos;
    bool ResyncFile;
    uint8_t* pBuffer;
};

struct StreamStringReader : String::InitStruct
{
    Stream* pStream;

    StreamStringReader(Stream* s)
    {
        vftable = &DAT_142ee90a8;
        pStream = s;
    }
};

// src: PC_PDB_2019 0x1422fb9f0
bool Stream::ReadStringWithLength(String* pstr)
{
    int len = ReadU8();
    if (len <= 0)
    {
        pstr->Clear();
        return false;
    }
    StreamStringReader sreader(this);
    pstr->AssignString(sreader, len);
    return true;
}
}
}
}   // namespace f4m_1422fb9f0

// @f4 0x1422fbcf0
// Scaleform::GFx::StreamContext::ReadUInt   gfx_stream.cpp:850
namespace f4m_1422fbd00 {
// src: PC_PDB_2019 0x1422fbd00

namespace Scaleform {
namespace GFx {

struct StreamContext
{
    const unsigned char* pData;
    unsigned __int64     DataSize;
    unsigned __int64     CurByteIndex;
    unsigned int         CurBitIndex;
    unsigned int ReadUInt(unsigned int bitcount);
};

} // namespace GFx
} // namespace Scaleform

extern const unsigned char bytesInBits[];

unsigned int Scaleform::GFx::StreamContext::ReadUInt(unsigned int bitcount)
{
    unsigned v;
    unsigned mask = ((1 << (8 - CurBitIndex)) - 1);
    unsigned rshift;
    unsigned lastBitIndex = CurBitIndex + bitcount;
    switch (bytesInBits[bitcount])
    {
    case 0: return 0;
    case 1: // 1 octet 1..8 bits
        if (lastBitIndex <= 8) // whole value fits in 1 bytes
        {
            v = pData[CurByteIndex] & mask;
            rshift = (8 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 2 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 8) |
                 unsigned(pData[CurByteIndex + 1]);
            ++CurByteIndex;
            rshift = (16 - lastBitIndex);
        }
        break;
    case 2: // 2 octets 9..16 bits
        if (lastBitIndex <= 16) // whole value fits in 2 bytes
        {
            v = ((unsigned(pData[CurByteIndex]) & mask) << 8) | unsigned(pData[CurByteIndex + 1]);
            ++CurByteIndex;
            rshift = (16 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 3 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 16) |
                (unsigned(pData[CurByteIndex + 1]) << 8) |
                 unsigned(pData[CurByteIndex + 2]);
            CurByteIndex += 2;
            rshift = (24 - lastBitIndex);
        }
        break;
    case 3: // 3 octets 17..24 bits
        if (lastBitIndex <= 24) // whole value fits in 3 bytes
        {
            v = (unsigned(pData[CurByteIndex] & mask) << 16) |
                (unsigned(pData[CurByteIndex + 1]) << 8) |
                 unsigned(pData[CurByteIndex + 2]);
            CurByteIndex += 2;
            rshift = (24 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 4 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 3;
            rshift = (32 - lastBitIndex);
        }
        break;
    case 4: // 4 octets 25..32 bits
        if (lastBitIndex <= 32) // whole value fits in 4 bytes
        {
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 3;
            rshift = (32 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 4 bytes
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 4;

            // need to read 5th byte and take "extraBits" bits from it
            unsigned extraBits = (lastBitIndex - 32);
            v <<= extraBits;
            v |= unsigned(pData[CurByteIndex]) >> (8 - extraBits);

            // value is already shifted correctly.
            // just modify CurBitIndex and return
            CurBitIndex = extraBits;
            return v;
        }
        break;
    default: v = 0; rshift = 0; // only up to 32-bits values supported
    }
    if (rshift)
    {
        v >>= rshift;
        CurBitIndex = 8 - rshift;
    }
    else
    {
        ++CurByteIndex;
        CurBitIndex = 0;
    }
    return v;
}
}   // namespace f4m_1422fbd00
