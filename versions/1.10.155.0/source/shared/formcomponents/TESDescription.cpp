#include "f4_common.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14014f9f0
// TESDescription::TESDescription   tesdescription.cpp:67
namespace f4m_14014fa00 {
struct BGSLocalizedStringDL { uint32_t id; };
extern void BGSLocalizedStringDL_ctor(BGSLocalizedStringDL *string);
class TESDescription {
public:
  TESDescription();
  virtual ~TESDescription();
  uint32_t fileOffset;
  uint32_t chunkOffset;
  BGSLocalizedStringDL descriptionText;
};

// src: RTTI and modding community TESDescription layout.
TESDescription::TESDescription() {
  BGSLocalizedStringDL_ctor(&descriptionText);
  fileOffset = 0;
  chunkOffset = 0;
}
}   // namespace f4m_14014fa00

// @f4 0x14014fa30
// TESDescription::InitializeDataComponent   tesdescription.cpp:79
namespace f4m_14014fa40 {
// AlchemyItem virtual slot 2 (RTTI). The form keeps its source-file list at
// offset 0x08 (the pointer TESForm::GetFile walks); this override detaches the
// form from that list by clearing the pointer.
struct Self14014fa40 {
    void* vtable;
    void* fileList;
};

void TESDescription_InitializeDataComponent(Self14014fa40* self)
{
    memset(&self->fileList, 0, sizeof(self->fileList));
}
}   // namespace f4m_14014fa40

// @f4 0x14014fa40
// TESDescription::ClearDataComponent   tesdescription.cpp:89
namespace f4m_14014fa50 {
// Does nothing (an empty override or callback).
void TESDescription_ClearDataComponent()
{
}
}   // namespace f4m_14014fa50

// @f4 0x14014fae0
// TESDescription::GetDescription   tesdescription.cpp:164
namespace f4m_14014faf0 {
class BSString;
struct DataLoadState {
    char unk0000[0x1010];
    bool loading;
};
extern DataLoadState* DAT_1458cf080;

// A form component holding the form's description text.  src: F4SE 0.6.23 (GameFormComponents.h)
class TESDescription {
public:
    virtual ~TESDescription();
    void Get(BSString* out, TESForm* parent);
};

void TESDescription_LoadDescriptionFromFile(TESDescription* self, BSString* out, TESForm* parent);

// Reads the description into `out`; the owning form is found from the component when not given.
void TESDescription::Get(BSString* out, TESForm* parent)
{
    if (DAT_1458cf080->loading)
        return;
    if (!parent)
        parent = dynamic_cast<TESForm*>(this);
    TESDescription_LoadDescriptionFromFile(this, out, parent);
}
}   // namespace f4m_14014faf0

// @f4 0x14014fb40
// TESDescription::GetDescriptionFormatted   tesdescription.cpp:186
namespace f4m_14014fb50 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cee48[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458cf080[];
void TESDescription_LoadDescriptionFromFile(__int64, __int64, __int64);
void ReplaceTagsWithText_f(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

void TESDescription_GetDescriptionFormatted(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
    struct { __int64 q[4]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1040;
    __int64 v1041;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    v1003 = (__int64)((__int64)(*(__int64*)DAT_1458cf080));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a2));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)((__int64)(a3));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((unsigned int)(v1005));
    if ((unsigned char)*(unsigned char*)((char*)(v1003) + 4112) == (unsigned char)(v1005)) {
        v1007 = (__int64)((__int64)(a4));
        if (v1007 == (__int64)0) {
            v1008 = (__int64)((__int64)DAT_1436cb140);
            v1009 = (__int64)((__int64)DAT_1436cee48);
            v1010 = (unsigned int)((unsigned int)0);
            v1011 = (__int64)(v1004);
            v1007 = (__int64)RTDynamicCast((__int64)(v1011), (int)((int)(v1010)), (__int64)(v1009), (__int64)(v1008), (int)((int)(v1005)));
        }
        v1024 = (__int64)(v1007);
        v1025 = (__int64)(v1006);
        v1026 = (__int64)(v1004);
        TESDescription_LoadDescriptionFromFile((__int64)(v1026), (__int64)(v1025), (__int64)(v1024));
    }
    v1040 = (__int64)((__int64)&lframe);
    v1041 = (__int64)(v1006);
    ReplaceTagsWithText_f((__int64)(v1041), (__int64)(v1040));
    v1055 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1055 != (__int64)0) {
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1056 = (__int64)((__int64)DAT_1438cce00);
            v1057 = (__int64)((__int64)DAT_1438cc980);
            MemoryManager_UpdateInitState((__int64)(v1057), (__int64)(v1056));
        }
        v1071 = (__int64)((__int64)DAT_1438cc980);
        v1072 = (unsigned int)((unsigned int)0);
        v1073 = (__int64)(v1055);
        MemoryManager_Deallocate((__int64)(v1071), (__int64)(v1073), (int)((int)(v1072)));
    }
    return;
}
}   // namespace f4m_14014fb50

// @f4 0x14014fe50
// <lambda_8b1b16eb610fa7351843bef3449aa913>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014fe60 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8b1b16eb_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014fe60

// @f4 0x14014fee0
// <lambda_3e6a09c24464eacdfe46f1bbded9089a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014fef0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_3e6a09c2_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014fef0

// @f4 0x14014ff00
// <lambda_3e6a09c24464eacdfe46f1bbded9089a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14014ff10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3e6a09c2(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014ff10

// @f4 0x14014ff30
// ReplaceTagsWithText<`anonymous namespace'::DescriptionReplaceTagsFunc>   globalfunc.h:166
namespace f4m_14014ff40 {
class ScrapHeap {
public:
  void *ScrapHeap_Allocate(uint64_t aSize, uint64_t aAlignment);
  void ScrapHeap_Deallocate(void *apMem);
};
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

extern const char DAT_142c4e300[];
extern const char DAT_142c4c178[];

class BSString {
public:
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  bool BSStringT_Set(const char *apString, uint64_t auiMaxLen);
  BSString &BSStringT_op_add(const char *apString);
  uint64_t BSStringT_QLength() const;
  const char *c_str() const { return pString ? pString : ""; }
  unsigned length() const {
    if (usLen == 0xFFFF)
      return (unsigned)strlen(pString);
    return usLen;
  }
  void SetAt(uint64_t i, char c) {
    if (pString && i < length()) {
      pString[i] = c;
      if (!c)
        usLen = (unsigned short)(i <= 0xFFFF ? i : 0xFFFF);
    }
  }
};
extern int FormatBSString(BSString *, const char *, ...);

namespace {
class DescriptionReplaceTagsFunc {
public:
  BSString cBuffer;
  const char *pBeginTagFormat;
  const char *pEndTagFormat;
  const char *operator()(const char *apTag) {
    cBuffer.BSStringT_Set("", 0);
    FormatBSString(&cBuffer, "%s%s%s", pBeginTagFormat, apTag, pEndTagFormat);
    return cBuffer.c_str();
  }
};
} // namespace

// src: PC_PDB_2019 0x14014ff40
template <class F> void ReplaceTagsWithText(BSString &aInOutText, F &arReplaceFunc) {
  if (!strchr(aInOutText.c_str(), '<'))
    return;
  unsigned size = aInOutText.length() + 1;
  char *copy = (char *)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
  strcpy_s(copy, size, aInOutText.c_str());
  aInOutText.BSStringT_Set("", 0);
  char *cursor = copy;
  char *open = strchr(copy, '<');
  while (open) {
    char *close = strchr(open, '>');
    if (close) {
      *close = 0;
      char *dot = strchr(open, '.');
      if (dot && dot > close)
        dot = 0;
      char *eq = strchr(open, '=');
      if (eq && eq > close)
        eq = 0;
      if (dot) {
        *dot = 0;
        ++dot;
      }
      if (eq)
        *eq = 0;
      bool capitalize = false;
      if (dot) {
        char *flag = strstr(dot, DAT_142c4e300);
        if (flag) {
          capitalize = true;
          *flag = 0;
        }
      }
      const unsigned char *text = (const unsigned char *)arReplaceFunc(open + 1);
      *open = 0;
      aInOutText.BSStringT_op_add(cursor);
      unsigned pos = 0;
      if (capitalize)
        pos = (unsigned)aInOutText.BSStringT_QLength();
      aInOutText.BSStringT_op_add((const char *)text);
      if (capitalize && *text && !isupper(*text))
        aInOutText.SetAt(pos, (char)toupper(*text));
      cursor = close + 1;
    } else {
      *open = 0;
      aInOutText.BSStringT_op_add(cursor);
      aInOutText.BSStringT_op_add(DAT_142c4c178);
      cursor = open + 1;
    }
    open = strchr(cursor, '<');
  }
  aInOutText.BSStringT_op_add(cursor);
  GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(copy);
}

template void ReplaceTagsWithText<DescriptionReplaceTagsFunc>(BSString &, DescriptionReplaceTagsFunc &);
}   // namespace f4m_14014ff40

// @f4 0x140150280
// `anonymous namespace'::DescriptionReplaceTagsFunc::~DescriptionReplaceTagsFunc
namespace f4m_140150290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void DescriptionReplaceTagsFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140150290

// @f4 0x1401502f0
// `anonymous namespace'::DescriptionReplaceTagsFunc::operator()   tesdescription.cpp:45
namespace f4m_140150300 {
// A string built from three pieces; its storage lives in the object itself.
class BSString {
public:
    const char* value;      // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    const char* prefix;     // 0x10
    const char* suffix;     // 0x18
};

void BSStringT_Set(void* dst, const char* text, uint32_t arg);
int FormatBSString(BSString* target, const char* format, ...);
extern "C" const char DAT_142c4bb83[];

// Rebuild the name from its stored prefix/suffix around the supplied text,
// then hand back the resulting string or the empty fallback.
const char* DescriptionReplaceTagsFunc_op_call(BSString* self, const char* text)
{
    const char* fallback = DAT_142c4bb83;
    BSStringT_Set(self, fallback, 0);
    FormatBSString(self, "%s%s%s", self->prefix, text, self->suffix);
    return self->value ? self->value : fallback;
}
}   // namespace f4m_140150300

// @f4 0x140150360
// TESDescription::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140150370 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* TESDescription_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140150370
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429abd90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429abda0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429abda0

// @f4 0x142b57b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b57b80
