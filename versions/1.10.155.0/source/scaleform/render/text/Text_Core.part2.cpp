#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x142270d20
// Scaleform::Render::Text::TextFormat::Merge   text_core.cpp:312
namespace f4m_142270d30 {
namespace Scaleform {
class MemoryHeap {
public:
  struct Methods {
    void *allocationMethods[12];
    void (*Free)(MemoryHeap *, void *);
  } *methods;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
class String {
public:
  struct DataDesc {
    size_t Size;
    long RefCount;
  };
  size_t HeapTypeBits;
  String();
  ~String() {
    DataDesc *desc = reinterpret_cast<DataDesc *>(HeapTypeBits & ~size_t(3));
    if (!_InterlockedDecrement(&desc->RefCount))
      Scaleform_Memory_pGlobalHeap->methods->Free(Scaleform_Memory_pGlobalHeap, desc);
  }
  size_t GetLength() const;
  void Clear();
  void operator=(const String &);

protected:
  struct NoInit {};
  String(NoInit) {}
};
extern unsigned DAT_146580ba8;
extern String emptyStr;
// Destroys the lazily constructed empty font list at shutdown.
extern void GetFontList_2_destroy_emptyStr();
class StringDH : public String {
public:
  MemoryHeap *pHeap;
  StringDH(const String &source, MemoryHeap *heap) : String(NoInit()) {
    CopyConstructHelper(source, heap);
  }

private:
  void CopyConstructHelper(const String &, MemoryHeap *);
};
class RefCountVImpl {
public:
  void AddRef();
  void Release();
};
class RefCountNTSImpl {
public:
  void *vtable;
  unsigned RefCount;
  void AddRef() { ++RefCount; }
  void Release() const;
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  Ptr(const Ptr &p) {
    if (p.pObject)
      p.pObject->AddRef();
    pObject = p.pObject;
  }
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
  void set(T *p) {
    if (p)
      p->AddRef();
    if (pObject)
      pObject->Release();
    pObject = p;
  }
  operator T *() const { return pObject; }
};
namespace Render {
namespace Text {
class FontHandle : public RefCountVImpl {};
struct HTMLImageTagDesc : public RefCountNTSImpl {};
class TextFormat;
struct TextAllocator {
  void *allocationData[2];
  void *TextFormatCache;
};
extern void Scaleform_HashSetBase_RemoveAlt_2(void *, TextFormat *const &);
class TextFormat {
public:
  TextAllocator *pAllocator;
  unsigned RefCount;
  StringDH FontList, Url;
  Ptr<HTMLImageTagDesc> pImageDesc;
  Ptr<FontHandle> pFontHandle;
  union {
    unsigned ColorV;
    struct {
      unsigned char Blue, Green, Red, Alpha;
    } Channels;
  };
  short LetterSpacing;
  unsigned short FontSize;
  unsigned char FormatFlags;
  unsigned short PresentMask;
  __forceinline TextFormat(const TextFormat &src)
      : pAllocator(0), RefCount(1), FontList(src.FontList, src.FontList.pHeap),
        Url(src.Url, src.FontList.pHeap), pImageDesc(src.pImageDesc), pFontHandle(src.pFontHandle),
        ColorV(src.ColorV), LetterSpacing(src.LetterSpacing), FontSize(src.FontSize),
        FormatFlags(src.FormatFlags), PresentMask(src.PresentMask) {}
  __forceinline ~TextFormat() {
    if (pAllocator)
      Scaleform_HashSetBase_RemoveAlt_2(&pAllocator->TextFormatCache, this);
  }
  const String &GetFontList() const {
    if (!(DAT_146580ba8 & 1)) {
      DAT_146580ba8 |= 1;
      new (&emptyStr) String;
      atexit(GetFontList_2_destroy_emptyStr);
    }
    return IsSet(2) ? static_cast<const String &>(FontList) : emptyStr;
  }
  void SetFontList(const String &);
  bool IsSet(unsigned bit) const { return ((PresentMask >> bit) & 1) != 0; }
  bool Flag(unsigned bit) const { return ((FormatFlags >> bit) & 1) != 0; }
  enum StyleBit { Bold, Italic, Underline, Kerning };
  template <unsigned Bit> void SetStyle(bool on) {
    if (Bit < 2 && IsSet(11) && Flag(Bit) != on) {
      pFontHandle.set(0);
      PresentMask &= ~0x800;
    }
    if (on)
      FormatFlags |= 1 << Bit;
    else
      FormatFlags &= ~(1 << Bit);
    PresentMask |= 16 << Bit;
  }
  FontHandle *GetFontHandle() const { return IsSet(11) ? pFontHandle : Ptr<FontHandle>(); }
  HTMLImageTagDesc *GetImageDesc() const { return IsSet(9) ? pImageDesc : Ptr<HTMLImageTagDesc>(); }
  bool HasUrl() const { return (PresentMask & 0x100) && Url.GetLength() != 0; }
  TextFormat Merge(const TextFormat &) const;
};
TextFormat TextFormat::Merge(const TextFormat &fmt) const {
  TextFormat merged(*this);
  if (fmt.IsSet(4))
    merged.SetStyle<Bold>(fmt.Flag(Bold));
  if (fmt.IsSet(5))
    merged.SetStyle<Italic>(fmt.Flag(Italic));
  if (fmt.IsSet(6))
    merged.SetStyle<Underline>(fmt.Flag(Underline));
  if (fmt.IsSet(7))
    merged.SetStyle<Kerning>(fmt.Flag(Kerning));
  if (fmt.IsSet(0)) {
    merged.ColorV = fmt.ColorV;
    merged.PresentMask |= 1;
  }
  if (fmt.IsSet(10)) {
    merged.ColorV = (merged.ColorV & 0xffffff) | (unsigned(fmt.Channels.Alpha) << 24);
    merged.PresentMask |= 0x400;
  }
  if (fmt.IsSet(1)) {
    merged.LetterSpacing = fmt.LetterSpacing;
    merged.PresentMask |= 2;
  }
  if (fmt.IsSet(3)) {
    unsigned size = fmt.FontSize;
    merged.FontSize = static_cast<unsigned short>(size <= 65536 ? size : 65535);
    merged.PresentMask |= 8;
  }
  if (fmt.IsSet(2))
    merged.SetFontList(fmt.GetFontList());
  if (fmt.IsSet(11)) {
    FontHandle *font = fmt.GetFontHandle();
    merged.pFontHandle.set(font);
    merged.PresentMask |= 0x800;
  }
  if ((fmt.PresentMask & 0x100) && !fmt.Url.GetLength()) {
    merged.Url.Clear();
    merged.PresentMask &= ~0x100;
  } else if (fmt.HasUrl()) {
    static_cast<String &>(merged.Url) = fmt.Url;
    merged.PresentMask |= 0x100;
  }
  if (fmt.IsSet(9)) {
    HTMLImageTagDesc *image = fmt.GetImageDesc();
    merged.pImageDesc.set(image);
    merged.PresentMask |= 0x200;
  }
  return TextFormat(merged);
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142270d30
