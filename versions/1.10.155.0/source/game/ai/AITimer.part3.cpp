#include "f4_common.h"
#include <float.h>

// @f4 0x140e8f050
// AITimer::SaveGame   aitimer.cpp:21
namespace f4m_140e8f060 {
// src: PC_PDB_2019 0x140e8f060 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0, SaveSimpleData<float> 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// AITimer::fTimer (src: PDB 1.10.155), the timers' shared clock, a static member not named in the shared map
extern float AITimer_fTimer;

// src: PDB 1.10.155 (members, SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    float fStartTime;
    float fTargetTime;
};

// Saves the start time relative to the shared clock (a start time at either float limit is saved as it is), then the
// target time. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void AITimer::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    float foffsetStartTime = fStartTime;
    if (fStartTime < FLT_MAX && fStartTime > -FLT_MAX)
        foffsetStartTime -= AITimer_fTimer;
    apSaveGameBuffer->SaveData(&foffsetStartTime, sizeof(foffsetStartTime), 0);
    apSaveGameBuffer->SaveData(&fTargetTime, sizeof(fTargetTime), 0);
}
}   // namespace f4m_140e8f060
