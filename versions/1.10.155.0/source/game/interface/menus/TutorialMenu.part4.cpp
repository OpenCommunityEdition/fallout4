#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412b5250
// TutorialMenu::TutorialMenu   tutorialmenu.cpp:35
namespace f4m_1412b5260 {
struct UI;
struct MovieView;
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    uint64_t payload;
    void* managedValue;
};

struct TutorialMenu
{
    const void* vtable;
    uint32_t referenceCount;
    const void* inputVtable;
    bool inputEnabled;
    MovieValue menuObject;
    MovieView* movie;
    const char* customRendererName;
    void* shaderEffectTarget;
    uint32_t menuFlags;
    uint32_t inputContext;
    uint32_t advanceCount;
    uint8_t depthPriority;
};

extern const void* DAT_142d8c7b8[];
extern const void* DAT_142d8c868[];
extern UI* DAT_1458de410;

void GameMenuBase_ctor(TutorialMenu* menu);
bool BSScaleformManager_LoadMovie(UI* ui, TutorialMenu* menu, MovieView** movie, const char* movieName,
                  const char* rootName, uint32_t scaleMode, float backgroundAlpha);

TutorialMenu* TutorialMenu_ctor(TutorialMenu* menu)
{
    GameMenuBase_ctor(menu);
    menu->vtable = DAT_142d8c7b8;
    menu->inputVtable = DAT_142d8c868;
    menu->menuFlags |= 0x400439;
    if (BSScaleformManager_LoadMovie(DAT_1458de410, menu, &menu->movie, "TutorialMenu", "Menu_mc", 1, 0.0f))
    {
        menu->depthPriority = 15;
    }
    return menu;
}
}   // namespace f4m_1412b5260

// @f4 0x1412b5640
// TutorialMenu::SaveGame   tutorialmenu.cpp:144
namespace f4m_1412b5650 {
// src: PC_PDB_2019 0x1412b5650 (function name, parameter and local names)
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
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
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

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
enum DEFAULT_OBJECT
{
};

// TutorialMenu::TutorialsShownA (src: PDB 1.10.155), the menu's static list of the tutorials already shown, not named
// in the shared map
extern BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> TutorialMenu_TutorialsShownA;

// src: PDB 1.10.155 (SaveGame, a static member)
class TutorialMenu
{
public:
    static void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Saves the number of tutorials already shown, then each of them. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void TutorialMenu::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    unsigned int uipage = 0;
    unsigned int uiNumTutorialsShown = TutorialMenu_TutorialsShownA.GetSize();
    apSaveGameBuffer->SaveData(&uiNumTutorialsShown, sizeof(uiNumTutorialsShown), 0);
    for (unsigned int i = 0; i < uiNumTutorialsShown; ++i)
    {
        uipage = TutorialMenu_TutorialsShownA[i];
        apSaveGameBuffer->SaveData(&uipage, sizeof(uipage), 0);
    }
}
}   // namespace f4m_1412b5650

// @f4 0x1412b5850
// TutorialMenu::Revert   tutorialmenu.cpp:174
namespace f4m_1412b5860 {
extern "C" {
    void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
}

extern "C" {
    extern BSTArrayHeapAllocator TutorialMenu_TutorialsShownA;
    extern uint32_t DAT_145adc508;
}

void TutorialMenu_Revert()
{
    if (TutorialMenu_TutorialsShownA.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&TutorialMenu_TutorialsShownA);
        DAT_145adc508 = 0;
    }
}
}   // namespace f4m_1412b5860

// @f4 0x142acf3c0
// `dynamic initializer for 'TutorialMenu::TutorialsShownA''   tutorialmenu.cpp:30
namespace f4m_142acf3d0 {
extern unsigned char TutorialMenu_TutorialsShownA[];
extern unsigned char DAT_145adc508[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_TutorialsShownA();

void init_TutorialsShownA()
{
    BSTArrayHeapAllocator_ctor(TutorialMenu_TutorialsShownA);
    BSTArrayBase_ctor(DAT_145adc508);
    atexit_f(destroy_TutorialsShownA);
}
}   // namespace f4m_142acf3d0

// @f4 0x142acf460
// `dynamic initializer for 'g_TutorialMenuFactory''   tutorialmenu.cpp:26
namespace f4m_142acf470 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_TutorialMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "TutorialMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142acf470

// @f4 0x142bf5690
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf56a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bf56a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf56a0

// @f4 0x142bf5710
// `dynamic atexit destructor for 'TutorialMenu::TutorialsShownA''
namespace f4m_142bf5720 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

extern ArrayStorage TutorialMenu_TutorialsShownA;
extern uint32_t DAT_145adc508;

void BSTArray_DestructItems(ArrayStorage* storage, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void destroy_TutorialsShownA()
{
    if (TutorialMenu_TutorialsShownA.entries)
    {
        BSTArray_DestructItems(&TutorialMenu_TutorialsShownA, 0, DAT_145adc508);
        BSTArrayHeapAllocator_Deallocate(&TutorialMenu_TutorialsShownA);
        DAT_145adc508 = 0;
    }
    BSTArrayBase_dtor(&DAT_145adc508);
    return BSTArrayHeapAllocator_dtor(&TutorialMenu_TutorialsShownA);
}
}   // namespace f4m_142bf5720
