#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140203270
// <lambda_191f9eff4c8dc3dbcd85e712bbf53287>::operator()   workshop.cpp:3662
namespace f4m_140203280 {
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142c66988[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void BSTScatterTableBase_ForEachImpl(void*, void*);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

enum ForEachResult { Stop = 0, Continue = 1, SkipChildren = 2 };

struct GridAdjacencyMapNode
{
    uint32_t uiFormID;
    uint8_t pad4[0x4];
    void* pConnectionSet;
};

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

struct Capture
{
    uint8_t* pFlag;
    void* state;
    void* arNode;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

struct GridSetShimFunctor
{
    FuncClass** ppfn;
};

struct CheckConsistencyLambda
{
    uint8_t* m0;
    uint64_t m8;

    ForEachResult lambda_191f9eff_op_call(GridAdjacencyMapNode& arNode) const;
};

ForEachResult CheckConsistencyLambda::lambda_191f9eff_op_call(GridAdjacencyMapNode& arNode) const
{
    Capture capture;
    capture.pFlag = m0;
    capture.state = (uint8_t*)this + 8;
    capture.arNode = &arNode;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, 0);
    if ((&impl)[0] == nullptr)
        std::_Xbad_alloc();

    ((void**)impl)[0] = (void*)&DAT_142c66988;
    (&impl->capture.pFlag)[0] = capture.pFlag;
    (&impl->capture.state)[0] = capture.state;
    (&impl->capture.arNode)[0] = capture.arNode;

    FuncClass fn;
    void* connectionSet = arNode.pConnectionSet;
    fn.impl = (FuncVt*)impl;
    if (connectionSet != nullptr)
    {
        FuncClass* pfn = &fn;
        GridSetShimFunctor shim;
        shim.ppfn = &pfn;
        BSTScatterTableBase_ForEachImpl((uint8_t*)connectionSet + 8, &shim);
    }

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return *m0 ? Continue : Stop;
}
}   // namespace f4m_140203280

// @f4 0x140203370
// <lambda_99b9e662d59d0132ee41231142149a68>::operator()   workshop.cpp:2226
namespace f4m_140203380 {
// src: PC_PDB_2019 0x140203380 (parameter type arGridConnection)
struct arGridConnection {
    uint32_t first;   // src: reasoned
    uint32_t second;  // src: reasoned
};

// src: reasoned
struct ConnectionGraph_140203380;

void PowerUtils_PowerGrid_AddEdgeToNode(ConnectionGraph_140203380* graph, uint32_t from, uint32_t to, uint32_t data);

// Captures of the Workshop.cpp lambda (by reference). src: reasoned
struct Lambda_140203380 {
    uint32_t* node;                          // src: reasoned
    ConnectionGraph_140203380** graph;       // src: reasoned

    uint32_t lambda_99b9e662_op_call(const arGridConnection& connection) const;
};

// src: PC_PDB_2019 0x140203380 (<lambda>::operator())
uint32_t Lambda_140203380::lambda_99b9e662_op_call(const arGridConnection& connection) const {
    uint32_t self = *node;
    uint32_t other = connection.first;
    uint32_t data = connection.second;
    ConnectionGraph_140203380* target = *graph;
    if (self != other) {
        PowerUtils_PowerGrid_AddEdgeToNode(target, self, other, data);
        PowerUtils_PowerGrid_AddEdgeToNode(target, other, self, data);
    }
    return 1;
}
}   // namespace f4m_140203380

// @f4 0x140203490
// <lambda_8ba356dbbf18a838113817372862be6e>::operator()   workshop.cpp:2643
namespace f4m_1402034a0 {
struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xd4];
    void* extraData;
};

struct RefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long refs;
};

struct Handle
{
    int value;
};

class GridSaveArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct LinkVisitor
{
    Handle* firstEndpoint;
    volatile int* firstType;
    Handle* secondEndpoint;
    volatile int* secondType;
};

struct Scratch
{
    volatile int linkType1;
    volatile int linkType2;
    Handle currentHandle;
    Object* spconnector;
    Object* spinputItem;
    Object* __restrict itemArgument;
    LinkVisitor visitor;
};

struct VisitPowerLink
{
    Object** input;
    GridSaveArray** output;

    int lambda_8ba356db_op_call(void* connector, int linkType) const;
};

extern float DAT_142c4b1f0;
extern int BSUntypedPointerHandle_hNull;

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* BSTArray_Add(void*, void*, float, int);
void* ExtraDataList_ForEachPowerLink(void*, void*);
unsigned char TESObjectREFR_IsSpline(void*) throw();
Handle* TESObjectREFR_GetHandle(void*, void*);

int VisitPowerLink::lambda_8ba356db_op_call(void* connector, int linkType) const
{
    Scratch scratch;
    Handle hendpoint2;
    Handle hendpoint1;

    if (linkType == 1)
    {
        scratch.spconnector = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(connector, &scratch.spconnector);
        Object* object = scratch.spconnector;
        if (object != 0)
        {
            unsigned char spline = TESObjectREFR_IsSpline(object);
            Object* releaseConnector = object;
            if (spline != 0)
            {
                int emptyHandle = BSUntypedPointerHandle_hNull;
                scratch.linkType1 = 0;
                scratch.linkType2 = 0;
                hendpoint2.value = emptyHandle;
                hendpoint1.value = emptyHandle;
                void* extraData = object->extraData;
                scratch.visitor.firstEndpoint = &hendpoint1;
                scratch.visitor.firstType = &scratch.linkType1;
                scratch.visitor.secondEndpoint = &hendpoint2;
                scratch.visitor.secondType = &scratch.linkType2;
                ExtraDataList_ForEachPowerLink(extraData, &scratch.visitor);

                Handle* current = TESObjectREFR_GetHandle(*input, &scratch.currentHandle);
                Handle* first = &hendpoint1;
                Handle* second = &hendpoint2;
                int value = current->value;
                Handle* endpoint = hendpoint1.value == value ? second : first;
                (&scratch.spinputItem)[0] = 0;
                BSPointerHandleManagerInterface_GetSmartPointer(endpoint, &scratch.spinputItem);

                Object* original = object;
                if (scratch.spinputItem != 0)
                {
                    _InterlockedIncrement(&scratch.spinputItem->refs);
                    GridSaveArray** __restrict array = (&output)[0];
                    Object* item = scratch.spinputItem;
                    float weight = DAT_142c4b1f0;
                    GridSaveArray* saveArray = *array;
                    (&scratch.itemArgument)[0] = item;
                    BSTArray_Add(saveArray, &scratch.itemArgument, weight, 0);

                    RefObject* ref = (RefObject*)&item->handleRef;
                    long remaining = _InterlockedDecrement(&ref->refs);
                    if ((remaining & 0x3ff) == 0)
                        ref->DeleteThis();

                    original = scratch.spconnector;
                }
                releaseConnector = original;
            }

            RefObject* ref = (RefObject*)&releaseConnector->handleRef;
            long remaining = _InterlockedDecrement(&ref->refs);
            if ((remaining & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_1402034a0

// @f4 0x140203750
// <lambda_929d9fe29ecc0b2964e28461ef73ac26>::operator()   workshop.cpp:3665
namespace f4m_140203760 {
// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    uint32_t uiConnection;   // +0x00 - the powered object
    uint32_t uiConnector;    // +0x04 - how the object is connected
};

// BSTScatterTableEntry<GridConnection, GridConnection, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct GridConnectionEntry {
    uint32_t uiConnection;              // +0x00
    uint32_t uiConnector;               // +0x04
    GridConnectionEntry* pNext;         // +0x08
};

// BSTScatterTableEntry<unsigned int, BSTSet<GridConnection> *, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct GridConnectionMapEntry;

// BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct GridConnectionSet {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionEntry* pTerminator;   // +0x18
    uint8_t pad20[8];
    GridConnectionEntry* pTable;        // +0x28
};

struct GridConnectionMapEntry {
    uint32_t Key;                       // +0x00
    uint32_t pad04;
    GridConnectionSet* Value;           // +0x08
    GridConnectionMapEntry* pNext;      // +0x10
};

// BSTHashMap<unsigned int, BSTSet<GridConnection> *, BSTDefaultScatterTable>  // src: PDB 1.10.155
struct GridAdjacencyMap {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionMapEntry* pTerminator;// +0x18
    uint8_t pad20[8];
    GridConnectionMapEntry* pTable;     // +0x28
};

// PowerUtils::PowerGrid, of which only the adjacency map is read here.  // src: PDB 1.10.155
struct PowerGrid {
    GridAdjacencyMap AdjacencyMap;      // +0x00
};

// Return type of the container functor this lambda is: BSContainer::ForEachResult,
// a four-byte enum.  // src: PDB 1.10.155
typedef unsigned int ForEachResult;

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* apCRC, uint32_t auiValue, uint32_t auiInitialCRC);
unsigned int* BSCRC32_GenerateCRC_2(uint32_t* apCRC, unsigned __int64 auiValue, uint32_t auiInitialCRC);

// Chain walk of the adjacency map: the set connected to one powered object.
struct GridAdjacencyMapLookup {
    static bool Find(GridAdjacencyMap* apMap, uint32_t auiHash, const uint32_t& aruiKey,
                     GridConnectionMapEntry*& apOut)
    {
        GridConnectionMapEntry* result = 0;
        GridConnectionMapEntry* entries = apMap->pTable;
        if (entries) {
            GridConnectionMapEntry* entry = &entries[auiHash & (apMap->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == aruiKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != apMap->pTerminator);
            }
        }
        apOut = result;
        return result != 0;
    }
};

// Chain walk of one adjacency set: is this connection listed for the object?
struct GridConnectionSetLookup {
    static unsigned int Contains(GridConnectionSet* apSet, uint32_t auiHash, const GridConnection& arConnection)
    {
        GridConnectionEntry* entries = apSet->pTable;
        if (entries) {
            GridConnectionEntry* entry = &entries[auiHash & (apSet->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->uiConnection == arConnection.uiConnection
                        && entry->uiConnector == arConnection.uiConnector)
                        return 1;
                    entry = entry->pNext;
                } while (entry && entry != apSet->pTerminator);
            }
        }
        return 0;
    }
};

// Closure of the inner lambda of PowerUtils::PowerGrid::CheckConsistency.
struct GridConnectionChecker {
    unsigned char* pFound;              // +0x00
    PowerGrid** ppGrid;                 // +0x08
    uint32_t* pGridID;                  // +0x10

    // src: PC_PDB_2019 0x140203760
    ForEachResult lambda_929d9fe2_op_call(const GridConnection* apConnection);
};

// Reports whether the powered object of this grid is joined to the one the connection
// names, and leaves the answer in the captured flag.
ForEachResult GridConnectionChecker::lambda_929d9fe2_op_call(const GridConnection* apConnection)
{
    PowerGrid* pGrid = *this->ppGrid;
    uint32_t uiConnHash;
    BSCRC32_GenerateCRC(&uiConnHash, apConnection->uiConnection, 0);

    GridConnectionMapEntry* pMapEntry = NULL;
    bool hasEntry = GridAdjacencyMapLookup::Find(&pGrid->AdjacencyMap, uiConnHash,
                                                 apConnection->uiConnection, pMapEntry);
    unsigned int connected;
    GridConnectionSet* pSet;
    if ((hasEntry & hasEntry) != 0 && (pSet = pMapEntry->Value) != 0) {
        GridConnection connection;
        connection.uiConnection = *this->pGridID;
        connection.uiConnector = apConnection->uiConnector;
        uint32_t uiPairHash;
        BSCRC32_GenerateCRC_2(&uiPairHash, *reinterpret_cast<unsigned __int64*>(&connection), 0);
        connected = GridConnectionSetLookup::Contains(pSet, uiPairHash, connection);
    }
    else {
        connected = 0;
    }

    *this->pFound = (unsigned char)connected;
    return *this->pFound != 0;
}
}   // namespace f4m_140203760

// @f4 0x140203de0
// <lambda_9fa51917c5786ba2fef4daa9f2738f3e>::operator()   workshop.cpp:3962
namespace f4m_140203df0 {
struct TESForm
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
};

struct FormCount
{
    uint32_t formId;
    uint32_t count;
};

struct FormCounts
{
    const void* vtable;
    FormCount* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

};

struct FormCollection;

struct MissingFormVisitor
{
    FormCounts* tracked;
    FormCollection* destination;

    uint32_t lambda_9fa51917_op_call(TESForm* form);
};

void BSTBTreePolicy_SetAtImpl(FormCollection* collection, TESForm** key, TESForm** value);

uint32_t MissingFormVisitor::lambda_9fa51917_op_call(TESForm* form)
{
    if (form)
    {
        FormCounts* counts = tracked;
        const uint32_t formId = form->formId;
        const uint32_t count = counts->size;
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t found = notFound;
        for (uint32_t index = 0; index < count && found == notFound; ++index)
        {
            const FormCount& entry = counts->entries[index];
            if (entry.formId == formId && entry.count == 0)
            {
                found = index;
            }
        }
        if (found == notFound)
        {
            BSTBTreePolicy_SetAtImpl(destination, &form, &form);
        }
    }
    return 1;
}
}   // namespace f4m_140203df0

// @f4 0x140203e80
// <lambda_06d9d0e3509f7160d8315866fce3036d>::operator()   workshop.cpp:3976
namespace f4m_140203e90 {
uint64_t Workshop_ExtraData_RemoveConnection(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t lambda_06d9d0e3_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    Workshop_ExtraData_RemoveConnection(value2, value1, arg2, 0, 1);
    return 1;
}
}   // namespace f4m_140203e90

// @f4 0x140203eb0
// SoundUtils::PlaySound   workshop.cpp:4097
namespace f4m_140203ec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj40
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

void* BSSoundHandle_Play(void*);
void* BSSoundHandle_SetPosition(void*, void*);
void* BSAudioManager_QInstance(Object*, void*);
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void SoundUtils_PlaySound(Object* apArg1, void* apArg2)
{
    StackObj40 tmp;
    if (apArg1 != 0)
    {
        tmp.m0 = 0xffffffff;
        tmp.m4 = 0x0; (&tmp.m4_hi)[0] = 0x0;
        BSAudioManager_GetSoundHandle((BSAudioManager_QInstance(apArg1, apArg2)), &tmp, &apArg1->m20, 0.0f, 0x10, 0);
        BSSoundHandle_SetPosition(&tmp, apArg2);
        BSSoundHandle_Play(&tmp);
    }
}
}   // namespace f4m_140203ec0

// @f4 0x140203f80
// SoundUtils::DisableAcousticSpaceForRef   workshop.cpp:4130
namespace f4m_140203f90 {
class TESForm {
public:
    uint8_t GetFormType() const { return formType; }

    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

class TESObjectREFR {
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
};

class ExtraDataList;

extern TESForm* DAT_1458df6b0;

TESObjectREFR* ExtraDataList_GetLinkedRefChild(ExtraDataList* extraList, BGSKeyword* keyword, uint32_t index);

inline BGSKeyword* AsKeyword(TESForm* form) {
    return (form && form->GetFormType() == 4) ? static_cast<BGSKeyword*>(form) : 0;
}

class LinkedRefHolder {
public:
    void SoundUtils_DisableAcousticSpaceForRef();

    uint8_t unk00[0x100];
    ExtraDataList* extraList;
};

void LinkedRefHolder::SoundUtils_DisableAcousticSpaceForRef() {
    BGSKeyword* keyword = AsKeyword(DAT_1458df6b0);
    if (keyword) {
        TESObjectREFR* linked = ExtraDataList_GetLinkedRefChild(extraList, keyword, 0);
        if (linked)
            linked->V176();
    }
}
}   // namespace f4m_140203f90

// @f4 0x140203fd0
// SoundUtils::EnableAcousticSpaceForRef   workshop.cpp:4148
namespace f4m_140203fe0 {
class BGSKeyword;

class TESForm
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[6];
    uint8_t formType;               // 0x1a
    char pad1b[0xc0 - 0x1b];
};

class BGSKeyword : public TESForm {};

extern TESForm* DAT_1458df6b0;

class TESObjectREFR;

class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class TESObjectREFR : public TESForm
{
public:
    NiPoint3& GetObjectCenter(NiPoint3& aOut) const;
    void SetAngleOnReference(const NiPoint3& akAngle);
    void SetLocationOnReference(const NiPoint3& akLocation);
    void Enable(bool abResetInventory);
    bool IsDisabled() const { return (flags >> 11) & 1; }

    NiPoint3 angle;                 // 0xc0
    char padCC[0x100 - 0xcc];
    ExtraDataList* spExtraList;     // 0x100
};

namespace SoundUtils
{
    void EnableAcousticSpaceForRef(TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140203fe0
void SoundUtils::EnableAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* keyword = DAT_1458df6b0 && DAT_1458df6b0->formType == 4 ? (BGSKeyword*)DAT_1458df6b0 : 0;
    if (keyword)
    {
        TESObjectREFR* linked = arRef.spExtraList->GetLinkedRefChild(keyword, 0);
        if (linked && linked->IsDisabled())
        {
            NiPoint3 center;
            arRef.GetObjectCenter(center);
            linked->SetLocationOnReference(center);
            linked->SetAngleOnReference(arRef.angle);
            linked->Enable(true);
        }
    }
}
}   // namespace f4m_140203fe0
