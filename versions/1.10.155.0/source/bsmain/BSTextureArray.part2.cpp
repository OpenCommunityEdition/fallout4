#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"

// @f4 0x141ce6230
// BSTextureArray::StaticTexture::StartLoadSlices   bstexturearray.cpp:1407
namespace f4m_141ce6240 {
namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
class Stream {
public:
  virtual ~Stream();
  unsigned uiTotalSize;
  long uiFlags;
  void Release() {
    long current = uiFlags, old, next;
    do {
      old = current;
      next = old - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, next, old);
    } while (current != old);
    if (!(next & 0xfffff000))
      delete this;
  }
};
enum ErrorCode { Success };
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      pObject->Release();
  }
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    StreamPtr;
namespace BSResource {
ErrorCode GetStream(const ID &, StreamPtr &);
}
class BSResourceNiBinaryStream {
public:
  BSResourceNiBinaryStream(const StreamPtr &, bool, bool);
  virtual ~BSResourceNiBinaryStream();
  unsigned __int64 readOffset;
  StreamPtr spStream;
  void *pBuffer;
  unsigned __int64 uiStreamPos;
  BSResource::ErrorCode eLastError;
};
namespace BSGraphics {
struct TextureHeader {
  union {
    unsigned __int64 ui64;
    struct {
      unsigned short uiHeight, uiWidth;
      unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
    };
  };
  TextureHeader() : ui64(0) {}
};
class Texture {
public:
  char resourceData[40];
  TextureHeader header;
};
class Renderer {
public:
  void SetTextureLoadLevel(unsigned);
  Texture *CreateTextureFromStream(BSResourceNiBinaryStream *, bool, bool,
                                   bool);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned);
  void AddTextureToArray(Texture *, Texture *, unsigned);
  void DecRef(Texture *);
  bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream *, Texture *,
                                  unsigned, TextureHeader *);
  static void SetSRGB(TextureHeader &, bool);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
struct TextureName : BSFixedString {
  TextureName() { BSFixedString_ctor(this); }
  ~TextureName() { BSFixedString_dtor(this); }
};
class NiTexture {
public:
  virtual ~NiTexture();
  char objectData[8];
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  StreamPtr spStream;
  BSGraphics::Texture *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
  TextureDescHeader(unsigned short);
  ~TextureDescHeader();
  BSResource::ID ID;
  unsigned char ucDataFileIndex, ucChunkCount;
  unsigned short usChunkOffset;
};
struct ChunkDesc {
  ChunkDesc();
  ~ChunkDesc();
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  unsigned short usMipFirst, usMipLast;
  unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
  H header;
  ChunkDesc chunks[4];
  TextureName name;
  NativeDesc() : TextureDescHeader(0), header() {
    usChunkOffset = sizeof(TextureDescHeader) + sizeof(H);
  }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
bool GetDesc(const BSResource::ID &, Desc &);
bool RequestLoadForArraySlice(NiTexture *, const Desc &, unsigned, unsigned,
                              volatile unsigned *);
} // namespace BSTextureStreamer
namespace BSTextureArray {
class StaticTexture : public NiTexture {
public:
  struct LoadDesc {
    BSResource::ID ID;
    unsigned uiIndex, uiPriority;
    bool bSuccess;
  };
  unsigned uiSliceCount, uiMipCount, uiLoadCount;
  volatile unsigned uiStreamLoadedCount;
  unsigned uiLooseLoadedCount, uiFailureCount;

virtual unsigned StartLoadSlices(LoadDesc *apToLoadA, unsigned auiLoadCount);

};
} // namespace BSTextureArray
// src: PC_PDB_2019 0x141ce6240
unsigned BSTextureArray::StaticTexture::StartLoadSlices(LoadDesc *apToLoadA, unsigned auiLoadCount) {
  uiLoadCount = auiLoadCount;
  uiFailureCount = auiLoadCount;
  for (unsigned i = 0; i < auiLoadCount; ++i) {
    LoadDesc &arToLoad = apToLoadA[i];
    arToLoad.bSuccess = false;
    if (arToLoad.uiIndex >= uiSliceCount) continue;
    bool looseLoaded = false;
    {
      StreamPtr spstream;
      if (BSResource::GetStream(arToLoad.ID, spstream) == BSResource::Success) {
        BSResourceNiBinaryStream stream(spstream, true, false);
        if (stream.eLastError == BSResource::Success) {
          if (!pRendererTexture) {
            BSGraphics_gRenderer.SetTextureLoadLevel(0);
            BSGraphics::Texture *source = BSGraphics_gRenderer.CreateTextureFromStream(
                &stream, true, m_bIsSRGB, true);
            if (source) {
              BSGraphics::Texture *array =
                  uiMipCount != ~0u
                      ? BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount,
                                                              uiMipCount)
                      : BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount);
              if (array) {
                pRendererTexture = array;
                BSGraphics_gRenderer.AddTextureToArray(source, array, arToLoad.uiIndex);
                BSGraphics_gRenderer.DecRef(source);
                arToLoad.bSuccess = looseLoaded = true;
              }
            }
          } else if (BSGraphics_gRenderer.ReadTextureDataToAraySlice(
                         &stream, pRendererTexture, arToLoad.uiIndex, 0))
            arToLoad.bSuccess = looseLoaded = true;
        }
      }
      if (!arToLoad.bSuccess) {
        BSTextureStreamer::Desc desc;
        if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
          BSGraphics::Renderer::SetSRGB(desc.header, m_bIsSRGB);
          if (!pRendererTexture) {
            BSGraphics::Texture *array =
                uiMipCount != ~0u ? BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                        desc.header, uiSliceCount, uiMipCount)
                                  : BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                        desc.header, uiSliceCount);
            if (array)
              pRendererTexture = array;
          }
          if (pRendererTexture &&
              desc.header.uiHeight == pRendererTexture->header.uiHeight &&
              desc.header.uiWidth == pRendererTexture->header.uiWidth &&
              desc.header.uiFormat == pRendererTexture->header.uiFormat &&
              desc.header.uiFlags == pRendererTexture->header.uiFlags &&
              desc.header.uiMipCount >= pRendererTexture->header.uiMipCount &&
              BSTextureStreamer::RequestLoadForArraySlice(
                  this, desc, arToLoad.uiIndex, arToLoad.uiPriority,
                  &uiStreamLoadedCount))
            arToLoad.bSuccess = true;
        }
      }
    }
    if (!pRendererTexture) break;
    if (arToLoad.bSuccess) {
      --uiFailureCount;
      if (looseLoaded) ++uiLooseLoadedCount;
    }
  }
  return auiLoadCount - uiFailureCount;
}
}   // namespace f4m_141ce6240

// @f4 0x141ce65e0
// BSTextureArray::StaticTexture::LoadSliceFromDesc   bstexturearray.cpp:1276
namespace f4m_141ce65f0 {
namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
class Stream {
public:
  virtual ~Stream();
  unsigned uiTotalSize;
  long uiFlags;
  void Release() {
    long current = uiFlags, old, next;
    do {
      old = current;
      next = old - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, next, old);
    } while (current != old);
    if (!(next & 0xfffff000))
      delete this;
  }
};
enum ErrorCode { Success };
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      pObject->Release();
  }
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    StreamPtr;
namespace BSResource {
ErrorCode GetStream(const ID &, StreamPtr &);
}
class BSResourceNiBinaryStream {
public:
  BSResourceNiBinaryStream(const StreamPtr &, bool, bool);
  virtual ~BSResourceNiBinaryStream();
  unsigned __int64 readOffset;
  StreamPtr spStream;
  void *pBuffer;
  unsigned __int64 uiStreamPos;
  BSResource::ErrorCode eLastError;
};
namespace BSGraphics {
struct TextureHeader {
  union {
    unsigned __int64 ui64;
    struct {
      unsigned short uiHeight, uiWidth;
      unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
    };
  };
  TextureHeader() : ui64(0) {}
};
class Texture {
public:
  char resourceData[40];
  TextureHeader header;
};
class Renderer {
public:
  void SetTextureLoadLevel(unsigned);
  Texture *CreateTextureFromStream(BSResourceNiBinaryStream *, bool, bool,
                                   bool);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned);
  void AddTextureToArray(Texture *, Texture *, unsigned);
  void DecRef(Texture *);
  bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream *, Texture *,
                                  unsigned, TextureHeader *);
  static void SetSRGB(TextureHeader &, bool);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
struct TextureName : BSFixedString {
  TextureName() { BSFixedString_ctor(this); }
  ~TextureName() { BSFixedString_dtor(this); }
};
class NiTexture {
public:
  char objectData[16];
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  StreamPtr spStream;
  BSGraphics::Texture *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
  TextureDescHeader(unsigned short);
  ~TextureDescHeader();
  BSResource::ID ID;
  unsigned char ucDataFileIndex, ucChunkCount;
  unsigned short usChunkOffset;
};
struct ChunkDesc {
  ChunkDesc();
  ~ChunkDesc();
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  unsigned short usMipFirst, usMipLast;
  unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
  H header;
  ChunkDesc chunks[4];
  TextureName name;
  NativeDesc() : TextureDescHeader(0), header() {
    usChunkOffset = sizeof(TextureDescHeader) + sizeof(H);
  }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
bool GetDesc(const BSResource::ID &, Desc &);
bool RequestLoadForArraySlice(NiTexture *, const Desc &, unsigned, unsigned,
                              volatile unsigned *);
} // namespace BSTextureStreamer
namespace BSTextureArray {
class StaticTexture : public NiTexture {
public:
  struct LoadDesc {
    BSResource::ID ID;
    unsigned uiIndex, uiPriority;
    bool bSuccess;
  };
  unsigned uiSliceCount, uiMipCount, uiLoadCount;
  volatile unsigned uiStreamLoadedCount;
  unsigned uiLooseLoadedCount, uiFailureCount;

protected:
  bool LoadSliceFromDesc(LoadDesc &arToLoad);
};
} // namespace BSTextureArray
// src: PC_PDB_2019 0x141ce65f0
bool BSTextureArray::StaticTexture::LoadSliceFromDesc(LoadDesc &arToLoad) {
  bool looseLoaded = false;
  StreamPtr spstream;
  if (BSResource::GetStream(arToLoad.ID, spstream) == BSResource::Success) {
    BSResourceNiBinaryStream stream(spstream, true, false);
    if (stream.eLastError == BSResource::Success) {
      if (!pRendererTexture) {
        BSGraphics_gRenderer.SetTextureLoadLevel(0);
        BSGraphics::Texture *source = BSGraphics_gRenderer.CreateTextureFromStream(
            &stream, true, m_bIsSRGB, true);
        if (source) {
          BSGraphics::Texture *array =
              uiMipCount != ~0u
                  ? BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount,
                                                          uiMipCount)
                  : BSGraphics_gRenderer.CreateTextureArrayEmpty(source, uiSliceCount);
          if (array) {
            pRendererTexture = array;
            BSGraphics_gRenderer.AddTextureToArray(source, array, arToLoad.uiIndex);
            BSGraphics_gRenderer.DecRef(source);
            arToLoad.bSuccess = looseLoaded = true;
          }
        }
      } else if (BSGraphics_gRenderer.ReadTextureDataToAraySlice(
                     &stream, pRendererTexture, arToLoad.uiIndex, 0))
        arToLoad.bSuccess = looseLoaded = true;
    }
  }
  if (!arToLoad.bSuccess) {
    BSTextureStreamer::Desc desc;
    if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
      BSGraphics::Renderer::SetSRGB(desc.header, m_bIsSRGB);
      if (!pRendererTexture) {
        BSGraphics::Texture *array =
            uiMipCount != ~0u ? BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                    desc.header, uiSliceCount, uiMipCount)
                              : BSGraphics_gRenderer.CreateTextureArrayEmpty(
                                    desc.header, uiSliceCount);
        if (array)
          pRendererTexture = array;
      }
      if (pRendererTexture &&
          desc.header.uiHeight == pRendererTexture->header.uiHeight &&
          desc.header.uiWidth == pRendererTexture->header.uiWidth &&
          desc.header.uiFormat == pRendererTexture->header.uiFormat &&
          desc.header.uiFlags == pRendererTexture->header.uiFlags &&
          desc.header.uiMipCount >= pRendererTexture->header.uiMipCount &&
          BSTextureStreamer::RequestLoadForArraySlice(
              this, desc, arToLoad.uiIndex, arToLoad.uiPriority,
              &uiStreamLoadedCount))
        arToLoad.bSuccess = true;
    }
  }
  return looseLoaded;
}
}   // namespace f4m_141ce65f0

// @f4 0x141cebb10
// BSTextureArray::MasterTextureDB::DumpContents   bstexturearray.cpp:1071
namespace f4m_141cebb20 {
extern const char DAT_142e33668[];
extern int BSprintf(const char* fmt, ...);
extern bool BSBTreeFile_BPTree_CursorGoto(const void* tree, void* cursor, const void* info);
extern bool BSBTreeFile_BPTree_CursorNext(const void* tree, void* cursor, void* entry);

namespace BSTextureArray {

struct Info {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;

    Info() {
        fieldC = 0;
        field8 = 0;
        field4 = 0;
        field0 = 0;
    }
};

struct MasterTexture {
    uint8_t pad[0x19c];
    uint32_t count;
};

struct MasterTextureDB {
    struct Entry {
        Info info;
        MasterTexture* master;
    };

    uint64_t pad0;
    uint8_t Cursor[144];
    Entry LocalEntry;
    uint64_t Pg;
    uint8_t Tr[32];
    uint8_t PermanentMasterA[24];
    uint8_t PendingMappingsA[24];
    BSSpinLock Lock;
    uint32_t uiTotalTextures;

    // src: PC_PDB_2019 0x141cebb20
    void DumpContents();
};

void MasterTextureDB::DumpContents() {
    Info start;
    BSAutoLock<BSSpinLock> lock(Lock);
    BSBTreeFile_BPTree_CursorGoto(Tr, Cursor, &start);
    const Info& info = LocalEntry.info;
    while (BSBTreeFile_BPTree_CursorNext(Tr, Cursor, &LocalEntry)) {
        BSprintf(
            DAT_142e33668,
            info.field0,
            info.field4,
            info.field8,
            info.fieldC,
            LocalEntry.master->count);
    }
}

} // namespace BSTextureArray
}   // namespace f4m_141cebb20
