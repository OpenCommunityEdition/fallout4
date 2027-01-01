#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <string.h>
#include "BSHandleRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x1401ee160
// Workshop::ScrapAll   workshop.cpp:15401
namespace f4m_1401ee170 {
class TESObjectCELL;
class TESWorldSpace;
class PlayerCharacter;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        const unsigned long remaining = static_cast<unsigned long>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

extern unsigned int BSUntypedPointerHandle_hNull;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_hNull) {}

    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Vf008(); virtual void Vf010(); virtual void Vf018();
    virtual void Vf020(); virtual void Vf028(); virtual void Vf030(); virtual void Vf038();
    virtual void Vf040(); virtual void Vf048(); virtual void Vf050(); virtual void Vf058();
    virtual void Vf060(); virtual void Vf068(); virtual void Vf070(); virtual void Vf078();
    virtual void Vf080(); virtual void Vf088(); virtual void Vf090(); virtual void Vf098();
    virtual void Vf0a0(); virtual void Vf0a8(); virtual void Vf0b0(); virtual void Vf0b8();
    virtual void Vf0c0(); virtual void Vf0c8(); virtual void Vf0d0(); virtual void Vf0d8();
    virtual void Vf0e0(); virtual void Vf0e8(); virtual void Vf0f0(); virtual void Vf0f8();
    virtual void Vf100(); virtual void Vf108(); virtual void Vf110(); virtual void Vf118();
    virtual void Vf120(); virtual void Vf128(); virtual void Vf130(); virtual void Vf138();
    virtual void Vf140(); virtual void Vf148(); virtual void Vf150(); virtual void Vf158();
    virtual void Vf160(); virtual void Vf168(); virtual void Vf170(); virtual void Vf178();
    virtual void Vf180(); virtual void Vf188(); virtual void Vf190(); virtual void Vf198();
    virtual void Vf1a0(); virtual void Vf1a8(); virtual void Vf1b0(); virtual void Vf1b8();
    virtual void Vf1c0(); virtual void Vf1c8(); virtual void Vf1d0(); virtual void Vf1d8();
    virtual void Vf1e0(); virtual void Vf1e8(); virtual void Vf1f0(); virtual void Vf1f8();
    virtual void Vf200(); virtual void Vf208(); virtual void Vf210(); virtual void Vf218();
    virtual void Vf220(); virtual void Vf228(); virtual void Vf230(); virtual void Vf238();
    virtual void Vf240(); virtual void Vf248(); virtual void Vf250(); virtual void Vf258();
    virtual void Vf260(); virtual void Vf268(); virtual void Vf270(); virtual void Vf278();
    virtual void Vf280(); virtual void Vf288(); virtual void Vf290(); virtual void Vf298();
    virtual void Vf2a0(); virtual void Vf2a8(); virtual void Vf2b0(); virtual void Vf2b8();
    virtual void Vf2c0(); virtual void Vf2c8(); virtual void Vf2d0(); virtual void Vf2d8();
    virtual void Vf2e0(); virtual void Vf2e8(); virtual void Vf2f0(); virtual void Vf2f8();
    virtual void Vf300(); virtual void Vf308(); virtual void Vf310(); virtual void Vf318();
    virtual void Vf320(); virtual void Vf328(); virtual void Vf330(); virtual void Vf338();
    virtual void Vf340(); virtual void Vf348(); virtual void Vf350(); virtual void Vf358();
    virtual void Vf360(); virtual void Vf368(); virtual void Vf370(); virtual void Vf378();
    virtual void Vf380(); virtual void Vf388(); virtual void Vf390(); virtual void Vf398();
    virtual void Vf3a0(); virtual void Vf3a8(); virtual void Vf3b0(); virtual void Vf3b8();
    virtual void Vf3c0(); virtual void Vf3c8(); virtual void Vf3d0(); virtual void Vf3d8();
    virtual void Vf3e0(); virtual void Vf3e8(); virtual void Vf3f0(); virtual void Vf3f8();
    virtual void Vf400(); virtual void Vf408(); virtual void Vf410(); virtual void Vf418();
    virtual void Vf420(); virtual void Vf428(); virtual void Vf430(); virtual void Vf438();
    virtual void Vf440(); virtual void Vf448(); virtual void Vf450(); virtual void Vf458();
    virtual void Vf460(); virtual void Vf468(); virtual void Vf470(); virtual void Vf478();
    virtual void Vf480(); virtual void Vf488(); virtual void Vf490(); virtual void Vf498();
    virtual void Vf4a0(); virtual void Vf4a8(); virtual void Vf4b0(); virtual void Vf4b8();
    virtual void Vf4c0(); virtual void Vf4c8(); virtual void Vf4d0(); virtual void Vf4d8();
    virtual void Vf4e0(); virtual void Vf4e8(); virtual void Vf4f0(); virtual void Vf4f8();
    virtual void Vf500(); virtual void Vf508(); virtual void Vf510(); virtual void Vf518();
    virtual void Vf520(); virtual void Vf528(); virtual void Vf530(); virtual void Vf538();
    virtual void Vf540(); virtual void Vf548(); virtual void Vf550(); virtual void Vf558();
    virtual void Vf560(); virtual void Vf568(); virtual void Vf570(); virtual void Vf578();
    virtual void Vf580(); virtual void Vf588(); virtual void Vf590(); virtual void Vf598();
    virtual void Vf5a0(); virtual void Vf5a8(); virtual void Vf5b0(); virtual void Vf5b8();
    virtual void Vf5c0(); virtual void Vf5c8(); virtual void Vf5d0(); virtual void Vf5d8();
    virtual void Vf5e0(); virtual void Vf5e8(); virtual void Vf5f0(); virtual void Vf5f8();
    virtual void Vf600(); virtual void Vf608(); virtual void Vf610(); virtual void Vf618();
    virtual void Vf620(); virtual void Vf628(); virtual void Vf630(); virtual void Vf638();
    virtual void Vf640(); virtual void Vf648(); virtual void Vf650(); virtual void Vf658();
    virtual void Vf660(); virtual void Vf668(); virtual void Vf670(); virtual void Vf678();
    virtual void Vf680(); virtual void Vf688(); virtual void Vf690(); virtual void Vf698();
    virtual void Vf6a0(); virtual void Vf6a8(); virtual void Vf6b0(); virtual void Vf6b8();
    virtual void Vf6c0(); virtual void Vf6c8(); virtual void Vf6d0(); virtual void Vf6d8();
    virtual void Vf6e0(); virtual void Vf6e8(); virtual void Vf6f0(); virtual void Vf6f8();
    virtual void Vf700(); virtual void Vf708(); virtual void Vf710(); virtual void Vf718();
    virtual void Vf720(); virtual void Vf728(); virtual void Vf730();
    virtual void GetEyeVector(NiPoint3& arOrigin, NiPoint3& arDirection, bool abIncludeCamOffset) const;

    bool IsActivationBlocked() const;
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESWorldSpace* GetWorldspace();

    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x8];
    float fAngleZ;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    static bool IsGodMode();
};

class TESObjectCELL
{
public:
    template <class F> int ForEachReference(F& arFunctor) const;

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiDimension;
};

class TES
{
public:
    TESObjectCELL* GetSkyCell() const;

    uint8_t unk00[0x18];
    GridCellArray* pGridCells;
    uint8_t unk20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

namespace Workshop
{
    struct ScrapContext
    {
        NiPoint3 kOrigin;
        NiPoint3 kDirection;
        float fAngle;
        TESObjectCELL* pCell;
        TESWorldSpace* pWorldSpace;
    };

    struct ScrapFunctor
    {
        NiPointer<TESObjectREFR>* pspworkshop;
        ScrapContext* pcontext;
        unsigned int* parScrapped;
        unsigned int* parStored;
    };

    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
    void ScrapAll(unsigned int& arScrapped, unsigned int& arStored);
}

extern bool Workshop_bEnabled;
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern PlayerCharacter* pPlayer_f;
extern TES* tes_f;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float NiPoint3_UNIT_Y;
extern float DAT_1438487b4;
extern float DAT_1438487b8;

bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arResult);
int TESObjectCELL_ForEachReference(TESObjectCELL* apCell, Workshop::ScrapFunctor& arFunctor);

void Workshop::ScrapAll(unsigned int& arScrapped, unsigned int& arStored)
{
    arScrapped = 0;
    arStored = 0;
    bool bworkshopMode = Workshop_bEnabled;
    if (!bworkshopMode)
    {
        TESObjectREFR* pworkshop = FindNearestValidWorkshop(*pPlayer_f);
        if (pworkshop)
        {
            if (!Workshop_bEnabled && pworkshop->IsActivationBlocked())
                PlayerCharacter::IsGodMode();
            Workshop_hCurrentWorkshop = pworkshop->GetHandle();
        }
    }
    PlayerCharacter* pplayer = pPlayer_f;
    ScrapContext context;
    context.kOrigin.x = NiPoint3_ZERO;
    context.kOrigin.y = DAT_145c08da4;
    context.kOrigin.z = DAT_145c08da8;
    context.kDirection.x = NiPoint3_UNIT_Y;
    context.kDirection.y = DAT_1438487b4;
    context.kDirection.z = DAT_1438487b8;
    context.fAngle = pplayer->fAngleZ;
    context.pCell = pplayer->pParentCell;
    context.pWorldSpace = pplayer->GetWorldspace();
    pplayer->GetEyeVector(context.kOrigin, context.kDirection, false);
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    TES* ptes = tes_f;
    TESObjectCELL* pinterior = ptes->pInteriorCell;
    ScrapFunctor functor;
    functor.parScrapped = &arScrapped;
    functor.pspworkshop = &spworkshop;
    functor.parStored = &arStored;
    functor.pcontext = &context;
    if (pinterior)
    {
        TESObjectCELL_ForEachReference(pinterior, functor);
    }
    else
    {
        GridCellArray* pgrid = ptes->pGridCells;
        int iresult = 1;
        for (uint32_t x = 0; x < pgrid->uiDimension && iresult == 1; ++x)
        {
            for (uint32_t y = 0; y < pgrid->uiDimension && iresult == 1; ++y)
            {
                TESObjectCELL* pcell = pgrid->Get(x, y)->pCell;
                if (pcell && pcell->cCellState == 8)
                    iresult = TESObjectCELL_ForEachReference(pcell, functor);
            }
        }
        if (iresult == 1)
        {
            TESObjectCELL* psky = ptes->GetSkyCell();
            if (psky && psky->cCellState == 8)
                TESObjectCELL_ForEachReference(psky, functor);
        }
    }
    if (!bworkshopMode)
        Workshop_hCurrentWorkshop = BSPointerHandle<TESObjectREFR>();
}
}   // namespace f4m_1401ee170

// @f4 0x1401ee3d0
// Workshop::GetLoadedCounts   workshop.cpp:15350
namespace f4m_1401ee3e0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    bool IsNull() const { return uiHandle == 0; }
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pkObject = arPointer.m_pObject;
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;  // a zero point
extern const NiPoint3 NiPoint3_UNIT_Y;  // a zero angle

class TESWorldSpace;
class TESObjectCELL;

// The position the player's query is built from.  Reasoned layout.
struct PositionQuery_1401ee3e0 {
    PositionQuery_1401ee3e0(const NiPoint3& arPos, const NiPoint3& arAngle) : kPos(arPos), kAngle(arAngle) {}

    NiPoint3 kPos;           // 00
    NiPoint3 kAngle;         // 0C
    float fRadius;           // 18
    TESObjectCELL* pCell;    // 20
    TESWorldSpace* pWorld;   // 28
};

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual slot.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void Virtual078();
    virtual void Virtual079();
    virtual void Virtual080();
    virtual void Virtual081();
    virtual void Virtual082();
    virtual void Virtual083();
    virtual void Virtual084();
    virtual void Virtual085();
    virtual void Virtual086();
    virtual void Virtual087();
    virtual void Virtual088();
    virtual void Virtual089();
    virtual void Virtual090();
    virtual void Virtual091();
    virtual void Virtual092();
    virtual void Virtual093();
    virtual void Virtual094();
    virtual void Virtual095();
    virtual void Virtual096();
    virtual void Virtual097();
    virtual void Virtual098();
    virtual void Virtual099();
    virtual void Virtual100();
    virtual void Virtual101();
    virtual void Virtual102();
    virtual void Virtual103();
    virtual void Virtual104();
    virtual void Virtual105();
    virtual void Virtual106();
    virtual void Virtual107();
    virtual void Virtual108();
    virtual void Virtual109();
    virtual void Virtual110();
    virtual void Virtual111();
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void Virtual114();
    virtual void Virtual115();
    virtual void Virtual116();
    virtual void Virtual117();
    virtual void Virtual118();
    virtual void Virtual119();
    virtual void Virtual120();
    virtual void Virtual121();
    virtual void Virtual122();
    virtual void Virtual123();
    virtual void Virtual124();
    virtual void Virtual125();
    virtual void Virtual126();
    virtual void Virtual127();
    virtual void Virtual128();
    virtual void Virtual129();
    virtual void Virtual130();
    virtual void Virtual131();
    virtual void Virtual132();
    virtual void Virtual133();
    virtual void Virtual134();
    virtual void Virtual135();
    virtual void Virtual136();
    virtual void Virtual137();
    virtual void Virtual138();
    virtual void Virtual139();
    virtual void Virtual140();
    virtual void Virtual141();
    virtual void Virtual142();
    virtual void Virtual143();
    virtual void Virtual144();
    virtual void Virtual145();
    virtual void Virtual146();
    virtual void Virtual147();
    virtual void Virtual148();
    virtual void Virtual149();
    virtual void Virtual150();
    virtual void Virtual151();
    virtual void Virtual152();
    virtual void Virtual153();
    virtual void Virtual154();
    virtual void Virtual155();
    virtual void Virtual156();
    virtual void Virtual157();
    virtual void Virtual158();
    virtual void Virtual159();
    virtual void Virtual160();
    virtual void Virtual161();
    virtual void Virtual162();
    virtual void Virtual163();
    virtual void Virtual164();
    virtual void Virtual165();
    virtual void Virtual166();
    virtual void Virtual167();
    virtual void Virtual168();
    virtual void Virtual169();
    virtual void Virtual170();
    virtual void Virtual171();
    virtual void Virtual172();
    virtual void Virtual173();
    virtual void Virtual174();
    virtual void Virtual175();
    virtual void Virtual176();
    virtual void Virtual177();
    virtual void Virtual178();
    virtual void Virtual179();
    virtual void Virtual180();
    virtual void Virtual181();
    virtual void Virtual182();
    virtual void Virtual183();
    virtual void Virtual184();
    virtual void Virtual185();
    virtual void Virtual186();
    virtual void Virtual187();
    virtual void Virtual188();
    virtual void Virtual189();
    virtual void Virtual190();
    virtual void Virtual191();
    virtual void Virtual192();
    virtual void Virtual193();
    virtual void Virtual194();
    virtual void Virtual195();
    virtual void Virtual196();
    virtual void Virtual197();
    virtual void Virtual198();
    virtual void Virtual199();
    virtual void Virtual200();
    virtual void Virtual201();
    virtual void Virtual202();
    virtual void Virtual203();
    virtual void Virtual204();
    virtual void Virtual205();
    virtual void Virtual206();
    virtual void Virtual207();
    virtual void Virtual208();
    virtual void Virtual209();
    virtual void Virtual210();
    virtual void Virtual211();
    virtual void Virtual212();
    virtual void Virtual213();
    virtual void Virtual214();
    virtual void Virtual215();
    virtual void Virtual216();
    virtual void Virtual217();
    virtual void Virtual218();
    virtual void Virtual219();
    virtual void Virtual220();
    virtual void Virtual221();
    virtual void Virtual222();
    virtual void Virtual223();
    virtual void Virtual224();
    virtual void Virtual225();
    virtual void Virtual226();
    virtual void Virtual227();
    virtual void Virtual228();
    virtual void Virtual229();
    virtual void Virtual230();
    virtual void QueryPosition(struct PositionQuery_1401ee3e0& arQuery, NiPoint3* apAngle, void* apUnused);

    void IncRefCount() { kHandleRef.IncRefCount(); }
    void DecRefCount() { kHandleRef.DecRefCount(); }

    ObjectRefHandle GetHandle();
    bool IsActivationBlocked() const;
    TESWorldSpace* GetWorldspace();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;  // 20
    uint8_t unk30[0xB8 - 0x30];
    TESObjectCELL* pParentCell;    // B8
    uint8_t unkC0[0xC8 - 0xC0];
    float fRadius;                 // C8
};

// src: PC_PDB_2019 (class and member names)
class PlayerCharacter : public TESObjectREFR {
public:
    static bool IsGodMode();
};

extern PlayerCharacter* pPlayer_f;   // the player
extern bool Workshop_bEnabled;               // workshop mode forced off
extern ObjectRefHandle Workshop_hCurrentWorkshop;    // the current workshop
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;  // the invalid handle
extern void* Main_pObjectLOD;              // the manager the loaded workshop items are walked through

class HandleManager;

// src: PC_PDB_2019 (class and member names)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

// Adds up the draw calls and triangles of a workshop's loaded items.  Reasoned.
struct LoadedCountsFunctor_1401ee3e0 {
    NiPointer<TESObjectREFR>* pspWorkshop;
    unsigned int* puiDrawCount;
    unsigned int* puiTriangleCount;
};

// Walks the loaded items with a functor (unnamed in the shared symbol map)
void BSVisit_TraverseScenegraphNodes(void* apManager, LoadedCountsFunctor_1401ee3e0& arFunctor);

namespace Workshop {
    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
    void GetLoadedCounts(unsigned int& arDrawCount, unsigned int& arTriangleCount);
}

// src: PC_PDB_2019 0x1401ee3e0
void Workshop::GetLoadedCounts(unsigned int& arDrawCount, unsigned int& arTriangleCount)
{
    arDrawCount = 0;
    arTriangleCount = 0;
    const bool bForcedOff = Workshop_bEnabled;
    if (!bForcedOff) {
        TESObjectREFR* pWorkshop = FindNearestValidWorkshop(*pPlayer_f);
        if (pWorkshop) {
            const bool bBlocked = !Workshop_bEnabled && pWorkshop->IsActivationBlocked() && !PlayerCharacter::IsGodMode();
            (void)bBlocked;
            Workshop_hCurrentWorkshop = pWorkshop->GetHandle();
        }
    }
    PlayerCharacter* pPlayer = pPlayer_f;
    PositionQuery_1401ee3e0 kQuery(NiPoint3_ZERO, NiPoint3_UNIT_Y);
    kQuery.fRadius = pPlayer->fRadius;
    kQuery.pCell = pPlayer->pParentCell;
    kQuery.pWorld = pPlayer->GetWorldspace();
    pPlayer->QueryPosition(kQuery, &kQuery.kAngle, nullptr);
    NiPointer<TESObjectREFR> spWorkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spWorkshop);
    if (spWorkshop) {
        LoadedCountsFunctor_1401ee3e0 kFunctor = {&spWorkshop, &arDrawCount, &arTriangleCount};
        BSVisit_TraverseScenegraphNodes(Main_pObjectLOD, kFunctor);
    }
    if (!bForcedOff) {
        Workshop_hCurrentWorkshop = BSUntypedPointerHandle_hNull;
    }
}
}   // namespace f4m_1401ee3e0

// @f4 0x1401ee590
// Workshop::GetAssignmentCategoryForActor   workshop.cpp:11573
namespace f4m_1401ee5a0 {
class BGSKeyword;
class ActorValueInfo;
class TESBoundObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

class BSHandleRefObject : public NiRefObject {
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
    virtual float GetValue(const ActorValueInfo& arInfo) const;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;

    BSExtraData* pHead;
    BSExtraData** pTail;
    uint8_t aPresence[8];
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abIncludeLinked) const;
    BSExtraData* GetByType(uint8_t acType) const {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

extern ActorValueInfo* DAT_1458e0598;
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {
    enum AssignmentCategory : uint8_t {
        kAssignmentNone = 0,
        kAssignmentArtillery = 3
    };

    struct AssignmentCategoryFinder {
        TESObjectREFR* pActor;
        AssignmentCategory* pCategory;
    };

    AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR& arActor);
}

class WorkshopExtraData : public BSExtraData {
public:
    BSTArray<void*> kWorkshopData;
};

extern "C" void BSTArray_ForEach(BSTArray<void*>* apArray, Workshop::AssignmentCategoryFinder* apFinder);

// src: PC_PDB_2019 0x1401ee5a0
Workshop::AssignmentCategory Workshop::GetAssignmentCategoryForActor(TESObjectREFR& arActor)
{
    AssignmentCategory category = kAssignmentNone;
    if (DAT_1458e0598 && arActor.GetValue(*DAT_1458e0598) > 0.0f) {
        category = kAssignmentArtillery;
    } else if (TESObjectREFR* pLinkedRef = arActor.spExtraList->GetLinkedRef(DAT_1458dff40, true)) {
        if (WorkshopExtraData* pWorkshopExtra = static_cast<WorkshopExtraData*>(pLinkedRef->spExtraList->GetByType(0x51))) {
            AssignmentCategoryFinder finder = { &arActor, &category };
            BSTArray_ForEach(&pWorkshopExtra->kWorkshopData, &finder);
        }
    }
    return category;
}
}   // namespace f4m_1401ee5a0

// @f4 0x1401eeaa0
// Workshop::GetPowerRating   workshop.cpp:14254
namespace f4m_1401eeab0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned char m_pad_0000[8];
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& rLock) { rLock.LockForRead(); }
    static void Unlock(T& rLock) { rLock.UnlockRead(); }
};

class BSExtraData
{
public:
    unsigned char m_pad_0000[0x50];                         // +0x00
    int m_iValue;                                           // +0x50
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;

    unsigned char m_pad_0000[24];
};

class ExtraDataList
{
public:
    unsigned char m_pad_0000[8];                            // +0x00
    BaseExtraList m_extraList;                              // +0x08
    BSReadWriteLock Lock;                                   // +0x20
};

class TESObjectREFR
{
public:
    unsigned char m_pad_0000[0x100];                        // +0x000
    ExtraDataList* spExtraList;                             // +0x100
};

class Workshop
{
public:
    static int GetPowerRating(TESObjectREFR const& arWorkshop);
};

// src: PC_PDB_2019 0x1401eeab0
int Workshop::GetPowerRating(TESObjectREFR const& arWorkshop)
{
    ExtraDataList* pExtraList = arWorkshop.spExtraList;
    BSExtraData* pExtra = 0;

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pExtraList->Lock);

        pExtra = pExtraList->m_extraList.GetExtraData(0xBF);
    }

    return pExtra ? pExtra->m_iValue : 0;
}
}   // namespace f4m_1401eeab0

// @f4 0x1401eef70
// Workshop::UpdateItemPositions   workshop.cpp:325
namespace f4m_1401eef80 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* beforeUpdate3DPosition[80];
        void (*Update3DPosition)(TESObjectREFR*, bool);
    };
    void Update3DPosition(bool abWarp) { (*reinterpret_cast<Methods**>(this))->Update3DPosition(this, abWarp); }
};

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        T* p;
        Iterator(T* v) : p(v) {}
        T& operator*() const { return *p; }
        bool operator!=(const Iterator& v) const { return p != v.p; }
        void operator++() { ++p; }
    };
    Iterator begin() { return !size ? 0 : static_cast<T*>(this->data); }
    Iterator end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class TaskQueueInterface {
public:
    void QueueUpdate3D(TESObjectREFR* apRef, unsigned int aiFlags);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionItemsA;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionAndMakeStaticItemsA;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace Workshop {
void UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr);
void MakeReferenceStatic(TESObjectREFR& arRef);

// src: PC_PDB_2019 0x1401eef80
void UpdateItemPositions()
{
    for (auto& handle : Workshop_UpdatePositionItemsA) {
        NiPointer<TESObjectREFR> spitem;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
        if (spitem) {
            spitem->Update3DPosition(true);
            UpdateAttachRefChildrenTransform(spitem);
            TaskQueueInterface_pInstance->QueueUpdate3D(spitem, 0);
        }
    }
    Workshop_UpdatePositionItemsA.Clear();
    for (auto& handle : Workshop_UpdatePositionAndMakeStaticItemsA) {
        NiPointer<TESObjectREFR> spitem;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
        if (spitem) {
            spitem->Update3DPosition(true);
            UpdateAttachRefChildrenTransform(spitem);
            MakeReferenceStatic(*spitem);
        }
    }
    Workshop_UpdatePositionAndMakeStaticItemsA.Clear();
}
} // namespace Workshop
}   // namespace f4m_1401eef80

// @f4 0x1401f2d10
// Workshop::CopyLinkedContainerContents   workshop.cpp:15172
namespace f4m_1401f2d20 {
class BGSKeyword;
class ExtraDataList;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class TESObjectREFR;

class ObjectRefHandle {
public:
    ObjectRefHandle() : uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

struct OBJ_REFR {
    float fAngle[3];          // 00
    float fLocation[3];       // 0c
    void* pPad18;             // 18
    TESForm* pObjectReference;  // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle TESObjectREFR_GetHandle();              // GetHandle
    TESObjectREFR* TESObjectREFR_GetLinkedRef(BGSKeyword* apKeyword);  // GetLinkedRef

    char unk30[0xc0 - 0x30];
    OBJ_REFR data;                 // c0
    char unkE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;    // 100
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);  // GetSmartPointer

struct CopyLinkedContainerFunctor {
    NiPointer<TESObjectREFR>* pContainer;
};

class ExtraDataList {
public:
    void ExtraDataList_ForEachLinkedRefChild(const CopyLinkedContainerFunctor& arFunctor, BGSKeyword* apKeyword);  // ForEachLinkedRefChild
};

extern BGSKeyword* DAT_1458dffe8;
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {
void CopyLinkedContainerContents(TESObjectREFR& arRefr);
}

// src: PC_PDB_2019 0x1401f2d20
void Workshop::CopyLinkedContainerContents(TESObjectREFR& arRefr)
{
    NiPointer<TESObjectREFR> spcont;
    if (arRefr.data.pObjectReference->cFormType == 0x1f)
        BSPointerHandleManagerInterface_GetSmartPointer_2(arRefr.TESObjectREFR_GetHandle(), spcont);
    else
        spcont = arRefr.TESObjectREFR_GetLinkedRef(DAT_1458dffe8);

    CopyLinkedContainerFunctor functor = { &spcont };
    arRefr.spExtraList->ExtraDataList_ForEachLinkedRefChild(functor, DAT_1458dff40);
}
}   // namespace f4m_1401f2d20

// @f4 0x1401f2f50
// Workshop::IsPowered   workshop.cpp:16478
namespace f4m_1401f2f60 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj1f2f60 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* DAT_1458dff40;
extern Obj1f2f60* ExtraDataList_GetLinkedRef(Inner100* inner, void* key, uint8_t flag);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern bool Workshop_ExtraData_IsPowered(void* e, Obj1f2f60* self);

// src: PC_PDB_2019 0x1401f2f60
bool fn_1401f2f60(Obj1f2f60* self) {
    Obj1f2f60* other = ExtraDataList_GetLinkedRef(self->inner100, DAT_1458dff40, 1);
    if (other) {
        Inner100* inner = other->inner100;
        void* e;
        {
            ScopedReadLock guard(&inner->lock20);
            e = BaseExtraList_GetExtraData(inner->sub8, 0xbf);
        }
        if (e && Workshop_ExtraData_IsPowered(e, self)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401f2f60

// @f4 0x1401f3b60
// Workshop::IsValidMultiSelectPlacementItem   workshop.cpp:5322
namespace f4m_1401f3b70 {
// addr: 0x1401f3b70
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x1401f3b70 (Workshop::IsValidMultiSelectPlacementItem); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_1401f3b70 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401f3b70 {
    char pad00[0x20];
    BSHandleRefObject_1401f3b70 handleRef;
};

template <class T>
struct NiPointer_1401f3b70 {
    T* m_pObject;

    ~NiPointer_1401f3b70() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401f3b70* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t Workshop_hPlacementItem;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, TESObjectREFR_1401f3b70*& out);
// Workshop::IsValidMultiSelectItem
bool Workshop_IsValidMultiSelectItem(TESObjectREFR_1401f3b70* pRef);

bool Workshop_IsValidMultiSelectPlacementItem() {
    TESObjectREFR_1401f3b70* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hPlacementItem, raw);
    NiPointer_1401f3b70<TESObjectREFR_1401f3b70> spref;
    spref.m_pObject = raw;
    return Workshop_IsValidMultiSelectItem(spref.m_pObject);
}
}   // namespace f4m_1401f3b70

// @f4 0x1401f3bf0
// Workshop::FreeBuild   workshop.cpp:5649
namespace f4m_1401f3c00 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown1401f3c00SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown1401f3c00SinkArray sinks;
    Unknown1401f3c00SinkArray pendingRegisters;
    Unknown1401f3c00SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};



// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

namespace Workshop {
bool FreeBuild();
}

// The current workshop's handle.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hCurrentWorkshop;
// The keyword that marks a workshop where building is free.
extern BGSKeyword* DAT_1458e0758;

// Whether the current workshop has the free build keyword.
// src: PC_PDB_2019 0x1401f3c00
bool Workshop::FreeBuild()
{
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    return DAT_1458e0758 && spworkshop && spworkshop->HasKeyword(DAT_1458e0758, nullptr);
}
}   // namespace f4m_1401f3c00

// @f4 0x1401f3c90
// Workshop::HaveSharedPowerGrid   workshop.cpp:16495
namespace f4m_1401f3ca0 {
class BGSKeyword;
class TESObjectREFR;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

private:
    BSExtraData* head;
    BSExtraData** tail;
    unsigned char* presence;
};

namespace PowerUtils { class PowerGrid; }

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    enum { kType = 0xbf };
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& reference);
};
}

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword, bool searchNonPersistent) const;
    unsigned char intrusiveRefCount[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

class TESObjectREFR {
public:
    ExtraDataList* GetExtraList() const { return spExtraList; }

private:
    unsigned char referenceData[0x100];
    ExtraDataList* spExtraList;
};

extern BGSKeyword* DAT_1458dff40;

namespace Workshop {
inline TESObjectREFR* GetWorkshop(TESObjectREFR& reference) {
    return reference.GetExtraList()->GetLinkedRef(DAT_1458dff40, true);
}

inline ExtraData* GetWorkshopExtraData(TESObjectREFR& workshop) {
    const ExtraDataList& list = *workshop.GetExtraList();
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list.extraDataLock);
    return static_cast<ExtraData*>(list.extraData.GetExtraData(ExtraData::kType));
}

// src: PC_PDB_2019 0x1401f3ca0
bool HaveSharedPowerGrid(TESObjectREFR& first, TESObjectREFR& second) {
    TESObjectREFR* workshop = GetWorkshop(first);
    ExtraData* firstExtra = workshop ? GetWorkshopExtraData(*workshop) : nullptr;
    PowerUtils::PowerGrid* firstGrid = firstExtra ? firstExtra->GetPowerGrid(first) : nullptr;
    TESObjectREFR* otherWorkshop = firstGrid ? GetWorkshop(second) : nullptr;
    ExtraData* secondExtra = otherWorkshop && otherWorkshop != workshop
        ? GetWorkshopExtraData(*otherWorkshop) : firstExtra;
    PowerUtils::PowerGrid* secondGrid = secondExtra ? secondExtra->GetPowerGrid(second) : nullptr;
    return firstGrid && firstGrid == secondGrid;
}
}
}   // namespace f4m_1401f3ca0

// @f4 0x1401f4240
// Workshop::HandleLoad3DForSpline   workshop.cpp:16883
namespace f4m_1401f4250 {
class ExtraDataList;
class NiAVObject;
class TaskQueueInterface;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    NiPoint3 v = {x + rhs.x, y + rhs.y, z + rhs.z};
    return v;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  NiPoint3 operator*(float s) const {
    NiPoint3 v = {x * s, y * s, z * s};
    return v;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
extern unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();

  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }

  uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0];
  ExtraDataList *extraList;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
    if (m_pObject) {
      m_pObject->IncRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }

  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }

  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}

  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    SplineHandle;
struct SplineLinks {
  SplineHandle &endpoint1;
  unsigned &linkType1;
  SplineHandle &endpoint2;
  unsigned &linkType2;
};
extern unsigned BSUntypedPointerHandle_hNull;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern void ExtraDataList_ForEachPowerLink(ExtraDataList *, SplineLinks &);
extern void TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface *, TESObjectREFR &, bool,
                          NiAVObject *);
extern bool ExtraDataList_GetBendableSplineInfo(ExtraDataList const *self, float *apfThickness,
                          float *apfSlack, class NiPoint3 *apHalfExtents,
                          bool *apDetachedEnd);

extern void SplineUtils_GetSplineSnapPointLocation(class TESObjectREFR const &arRefr,
                          unsigned int aLinkType,
                          class NiPoint3 &arSnapLocationWS);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self, class NiPoint3 const &arPoint);
extern float SplineUtils_GetSplineSlack(float afLengthSquared);
extern void ExtraDataList_SetBendableSplineInfo(ExtraDataList *self, float const *apThickness,
                          float const *apSlack,
                          class NiPoint3 const *apHalfExtents,
                          bool const *apDetachedEnd);
namespace Workshop {
void HandleLoad3DForSpline(TESObjectREFR &, NiAVObject *);
}
// src: PC_PDB_2019 0x1401f4250
void Workshop::HandleLoad3DForSpline(TESObjectREFR &arSpline,
                                     NiAVObject *ap3D) {
  bool hasInfo = ExtraDataList_GetBendableSplineInfo(arSpline.extraList, 0, 0, 0, 0);
  if (!hasInfo) {
    SplineHandle hendpoint2, hendpoint1;
    unsigned linkType1 = 0, linkType2 = 0;
    SplineLinks links = {hendpoint1, linkType1, hendpoint2, linkType2};
    ExtraDataList_ForEachPowerLink(arSpline.extraList, links);
    NiPointer<TESObjectREFR> spendPoint1;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint1, spendPoint1);
    NiPointer<TESObjectREFR> spendPoint2;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint2, spendPoint2);
    if (spendPoint1.m_pObject && spendPoint2.m_pObject) {
      NiPoint3 endPos0, endPos1;
      SplineUtils_GetSplineSnapPointLocation(*spendPoint1.m_pObject, linkType1, endPos0);
      SplineUtils_GetSplineSnapPointLocation(*spendPoint2.m_pObject, linkType2, endPos1);
      NiPoint3 splineLoc = (endPos1 + endPos0) * 0.5f;
      TESObjectREFR_SetLocationOnReference(&arSpline, splineLoc);
      NiPoint3 halfExtents3 = (endPos1 - endPos0) * 0.5f;
      float fslack = SplineUtils_GetSplineSlack((endPos1 - endPos0).SqrLength());
      float fthickness = 1.5f;
      ExtraDataList_SetBendableSplineInfo(arSpline.extraList, &fthickness, &fslack, &halfExtents3, 0);
      hasInfo = true;
    }
  }
  if (hasInfo)
    TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, arSpline, true, ap3D);
}
}   // namespace f4m_1401f4250

// @f4 0x1401f47b0
// Workshop::IsLocationWithinBuildableArea   workshop.cpp:11412
namespace f4m_1401f47c0 {
class BGSKeyword;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class ExtraDataList {
public:
    template <class Visitor> void ForEachLinkedRefChild(Visitor&, BGSKeyword*);
};

class TESForm {
public:
    virtual ~TESForm();
private:
    char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
private:
    char referenceData[0xa0];
public:
    NiPoint3 position;
private:
    char loadedData[0x24];
public:
    ExtraDataList* extraList;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle { uint32_t bits; };
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}
    ~NiPointer() { if (pointer) pointer->DecRefCount(); }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

class BGSLocation : public TESForm {
private:
    char locationData[0x50];
public:
    ObjectRefHandle worldLocationMarker;
    float worldLocationRadius;
};

extern BGSKeyword* DAT_1458e0218;
extern float DAT_1436dbf60;

namespace Workshop {
struct IsLocationValidPrimitiveVisitor {
    NiPoint3 position;
    uint32_t primitiveCount;
    bool valid;
};

const BGSLocation* FindLocation();

// src: PC_PDB_2019 0x1401f47c0
bool IsLocationWithinBuildableArea(const TESObjectREFR& workshop, const NiPoint3& location)
{
    bool valid = false;
    if (DAT_1458e0218) {
        IsLocationValidPrimitiveVisitor visitor = {{location.x, location.y, location.z + 3.0f}, 0, valid};
        workshop.extraList->ForEachLinkedRefChild(visitor, DAT_1458e0218);
        valid = visitor.valid;
        if (valid || visitor.primitiveCount != 0)
            return valid;
    }

    NiPoint3 center = workshop.position;
    float radius = DAT_1436dbf60;
    if (const BGSLocation* area = FindLocation()) {
        radius = area->worldLocationRadius;
        const ObjectRefHandle markerHandle = area->worldLocationMarker;
        NiPointer<TESObjectREFR> marker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(markerHandle, marker);
        if (marker.get())
            center = marker->position;
    }

    const float x = center.x - location.x;
    const float y = center.y - location.y;
    const float z = center.z - location.z;
    if (radius * radius >= y * y + x * x + z * z)
        valid = true;
    return valid;
}
}
}   // namespace f4m_1401f47c0

// @f4 0x1401f4d40
// Workshop::CanStorePlacementItem   workshop.cpp:8387
namespace f4m_1401f4d50 {
// addr: 0x1401f4d50
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct BSHandleRefObject_1401f4d50 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401f4d50 {
    char pad00[0x20];
    BSHandleRefObject_1401f4d50 handleRef;
};

template <class T>
struct NiPointer_1401f4d50 {
    T* m_pObject;

    ~NiPointer_1401f4d50() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401f4d50* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t Workshop_hPlacementItem;

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, TESObjectREFR_1401f4d50*& out);
bool Workshop_CanStoreRef(TESObjectREFR_1401f4d50& ref);

bool Workshop_CanStorePlacementItem() {
    TESObjectREFR_1401f4d50* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hPlacementItem, raw);
    NiPointer_1401f4d50<TESObjectREFR_1401f4d50> spItem;
    spItem.m_pObject = raw;
    return spItem.m_pObject && Workshop_CanStoreRef(*spItem.m_pObject);
}
}   // namespace f4m_1401f4d50

// @f4 0x1401f53b0
// Workshop::RequestStorePlacementItem   workshop.cpp:8453
namespace f4m_1401f53c0 {
// A reference-counted object.  src: PC_PDB_2019 (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectCELL;
class TESWorldSpace;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x1403f4070
    bool IsSpline() const;
    // src: PC_PDB_2019 0x14040b760
    const char* GetDisplayFullName();
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The engine heap.  src: PC_PDB_2019 MemoryManager
class MemoryManager;

// The heap and its init fence.  src: PC_PDB_2019 (cbuffer, uiinitFence)
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    // Returns the heap, setting it up on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitFence);
};

namespace Workshop {
    // src: PC_PDB_2019 Workshop::ContextData
    struct ContextData {
        NiPoint3 LookPos;
        NiPoint3 LookDir;
        float fZAngle;
        TESObjectCELL* pParentCell;
        TESWorldSpace* pWorldSpace;
    };

    // src: PC_PDB_2019 0x140213720
    bool CanStoreRef(TESObjectREFR& arRef);

    void RequestStorePlacementItem(const ContextData& arContext);
}

// A message box answer handler.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

namespace Workshop {
    // Stores the placed item when the player answers yes.  src: PC_PDB_2019 Workshop::RequestStoreCallback
    class RequestStoreCallback : public IMessageBoxCallback {
    public:
        // src: PC_PDB_2019 0x1402366d0
        RequestStoreCallback(TESObjectREFR& arRef, const ContextData& arContext);

        static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMem);

        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
}

enum WARNING_TYPES {
    WARNING_TYPE_26 = 0x1a,
};

// src: PC_PDB_2019 MessageMenuManager
class MessageMenuManager {
public:
    // src: PC_PDB_2019 0x1412ada60
    void CreateYesNoMessage(const char* apTitle, const char* apText, IMessageBoxCallback* apCallback,
                            WARNING_TYPES aeWarning, bool abShowWarningOnlyOnce, bool abForceToTop);
};

// src: PC_PDB_2019 MessageMenuManager::pinstanceS
extern MessageMenuManager* DAT_1458d0ae8;

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// The handle of the item being placed.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hPlacementItem;
// The store prompt and the name shown for splines (game settings).
extern SettingT<GameSettingCollection> Workshop_sWorkshopStoreItemPrompt;
extern SettingT<GameSettingCollection> Workshop_sWorkshopWire;
// The empty title.
extern const char DAT_142c4bb83[];

// Asks the player whether to store the item being placed.
// src: PC_PDB_2019 0x1401f53c0
void Workshop::RequestStorePlacementItem(const ContextData& arContext)
{
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spitem);
    if (spitem && CanStoreRef(*spitem)) {
        char cmessage[256];
        BSsprintf(cmessage, sizeof(cmessage), Workshop_sWorkshopStoreItemPrompt.uValue.str,
                  spitem->IsSpline() ? Workshop_sWorkshopWire.uValue.str : spitem->GetDisplayFullName());
        DAT_1458d0ae8->CreateYesNoMessage(DAT_142c4bb83, cmessage, new RequestStoreCallback(*spitem, arContext),
                                          WARNING_TYPE_26, false, false);
    }
}
}   // namespace f4m_1401f53c0

// @f4 0x1401f5a30
// Workshop::WorkshopCanShowRecipe   workshop.cpp:7480
namespace f4m_1401f5a40 {
class BGSKeyword;
class TESObjectREFR;

class BaseFormComponent;
class TESFile;
class TBO_InstanceData;

enum FormType : uint8_t { kFormList = 0x5e };

class TESForm {
public:
    virtual ~TESForm();
    virtual void UnmodeledVirtual01();
    virtual void UnmodeledVirtual02();
    virtual void UnmodeledVirtual03();
    virtual void UnmodeledVirtual04();
    virtual void UnmodeledVirtual05();
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnmodeledVirtual10();
    virtual bool LoadEdit(TESFile* file);
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual void UnmodeledVirtual14();
    virtual void UnmodeledVirtual15();
    virtual void UnmodeledVirtual16();
    virtual void UnmodeledVirtual17();
    virtual void UnmodeledVirtual18();
    virtual void UnmodeledVirtual19();
    virtual void UnmodeledVirtual20();
    virtual void UnmodeledVirtual21();
    virtual void InitItemImpl();
    virtual void UnmodeledVirtual23();
    virtual void UnmodeledVirtual24();
    virtual void UnmodeledVirtual25();
    virtual void UnmodeledVirtual26();
    virtual void UnmodeledVirtual27();
    virtual void UnmodeledVirtual28();
    virtual void UnmodeledVirtual29();
    virtual void UnmodeledVirtual30();
    virtual void UnmodeledVirtual31();
    virtual void UnmodeledVirtual32();
    virtual void UnmodeledVirtual33();
    virtual void UnmodeledVirtual34();
    virtual void UnmodeledVirtual35();
    virtual void UnmodeledVirtual36();
    virtual void UnmodeledVirtual37();
    virtual void UnmodeledVirtual38();
    virtual void UnmodeledVirtual39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnmodeledVirtual42();
    virtual void UnmodeledVirtual43();
    virtual void UnmodeledVirtual44();
    virtual void UnmodeledVirtual45();
    virtual bool IsBoundObject() const;

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const;
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase {};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class RetainedRef {
public:
    explicit RetainedRef(T* ptr) : ptr(ptr) {}
    ~RetainedRef() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* const ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* actionRef, TESObjectREFR* targetRef, const TESForm* sourceForm);

private:
    void* referencesAndData[12];
    uint32_t flags;
    bool useAliases;
};

class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& params, unsigned int function) const;

private:
    void* head;
};

template <int Type> class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* keyword) const;

    uint16_t* indices;
    uint32_t size;
};

template <class T, class Allocator> class BSTArray;
template <class First, class Second> struct BSTTuple;
class BGSTypedFormValuePair {
public:
    union SharedVal;
};

class BGSSoundDescriptorForm;
class BGSPickupPutdownSounds {
public:
    virtual ~BGSPickupPutdownSounds();

private:
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};

class TESDescription {
public:
    virtual ~TESDescription();

private:
    unsigned char descriptionData[0x10];
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    struct ConstructibleObjectData {
        uint32_t countsAndFlags;
    };

    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern TESObjectREFR* pPlayer_f;
extern BGSKeyword* DAT_1458df7c8;

namespace Workshop {
unsigned int GetStoredItemCount(const TESForm& item);

enum { kHasPerkCondition = 0x11c0 };

// src: PC_PDB_2019 0x1401f5a40
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter) {
    bool canShow = false;
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    TESForm* createdItem = 0;
    if (apRecipe) {
        createdItem = apRecipe->pCreatedItem;
    }
    ConditionCheckParams params(pPlayer_f, pPlayer_f, 0);
    const RetainedRef<TESObjectREFR> workshop(spworkshop.get());
    if (createdItem && (createdItem->IsBoundObject() || createdItem->formType == kFormList) &&
        (GetStoredItemCount(*createdItem) != 0 ||
         apRecipe->Conditions.IsTrueForAllButFunction(params, kHasPerkCondition) ||
         apRecipe->FilterKeywordA.HasKeyword(DAT_1458df7c8)) &&
        workshop.ptr && workshop.ptr->HasKeyword(apRecipe->pBenchKeyword, 0) &&
        ((!apFilter && apRecipe->FilterKeywordA.size == 0) || (apFilter && apRecipe->FilterKeywordA.HasKeyword(apFilter)))) {
        canShow = true;
    }
    return canShow;
}
}
}   // namespace f4m_1401f5a40

// @f4 0x1401f8540
// Workshop::ExtraData::CleanUpEmptyPowerGrids   workshop.cpp:17135
namespace f4m_1401f8550 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

namespace PowerUtils
{
    // src: PC_PDB_2019 (PowerGrid: starts with its node table; the table's capacity at 0xc and free count at 0x10)
    class PowerGrid
    {
    public:
        ~PowerGrid();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        bool IsEmpty() const { return uiCapacity - uiFree == 0; }

        char cData00[0xc];
        unsigned int uiCapacity;   // 0x0c
        unsigned int uiFree;       // 0x10
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::ExtraData: its power grids at 0x20)
    class ExtraData
    {
    public:
        void CleanUpEmptyPowerGrids();

        char cData00[0x20];
        BSTArray<PowerUtils::PowerGrid*> PowerGrids;   // 0x20
    };

    // Deletes the power grids that have no nodes left.
    // src: PC_PDB_2019 0x1401f8550
    void ExtraData::CleanUpEmptyPowerGrids()
    {
        BSTArrayIterator<PowerUtils::PowerGrid*> it = PowerGrids.begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (it != PowerGrids.end() && eResult == BSContainer::Continue)
        {
            const bool bRemove = (*it)->IsEmpty();
            if (bRemove)
                delete *it;
            if (bRemove)
                it = PowerGrids.RemoveAt(it);
            else
                ++it;
        }
    }
}
}   // namespace f4m_1401f8550

// @f4 0x1401f9080
// Workshop::AddOtherContainers   workshop.cpp:18097
namespace f4m_1401f9090 {
class BGSKeyword;
class TESObjectREFR;
class PlayerCharacter;

extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSScrapArrayAllocator_Deallocate(void* self);

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArray() : allocator(0), data(0), capacity(0) { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

class BGSLocation {
public:
    static void CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray);
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
};

class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void Destroy();
    long refCount;
};

class TESObjectREFR {
public:
    __forceinline void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    __forceinline void DecRef() { BSHandleRefObject* h = &handleRef; if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0) h->Destroy(); }
    BGSLocation* GetCurrentLocation() const;
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

class PlayerCharacter {
public:
    char pad00[0x28];
    long refCount;
    void DecRef();
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    __forceinline NiPointer(T* p)
    {
        if (p)
            p->IncRef();
        ptr = p;
    }
    __forceinline NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        if (ptr) {
            ptr->IncRef();
            ptr = other.ptr;
        }
    }
    __forceinline ~NiPointer() { T* p = ptr; if (p) p->DecRef(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};


extern __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_2(const void* aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern __declspec(noalias) void Workshop_GetWorkshopContainer(TESObjectREFR& arWorkShop, NiPointer<TESObjectREFR>& arspOutWorkshopCont);
extern unsigned int BSTArray_Add(BSScrapArray<NiPointer<TESObjectREFR> >* self, NiPointer<PlayerCharacter> aP0);

extern BGSKeyword* DAT_1458e01e0;
extern BGSKeyword* DAT_1458dffb0;
extern BSTArrayHeapAllocator AllWorkshopsA;
extern BSTArrayBase DAT_1458e09c0;
extern PlayerCharacter* pPlayer_f;

namespace Workshop {
// src: PC_PDB_2019 0x1401f9090
void AddOtherContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arOutContainersA, const BGSLocation* apCurrLoc, bool aSkipPlayer)
{
    if (apCurrLoc && DAT_1458e01e0) {
        BSScrapArray<BGSLocation*> linkedlocA;
        BGSLocation::CollectLinkedLocations(*apCurrLoc, *DAT_1458e01e0, linkedlocA);
        if (linkedlocA.base.size) {
            unsigned* data = static_cast<unsigned*>(AllWorkshopsA.data);
            unsigned size = DAT_1458e09c0.size;
            unsigned* it = !size ? 0 : data;
            unsigned* end = 0;
            if (size)
                end = data + size;
            for (; it != end; ++it) {
                NiPointer<TESObjectREFR> spworkshop;
                BSPointerHandleManagerInterface_GetSmartPointer_2(it, spworkshop);
                if (spworkshop) {
                    if (spworkshop->GetCurrentLocation()) {
                        BGSLocation* found = spworkshop->GetCurrentLocation()->FindLocationWithKeyword(DAT_1458dffb0);
                        if (found) {
                            uint32_t idx = 0xffffffff;
                            uint32_t n = linkedlocA.base.size;
                            for (uint32_t i = 0; i < n && idx == 0xffffffff; ++i) {
                                if (linkedlocA.data[i] == found)
                                    idx = i;
                            }
                            if (idx != 0xffffffff) {
                                NiPointer<TESObjectREFR> spcont;
                                Workshop_GetWorkshopContainer(*spworkshop, spcont);
                                if (spcont) {
                                    uint32_t capacity = arOutContainersA.capacity;
                                    ScrapFunctor functor;
                                    functor.vtable = DAT_142c49db8;
                                    functor.allocator = &arOutContainersA;
                                    uint32_t index = arOutContainersA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
                                    functor.vtable = DAT_142c496c8;
                                    if (index != 0xffffffff) {
                                        NiPointer<TESObjectREFR>* slot = &arOutContainersA.data[index];
                                        if (slot)
                                            new (slot) NiPointer<TESObjectREFR>(spcont);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!aSkipPlayer)
        BSTArray_Add(&arOutContainersA, NiPointer<PlayerCharacter>(pPlayer_f));
}
}
}   // namespace f4m_1401f9090

// @f4 0x1401fb0e0
// Workshop::GetAshpileActor   workshop.cpp:235
namespace f4m_1401fb0f0 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown1401fb0f0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown1401fb0f0SinkArray sinks;
    Unknown1401fb0f0SinkArray pendingRegisters;
    Unknown1401fb0f0SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class Actor;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::IsAshPile)
    static bool IsAshPile(const TESForm& arForm);

    Actor* AsActor();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};



// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// The extra data of a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::GetAshPileRef)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAshPileRef();
};

namespace Workshop {
Actor* GetAshpileActor(TESObjectREFR* apItem);
}

// The actor an ash pile was left by, if the item is an ash pile.
// src: PC_PDB_2019 0x1401fb0f0
Actor* Workshop::GetAshpileActor(TESObjectREFR* apItem)
{
    Actor* pActor = nullptr;
    if (apItem && TESObjectREFR::IsAshPile(*apItem)) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ashpileRefHandle = apItem->spExtraList->GetAshPileRef();
        NiPointer<TESObjectREFR> spashpileRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ashpileRefHandle, spashpileRef);
        pActor = spashpileRef ? spashpileRef->AsActor() : nullptr;
    }
    return pActor;
}
}   // namespace f4m_1401fb0f0

// @f4 0x1401fb7c0
// Workshop::IsOnPowerGrid   workshop.cpp:377
namespace f4m_1401fb7d0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj1fb7d0 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* DAT_1458dff40;
extern Obj1fb7d0* ExtraDataList_GetLinkedRef(Inner100* inner, void* key, uint8_t flag);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void* Workshop_ExtraData_GetPowerGrid(void* e, Obj1fb7d0* self);

// src: PC_PDB_2019 0x1401fb7d0
bool fn_1401fb7d0(Obj1fb7d0* self) {
    Obj1fb7d0* other = ExtraDataList_GetLinkedRef(self->inner100, DAT_1458dff40, 1);
    if (other) {
        Inner100* inner = other->inner100;
        void* e;
        {
            ScopedReadLock guard(&inner->lock20);
            e = BaseExtraList_GetExtraData(inner->sub8, 0xbf);
        }
        if (e && Workshop_ExtraData_GetPowerGrid(e, self)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401fb7d0

// @f4 0x1401fbef0
// Workshop::IsSplineValid   workshop.cpp:8815
namespace f4m_1401fbf00 {
class NiPoint3 {
public:
  float x, y, z;
  float SquaredLength() const { return x * x + y * y + z * z; }
};
class ExtraDataList {
public:
  bool GetBendableSplineInfo(float *, float *, NiPoint3 *, bool *) const;
};
class RefHandleBase {
public:
  virtual ~RefHandleBase();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  RefHandleBase handle;
  char referenceState[0xd0];
  ExtraDataList *spExtraList;
  bool IsSpline() const;
};
struct ReferenceHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer(ReferenceHandle &, TESObjectREFR *&);
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(T *retained) : ptr(retained) {}
  NiPointer(const NiPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->handle.refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->handle.Release();
  }
};
struct ReferenceHandle {
  unsigned value;
  ReferenceHandle(const ReferenceHandle &other) : value(other.value) {}
};
inline NiPointer<TESObjectREFR> Resolve(ReferenceHandle &h) {
  TESObjectREFR *result = 0;
  BSPointerHandleManagerInterface_GetSmartPointer(h, result);
  return NiPointer<TESObjectREFR>(result);
}
extern bool SplineUtils_HasSplineBetweenReferences(ReferenceHandle, ReferenceHandle, unsigned);
extern bool Workshop_bSplineIntersecting;
extern unsigned char Workshop_InternalPlacementStatus;
extern unsigned Workshop_CurrentPowerConnectionType;
extern ReferenceHandle Workshop_hPlacementItem, Workshop_hCurrentPowerConnection, Workshop_hFirstPowerConnection;
extern float DAT_1436dbd20;
namespace Workshop {
// src: PC_PDB_2019 0x1401fbf00
bool IsSplineValid(const TESObjectREFR *apRefr) {
  Workshop_InternalPlacementStatus = Workshop_bSplineIntersecting ? 3 : 1;
  if (apRefr && apRefr->IsSpline() && !Workshop_bSplineIntersecting) {
    const NiPointer<TESObjectREFR> &spcurrentItem = Resolve(Workshop_hPlacementItem);
    bool current = spcurrentItem.ptr && spcurrentItem.ptr == apRefr &&
                   spcurrentItem.ptr->IsSpline();
    if (current && SplineUtils_HasSplineBetweenReferences(Workshop_hCurrentPowerConnection, Workshop_hFirstPowerConnection, Workshop_CurrentPowerConnectionType)) {
      Workshop_InternalPlacementStatus = 8;
    } else {
      NiPoint3 pthalfExtents;
      apRefr->spExtraList->GetBendableSplineInfo(0, 0, &pthalfExtents, 0);
      float squaredLength = pthalfExtents.SquaredLength();
      if (4.0f * squaredLength > DAT_1436dbd20 * DAT_1436dbd20) {
        Workshop_InternalPlacementStatus = 6;
      } else if (current) {
        NiPointer<TESObjectREFR> spfirstWireTarget = Resolve(Workshop_hCurrentPowerConnection);
        NiPointer<TESObjectREFR> spwireTarget = Resolve(Workshop_hFirstPowerConnection);
        if (!spfirstWireTarget.ptr || spfirstWireTarget.ptr == spwireTarget.ptr)
          Workshop_InternalPlacementStatus = 2;
      }
    }
  }
  return Workshop_InternalPlacementStatus == 1;
}
} // namespace Workshop
}   // namespace f4m_1401fbf00

// @f4 0x1401fe3d0
// `anonymous namespace'::GetSpecialSnapPoint   workshop.cpp:875
namespace f4m_1401fe3e0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1401fe3e0 (the function name and its parameters)
// src: PDB 1.10.155 (class, struct, member, method and virtual function names, the layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41e60 (the destructor); src: PDB 1.10.155 (its member): the shared header declares only the
// member
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

class NiExtraData;

// src: PDB 1.10.155 (class): its virtual list is partial here, the vtable is not compared
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: PDB 1.10.155 (base; the size, 0x18)
class NiExtraData
{
public:
    virtual ~NiExtraData();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (the members, the constructors, the destructor, the conversion and the assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator!=(const T* apPtr) const { return pPtr != apPtr; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pNewPtr = aRhs.pPtr;
        T* pOldPtr = pPtr;
        if (pNewPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSConnectPoint
{
    // src: PDB 1.10.155 (base, the members)
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString ParentName;  // 8
        BSFixedString Name;        // 10
        uint8_t unknown018[0x20];   // Rot, Pos and fScale
    };

    // src: PDB 1.10.155 (base, the member; FindMatch is called)
    class Parents : public NiExtraData
    {
    public:
        BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString& arName,
                                                                            const char* apSuffix) const;

        uint8_t unknown018[0x18];  // pParentA
    };
}

// The connect point extra data's name (src: PDB 1.10.155): a static the shared map does not name, read through its
// placeholder.
extern BSFixedString BSConnectPoint_Parents_TagS;

// src: PDB 1.10.155 (class; the primary vtable up to Get3D at 0x460, each slot the PDB's order; the size, 0x110): a
// private stand-in because the shared header emits no virtual list for this class
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;

    uint8_t unknownData[0x108];
};

namespace
{
    // src: PC_PDB_2019 0x1401fe3e0 (the function and its parameters)
    bool GetSpecialSnapPoint(const TESObjectREFR& arRefr, const BSFixedString& arString,
                             BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspPoint)
    {
        bool found = false;
        NiAVObject* p3d = arRefr.Get3D();
        if (p3d)
        {
            BSConnectPoint::Parents* pParents = static_cast<BSConnectPoint::Parents*>(p3d->GetExtraData(BSConnectPoint_Parents_TagS));
            if (pParents)
            {
                BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ppoint =
                    pParents->FindMatch(arString, 0);
                if (ppoint != 0)
                {
                    arspPoint = ppoint;
                    found = true;
                }
            }
        }
        return found;
    }
}
}   // namespace f4m_1401fe3e0

// @f4 0x1401ff3f0
// `anonymous namespace'::HasSnapPoints   workshop.cpp:1204
namespace f4m_1401ff400 {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

class NiObjectNET;
class NiExtraData;

// What a ForEach call tells its array: go on or stop.
enum ForEachResult
{
};

// src: PDB 1.10.155
// The filter a ForEachParent call applies: the keyword a parent must carry (none when empty), and where the answer goes.
struct ForEachParentFilterFunctor
{
    ForEachParentFilterFunctor(const BSFixedString* a_pName, bool** a_ppResult)
        : pName(a_pName), ppResult(a_ppResult)
    {
    }

    const BSFixedString* pName;     // 0x00
    bool** ppResult;                // 0x08
};

// src: PDB 1.10.155
// The parent links of a workshop object.
class ConnectPointArray
{
public:
    ForEachResult ForEachParent(const ForEachParentFilterFunctor& a_functor) const;
};

// Extra data that hangs on a scene graph object.
class NiExtraData
{
public:
    void* unk00;                    // 0x00
    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    ConnectPointArray unk18;        // 0x18
};

// A scene graph object with a name; extra data hangs on it.
class NiObjectNET
{
public:
    // src: PC_PDB_2019 0x141b97a10
    NiExtraData* GetExtraData(const BSFixedString& a_name) const;
};

// src: PC_PDB_2019 0x1401ff400 (class name and bases; the virtuals before the one called here are not named yet)
class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual NiObjectNET* Slot08C() const;
};

extern BSFixedString BSConnectPoint_Parents_TagS;        // name of the extra data that holds the parent links
extern unsigned int DAT_1458e0b08;         // guard of parentNameStr
extern BSFixedString DAT_1458e0b00;        // parentNameStr
extern void ForEachConnectPoint_20_destroy_parentNameStr();               // destructor of parentNameStr

namespace
{
    // src: PC_PDB_2019 0x1401ff400
    bool HasSnapPoints(const TESObjectREFR* apRefr)
    {
        bool bresult = false;
        BSFixedString parentKeyword;
        bool* pbresult = &bresult;

        if (apRefr)
        {
            NiObjectNET* pObject = apRefr->Slot08C();
            if (pObject)
            {
                NiExtraData* pExtra = pObject->GetExtraData(BSConnectPoint_Parents_TagS);
                if (!pExtra)
                    return bresult;

                // Q14: initialisation of the local static parentNameStr, written out.
                unsigned int flags = DAT_1458e0b08;
                if ((flags & 1) == 0)
                {
                    flags |= 1;
                    DAT_1458e0b08 = flags;
                    new (&DAT_1458e0b00) BSFixedString("WorkshopConnectPoints");
                    atexit(ForEachConnectPoint_20_destroy_parentNameStr);
                }

                ForEachParentFilterFunctor functor(&parentKeyword, &pbresult);
                pExtra->unk18.ForEachParent(functor);
                return bresult;
            }
            else
            {
                return bresult;
            }
        }
        return false;
    }
}
}   // namespace f4m_1401ff400

// @f4 0x1402007c0
// SplineUtils::GetLinkTypes   workshop.cpp:1668
namespace f4m_1402007d0 {
// src: PC_PDB_2019 0x1402007d0

class ExtraDataList;

template <int ID, int Version>
class BSUntypedPointerHandle {
public:
    uint32_t m_value;
};

class TESObjectREFR;

template <class T, class U>
class BSPointerHandle : public U {
public:
    BSPointerHandle(const BSPointerHandle& other);
};

class HandleManager {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_refCount;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    uint8_t m_unk008[0x18];
    BSHandleRefObject m_refObject;
    uint8_t m_unk030[0x100 - 0x30];
    ExtraDataList* m_pExtraDataList;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class H>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahRefr, NiPointer<T>& aspSmartPointer);
};

void ExtraDataList_ForEachPowerLink_2(ExtraDataList* apList, void* apFunctor);

class RefReleaser {
public:
    RefReleaser(TESObjectREFR* apRefr) : m_pRefr(apRefr) {}
    ~RefReleaser() {
        if (m_pRefr)
            m_pRefr->m_refObject.DecRefHandle();
    }

    TESObjectREFR* m_pRefr;
};

namespace SplineUtils {

struct FindOtherEndpointFunc {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRefrA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRefrB;
    unsigned int& arLinkTypeA;
    unsigned int& arLinkTypeB;
    bool& connected;

    FindOtherEndpointFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRefrA,
                          BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRefrB,
                          unsigned int& aLinkTypeA, unsigned int& aLinkTypeB, bool& aConnected)
        : ahRefrA(aRefrA), ahRefrB(aRefrB), arLinkTypeA(aLinkTypeA), arLinkTypeB(aLinkTypeB), connected(aConnected) {}
};

bool GetLinkTypes(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrA,
                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrB,
                  unsigned int& arLinkTypeA, unsigned int& arLinkTypeB)
{
    bool connected = false;
    NiPointer<TESObjectREFR> sprefrA;
    sprefrA.m_pObject = nullptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefrA, sprefrA);
    TESObjectREFR* pRefr = sprefrA.m_pObject;
    RefReleaser release(pRefr);
    if (pRefr) {
        ExtraDataList* pExtraDataList = pRefr->m_pExtraDataList;
        FindOtherEndpointFunc func(ahRefrA, ahRefrB, arLinkTypeA, arLinkTypeB, connected);
        ExtraDataList_ForEachPowerLink_2(pExtraDataList, &func);
    }
    return connected;
}

}
}   // namespace f4m_1402007d0

// @f4 0x1402008b0
// <lambda_086cbaef68aa1fed344b4ee87d6e56da>::operator()   workshop.cpp:1674
namespace f4m_1402008c0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

class TESObjectREFR;
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

template <class T, class Handle>
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template member
// out of line in every file that uses it, and the caller keeps the looked-up reference in a register only because the
// body is visible; it follows the game's function but is not checked byte for byte here.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsSpline() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[26];
    ExtraDataList* pExtraList;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace SplineUtils
{
struct FindOtherEndpointFunc
{
    // Keeps the first link that is not the start point (and its value); stops once one is found.
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue)
    {
        if (!(ahLink == hEndpoint))
        {
            hOtherEndpoint = ahLink;
            uiValue = auiValue;
        }
        return (hOtherEndpoint == BSUntypedPointerHandle_hNull) ? BSContainer::kContinue : BSContainer::kStop;
    }

    BSPointerHandle<TESObjectREFR> hEndpoint;
    BSPointerHandle<TESObjectREFR> hOtherEndpoint;
    unsigned int uiValue;
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// One power link: the linked reference's form ID and the link's value.
struct PowerLink
{
    unsigned int uiFormID;
    unsigned int uiValue;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    char cPad00[0x18];
    PowerLink* pLinks;        // 0x18
    unsigned int uiCapacity;  // 0x20
    unsigned int uiPad24;
    unsigned int uiCount;     // 0x28
};

class ExtraDataList
{
public:
    // Hands each power link to the functor until it says stop. The game compiles this template member out of line in
    // the file, and the caller's code depends on its body being visible; this body follows the game's function but is
    // not checked byte for byte here.
    template <class Func>
    void ForEachPowerLink(Func& arFunc)
    {
        ExtraPowerLinks* pPowerLinks;
        {
            BSAutoReadLock kLock(&kExtraLock);
            pPowerLinks = static_cast<ExtraPowerLinks*>(kList.GetExtraData(0xD0));
        }
        if (pPowerLinks)
        {
            const PowerLink* pEnd = pPowerLinks->uiCount ? pPowerLinks->pLinks + pPowerLinks->uiCount : 0;
            for (const PowerLink* pLink = pPowerLinks->uiCount ? pPowerLinks->pLinks : 0; pLink != pEnd; ++pLink)
            {
                TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
                if (arFunc(pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : BSUntypedPointerHandle_hNull, pLink->uiValue) == BSContainer::kStop)
                    break;
            }
        }
    }

    char cPad00[0x08];
    BaseExtraList kList;            // 0x08
    char cPad09[0x20 - 0x09];
    BSReadWriteLock kExtraLock;     // 0x20
};

// The captures of a lambda in Workshop.cpp (its own name is compiler-made): for a power link that is a spline, finds the
// spline's other end and, when that is the wanted end point, records the link and stops.
struct FindSplineLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahLink, unsigned int aLinkType) const;

    BSPointerHandle<TESObjectREFR>& rhStart;
    BSPointerHandle<TESObjectREFR>& rhEnd;
    unsigned int& ruiValue;
    unsigned int& ruiLinkValue;
    bool& rbFound;
};

// src: PC_PDB_2019 0x1402008c0
BSContainer::ForEachResult FindSplineLambda::operator()(BSPointerHandle<TESObjectREFR>& ahLink, unsigned int aLinkType) const
{
    NiPointer<TESObjectREFR> splinkRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahLink, splinkRef);
    if (splinkRef && splinkRef->IsSpline())
    {
        SplineUtils::FindOtherEndpointFunc wireEndFunc = { rhStart, BSUntypedPointerHandle_hNull, 0 };
        splinkRef->pExtraList->ForEachPowerLink(wireEndFunc);
        if (wireEndFunc.hOtherEndpoint == rhEnd)
        {
            ruiValue = aLinkType;
            ruiLinkValue = wireEndFunc.uiValue;
            rbFound = true;
        }
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1402008c0

// @f4 0x140200d20
// SplineUtils::UpdateSpline   workshop.cpp:1779
namespace f4m_140200d30 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

class TESObjectREFR;
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

template <class T, class Handle>
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template member
// out of line in every file that uses it, and the caller keeps the looked-up reference in a register only because the
// body is visible; it follows the game's function but is not checked byte for byte here.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsSpline() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[26];
    ExtraDataList* pExtraList;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace SplineUtils
{
struct FindOtherEndpointFunc
{
    // Keeps the first link that is not the start point (and its value); stops once one is found.
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue)
    {
        if (!(ahLink == hEndpoint))
        {
            hOtherEndpoint = ahLink;
            uiValue = auiValue;
        }
        return (hOtherEndpoint == BSUntypedPointerHandle_hNull) ? BSContainer::kContinue : BSContainer::kStop;
    }

    BSPointerHandle<TESObjectREFR> hEndpoint;
    BSPointerHandle<TESObjectREFR> hOtherEndpoint;
    unsigned int uiValue;
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// One power link: the linked reference's form ID and the link's value.
struct PowerLink
{
    unsigned int uiFormID;
    unsigned int uiValue;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    char cPad00[0x18];
    PowerLink* pLinks;        // 0x18
    unsigned int uiCapacity;  // 0x20
    unsigned int uiPad24;
    unsigned int uiCount;     // 0x28
};

class ExtraDataList
{
public:
    // Hands each power link to the functor until it says stop. The game compiles this template member out of line in
    // the file, and the caller's code depends on its body being visible; this body follows the game's function but is
    // not checked byte for byte here.
    template <class Func>
    void ForEachPowerLink(Func& arFunc)
    {
        ExtraPowerLinks* pPowerLinks;
        {
            BSAutoReadLock kLock(&kExtraLock);
            pPowerLinks = static_cast<ExtraPowerLinks*>(kList.GetExtraData(0xD0));
        }
        if (pPowerLinks)
        {
            const PowerLink* pEnd = pPowerLinks->uiCount ? pPowerLinks->pLinks + pPowerLinks->uiCount : 0;
            for (const PowerLink* pLink = pPowerLinks->uiCount ? pPowerLinks->pLinks : 0; pLink != pEnd; ++pLink)
            {
                TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
                if (arFunc(pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : BSUntypedPointerHandle_hNull, pLink->uiValue) == BSContainer::kStop)
                    break;
            }
        }
    }

    char cPad00[0x08];
    BaseExtraList kList;            // 0x08
    char cPad09[0x20 - 0x09];
    BSReadWriteLock kExtraLock;     // 0x20
};

namespace Workshop
{
struct ContextData;
}

// The captures of the lambda UpdateSpline hands to ForEachPowerLink (the shared map names its type
// lambda_f072903c9f43c7a96682e3ea14407c08): the first two linked references and their link values.
struct lambda_f072903c9f43c7a96682e3ea14407c08
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue) const
    {
        if (rhStart == BSUntypedPointerHandle_hNull)
        {
            rhStart = ahLink;
            ruiStart = auiValue;
        }
        else if (rhEnd == BSUntypedPointerHandle_hNull)
        {
            rhEnd = ahLink;
            ruiEnd = auiValue;
        }
        return BSContainer::kContinue;
    }

    BSPointerHandle<TESObjectREFR>& rhStart;
    unsigned int& ruiStart;
    BSPointerHandle<TESObjectREFR>& rhEnd;
    unsigned int& ruiEnd;
};

namespace SplineUtils
{
bool UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline, TESObjectREFR& arStart,
                  unsigned int auiStartLink, TESObjectREFR& arEnd, unsigned int auiEndLink);
bool UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline);
}

// src: PC_PDB_2019 0x140200d30
// Updates a spline from the two references its power links connect.
bool SplineUtils::UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline)
{
    bool bUpdated = false;
    BSPointerHandle<TESObjectREFR> hEnd = BSUntypedPointerHandle_hNull;
    BSPointerHandle<TESObjectREFR> hStart = BSUntypedPointerHandle_hNull;
    unsigned int uiStartLink = 0;
    unsigned int uiEndLink = 0;
    lambda_f072903c9f43c7a96682e3ea14407c08 kFindEnds = { hStart, uiStartLink, hEnd, uiEndLink };
    arSpline.pExtraList->ForEachPowerLink(kFindEnds);
    NiPointer<TESObjectREFR> spStart;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hStart, spStart);
    NiPointer<TESObjectREFR> spEnd;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hEnd, spEnd);
    if (spStart && spEnd)
        bUpdated = UpdateSpline(apContext, arSpline, *spStart, uiStartLink, *spEnd, uiEndLink);
    return bUpdated;
}
}   // namespace f4m_140200d30

// @f4 0x140201f60
// <lambda_5d31bc06ab478fb6397023c18d8bf9fd>::operator()   workshop.cpp:2224
namespace f4m_140201f70 {
// addr: 0x140201f70
// src: public symbol PC_PDB_2019 0x140201f70

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_142c66908;

void MemoryManager_UpdateInitState(char* apHeap, unsigned int* apInitFlag);
void* MemoryManager_Allocate(char* apHeap, size_t aSize, unsigned int aAlign, bool aAligned);

struct GridScatterTable_140201f70;
struct GridSetShimFunctor_140201f70;
void BSTScatterTableBase_ForEachImpl(const GridScatterTable_140201f70* apTable, const GridSetShimFunctor_140201f70& arFunctor);

struct FuncBaseBase_140201f70
{
    const void* pVtbl;
    FuncBaseBase_140201f70(const void* apVtbl) : pVtbl(apVtbl) {}
};

struct Callee_140201f70
{
    const void* pCaptured0;
    const void* pCaptured1;
    Callee_140201f70(const void* ap0, const void* ap1) : pCaptured0(ap0), pCaptured1(ap1) {}
};

struct FuncImpl_140201f70 : public FuncBaseBase_140201f70
{
    Callee_140201f70 kCallee;
    void* pPad18;

    FuncImpl_140201f70(const void* ap0, const void* ap1)
        : FuncBaseBase_140201f70(&DAT_142c66908)
        , kCallee(ap0, ap1)
    {}
};

struct FuncBase_140201f70
{
    void* aStorage[3];
    FuncImpl_140201f70* pImpl;

    FuncBase_140201f70(const void* ap0, const void* ap1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* pMem = MemoryManager_Allocate(&DAT_1438cc980, sizeof(FuncImpl_140201f70), 0, false);
        if (!pMem)
            std::_Xbad_alloc();
        pImpl = ::new (pMem) FuncImpl_140201f70(ap0, ap1);
    }

    ~FuncBase_140201f70()
    {
        if (pImpl)
        {
            typedef void (__fastcall *DeleteFn)(FuncImpl_140201f70*, bool);
            DeleteFn fn = reinterpret_cast<DeleteFn>((*reinterpret_cast<void* const**>(pImpl))[4]);
            fn(pImpl, static_cast<void*>(pImpl) != static_cast<void*>(&aStorage[0]));
        }
    }
};

struct GridSetShimFunctor_140201f70
{
    const void* pFunctor;
    GridSetShimFunctor_140201f70(const void* apFunctor) : pFunctor(apFunctor) {}
};

struct GridScatterTable_140201f70
{
    void* pUnknown;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        GridSetShimFunctor_140201f70 kShim(&arFunctor);
        BSTScatterTableBase_ForEachImpl(this, kShim);
    }
};

struct FuncRefWrapper_140201f70
{
    const FuncBase_140201f70* pFunc;
    FuncRefWrapper_140201f70(const FuncBase_140201f70& arFunc) : pFunc(&arFunc) {}
};

struct Grid_140201f70
{
    void* pUnknown00;
    GridScatterTable_140201f70 kTable;

    void ForEach(const FuncBase_140201f70& arFunc) const
    {
        FuncRefWrapper_140201f70 kWrapper(arFunc);
        kTable.ForEach(kWrapper);
    }
};

struct GridNode_140201f70
{
    void* pNode;
    Grid_140201f70* pGrid;
};

enum ForEachResult_140201f70
{
    kContinue_140201f70 = 1
};

class Lambda_140201f70
{
public:
    ForEachResult_140201f70 lambda_5d31bc06_op_call(const GridNode_140201f70& arNode) const;
};

ForEachResult_140201f70 Lambda_140201f70::lambda_5d31bc06_op_call(const GridNode_140201f70& arNode) const
{
    Callee_140201f70 kCallee(&arNode, this);
    FuncBase_140201f70 kFunc(kCallee.pCaptured0, kCallee.pCaptured1);
    if (arNode.pGrid)
        arNode.pGrid->ForEach(kFunc);
    return kContinue_140201f70;
}
}   // namespace f4m_140201f70

// @f4 0x1402027a0
// <lambda_37f697e82a4d7a17db64f1eab3aa5d4f>::operator()   workshop.cpp:2891
namespace f4m_1402027b0 {
extern uint32_t BSUntypedPointerHandle_hNull;              // the null handle value

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle_1402027b0;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
int PowerUtils_GetLogicOperation(TESObjectREFR* reference);

// Captures of the visitor passed to ExtraDataList_ForEachPowerLink.
struct Visitor_1402027b0
{
    Visitor_1402027b0(ObjectRefHandle_1402027b0& h1, uint32_t& l1, ObjectRefHandle_1402027b0& h2, uint32_t& l2) : hendpoint1(h1), linkType1(l1), hendpoint2(h2), linkType2(l2) {}
    ObjectRefHandle_1402027b0& hendpoint1;
    uint32_t& linkType1;
    ObjectRefHandle_1402027b0& hendpoint2;
    uint32_t& linkType2;
};
void ExtraDataList_ForEachPowerLink(ExtraDataList* list, Visitor_1402027b0& visitor);

struct Owner_1402027b0
{
    ObjectRefHandle_1402027b0 TESObjectREFR_GetHandle();
};

struct Target_1402027b0;
void AddUnique_f(Target_1402027b0& target, TESObjectREFR* const& reference);

// One node of the reference set (a free-list recycled scatter table).
struct SetNode_1402027b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SetNode_1402027b0* pNodes[7];           // 0x30
    int32_t used;                           // 0x68
};

struct NoOp_1402027b0
{
};

struct RefSet_1402027b0
{
    uint64_t unk00;
    uint32_t count;                         // 0x08
    uint32_t unk0C;
    SetNode_1402027b0* root;                // 0x10
    SetNode_1402027b0* freeList;            // 0x18

    bool BSTBTreePolicy_RemoveEntry(SetNode_1402027b0* node, uint32_t& found, TESObjectREFR* const& key, NoOp_1402027b0& functor);

    void Free(SetNode_1402027b0* node)
    {
        node->pNodes[0] = freeList;
        node->used = 0;
        freeList = node;
    }

    void Remove(TESObjectREFR* const& key)
    {
        SetNode_1402027b0*& rootSlot = root;
        SetNode_1402027b0* node = rootSlot;
        if (node)
        {
            uint32_t found = 0;
            NoOp_1402027b0 functor;
            bool removed = BSTBTreePolicy_RemoveEntry(node, found, key, functor);
            if (found && node->used == 0 && node->pNodes[0])
            {
                rootSlot = node->pNodes[0];
                Free(node);
            }
            count -= removed;
        }
    }
};

struct Context_1402027b0
{
    Context_1402027b0(Owner_1402027b0*& o, int32_t& f, Target_1402027b0& t, RefSet_1402027b0& s) : owner(o), force(f), target(t), set(s) {}
    Owner_1402027b0*& owner;                // 0x00
    int32_t& force;                         // 0x08
    Target_1402027b0& target;               // 0x10
    RefSet_1402027b0& set;                  // 0x18

    uint32_t lambda_37f697e8_op_call(ObjectRefHandle_1402027b0 ahChild, int aLinkType);
};


// The PDB names this <lambda_37f697e82a4d7a17db64f1eab3aa5d4f>::operator() (Workshop.cpp); a lambda cannot be named here.
uint32_t Context_1402027b0::lambda_37f697e8_op_call(ObjectRefHandle_1402027b0 ahChild, int aLinkType)
{
    if (aLinkType == 2)
    {
        NiPointer<TESObjectREFR> spconnector;
        RefHandleManager::GetSmartPointer(ahChild, spconnector);
        TESObjectREFR* connector = spconnector.m_pObject;
        if (connector)
        {
            if (TESObjectREFR_IsSpline(connector))
            {
                uint32_t linkType1 = 0;
                ObjectRefHandle_1402027b0 hendpoint2;
                uint32_t linkType2 = 0;
                ObjectRefHandle_1402027b0 hendpoint1;
                ExtraDataList* list = spconnector.m_pObject->spExtraList.pPtr;
                Visitor_1402027b0 visitor(hendpoint1, linkType1, hendpoint2, linkType2);
                ExtraDataList_ForEachPowerLink(list, visitor);
                ObjectRefHandle_1402027b0& hendpoint = hendpoint1 == owner->TESObjectREFR_GetHandle() ? hendpoint2 : hendpoint1;
                NiPointer<TESObjectREFR> spoutputItem;
                RefHandleManager::GetSmartPointer(hendpoint, spoutputItem);
                TESObjectREFR* outputItem = spoutputItem;
                if (outputItem)
                {
                    int value = PowerUtils_GetLogicOperation(outputItem);
                    if (force || value)
                    {
                        TESObjectREFR* item = outputItem;
                        AddUnique_f(target, item);
                        TESObjectREFR* key = outputItem;
                        RefSet_1402027b0& tree = set;
                        SetNode_1402027b0*& rootSlot = tree.root;
                        SetNode_1402027b0* node = rootSlot;
                        if (node)
                        {
                            uint32_t found = 0;
                            NoOp_1402027b0 functor;
                            bool removed = tree.BSTBTreePolicy_RemoveEntry(node, found, key, functor);
                            if (found && node->used == 0 && node->pNodes[0])
                            {
                                rootSlot = node->pNodes[0];
                                node->pNodes[0] = tree.freeList;
                                node->used = 0;
                                tree.freeList = node;
                            }
                            tree.count -= removed;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402027b0

// @f4 0x1402050e0
// Workshop::Budget::AddObject   workshop.cpp:5162
namespace f4m_1402050f0 {
class NiAVObject;
class ActorValueInfo;
class HandleManager;

template <uint32_t Bits1 = 21, uint32_t Bits2 = 5>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* prev = m_pObject;
            m_pObject = apObject;
            if (prev) {
                prev->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class ActorValueOwner {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

class TESForm {
public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint16_t m_field18;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t m_sink30;
    uint64_t m_sink38;
    uint64_t m_sink40;
    uint64_t m_animHolder48;
    uint64_t m_keywordForm50;
    ActorValueOwner m_avOwner;

    NiAVObject* Get3D() {
        typedef NiAVObject* (*Get3DProc)(TESObjectREFR*);
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Get3DProc>(vtable[0x460 / 8])(this);
    }
};

class Actor : public TESObjectREFR {
public:
    bool IsImmobile() const;
};

struct HandleEntry {
    uint32_t m_flags;
    uint32_t m_pad;
    BSHandleRefObject* m_object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut) {
        uint32_t raw = arHandle.m_handle.m_handle;
        if (raw == 0) {
            arOut = 0;
            return arOut.m_pObject != 0;
        }
        uint32_t index = raw & 0x1fffff;
        uint32_t age = raw & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        T* obj = entry.m_object ? static_cast<T*>(entry.m_object) : 0;
        arOut = obj;
        uint32_t flags = entry.m_flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x3e00000) != age ||
            (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index) {
            arHandle.m_handle.m_handle = 0;
            arOut = 0;
        }
        return arOut.m_pObject != 0;
    }
};

class ActorValue {
public:
    uint64_t m_entries[123];
    const ActorValueInfo* pWORKSHOP_CURRENT_TRIANGLES;
    const ActorValueInfo* pWORKSHOP_CURRENT_DRAWS;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

struct GeomVisitor {
    float* m_drawCount;
    uint32_t* m_triangleCount;
};

extern "C" void BSVisit_TraverseScenegraphGeometries(NiAVObject* apObject, GeomVisitor* apVisitor);

extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_TriangleCount;
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;

namespace Workshop {

bool IsMannequin(const TESObjectREFR* apObject);

namespace Budget {

// src: PC_PDB_2019 0x1402050f0
void AddObject(TESObjectREFR& arObject) {
    Actor* actor = (arObject.cFormType == 0x41) ? static_cast<Actor*>(&arObject) : 0;
    if (!actor || (actor->IsImmobile() && !IsMannequin(&arObject))) {
        uint32_t triangles = 0;
        NiAVObject* p3D = arObject.Get3D();

        float drawCount = 0.0f;
        GeomVisitor visitor;
        visitor.m_drawCount = &drawCount;
        visitor.m_triangleCount = &triangles;
        BSVisit_TraverseScenegraphGeometries(p3D, &visitor);

        float rounded = static_cast<float>(static_cast<int32_t>(drawCount));
        if (!(rounded - drawCount >= 0.0f)) {
            rounded += 1.0f;
        }
        float clamped = 0.0f;
        if (rounded >= clamped) {
            clamped = rounded;
        }
        Workshop_Budget_DrawCount += static_cast<uint32_t>(static_cast<int64_t>(clamped));
        Workshop_Budget_TriangleCount += triangles;

        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (spworkshop) {
            const ActorValueInfo* triAV = BSTSingletonImplicit<ActorValue>::QInstance().pWORKSHOP_CURRENT_TRIANGLES;
            spworkshop->m_avOwner.SetBaseActorValue(*triAV, static_cast<float>(Workshop_Budget_TriangleCount));
            const ActorValueInfo* drawAV = BSTSingletonImplicit<ActorValue>::QInstance().pWORKSHOP_CURRENT_DRAWS;
            spworkshop->m_avOwner.SetBaseActorValue(*drawAV, static_cast<float>(Workshop_Budget_DrawCount));
        }
    }
}

} // namespace Budget
} // namespace Workshop
}   // namespace f4m_1402050f0

// @f4 0x1402077c0
// Workshop::SetSelectedEditItem   workshop.cpp:9634
namespace f4m_1402077d0 {
extern const unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class NiAVObject;
class Actor;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    unsigned char pad_000c[4];
    void Set(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
struct OBJ_REFR { NiPoint3A Angle, Location; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* beforeGet3D[140];
        NiAVObject* (*Get3D)(TESObjectREFR*);
        void* beforeIsDead[51];
        bool (*IsDead)(Actor*,bool);
    };
    const Methods* methods() const { return *reinterpret_cast<const Methods* const*>(this); }
    NiAVObject* Get3D() { return methods()->Get3D(this); }
    char referenceComponents[0x90];
    OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
    bool IsDead(bool abNotEssential) { return methods()->IsDead(this,abNotEssential); }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
extern ObjectHandle Workshop_hPlacementItem, Workshop_hCurrentWorkshop;
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3A Workshop_EditItemLoc, Workshop_EditItemRot;
class VatsEffectControl { public: static void Disable(bool abClearTargets); };
extern void SetHightlightedItem(NiAVObject*);
extern void SetVATShaderColor(unsigned);
struct PickRefUpdateEvent {
    ObjectHandle Handle;
    bool HasChanged, ActivateDistChange, ConnectionTypeChange;
};
template<class T> class BSTEventSource { public: void Notify(const T&); };
namespace Workshop {
    bool IsReferenceWithinBuildableArea(const TESObjectREFR&,const TESObjectREFR&);
    bool WorkshopCanScrapRef(const TESObjectREFR&,bool);
    bool WorkshopCanSelectRef(const TESObjectREFR&);
    void HighlightAssignedReferences(Actor&);
    template<class T> BSTEventSource<T>& QSource();

// src: PC_PDB_2019 0x1402077d0
void SetSelectedEditItem(ObjectHandle ahRef) {
    if (ahRef.iBits == Workshop_hPlacementItem.iBits)
        return;
    Workshop_hPlacementItem = ahRef;
    NiPointer<TESObjectREFR> spref;
    ReferenceHandles::GetSmartPointer(Workshop_hPlacementItem, spref);
    VatsEffectControl::Disable(true);
    const NiPoint3 origin = NiPoint3_ZERO;
    Workshop_EditItemLoc.Set(origin);
    Workshop_EditItemRot.Set(origin);
    unsigned highlight = 0;
    if (spref.m_pObject && spref.m_pObject->Get3D()) {
        SetHightlightedItem(spref.m_pObject->Get3D());
        Workshop_EditItemLoc.Set(spref.m_pObject->data.Location);
        Workshop_EditItemRot.Set(spref.m_pObject->data.Angle);
        NiPointer<TESObjectREFR> spworkshop;
        ReferenceHandles::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (IsReferenceWithinBuildableArea(*spworkshop.m_pObject,*spref.m_pObject) &&
            WorkshopCanScrapRef(*spref.m_pObject,false) && !WorkshopCanSelectRef(*spref.m_pObject))
            highlight = 5;
    }
    SetVATShaderColor(highlight);
    if (spref.m_pObject) {
        const unsigned actorCharacter = 0x41;
        Actor* actor = spref.m_pObject->cFormType == actorCharacter ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (actor && !actor->IsDead(true))
            HighlightAssignedReferences(*actor);
    }
    PickRefUpdateEvent tempEvent;
    tempEvent.Handle = Workshop_hPlacementItem;
    tempEvent.ActivateDistChange = false;
    tempEvent.ConnectionTypeChange = false;
    tempEvent.HasChanged = true;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
}
}
}   // namespace f4m_1402077d0

// @f4 0x140208420
// Workshop::FindLocation   workshop.cpp:10262
namespace f4m_140208430 {
struct BGSLocation;
struct BGSKeyword;
struct TESObjectREFR;

struct BSHandleRefObject {
    virtual void VFunc00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR {
    uint8_t baseData[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* object;
    NiPointer() : object(0) {}
    NiPointer(T* p) : object(p) {}
    ~NiPointer() {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }
    operator T*() const { return object; }
};

struct ObjectRefHandle {
    uint32_t handle;
};

extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern const BGSKeyword* DAT_1458dffb0;

extern bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& outRef);
extern BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* ref);
extern BGSLocation* BGSLocation_FindLocationWithKeyword(BGSLocation* loc, const BGSKeyword* keyword);

static inline NiPointer<TESObjectREFR> GetWorkshopRef() {
    TESObjectREFR* ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, ptr);
    return NiPointer<TESObjectREFR>(ptr);
}

namespace Workshop {
    const BGSLocation* FindLocation();
}

// src: PC_PDB_2019 0x140208430
const BGSLocation* Workshop::FindLocation()
{
    NiPointer<TESObjectREFR> ref = GetWorkshopRef(); if (ref && TESObjectREFR_GetCurrentLocation(ref)) { return BGSLocation_FindLocationWithKeyword(TESObjectREFR_GetCurrentLocation(ref), DAT_1458dffb0); } return 0;
}
}   // namespace f4m_140208430

// @f4 0x1402084b0
// Workshop::ScrapReference   workshop.cpp:8075
namespace f4m_1402084c0 {
class ActorValueInfo;
class BGSKeyword;
class BGSLocation;
class BGSLocationRefType;
class ExtraDataList;
class HandleManager;
class TESObjectREFR;
class ActorValue {
public:
  char entries[0x340];
  ActorValueInfo *powerGenerated, *powerRadiation, *powerRequired;
};
class TESBoundObject {
public:
  char header[0x1a];
  unsigned char cFormType;
};
extern unsigned BSUntypedPointerHandle_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(unsigned v = BSUntypedPointerHandle_hNull) : value(v) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class HandleRef {
public:
  virtual ~HandleRef();
  virtual void DeleteThis() throw();
  long count;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&count);
    if (!(remaining & 1023))
      DeleteThis();
  }
};
class KeywordBase {
public:
  virtual ~KeywordBase();
  virtual bool HasKeyword(BGSKeyword *, void *) const throw();
};
class ValueOwner {
public:
  virtual ~ValueOwner();
  virtual float GetValue(ActorValueInfo *) const throw();
  virtual void Other();
  virtual float GetBaseValue(ActorValueInfo *) const throw();
};
class TESForm {
public:
  virtual ~TESForm();
  char formFields[0x12];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public HandleRef {
public:
  struct Methods {
    void *beforeDisable[0xb0];
    void (*Disable)(TESObjectREFR *);
    void *beforeDead[15];
    bool (*IsDead)(TESObjectREFR *, bool);
  };
  Methods *MethodsTable() { return *reinterpret_cast<Methods **>(this); }
  char animation[0x50 - 0x30];
  KeywordBase keywords;
  ValueOwner values;
  char reference[0xe0 - 0x60];
  TESBoundObject *baseObject;
  char loaded[0x18];
  ExtraDataList *spExtraList;
  float GetValue(ActorValueInfo *v) const { return values.GetValue(v); }
  float GetBaseValue(ActorValueInfo *v) const { return values.GetBaseValue(v); }
  Handle GetHandle() throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *p;
  NiPointer() : p(0) {}
  NiPointer(T *ref) : p(ref) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  NiPointer(const NiPointer &other) : p(other.p) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  void Set(T *v) {
    T *old = p;
    if (old != v) {
      if (v)
        _InterlockedIncrement(&v->count);
      p = v;
      if (old)
        old->Release();
    }
  }
  ~NiPointer() {
    if (p)
      p->Release();
  }
};
struct HandleEntry {
  unsigned state;
  HandleRef *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.p->count) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.p != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.p->count) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.p != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    HandleInterface;
template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};
typedef BSPointerHandleSmartPointer<
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>
    RefrPtr;
template <class T, class V> struct BSTTuple {
  T first;
  V second;
};
typedef BSTTuple<TESBoundObject *, unsigned> Reward;
struct INSTANCE_FILTER;
class ExtraPtr {
public:
  ExtraDataList *p;
  ExtraPtr() : p(0) {}
  ExtraPtr(const ExtraPtr &v) : p(v.p) {}
};
extern Handle Workshop_hCurrentWorkshop;
extern BGSKeyword *DAT_1458dffe8, *DAT_1458dff40, *DAT_1458dfde8;
extern const char *DAT_1436dc098;
extern void TESObjectREFR_AddInventoryItem(TESObjectREFR *, TESBoundObject *, ExtraPtr, unsigned,
                          TESObjectREFR *, const INSTANCE_FILTER *,
                          const TESObjectREFR *) throw();
extern void ExtraDataList_SetItemDropper(ExtraDataList *, Handle) throw();
extern BSSimpleList<Handle> *ExtraDataList_GetDroppedItemList(ExtraDataList *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
extern class TESObjectREFR *TESObjectREFR_GetLinkedRef(TESObjectREFR const *self,
                                          class BGSKeyword *apKeyword) throw();
extern bool Workshop_IsMannequin(class TESObjectREFR const *apItem) throw();
extern bool Workshop_IsDeadActor(class TESObjectREFR const *apItem) throw();
extern int TESObjectREFR_GetInventoryCount(TESObjectREFR const *self, bool abPlayableCount,
                         bool abEquippedCount) throw();
extern class Actor *Workshop_GetAshpileActor(class TESObjectREFR *apItem) throw();
extern void ExtraDataList_RemoveDroppedItemList(ExtraDataList *self) throw();
extern void TESObjectREFR_RemoveAllItems(TESObjectREFR *self,
                          class TESObjectREFR *apOtherContainer,
                          int aeReason) throw();
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern void *Workshop_QSource() throw();
extern void BSTEventSource_Notify(void *self, void *arEvent) throw();
extern void Workshop_FinishDestroyItem(void *arContext, void *arspRefr,
                          bool aRemovingAttachedWire) throw();
extern bool Workshop_FreeBuild() throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();
extern void Workshop_FindAndRemoveHolotapeFromTerminal(class TESObjectREFR &arRef) throw();
extern class TESObjectREFR *ExtraDataList_GetLinkedRef(ExtraDataList const *self,
                                          class BGSKeyword *apKeyword,
                                          bool abWarn) throw();
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR *self, class TESObjectREFR *apRef,
                          class BGSKeyword *apKeyword) throw();
extern class BGSLocationRefType *
TESObjectREFR_GetBaseLocationRefType(TESObjectREFR const *self) throw();
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self) throw();
extern void BGSLocation_AddNewSpecialRef(BGSLocation *self, class TESObjectREFR *apRef,
                          class BGSLocationRefType *apLRT) throw();
extern bool TESObjectREFR_IsSpline(TESObjectREFR const *self) throw();
extern class ActorValue &BSTSingletonImplicit_QInstance() throw();
extern void Workshop_CalculatePowerRating(class TESObjectREFR const &arWorkshop) throw();
extern void Workshop_RecalculateResources(class TESObjectREFR &arWorkshop) throw();
extern void Workshop_Budget_RemoveObject(class TESObjectREFR &arObject) throw();
extern void *Workshop_QSource_2() throw();
extern void BSTEventSource_Notify_2(void *self, void *arEvent) throw();
extern void Workshop_DeleteWorkshopItem(class TESObjectREFR *apRefr) throw();
extern void VatsEffectControl_Disable(bool abClearTargets) throw();
extern void Workshop_RefillSharedWorkshopContainer() throw();
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *p;
    Iterator(T *v) : p(v) {}
    T &operator*() const { return *p; }
    bool operator!=(const Iterator &v) const { return p != v.p; }
    void operator++() { ++p; }
  };
  Iterator begin() { return !size ? 0 : static_cast<T *>(data); }
  Iterator end() { return !size ? 0 : static_cast<T *>(data) + size; }
};
typedef BSTArray<Reward, BSTArrayHeapAllocator> Rewards;
class ScrapRewards : public BSTArray<Reward, BSScrapArrayAllocator> {
public:
  ScrapRewards() { BSTArrayBase_ctor(this); }
  ~ScrapRewards() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct CollectRewards {
  ScrapRewards &rewards;
};
extern void Workshop_ForEachScrapRewardItem(TESObjectREFR *, unsigned, CollectRewards &) throw();
static inline float GetRequiredPower(TESObjectREFR *ref) {
  return ref->GetValue(BSTSingletonImplicit_QInstance().powerRequired);
}
static inline float GetRadiatedPower(TESObjectREFR *ref) {
  return ref->GetBaseValue(BSTSingletonImplicit_QInstance().powerRadiation);
}
static inline float GetGeneratedPower(TESObjectREFR *ref) {
  return ref->GetBaseValue(BSTSingletonImplicit_QInstance().powerGenerated);
}
namespace Workshop {
struct ContextData;
struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemDestroyedEvent(TESObjectREFR *w, TESObjectREFR *i)
      : workshop(w), item(i) {}
};
struct ItemScrappedEvent {};
// src: PC_PDB_2019 0x1402084c0
void ScrapReference(const ContextData &arContext, RefrPtr &arspScrapRef,
                    Rewards *apRewardsA) {
  NiPointer<TESObjectREFR> spworkshop;
  HandleInterface::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
  NiPointer<TESObjectREFR> spworkshopContainer;

  if (spworkshop.p) {
    if (spworkshop.p->baseObject->cFormType == 0x1f) {
      HandleInterface::GetSmartPointer(spworkshop.p->GetHandle(),
                                       spworkshopContainer);
    } else {
      TESObjectREFR *linked = TESObjectREFR_GetLinkedRef(spworkshop.p, DAT_1458dffe8);
      spworkshopContainer.Set(linked);
    }
    if (spworkshopContainer.p &&
        (Workshop_IsMannequin(arspScrapRef.p) || Workshop_IsDeadActor(arspScrapRef.p) ||
         arspScrapRef.p->baseObject->cFormType == 0x1f) &&
        TESObjectREFR_GetInventoryCount(arspScrapRef.p, true, false)) {
      TESObjectREFR *item = arspScrapRef.p;
      Actor *ash = Workshop_GetAshpileActor(item);
      if (ash)
        item = ash;
      BSSimpleList<Handle> *list = ExtraDataList_GetDroppedItemList(item->spExtraList);
      if (list) {
        auto node = list;
        while (node && (node->m_pkNext || node->m_item.value)) {
          NiPointer<TESObjectREFR> spdropref;
          HandleInterface::GetSmartPointer(
              static_cast<const Handle &>(node->m_item), spdropref);
          if (spdropref.p)
            ExtraDataList_SetItemDropper(spdropref.p->spExtraList, Handle());
          node = node->m_pkNext;
        }
        ExtraDataList_RemoveDroppedItemList(item->spExtraList);
      }
      TESObjectREFR_RemoveAllItems(item, spworkshopContainer.p, 0);
      if (DAT_1436dc098 && *DAT_1436dc098)
        SendHUDMessage_ShowHUDMessage(DAT_1436dc098, 0, true, true);
    }
  }
  arspScrapRef.p->MethodsTable()->Disable(arspScrapRef.p);
  ItemScrappedEvent scrapped;
  BSTEventSource_Notify(Workshop_QSource(), &scrapped);
  Workshop_FinishDestroyItem((void *)&arContext, &arspScrapRef, false);
  if (spworkshopContainer.p) {
    if (!Workshop_FreeBuild()) {
      if (apRewardsA) {
        for (const auto &entry : *apRewardsA)
          TESObjectREFR_AddInventoryItem(spworkshopContainer.p, entry.first, ExtraPtr(),
                        entry.second, 0, 0, 0);
      } else {
        ScrapRewards rewardsA;
        TESObjectREFR *item = arspScrapRef.p;
        if (!Workshop_FreeBuild()) {
          CollectRewards collect = {rewardsA};
          Workshop_ForEachScrapRewardItem(item, 0, collect);
        }
        for (const auto &entry : rewardsA)
          TESObjectREFR_AddInventoryItem(spworkshopContainer.p, entry.first, ExtraPtr(),
                        entry.second, 0, 0, 0);
      }
    }
    Workshop_FindAndRemoveHolotapeFromTerminal(*arspScrapRef.p);
  }
  TESObjectREFR *item = arspScrapRef.p;
  Actor *actor = item->cFormType == 0x41 ? static_cast<Actor *>(item) : 0;
  bool canUnlink = true;
  if (actor)
    canUnlink = !item->MethodsTable()->IsDead(item, true);
  if (canUnlink) {
    TESObjectREFR *linked =
        ExtraDataList_GetLinkedRef(item->spExtraList, DAT_1458dff40, true);
    if (linked && DAT_1458dfde8 &&
        linked->keywords.HasKeyword(DAT_1458dfde8, 0)) {
      item = arspScrapRef.p;
      TESObjectREFR_SetLinkedRef(item, 0, DAT_1458dff40);
      if (spworkshop.p && TESObjectREFR_GetBaseLocationRefType(item))
        BGSLocation_AddNewSpecialRef(TESObjectREFR_GetCurrentLocation(spworkshop.p), item, 0);
    }
  }
  if (spworkshop.p &&
      (TESObjectREFR_IsSpline(arspScrapRef.p) || GetRequiredPower(arspScrapRef.p) > 0 ||
       GetRadiatedPower(arspScrapRef.p) > 0 ||
       GetGeneratedPower(arspScrapRef.p) > 0)) {
    Workshop_CalculatePowerRating(*spworkshop.p);
    Workshop_RecalculateResources(*spworkshop.p);
  }
  Workshop_Budget_RemoveObject(*arspScrapRef.p);
  {
    ItemDestroyedEvent event(spworkshop.p, arspScrapRef.p);
    BSTEventSource_Notify_2(Workshop_QSource_2(), &event);
  }
  Workshop_DeleteWorkshopItem(arspScrapRef.p);
  VatsEffectControl_Disable(true);
  Workshop_RefillSharedWorkshopContainer();
}
} // namespace Workshop
}   // namespace f4m_1402084c0

// @f4 0x140208aa0
// Workshop::ToggleDropMode   workshop.cpp:9920
namespace f4m_140208ab0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140208ab0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140208ab0SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::SetAngleOnReferenceX)
    void SetAngleOnReferenceX(float afAngle);
    // src: f4decomp_symbols.json (TESObjectREFR::SetAngleOnReferenceY)
    void SetAngleOnReferenceY(float afAngle);

    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140208ab0Array<void*> actorValueSinks;
    Unknown140208ab0Array<void*> actorValuePendingRegisters;
    Unknown140208ab0Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140208ab0SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Whether workshop items are dropped instead of placed.
extern bool Workshop_bDropMode;

// The workshop item being placed.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hPlacementItem;

namespace Workshop {
void ToggleDropMode();
}

// Switches drop mode and levels the item being placed.
// src: PC_PDB_2019 0x140208ab0
void Workshop::ToggleDropMode()
{
    Workshop_bDropMode = !Workshop_bDropMode;
    NiPointer<TESObjectREFR> spworkshopItem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spworkshopItem);
    if (spworkshopItem) {
        spworkshopItem->SetAngleOnReferenceX(0.0f);
        spworkshopItem->SetAngleOnReferenceY(0.0f);
    }
}
}   // namespace f4m_140208ab0

// @f4 0x140208b20
// Workshop::HighlightPowerConnections   workshop.cpp:9951
namespace f4m_140208b30 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle { public: uint32_t m_uiHandleValue; };

template <class T, class U>
class BSPointerHandle { public: U m_Handle; };

class HandleManager;

struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR
{
public:
    char pad000[0x20];
    HandleRefObject handleRef;              // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            HandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct GridCell;
struct TESObjectCELL
{
    char pad000[0x40];
    uint16_t sCellFlags;        // 0x40
    uint16_t sCellGameFlags;
    uint8_t cCellState;         // 0x44
};

struct GridCell { TESObjectCELL* pCell; };

class GridCellArray
{
public:
    GridCell* Get(uint32_t x, uint32_t y) const;
    char pad[0x10];
    uint32_t length;            // 0x10
};

struct TES
{
    char pad[0x18];
    GridCellArray* gridCells;   // 0x18
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hFirstPowerConnection;
extern TES* tes_f;

struct HighlightConnectionsFunc_140208b30
{
    NiPointer<TESObjectREFR>* sproot;
};

void TESObjectCELL_ForEachReference_2(TESObjectCELL* cell, HighlightConnectionsFunc_140208b30* func);

namespace Workshop { void HighlightPowerConnections(TESObjectCELL* apCell); }

// src: PC_PDB_2019 0x140208b30
void Workshop::HighlightPowerConnections(TESObjectCELL* apCell)
{
    NiPointer<TESObjectREFR> sproot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hFirstPowerConnection, sproot);
    HighlightConnectionsFunc_140208b30 highlightConnectionsFunc = { &sproot };
    if (apCell && (apCell->sCellFlags & 1))
    {
        TESObjectCELL_ForEachReference_2(apCell, &highlightConnectionsFunc);
    }
    else
    {
        GridCellArray* grid = tes_f->gridCells;
        for (uint32_t x = 0; x < grid->length; ++x)
        {
            for (uint32_t y = 0; y < grid->length; ++y)
            {
                TESObjectCELL* cell = grid->Get(x, y)->pCell;
                if (cell && cell->cCellState == 8)
                    TESObjectCELL_ForEachReference_2(cell, &highlightConnectionsFunc);
            }
        }
    }
}
}   // namespace f4m_140208b30

// @f4 0x14020b6d0
// Workshop::CancelActiveEdit   workshop.cpp:13568
namespace f4m_14020b6e0 {
class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

extern uint32_t BSUntypedPointerHandle_hNull;

template <int INDEX_BITS, int AGE_SHIFT> class BSUntypedPointerHandle {};

template <class T, class T_Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle() : m_handle(BSUntypedPointerHandle_hNull) {}

    uint32_t m_handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class HandleManager;

template <class T, class T_Manager> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;

template <class T, class Allocator> uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item);

class ExtraDataList;

template <class T> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }
    operator T*() const { return m_ptr; }

    T* m_ptr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const;
    void SetAngleOnReference(const NiPoint3& angle);
    void SetLocationOnReference(const NiPoint3& location);
    void SetAngleOnReferenceZ(float angleZ);
    ObjectRefHandle GetHandle();
    void GetTransform(NiTransform& transform) const;

    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> extraList;
};

class DynamicNavmesh;
extern DynamicNavmesh* DAT_1458e0ae8;

class DynamicNavmesh {
public:
    static DynamicNavmesh* GetSingleton() { return DAT_1458e0ae8; }
    void UpdateNavmeshTransformsForObject(const TESObjectREFR* const ref, const NiTransform& transform, uint8_t layer);
};

class VatsEffectControl {
public:
    static void Disable(bool instant);
};

template <class Event> class BSTEventSource {
public:
    void Notify(const Event& event);
};

struct RefFoundFunctor {
    bool* found;
    uint32_t* count;
};

void ExtraDataList_ForEachLinkedRefChild_2(ExtraDataList* list, RefFoundFunctor& functor, TESForm* form);

namespace Workshop {
struct ContextData;

struct PlacementItemData {
    void Clear();
};

struct ItemMovedEvent {
    ItemMovedEvent(TESObjectREFR* workshop, TESObjectREFR* item) : workshopRef(workshop), itemRef(item) {}

    NiPointer<TESObjectREFR> workshopRef;
    NiPointer<TESObjectREFR> itemRef;
};

template <class Event> BSTEventSource<Event>& QSource();

bool UpdateAttachedSplines(const ContextData& context, TESObjectREFR* ref);
void CheckSnappedPowerConnections(const ContextData& context, TESObjectREFR& ref, const PlacementItemData& item);
bool PlaceCurrentReference(const ContextData& context);
void RevertMovingStackedItems();
uint8_t GetNavmeshLayer(TESObjectREFR* const ref);
void SetFurnitureUsed(TESObjectREFR& ref, bool used);
void CancelActiveEdit(const ContextData& context);
}  // namespace Workshop

extern bool Workshop_bSplineIntersecting;
extern bool Workshop_InternalPlacementStatus;
extern bool Workshop_bActiveEdit;
extern bool Workshop_MultiSelect;
extern uint32_t Workshop_LastPlacedSplineConnectionType;
extern uint32_t Workshop_EditSplineConnectionType;
extern uint32_t Workshop_CurrentPowerConnectionType;
extern uint32_t Workshop_FirstPowerConnectionType;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionAndMakeStaticItemsA;
extern TESForm* DAT_1458df790;
extern ObjectRefHandle Workshop_hPlacementItem;
extern uint32_t Workshop_hLastPlacedSplineMarker;
extern uint32_t Workshop_hEditSplineConnection;
extern uint32_t Workshop_hCurrentPowerConnection;
extern uint32_t Workshop_hFirstPowerConnection;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern NiPoint3 Workshop_EditItemLoc;
extern NiPoint3 Workshop_EditItemRot;
extern NiPoint3 Workshop_PlacementItemTranslLS;
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14020b6e0
void Workshop::CancelActiveEdit(const ContextData& context)
{
    Workshop_InternalPlacementStatus = false;
    NiPointer<TESObjectREFR> ref;
    RefHandleManager::GetSmartPointer(Workshop_hPlacementItem, ref);
    if (ref && Workshop_hPlacementItem.m_handle != BSUntypedPointerHandle_hNull && Workshop_bActiveEdit) {
        if (!Workshop_MultiSelect) {
            if (!ref->IsSpline()) {
                ref->SetAngleOnReference(Workshop_EditItemRot);
                float angleZ = Workshop_EditItemRot.z;
                ref->SetLocationOnReference(Workshop_EditItemLoc);
                ref->SetAngleOnReferenceZ(angleZ);
                AddUnique(Workshop_UpdatePositionAndMakeStaticItemsA, ref->GetHandle());
                UpdateAttachedSplines(context, ref);
                CheckSnappedPowerConnections(context, *ref, Workshop_CurrentPlacementItemData);
            } else {
                Workshop_bSplineIntersecting = false;
                Workshop_hCurrentPowerConnection = Workshop_hEditSplineConnection;
                Workshop_CurrentPowerConnectionType = Workshop_EditSplineConnectionType;
                Workshop_hFirstPowerConnection = Workshop_hLastPlacedSplineMarker;
                Workshop_FirstPowerConnectionType = Workshop_LastPlacedSplineConnectionType;
                PlaceCurrentReference(context);
            }
        }
        bool found;
        memset(&found, 0, sizeof(found));
        uint32_t count = 0;
        if (DAT_1458df790) {
            ExtraDataList* list = ref->extraList;
            RefFoundFunctor functor = {&found, &count};
            ExtraDataList_ForEachLinkedRefChild_2(list, functor, DAT_1458df790);
        }
        RevertMovingStackedItems();
        Workshop_MultiSelect = false;
        NiTransform transform;
        ref->GetTransform(transform);
        DynamicNavmesh::GetSingleton()->UpdateNavmeshTransformsForObject(ref, transform, GetNavmeshLayer(ref));
        SetFurnitureUsed(*ref, false);
        Workshop_hPlacementItem.m_handle = BSUntypedPointerHandle_hNull;
        NiPointer<TESObjectREFR> workshopRef;
        RefHandleManager::GetSmartPointer(Workshop_hCurrentWorkshop, workshopRef);
        if (workshopRef) {
            ItemMovedEvent event(workshopRef, ref);
            QSource<ItemMovedEvent>().Notify(event);
        }
    }
    Workshop_PlacementItemTranslLS.x = NiPoint3_ZERO.x;
    Workshop_PlacementItemTranslLS.z = NiPoint3_ZERO.z;
    Workshop_PlacementItemTranslLS.y = 300.0f;
    VatsEffectControl::Disable(true);
    Workshop_CurrentPlacementItemData.Clear();
    Workshop_bActiveEdit = false;
}
}   // namespace f4m_14020b6e0

// @f4 0x14020e1e0
// Workshop::DestroySharedWorkshopContainer   workshop.cpp:5715
namespace f4m_14020e1f0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown14020e1f0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown14020e1f0SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown14020e1f0Array<void*> actorValueSinks;
    Unknown14020e1f0Array<void*> actorValuePendingRegisters;
    Unknown14020e1f0Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown14020e1f0SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The container that workshop items share.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hSharedWorkshopContainer;

// src: f4decomp_symbols.json (SetReferenceWantsDelete)
void SetReferenceWantsDelete(TESObjectREFR* apRef, bool abWantsDelete);

// Deletes objects when it is safe to.  src: f4decomp_symbols.json (DeferredDeleter::Add)
namespace DeferredDeleter {
void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef);
}

namespace Workshop {
void DestroySharedWorkshopContainer();
}

// Marks the shared workshop container for deletion and queues it for the deferred deleter.
// src: PC_PDB_2019 0x14020e1f0
void Workshop::DestroySharedWorkshopContainer()
{
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hSharedWorkshopContainer, spcontainer);
    if (spcontainer) {
        SetReferenceWantsDelete(spcontainer, true);
        DeferredDeleter::Add(Workshop_hSharedWorkshopContainer);
    }
}
}   // namespace f4m_14020e1f0

// @f4 0x14020e380
// Workshop::ProcessResourceRecalculations   workshop.cpp:5811
namespace f4m_14020e390 {
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  uint32_t formFlags;
  uint32_t formID;
  uint16_t inGameFormFlags;
  uint8_t formType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator : BSTArrayIteratorBase {
    iterator(T *apCurrent) : pCurrent(apCurrent) {}
    T &operator*() const { return *pCurrent; }
    iterator &operator++() {
      ++pCurrent;
      return *this;
    }
    bool operator!=(const iterator &arRhs) const { return pCurrent != arRhs.pCurrent; }
    T *pCurrent;
  };
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return iterator(last);
  }
  void Clear() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
};

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};

extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern BSTArray<ObjectRefHandle> Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float DAT_145b5b6d0;
extern ObjectRefHandle Workshop_RecalculateResourcesCurrentlyProcessing;
extern ObjectRefHandle BSUntypedPointerHandle_hNull;

namespace Workshop {
void RecalculateResources(TESObjectREFR &arWorkshop);

// src: PC_PDB_2019 0x14020e390
void ProcessResourceRecalculations() {
  Workshop_RecalculateResourcesALock.LockForWrite();
  if (Workshop_RecalculateResourcesA.size) {
    if (Workshop_RecalculateResourcesTimer > 0.0f) {
      Workshop_RecalculateResourcesTimer -= DAT_145b5b6d0;
      Workshop_RecalculateResourcesALock.UnlockWrite();
      return;
    }
    for (ObjectRefHandle &rHandle : Workshop_RecalculateResourcesA) {
      NiPointer<TESObjectREFR> spworkshop;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rHandle, spworkshop);
      if (spworkshop) {
        Workshop_RecalculateResourcesCurrentlyProcessing = rHandle;
        RecalculateResources(*spworkshop);
        Workshop_RecalculateResourcesCurrentlyProcessing = BSUntypedPointerHandle_hNull;
      }
    }
    Workshop_RecalculateResourcesA.Clear();
    Workshop_RecalculateResourcesTimer = 0.0f;
  }
  Workshop_RecalculateResourcesALock.UnlockWrite();
}
} // namespace Workshop
}   // namespace f4m_14020e390

// @f4 0x14020e5c0
// Workshop::QueueDropUnsupportedItem   workshop.cpp:5862
namespace f4m_14020e5d0 {
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle() : handle(0) {}
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) : Handle(o) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0 - 0x30];
    NiPoint3 location;
    RefHandle GetHandle() throw();
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5> >&, NiPointer<T>&) throw();
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5>>& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() throw() {}
};

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *p;
  BSTArrayIterator(T *a) throw() : p(a) {}
  bool operator!=(const BSTArrayIterator &o) const throw() { return p != o.p; }
  BSTArrayIterator &operator++() throw() {
    ++p;
    return *this;
  }
  T &operator*() const throw() { return *p; }
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* buffer() const { return static_cast<T*>(this->data); }
    BSTArrayIterator<T> begin() const { T* p = buffer(); if (!size) p = 0; return p; }
    BSTArrayIterator<T> end() const { T* p = 0; if (size) p = buffer() + size; return p; }
    unsigned Find(const T& value) const {
        unsigned found = ~0u;
        unsigned i = 0;
        if (size) {
            const T* cursor = buffer();
            do {
                if (found != ~0u) break;
                if (cursor->handle == value.handle) found = i;
                ++cursor;
            } while (++i < size);
        }
        return found;
    }
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<A> alloc(this);
        unsigned index = AddUninitialized(alloc, this->capacity, sizeof(T));
        new (buffer() + index) T(value);
    }
    void Insert(unsigned index, const T& value) {
        BSTArrayAllocatorFunctor<A> alloc(this);
        if (InsertUninitialized(alloc, buffer(), this->capacity, index, sizeof(T)))
            new (buffer() + index) T(value);
    }
};
extern BSSpinLock Workshop_UnsupportedItemsALock;
extern BSTArray<RefHandle,BSTArrayHeapAllocator> Workshop_DropUnsupportedItemsA;
namespace Workshop {
// src: PC_PDB_2019 0x14020e5d0
void QueueDropUnsupportedItem(TESObjectREFR& arChild) {
    BSAutoLock<BSSpinLock> guard(Workshop_UnsupportedItemsALock);
    if (Workshop_DropUnsupportedItemsA.size && Workshop_DropUnsupportedItemsA.Find(arChild.GetHandle()) == -1) {
        float height = arChild.location.z;
        unsigned index = 0;
        for (RefHandle& item : Workshop_DropUnsupportedItemsA) {
            NiPointer<TESObjectREFR> spitem;
            BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(item, spitem);
            if (spitem.ptr && !(height > spitem.ptr->location.z)) {
                Workshop_DropUnsupportedItemsA.Insert(index, arChild.GetHandle());
                return;
            }
            ++index;
        }
    }
    Workshop_DropUnsupportedItemsA.Add(arChild.GetHandle());
}
}
}   // namespace f4m_14020e5d0

// @f4 0x14020eb20
// Workshop::RevertMovingStackedItems   workshop.cpp:5978
namespace f4m_14020eb30 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void SetAngleOnReference(const NiPoint3 &arPoint);
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReferenceZ(float afz);
  BSPointerHandle<TESObjectREFR> GetHandle();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  char itemData[0x48];
  RefHandle hItem;
  char pad[0xc];
};
extern HeapArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern HeapArray<RefHandle> Workshop_MovingStackedWiresA;
extern HeapArray<RefHandle> Workshop_UpdatePositionAndMakeStaticItemsA;
extern unsigned AddUnique_2(HeapArray<RefHandle> &arArray, const RefHandle &arValue);

namespace Workshop {
void SetFurnitureUsed(TESObjectREFR &arFurniture, bool aUsed);
void RevertMovingStackedItems();
}

// src: PC_PDB_2019 0x14020eb30
void Workshop::RevertMovingStackedItems() {
  for (MovingStackedItem &item : Workshop_MovingStackedItemsA) {
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      spitemRef->SetAngleOnReference(item.angle);
      float fz = item.angle.z;
      spitemRef->SetLocationOnReference(item.location);
      spitemRef->SetAngleOnReferenceZ(fz);
      AddUnique_2(Workshop_UpdatePositionAndMakeStaticItemsA, spitemRef->GetHandle());
      SetFurnitureUsed(*spitemRef, false);
    }
  }
  Workshop_MovingStackedItemsA.Clear();
  for (RefHandle &handle : Workshop_MovingStackedWiresA) {
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    if (spitem)
      spitem->Enable(true);
  }
  Workshop_MovingStackedWiresA.Clear();
}
}   // namespace f4m_14020eb30

// @f4 0x140210470
// <lambda_9dd53f435761f75dd06d2f19eb9ccc45>::operator()   workshop.cpp:6398
namespace f4m_140210480 {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x47];
    uint32_t* m50;
    uint8_t pad58[0x8];
    uint32_t m60;
    uint8_t pad64[0x4];
    float fCapacity;
    float fLoad;

    bool empty() const { return m60 == 0; }
    uint32_t* begin() const { return empty() ? 0 : m50; }
    uint32_t* end() const { return empty() ? 0 : m50 + m60; }
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(bool);
};

extern unsigned char DAT_142c66888[];
void BSTBTreePolicy_dtor(void*);
bool BSTBTreePolicy_SetAtImpl(void*, void*, void*);
void* TESForm_GetFormByNumericID(int);
void BSTScatterTableBase_ForEachImpl_2(void*, void*);
void BSTBTreePolicy_IterateNode(void*, void*);
void BSTBTreePolicy_IterateNode_2(void*, void*);
void PowerUtils_PowerGrid_GatherAndCachePowered(void*, void*);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

struct SetT
{
    void* m0;
    int m8;
    int mc;
    void* m10;
    void* m18;

    SetT()
    {
        BSTObjectArenaScrapAllocBase_ctor(this);
        m8 = 0;
        mc = 6;
        m10 = 0;
        m18 = 0;
        Object* entry = (Object*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
        entry->m68 = 0;
        entry->m30 = 0;
        m10 = entry;
    }

    ~SetT()
    {
        BSTBTreePolicy_dtor(this);
    }
};

struct FnObj
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

struct Lambda
{
    void* m0;

    int lambda_9dd53f43_op_call(Object2* apGrid) const;
};

int Lambda::lambda_9dd53f43_op_call(Object2* apGrid) const
{
    if (apGrid != 0)
    {
        SetT poweredBeforeSet;
        FnObj functor;
        void* form;
        void* func;
        for (uint32_t id : *apGrid)
        {
            form = TESForm_GetFormByNumericID(id);
            if (form != 0)
            {
                BSTBTreePolicy_SetAtImpl(&poweredBeforeSet, &form, &form);
            }
        }
        functor.m0 = (void*)DAT_142c66888;
        apGrid->fCapacity = 0.0f;
        apGrid->fLoad = 0.0f;
        functor.m8 = apGrid;
        functor.m18 = &functor;
        form = &functor;
        BSTScatterTableBase_ForEachImpl_2(&apGrid->m8, &form);
        if (functor.m18 != 0)
        {
            ((Object4*)functor.m18)->vf4(functor.m18 != (void*)&functor);
        }
        SetT poweredAfterSet;
        PowerUtils_PowerGrid_GatherAndCachePowered(apGrid, &poweredAfterSet);
        form = m0;
        void* node = poweredBeforeSet.m10;
        functor.m0 = &poweredAfterSet;
        functor.m8 = &form;
        func = &functor;
        if (node != 0)
        {
            BSTBTreePolicy_IterateNode_2(node, &func);
        }
        node = poweredAfterSet.m10;
        functor.m0 = &poweredBeforeSet;
        functor.m8 = &form;
        func = &functor;
        if (node != 0)
        {
            BSTBTreePolicy_IterateNode(node, &func);
        }
    }
    return 1;
}
}   // namespace f4m_140210480

// @f4 0x1402118d0
// <lambda_73129c84541bfde391f8dbef643cbd40>::operator()   workshop.cpp:7057
namespace f4m_1402118e0 {
// src: modding community, form type IDs
enum WorkshopFormType {
    Keyword = 4,
    FormList = 0x5e,
    ConstructibleObject = 0x8f
};

namespace BSContainer {
// src: PC_PDB_2019, container callback result
enum ForEachResult { Stop, Continue };
}

class BGSListForm : public TESForm {
public:
    // src: PC_PDB_2019
    TESForm* GetItemAtIndex(unsigned int index);
    unsigned int QSizeOfArray() const;
};

// src: PC_PDB_2019, the const iterator returned by BSTArray
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}

    const T& operator*() const { return *element; }
    BSTArrayConstIterator operator+(size_t count) const
    {
        return BSTArrayConstIterator(element + count);
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    const T* element;
};

// src: RTTI and shared array layout
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }

    // src: PC_PDB_2019, visit the elements until the callback stops
    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visitor) const
    {
        for (auto current = begin(), last = end(); current != last; ++current) {
            if (visitor(*current) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    // src: reasoned name, append an element to the heap array
    void Add(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* slot = static_cast<T*>(data) + index;
            if (slot)
                *slot = item;
        }
    }
};

struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;
class TESObjectList;

// src: modding community, event-source layout
template <class Event>
struct BSTEventSource {
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community, partial layout through the constructible object array
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent> {
public:
    bool singletonInitialized;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[ConstructibleObject + 1];
};

class BGSConstructibleObject;
namespace Workshop {
// src: PC_PDB_2019 class name, members named for their use in the menu tree
class WorkshopMenuNode {
public:
    WorkshopMenuNode();
    ~WorkshopMenuNode();
    bool CheckForValidChildren(BGSListForm* list);

    // src: reasoned names, node allocation and destruction use the default heap
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* storage)
    {
        MemoryManager::Instance().Deallocate(storage, false);
    }

    TESForm* keyword;
    WorkshopMenuNode* parent;
    BSTArray<WorkshopMenuNode*> children;
    BGSConstructibleObject* recipe;
    BGSConstructibleObject* sourceRecipe;
    TESForm* object;
    unsigned int uniqueID;
    unsigned short depth;
    unsigned short childIndex;
    bool selected;
};
}

using Workshop::WorkshopMenuNode;

// src: reasoned names for the menu-building captures

struct RecipeVisitor {
    RecipeVisitor(TESForm*& keyword, bool& show, WorkshopMenuNode*& child, unsigned short& depth)
        : keyword(keyword), show(show), child(child), depth(depth) {}

    // the inner lambda's out-of-line body (no decorated name in the map)
    BSContainer::ForEachResult lambda_5fc654ea_op_call(TESForm* recipe) const;

    BSContainer::ForEachResult operator()(TESForm* recipe) const
    {
        return recipe ? lambda_5fc654ea_op_call(recipe) : BSContainer::Continue;
    }

    TESForm*& keyword;
    bool& show;
    WorkshopMenuNode*& child;
    unsigned short& depth;
};

struct FormListVisitor {
    FormListVisitor(WorkshopMenuNode* parent, unsigned short& depth) : parent(parent), depth(depth) {}

    WorkshopMenuNode* parent;
    unsigned short& depth;
};

// src: PC_PDB_2019
void* AllocateDefaultAlignedBytes(size_t size);
extern TESDataHandler* DAT_1458cf080; // pinstanceS
extern unsigned int uiUniqueID_f; // uiUniqueID
void BGSListForm_ForEachInList(BGSListForm* list, const FormListVisitor& visitor);


class lambda_73129c84541bfde391f8dbef643cbd40 {
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    WorkshopMenuNode* parent;
    unsigned short& depth;
};

// src: PC_PDB_2019 0x1402118e0
BSContainer::ForEachResult lambda_73129c84541bfde391f8dbef643cbd40::operator()(TESForm* apForm) const
{
    if (apForm) {
        const unsigned int formType = apForm->cFormType;
        if (formType != Keyword) {
            if (formType == FormList) {
                BGSListForm* list = static_cast<BGSListForm*>(apForm);
                if (list->QSizeOfArray() && parent->CheckForValidChildren(list)) {
                    TESForm* keyword = list->GetItemAtIndex(0);
                    if (keyword && keyword->cFormType == Keyword) {
                        WorkshopMenuNode* child = ::new (AllocateDefaultAlignedBytes(sizeof(WorkshopMenuNode))) WorkshopMenuNode;
                        const unsigned int uniqueID = uiUniqueID_f + 1;
                        child->keyword = keyword;
                        child->uniqueID = uniqueID;
                        uiUniqueID_f = uniqueID;
                        child->parent = parent;
                        child->depth = depth;
                        child->childIndex = static_cast<unsigned short>(parent->children.size);
                        parent->children.Add(child);

                        unsigned short nextDepth = static_cast<unsigned short>(depth + 1);
                        BGSListForm_ForEachInList(list, FormListVisitor(child, nextDepth));
                    }
                }
            }
        } else {
            if (apForm != parent->keyword) {
                bool bshow = false;
                WorkshopMenuNode* pchild = new WorkshopMenuNode;
                const unsigned int uniqueID = uiUniqueID_f + 1;
                pchild->uniqueID = uniqueID;
                uiUniqueID_f = uniqueID;

                DAT_1458cf080->formArrays[ConstructibleObject].ForEach(RecipeVisitor(apForm, bshow, pchild, depth));

                if (bshow) {
                    pchild->keyword = apForm;
                    pchild->parent = parent;
                    pchild->depth = depth;
                    pchild->childIndex = static_cast<unsigned short>(parent->children.size);
                    parent->children.Add(pchild);
                } else {
                    delete pchild;
                }
            }

        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1402118e0

// @f4 0x140211ce0
// <lambda_4835b2d0aa8797c0bfe721fd3aa8e789>::operator()   workshop.cpp:7109
namespace f4m_140211cf0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSConstructibleObject;
class BGSKeyword;
class BGSKeyword : public TESForm {};
class BGSListForm : public TESForm
{
public:
    int GetItemIndex(const TESForm*) const;
};
class TESFullName
{
public:
    static const char* GetFullName(const TESForm*);
};

// Fields used by the recipe and source-list comparisons in 0x140221670.
class BGSConstructibleObject
{
public:
    unsigned char unknown00[0x60];
    TESForm* pCreatedObject;
    unsigned char unknown68[10];
    unsigned short priority;
};


// src: PDB 1.10.155 (the game's global new over the memory manager; kept copy 0x1400030d0)
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray::Insert, kept copies e.g. 0x140bb5d00)
    bool Insert(unsigned int auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        if (!InsertUninitialized(kFunctor, this->data, this->capacity, auiIndex, sizeof(T)))
            return false;
        new (static_cast<T*>(this->data) + auiIndex) T(arItem);
        return true;
    }
};

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, 0x50 bytes); a private copy of the flag-only Workshop_WorkshopMenuNode.h
    // with the constructor's body (the game inlines it here; kept copy 0x1402367f0)
    class WorkshopMenuNode
    {
    public:
        WorkshopMenuNode() : pFilterKeyword(0), pParent(0), pRecipe(0), pSourceFormListRecipe(0), pForm(0), uiUniqueID(0xFFFFFFFF), uiRow(0), uiColumn(0), bSelected(false) {}

        BGSKeyword* pFilterKeyword;   // 0x0
        WorkshopMenuNode* pParent;   // 0x8
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;   // 0x10
        BGSConstructibleObject* pRecipe;   // 0x28
        BGSConstructibleObject* pSourceFormListRecipe;   // 0x30
        TESForm* pForm;   // 0x38
        unsigned int uiUniqueID;   // 0x40
        unsigned short uiRow;   // 0x44
        unsigned short uiColumn;   // 0x46
        bool bSelected;   // 0x48
    };
}

using Workshop::WorkshopMenuNode;

extern unsigned int uiUniqueID_f;   // the last menu node unique ID (no map name)

// src: PC_PDB_2019 (<lambda_2225447fb66634e855bb228ad83b0164>: the node sort order)
class lambda_2225447fb66634e855bb228ad83b0164
{
public:
    lambda_2225447fb66634e855bb228ad83b0164() {}

    static void CopyName(char (&buffer)[1024], const WorkshopMenuNode* node)
    {
        if (node->pRecipe)
        {
            const char* name = TESFullName::GetFullName(node->pRecipe->pCreatedObject);
            if (name && *name)
                strcpy_s(buffer, TESFullName::GetFullName(node->pRecipe->pCreatedObject));
        }
        else if (node->pForm)
            strcpy_s(buffer, TESFullName::GetFullName(node->pForm));
        else if (node->pFilterKeyword)
            strcpy_s(buffer, TESFullName::GetFullName(node->pFilterKeyword));
    }

    int operator()(const WorkshopMenuNode* left, const WorkshopMenuNode* right) const
    {
        BGSConstructibleObject* a = left->pSourceFormListRecipe;
        BGSConstructibleObject* b = right->pSourceFormListRecipe;
        BGSListForm* first = a ? static_cast<BGSListForm*>(a->pCreatedObject) : nullptr;
        BGSListForm* second = b ? static_cast<BGSListForm*>(b->pCreatedObject) : nullptr;
        if (first != second)
        {
            if (first && second)
            {
                if (a->priority != b->priority)
                    return a->priority < b->priority ? -1 : 1;
                const char* x = TESFullName::GetFullName(first);
                const char* y = TESFullName::GetFullName(second);
                if (!x || !*x) return -1;
                if (!y || !*y) return 1;
                int order = strcmp(x, y);
                if (order) return order;
            }
            else if (left->pRecipe->priority != right->pRecipe->priority)
                return left->pRecipe->priority < right->pRecipe->priority ? -1 : 1;
        }
        else if (first)
        {
            int i = first->GetItemIndex(left->pForm);
            int j = second->GetItemIndex(right->pForm);
            if (i != j) return i < j ? -1 : 1;
        }
        if (left->pRecipe && right->pRecipe && left->pRecipe->priority != right->pRecipe->priority)
            return left->pRecipe->priority < right->pRecipe->priority ? -1 : 1;
        char leftName[1024] = {};
        CopyName(leftName, left);
        char rightName[1024] = {};
        CopyName(rightName, right);
        return strncmp(leftName, rightName, sizeof(leftName));
    }
};

// src: PC_PDB_2019 (FindFirstGreaterEqualSorted<WorkshopMenuNode*, lambda_2225447fb66634e855bb228ad83b0164,
// BSTArrayHeapAllocator, WorkshopMenuNode*>; the map has no name for this instance)
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator>& arArray, WorkshopMenuNode* const& arItem,
                           const lambda_2225447fb66634e855bb228ad83b0164& arFunctor, bool& arbFound)
{
    arbFound = false;
    int lo = 0;
    int hi = arArray.size - 1;
    int found = -1;
    while (lo <= hi && found == -1)
    {
        int mid = lo + ((hi - lo) >> 1);
        int cmp = arFunctor(arItem, static_cast<WorkshopMenuNode**>(arArray.data)[mid]);
        if (cmp > 0)
            lo = mid + 1;
        else if (cmp < 0)
            hi = mid - 1;
        else
        {
            found = mid;
            arbFound = true;
        }
    }
    return found == -1 ? lo : found;
}



// src: PC_PDB_2019 (<lambda_4835b2d0aa8797c0bfe721fd3aa8e789>: adds a recipe node under the captured parent)
class lambda_4835b2d0aa8797c0bfe721fd3aa8e789
{
public:
    void operator()(BGSConstructibleObject* apObject, BGSKeyword* apKeyword, BGSConstructibleObject* apSourceFormListRecipe,
                    TESForm* apForm) const;

    WorkshopMenuNode*& pchild;
    unsigned short& auiRow;
};

// src: PC_PDB_2019 0x140211cf0
void lambda_4835b2d0aa8797c0bfe721fd3aa8e789::operator()(BGSConstructibleObject* apObject, BGSKeyword* apKeyword,
                                                         BGSConstructibleObject* apSourceFormListRecipe, TESForm* apForm) const
{
    WorkshopMenuNode* pendChild = new WorkshopMenuNode;
    const unsigned int uiUniqueID = uiUniqueID_f + 1;
    pendChild->uiUniqueID = uiUniqueID;
    uiUniqueID_f = uiUniqueID;
    pendChild->pParent = pchild;
    pendChild->uiRow = auiRow + 1;
    pendChild->uiColumn = static_cast<unsigned short>(pchild->ChildA.size);
    pendChild->bSelected = false;
    pendChild->pFilterKeyword = apKeyword;
    pendChild->pRecipe = apObject;
    pendChild->pSourceFormListRecipe = apSourceFormListRecipe;
    pendChild->pForm = apForm;
    bool bFound;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator>& kChildren = pchild->ChildA;
    const unsigned int uiIndex = FindFirstGreaterEqualSorted_f(kChildren, pendChild, lambda_2225447fb66634e855bb228ad83b0164(), bFound);
    if (uiIndex != 0xFFFFFFFF)
        kChildren.Insert(uiIndex, pendChild);
}
}   // namespace f4m_140211cf0

// @f4 0x1402122d0
// Workshop::BuildWorkShopMenuNodeTree   workshop.cpp:7408
namespace f4m_1402122e0 {
// Workshop::BuildWorkShopMenuNodeTree (0x1402122e0): rebuilds the workshop menu tree from the workshop menu form
// list, keeping the selected node (by the crc of its row) when the menu is rebuilt for the same workshop.

class TBO_InstanceData;
class BGSKeyword;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();
    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;         // 08
    unsigned int iFormFlags;    // 10
    unsigned int iFormID;       // 14
    char cPad18[0x20 - 0x18];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (!arFunctor(*it))
                break;
        }
    }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& arArray, bool abFreeMemory);

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> arrayOfForms;   // 20
};

// src: PC_PDB_2019 (BGSConstructibleObject, reduced)
class BGSConstructibleObject : public TESForm
{
public:
    char cPad20[0x60 - 0x20];
    TESForm* pCreatedItem;          // 60
    BGSKeyword* pBenchKeyword;      // 68
};

// src: PC_PDB_2019 (TESDataHandler, reduced: the constructible object form array)
class TESDataHandler
{
public:
    char cPad000[0xdd0];
    BSTArray<TESForm*, BSTArrayHeapAllocator> ConstructibleObjectA;   // dd0
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (NiRefObject / BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject kHandleRefObject;     // 20
    char cPad30[0x50 - 0x30];
    IKeywordFormBase kKeywordFormBase;      // 50
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->kHandleRefObject.DecRefCount();
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, reduced)
    class WorkshopMenuNode
    {
    public:
        void RenumberWorkshopNodes(unsigned short ausStart);
        bool FindAndSetSelectedNode(unsigned short ausDepth, unsigned int auiCRC, unsigned short& arusSelected);

        TESForm* pForm;                                                 // 00
        void* pParent;                                                  // 08
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> Children;    // 10
        void* pRecipe;                                                  // 28
        char cPad30[0x38 - 0x30];
        TESForm* pRowForm;                                              // 38
        char cPad40[0x44 - 0x40];
        unsigned short usRow;                                           // 44
        unsigned short usColumn;                                        // 46
        bool bSelected;                                                 // 48
    };

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiColumn);
    void BuildWorkShopMenuNodeTree();
}

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;    // the current workshop
extern BSPointerHandle<TESObjectREFR> Workshop_hLastWorkshop;    // the workshop the tree was built for
extern unsigned short Workshop_uiCurrentRow;                    // the selected row
extern __declspec(align(16)) Workshop::WorkshopMenuNode Workshop_RootNode;        // the menu tree root
extern BGSListForm* DAT_1458e0838;                      // the workshop menu form list
extern TESForm* pSplineEndpointMarker;
extern BGSConstructibleObject* DAT_1458e08c8;
extern TESForm* DAT_1458e08d8;

// The lambda of BuildWorkShopMenuNodeTree: adds the menu nodes of one form.
struct AddMenuNodesLambda1402122e0
{
    Workshop::WorkshopMenuNode& rRoot;
    unsigned short& rusDepth;

    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm) const { return lambda_73129c84_op_call(apForm); }
    BSContainer::ForEachResult lambda_73129c84_op_call(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x1402122e0
void Workshop::BuildWorkShopMenuNodeTree()
{
    unsigned int uicrc = 0;
    if (Workshop_hCurrentWorkshop.kHandle.uiBits == Workshop_hLastWorkshop.kHandle.uiBits)
    {
        unsigned int uicolumn = 0;
        WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
        BSCRC32::GenerateCRC(uicrc, pNode->usRow + (pNode->pRowForm ? pNode->pRowForm->GetFormID() : 0) + (pNode->pForm ? pNode->pForm->GetFormID() : 0), 0);
    }

    Workshop_uiCurrentRow = 0;
    Workshop_RootNode.pRecipe = 0;
    Workshop_RootNode.usRow = 0;
    Workshop_RootNode.usColumn = 0;
    Workshop_RootNode.bSelected = false;
    Workshop_RootNode.pForm = 0;
    Workshop_RootNode.pParent = 0;
    if (Workshop_RootNode.Children.size > 0)
        ClearArray(Workshop_RootNode.Children, true);

    const BSTArray<TESForm*, BSTArrayHeapAllocator>& kObjects = DAT_1458cf080->ConstructibleObjectA;
    BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator it = kObjects.begin(), itEnd = kObjects.end();
    BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator* pIt = &it;
    for (; *pIt != itEnd; ++*pIt)
    {
        BGSConstructibleObject* pObject = static_cast<BGSConstructibleObject*>(**pIt);
        if (pObject)
        {
            NiPointer<TESObjectREFR> spWorkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spWorkshop);
            if (spWorkshop->kKeywordFormBase.HasKeyword(pObject->pBenchKeyword, 0) && pObject->pCreatedItem && pObject->pCreatedItem == pSplineEndpointMarker)
            {
                DAT_1458e08c8 = pObject;
                DAT_1458e08d8 = pObject->pCreatedItem;
                break;
            }
        }
    }

    if (DAT_1458e0838)
    {
        unsigned short usDepth = 0;
        AddMenuNodesLambda1402122e0 kLambda = { Workshop_RootNode, usDepth };
        DAT_1458e0838->arrayOfForms.ForEach(kLambda);
        Workshop_RootNode.RenumberWorkshopNodes(0);
    }

    if (uicrc)
        Workshop_RootNode.FindAndSetSelectedNode(0, uicrc, Workshop_uiCurrentRow);
}
}   // namespace f4m_1402122e0

// @f4 0x140212530
// <lambda_a75a944ea55e92e2a73d03d5cb1723bd>::operator()   workshop.cpp:7425
namespace f4m_140212540 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long val = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((val & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

    long m_uiRefCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const void* apKeyword, const void* apData) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    IKeywordFormBase keywordForm;
};

class WorkshopRecipeForm : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* pOwner;
    void* pKeyword;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern void* pSplineEndpointMarker;
extern WorkshopRecipeForm* DAT_1458e08c8;
extern void* DAT_1458e08d8;

struct WorkshopFindLambda {
    BSContainer::ForEachResult operator()(WorkshopRecipeForm* apForm) const;
};

// src: PC_PDB_2019 0x140212540
BSContainer::ForEachResult WorkshopFindLambda::operator()(WorkshopRecipeForm* apForm) const {
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    if (spworkshop->keywordForm.HasKeyword(apForm->pKeyword, 0) && apForm->pOwner && apForm->pOwner == pSplineEndpointMarker) {
        DAT_1458e08c8 = apForm;
        DAT_1458e08d8 = apForm->pOwner;
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140212540

// @f4 0x1402126d0
// Workshop::InitItemRecipeMaps   workshop.cpp:7503
namespace f4m_1402126e0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};

class TESForm;
class BGSKeyword;
class BGSConstructibleObject;

class TESDataHandler
{
public:
    char cPad00[0xdd0];
    BSTArray<BGSConstructibleObject*> kConstructibleObjects;   // dd0
};

extern TESDataHandler* DAT_1458cf080;   // the data handler
extern BGSKeyword* DAT_1458dfab8;       // the scrappable keyword

namespace Workshop
{
    void InitItemRecipeMaps();
}

extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_ScrappableItemsMap;   // recipe map
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap;   // recipe map

// The lambda in InitItemRecipeMaps: records one recipe in the maps.
struct AddRecipeToMaps
{
    AddRecipeToMaps(BGSKeyword*& arpScrappableKeyword) : rpScrappableKeyword(arpScrappableKeyword) {}
    BSContainer::ForEachResult lambda_9f4fa36a_op_call(BGSConstructibleObject* apRecipe) const;
    __forceinline BSContainer::ForEachResult operator()(BGSConstructibleObject* apRecipe) const { return lambda_9f4fa36a_op_call(apRecipe); }
    BGSKeyword*& rpScrappableKeyword;
};

// src: PC_PDB_2019 0x1402126e0
void Workshop::InitItemRecipeMaps()
{
    MemoryContextScope kScope(0x57);
    Workshop_ScrappableItemsMap.Clear();
    Workshop_BuildableItemsMap.Clear();
    BGSKeyword* pscrappableKeyword = DAT_1458dfab8;
    AddRecipeToMaps kAdd(pscrappableKeyword);
    DAT_1458cf080->kConstructibleObjects.ForEach(kAdd);
}
}   // namespace f4m_1402126e0

// @f4 0x140213160
// Workshop::CanScrapPlacementRef   workshop.cpp:7963
namespace f4m_140213170 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> Workshop_hPlacementItem; // the reference being placed
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop; // the current workshop

namespace Workshop
{
    bool CanScrapPlacementRef(bool aExcludeSelectableItems);
    bool CanScrapPlacementRef(TESObjectREFR* apWorkshop, TESObjectREFR* apRef, bool aExcludeSelectableItems);
}

// src: PC_PDB_2019 0x140213170
bool Workshop::CanScrapPlacementRef(bool aExcludeSelectableItems)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spref);
    if (spref)
    {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        bResult = CanScrapPlacementRef(spworkshop, spref, aExcludeSelectableItems);
    }
    return bResult;
}
}   // namespace f4m_140213170

// @f4 0x140213340
// Workshop::RequestScrapRef   workshop.cpp:8288
namespace f4m_140213350 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, unsigned int auiCount,
                   unsigned int auiItemSize);

// The memory manager's storage and its initialization fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    unsigned int GetFormID() const { return iFormID; }

    void* pVTable;
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;

namespace TESFullName {
const char* TESFullName_GetFullName(const TESForm* apForm);
}

class TESObjectREFR : public TESForm
{
public:
    const char* GetDisplayFullName();
    TESForm* TESObjectREFR_GetOriginalObjectReference() const;
    TESForm* GetObjectReference() const
    {
        const TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
        if (pActor)
            return TESObjectREFR_GetOriginalObjectReference();
        return pObjectReference;
    }

    unsigned char pad20[0xc0];
    TESForm* pObjectReference;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<TESBoundObject*, unsigned int> ScrapItem;

class HeapScrapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    __forceinline explicit HeapScrapArray(unsigned int auiReserve)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(ScrapItem));
    }
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* data;
    unsigned int capacity;
};

class ScrapResults : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ScrapResults()
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~ScrapResults()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    bool BSTArray_CopyTo(HeapScrapArray& arDest) const;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

struct FormMapEntry
{
    unsigned int uiKey;
    unsigned int uiValue;
    FormMapEntry* pNext;
};

struct FormMap
{
    bool GetAt(unsigned int auiKey, unsigned int& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        FormMapEntry* pFound = 0;
        if (pEntries) {
            FormMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->uiValue;
        return bFound;
    }

    __forceinline FormMapEntry* Find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        if (!pEntries)
            return 0;
        FormMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        FormMapEntry* pFound = 0;
        do {
            if (pEntry->uiKey == auiKey) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
            if (!pEntry)
                return 0;
        } while (pEntry != pSentinel);
        return pFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    FormMapEntry* pSentinel;
    void* pAllocatorPad;
    FormMapEntry* pEntries;
};
extern FormMap DAT_1436dbd80;
extern FormMap DAT_1436dbdb0;

// Message formats and fallback names.
extern const char* DAT_1436dc188;
extern const char* DAT_1436dc1a0;
extern const char* DAT_1436dbb58;
extern TESForm* pSplineEndpointMarker;

class BSFixedString;

namespace InterfaceStrings {
const BSFixedString& QExamineConfirmMenu();
}

namespace BSUIMessageData {
void BSUIMessageData_SendUIPtrMessage(const BSFixedString& arMenu, int aeType, void* apData);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace Workshop {
bool FreeBuild();

struct ContextData
{
    float LookPos[3];
    float LookDir[3];
    float fZAngle;
    void* pParentCell;
    void* pWorldSpace;
};

class RequestScrapCallback;
RequestScrapCallback* Workshop_RequestScrapCallback_ctor(void* apMemory, TESObjectREFR& arRef, const ContextData& arContext,
                                    HeapScrapArray* apItems);

struct ScrapCollector
{
    ScrapResults* pResults;
};

void Workshop_ForEachScrapRewardItem(TESObjectREFR& arRef, bool abFlag, ScrapCollector& arFunctor);

void RequestScrapRef(TESObjectREFR& arRef, const ContextData& arContext);
}

namespace ExamineConfirmMenu {
class InitDataScrap;
InitDataScrap* ExamineConfirmMenu_InitDataScrap_ctor(void* apMemory, const char* apMessage, const char* apButton, const char* apName,
                             const HeapScrapArray& arItems);

void ExamineConfirmMenu_SetConfirmCallback(Workshop::RequestScrapCallback* apCallback);
}

// src: PC_PDB_2019 0x140213350
void Workshop::RequestScrapRef(TESObjectREFR& arRef, const ContextData& arContext)
{
    ScrapResults volatileScrapResultsA;
    if (!FreeBuild()) {
        ScrapCollector collector = { &volatileScrapResultsA };
        Workshop_ForEachScrapRewardItem(arRef, false, collector);
    }
    HeapScrapArray* pItems = new HeapScrapArray(volatileScrapResultsA.size);
    volatileScrapResultsA.BSTArray_CopyTo(*pItems);

    char message[260];
    const char* pName = arRef.GetDisplayFullName();
    if (pName && *pName) {
        FormatTextBuffer(message, 260, DAT_1436dc188, pName);
    } else {
        bool bNamed = false;
        TESForm* pBase = arRef.GetObjectReference();
        unsigned int uiBaseID = pBase ? pBase->GetFormID() : 0;
        if (uiBaseID != 0) {
          if (arRef.GetObjectReference()->sInGameFormFlags & 1) {
            unsigned int uiOriginalID = 0;
            bool bFound = DAT_1436dbd80.GetAt(uiBaseID, uiOriginalID);
            if (!bFound) {
                FormMapEntry* pEntry = DAT_1436dbdb0.Find(uiBaseID);
                if (pEntry) {
                    uiOriginalID = pEntry->uiValue;
                    bFound = true;
                }
            }
            if (bFound) {
                if (uiOriginalID) {
                    TESForm* pOriginal = TESForm::GetFormByNumericID(uiOriginalID);
                    if (pOriginal && pOriginal->cFormType == 0x8f) {
                        TESForm* pNamed = *(TESForm**)((char*)pOriginal + 0x60);
                        const char* pOriginalName =
                            pSplineEndpointMarker != pNamed ? TESFullName::TESFullName_GetFullName(pNamed) : DAT_1436dbb58;
                        FormatTextBuffer(message, 260, DAT_1436dc188, pOriginalName);
                        bNamed = true;
                    }
                }
            }
        }
        }
        if (!bNamed)
            strcpy_s(message, 260, DAT_1436dc1a0);
    }

    void* pCallbackMemory = MemoryManager::GetSingleton().Allocate(0x50, 0, false);
    ExamineConfirmMenu::ExamineConfirmMenu_SetConfirmCallback(pCallbackMemory ? Workshop_RequestScrapCallback_ctor(pCallbackMemory, arRef, arContext, pItems) : 0);
    void* pDataMemory = MemoryManager::GetSingleton().Allocate(0x40, 0, false);
    ExamineConfirmMenu::InitDataScrap* pData =
        pDataMemory ? ExamineConfirmMenu::ExamineConfirmMenu_InitDataScrap_ctor(pDataMemory, message, "$SCRAP", pName, *pItems) : 0;
    BSUIMessageData::BSUIMessageData_SendUIPtrMessage(InterfaceStrings::QExamineConfirmMenu(), 1, pData);
}
}   // namespace f4m_140213350

// @f4 0x140216ef0
// <lambda_e30d1162f60779486efdddd85f0f753e>::operator()   workshop.cpp:11287
namespace f4m_140216f00 {
// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Scale from game units to Havok units.
extern "C" const float fBS2HkScaleSC;
// Radius of the query triangle.
extern "C" const float DAT_142c4b198;
// Collision filter info used by the ground query.
extern "C" const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;

class TESObjectREFR;
class hknpBody;
class hknpShape;

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld
{
public:
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    void* pVTable;
    char cPad08[0x58];
    hknpBSWorld* spWorldNP;
};

// src: PC_PDB_2019 (hknpTriangleShape)
class hknpTriangleShape : public hkReferencedObject
{
public:
    static hknpTriangleShape* createEmptyTriangleShape(float radius);
    void setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
};

// src: PC_PDB_2019 (hknpCollisionFilter)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type aType) : m_type(static_cast<unsigned char>(aType)) {}
    virtual ~hknpCollisionFilter() {}

    unsigned char m_type;
};

// src: PC_PDB_2019 (CFilter)
struct CFilter
{
    unsigned int uiFilter;
};

// src: PC_PDB_2019 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 aCollideAgainstLayers, unsigned int auiFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(aCollideAgainstLayers), IgnoreNoCollisionFlag(false)
    {
        CustomFilter.uiFilter = auiFilter;
    }
    virtual ~hknpBSCustomCollisionFilter() {}

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xFFFF), m_collisionFilterInfo(0), m_userData(0) {}

    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery() : m_filter(0), m_levelOfDetail(0) {}

    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: PC_PDB_2019 (hknpClosestPointsQuery)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape* apShape, float afMaxDistance) : m_shape(apShape), m_maxDistance(afMaxDistance), m_body(0) {}

    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}

    int m_hints;
    __m128 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpCollisionResult)
struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    char cRest[0x40];
};

// src: PC_PDB_2019 (hknpClosestHitCollector)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}
    bool hasHit() const { return m_hasHit != 0; }

    hknpCollisionResult m_hit;
    char m_hasHit;
};

// src: PC_PDB_2019 (hknpAnyHitCollector)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
public:
    virtual ~hknpAnyHitCollector() {}
};

// src: PC_PDB_2019 (hknpWorld)
class hknpWorld
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, hknpCollisionQueryCollector* collector) const;
};

namespace Workshop
{
// src: PC_PDB_2019 (Workshop::GroundIntersectCollector)
class GroundIntersectCollector : public hknpAnyHitCollector
{
public:
    GroundIntersectCollector(const hknpBSWorld& arPhysicsWorld, const TESObjectREFR* apIgnore);
    virtual ~GroundIntersectCollector() {}

    const hknpBSWorld* pPhysicsWorld;
    const TESObjectREFR* pIgnore;
};
} // namespace Workshop

// Holds a read lock on a physics world unless this thread already holds its lock.
struct bhkWorldReadLock
{
    enum Mode
    {
        kRead,
        kWrite,
        kNone
    };

    bhkWorldReadLock(bhkWorld* apWorld) : eMode(kRead)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                pWorld->hknpBSWorld_markForRead();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldReadLock()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// Tests a triangle against the ground for workshop placement (a lambda in Workshop.cpp).
struct GroundTriangleTest
{
    bool lambda_e30d1162_op_call(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) const;

    hknpBSWorld*& pPhysicsWorld;
    const TESObjectREFR*& pIgnore;
    bhkWorld*& pWorld;
    const hkTransformf& kTransform;
};

// src: PC_PDB_2019 0x140216f00 (lambda in Workshop.cpp)
bool GroundTriangleTest::lambda_e30d1162_op_call(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) const
{
    hkVector4f triPoint1HK;
    triPoint1HK.m_quad.m128_f32[0] = arPoint0.x * fBS2HkScaleSC;
    triPoint1HK.m_quad.m128_f32[1] = arPoint0.y * fBS2HkScaleSC;
    triPoint1HK.m_quad.m128_f32[2] = arPoint0.z * fBS2HkScaleSC;
    triPoint1HK.m_quad.m128_f32[3] = 0.0f;
    hkVector4f triPoint2HK;
    triPoint2HK.m_quad.m128_f32[0] = arPoint1.x * fBS2HkScaleSC;
    triPoint2HK.m_quad.m128_f32[1] = arPoint1.y * fBS2HkScaleSC;
    triPoint2HK.m_quad.m128_f32[2] = arPoint1.z * fBS2HkScaleSC;
    triPoint2HK.m_quad.m128_f32[3] = 0.0f;
    hkVector4f triPoint3HK;
    triPoint3HK.m_quad.m128_f32[0] = arPoint2.x * fBS2HkScaleSC;
    triPoint3HK.m_quad.m128_f32[1] = arPoint2.y * fBS2HkScaleSC;
    triPoint3HK.m_quad.m128_f32[2] = arPoint2.z * fBS2HkScaleSC;
    triPoint3HK.m_quad.m128_f32[3] = 0.0f;

    hkRefPtr<hknpTriangleShape> spTriangle = hkRefNew<hknpTriangleShape>(hknpTriangleShape::createEmptyTriangleShape(DAT_142c4b198));
    spTriangle->setVertices(triPoint1HK, triPoint2HK, triPoint3HK);

    Workshop::GroundIntersectCollector intersectCollector(*pPhysicsWorld, pIgnore);
    hknpClosestPointsQuery intersectQuery(reinterpret_cast<const hknpShape*>(spTriangle.val()), 0.0f);
    hknpBSCustomCollisionFilter customFilter(0x20022116, 0x60000);
    intersectQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    intersectQuery.m_filter = &customFilter;
    {
        bhkWorldReadLock kLock(pWorld);
        reinterpret_cast<const hknpWorld*>(pPhysicsWorld)->getClosestPoints(intersectQuery, kTransform, &intersectCollector);
    }
    return intersectCollector.hasHit();
}
}   // namespace f4m_140216f00

// @f4 0x140217710
// <lambda_e6d372fb0353050c23c27b164e4f5965>::operator()   workshop.cpp:12049
namespace f4m_140217720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const;   // hkReferencedObject::removeReference

    inline void addReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
        }
    }

    inline void removeReferenceInline()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_word;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T>
struct hkRefPtr {
    __forceinline hkRefPtr(T* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReferenceInline();
    }
    __forceinline void setAndDontIncrementRefCount(T* p)
    {
        if (m_pntr && m_pntr != p)
            m_pntr->removeReferenceInline();
        m_pntr = p;
    }
    T* m_pntr;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline T& expandOne()
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    __forceinline void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hkVector4f;
extern const hkVector4f DAT_143828470;

class hknpShape : public hkReferencedObject {
};
class hknpSphereShape : public hknpShape {
};
hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f& center, float radius);   // hknpSphereShape::createSphereShape

struct hkStringPtr {
    void* m_stringAndFlag;
};

void hknpBodyCinfo_ctor(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { hknpBodyCinfo_ctor(this); }

    hknpShape* m_shape;
    unsigned m_reservedBodyId;
    unsigned m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned long long m_userData;
    __m128 m_position;
    __m128 m_orientation;
    unsigned long long m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial;
void hknpMaterial_ctor(hknpMaterial* self);         // hknpMaterial::hknpMaterial
void hknpMaterial_synchronizeFlags(hknpMaterial* self);         // hknpMaterial::synchronizeFlags

struct hknpMaterial {
    hknpMaterial() { hknpMaterial_ctor(this); }

    unsigned long long m_fields[10];
};

class hknpPhysicsSystemData;
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor(void* self);   // hknpPhysicsSystemData::hknpPhysicsSystemData

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArrayBase<hknpMaterial> m_materials;
    hkArrayBase<char> m_motionProperties;
    hkArrayBase<char> m_motionCinfos;
    hkArrayBase<hknpBodyCinfo> m_bodyCinfos;
    hkArrayBase<char> m_constraintCinfos;
    hkArrayBase<hkRefPtr<hkReferencedObject> > m_referencedObjects;
    void* m_name;
};

extern hkRefPtr<hknpPhysicsSystemData> DAT_1458e09a0;
extern float fBS2HkScaleSC;
extern const float DAT_1436dbba0;

// ---------------------------------------------------------------------------------------------------------------
// Scene graph and physics objects

class NiAVObject;
class TESObjectCELL;
class bhkWorld;
class bhkPhysicsSystem;
class Projectile;

class bhkNPCollisionObject {
public:
    virtual ~bhkNPCollisionObject();
    virtual void vfunc001(); virtual void vfunc002(); virtual void vfunc003(); virtual void vfunc004(); virtual void vfunc005(); virtual void vfunc006();
    virtual void vfunc007(); virtual void vfunc008(); virtual void vfunc009(); virtual void vfunc010(); virtual void vfunc011(); virtual void vfunc012();
    virtual void vfunc013(); virtual void vfunc014(); virtual void vfunc015(); virtual void vfunc016(); virtual void vfunc017(); virtual void vfunc018();
    virtual void vfunc019(); virtual void vfunc020(); virtual void vfunc021(); virtual void vfunc022(); virtual void vfunc023(); virtual void vfunc024();
    virtual void vfunc025(); virtual void vfunc026(); virtual void vfunc027(); virtual void vfunc028(); virtual void vfunc029(); virtual void vfunc030();
    virtual void vfunc031(); virtual void vfunc032(); virtual void vfunc033(); virtual void vfunc034(); virtual void vfunc035(); virtual void vfunc036();
    virtual void vfunc037(); virtual void vfunc038(); virtual void vfunc039();
    virtual void SetSceneGraphObject(NiAVObject* sceneObject);   // 0x28
    virtual void vfunc041();
    virtual void vfunc042();
    virtual void vfunc043();
    virtual void vfunc044();
    virtual void vfunc045(bhkWorld* world);
    virtual void vfunc046(bhkWorld* world);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned refCount;
};

class BSPointerHandle {
public:
    BSPointerHandle(unsigned h = 0) : handle(h) {}
    unsigned handle;
};

class TESForm {
public:
    virtual ~TESForm();

    char pad08[8];
    unsigned formFlags;
    char pad14[0xc];

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vfunc001(); virtual void vfunc002(); virtual void vfunc003(); virtual void vfunc004(); virtual void vfunc005(); virtual void vfunc006();
    virtual void vfunc007(); virtual void vfunc008(); virtual void vfunc009(); virtual void vfunc010(); virtual void vfunc011(); virtual void vfunc012();
    virtual void vfunc013(); virtual void vfunc014(); virtual void vfunc015(); virtual void vfunc016(); virtual void vfunc017(); virtual void vfunc018();
    virtual void vfunc019(); virtual void vfunc020(); virtual void vfunc021(); virtual void vfunc022(); virtual void vfunc023(); virtual void vfunc024();
    virtual void vfunc025(); virtual void vfunc026(); virtual void vfunc027(); virtual void vfunc028(); virtual void vfunc029(); virtual void vfunc030();
    virtual void vfunc031(); virtual void vfunc032(); virtual void vfunc033(); virtual void vfunc034(); virtual void vfunc035(); virtual void vfunc036();
    virtual void vfunc037(); virtual void vfunc038(); virtual void vfunc039(); virtual void vfunc040(); virtual void vfunc041(); virtual void vfunc042();
    virtual void vfunc043(); virtual void vfunc044(); virtual void vfunc045(); virtual void vfunc046(); virtual void vfunc047(); virtual void vfunc048();
    virtual void vfunc049(); virtual void vfunc050(); virtual void vfunc051(); virtual void vfunc052(); virtual void vfunc053(); virtual void vfunc054();
    virtual void vfunc055(); virtual void vfunc056(); virtual void vfunc057(); virtual void vfunc058(); virtual void vfunc059(); virtual void vfunc060();
    virtual void vfunc061(); virtual void vfunc062(); virtual void vfunc063(); virtual void vfunc064(); virtual void vfunc065(); virtual void vfunc066();
    virtual void vfunc067(); virtual void vfunc068(); virtual void vfunc069(); virtual void vfunc070(); virtual void vfunc071(); virtual void vfunc072();
    virtual void vfunc073(); virtual void vfunc074(); virtual void vfunc075(); virtual void vfunc076(); virtual void vfunc077(); virtual void vfunc078();
    virtual void vfunc079(); virtual void vfunc080(); virtual void vfunc081(); virtual void vfunc082(); virtual void vfunc083(); virtual void vfunc084();
    virtual void vfunc085(); virtual void vfunc086(); virtual void vfunc087(); virtual void vfunc088(); virtual void vfunc089(); virtual void vfunc090();
    virtual void vfunc091(); virtual void vfunc092(); virtual void vfunc093(); virtual void vfunc094(); virtual void vfunc095(); virtual void vfunc096();
    virtual void vfunc097(); virtual void vfunc098(); virtual void vfunc099(); virtual void vfunc100(); virtual void vfunc101(); virtual void vfunc102();
    virtual void vfunc103(); virtual void vfunc104(); virtual void vfunc105(); virtual void vfunc106(); virtual void vfunc107(); virtual void vfunc108();
    virtual void vfunc109(); virtual void vfunc110(); virtual void vfunc111(); virtual void vfunc112(); virtual void vfunc113(); virtual void vfunc114();
    virtual void vfunc115(); virtual void vfunc116(); virtual void vfunc117(); virtual void vfunc118(); virtual void vfunc119(); virtual void vfunc120();
    virtual void vfunc121(); virtual void vfunc122(); virtual void vfunc123(); virtual void vfunc124(); virtual void vfunc125(); virtual void vfunc126();
    virtual void vfunc127(); virtual void vfunc128(); virtual void vfunc129(); virtual void vfunc130(); virtual void vfunc131(); virtual void vfunc132();
    virtual void vfunc133(); virtual void vfunc134(); virtual void vfunc135(); virtual void vfunc136(); virtual void vfunc137(); virtual void vfunc138();
    virtual void vfunc139();
    virtual NiAVObject* Get3D() const;   // 0x8c
    virtual void vfunc141(); virtual void vfunc142(); virtual void vfunc143(); virtual void vfunc144(); virtual void vfunc145(); virtual void vfunc146();
    virtual void vfunc147(); virtual void vfunc148(); virtual void vfunc149(); virtual void vfunc150(); virtual void vfunc151(); virtual void vfunc152();
    virtual void vfunc153(); virtual void vfunc154(); virtual void vfunc155(); virtual void vfunc156(); virtual void vfunc157(); virtual void vfunc158();
    virtual void vfunc159(); virtual void vfunc160(); virtual void vfunc161(); virtual void vfunc162(); virtual void vfunc163(); virtual void vfunc164();
    virtual void vfunc165(); virtual void vfunc166(); virtual void vfunc167(); virtual void vfunc168(); virtual void vfunc169(); virtual void vfunc170();
    virtual void vfunc171(); virtual void vfunc172(); virtual void vfunc173(); virtual void vfunc174(); virtual void vfunc175(); virtual void vfunc176();
    virtual void vfunc177(); virtual void vfunc178(); virtual void vfunc179(); virtual void vfunc180();
    virtual const Projectile* IsProjectile() const;   // 0xb5

    BSPointerHandle TESObjectREFR_GetHandle();   // TESObjectREFR::GetHandle

    char pad30[0x88];
    TESObjectCELL* parentCell;
    char padC0[0x20];
    TESForm* objectReference;
};

template <class T>
class NiPointer;
extern __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    __forceinline NiPointer(const BSPointerHandle& handle) : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer_2(handle, *this); }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~MemoryContext() { etMemContextS = previous; }
};

// ---------------------------------------------------------------------------------------------------------------
// Callees

extern bool TESContainer_ContainerCanHoldForm(const TESForm* apForm);                                // TESContainer::ContainerCanHoldForm
extern bool Workshop_WorkshopCanScrapRef(const TESObjectREFR& arRef, bool aIgnoreInventory);   // Workshop::WorkshopCanScrapRef
extern bool Workshop_IsReferenceWithinBuildableArea(const TESObjectREFR& arWorkshop, const TESObjectREFR& arRef);   // Workshop::IsReferenceWithinBuildableArea
extern bhkNPCollisionObject* bhkUtilFunctions_FindFirstCollisionObject(NiAVObject* apObject);                // bhkUtilFunctions::FindFirstCollisionObject
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL* self);                       // TESObjectCELL::GetbhkWorld
extern void* op_new(unsigned __int64 aSize);                              // operator new
extern void bhkUtilFunctions_SyncInstanceTo3d(NiAVObject& ar3d, bhkWorld* apWorld);                  // bhkUtilFunctions::SyncInstanceTo3d
extern bhkPhysicsSystem* bhkPhysicsSystem_ctor(void* mem, hknpPhysicsSystemData* data);
extern bhkNPCollisionObject* bhkNPCollisionObject_ctor(void* mem, unsigned flags, bhkPhysicsSystem* system);

struct CollisionObjectArray;
extern CollisionObjectArray DAT_1458e0988;
extern unsigned BSTArray_Add_2(void* self, bhkNPCollisionObject* aP0);

struct WorkshopLambda {
    TESObjectREFR** workshop;
};

// src: PC_PDB_2019 0x140217720
int lambda_e6d372fb_op_call(WorkshopLambda* self, TESObjectREFR* apRef)
{
    if (apRef && !apRef->IsDeleted()) {
        const bool bNotProjectile = apRef->IsProjectile() == 0;
        if (!(TESContainer_ContainerCanHoldForm(apRef->objectReference) && bNotProjectile) && Workshop_WorkshopCanScrapRef(*apRef, false)) {
            NiPointer<TESObjectREFR> spref(apRef->TESObjectREFR_GetHandle());
            if (*self->workshop && Workshop_IsReferenceWithinBuildableArea(**self->workshop, *apRef)) {
                if (spref && !bhkUtilFunctions_FindFirstCollisionObject(spref->Get3D())) {
                    MemoryContext scope(0x57);
                    TESObjectCELL* cell = spref->parentCell;
                    bhkWorld* world = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
                    NiAVObject* p3d = spref->Get3D();
                    if (world && p3d) {
                        if (!DAT_1458e09a0.m_pntr) {
                            hknpSphereShape* sphere = hknpSphereShape_createSphereShape(DAT_143828470, fBS2HkScaleSC * DAT_1436dbba0);
                            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
                            hknpPhysicsSystemData* data = dataMemory ? hknpPhysicsSystemData_ctor(dataMemory) : 0;

                            hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
                            body.m_collisionFilterInfo = 0x3000f;
                            body.m_motionId = 0x7fffffff;
                            body.m_shape = sphere;
                            body.m_materialId = static_cast<unsigned short>(data->m_materials.m_size);
                            hknpMaterial_synchronizeFlags(&data->m_materials.expandOne());
                            data->m_referencedObjects.pushBack(sphere);
                            sphere->removeReference();
                            DAT_1458e09a0.setAndDontIncrementRefCount(data);
                        }

                        void* systemMemory = op_new(0x28);
                        bhkPhysicsSystem* system = systemMemory ? bhkPhysicsSystem_ctor(systemMemory, DAT_1458e09a0.m_pntr) : 0;
                        void* collisionMemory = op_new(0x30);
                        bhkNPCollisionObject* collision = collisionMemory ? bhkNPCollisionObject_ctor(collisionMemory, 0, system) : 0;
                        collision->SetSceneGraphObject(p3d);
                        collision->vfunc045(world);
                        bhkUtilFunctions_SyncInstanceTo3d(*p3d, world);
                        collision->vfunc046(world);
                        BSTArray_Add_2(&DAT_1458e0988, collision);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140217720

// @f4 0x14021b000
// Workshop::IsPlacementItemWire   workshop.cpp:14141
namespace f4m_14021b010 {
// addr: 0x1401f4d50
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct BSHandleRefObject_1401f4d50 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401f4d50 {
    char pad00[0x20];
    BSHandleRefObject_1401f4d50 handleRef;
};

template <class T>
struct NiPointer_1401f4d50 {
    T* m_pObject;

    ~NiPointer_1401f4d50() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401f4d50* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t Workshop_hPlacementItem;

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, TESObjectREFR_1401f4d50*& out);
bool TESObjectREFR_IsSpline(TESObjectREFR_1401f4d50& ref);

bool Workshop_IsPlacementItemWire() {
    TESObjectREFR_1401f4d50* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hPlacementItem, raw);
    NiPointer_1401f4d50<TESObjectREFR_1401f4d50> spItem;
    spItem.m_pObject = raw;
    return spItem.m_pObject && TESObjectREFR_IsSpline(*spItem.m_pObject);
}
}   // namespace f4m_14021b010

// @f4 0x14021b290
// <lambda_0d86108d67c861dee69e49cf010e39ce>::operator()   workshop.cpp:15420
namespace f4m_14021b2a0 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;

    SmartPtr_14000ac90() : ptr(0) {}
    ~SmartPtr_14000ac90()
    {
        if (ptr) {
            ptr->handleRefObject.DecRefHandle();
        }
    }
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

struct ObjectRefHandle
{
    uint32_t handle;
};

struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t formFlags;

    bool Workshop_WorkshopCanScrapRef(bool unk);
    bool Workshop_CanStoreRef();
    ObjectRefHandle TESObjectREFR_GetHandle();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

inline SmartPtr_14000ac90 LookupReferenceByHandle(const ObjectRefHandle& handle)
{
    SmartPtr_14000ac90 ref;
    ResolveHandle_14000ac90(&handle.handle, ref);
    return ref;
}

struct Unk14021b2a0Owner
{
    bool Workshop_IsReferenceWithinBuildableArea(TESForm* form);
};

struct Unk14021b2a0Target
{
    void Workshop_ScrapReference(SmartPtr_14000ac90& ref, bool unk);
    void Workshop_DestroyItem(SmartPtr_14000ac90& ref, bool unk1, bool unk2, bool unk3);
};

struct Unk14021b2a0Functor
{
    Unk14021b2a0Owner** owner;
    Unk14021b2a0Target* target;
    int* firstCount;
    int* secondCount;
};

int lambda_0d86108d_op_call(Unk14021b2a0Functor* self, TESForm* form)
{
    if (form && !form->IsDeleted()) {
        if (form->Workshop_WorkshopCanScrapRef(false)) {
            Unk14021b2a0Owner* owner = *self->owner;
            if (owner && owner->Workshop_IsReferenceWithinBuildableArea(form)) {
                SmartPtr_14000ac90 ref = LookupReferenceByHandle(form->TESObjectREFR_GetHandle());
                self->target->Workshop_ScrapReference(ref, false);
                ++*self->firstCount;
            }
        } else if (form->Workshop_CanStoreRef()) {
            SmartPtr_14000ac90 ref = LookupReferenceByHandle(form->TESObjectREFR_GetHandle());
            self->target->Workshop_DestroyItem(ref, true, false, false);
            ++*self->secondCount;
        }
    }
    return 1;
}
}   // namespace f4m_14021b2a0

// @f4 0x14021ea90
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >   bstarray.inl:629
namespace f4m_14021eaa0 {
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void IncRefHandle() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p) { if (p) p->IncRefHandle(); }
    NiPointer(const NiPointer& o) throw() { T* p = o.m_pObject; if (p) p->IncRefHandle(); m_pObject = p; }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefHandle(); }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {};

template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& o) throw() : NiPointer<TESObjectREFR>(o) {}
    ~BSPointerHandleSmartPointer() throw() {}
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    uint32_t Add(U item);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x14021eaa0
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add(U item)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPointer<TESObjectREFR> tmp(item);
        new (static_cast<T*>(this->data) + index) T(tmp);
    }
    return index;
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefSmartPtr;
template uint32_t BSTArray<TESObjectREFR*, BSScrapArrayAllocator>::Add<RefSmartPtr>(RefSmartPtr);
}   // namespace f4m_14021eaa0

// @f4 0x14021f2a0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::AppendTo<BSTArrayHeapAllocator>   bstobjectarena.h:312
namespace f4m_14021f2b0 {
#define BSTARRAY_SPECIAL_MEMBERS

class bhkNPCollisionObject;

// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members this function uses, as in the verified AppendTo 0x140beccf0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>; layout, iterator, begin and end as the verified 0x141408290)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    // Adds copies of the items to the end of arDestArray.
    template <class A>
    bool AppendTo(BSTArray<T, A>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.Reserve(arDestArray.size + Size))
        {
            bResult = true;
            for (Iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.Add(*it);
        }
        return bResult;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x14021f2b0
template bool BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>::AppendTo<BSTArrayHeapAllocator>(
    BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_14021f2b0

// @f4 0x14021f750
// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_7a77919173cc3a47f183223ea843cbb3> >   bstarray.h:614
namespace f4m_14021f760 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace PowerUtils
{
    // src: PC_PDB_2019 (PowerGrid: starts with its node table; the table's capacity at 0xc and free count at 0x10)
    class PowerGrid
    {
    public:
        ~PowerGrid();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        bool IsEmpty() const { return uiCapacity - uiFree == 0; }

        char cData00[0xc];
        unsigned int uiCapacity;   // 0x0c
        unsigned int uiFree;       // 0x10
    };
}

// The lambda in Workshop.cpp that deletes and marks the power grids with no nodes.
class lambda_7a77919173cc3a47f183223ea843cbb3
{
public:
    BSContainer::ForEachResult operator()(PowerUtils::PowerGrid* const& arpGrid, bool& rbRemove) const
    {
        rbRemove = arpGrid->IsEmpty();
        if (rbRemove)
            delete arpGrid;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x14021f760
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<PowerUtils::PowerGrid*>::ConditionalRemove<lambda_7a77919173cc3a47f183223ea843cbb3>(
    const lambda_7a77919173cc3a47f183223ea843cbb3& aFunctor, bool abRemoveFast);
}   // namespace f4m_14021f760

// @f4 0x140221ac0
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode> >   bstarray.h:676
namespace f4m_140221ad0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace Workshop {
// A node of the workshop build menu.  src: modding community (Buffout 4 PDB)
class WorkshopMenuNode {
public:
    // The child nodes.  src: modding community (Buffout 4 PDB, name); layout src: shared header
    struct ChildArray {
        ~ChildArray() { BSTArray_dtor(); }

        // BSTArray<Workshop::WorkshopMenuNode*,BSTArrayHeapAllocator>::~BSTArray  // src: modding community (Buffout 4 PDB)
        void BSTArray_dtor();

        uint8_t storage[0x18];
    };

    ~WorkshopMenuNode() { Workshop_WorkshopMenuNode_Clear(); }

    // Workshop::WorkshopMenuNode::Clear  // src: modding community (Buffout 4 PDB)
    void Workshop_WorkshopMenuNode_Clear();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    uint8_t pad00[0x10];
    ChildArray children;  // src: reasoned (+0x10)
};
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode> >(
    BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode>& functor)
{
    for (Workshop::WorkshopMenuNode*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140221ad0

// @f4 0x140224050
// `anonymous namespace'::ForEachConnectPoint<<lambda_251b328ca0810e9aa5057e781d3511e9> >   workshop.cpp:1034
namespace f4m_140224130 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString DAT_1458e0b10;
extern "C" unsigned int DAT_1458e0b18;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void ForEachConnectPoint_20_destroy_parentNameStr_2();
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* text);
extern "C" void atexit_f(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_2(void* parents, ParentVisitor* visitor);
extern "C" int lambda_9dace970_op_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_f(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (lambda_9dace970_op_call(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((DAT_1458e0b18 & 1) == 0)
    {
        DAT_1458e0b18 |= 1;
        BSFixedString_ctor(&DAT_1458e0b10, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_2);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    BSTArray_ForEach_2(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224130

// @f4 0x140224230
// `anonymous namespace'::ForEachConnectPoint<<lambda_5a6045c16f6fe1a592ed05ef81bcbebb> >   workshop.cpp:1034
namespace f4m_140224240 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString DAT_1458e0b30;
extern "C" unsigned int DAT_1458e0b38;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void ForEachConnectPoint_20_destroy_parentNameStr_3();
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* text);
extern "C" void atexit_f(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_3(void* parents, ParentVisitor* visitor);
extern "C" int lambda_711f7a2c_op_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_2(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (lambda_711f7a2c_op_call(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((DAT_1458e0b38 & 1) == 0)
    {
        DAT_1458e0b38 |= 1;
        BSFixedString_ctor(&DAT_1458e0b30, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_3);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    BSTArray_ForEach_3(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224240

// @f4 0x140224340
// `anonymous namespace'::ForEachConnectPoint<<lambda_711f7a2c204187dfe096886a41265be1> >   workshop.cpp:1034
namespace f4m_140224350 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString DAT_1458e0b40;
extern "C" unsigned int DAT_1458e0b48;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void ForEachConnectPoint_20_destroy_parentNameStr_4();
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* text);
extern "C" void atexit_f(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_4(void* parents, ParentVisitor* visitor);
extern "C" int lambda_7cb17451_op_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_3(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (lambda_7cb17451_op_call(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((DAT_1458e0b48 & 1) == 0)
    {
        DAT_1458e0b48 |= 1;
        BSFixedString_ctor(&DAT_1458e0b40, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_4);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    BSTArray_ForEach_4(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224350

// @f4 0x140224450
// `anonymous namespace'::ForEachConnectPoint<<lambda_7cb1745168a5ef10ad8964deffaf0890> >   workshop.cpp:1034
namespace f4m_140224460 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString DAT_1458e0b20;
extern "C" unsigned int DAT_1458e0b28;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void ForEachConnectPoint_20_destroy_parentNameStr_5();
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* text);
extern "C" void atexit_f(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_5(void* parents, ParentVisitor* visitor);
extern "C" int lambda_251b328c_op_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_4(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (lambda_251b328c_op_call(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((DAT_1458e0b28 & 1) == 0)
    {
        DAT_1458e0b28 |= 1;
        BSFixedString_ctor(&DAT_1458e0b20, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_5);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    BSTArray_ForEach_5(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224460

// @f4 0x140224560
// `anonymous namespace'::ForEachConnectPoint<<lambda_9dace97028ed6782c305bf9b35cffcb0> >   workshop.cpp:1034
namespace f4m_140224570 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString DAT_1458e0af0;
extern "C" unsigned int DAT_1458e0af8;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void ForEachConnectPoint_20_destroy_parentNameStr_6();
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* text);
extern "C" void atexit_f(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_6(void* parents, ParentVisitor* visitor);
extern "C" int lambda_5a6045c1_op_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_5(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (lambda_5a6045c1_op_call(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((DAT_1458e0af8 & 1) == 0)
    {
        DAT_1458e0af8 |= 1;
        BSFixedString_ctor(&DAT_1458e0af0, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_6);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    BSTArray_ForEach_6(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224570

// @f4 0x140224670
// `anonymous namespace'::ForEachConnectPoint<<lambda_e75324c6453d2a766407621717bc32eb> >   workshop.cpp:1034
namespace f4m_140224680 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString DAT_1458e0da0;
extern "C" unsigned int DAT_1458e0da8;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void ForEachConnectPoint_20_destroy_parentNameStr_7();
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* text);
extern "C" void atexit_f(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_7(void* parents, ParentVisitor* visitor);
extern "C" int lambda_e75324c6_op_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_6(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (lambda_e75324c6_op_call(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((DAT_1458e0da8 & 1) == 0)
    {
        DAT_1458e0da8 |= 1;
        BSFixedString_ctor(&DAT_1458e0da0, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_7);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    BSTArray_ForEach_7(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224680

// @f4 0x1402259f0
// TESObjectREFR::ForEachInventoryItem<<lambda_b936e10c806ebe91ac6aee7897ab0cd1> >   tesobjectrefr.h:1031
namespace f4m_140225a00 {
struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

struct Entries
{
    uint8_t unknown000[0x58];
    uint8_t list;
    uint8_t unknown059[0x1f];
    BSReadWriteLock lock;
};

struct Owner
{
    uint8_t unknown000[0xf8];
    Entries* entries;
};

struct Request
{
    void* source;
    void* item;
};

void BSTArray_ForEach_8(void* list, void* item);
void* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(void* manager, Request* request);

void TESObjectREFR_ForEachInventoryItem(Owner* owner, void* item, bool deferred)
{
    Entries* entries = owner->entries;
    if (entries)
    {
        BSAutoReadLock guard(&entries->lock);
        BSTArray_ForEach_8(&entries->list, item);
    }
    else if (!deferred)
    {
        void* manager = TESObjectREFR_HasContainer();
        if (manager)
        {
            Request request = { BGSInventoryItem_GetScratchItem(), item };
            TESContainer_ForEachContainerObject(manager, &request);
        }
    }
}
}   // namespace f4m_140225a00

// @f4 0x140225a80
// ExtraDataList::ForEachLinkedRefChild<Workshop::IsLocationValidPrimitiveVisitor>   extradatalist.h:1193
namespace f4m_140225a90 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_IsLocationValidPrimitiveVisitor_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_3(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (Workshop_IsLocationValidPrimitiveVisitor_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225a90

// @f4 0x140225cf0
// ExtraDataList::ForEachLinkedRefChild<<lambda_1e128cbe38dba0d5920c76feee2b9537> >   extradatalist.h:1210
namespace f4m_140225d00 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_1e128cbe_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_4(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_1e128cbe_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225d00

// @f4 0x140225dc0
// ExtraDataList::ForEachLinkedRefChild<<lambda_2babbac5dc73fef8a72e2345f5077f2b> >   extradatalist.h:1210
namespace f4m_140225dd0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_2babbac5_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_5(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_2babbac5_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225dd0

// @f4 0x140225e90
// ExtraDataList::ForEachLinkedRefChild<<lambda_3425b21465c2ac480084ac10efd61fca> >   extradatalist.h:1210
namespace f4m_140225ea0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_3425b214_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_6(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_3425b214_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140225ea0

// @f4 0x140225f60
// ExtraDataList::ForEachLinkedRefChild<<lambda_62556a53dcfbad14df71c0f619cc4df0> >   extradatalist.h:1210
namespace f4m_140225f70 {
struct Object_140225f70
{
    uint64_t key;                            
    uint64_t value;                          
};

struct SmallArray_140225f70
{
    uint32_t capacityAndStorage;             
    uint32_t unk04;                          
    union
    {
        void* heapEntries;                   
        uint64_t inlineStorage[2];           
    };                                       
    uint32_t count;                          

    Object_140225f70* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Object_140225f70*)inlineStorage;
        return (Object_140225f70*)heapEntries;
    }

    Object_140225f70* end()
    {
        if (!count)
            return 0;
        Object_140225f70* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Object_140225f70*)inlineStorage;
        else
            entries = (Object_140225f70*)heapEntries;
        return entries + count;
    }
};

struct FoundObject_140225f70
{
    uint8_t unk00[0x18];                     
    SmallArray_140225f70 entries;            
};

struct Owner_140225f70
{
    uint64_t unk00;                          
    uint8_t unk08[0x18];                     
    uint8_t lock[8];                         
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
FoundObject_140225f70* BaseExtraList_GetExtraData(void* source, uint8_t id);
int lambda_62556a53_op_call(void* context, uint64_t* value);

struct Guard_140225f70
{
    void* lock;                              
    explicit Guard_140225f70(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~Guard_140225f70() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void ExtraDataList_ForEachLinkedRefChild_7(Owner_140225f70* owner, void* context, uint64_t key)
{
    FoundObject_140225f70* found;
    {
        Guard_140225f70 guard(&owner->lock);
        found = BaseExtraList_GetExtraData(owner->unk08, 0x51);
    }

    if (!found)
        return;

    Object_140225f70* it = found->entries.begin();
    Object_140225f70* last = found->entries.end();
    for (; it != last; ++it)
    {
        if (it->key == key && lambda_62556a53_op_call(context, &it->value) != 1)
            break;
    }
}
}   // namespace f4m_140225f70

// @f4 0x140226030
// ExtraDataList::ForEachLinkedRefChild<<lambda_6cf27b34db9dc5f0aaddefe6cf0634a3> >   extradatalist.h:1210
namespace f4m_140226040 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_6cf27b34_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_2(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_6cf27b34_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226040

// @f4 0x140226100
// ExtraDataList::ForEachLinkedRefChild<<lambda_7de2ebf9674c28a09f16bcfba2ef5c0d> >   extradatalist.h:1210
namespace f4m_140226110 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_7de2ebf9_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_8(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_7de2ebf9_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226110

// @f4 0x1402262a0
// ExtraDataList::ForEachLinkedRefChild<<lambda_9b3c5070bffabcd1e8e9f6d91c3e9bd9> >   extradatalist.h:1210
namespace f4m_1402262b0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_9b3c5070_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_9b3c5070_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1402262b0

// @f4 0x140226370
// ExtraDataList::ForEachLinkedRefChild<<lambda_c37305b3f6272b59d7f9a705ea1d3f1c> >   extradatalist.h:1210
namespace f4m_140226380 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_c37305b3_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_9(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_c37305b3_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226380

// @f4 0x140226440
// ExtraDataList::ForEachLinkedRefChild<<lambda_cd295c8aa0760c305ad28b707ea851ed> >   extradatalist.h:1193
namespace f4m_140226450 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_cd295c8a_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_10(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_cd295c8a_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226450

// @f4 0x140226510
// ExtraDataList::ForEachLinkedRefChild<<lambda_e4fa970320c74d921b14f9ede8830313> >   extradatalist.h:1210
namespace f4m_140226520 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_e4fa9703_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_11(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_e4fa9703_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226520

// @f4 0x1402265e0
// ExtraDataList::ForEachLinkedRefChild<<lambda_f54552cd66e5556fa0eab40c781023e7> >   extradatalist.h:1210
namespace f4m_1402265f0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_f54552cd_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_12(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_f54552cd_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1402265f0

// @f4 0x1402266b0
// ExtraDataList::ForEachLinkedRefChild<<lambda_f7600202d23d603effe5e1f37b302a07> >   extradatalist.h:1210
namespace f4m_1402266c0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int lambda_f7600202_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_13(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (lambda_f7600202_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1402266c0

// @f4 0x140226780
// ExtraDataList::ForEachLinkedRefChild<Workshop::RecalculateResourcesLinkedRefChildVisitor>   extradatalist.h:1193
namespace f4m_140226790 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_RecalculateResourcesLinkedRefChildVisitor_op_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_14(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (Workshop_RecalculateResourcesLinkedRefChildVisitor_op_call(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226790

// @f4 0x140226850
// ExtraDataList::ForEachLinkedRefChild<Workshop::RunBedChecksLinkedRefChildVisitor>   extradatalist.h:1193
namespace f4m_140226860 {
class HandleManager;
class BGSKeyword;

template <uint32_t Bits1 = 21, uint32_t Bits2 = 5>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* prev = m_pObject;
            m_pObject = apObject;
            if (prev) {
                prev->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

class TESForm {
public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

struct HandleEntry {
    uint32_t m_flags;
    uint32_t m_pad;
    BSHandleRefObject* m_object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut) {
        uint32_t raw = arHandle.m_handle.m_handle;
        if (raw == 0) {
            arOut = 0;
            return arOut.m_pObject != 0;
        }
        uint32_t index = raw & 0x1fffff;
        uint32_t age = raw & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        T* obj = entry.m_object ? static_cast<T*>(entry.m_object) : 0;
        arOut = obj;
        uint32_t flags = entry.m_flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x3e00000) != age ||
            (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index) {
            arHandle.m_handle.m_handle = 0;
            arOut = 0;
        }
        return arOut.m_pObject != 0;
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t m_threadID;
    uint32_t m_lockCount;
};

class BSAutoReadLock {
public:
    BSReadWriteLock* m_lock;

    BSAutoReadLock(BSReadWriteLock& arLock) : m_lock(&arLock) {
        m_lock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (m_lock) {
            m_lock->UnlockRead();
        }
    }
};

struct LinkedRefChild {
    BGSKeyword* m_keyword;
    BSPointerHandle<TESObjectREFR> m_ref;
    uint32_t m_pad;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    uint32_t m_capacity;
    uint32_t m_pad1c;
    union {
        LinkedRefChild* m_heap;
        LinkedRefChild m_local[1];
    };
    uint32_t m_size;

    struct iterator {
        LinkedRefChild* m_ptr;
        iterator(LinkedRefChild* apPtr) : m_ptr(apPtr) {}
        LinkedRefChild& operator*() const { return *m_ptr; }
        LinkedRefChild* operator->() const { return m_ptr; }
        iterator& operator++() { ++m_ptr; return *this; }
        bool operator!=(const iterator& arRhs) const { return m_ptr != arRhs.m_ptr; }
    };

    LinkedRefChild* GetData() {
        return (m_capacity & 0x80000000u) ? m_local : m_heap;
    }

    iterator begin() {
        return iterator(m_size == 0 ? 0 : GetData());
    }

    iterator end() {
        return iterator(m_size == 0 ? 0 : GetData() + m_size);
    }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aType) const;

    BSExtraData* m_head;
    BSExtraData** m_tail;
    void* m_presence;
};

namespace Workshop {

void CheckBed(TESObjectREFR& arBed);

class RunBedChecksLinkedRefChildVisitor {
public:
    void operator()(TESObjectREFR& arRef) {
        CheckBed(arRef);
    }
};

} // namespace Workshop

class ExtraDataList {
public:
    uint64_t m_refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;

    template <class TFunc>
    void ForEachLinkedRefChild(TFunc& arFunc, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x140226860
template <>
void ExtraDataList::ForEachLinkedRefChild<Workshop::RunBedChecksLinkedRefChildVisitor>(
    Workshop::RunBedChecksLinkedRefChildVisitor& arFunc,
    BGSKeyword* apKeyword)
{
    ExtraLinkedRefChildren* pExtra;
    {
        BSAutoReadLock lock(ExtraRWLock);
        pExtra = static_cast<ExtraLinkedRefChildren*>(ExtraData.GetExtraData(0x51));
    }
    if (pExtra) {
        ExtraLinkedRefChildren::iterator it = pExtra->begin();
        ExtraLinkedRefChildren::iterator last = pExtra->end();
        for (ExtraLinkedRefChildren::iterator& cursor = it; cursor != last; ++cursor) {
            if (cursor->m_keyword == apKeyword) {
                BSPointerHandle<TESObjectREFR> handle = cursor->m_ref;
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spRef);
                if (spRef) {
                    arFunc(*spRef);
                }
            }
        }
    }
}
}   // namespace f4m_140226860

// @f4 0x140227690
// ExtraDataList::ForEachPowerLink<<lambda_086cbaef68aa1fed344b4ee87d6e56da> >   extradatalist.h:1266
namespace f4m_1402276a0 {
// ExtraDataList_ForEachPowerLink_2: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// lambda_086cbaef_op_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(ItemList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t lambda_086cbaef_op_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_2(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_hNull);
            if (lambda_086cbaef_op_call(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace f4m_1402276a0

// @f4 0x140227760
// ExtraDataList::ForEachPowerLink<<lambda_29e03b8854a5590ee1e24692737b2f74> >   extradatalist.h:1266
namespace f4m_140227770 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const Handle& arHandle) : m_handle(arHandle) {}

    Handle m_handle;
};

class TESObjectREFR;

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};

// src: PC_PDB_2019 (BaseExtraList)
// src: modding-community layout (head of the list, tail link, presence flags)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;    // src: PC_PDB_2019 0x140080680

    BSExtraData* pHead;         // 00
    BSExtraData** ppTail;       // 08
    uint8_t* pFlags;            // 10
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        T* pFirst = 0;
        if (size)
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

// src: reasoned name (one power link of a reference: the form id of the linked reference, then the link index)
struct PowerLinkEntry
{
    uint32_t uiFormID;          // 00
    uint32_t uiIndex;           // 04
};

// src: PC_PDB_2019 (ExtraPowerLinks; extra data type 0xd0)
// src: reasoned name (the member: the links of the reference)
class ExtraPowerLinks : public BSExtraData
{
public:
    BSTArray<PowerLinkEntry> kLinks;    // 18
};

// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008e630
    void RemovePowerLink(TESObjectREFR& arRef);

    template <class F>
    void ForEachPowerLink(const F& arFunc);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; AddChange in virtual slot 0d)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C();
    virtual void AddChange(uint32_t auiChangeFlags);   // 0d

    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: PC_PDB_2019 (the extra data list at 100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR> GetHandle();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef() { this->m_pObject->DecRefCount(); }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (<lambda_29e03b8854a5590ee1e24692737b2f74>, the lambda of Workshop.cpp handed to ForEachPowerLink)
// src: reasoned name (the member: the reference whose links are being removed)
namespace
{
struct lambda_29e03b8854a5590ee1e24692737b2f74
{
    TESObjectREFR* pRef;    // 00

    // Removes the reference from the power links of the linked reference.
    void operator()(TESObjectREFR& arLinked) const
    {
        arLinked.spExtraList->RemovePowerLink(*pRef);
        arLinked.AddChange(0x200);
    }
};
}

// src: PC_PDB_2019 0x140227770
// Hands the reference behind every power link of the list to the function; the list's read lock is held only
// for the search, and a link whose reference no longer exists is skipped.
template <>
void ExtraDataList::ForEachPowerLink<lambda_29e03b8854a5590ee1e24692737b2f74>(
    const lambda_29e03b8854a5590ee1e24692737b2f74& arFunc)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(GetExtraDataLocked(0xd0));
    if (pLinks)
    {
        BSTArray<PowerLinkEntry>::iterator it = pLinks->kLinks.ElementsBegin();
        BSTArray<PowerLinkEntry>::iterator itEnd = pLinks->kLinks.ElementsEnd();
        for (; it != itEnd; ++it)
        {
            // Q14: the link is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const BSTArray<PowerLinkEntry>::iterator& itCurrent = it;

            // Find the linked reference by its form id and take its handle, or the empty handle.
            TESObjectREFR* pLinked = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((*itCurrent).uiFormID));
            // Q14: the choice is made between the untyped handles inside the two handles and turned back into a
            // handle; choosing between the handles themselves writes the looked-up handle straight into the chosen
            // one and drops a copy the game makes.
            NiPointer<TESObjectREFR> splinked =
                LookupRefByHandle(pLinked ? pLinked->GetHandle().m_handle : BSUntypedPointerHandle_hNull.m_handle);

            // Hand the reference to the function while holding it.
            // Q14: the looked-up pointer is tested first and copied into the owning holder inside the test; one
            // holder taking the lookup's result tests the pointer again before the release.
            if (splinked)
            {
                BSScopedHandleRef<TESObjectREFR> spref(splinked);
                arFunc(*spref);
            }
        }
    }
}
}   // namespace f4m_140227770

// @f4 0x1402278b0
// ExtraDataList::ForEachPowerLink<<lambda_37f697e82a4d7a17db64f1eab3aa5d4f> >   extradatalist.h:1266
namespace f4m_1402278c0 {
// ExtraDataList_ForEachPowerLink_3: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// lambda_37f697e8_op_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(ItemList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t lambda_37f697e8_op_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_3(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_hNull);
            if (lambda_37f697e8_op_call(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace f4m_1402278c0

// @f4 0x140227a50
// ExtraDataList::ForEachPowerLink<<lambda_f072903c9f43c7a96682e3ea14407c08> >   extradatalist.h:1251
namespace f4m_140227a60 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

// The empty handle (placeholder name: not in the symbols).
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

class TESObjectREFR;
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T* ptr;
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size); }
};

class ExtraPowerLinks : public BSExtraData {
public:
    // Field names reasoned from the traversal: a form id and a value.
    struct Element {
        uint32_t uiFormID;
        uint32_t uiValue;
    };

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

// Capture names inferred from their use: fills the first two free slots.
struct lambda_f072903c9f43c7a96682e3ea14407c08 {
    BSPointerHandle<TESObjectREFR>& rhFirst;
    uint32_t& ruiFirst;
    BSPointerHandle<TESObjectREFR>& rhSecond;
    uint32_t& ruiSecond;

    void operator()(const BSPointerHandle<TESObjectREFR>& ahHandle, uint32_t auiValue) const
    {
        if (rhFirst.uiHandle == BSUntypedPointerHandle_hNull.uiHandle) {
            rhFirst = ahHandle;
            ruiFirst = auiValue;
        } else if (rhSecond.uiHandle == BSUntypedPointerHandle_hNull.uiHandle) {
            rhSecond = ahHandle;
            ruiSecond = auiValue;
        }
    }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    template <class F>
    void ForEachPowerLink(F& arFunc);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140227a60
template <class F>
void ExtraDataList::ForEachPowerLink(F& arFunc)
{
    ExtraPowerLinks* pLinks;
    {
        ReadGuard kGuard(ExtraRWLock);
        pLinks = static_cast<ExtraPowerLinks*>(ExtraData.GetExtraData(0xD0));
    }
    if (pLinks) {
        for (BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::iterator kIt = pLinks->PowerLinksA.begin(), kEnd = pLinks->PowerLinksA.end(); kIt != kEnd; ++kIt) {
            ExtraPowerLinks::Element* pLink = &*kIt;
            TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
            BSPointerHandle<TESObjectREFR> hRef = pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : BSUntypedPointerHandle_hNull;
            arFunc(hRef, pLink->uiValue);
        }
    }
}

template void ExtraDataList::ForEachPowerLink(lambda_f072903c9f43c7a96682e3ea14407c08&);
}   // namespace f4m_140227a60

// @f4 0x140227c90
// TESObjectCELL::ForEachReference<<lambda_3f2169ccefc70eb09a2669d4a0b9edc6> >   tesobjectcell.h:798
namespace f4m_140227ca0 {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int lambda_3f2169cc_op_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_3(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = lambda_3f2169cc_op_call(context, item);
    }
    return result;
}
}   // namespace f4m_140227ca0

// @f4 0x14022fca0
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpCompressedMeshShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_14022fcb0 {
// The flipped shape cast for compressed mesh shapes: the unit's shapeCastFlipped template for castShapeFunc over
// hknpCompressedMeshShape (src: PC_PDB_2019 0x14022fcb0). It sits in an anonymous namespace, so it keeps its FUN_ name.
// It casts the target shape against the query shape instead, then flips the hits back for the caller's collectors.

class hknpShape;
class hknpBody;
class hknpTriangleShape;
class hknpCollisionFilter;
struct hknpCollisionResult;

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (its data members)
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// Private stand-ins until include/ has these types.
// src: PDB 1.10.155 (member layout)
struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : public hkHandle<unsigned short, 0xFFFF, hknpMaterialIdBaseDiscriminant>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown008[0x18];
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    uint8_t unknown028[0x38];
};

struct hknpCollisionQueryContext
{
    uint8_t unknown000[0x10];
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint8_t unknown020[0x8];
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(const hkVector4f& castDirectionWS, hknpCollisionQueryCollector* childCollector)
    {
        m_castDirectionWS = castDirectionWS;
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hknpCollisionQueryCollector* m_childCollector;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
namespace hkAlgorithm
{
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

class hknpCompressedMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);
};

void hknpCastShapeFuncs_shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    flippedDirection.setNeg<3>(flippedDirection);

    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction = flippedDirection;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);

    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector,
            &flipBackStartCollector);
    }
    else
    {
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_14022fcb0

// @f4 0x14022fec0
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpDynamicCompoundShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_14022fed0 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpDynamicCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x14022fed0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpDynamicCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace f4m_14022fed0

// @f4 0x1402300e0
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpExternMeshShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_1402300f0 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpExternMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x1402300f0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpExternMeshShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace f4m_1402300f0

// @f4 0x140230300
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpHeightFieldShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_140230310 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpHeightFieldShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140230310
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpHeightFieldShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace f4m_140230310

// @f4 0x140230520
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpStaticCompoundShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_140230530 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpStaticCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140230530
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpStaticCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace f4m_140230530

// @f4 0x14023a8f0
// PowerUtils::PowerGrid::~PowerGrid   workshop.cpp:2236
namespace f4m_14023a900 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTScatterTableBaseStub;
void BSTScatterTableBase_dtor(BSTScatterTableBaseStub* apTable);
void BSTScatterTableBase_dtor_2(BSTScatterTableBaseStub* apTable);

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned int uiA;
        unsigned int uiB;
    };
}

template <class Key>
class BSTSet
{
public:
    ~BSTSet() { BSTScatterTableBase_dtor((BSTScatterTableBaseStub*)&uiPad08); }

    void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    char pad0c[0x24];
};

template <class Entry>
class BSTScatterTableBase
{
public:
    ~BSTScatterTableBase() { BSTScatterTableBase_dtor_2((BSTScatterTableBaseStub*)this); }

    __forceinline void ClearAndDelete()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        delete pEntry->value;
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiGood;      // 0c
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline void ClearAndDelete() { kTable.ClearAndDelete(); }

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;  // 08
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        char pad00[0x10];
    };

    class PowerGrid
    {
    public:
        ~PowerGrid();

        BSTHashMap<unsigned int, BSTSet<GridConnection>*> AdjacencyMap;  // 00
        BSTArray<GridSaveLoadData> LoadGameDataA;                       // 30
        unsigned int LoadElement;                                       // 48
        BSTArray<unsigned int> CurrentlyPoweredA;                       // 50
        float fCapacity;                                                // 68
        float fLoad;                                                    // 6c
    };
}

// src: PC_PDB_2019 0x14023a900
PowerUtils::PowerGrid::~PowerGrid()
{
    CurrentlyPoweredA.Free();
    AdjacencyMap.ClearAndDelete();
}
}   // namespace f4m_14023a900

// @f4 0x14023af20
// Workshop::hknpCountIntersectingRefsCollector::~hknpCountIntersectingRefsCollector
namespace f4m_14023af30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// The engine's heap.  src: modding community (MemoryManager::GetSingleton)
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A shared pair of names.
struct SharedNames {
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    volatile long refCount;
    BSFixedString first;
    BSFixedString second;
};

struct NamedObject {
    uint8_t unk00[0x408];
    uint8_t members[0x28];
    SharedNames* names;
};

void BSTBTreePolicy_dtor(void* members);
void hknpUniqueBodyIdHitCollector_dtor(NamedObject* object);

// Destroys the object: releases the shared names, the member block, then the base part.
void Workshop_hknpCountIntersectingRefsCollector_dtor(NamedObject* object) {
    SharedNames* names = object->names;
    if (names && _InterlockedDecrement(&names->refCount) == 0) {
        delete names;
    }
    BSTBTreePolicy_dtor(object->members);
    hknpUniqueBodyIdHitCollector_dtor(object);
}
}   // namespace f4m_14023af30

// @f4 0x14023c8d0
// Workshop::FindCurrentPowerGenerator::operator()   workshop.cpp:8766
namespace f4m_14023c8e0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull; // the null reference handle

namespace SplineUtils
{
bool GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arPoint, unsigned int auiMask, unsigned int& aruiType,
                              bool& arbBlocked);
}

struct PickRefUpdateEvent
{
    PickRefUpdateEvent(const BSPointerHandle<TESObjectREFR>& ahRef, bool abFlag0, bool abFlag1, bool abFlag2)
        : hRef(ahRef), bFlag0(abFlag0), bFlag1(abFlag1), bFlag2(abFlag2)
    {
    }

    BSPointerHandle<TESObjectREFR> hRef;
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace Workshop
{
template <class Event>
BSTEventSource<Event>& QSource();
}

extern unsigned int Workshop_LastPlacedSplineConnectionType;                   // the connection types looked for
extern unsigned int Workshop_CurrentPowerConnectionType;                   // the connection type found last
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentPowerConnection; // the reference picked last

namespace Workshop
{
// Remembers the power generator the player points at while placing a wire.
struct FindCurrentPowerGenerator
{
    void operator()(BSPointerHandle<TESObjectREFR> ahRef, const NiPoint3& arContactPoint);
};
}

// src: PC_PDB_2019 0x14023c8e0
void Workshop::FindCurrentPowerGenerator::operator()(BSPointerHandle<TESObjectREFR> ahRef, const NiPoint3& arContactPoint)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    unsigned int linkType = 0;
    bool hasLinks = false;
    if (SplineUtils::GetClosestConnectionType(spref, arContactPoint, Workshop_LastPlacedSplineConnectionType, linkType, hasLinks))
    {
        unsigned int uiOldType = Workshop_CurrentPowerConnectionType;
        Workshop_CurrentPowerConnectionType = linkType;
        if (linkType != uiOldType)
        {
            PickRefUpdateEvent kEvent(BSUntypedPointerHandle_hNull, false, false, true);
            QSource<PickRefUpdateEvent>().Notify(kEvent);
        }
        Workshop_hCurrentPowerConnection = ahRef;
    }
    else if (!hasLinks)
    {
        Workshop_hCurrentPowerConnection = ahRef;
    }
}
}   // namespace f4m_14023c8e0

// @f4 0x14023cb60
// Workshop::IsLocationValidPrimitiveVisitor::operator()   workshop.cpp:10944
namespace f4m_14023cb70 {
// addr: 0x14023cb70
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x14023cb70 (Workshop::IsLocationValidPrimitiveVisitor call operator)

struct BSHandleRefObject_14023cb70 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct NiPoint3_14023cb70 {
    float x, y, z;
};

struct TESObjectREFR_14023cb70 {
    char pad00[0x10];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    BSHandleRefObject_14023cb70 handleRef;
    char pad30[0x100 - 0x30];
    void* extraList;
};

template <class T>
struct NiPointer_14023cb70 {
    T* m_pObject;

    ~NiPointer_14023cb70() throw() {
        if (m_pObject) {
            BSHandleRefObject_14023cb70* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct IsLocationValidPrimitiveVisitor_14023cb70 {
    NiPoint3_14023cb70 kLocation;
    uint32_t uiPrimitiveCount;
    bool bValid;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t& handle, TESObjectREFR_14023cb70*& out);
// ExtraDataList::GetPrimitive
void* ExtraDataList_GetPrimitive(void* list);
// TESObjectREFR::IsLocationInsidePrimitive
bool TESObjectREFR_IsLocationInsidePrimitive(TESObjectREFR_14023cb70* ref, const NiPoint3_14023cb70& loc);

int Workshop_IsLocationValidPrimitiveVisitor_op_call(IsLocationValidPrimitiveVisitor_14023cb70* self, uint32_t& ahPrimitiveRef) {
    TESObjectREFR_14023cb70* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(ahPrimitiveRef, raw);
    NiPointer_14023cb70<TESObjectREFR_14023cb70> spprimitiveRef;
    spprimitiveRef.m_pObject = raw;
    if (spprimitiveRef.m_pObject && ExtraDataList_GetPrimitive(spprimitiveRef.m_pObject->extraList)) {
        ++self->uiPrimitiveCount;
        if (!((uint8_t)(spprimitiveRef.m_pObject->formFlags >> 11) & 1)) {
            self->bValid = TESObjectREFR_IsLocationInsidePrimitive(spprimitiveRef.m_pObject, self->kLocation);
        }
    }
    return self->bValid ? 0 : 1;
}
}   // namespace f4m_14023cb70

// @f4 0x14023d2e0
// Workshop::UpdateAllSplinesFunc::operator()   workshop.cpp:8862
namespace f4m_14023d2f0 {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
class HandleManager;
struct LOADED_REF_DATA;

// src: PC_PDB_2019 (reference handle layout)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: reasoned name (the invalid reference handle)
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

// src: RTTI (reference handle base); modding community (packed count)
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t QHandleIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (form layout)
class TESForm
{
public:
    virtual ~TESForm();

    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: RTTI (reference event sink bases)
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: modding community (event source layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingUnregistrations;
    bool notifying;
};

// src: RTTI (base classes); modding community (reference data layout)
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    ObjectRefHandle GetHandle(); // src: PC_PDB_2019 0x140411410

    TESObjectCELL* parentCell;
    NiPoint3 angle;
    NiPoint3 location;
    uint64_t unresolvedReferenceData;
    TESBoundObject* objectReference;
    uint16_t refScale;
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 (smart pointer type)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        if (object != replacement) {
            T* previous = object;
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }
    T& operator*() const { return *object; }

private:
    T* object;
};

// src: modding community (handle table entry layout)
struct BSPointerHandleManagerEntry
{
    uint32_t handle;
    BSHandleRefObject* object;
};

// src: reasoned name (the table indexed by reference handles)
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

// src: PC_PDB_2019 (reference handle lookup)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result)
    {
        uint32_t value = handle.handle;
        if (value) {
            uint32_t index = value & 0x1fffff;
            uint32_t age = value & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[index];
            result = static_cast<T*>(entry.object);
            if (!(entry.handle & 0x4000000) || (entry.handle & 0x3e00000) != age ||
                result->QHandleIndex() != index) {
                handle.handle = 0;
                result = nullptr;
            }
        } else {
            result = nullptr;
        }
        return result != nullptr;
    }
};

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};

// src: PC_PDB_2019 (BaseExtraList)
// src: modding-community layout (head of the list, tail link, presence flags)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;    // src: PC_PDB_2019 0x140080680

    BSExtraData* pHead;         // 00
    BSExtraData** ppTail;       // 08
    uint8_t* pFlags;            // 10
};

// src: reasoned name (one power link of a reference: the form id of the linked reference, then the link index)
struct PowerLinkEntry
{
    uint32_t uiFormID;          // 00
    uint32_t uiIndex;           // 04
};

// src: PC_PDB_2019 (ExtraPowerLinks; extra data type 0xd0)
// src: reasoned name (the member: the links of the reference)
class ExtraPowerLinks : public BSExtraData
{
public:
    BSTArray<PowerLinkEntry, BSTArrayHeapAllocator> kLinks;     // 18
};

// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    template <class F>
    void ForEachPowerLink(F& arFunc);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x14021f080
template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, const T& value);

// src: reasoned name (splines recorded after the update attempt)
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionItemsA;

namespace BSContainer
{
    // src: PC_PDB_2019 (callback return type)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace Workshop
{
    struct ContextData;

    // src: PC_PDB_2019 0x14023d2f0 (class layout)
    struct UpdateAllSplinesFunc
    {
        BSContainer::ForEachResult operator()(ObjectRefHandle ahSplineRef, unsigned int aLinkType);

        const ContextData& rContext;
        ObjectRefHandle hRef;
        bool bAllSplinesValid;
    };
}

namespace SplineUtils
{
    // src: PC_PDB_2019 (callback type); reasoned names (known and discovered endpoints)
    struct FindOtherEndpointFunc
    {
        explicit FindOtherEndpointFunc(const ObjectRefHandle& endpoint) :
            hEndpoint(endpoint), hOtherEnd(BSUntypedPointerHandle_hNull), uiOtherLinkType(0)
        {
        }

        BSContainer::ForEachResult operator()(ObjectRefHandle reference, unsigned int linkType)
        {
            if (reference.handle != hEndpoint.handle) {
                hOtherEnd = reference;
                uiOtherLinkType = linkType;
            }
            return hOtherEnd.handle != BSUntypedPointerHandle_hNull.handle ? BSContainer::kStop : BSContainer::kContinue;
        }

        ObjectRefHandle hEndpoint;
        ObjectRefHandle hOtherEnd;
        unsigned int uiOtherLinkType;
    };

    // src: PC_PDB_2019 0x140200b50
    bool UpdateSpline(const Workshop::ContextData* context, TESObjectREFR& spline,
                      TESObjectREFR& firstEnd, unsigned int firstLinkType,
                      TESObjectREFR& otherEnd, unsigned int otherLinkType);
}

// src: PC_PDB_2019 0x140227430 (ExtraDataList::ForEachPowerLink<SplineUtils::FindOtherEndpointFunc>)
// Hands the handle and link index of every power link of the list to the function until it answers stop; the
// list's read lock is held only for the search.
template <class F>
void ExtraDataList::ForEachPowerLink(F& arFunc)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(GetExtraDataLocked(0xd0));
    if (pLinks) {
        PowerLinkEntry* pIt = pLinks->kLinks.size ? static_cast<PowerLinkEntry*>(pLinks->kLinks.data) : 0;
        PowerLinkEntry* pEnd =
            pLinks->kLinks.size ? static_cast<PowerLinkEntry*>(pLinks->kLinks.data) + pLinks->kLinks.size : 0;
        for (; pIt != pEnd; ++pIt) {
            TESObjectREFR* pLinked = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pIt->uiFormID));
            BSPointerHandle<TESObjectREFR> hLinked(pLinked ? pLinked->GetHandle() : BSUntypedPointerHandle_hNull);
            if (arFunc(hLinked, pIt->uiIndex) == BSContainer::kStop)
                break;
        }
    }
}

// src: PC_PDB_2019 0x14023d2f0
BSContainer::ForEachResult Workshop::UpdateAllSplinesFunc::operator()(ObjectRefHandle ahSplineRef,
                                                                     unsigned int aLinkType)
{
    NiPointer<TESObjectREFR> spupdateRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spupdateRef);
    NiPointer<TESObjectREFR> spwireSpline;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahSplineRef, spwireSpline);

    if (spwireSpline && spupdateRef) {
        SplineUtils::FindOtherEndpointFunc wireEndFunc(hRef);
        spwireSpline->extraList->ForEachPowerLink(wireEndFunc);

        NiPointer<TESObjectREFR> spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(wireEndFunc.hOtherEnd, spotherEnd);
        if (spotherEnd) {
            bool updated = SplineUtils::UpdateSpline(&rContext, *spwireSpline, *spupdateRef, aLinkType,
                                                     *spotherEnd, wireEndFunc.uiOtherLinkType);
            bAllSplinesValid = bAllSplinesValid && updated;
        }

        AddUnique(Workshop_UpdatePositionItemsA, spwireSpline->GetHandle());
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_14023d2f0

// @f4 0x14023e590
// Workshop::hknpWorkshopIntersectCollector::`scalar deleting destructor'
namespace f4m_14023e5a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block, slot 2 frees one.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hknpCollector : public hkBaseObject {
public:
    char m_collector[0x18];
};

class hknpAnyHitCollector : public hknpCollector {
public:
    char m_hit[0x70];
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

struct BSTObjectArenaScrapAlloc {
};

template <class T, class Allocator, uint32_t N>
class BSTObjectArena {
public:
    BSTObjectArena();
    ~BSTObjectArena();

    char m_arena[0x40];
};

class hknpBSWorld;

namespace Workshop {

    // src: PC_PDB_2019 (layout from pack)
    class hknpWorkshopIntersectCollector : public hknpAnyHitCollector {
    public:
        void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }

        BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> IgnoreBodyA;
        const hknpBSWorld* pPhysicsWorld;
        bool bSinkable;
        bool IgnoreSplineIntersections;
    };

}

template <class T>
T* Create() { return new T; }

template Workshop::hknpWorkshopIntersectCollector* Create<Workshop::hknpWorkshopIntersectCollector>();
}   // namespace f4m_14023e5a0

// @f4 0x14023f140
// PowerUtils::PowerGrid::AddEdgeToNode   workshop.cpp:3578
namespace f4m_14023f150 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// shared end-of-chain marker of the scatter tables
extern char DAT_1436dc3a0[];

struct BSTScatterTableDefaultKVStorage {
};

struct BSTSetKeyValuePolicy {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    void SetValue(const V& value) { second = value; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        second = value;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

// a set entry holds only the key
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    void SetValue(const K&) {}
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const K&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                --lastFree;
                lastFree &= size - 1;
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14022a800
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->SetValue(value);
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_1436dc3a0)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray {
public:
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

class BSTArrayHeapAllocator;

namespace PowerUtils {

// one edge of the power grid: the node it leads to and the connection that carries it
struct GridConnection {
    GridConnection(unsigned int aNode, unsigned int aConnection) : uiNode(aNode), uiConnection(aConnection) {}
    bool operator==(const GridConnection& other) const { return uiNode == other.uiNode && uiConnection == other.uiConnection; }

    unsigned int uiNode;
    unsigned int uiConnection;
};

struct GridSaveLoadData;

class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> AdjacencySet;

private:
    void AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection);

public:
    BSTHashMap<unsigned int, AdjacencySet*, BSTDefaultScatterTable> AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    unsigned int LoadElement;
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

// edges are hashed by their eight bytes
template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection> {
    static bool Equal(const PowerUtils::GridConnection& left, const PowerUtils::GridConnection& right) { return left == right; }
    static unsigned int Hash(const PowerUtils::GridConnection& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
        return hash;
    }
};

// src: PC_PDB_2019 0x14023f150
// Adds an edge from one node to another, creating the node's edge set on first use.
void PowerUtils::PowerGrid::AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection)
{
    AdjacencySet* padjacencySet = 0;
    if (!AdjacencyMap.GetAt(aFromNode, padjacencySet)) {
        padjacencySet = new AdjacencySet;
        AdjacencyMap.SetAt(aFromNode, padjacencySet);
    }
    if (padjacencySet)
        padjacencySet->Insert(GridConnection(aToNode, aConnection));
}
}   // namespace f4m_14023f150

// @f4 0x140240150
// PowerUtils::PowerGrid::CalculateCapacityAndLoad   workshop.cpp:3206
namespace f4m_140240160 {
// PowerUtils_PowerGrid_CalculateCapacityAndLoad: 89 bytes.
// Real name (PC_PDB_2019): PowerUtils::PowerGrid::CalculateCapacityAndLoad
// Declaration: void PowerUtils::PowerGrid::CalculateCapacityAndLoad()
// Decorated: ?CalculateCapacityAndLoad@PowerGrid@PowerUtils@@QEAAXXZ
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x140240160

namespace PowerUtils
{
    struct GridAdjacencyMapNode;

    class PowerGrid
    {
    public:
        void CalculateCapacityAndLoad();

        uint64_t adjacencyMapHeader;    // 0x0
        char adjacencyTable[0x60];      // 0x8
        float fCapacity;                // 0x68
        float fLoad;                    // 0x6c
    };
}

// std::_Func_base<ForEachResult, GridAdjacencyMapNode&>: the callable held by the std::function.
class NodeFunctionImpl
{
public:
    virtual NodeFunctionImpl* _Copy(void* apWhere) const;
    virtual NodeFunctionImpl* _Move(void* apWhere);
    virtual int _Do_call(PowerUtils::GridAdjacencyMapNode& arNode);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDealloc);
};

// std::_Func_impl<_Callable_obj<lambda>>'s vtable for the lambda that sums each node's capacity and load.
extern const void* DAT_142c66888;

// std::function<ForEachResult(GridAdjacencyMapNode&)> holding the lambda (capturing the grid) in its small buffer.
struct NodeFunction
{
    __forceinline ~NodeFunction()
    {
        if (pImpl)
            pImpl->_Delete_this(pImpl != (NodeFunctionImpl*)this);
    }

    const void* pVtable;
    PowerUtils::PowerGrid* pGrid;
    void* pSpare;
    NodeFunctionImpl* pImpl;
};

// BSTScatterTableBase<...>::ForEachImpl<lambda>: the hash map's ForEach, given a wrapper holding the functor by reference.
struct NodeFunctionRef
{
    NodeFunction* pFunction;
};
void BSTScatterTableBase_ForEachImpl_2(void* apTable, NodeFunctionRef& arFunctor);

void PowerUtils::PowerGrid::CalculateCapacityAndLoad()
{
    fCapacity = 0.0f;
    fLoad = 0.0f;
    NodeFunction kFunction;
    kFunction.pVtable = &DAT_142c66888;
    kFunction.pGrid = this;
    kFunction.pImpl = (NodeFunctionImpl*)&kFunction;
    NodeFunctionRef kRef = { &kFunction };
    BSTScatterTableBase_ForEachImpl_2(adjacencyTable, kRef);
}
}   // namespace f4m_140240160

// @f4 0x140241150
// Workshop::PlacementItemData::Clear   workshop.cpp:4691
namespace f4m_140241160 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};

extern unsigned BSUntypedPointerHandle_hNull;   // the invalid handle value
extern float DAT_1436dbde0;   // default snap point query radius (48)

class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    unsigned uiHandle;
};

class TESObjectREFR;
template<class T> class BSPointerHandle : public BSUntypedPointerHandle {};

class hknpShape : public hkReferencedObject {};
class bhkNPCollisionObject;

namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;

    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
    __forceinline void reset() {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            if (_InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
    }
    T* pPtr;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() throw() {}
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator : BSTArrayIteratorBase {
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }
        T* pPtr;
    };
    __forceinline iterator begin() const {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return iterator(first);
    }
    __forceinline iterator end() const {
        T* last;
        if (!size) last = 0;
        else last = static_cast<T*>(data) + size;
        return iterator(last);
    }
    __forceinline void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* first = static_cast<T*>(data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i)
            first[i].~T();
    }
    __forceinline void clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
    __forceinline void ClearAndFree() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

namespace Workshop {
struct PlacementItemData {
    void Clear();

    BSPointerHandle<TESObjectREFR> hPlacementItem;
    BSTArray<hknpShape*> DropProxyA;
    BSTArray<bhkNPCollisionObject*> BodyA;
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent> > SnapPointsA;
    BSTSmartPointer<BSConnectPoint::Parent> spRecenterPoint;
    hkAabb DropProxyExtents;
    float SinkDepth;
    float ZOffset;
    float IntersectTolerance;
    float SnapPointQueryRadius;
    float ForwardCastZRot;
    float XYBoundOverride;
    float XBoundMinOverride;
    float XBoundMaxOverride;
    float YBoundMinOverride;
    float YBoundMaxOverride;
    float ZBoundMinOverride;
    float ZBoundMaxOverride;
    unsigned DropProxyIndex;
    bool AnythingIsGround;
    bool ClampUp;
    bool ForwardCast;
    bool Recenter;
    bool IgnoreSimpleIntersection;
    bool AllowUnsupportedStacking;
    bool IsSet;
    bool MustSnap;
    bool StacksWhenSnapped;
};

// src: PC_PDB_2019 0x140241160
void PlacementItemData::Clear() {
    IsSet = false;
    hPlacementItem = BSPointerHandle<TESObjectREFR>();
    SinkDepth = 0.0f;
    ZOffset = 0.0f;
    IntersectTolerance = 0.0f;
    ForwardCastZRot = 0.0f;
    XYBoundOverride = 0.0f;
    XBoundMinOverride = 0.0f;
    XBoundMaxOverride = 0.0f;
    YBoundMinOverride = 0.0f;
    YBoundMaxOverride = 0.0f;
    ZBoundMinOverride = 0.0f;
    ZBoundMaxOverride = 0.0f;
    DropProxyIndex = 0;
    SnapPointQueryRadius = DAT_1436dbde0;
    AnythingIsGround = false;
    ClampUp = false;
    ForwardCast = false;
    Recenter = false;
    IgnoreSimpleIntersection = false;
    AllowUnsupportedStacking = false;
    MustSnap = false;
    StacksWhenSnapped = false;
    spRecenterPoint.reset();
    for (hknpShape* shape : DropProxyA) {
        if (shape)
            shape->removeReference();
    }
    DropProxyA.clear();
    BodyA.clear();
    SnapPointsA.ClearAndFree();
}
}
}   // namespace f4m_140241160

// @f4 0x140241d30
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241d40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
struct NiQuaternion { float w, x, y, z; };
struct BSIntrusiveRefCounted { long refCount; };

namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
public:
    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;
template<>
// src: PC_PDB_2019 0x140241d40
void BSTArray<ParentPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ParentPtr* first = static_cast<ParentPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~ParentPtr();
}
}   // namespace f4m_140241d40

// @f4 0x140244c20
// Workshop::FindMagnetismRefrenceAlongLook::IsValid   workshop.cpp:8790
namespace f4m_140244c30 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern BSPointerHandle<TESObjectREFR> Workshop_hPlacementItem; // the reference being placed
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop; // the current workshop

namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    bool WorkshopCanCreateRef(const TESObjectREFR* apWorkshop, const TESObjectREFR& arRef);

    class FindMagnetismRefrenceAlongLook
    {
    public:
        bool IsValid(TESObjectREFR& arRef) const;
    };
}

// src: PC_PDB_2019 0x140244c30
bool Workshop::FindMagnetismRefrenceAlongLook::IsValid(TESObjectREFR& arRef) const
{
    bool bValid = false;
    if (!(arRef.GetHandle() == Workshop_hPlacementItem))
    {
        NiPointer<TESObjectREFR> spWorkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spWorkshop);
        bValid = IsWorkshopItem(arRef) || WorkshopCanCreateRef(spWorkshop, arRef);
    }
    return bValid;
}
}   // namespace f4m_140244c30

// @f4 0x140248010
// Workshop::WorkshopReferenceEventSink::ProcessEvent   workshop.cpp:11989
namespace f4m_140248020 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class TESForm;
class BGSKeyword;
class TESObjectREFR;

// A reference's extra data.  src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForTemplatedRef) const;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0, pExtraList at 0x100)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
    void* unke8;
    void* unkf0;
    void* unkf8;
    ExtraDataList* pExtraList;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a reference's destruction stage changes.  src: PC_PDB_2019 (TESDestructionStageChangedEvent)
struct TESDestructionStageChangedEvent {
    NiPointer<TESObjectREFR> hObject;
    uint32_t uiStartingStage;
    uint32_t uiEndingStage;
};

// Sent when a reference is opened or closed.  src: PC_PDB_2019 (TESOpenCloseEvent)
struct TESOpenCloseEvent;
struct TESHarvestEvent {
    struct ItemHarvested;
};
namespace LocationLinked {
struct Event;
}
namespace Bleedout {
struct Event;
}

// The game's task queue.  src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface {
public:
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arItem, bool abNeedsRepair, bool abDestroyed);
};

// The task queue singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// The keyword linking a workshop item to its workshop.
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {

bool ItemNeedsRepair(const TESObjectREFR* apRef);

// Forwards reference events to the workshop of the reference.  src: PC_PDB_2019 (Workshop::WorkshopReferenceEventSink)
class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>,
                                   public BSTEventSink<TESDestructionStageChangedEvent>,
                                   public BSTEventSink<TESHarvestEvent::ItemHarvested>,
                                   public BSTEventSink<LocationLinked::Event>,
                                   public BSTEventSink<Bleedout::Event> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent& arEvt, BSTEventSource<TESDestructionStageChangedEvent>*);
};

// Queues a destruction event for the workshop when a linked item is destroyed or needs repair.
// src: PC_PDB_2019 0x140248020
BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const TESDestructionStageChangedEvent& arEvt, BSTEventSource<TESDestructionStageChangedEvent>*)
{
    NiPointer<TESObjectREFR> spRef(arEvt.hObject);
    if (spRef) {
        TESObjectREFR* pWorkshop = spRef->pExtraList->GetLinkedRef(DAT_1458dff40, true);
        if (pWorkshop) {
            bool bNeedsRepair = ItemNeedsRepair(spRef);
            bool bDestroyed = arEvt.uiEndingStage == 0 && arEvt.uiStartingStage > 0;
            if (bNeedsRepair || bDestroyed) {
                TaskQueueInterface_pInstance->QueueProcessWorkshopDestructionEvent(*pWorkshop, *spRef, bNeedsRepair, bDestroyed);
            }
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_140248020

// @f4 0x1402480c0
// Workshop::WorkshopReferenceEventSink::ProcessEvent   workshop.cpp:11952
namespace f4m_1402480d0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class TESForm;
class BGSKeyword;
class TESObjectREFR;

// A reference's extra data.  src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForTemplatedRef) const;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0, pExtraList at 0x100)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
    void* unke8;
    void* unkf0;
    void* unkf8;
    ExtraDataList* pExtraList;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct TESDestructionStageChangedEvent;

// Sent when a reference is opened or closed.  src: PC_PDB_2019 (TESOpenCloseEvent)
struct TESOpenCloseEvent {
    NiPointer<TESObjectREFR> pRef;
    NiPointer<TESObjectREFR> pActiveRef;
    bool bOpened;
};

struct TESHarvestEvent {
    struct ItemHarvested;
};
namespace LocationLinked {
struct Event;
}
namespace Bleedout {
struct Event;
}

// An activator form.  src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI {
public:
    static bool IsSwitch(const TESForm* apForm);
};

// The game's task queue.  src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface {
public:
    void QueueProcessWorkshopSwitchEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arSwitch, bool abOpened);
};

// The task queue singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// The keyword linking a workshop item to its workshop.
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {

bool ItemNeedsRepair(const TESObjectREFR* apRef);

// Forwards reference events to the workshop of the reference.  src: PC_PDB_2019 (Workshop::WorkshopReferenceEventSink)
class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>,
                                   public BSTEventSink<TESDestructionStageChangedEvent>,
                                   public BSTEventSink<TESHarvestEvent::ItemHarvested>,
                                   public BSTEventSink<LocationLinked::Event>,
                                   public BSTEventSink<Bleedout::Event> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*);
};

// Queues a switch event for the workshop when a linked switch that needs no repair is opened or closed.
// src: PC_PDB_2019 0x1402480d0
BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*)
{
    NiPointer<TESObjectREFR> spRef(arEvt.pRef);
    if (arEvt.pRef) {
        TESObjectREFR* pWorkshop = arEvt.pRef->pExtraList->GetLinkedRef(DAT_1458dff40, true);
        if (pWorkshop && TESObjectACTI::IsSwitch(arEvt.pRef->pObjectReference) && !ItemNeedsRepair(arEvt.pRef)) {
            TaskQueueInterface_pInstance->QueueProcessWorkshopSwitchEvent(*pWorkshop, *spRef, arEvt.bOpened);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_1402480d0

// @f4 0x14024b610
// PowerUtils::PowerGrid::SaveGame   workshop.cpp:3269
namespace f4m_14024b620 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *, const void *, unsigned, unsigned,
                          unsigned);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, unsigned, unsigned);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  void *methods;
  char *buffer;
  unsigned capacity, position;
  template <class T> void write(T const *source, unsigned bytes = sizeof(T)) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), 0);
      return;
    }
    T value = *source;
    unsigned end = position + sizeof(T);
    if (end > capacity)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(buffer + position) = value;
    position = end;
  }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
namespace PowerUtils {
struct GridSaveLoadData {
  unsigned from, to, connection;
};
} // namespace PowerUtils
class ChunkQueue_140239720 : private BSTObjectArenaScrapAllocBase {
public:
  typedef PowerUtils::GridSaveLoadData Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ChunkQueue_140239720()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~ChunkQueue_140239720();
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

struct EdgeCollector;
struct CollectorMethods {
  void *invokeMethods[4];
  void (*dispose)(EdgeCollector *, bool);
};
extern const CollectorMethods DAT_142c668c8;
struct EdgeCollector {
  const CollectorMethods *methods;
  ChunkQueue_140239720 *edges;
};
struct CollectEdges {
  EdgeCollector storage;
  void *allocator;
  EdgeCollector *active;
  explicit CollectEdges(ChunkQueue_140239720 &edges) {
    storage.methods = &DAT_142c668c8;
    storage.edges = &edges;
    active = &storage;
  }
  ~CollectEdges() {
    if (active)
      active->methods->dispose(active, active != &storage);
  }
};
struct GridAdjacencyMap {
  void *allocator;
  char table[40];
};
extern void BSTScatterTableBase_ForEachImpl_2(const void *, CollectEdges *const &);
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned &operator[](unsigned i) { return static_cast<unsigned *>(data)[i]; }
};
namespace PowerUtils {
class PowerGrid {
  GridAdjacencyMap AdjacencyMap;
  FormArray LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;
  float fCapacity, fLoad;

public:
  void SaveGame(BGSSaveFormBuffer *);
};

// src: PC_PDB_2019 0x14024b620
void PowerGrid::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  ChunkQueue_140239720 EdgeAndConnectionSaveA;
  {
    CollectEdges visitor(EdgeAndConnectionSaveA);
    BSTScatterTableBase_ForEachImpl_2(AdjacencyMap.table, &visitor);
  }
  unsigned uiedgeASize = EdgeAndConnectionSaveA.size;
  apSaveGameBuffer->write<unsigned>(&uiedgeASize);
  ChunkQueue_140239720::Iterator it = EdgeAndConnectionSaveA.begin();
  ChunkQueue_140239720::Iterator end = EdgeAndConnectionSaveA.end();
  for (; it.value != end.value; it.advance()) {
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, it.value->from, 0);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, it.value->to, 0);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, it.value->connection, 0);
  }
  apSaveGameBuffer->write<float>(&fCapacity);
  apSaveGameBuffer->write<float>(&fLoad);
  FormArray *powered = &CurrentlyPoweredA;
  unsigned count = powered ? CurrentlyPoweredA.size : 0;
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, CurrentlyPoweredA[i], 0);
}
} // namespace PowerUtils
}   // namespace f4m_14024b620

// @f4 0x1429bad20
// `dynamic initializer for 'bWorkshopEnableGridBasedSnapping''   workshop.cpp:15485
namespace f4m_1429bad30 {
// src: PC_PDB_2019 0x1429bad30: bWorkshopEnableGridBasedSnapping. One definition, two functions: its dynamic initializer 0x1429bad30 and its atexit
// destructor 0x142b5f430.
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);
}   // namespace f4m_1429bad30

// @f4 0x1429bade0
// `dynamic initializer for 'bWorkshopItemCastSphere''   workshop.cpp:15484
namespace f4m_1429badf0 {
// src: PC_PDB_2019 0x1429badf0: bWorkshopItemCastSphere. One definition, two functions: its dynamic initializer 0x1429badf0 and its atexit
// destructor 0x142b5f4b0.
SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
}   // namespace f4m_1429badf0

// @f4 0x1429bbef0
// `dynamic initializer for 'fWorkshopSnapIntersectAdjust''   workshop.cpp:15548
namespace f4m_1429bbf00 {
// src: PC_PDB_2019 0x1429bbf00: fWorkshopSnapIntersectAdjust. One definition, two functions: its dynamic initializer 0x1429bbf00 and its atexit
// destructor 0x142b5fef0.
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);
}   // namespace f4m_1429bbf00

// @f4 0x1429bc040
// `dynamic initializer for 'fWorkshopSplineMaxSlack''   workshop.cpp:1404
namespace f4m_1429bc050 {
// src: PC_PDB_2019 0x1429bc050: fWorkshopSplineMaxSlack. One definition, two functions: its dynamic initializer 0x1429bc050 and its atexit
// destructor 0x142b5ffb0.
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
}   // namespace f4m_1429bc050

// @f4 0x1429bc0b0
// `dynamic initializer for 'fWorkshopSplineMinSlack''   workshop.cpp:1403
namespace f4m_1429bc0c0 {
// src: PC_PDB_2019 0x1429bc0c0: fWorkshopSplineMinSlack. One definition, two functions: its dynamic initializer 0x1429bc0c0 and its atexit
// destructor 0x142b5fff0.
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
}   // namespace f4m_1429bc0c0

// @f4 0x1429bc520
// `dynamic initializer for 'sIn''   workshop.cpp:145
namespace f4m_1429bc530 {
// src: PC_PDB_2019 0x1429bc530: sIn. One definition, two functions: its dynamic initializer 0x1429bc530 and its atexit
// destructor 0x142b60300.
SettingT<GameSettingCollection> sIn("sIn", "In");
}   // namespace f4m_1429bc530

// @f4 0x1429bc580
// `dynamic initializer for 'sOut''   workshop.cpp:146
namespace f4m_1429bc590 {
// src: PC_PDB_2019 0x1429bc590: sOut. One definition, two functions: its dynamic initializer 0x1429bc590 and its atexit
// destructor 0x142b60340.
SettingT<GameSettingCollection> sOut("sOut", "Out");
}   // namespace f4m_1429bc590

// @f4 0x1429bc5e0
// `dynamic initializer for 'sTerminalLinkKeywordPrefix''   workshop.cpp:4238
namespace f4m_1429bc5f0 {
// src: PC_PDB_2019 0x1429bc5f0: sTerminalLinkKeywordPrefix. One definition, two functions: its dynamic initializer 0x1429bc5f0 and its atexit
// destructor 0x142b60380.
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");
}   // namespace f4m_1429bc5f0

// @f4 0x1429bc640
// `dynamic initializer for 'sWireDisplayName''   workshop.cpp:144
namespace f4m_1429bc650 {
// src: PC_PDB_2019 0x1429bc650: sWireDisplayName. One definition, two functions: its dynamic initializer 0x1429bc650 and its atexit
// destructor 0x142b603c0.
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
}   // namespace f4m_1429bc650

// @f4 0x1429bc820
// `dynamic initializer for 'sWorkshopMenuBuildText''   workshop.cpp:139
namespace f4m_1429bc830 {
// src: PC_PDB_2019 0x1429bc830: sWorkshopMenuBuildText. One definition, two functions: its dynamic initializer 0x1429bc830 and its atexit
// destructor 0x142b60500.
SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
}   // namespace f4m_1429bc830

// @f4 0x1429bc880
// `dynamic initializer for 'sWorkshopMenuComponentsText''   workshop.cpp:141
namespace f4m_1429bc890 {
// src: PC_PDB_2019 0x1429bc890: sWorkshopMenuComponentsText. One definition, two functions: its dynamic initializer 0x1429bc890 and its atexit
// destructor 0x142b60540.
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
}   // namespace f4m_1429bc890

// @f4 0x1429bc8e0
// `dynamic initializer for 'sWorkshopMenuLogicText''   workshop.cpp:143
namespace f4m_1429bc8f0 {
// src: PC_PDB_2019 0x1429bc8f0: sWorkshopMenuLogicText. One definition, two functions: its dynamic initializer 0x1429bc8f0 and its atexit
// destructor 0x142b60580.
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
}   // namespace f4m_1429bc8f0

// @f4 0x1429bc940
// `dynamic initializer for 'sWorkshopMenuRepairText''   workshop.cpp:140
namespace f4m_1429bc950 {
// src: PC_PDB_2019 0x1429bc950: sWorkshopMenuRepairText. One definition, two functions: its dynamic initializer 0x1429bc950 and its atexit
// destructor 0x142b605c0.
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
}   // namespace f4m_1429bc950

// @f4 0x1429bd020
// `dynamic initializer for 'uWorkshopLogicGateLoopFailsafe''   workshop.cpp:151
namespace f4m_1429bd030 {
// src: PC_PDB_2019 0x1429bd030: uWorkshopLogicGateLoopFailsafe. One definition, two functions: its dynamic initializer 0x1429bd030 and its atexit
// destructor 0x142b60b00.
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
}   // namespace f4m_1429bd030

// @f4 0x1429bd080
// `dynamic initializer for 'uWorkshopSnapTargetOnlyThreshold''   workshop.cpp:154
namespace f4m_1429bd090 {
// src: PC_PDB_2019 0x1429bd090: uWorkshopSnapTargetOnlyThreshold. One definition, two functions: its dynamic initializer 0x1429bd090 and its atexit
// destructor 0x142b60b40.
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);
}   // namespace f4m_1429bd090

// @f4 0x142b5f420
// `dynamic atexit destructor for 'bWorkshopEnableGridBasedSnapping''
namespace f4m_142b5f430 {
// src: PC_PDB_2019 0x1429bad30: bWorkshopEnableGridBasedSnapping. One definition, two functions: its dynamic initializer 0x1429bad30 and its atexit
// destructor 0x142b5f430.
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);
}   // namespace f4m_142b5f430

// @f4 0x142b5f4a0
// `dynamic atexit destructor for 'bWorkshopItemCastSphere''
namespace f4m_142b5f4b0 {
// src: PC_PDB_2019 0x1429badf0: bWorkshopItemCastSphere. One definition, two functions: its dynamic initializer 0x1429badf0 and its atexit
// destructor 0x142b5f4b0.
SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
}   // namespace f4m_142b5f4b0

// @f4 0x142b5fee0
// `dynamic atexit destructor for 'fWorkshopSnapIntersectAdjust''
namespace f4m_142b5fef0 {
// src: PC_PDB_2019 0x1429bbf00: fWorkshopSnapIntersectAdjust. One definition, two functions: its dynamic initializer 0x1429bbf00 and its atexit
// destructor 0x142b5fef0.
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);
}   // namespace f4m_142b5fef0

// @f4 0x142b5ffa0
// `dynamic atexit destructor for 'fWorkshopSplineMaxSlack''
namespace f4m_142b5ffb0 {
// src: PC_PDB_2019 0x1429bc050: fWorkshopSplineMaxSlack. One definition, two functions: its dynamic initializer 0x1429bc050 and its atexit
// destructor 0x142b5ffb0.
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
}   // namespace f4m_142b5ffb0

// @f4 0x142b5ffe0
// `dynamic atexit destructor for 'fWorkshopSplineMinSlack''
namespace f4m_142b5fff0 {
// src: PC_PDB_2019 0x1429bc0c0: fWorkshopSplineMinSlack. One definition, two functions: its dynamic initializer 0x1429bc0c0 and its atexit
// destructor 0x142b5fff0.
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
}   // namespace f4m_142b5fff0

// @f4 0x142b60120
// `dynamic atexit destructor for 'fWorkshopWireMaxLength''
namespace f4m_142b60130 {
// src: PC_PDB_2019 0x1429bc2f0: fWorkshopWireMaxLength. One definition, two functions: its dynamic initializer 0x1429bc2f0 and its atexit
// destructor 0x142b60130.
SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
}   // namespace f4m_142b60130

// @f4 0x142b602f0
// `dynamic atexit destructor for 'sIn''
namespace f4m_142b60300 {
// src: PC_PDB_2019 0x1429bc530: sIn. One definition, two functions: its dynamic initializer 0x1429bc530 and its atexit
// destructor 0x142b60300.
SettingT<GameSettingCollection> sIn("sIn", "In");
}   // namespace f4m_142b60300

// @f4 0x142b60330
// `dynamic atexit destructor for 'sOut''
namespace f4m_142b60340 {
// src: PC_PDB_2019 0x1429bc590: sOut. One definition, two functions: its dynamic initializer 0x1429bc590 and its atexit
// destructor 0x142b60340.
SettingT<GameSettingCollection> sOut("sOut", "Out");
}   // namespace f4m_142b60340

// @f4 0x142b60370
// `dynamic atexit destructor for 'sTerminalLinkKeywordPrefix''
namespace f4m_142b60380 {
// src: PC_PDB_2019 0x1429bc5f0: sTerminalLinkKeywordPrefix. One definition, two functions: its dynamic initializer 0x1429bc5f0 and its atexit
// destructor 0x142b60380.
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");
}   // namespace f4m_142b60380

// @f4 0x142b603b0
// `dynamic atexit destructor for 'sWireDisplayName''
namespace f4m_142b603c0 {
// src: PC_PDB_2019 0x1429bc650: sWireDisplayName. One definition, two functions: its dynamic initializer 0x1429bc650 and its atexit
// destructor 0x142b603c0.
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
}   // namespace f4m_142b603c0

// @f4 0x142b604f0
// `dynamic atexit destructor for 'sWorkshopMenuBuildText''
namespace f4m_142b60500 {
// src: PC_PDB_2019 0x1429bc830: sWorkshopMenuBuildText. One definition, two functions: its dynamic initializer 0x1429bc830 and its atexit
// destructor 0x142b60500.
SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
}   // namespace f4m_142b60500

// @f4 0x142b60530
// `dynamic atexit destructor for 'sWorkshopMenuComponentsText''
namespace f4m_142b60540 {
// src: PC_PDB_2019 0x1429bc890: sWorkshopMenuComponentsText. One definition, two functions: its dynamic initializer 0x1429bc890 and its atexit
// destructor 0x142b60540.
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
}   // namespace f4m_142b60540

// @f4 0x142b60570
// `dynamic atexit destructor for 'sWorkshopMenuLogicText''
namespace f4m_142b60580 {
// src: PC_PDB_2019 0x1429bc8f0: sWorkshopMenuLogicText. One definition, two functions: its dynamic initializer 0x1429bc8f0 and its atexit
// destructor 0x142b60580.
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
}   // namespace f4m_142b60580

// @f4 0x142b605b0
// `dynamic atexit destructor for 'sWorkshopMenuRepairText''
namespace f4m_142b605c0 {
// src: PC_PDB_2019 0x1429bc950: sWorkshopMenuRepairText. One definition, two functions: its dynamic initializer 0x1429bc950 and its atexit
// destructor 0x142b605c0.
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
}   // namespace f4m_142b605c0

// @f4 0x142b60af0
// `dynamic atexit destructor for 'uWorkshopLogicGateLoopFailsafe''
namespace f4m_142b60b00 {
// src: PC_PDB_2019 0x1429bd030: uWorkshopLogicGateLoopFailsafe. One definition, two functions: its dynamic initializer 0x1429bd030 and its atexit
// destructor 0x142b60b00.
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
}   // namespace f4m_142b60b00

// @f4 0x142b60b30
// `dynamic atexit destructor for 'uWorkshopSnapTargetOnlyThreshold''
namespace f4m_142b60b40 {
// src: PC_PDB_2019 0x1429bd090: uWorkshopSnapTargetOnlyThreshold. One definition, two functions: its dynamic initializer 0x1429bd090 and its atexit
// destructor 0x142b60b40.
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);
}   // namespace f4m_142b60b40
