#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>


// 1.10.163: 0x1425ae430
namespace f4m_1425ae430 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Arg1* FUN_1425ae430(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apArg1->u0 = auiArg0;
	apArg1->u8 = auiArg2;
	return apArg1;
}
}   // namespace f4m_1425ae430

// 1.10.163: 0x1425ae640
namespace f4m_1425ae640 {
struct BitsetOwner;

struct FlagBitset : std::bitset<20> {
    std::bitset<20>::reference FUN_1425ae430(size_t aPos);
};

extern void FUN_1425ae7c0(BitsetOwner* apOwner, int aIndex);

struct BitsetOwner {
    uint64_t unk00;
    uint64_t unk08;
    FlagBitset m_bits;
    std::bitset<20> m_savedBits;

    BitsetOwner* FUN_1425ae640(int aIndex, bool abValue);
};

BitsetOwner* BitsetOwner::FUN_1425ae640(int aIndex, bool abValue) {
    m_bits.set(static_cast<size_t>(aIndex), abValue);
    m_savedBits.reset();
    m_savedBits = m_bits;
    for (size_t i = 0; i < 20; ++i) {
        if (m_bits.FUN_1425ae430(i)) {
            FUN_1425ae7c0(this, static_cast<int>(i));
        }
    }
    return this;
}
}   // namespace f4m_1425ae640

// 1.10.163: 0x1425ae720
namespace f4m_1425ae720 {
extern uint64_t DAT_1465a31d8;
extern uint32_t DAT_1465a31e4;

// Element types whose default constructor copies a global default value.
struct Element8_1425ae720
{
    uint64_t uiValue;
    Element8_1425ae720() : uiValue(DAT_1465a31d8) {}
};

struct Element4_1425ae720
{
    uint32_t uiValue;
    Element4_1425ae720() : uiValue(DAT_1465a31e4) {}
};

// Fixed-capacity array: a size followed by inline storage for N elements.
template <class T, size_t N>
struct FixedArray_1425ae720
{
    size_t uiSize;
    T data[N];

    // Grows by default-constructing the new elements (only up to the capacity), or shrinks by lowering the size.
    void Resize(size_t auiNewSize)
    {
        if (auiNewSize > uiSize)
        {
            if (auiNewSize <= N)
            {
                for (size_t i = uiSize; i < auiNewSize; ++i)
                    new (&data[i]) T;
                uiSize = auiNewSize;
            }
        }
        else
        {
            uiSize = auiNewSize;
        }
    }
};

struct Table_1425ae720
{
    uint8_t unk00[0x30];
    uint32_t uiCount;                                     // 30
    FixedArray_1425ae720<Element8_1425ae720, 32> kArray8; // 38
    FixedArray_1425ae720<Element4_1425ae720, 32> kArray4; // 140

    void ResizeArraysToCount();
};

// src: reasoned name (resizes both fixed arrays to the shared count at +0x30)
void Table_1425ae720::ResizeArraysToCount()
{
    kArray8.Resize(uiCount);
    kArray4.Resize(uiCount);
}
}   // namespace f4m_1425ae720

// 1.10.163: 0x1425ae7c0
namespace f4m_1425ae7c0 {
std::bitset<20> FUN_1425e6b60();

// stand-in for the std::bitset<20> whose operator[] was not inlined
struct FlagBits : public std::bitset<20> {
    reference FUN_1425ae430(size_t pos);
};

struct Target_1425ae7c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    FlagBits bits;

    void FUN_1425ae7c0(uint32_t index);
};

void Target_1425ae7c0::FUN_1425ae7c0(uint32_t)
{
    std::bitset<20> newBits = FUN_1425e6b60();
    if (newBits.any()) {
        for (size_t i = 0; i < 20; ++i) {
            if (newBits.test(i) && !bits.FUN_1425ae430(i))
                FUN_1425ae7c0((uint32_t)i);
        }
        bits |= newBits;
    }
}
}   // namespace f4m_1425ae7c0
