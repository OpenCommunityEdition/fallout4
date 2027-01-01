#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include <string.h>
#include <new>

// @f4 0x1417c55f0
// hkOArchive::hkOArchive   hkoarchive.cpp:18
namespace f4m_1417c5600 {
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* sw, hkBool bs);

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x1417c5600
hkOArchive::hkOArchive(hkStreamWriter* sw, hkBool bs) : m_writer(sw), m_byteSwap(bs)
{
}
}   // namespace f4m_1417c5600

// @f4 0x1417c57d0
// hkOArchive::hkOArchive   hkoarchive.cpp:35
namespace f4m_1417c57e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc75a8[];
void* hkArrayStreamWriter_ctor(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*, unsigned char);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkOArchive_ctor(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc75a8;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = apArg3;
    Object2* result = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2, apArg3));
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkArrayStreamWriter_ctor(result2, apArg2, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_1417c57e0

// @f4 0x1417c5c10
// hkOArchive::writeArrayFloat32   hkoarchive.cpp:147
namespace f4m_1417c5c20 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    long m_refAndSize;
};

class hkStreamWriter;

class hkOArchive : public hkReferencedObject
{
public:
    void hkOArchive_writeFloat32(float f);
    void writeArrayFloat32(const double* array, int nelem);
    hkStreamWriter* m_writer;   // 0x10
    char m_byteSwap;            // 0x18
};

// src: PC_PDB_2019 0x1417c5c20
void hkOArchive::writeArrayFloat32(const double* array, int nelem)
{
    for (int i = 0; i < nelem; i++)
        hkOArchive_writeFloat32((float)array[i]);
}
}   // namespace f4m_1417c5c20

// @f4 0x1417c5c90
// hkOArchive::writeArrayGeneric   hkoarchive.cpp:172
namespace f4m_1417c5ca0 {
class hkOArchive : public hkReferencedObject
{
public:
    void writeArrayGeneric(const void* ptr, int elemSize, int arraySize);
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// Byte copy with an int count; the game calls it at this address, which the symbol map does not tie to hkString::memCpy.
void hkString_memCpy(void* dst, const void* src, int nbytes);

// src: PC_PDB_2019 0x1417c5ca0
void hkOArchive::writeArrayGeneric(const void* ptr, int elemSize, int arraySize)
{
    if (!m_byteSwap)
    {
        m_writer->write(ptr, elemSize * arraySize);
    }
    else
    {
        hkUint8 buf[512]; // Scratch buffer for byte-swapped output.
        const hkUint8* source = static_cast<const hkUint8*>(ptr);
        int remaining = elemSize * arraySize;
        const int capacity = sizeof(buf);
        int bytes = capacity;
        int elements = bytes / elemSize;
        const int tail = remaining % capacity;
        const int tailElements = tail / elemSize;

        while (remaining > 0)
        {
            if (remaining < capacity)
            {
                bytes = tail;
                elements = tailElements;
            }

            hkString_memCpy(buf, source, bytes);
            switch (elemSize)
            {
            case 2:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[1]);
                    element += 2;
                }
                break;
            }
            case 4:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[3]);
                    std::swap(element[1], element[2]);
                    element += 4;
                }
                break;
            }
            case 8:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[7]);
                    std::swap(element[1], element[6]);
                    std::swap(element[2], element[5]);
                    std::swap(element[3], element[4]);
                    element += 8;
                }
                break;
            }
            }
            m_writer->write(buf, bytes);
            source += bytes;
            remaining -= bytes;
        }
    }
}
}   // namespace f4m_1417c5ca0
