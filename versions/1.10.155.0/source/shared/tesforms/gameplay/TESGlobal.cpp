#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1404def60
// TESGlobal::TESGlobal   tesglobal.cpp:25
namespace f4m_1404def70 {
extern uint8_t DAT_142c97398[];
void TESForm_ctor();

uint64_t * TESGlobal_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  *argument1 = (uint64_t)DAT_142c97398;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0xb;
  return argument1;
}
}   // namespace f4m_1404def70

// @f4 0x1404defa0
// TESGlobal::~TESGlobal   tesglobal.cpp:31
namespace f4m_1404defb0 {
extern "C" void TESForm_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c97398;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct TESGlobal_1404defb0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void TESGlobal_dtor(TESGlobal_1404defb0* self)
{
    self->vtable = &DAT_142c97398;
    TESForm_ClearData(self);
    void* ptr = self->unk20;
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        self->unk20 = nullptr;
    }
    TESForm_dtor(self);
}
}   // namespace f4m_1404defb0

// @f4 0x1404df020
// TESGlobal::Load   tesglobal.cpp:41
namespace f4m_1404df030 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_FLTV = 0x56544C46,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class DynamicMemoryManagementPol;

// src: modding community
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PC_PDB_2019
class TESGlobal : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 20
    float fValue;                                                   // 30 FLTV
};

// src: PC_PDB_2019 (TESGlobal::Load)
bool TESGlobal::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0xb)
        return false;
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_FLTV:
            file->TESFile_GetChunkData_2(&fValue, sizeof(fValue));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    TESForm_SetInitialized(true);
    return true;
}
}   // namespace f4m_1404df030

// @f4 0x1404df210
// TESGlobal::GetTextForParsedSubTag   tesglobal.cpp:84
namespace f4m_1404df220 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();

protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
};

class DynamicMemoryManagementPol {
public:
  static void Deallocate(void *apMem) { MemoryManager::GetSingleton().Deallocate(apMem, false); }
};
extern const char DAT_142c4bb83[];
extern const char DAT_142c976a4[];
extern const char DAT_142c976ac[];
template <class CharT, int N, class Pol> class BSStringT {
public:
  CharT *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    if (pString)
      Pol::Deallocate(pString);
  }
  const CharT *c_str() const { return pString ? pString : DAT_142c4bb83; }
  unsigned int GetLength() const { return sLen == 0xffff ? (unsigned int)strlen(pString) : sLen; }
};

class BSFixedString {
public:
  const char *pData;
  bool operator==(const BSFixedString &arOther) const { return pData == arOther.pData; }
};
extern BSFixedString DAT_1459d9dd8;
extern BSFixedString DAT_1459d9de0;

int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();
extern __declspec(thread) char DAT_146a8c730[0x100];

class Calendar {
public:
  static void GetTimeDateStringForValue(const BSFixedString &arStringType, float afValue,
                                        BSStringT<char, -1, DynamicMemoryManagementPol> &arOutText) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
  char pad08[0x18];
};

class TESGlobal : public TESForm {
public:
  BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
  float fValue;
  const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
};

// src: PC_PDB_2019 0x1404df220
const char *TESGlobal::GetTextForParsedSubTag(const BSFixedString &aSubTag) const {
  const char *pText;
  if (aSubTag == DAT_1459d9dd8) {
    BSsprintf(DAT_146a8c730, sizeof(DAT_146a8c730), DAT_142c976a4, fValue);
    pText = DAT_146a8c730;
  } else if (aSubTag == DAT_1459d9de0) {
    BSsprintf(DAT_146a8c730, sizeof(DAT_146a8c730), DAT_142c976ac, (int)fValue);
    pText = DAT_146a8c730;
  } else {
    pText = TESForm::GetTextForParsedSubTag(aSubTag);
  }
  if (!pText || !*pText) {
    BSStringT<char, -1, DynamicMemoryManagementPol> temp;
    Calendar::GetTimeDateStringForValue(aSubTag, fValue, temp);
    if (temp.GetLength()) {
      strcpy_s(DAT_146a8c730, sizeof(DAT_146a8c730), temp.c_str());
      pText = DAT_146a8c730;
    }
  }
  return pText;
}
}   // namespace f4m_1404df220

// @f4 0x1404df3a0
// ConcreteFormFactory<TESGlobal,11>::ConcreteFormFactory<TESGlobal,11>   tesform.h:206
namespace f4m_1404df3b0 {
class TESForm;
class TESGlobal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESGlobal, 11>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(11, this);
}
}   // namespace f4m_1404df3b0

// @f4 0x1404df410
// ConcreteFormFactory<TESGlobal,11>::~ConcreteFormFactory<TESGlobal,11>   tesform.h:207
namespace f4m_1404df420 {
class TESForm;
class TESGlobal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESGlobal, 11>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(11);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404df420

// @f4 0x1404df470
// ConcreteFormFactory<TESGlobal,11>::`scalar deleting destructor'
namespace f4m_1404df480 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESGlobal (form type 0xb).
struct TESGlobalFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c975f8; // ConcreteFormFactory<TESGlobal, 11> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESGlobalFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESGlobal,11> (scalar deleting destructor)
TESGlobalFormFactory* TESGlobalFormFactory_DeletingDestructor(TESGlobalFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c975f8;
    IFormFactory_UnregisterFormFactory(0xb);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404df480

// @f4 0x1404df4e0
// ConcreteObjectFormFactory<TESGlobal,11,58,4>::`scalar deleting destructor'
namespace f4m_1404df4f0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c975f8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESGlobal; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESGlobal(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c975f8;
    IFormFactory_UnregisterFormFactory(11);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404df4f0

// @f4 0x1404df550
// TESGlobal::`scalar deleting destructor'
namespace f4m_1404df560 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESGlobal_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESGlobal_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESGlobal_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404df560

// @f4 0x1404df5b0
// ConcreteFormFactory<TESGlobal,11>::Create   tesform.h:210
namespace f4m_1404df5c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

template<class Char, int N> class DynamicMemoryManagementPol {};
template<class Char, int N, template<class, int> class Policy>
class BSStringT : public Policy<Char, N> {
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

class TESGlobal : public TESForm {
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    float fValue;
public:
    TESGlobal() : fValue(0.0f) { formType = 11; }
    virtual ~TESGlobal();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1404df5c0
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<TESGlobal, 11>::Create();
}   // namespace f4m_1404df5c0

// @f4 0x1404df630
// TESGlobal::GetFormEditorID   tesglobal.h:35
namespace f4m_1404df640 {
extern const char DAT_142c4bb83[];
class TESGlobal_Stub {
public:
    virtual void v0();
    char pad[0x18];
    const char* name;
    unsigned long long raw;
};
const char* TESGlobal_GetFormEditorID(TESGlobal_Stub* self) { return (unsigned long long)self->name >= 1 ? self->name : DAT_142c4bb83; }
}   // namespace f4m_1404df640

// @f4 0x1404df650
// ConcreteFormFactory<TESGlobal,11>::GetFormID   tesform.h:219
namespace f4m_1404df660 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESGlobalFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xb);
}
}   // namespace f4m_1404df660

// @f4 0x1404df660
// ConcreteFormFactory<TESGlobal,11>::GetFormName   tesform.h:215
namespace f4m_1404df670 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404df670

// @f4 0x1404df670
// ConcreteObjectFormFactory<TESGlobal,11,58,4>::GetObjectCategory   tesform.h:235
namespace f4m_1404df680 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESGlobalFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404df680

// @f4 0x1404df680
// ConcreteObjectFormFactory<TESGlobal,11,58,4>::GetObjectName   tesform.h:233
namespace f4m_1404df690 {
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *ConcreteObjectFormFactory_GetObjectName(ObjectWithPointer8 *object) { return object->pointer8; }
}   // namespace f4m_1404df690

// @f4 0x1404df690
// ConcreteObjectFormFactory<TESGlobal,11,58,4>::GetObjectType   tesform.h:234
namespace f4m_1404df6a0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESGlobalFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3a);
}
}   // namespace f4m_1404df6a0

// @f4 0x1404df6a0
// TESGlobal::SetFormEditorID   tesglobal.h:32
namespace f4m_1404df6b0 {
// Sets a global variable's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void BSStringT_Set(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (TESGlobal)
class TESGlobal
{
public:
    virtual ~TESGlobal();
    bool TESGlobal_SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x18];
    BSStringT<char> formEditorID;
};

bool TESGlobal::TESGlobal_SetFormEditorID(const char* editorID)
{
    formEditorID.BSStringT_Set(editorID, 0);
    return true;
}
}   // namespace f4m_1404df6b0

// @f4 0x1429d1250
// `anonymous namespace'::`dynamic initializer for 'ValueIntSubTag''   tesglobal.cpp:77
namespace f4m_1429d1260 {
class BSFixedString;

extern BSFixedString DAT_1459d9de0;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ValueIntSubTag();
extern int atexit_f(void (*cleanup)());

void init_ValueIntSubTag()
{
    BSFixedString_ctor(&DAT_1459d9de0, "ValueInt");
    atexit_f(destroy_ValueIntSubTag);
}
}   // namespace f4m_1429d1260

// @f4 0x1429d1280
// `anonymous namespace'::`dynamic initializer for 'ValueSubTag''   tesglobal.cpp:76
namespace f4m_1429d1290 {
class BSFixedString;

extern BSFixedString DAT_1459d9dd8;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ValueSubTag();
extern int atexit_f(void (*cleanup)());

void init_ValueSubTag()
{
    BSFixedString_ctor(&DAT_1459d9dd8, "Value");
    atexit_f(destroy_ValueSubTag);
}
}   // namespace f4m_1429d1290

// @f4 0x1429d12b0
// `anonymous namespace'::`dynamic initializer for 'sGlobalFactory''   tesglobal.cpp:20
namespace f4m_1429d12c0 {
extern void* sGlobalFactory_f;
extern void* DAT_142c97648[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sGlobalFactory();
int atexit_f(void (*apFunc)());

void init_sGlobalFactory()
{
	IFormFactory_RegisterFormFactory(0xb, &sGlobalFactory_f);
	sGlobalFactory_f = DAT_142c97648;
	atexit_f(destroy_sGlobalFactory);
}
}   // namespace f4m_1429d12c0

// @f4 0x142b6c360
// `anonymous namespace'::`dynamic atexit destructor for 'ValueIntSubTag''
namespace f4m_142b6c370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9de0;
void BSFixedString_dtor(void *object);

void destroy_ValueIntSubTag() { BSFixedString_dtor(&DAT_1459d9de0); }
}   // namespace f4m_142b6c370

// @f4 0x142b6c370
// `anonymous namespace'::`dynamic atexit destructor for 'ValueSubTag''
namespace f4m_142b6c380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9dd8;
void BSFixedString_dtor(void *object);

void destroy_ValueSubTag() { BSFixedString_dtor(&DAT_1459d9dd8); }
}   // namespace f4m_142b6c380
