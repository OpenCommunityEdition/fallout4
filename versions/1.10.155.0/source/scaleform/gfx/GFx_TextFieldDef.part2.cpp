#include "f4_common.h"


// @f4 0x1422f7a50
// Scaleform::GFx::GFx_CSMTextSettings   gfx_textfielddef.cpp:288
namespace f4m_1422f7a60 {
namespace Scaleform {
namespace GFx {
class Stream {
public:
  void *streamState;
  void *pLog;
  void *pParseControl;
  unsigned ParseFlags;
  void *pInput;
  unsigned char CurrentByte, UnusedBits;
  void *FileName[2];
  int TagStack[2];
  unsigned TagStackEntryCount, Pos, DataSize, FilePos;
  bool ResyncFile;
  unsigned char *pBuffer;
  unsigned BufferSize;
  unsigned char BuiltinBuffer[512];

private:
  bool PopulateBuffer(int size);

public:
  unsigned ReadUInt(unsigned bitcount);
  bool IsVerboseParse() const;
  void alignAndEnsure(int size) {
    UnusedBits = 0;
    if (int(DataSize - Pos) < size)
      PopulateBuffer(size);
  }
  unsigned short ReadU16() {
    alignAndEnsure(2);
    unsigned short v = (pBuffer[Pos + 1] << 8) | pBuffer[Pos];
    Pos += 2;
    return v;
  }
  void ReadFloat(float &out) {
    alignAndEnsure(4);
    union {
      unsigned bits;
      float value;
    } v;
    v.bits = (((((unsigned(pBuffer[Pos + 3]) << 8) | pBuffer[Pos + 2]) << 8) |
               pBuffer[Pos + 1])
              << 8) |
             pBuffer[Pos];
    Pos += 4;
    out = v.value;
  }
};
class Resource {
public:
  virtual ~Resource();
  virtual void GetKey() const;
  virtual unsigned GetResourceTypeCode() const;
  int RefCount;
  void *pLib;
  void Release();
};
class TextFieldDef : public Resource {
public:
  char textDefinition[104];
  unsigned short Flags;
};
class StaticTextDef : public Resource {
public:
  char textRecords[80];
  unsigned char Flags;
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &id) : Id(id.Id) {}
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ResourceHandle() : HType(0), pResource(0) {}
  ~ResourceHandle() {
    if (HType == 0 && pResource)
      pResource->Release();
  }
  Resource *GetResourcePtr() const { return HType == 0 ? pResource : 0; }
};
class MovieDataDef {
public:
  class LoadTaskData {
  public:
    bool GetResourceHandle(ResourceHandle *, ResourceId) const;
  };
};
class LoaderTask {
public:
  virtual ~LoaderTask();
  char taskState[24];
};
template <class T> class LogBase {
public:
  virtual ~LogBase();
  void LogParse(const char *, ...) const;
};
struct SWFProcessInfo {
  Stream stream;
  char fileMetadata[160];
};
class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
  unsigned ParseFlags;
  void *pBindProcess;
  MovieDataDef::LoadTaskData *pLoadData;
  MovieDataDef *pDataDef_Unsafe;
  char loadStateAlignment[8];
  SWFProcessInfo ProcessInfo;
  char loadState[184];
  Stream *pAltStream;
  Stream *GetStream() { return pAltStream ? pAltStream : &ProcessInfo.stream; }
};
struct TagInfo;
extern const char DAT_142ee9010[], DAT_142ee9040[], DAT_142ee9060[];
extern const char *gridfittypes[];

// src: PC_PDB_2019 0x1422f7a60
void GFx_CSMTextSettings(LoadProcess *p, const TagInfo &tagInfo) {
  unsigned short textId = p->GetStream()->ReadU16();
  Stream *stream = p->GetStream();
  unsigned useFlashType = stream->ReadUInt(2);
  unsigned gridFit = stream->ReadUInt(3);
  float thickness, sharpness;
  stream->ReadFloat(thickness);
  stream->ReadFloat(sharpness);
  if (stream->IsVerboseParse()) {
    p->LogParse(DAT_142ee9010, textId);
    p->LogParse(DAT_142ee9040, useFlashType == 0 ? "System" : "Internal",
                gridfittypes[gridFit]);
    p->LogParse(DAT_142ee9060, thickness, sharpness);
  }
  ResourceHandle handle;
  if (p->pLoadData->GetResourceHandle(&handle, ResourceId(textId))) {
    if (!handle.GetResourcePtr())
      return;
    Resource *resource = handle.pResource;
    if ((resource->GetResourceTypeCode() & 0xff00) == 0x8300)
      static_cast<TextFieldDef *>(resource)->Flags |= 0x400;
    else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8200)
      static_cast<StaticTextDef *>(resource)->Flags |= 1;
  }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422f7a60

// @f4 0x1422f9a20
// Scaleform::GFx::Clipboard::SetStyledText   gfx_textfielddef.cpp:378
namespace f4m_1422f9a30 {
namespace Scaleform {
class MemoryHeap;
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The vtable of Scaleform::Render::Text::Allocator (not in the symbol map).
extern const void* const DAT_142eb0d80[];

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

// The vtable pointer is modelled as a field: the final vtable of the derived class is only known by address.
class RefCountNTSImpl
{
public:
    RefCountNTSImpl() : RefCount(1) {}

    const void* const* vtable;

    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl
{
public:
    RefCountBaseNTS(const void* const* pvtable) { vtable = pvtable; }

    void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size); }
    void operator delete(void*, MemoryHeap*) {}
    void operator delete(void*) {}
};

template <class C>
class Ptr
{
public:
    // Takes over the reference of a new object (*new T).
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render { namespace Text {

// Scaleform::HashSetLH storage: a single table pointer.
struct FormatStorage
{
    FormatStorage() : pTable(0) {}

    void* pTable;
};

class TextFormat
{
public:
    TextFormat(MemoryHeap* pheap);

    char m_data[0x50];
};

class Allocator : public RefCountBaseNTS<Allocator, 74>
{
public:
    Allocator(MemoryHeap* pheap)
        : RefCountBaseNTS<Allocator, 74>(DAT_142eb0d80), TextFormatStorageCap(100), ParagraphFormatStorageCap(100),
          NewParagraphId(1), pHeap(pheap), DefaultTextFormat(pheap), EasyMode(true)
    {
    }

    FormatStorage TextFormatStorage;       // +0x10
    FormatStorage ParagraphFormatStorage;  // +0x18
    unsigned TextFormatStorageCap;  // +0x20
    unsigned ParagraphFormatStorageCap;  // +0x24
    unsigned NewParagraphId;        // +0x28
    MemoryHeap* pHeap;              // +0x30
    TextFormat DefaultTextFormat;   // +0x38
    bool EasyMode;                  // +0x88
};

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    StyledText(Allocator* pallocator);

    void CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const;

    Ptr<Allocator> pTextAllocator;  // +0x10
    void* pParagraphsData;          // +0x18 ArrayLH<ParagraphPtrWrapper>
    UPInt ParagraphsSize;           // +0x20
    UPInt ParagraphsPolicy;         // +0x28
    void* pDefaultParagraphFormat;  // +0x30
    void* pDefaultTextFormat;       // +0x38
    unsigned char RTFlags;          // +0x40
};

} }  // namespace Render::Text

namespace GFx {

class Clipboard
{
public:
    void SetStyledText(Render::Text::StyledText* pstyledText);

    char m_pad00[0x38];
    Render::Text::StyledText* pStyledText;  // +0x38
};

// src: PC_PDB_2019 0x1422f9a30
void Clipboard::SetStyledText(Render::Text::StyledText* pstyledText)
{
    if (pStyledText)
    {
        pStyledText->Release();
    }
    MemoryHeap* pheap = Scaleform_Memory_pGlobalHeap;
    Ptr<Render::Text::Allocator> pallocator = *new (pheap) Render::Text::Allocator(pheap);
    pStyledText = new (pheap) Render::Text::StyledText(pallocator);
    pstyledText->CopyStyledText(pStyledText, 0, (UPInt)-1);
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422f9a30
