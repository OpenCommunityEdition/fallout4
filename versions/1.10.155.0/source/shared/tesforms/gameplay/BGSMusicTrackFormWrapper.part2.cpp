#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1404baf20
// ConcreteFormFactory<BGSMusicTrackFormWrapper,120>::Create   tesform.h:210
namespace f4m_1404baf30 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESForm
{
public:
    TESForm();
    virtual ~TESForm();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSIMusicTrack
{
public:
    BSIMusicTrack() : uiUnk08(0) {}
    virtual ~BSIMusicTrack();
    unsigned int uiUnk08;
};

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    BGSMusicTrackFormWrapper() : pTrack(0) { cFormType = 0x78; }
    virtual ~BGSMusicTrackFormWrapper();
    BSIMusicTrack* pTrack;
};

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual TESForm* Create() = 0;
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual TESForm* Create();
};

template <class T, int FORM_TYPE>
TESForm* ConcreteFormFactory<T, FORM_TYPE>::Create()
{
    return new T();
}

// src: PC_PDB_2019 0x1404baf30
template class ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>;
}   // namespace f4m_1404baf30
