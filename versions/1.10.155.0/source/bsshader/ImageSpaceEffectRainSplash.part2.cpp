#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14287c7c0
// ImageSpaceEffectRainSplash::~ImageSpaceEffectRainSplash   imagespaceeffectrainsplash.cpp:57
namespace f4m_14287c7d0 {
// src: PC_PDB_2019 0x141b3d920
void NiFree(void* memory);

// src: RTTI (NiTArray<bool, NiTMallocInterface<bool> >)
template <class T> class NiTMallocInterface
{
public:
    static void Deallocate(T* memory) { NiFree(memory); }
};

// src: RTTI
template <class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }

    T GetAt(unsigned short index) const { return m_pBase[index]; }

    void SetAt(unsigned short index, const T& element)
    {
        if (index >= m_usSize)
        {
            m_usSize = index + 1;
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[index] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[index] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[index] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

// src: RTTI (class key)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

// src: RTTI
class ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceEffectParam();
};

class ImageSpaceTexture;

// src: RTTI
class ImageSpaceEffect
{
public:
    // src: PC_PDB_2019 0x1428ce190
    virtual ~ImageSpaceEffect();

    bool m_bIsActive;                                          // src: modding community
    bool m_bParamsChanged;                                     // src: modding community
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;         // src: modding community
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList; // src: modding community
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;          // src: modding community
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: RTTI
class ImageSpaceEffectRainSplash : public ImageSpaceEffect
{
public:
    struct SplashSize;

    // src: PC_PDB_2019 0x14287c7d0
    virtual ~ImageSpaceEffectRainSplash();

    NiTPrimitiveArray<bool> unkB0;
    BSTArray<BSTArray<SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> unkC8;
};

// src: PC_PDB_2019 0x14287c7d0
ImageSpaceEffectRainSplash::~ImageSpaceEffectRainSplash()
{
    if (m_EffectParamList.GetAt(0))
    {
        delete m_EffectParamList.GetAt(0);
        m_EffectParamList.SetAt(0, 0);
    }
    if (m_EffectParamList.GetAt(1))
    {
        delete m_EffectParamList.GetAt(1);
        m_EffectParamList.SetAt(1, 0);
    }
    if (m_EffectParamList.GetAt(2))
    {
        delete m_EffectParamList.GetAt(2);
        m_EffectParamList.SetAt(2, 0);
    }
}
}   // namespace f4m_14287c7d0
