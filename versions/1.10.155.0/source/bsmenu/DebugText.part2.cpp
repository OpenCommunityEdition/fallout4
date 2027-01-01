#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <string.h>
#include "Setting.h"

// @f4 0x14211b0f0
// DebugText::Print   debugtext.cpp:572
namespace f4m_14211b100 {
class NiColorA {
public:
  float r, g, b, a;
};
struct DrawText {
  virtual void Destroy();
  virtual void AddRef();
  virtual void Release();
  virtual void SetText(const char *, size_t);
};
struct DebugTextData {
  float fX, fY;
  int iJustify;
  void *spNode;
  char pText[16];
  float fDie;
  NiColorA Color;
  DrawText *pDrawText;
  DebugTextData();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned etMemContextS;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern bool BSStringT_Set(void *, const char *, size_t);
static inline void *allocate(size_t size) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size,
                       0, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class IDebugText {
public:
  virtual ~IDebugText();
};
class DebugText : public IDebugText {
  struct sPrintData {
    DebugTextData *pTextData;
    int eType, iIndex, iLineNumber;
    float fDie;
    int iFont;
  };
  char xFloatingTextList[24];
  struct PrintArray : BSTArrayHeapAllocator, BSTArrayBase {
    sPrintData *operator[](unsigned i) const {
      return static_cast<sPrintData **>(data)[i];
    }
    void push_back(sPrintData *const &record) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned index = AddUninitialized(functor, capacity, sizeof(record));
      if (index != ~0u)
        new (&static_cast<sPrintData **>(data)[index]) sPrintData *(record);
    }
  } xPrintData;
  BSSpinLock PrintLock;
  int iFontHeight, iHeight[3], iXLocation[3];

public:
  int Print(const char *apText, int aiIndex);
};
// src: PC_PDB_2019 0x14211b100
int DebugText::Print(const char *apText, int aiIndex) {
  bool found = false;
  MemoryContext context(7);
  {
    BSAutoLock<BSSpinLock> guard(PrintLock);

    for (unsigned i = 0; !found && i < xPrintData.size; ++i) {
      if (xPrintData[i]->iIndex == aiIndex) {
        BSStringT_Set(xPrintData[i]->pTextData->pText, apText, 0);
        found = true;
        xPrintData[i]->eType = 0;
      }
    }
    if (!found) {
      DebugTextData *data = new (allocate(sizeof(DebugTextData))) DebugTextData;
      BSStringT_Set(data->pText, apText, 0);
      sPrintData *record =
          static_cast<sPrintData *>(allocate(sizeof(sPrintData)));
      record->iIndex = aiIndex;
      record->pTextData = data;
      record->eType = 0;
      xPrintData.push_back(record);
    }
  }
  return aiIndex;
}
}   // namespace f4m_14211b100

// @f4 0x14211b610
// DebugText::DeleteAllDebugText   debugtext.cpp:288
namespace f4m_14211b620 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace Scaleform {
void* GetCurrentThreadId();
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    int RefCount;
};
template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
namespace GFx {
class DrawText : public RefCountNTSImpl {
};
class DrawTextManager : public RefCountNTSImpl {
public:
    void SetCaptureThread(void* captureThreadId);
};
}
}

class BSScaleformManager {
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& arspManager);
};
extern BSScaleformManager* DAT_1458de410;   // BSScaleformManager::pinstanceS

class DebugTextData {
public:
    ~DebugTextData();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::DrawText* pText;   // 40
};

class IDebugText {
public:
    virtual ~IDebugText();
};

class DebugText : public IDebugText {
public:
    struct sPrintData {
        DebugTextData* pData;
    };
    struct PrintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        sPrintData*& operator[](uint32_t i) { return static_cast<sPrintData**>(data)[i]; }
        void clear() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    };
    void DeleteAllDebugText();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PrintArray xPrintData;   // 20
    BSSpinLock PrintLock;    // 38
};

// src: PC_PDB_2019 0x14211b620
void DebugText::DeleteAllDebugText() {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> spTextManager;
    DAT_1458de410->GetTextManager(spTextManager);
    spTextManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
    for (uint32_t i = 0; i < xPrintData.size; ++i) {
        xPrintData[i]->pData->pText->Release();
        DebugTextData* pData = xPrintData[i]->pData;
        if (pData) {
            pData->~DebugTextData();
            GetMemoryManager().Deallocate(pData, false);
        }
        sPrintData* pPrint = xPrintData[i];
        GetMemoryManager().Deallocate(pPrint, false);
    }
    xPrintData.clear();
}
}   // namespace f4m_14211b620

// @f4 0x14211b9a0
// DebugText::ScaleformDisplayDebugText   debugtext.cpp:306
namespace f4m_14211b9b0 {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};

void* GetCurrentThreadId();

namespace Render
{
class Viewport
{
public:
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned int flags = 0)
        : BufferWidth(bw), BufferHeight(bh), Left(left), Top(top), Width(w), Height(h), Flags(flags)
    {
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }

    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
};

class TreeRoot;

namespace ContextImpl
{
class RTHandle
{
public:
    class HandleData : public RefCountVImpl
    {
    };

    ~RTHandle();

    Ptr<HandleData> pData;
};

template <class T>
class DisplayHandle : public RTHandle
{
};
}
}

namespace GFx
{
class DrawTextManager : public RefCountNTSImpl
{
public:
    void SetCaptureThread(void* captureThreadId);
    void SetViewport(const Render::Viewport& viewport);
    void Capture(bool onChangeOnly);
    const Render::ContextImpl::DisplayHandle<Render::TreeRoot>& GetDisplayHandle() const;
};
}
}

class BSScaleformRenderer
{
public:
    bool DisplayMovie(Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>& ahMovieDisplay, bool abClear);
};

class BSScaleformManager
{
public:
    virtual ~BSScaleformManager();

    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& aspTextManager);

    uint64_t uiUnknown08;             // meaning unknown
    uint64_t uiUnknown10;             // meaning unknown
    BSScaleformRenderer* pRenderer;   // name is a guess
};

extern BSScaleformManager* DAT_1458de410;   // BSScaleformManager::pinstanceS
extern int DAT_146541f68;                   // screen width (guess)
extern int DAT_146541f6c;                   // screen height (guess)

template <class T>
class NiTList
{
public:
    void* m_pkHead;            // list item type not needed here
    void* m_pkTail;
    unsigned int m_uiCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct DebugTextData;

class IDebugText
{
public:
    virtual ~IDebugText();
};

class DebugText : public IDebugText
{
public:
    struct sPrintData;

    static DebugText* Instance(bool abCreate);
    static void ScaleformDisplayDebugText();

    NiTList<DebugTextData*> xFloatingTextList;
    BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
    BSSpinLock PrintLock;
};

// src: PC_PDB_2019 0x14211b9b0
void DebugText::ScaleformDisplayDebugText()
{
    DebugText* pDebugText = Instance(true);
    if (pDebugText) {
        BSAutoLock<BSSpinLock> lock(pDebugText->PrintLock);
        Scaleform::Ptr<Scaleform::GFx::DrawTextManager> textManager;
        DAT_1458de410->GetTextManager(textManager);
        Scaleform::Render::Viewport viewport(DAT_146541f68, DAT_146541f6c, 0, 0, DAT_146541f68, DAT_146541f6c);
        textManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
        textManager->SetViewport(viewport);
        textManager->Capture(true);
        Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> htextDisplay = textManager->GetDisplayHandle();
        DAT_1458de410->pRenderer->DisplayMovie(htextDisplay, true);
    }
}
}   // namespace f4m_14211b9b0

// @f4 0x14211bed0
// ResizeDrawText   debugtext.cpp:211
namespace f4m_14211bee0 {
namespace Scaleform
{
// src: Scaleform SDK (MemoryHeap; Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* apMem);
};

// src: Scaleform SDK (Memory::pGlobalHeap 0x146577eb0)
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void Free(void* apMem) { pGlobalHeap->Free(apMem); }
};

// src: Scaleform SDK (String: tagged pointer to reference-counted DataDesc)
class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }

        unsigned __int64 Size;   // 0x00
        volatile long RefCount;  // 0x08
    };

    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }

    unsigned __int64 HeapTypeBits;
};

// src: PC_PDB_2019 (RefCountNTSImpl: vtable, then count; Release 0x14210ecb0)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;   // 0x08
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const;
    void Release() const;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl
{
};

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Render::Size<T>)
template <class T>
class Size
{
public:
    Size() : Width(0), Height(0) {}
    Size(T aWidth, T aHeight) : Width(aWidth), Height(aHeight) {}
    Size(const Size<T>& arSize) : Width(arSize.Width), Height(arSize.Height) {}

    T Width;
    T Height;
};

// src: Scaleform SDK (Render::Point<T>)
template <class T>
class Point
{
public:
    Point() : x(0), y(0) {}
    Point(T aX, T aY) : x(aX), y(aY) {}

    T x;
    T y;
};

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class __declspec(align(16)) Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    Rect(T aLeft, T aTop, T aRight, T aBottom) : x1(aLeft), y1(aTop), x2(aRight), y2(aBottom) {}
    Rect(T aLeft, T aTop, const Size<T>& arSize) : x1(aLeft), y1(aTop), x2(aLeft + arSize.Width), y2(aTop + arSize.Height) {}
    void SetTopLeft(const Point<T>& arPt) { x1 = arPt.x; y1 = arPt.y; }
    void SetSize(const Size<T>& arSize) { x2 = x1 + arSize.Width; y2 = y1 + arSize.Height; }

    T x1;
    T y1;
    T x2;
    T y2;
};
}

namespace GFx
{
// src: PC_PDB_2019 (class DrawText, 16 bytes; virtual slots from DrawTextImpl's vtable)
class DrawText : public RefCountBaseNTS<DrawText, 325>
{
public:
    enum Alignment
    {
        Align_Left = 0,
        Align_Default = Align_Left,
        Align_Right = 1,
        Align_Center = 2,
        Align_Justify = 3
    };

    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual String GetText() const;                                  // 0x20
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void SetRect(const Render::Rect<float>& arViewRect);      // 0x98
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void SetAlignment(Alignment aAlignment);                 // 0xe8
};

// src: PC_PDB_2019 (DrawTextManager::GetTextExtent 0x1422ec0e0)
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, 325>
{
public:
    struct TextParams;
    Render::Size<float> GetTextExtent(const String& arString, float afWidth, const TextParams* apTextParams);
};
}
}

// src: PC_PDB_2019 (BSScaleformManager::GetTextManager 0x142110df0)
class BSScaleformManager
{
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& arManager);
};

// BSScaleformManager singleton pointer (0x1458de410)
extern BSScaleformManager* DAT_1458de410;

// src: PC_PDB_2019 0x14211bee0
void ResizeDrawText(Scaleform::GFx::DrawText& arText, float afX, float afY, int aiJustify)
{
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> sptextManager;
    DAT_1458de410->GetTextManager(sptextManager);
    Scaleform::Render::Size<float> textExtent = sptextManager->GetTextExtent(arText.GetText(), 0.0f, 0);
    Scaleform::Render::Rect<float> textRect;
    // Q14: Point<float> local gives struct-field operand order matching addss xmm6,[rsp+0x80] and /fp:fast subss +0.5f
    Scaleform::Render::Point<float> textPos(afX, afY);

    switch (aiJustify)
    {
    case 1:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Left);
        break;
    case 2:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Center);
        textPos.x -= textExtent.Width * 0.5f;
        break;
    case 3:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Right);
        textPos.x -= textExtent.Width;
        break;
    default:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Left);
        break;
    }

    textRect.SetTopLeft(textPos);
    textRect.SetSize(textExtent);
    arText.SetRect(textRect);
}
}   // namespace f4m_14211bee0

// @f4 0x14211c030
// CreateDrawText   debugtext.cpp:251
namespace f4m_14211c040 {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* allocationMethods[12];
        void (*Free)(MemoryHeap* heap, void* memory);
    };
    const VTable* methods;

public:
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
    struct DataDesc {
        size_t size;
        volatile long refCount;
    };
    uintptr_t taggedData;

public:
    String(const String& other);

    ~String() {
        DataDesc* data = reinterpret_cast<DataDesc*>(taggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->refCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(data);
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template <class T>
class Ptr {
public:
    Ptr() : pointer(nullptr) {}

    ~Ptr() {
        if (pointer) {
            pointer->Release();
        }
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace Render {
template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <>
class Rect<float> {
public:
    Rect() : coordinates(_mm_setzero_ps()) {}

private:
    union {
        __m128 coordinates;
        struct {
            float x1;
            float y1;
            float x2;
            float y2;
        };
    };
};
}

namespace GFx {
class DrawText;

class DrawTextManager : public RefCountNTSImpl {
public:
    enum Align { Align_Left };
    enum VAlign { VAlign_Top };
    enum FontStyleType { Normal };

    struct TextParams {
        unsigned int textColor;
        Align horizontalAlignment;
        VAlign verticalAlignment;
        FontStyleType fontStyle;
        float fontSize;
        String fontName;
        bool underline;
        bool multiline;
        bool wordWrap;
    };

    const TextParams& GetDefaultTextParams() const;
    DrawText* CreateText(const char* text, const Render::Rect<float>& bounds,
                         const TextParams* params, unsigned int depth);
};
}
}

class BSScaleformManager {
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& manager);
};

extern BSScaleformManager* DAT_1458de410;

void ResizeDrawText(Scaleform::GFx::DrawText& text, float width, float height, int alignment);

// src: PC_PDB_2019 0x14211c040
Scaleform::GFx::DrawText* CreateDrawText(const char* text, float width, float height, int alignment) {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> manager;
    DAT_1458de410->GetTextManager(manager);
    const Scaleform::GFx::DrawTextManager::TextParams params = manager->GetDefaultTextParams();
    Scaleform::Render::Rect<float> bounds;
    Scaleform::GFx::DrawText* drawText = manager->CreateText(text, bounds, &params, UINT32_MAX);
    ResizeDrawText(*drawText, width, height, alignment);
    return drawText;
}
}   // namespace f4m_14211c040

// @f4 0x14211c340
// DebugTextData::DebugTextData   debugtext.cpp:64
namespace f4m_14211c350 {
extern unsigned __int64 DynamicMemoryManagementPol_Allocate(void *, unsigned __int64, char *&);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

template <class T, int N> class DynamicMemoryManagementPol {};
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  __forceinline void SetEmpty() {
    char *old = pString;
    size_t count = 1;
    if (count > sMaxLen) {
      size_t allocated = DynamicMemoryManagementPol_Allocate(this, count, pString);
      sMaxLen = static_cast<unsigned short>(allocated <= 0xffff ? allocated : 0xffff);
      if (sMaxLen < count)
        count = sMaxLen;
    }
    if (pString) {
      if (count) {
        pString[0] = 0;
        sLen = 0;
      } else {
        pString = 0;
        sLen = sMaxLen = 0;
      }
      if (old != pString && old)
        MemoryManager::Instance().Deallocate(old, false);
    }
  }
  T *pString;
  unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class NiNode : public NiRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  T *m_pObject;
};
class NiColorA {
public:
  NiColorA() : r(0), g(0), b(0), a(0) {}
  float r, g, b, a;
};
namespace Scaleform { namespace GFx { class DrawText; } }

class DebugTextData {
public:
  DebugTextData();
  float fX, fY;
  int iJustify;
  NiPointer<NiNode> spNode;
  BSString pText;
  float fDie;
  NiColorA Color;
  Scaleform::GFx::DrawText *pDrawText;
};

// src: PC_PDB_2019 0x14211c350
DebugTextData::DebugTextData() {
  MemoryContext context(7);
  fX = 0.0f;
  fY = 0.0f;
  iJustify = 0;
  spNode = 0;
  pText.SetEmpty();
  fDie = -1.0f;
  pDrawText = 0;
}
}   // namespace f4m_14211c350

// @f4 0x14211c580
// DebugTextData::~DebugTextData   debugtext.cpp:65
namespace f4m_14211c590 {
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

template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& rpBuffer);

    void Deallocate(T*& rpBuffer)
    {
        T* pBuffer = rpBuffer;
        if (pBuffer)
        {
            MemoryManager::GetSingleton().Deallocate(pBuffer, false);
            rpBuffer = 0;
        }
    }
};

template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    __forceinline ~BSStringT()
    {
        Set("", 0);
        this->Deallocate(pString);
    }

    __forceinline bool Set(const T* apString, unsigned int auiLength)
    {
        T* pOld = pString;
        unsigned __int64 uiLength = auiLength ? auiLength : (apString ? strlen(apString) : 0);
        unsigned __int64 uiRequired = uiLength + 1;
        if (uiRequired > sMaxLen)
        {
            unsigned __int64 uiAllocated = this->Allocate(uiRequired, pString);
            unsigned short usMaxLen = 0xffff;
            if (uiAllocated <= usMaxLen)
                usMaxLen = (unsigned short)uiAllocated;
            uiAllocated = usMaxLen;
            sMaxLen = (unsigned short)uiAllocated;
            if (uiAllocated < uiRequired)
                uiRequired = uiAllocated;
        }
        if (pString)
        {
            if (uiRequired)
            {
                memcpy(pString, apString, uiLength);
                pString[uiLength] = 0;
                sLen = (unsigned short)uiLength;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (pOld != pString)
                this->Deallocate(pOld);
        }
        return true;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& rlCount)
    {
        if (rlCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct NiColorA
{
    float r, g, b, a;
};

namespace Scaleform { namespace GFx { class DrawText; } }

struct DebugTextData
{
    float fX;
    float fY;
    int iJustify;
    NiPointer<NiNode> spNode;
    BSStringT<char, -1, DynamicMemoryManagementPol> pText;
    float fDie;
    NiColorA Color;
    Scaleform::GFx::DrawText* pDrawText;

    ~DebugTextData();
};

// src: PC_PDB_2019 0x14211c590
DebugTextData::~DebugTextData()
{
}
}   // namespace f4m_14211c590

// @f4 0x142b15c50
// `dynamic initializer for 'iDebugTextLeftRightOffset''   debugtext.cpp:48
namespace f4m_142b15c60 {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace f4m_142b15c60

// @f4 0x142b15cb0
// `dynamic initializer for 'iDebugTextTopBottomOffset''   debugtext.cpp:47
namespace f4m_142b15cc0 {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace f4m_142b15cc0

// @f4 0x142b15d50
// `dynamic initializer for 'xDebugTextColor''   debugtext.cpp:51
namespace f4m_142b15d60 {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace f4m_142b15d60

// @f4 0x142c01570
// `dynamic atexit destructor for 'iDebugTextLeftRightOffset''
namespace f4m_142c01580 {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace f4m_142c01580

// @f4 0x142c015b0
// `dynamic atexit destructor for 'iDebugTextTopBottomOffset''
namespace f4m_142c015c0 {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace f4m_142c015c0

// @f4 0x142c01630
// `dynamic atexit destructor for 'xDebugTextColor''
namespace f4m_142c01640 {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace f4m_142c01640
