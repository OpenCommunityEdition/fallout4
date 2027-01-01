#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssafesleep.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/bstexturearray.local.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
#undef BS_FILE
#define BS_FILE "BSTextureArray.cpp"
namespace BSGraphics {
extern Renderer gRenderer;
}
const unsigned int BSTextureArray::StaticTexture::uiMipCountAll = 0xFFFFFFFF;
namespace BSTextureArray {
extern unsigned int uiUniquePrefix;
void RemoveFromMasterDB(const Info &arInfo, MasterTexture *apTexture);
void AddToPendingMappings(MasterTexture *apTexture);
unsigned __int64 MkKey0(const Info &arInfo);
unsigned __int64 MkKey1(const Info &arInfo);
}
bool operator==(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs);
bool operator<(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs);
bool operator>(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs);
bool operator<=(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs);
bool operator>=(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs);

namespace BSTextureArray {

unsigned __int64 MkKey0(const Info &arInfo) {
    return (static_cast<unsigned __int64>(arInfo.uiHeight) << 32) | arInfo.uiWidth;
}

unsigned __int64 MkKey1(const Info &arInfo) {
    return (static_cast<unsigned __int64>(arInfo.uiUserKey) << 32) | arInfo.uiFormat;
}

PagerType::PagerType() : BSBTreeFile::MemoryPager(0, 2048) {}

PagerType::~PagerType() {}

}  // namespace BSTextureArray

bool operator==(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs) {
    return BSTextureArray::MkKey0(arLhs) == BSTextureArray::MkKey0(arRhs) && BSTextureArray::MkKey1(arLhs) == BSTextureArray::MkKey1(arRhs);
}

bool operator!=(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs) {
    return !(arLhs == arRhs);
}

bool operator<(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs) {
    const unsigned __int64 uilk0 = BSTextureArray::MkKey0(arLhs);
    const unsigned __int64 uirk0 = BSTextureArray::MkKey0(arRhs);

    bool bresult = true;
    if (uilk0 > uirk0)
        bresult = false;
    else if (uilk0 == uirk0)
        bresult = BSTextureArray::MkKey1(arLhs) < BSTextureArray::MkKey1(arRhs);
    return bresult;
}

bool operator>(const BSTextureArray::Info &arLhs, const BSTextureArray::Info &arRhs) {
    const unsigned __int64 uilk0 = BSTextureArray::MkKey0(arLhs);
    const unsigned __int64 uirk0 = BSTextureArray::MkKey0(arRhs);

    bool bresult = true;
    if (uilk0 < uirk0)
        bresult = false;
    else if (uilk0 == uirk0)
        bresult = BSTextureArray::MkKey1(arLhs) > BSTextureArray::MkKey1(arRhs);
    return bresult;
}

namespace BSTextureArray {

MasterTexture::IDToVirtualEntry::IDToVirtualEntry() : uiVirtualIndex(0xFFFFFFFF) {}

MasterTexture::IDToVirtualEntry::IDToVirtualEntry(const IDToVirtualEntry &arRhs) : ID(arRhs.ID), uiVirtualIndex(arRhs.uiVirtualIndex) {}

MasterTexture::IDToVirtualEntry::IDToVirtualEntry(const BSResource::ID &arID, unsigned int auiVirtualIndex) :
    ID(arID), uiVirtualIndex(auiVirtualIndex) {}

MasterTexture::IDToVirtualEntry::~IDToVirtualEntry() {}

const MasterTexture::IDToVirtualEntry &MasterTexture::IDToVirtualEntry::operator=(const IDToVirtualEntry &arRhs) {
    ID = arRhs.ID;
    uiVirtualIndex = arRhs.uiVirtualIndex;
    return *this;
}

const BSResource::ID &MasterTexture::IDToVirtualEntry::QKey() const {
    return ID;
}

MasterTexture::VirtualToPhysicalEntry::VirtualToPhysicalEntry(const BSResource::ID &arID) :
    ID(arID), uiRefCount(0), pEntry(nullptr), uiPriority(0x7FFFFFFF), uiLastPrefetchFrame(0) {}

unsigned int MasterTexture::QEstimatedCount(unsigned int auiWidth, unsigned int auiHeight) {
    return BSMIN(256u * 1024 * 1024 / (auiWidth * auiHeight * 3 / 2), 512u);
}

unsigned short MasterTexture::EntryToIndex(const PhysicalEntry *apEntry) const {
    return static_cast<unsigned short>(apEntry - PhysicalEntryA);
}

MasterTexture::PhysicalEntry *MasterTexture::AllocateEntry() {
    PhysicalEntry *presult = pFree;
    if (presult) {
        PhysicalEntry *pright = presult->pRight;
        if (pright == presult) {
            pFree = nullptr;
        } else {
            pFree = pright;
            pright->pLeft = presult->pLeft;
            presult->pLeft->pRight = pright;
        }
        presult->pLeft = presult->pRight = nullptr;
        presult->uiPinCount = 0;
        presult->uiReadComplete = 1;
        ++uiUsedSlices;
    }
    return presult;
}

void MasterTexture::DeallocateEntry(PhysicalEntry *apEntry) {
    VirtualToPhysicalEntry &rentry = VirtualToPhysicalA[apEntry->uiVirtualIndex];
    rentry.pEntry = nullptr;
    rentry.uiPriority = 0x7FFFFFFF;
    if (pFree) {
        apEntry->pRight = pFree;
        apEntry->pLeft = pFree->pLeft;
        pFree->pLeft->pRight = apEntry;
        pFree->pLeft = apEntry;
        pFree = apEntry;
    } else {
        apEntry->pLeft = apEntry->pRight = apEntry;
        pFree = apEntry;
    }
    apEntry->uiVirtualIndex = 0xFFFFFFFF;

    BSGraphics::Texture *parrayTex = QRendererTexture();
    if (parrayTex)
        BSGraphics::gRenderer.RemoveTextureArraySlice(parrayTex, EntryToIndex(apEntry));
    --uiUsedSlices;
}

void MasterTexture::RemoveFromLRU(MasterTexture::PhysicalEntry *apEntry) {
    BSASSERT(259, apEntry != 0, "null apEntry");
    MasterTexture::PhysicalEntry *pRight = apEntry->pRight;
    if (pRight) {
        if (pRight == apEntry) {
            pLRU = 0;
        } else {
            if (pLRU == apEntry)
                pLRU = pRight;
            pRight->pLeft = apEntry->pLeft;
            apEntry->pLeft->pRight = pRight;
        }
        apEntry->pRight = 0;
        apEntry->pLeft = 0;
    }
}

void MasterTexture::PushMRU(MasterTexture::PhysicalEntry *apEntry) {
    if (pLRU) {
        apEntry->pRight = pLRU;
        apEntry->pLeft = pLRU->pLeft;
        pLRU->pLeft->pRight = apEntry;
        pLRU->pLeft = apEntry;
    } else {
        apEntry->pRight = apEntry;
        apEntry->pLeft = apEntry;
        pLRU = apEntry;
    }
}

void MasterTexture::PushLRU(MasterTexture::PhysicalEntry *apEntry) {
    if (pLRU) {
        apEntry->pRight = pLRU;
        apEntry->pLeft = pLRU->pLeft;
        pLRU->pLeft->pRight = apEntry;
        pLRU->pLeft = apEntry;
    } else {
        apEntry->pRight = apEntry;
        apEntry->pLeft = apEntry;
    }
    pLRU = apEntry;
}

MasterTexture::PhysicalEntry *MasterTexture::GetFromLRU(unsigned int auiPriority) {
    PhysicalEntry *psearch = pLRU;
    PhysicalEntry *pbest = nullptr;
    unsigned int uibestPriority = 0;
    unsigned int uisearchPriority = VirtualToPhysicalA[psearch->uiVirtualIndex].uiPriority & 0x7FFFFFFF;
    do {
        if (psearch->uiReadComplete && uisearchPriority > auiPriority) {
            if (!pbest || uisearchPriority > uibestPriority) {
                pbest = psearch;
                uibestPriority = uisearchPriority;
            }
        }
        psearch = psearch->pRight;
        uisearchPriority = VirtualToPhysicalA[psearch->uiVirtualIndex].uiPriority & 0x7FFFFFFF;
    } while (psearch != pLRU);
    if (pbest) {
        RemoveFromLRU(pbest);
        VirtualToPhysicalA[pbest->uiVirtualIndex].pEntry = nullptr;
    }
    return pbest;
}

void MasterTexture::RecycleVirtual(unsigned int auiIndex) {
    if (IDToVirtualTree.CursorGoto(Cursor, VirtualToPhysicalA[auiIndex].ID)) {
        IDToVirtualEntry prevScratch;
        IDToVirtualTree.CursorRemoveAt(Cursor, prevScratch);
        BSASSERT(400, prevScratch.uiVirtualIndex == auiIndex, "Mismatched ID/index mapping.");
        VirtualAvailableA.Add(auiIndex);
    }
}

#ifndef BETAVERSION
template <class ActionFunctor>
unsigned int MasterTexture::AddDataFromTexture(const BSResource::ID &arID, const ActionFunctor &arActionFunctor) {
    const unsigned int uivirtualIndex = GetVirtualIndex(arID, false);
    PhysicalEntry *pentry = VirtualToPhysicalA[uivirtualIndex].pEntry;
    unsigned int uiresult = 0xFFFFFFFF;
    if (!pentry) {
        pentry = AllocateEntry();
        if (pentry) {
            pentry->uiVirtualIndex = uivirtualIndex;
            pentry->uiPinCount = 1;
            pentry->uiReadComplete = 0;
            VirtualToPhysicalA[uivirtualIndex].pEntry = pentry;
            uiresult = arActionFunctor(pentry);
        } else {
#ifdef BETAVERSION
            BSCoreMessage::Warning(WARN_RENDERING, "Failed to allocate a texture index to pin in master array: %u, %u, %u, %u, %u.",
                                   CreationInfo.uiWidth, CreationInfo.uiHeight, CreationInfo.uiFormat, CreationInfo.uiUserKey, uiTotalEntry);
#endif
        }
    } else {
        ++pentry->uiPinCount;
        uiresult = EntryToIndex(pentry);
    }
    return uiresult;
}
#endif

void MasterTexture::Initialize() {
    PhysicalEntryA = new PhysicalEntry[uiTotalEntry];

    PhysicalEntry *pentry = PhysicalEntryA;
    pentry->pLeft = pentry->pRight = pentry;
    pFree = pentry;
    pentry->uiVirtualIndex = 0xFFFFFFFF;
    ++pentry;
    for (unsigned int ui = 1; ui < uiTotalEntry; ++ui, ++pentry) {
        pentry->uiPinCount = 0;
        pentry->pRight = pFree;
        pentry->pLeft = pFree->pLeft;
        pFree->pLeft->pRight = pentry;
        pFree->pLeft = pentry;
        pentry->uiVirtualIndex = 0xFFFFFFFF;
    }
}

unsigned int MasterTexture::AddDataToPhysicalEntry(const BSResource::ID &arID, PhysicalEntry *apEntry) {
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;
    unsigned int uiresult = 0xFFFFFFFF;
    if (BSTextureStreamer::GetDesc(arID, desc)) {
        BSGraphics::Renderer::SetSRGB(desc.Info, QIsSRGB());
        if (!QRendererTexture()) {
            BSGraphics::Texture *parrayTex = BSGraphics::gRenderer.CreateTextureArrayEmpty(desc.Info, uiTotalEntry);
            if (parrayTex) {
                SetRendererTexture(parrayTex);
                SetFlag(TEXTURE_CAN_DEGRADE, BSGraphics::gRenderer.CanTextureDegrade(parrayTex));
                SetDesiredDegradeLevel(BSGraphics::gRenderer.GetTextureDegradeLevel(parrayTex));
            }
        }
        apEntry->uiReadComplete = 0;
        if (BSTextureStreamer::RequestLoadForArraySlice(this, desc, EntryToIndex(apEntry), 0, &apEntry->uiReadComplete))
            uiresult = EntryToIndex(apEntry);
    }
    return uiresult;
}

MasterTexture::MasterTexture(const Info &arInfo) :
    Texture(arInfo), CreationInfo(arInfo), IDToVirtualTree(&Pg), VirtualToPhysicalA(QEstimatedCount(arInfo.uiWidth, arInfo.uiHeight)),
    VirtualPriorizedA(VirtualToPhysicalA.QAllocSize()), pFree(nullptr), pLRU(nullptr), pNext(nullptr),
    uiTotalEntry(QEstimatedCount(arInfo.uiWidth, arInfo.uiHeight)), uiUsedSlices(0), bMappingPending(false) {
    m_bIsSRGB = BSGraphics::Renderer::IsFormatSRGB(arInfo.uiFormat);
    Initialize();
}

MasterTexture::MasterTexture(const Info &arInfo, unsigned int auiRequiredSliceCount) :
    Texture(arInfo), CreationInfo(arInfo), IDToVirtualTree(&Pg), VirtualToPhysicalA(auiRequiredSliceCount),
    VirtualPriorizedA(auiRequiredSliceCount), PhysicalEntryA(nullptr), pFree(nullptr), pLRU(nullptr), pNext(nullptr), uiTotalEntry(auiRequiredSliceCount),
    uiUsedSlices(0), bMappingPending(false) {
    m_bIsSRGB = BSGraphics::Renderer::IsFormatSRGB(arInfo.uiFormat);
    Initialize();
}

MasterTexture::~MasterTexture() {
    AutoWriteLockType lock(Lock);
    IDToVirtualTree.CursorRelease(Cursor);
    RemoveFromMasterDB(CreationInfo, this);
    delete[] PhysicalEntryA;
}

unsigned int MasterTexture::AddDataFromTexture(const BSResource::ID &arID) {
    AutoWriteLockType lock(Lock);
    return AddDataFromTexture(arID, [arID, this](PhysicalEntry *apEntry) { return AddDataToPhysicalEntry(arID, apEntry); });
}

unsigned int MasterTexture::AddDataFromTexture(const BSResource::ID &arID, BSGraphics::Texture *apRendererTexture) {
    AutoWriteLockType lock(Lock);
    BSGraphics::Texture *parrayTex = QRendererTexture();
    if (!parrayTex) {
        parrayTex = BSGraphics::gRenderer.CreateTextureArrayEmpty(apRendererTexture, uiTotalEntry);
        SetRendererTexture(parrayTex);
        SetFlag(TEXTURE_CAN_DEGRADE, BSGraphics::gRenderer.CanTextureDegrade(parrayTex));
        SetDesiredDegradeLevel(BSGraphics::gRenderer.GetTextureDegradeLevel(parrayTex));
    }
    return AddDataFromTexture(arID, [apRendererTexture, parrayTex, this](PhysicalEntry *apEntry) -> unsigned int {
        const unsigned int uislice = EntryToIndex(apEntry);
        BSGraphics::gRenderer.AddTextureToArray(apRendererTexture, parrayTex, uislice);
        return uislice;
    });
}

unsigned int MasterTexture::GetVirtualTextureIndex(const BSResource::ID &arID) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    return GetVirtualIndex(arID, true);
}

void MasterTexture::PrefetchVirtualTextureIndex(unsigned int auiIndex, unsigned int auiPriority) {
    if (auiIndex != 0xFFFFFFFF) {
        AutoReadLockType lock(Lock);
        if (BSGraphics::gState.uiFrameID - VirtualToPhysicalA[auiIndex].uiLastPrefetchFrame > 4) {
            VirtualToPhysicalA[auiIndex].uiLastPrefetchFrame = BSGraphics::gState.uiFrameID;
            BSTextureStreamer::RequestPrefetch(VirtualToPhysicalA[auiIndex].ID, 0, auiPriority);
        }
    }
}

void MasterTexture::UpdateVirtualPriority(unsigned int auiPriority, const unsigned int *apIndexArray, unsigned int auiCount) {
    if (auiCount) {
        bool bpending;
        {
            AutoWriteLockType lock(Lock);
            for (unsigned int ui = 0; ui < auiCount; ++ui) {
                const unsigned int uivirtualIndex = apIndexArray[ui];
                VirtualToPhysicalEntry &rentry = VirtualToPhysicalA[uivirtualIndex];
                const unsigned int uiflags = rentry.uiPriority;
                if ((uiflags & 0x7FFFFFFF) > auiPriority) {
                    if (!(uiflags & 0x80000000))
                        VirtualPriorizedA.Add(uivirtualIndex);
                    rentry.uiPriority = auiPriority | 0x80000000;
                }
            }
            bpending = bMappingPending;
            bMappingPending = true;
        }
        if (!bpending)
            AddToPendingMappings(this);
    }
}

void MasterTexture::GetPhysicalIndexes(void *apIndexDest, unsigned int auiDestStride, const unsigned int *apIndexArray, unsigned int auiCount) {
    char *pdest = static_cast<char *>(apIndexDest);
    AutoReadLockType lock(Lock);
    for (unsigned int ui = 0; ui < auiCount; ++ui) {
        const unsigned int uicurrIndex = apIndexArray[ui];
        if (uicurrIndex != 0xFFFFFFFF && VirtualToPhysicalA[uicurrIndex].pEntry) {
            *reinterpret_cast<unsigned int *>(pdest) = EntryToIndex(VirtualToPhysicalA[uicurrIndex].pEntry);
#ifdef BETAVERSION
            ++uiHits;
#endif
        } else {
            *reinterpret_cast<unsigned int *>(pdest) = 0;
#ifdef BETAVERSION
            ++uiMisses;
#endif
        }
        pdest += auiDestStride;
    }
}

void MasterTexture::UpdateMapping() {
    AutoWriteLockType lock(Lock);
    if (VirtualPriorizedA.QSize()) {
        QuickSort(VirtualPriorizedA, [this](unsigned int auiLhs, unsigned int auiRhs) -> int {
            const unsigned int uilhs = VirtualToPhysicalA[auiLhs].uiPriority;
            const unsigned int uirhs = VirtualToPhysicalA[auiRhs].uiPriority;
            if (uilhs > uirhs)
                return 1;
            else if (uilhs < uirhs)
                return -1;
            return 0;
        });

        unsigned int uicurr = 0;
        unsigned int uicount = VirtualPriorizedA.QSize();
        bool bfailed = false;
        for (; !bfailed && uicurr < uicount; ++uicurr) {
            const unsigned int uiindex = VirtualPriorizedA[uicurr];
            PhysicalEntry *pentry = VirtualToPhysicalA[uiindex].pEntry;
            if (pentry) {
                RemoveFromLRU(pentry);
            } else {
                PhysicalEntry *pnew = AllocateEntry();
                if (pnew) {
                    pnew->uiVirtualIndex = uiindex;
                    pnew->uiPinCount = 0;
                    pnew->uiReadComplete = 0;
                    VirtualToPhysicalA[uiindex].pEntry = pnew;
                    AddDataToPhysicalEntry(VirtualToPhysicalA[uiindex].ID, pnew);
                } else {
                    bfailed = true;
                }
            }
        }

        for (; uicurr < uicount && pLRU; ++uicurr) {
            const unsigned int uiindex = VirtualPriorizedA[uicurr];
            PhysicalEntry *pentry = VirtualToPhysicalA[uiindex].pEntry;
            if (pentry) {
                RemoveFromLRU(pentry);
            } else {
                pentry = GetFromLRU(VirtualToPhysicalA[uiindex].uiPriority & 0x7FFFFFFF);
                if (pentry) {
                    pentry->uiVirtualIndex = uiindex;
                    pentry->uiPinCount = 0;
                    pentry->uiReadComplete = 0;
                    VirtualToPhysicalA[uiindex].pEntry = pentry;
                    AddDataToPhysicalEntry(VirtualToPhysicalA[uiindex].ID, pentry);
                }
            }
        }

        while (uicount) {
            const unsigned int uiindex = VirtualPriorizedA[--uicount];
            VirtualToPhysicalEntry &rentry = VirtualToPhysicalA[uiindex];
            if (rentry.pEntry) {
                if (!rentry.pEntry->uiPinCount) {
                    RemoveFromLRU(rentry.pEntry);
                    PushMRU(rentry.pEntry);
                }
            } else {
                PrefetchVirtualTextureIndex(uiindex, 2);
            }
            rentry.uiPriority = 0x7FFFFFFF;
        }
        VirtualPriorizedA.Clear();
    }
    bMappingPending = false;
}

void MasterTexture::ReleaseVirtualIndexes(const unsigned int *apIndexArray, unsigned int auiCount) {
    AutoWriteLockType lock(Lock);
    for (unsigned int ui = 0; ui < auiCount; ++ui) {
        const unsigned int uicurrIndex = apIndexArray[ui];
        if (uicurrIndex != 0xFFFFFFFF) {
            PhysicalEntry *pentry = VirtualToPhysicalA[uicurrIndex].pEntry;
            BSASSERT(835, VirtualToPhysicalA[uicurrIndex].uiRefCount > 0, "Attempting to release unref'ed virtual index.");
            const unsigned int uirefcount = --VirtualToPhysicalA[uicurrIndex].uiRefCount;
            if (pentry) {
                if (!pentry->uiPinCount) {
                    RemoveFromLRU(pentry);
                    if (pentry->uiReadComplete && !uirefcount) {
                        RecycleVirtual(uicurrIndex);
                        DeallocateEntry(pentry);
                    } else {
                        PushLRU(pentry);
                    }
                }
            } else if (!VirtualToPhysicalA[uicurrIndex].uiRefCount) {
                VirtualToPhysicalA[uicurrIndex].uiPriority = 0x7FFFFFFF;
                RecycleVirtual(uicurrIndex);
            }
        }
    }
}

void MasterTexture::RemoveDataFromTexture(unsigned int auiIndex) {
    AutoWriteLockType lock(Lock);
    if (auiIndex != 0xFFFFFFFF) {
        BSASSERT(873, auiIndex < uiTotalEntry, "Invalid texture array index.");
        PhysicalEntry *pentry = PhysicalEntryA + auiIndex;
        const unsigned int uicurrIndex = pentry->uiVirtualIndex;
        BSASSERT(876, pentry->uiPinCount, "Attempting to unpin an entry that isn't pinned.");
        BSASSERT(877, VirtualToPhysicalA[uicurrIndex].uiRefCount, "Attempting to release unref'ed virtual index.");
        BSASSERT(878, VirtualToPhysicalA[uicurrIndex].uiRefCount >= pentry->uiPinCount, "Pin count out of sync with refcount.");
        const unsigned int uirefcount = --VirtualToPhysicalA[uicurrIndex].uiRefCount;
        if (!--pentry->uiPinCount) {
            if (pentry->uiReadComplete && !uirefcount) {
                RecycleVirtual(uicurrIndex);
                DeallocateEntry(pentry);
            } else {
                PushLRU(pentry);
            }
        }
    }
}

unsigned int MasterTexture::QUsedSlices() const {
    return uiUsedSlices;
}

MasterTextureDB::Entry::Entry() : pValue(nullptr) {
    BSmemset(&Key, 0, sizeof(Key));
}

MasterTextureDB::Entry::Entry(const Entry &arRhs) : Key(arRhs.Key), pValue(arRhs.pValue) {}

MasterTextureDB::Entry::Entry(const Info &arKey, MasterTexture *apValue) : Key(arKey), pValue(apValue) {}

MasterTextureDB::Entry::~Entry() {}

const MasterTextureDB::Entry &MasterTextureDB::Entry::operator=(const Entry &arRhs) {
    Key = arRhs.Key;
    pValue = arRhs.pValue;
    return *this;
}

const Info &MasterTextureDB::Entry::QKey() const {
    return Key;
}

MasterTextureDB::MasterTextureDB() : Tr(&Pg), uiTotalTextures(0) {}

MasterTextureDB::~MasterTextureDB() {
    Tr.CursorRelease(Cursor);
}

MasterTexture *MasterTextureDB::Create(const Info &arInfo, unsigned int auiRequiredSlices) {
    AutoLockType lock(Lock);
    MasterTexture *presult = new MasterTexture(arInfo, auiRequiredSlices);
    const bool bfound = Tr.CursorGoto(Cursor, arInfo) && Tr.CursorGetAt(Cursor, LocalEntry);
    if (bfound)
        presult->pNext = LocalEntry.pValue;
    LocalEntry.pValue = presult;
    LocalEntry.Key = arInfo;
    Entry scratch;
    Tr.CursorInsertAt(Cursor, LocalEntry, scratch, bfound);
    ++uiTotalTextures;
    PermanentMasterA.Add(NiPointer<MasterTexture>(presult));
    return presult;
}

MasterTexture *MasterTextureDB::GetOrCreate(const Info &arInfo, unsigned int uiSliceCount) {
    AutoLockType lock(Lock);
    MasterTexture *presult;
    if (Tr.CursorGoto(Cursor, arInfo) && Tr.CursorGetAt(Cursor, LocalEntry)) {
        presult = LocalEntry.pValue;
    } else {
        presult = uiSliceCount ? new MasterTexture(arInfo, uiSliceCount) : new MasterTexture(arInfo);
        Entry toinsert(arInfo, presult);
        Tr.CursorInsertAt(Cursor, toinsert, LocalEntry, false);
        ++uiTotalTextures;
    }
    return presult;
}

void MasterTextureDB::RemoveAt(const Info &arInfo, MasterTexture *apTexture) {
    AutoLockType lock(Lock);
    if (Tr.CursorGoto(Cursor, arInfo) && Tr.CursorGetAt(Cursor, LocalEntry)) {
        MasterTexture **ppnext = &LocalEntry.pValue;
        bool bremoved = false;
        for (MasterTexture *pcurr = LocalEntry.pValue; pcurr && !bremoved; pcurr = *ppnext) {
            if (pcurr == apTexture) {
                *ppnext = pcurr->pNext;
                bremoved = true;
            } else {
                ppnext = &pcurr->pNext;
            }
        }

        if (bremoved) {
            --uiTotalTextures;
            if (LocalEntry.pValue) {
                Entry previous;
                Tr.CursorInsertAt(Cursor, LocalEntry, previous, true);
            } else {
                Tr.CursorRemoveAt(Cursor, LocalEntry);
            }
        }
    }
}

void MasterTextureDB::AddToPendingMappings(MasterTexture *apTexture) {
    AutoLockType lock(Lock);
    PendingMappingsA.Add(apTexture);
}

void MasterTextureDB::UpdateMappings() {
    Lock.Lock();
    BSScrapArray<MasterTexture *> processMappingsA(PendingMappingsA);
    PendingMappingsA.Clear();
    Lock.Unlock();

    for (MasterTexture *pcurr : processMappingsA)
        pcurr->UpdateMapping();
}

Texture::Texture(const Info &arInfo) : bDirty(true) {
    pfLODLevel = new float[512];
    BSmemset(pfLODLevel, 0, 512 * sizeof(float));
    pLODLevelsBuffer = BSGraphics::gRenderer.CreateStructuredBuffer(sizeof(float), 512, false, false, pfLODLevel, false, false);
    char name[260];
    BSsprintf(name, sizeof(name), "TextureArray: %u %u %u %u", arInfo.uiWidth, arInfo.uiHeight, arInfo.uiFormat, arInfo.uiUserKey);
    SetName(BSFixedString(name));
}

void Texture::SetLODLevel(unsigned int auiIndex, unsigned int auiLODLevel) {
    float flodLevel = static_cast<float>(auiLODLevel);
    BSASSERT(1137, auiIndex < 512, "Texture::SetLODLevel out of bounds");
    if (pfLODLevel[auiIndex] != flodLevel) {
        pfLODLevel[auiIndex] = flodLevel;
        bDirty = true;
    }
}

void Texture::PreRender() {
    if (bDirty) {
        BSGraphics::gRenderer.WriteToStructuredBuffer(pLODLevelsBuffer, pfLODLevel, sizeof(float), 512);
        bDirty = false;
    }
}

unsigned int Texture::AddDataFromTexture(const char *apName) {
    BSTextureDB::NameContext ctx(!BSstrempty(apName) ? apName : "noname");
    return AddDataFromTexture(BSResource::ID(ctx.QName()));
}

unsigned int Texture::AddDataFromTexture(const char *apName, BSGraphics::Texture *apRendererTexture) {
    BSTextureDB::NameContext ctx(!BSstrempty(apName) ? apName : "nonname");
    return AddDataFromTexture(BSResource::ID(ctx.QName()), apRendererTexture);
}

unsigned int Texture::GetVirtualTextureIndex(const char *apName) {
    BSTextureDB::NameContext ctx(!BSstrempty(apName) ? apName : "nonname");
    return GetVirtualTextureIndex(BSResource::ID(ctx.QName()));
}

Texture *Texture::IsBSTextureArray() {
    return this;
}

Texture::~Texture() {
    BSGraphics::gRenderer.DecRef(pLODLevelsBuffer);
    delete[] pfLODLevel;
}

void InitSDM() {
    MasterTextureDB::InitSDM();
    uiUniquePrefix = 0x10000;
}

void KillSDM() {
    MasterTextureDB::KillSDM();
}

Texture *Create(const Info &arInfo, unsigned int auiRequiredSlices) {
    return MasterTextureDB::QInstance().Create(arInfo, auiRequiredSlices);
}

Texture *GetTextureArray(const Info &arInfo, unsigned int uiSliceCount) {
    return MasterTextureDB::QInstance().GetOrCreate(arInfo, uiSliceCount);
}

void RemoveFromMasterDB(const Info &arInfo, MasterTexture *apTexture) {
    MasterTextureDB::QInstance().RemoveAt(arInfo, apTexture);
}

void AddToPendingMappings(MasterTexture *apTexture) {
    MasterTextureDB::QInstance().AddToPendingMappings(apTexture);
}

void DumpMasterDBContents() {
    MasterTextureDB::QInstance().DumpContents();
}

void UpdateMappings() {
    MasterTextureDB::QInstance().UpdateMappings();
}

unsigned int GenerateUniquePrefix() {
    unsigned int uiprefix = BSAtomicAdd(&uiUniquePrefix, 0x10000);
    BSASSERT(1251, uiprefix != 0, "Prefix overflow");
    return uiprefix;
}

StaticTexture::StaticTexture(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB) :
    uiSliceCount(auiSliceCount), uiMipCount(auiMipCount), uiLoadCount(0), uiStreamLoadedCount(0), uiLooseLoadedCount(0), uiFailureCount(0) {
    m_bIsSRGB = abSRGB;
}

StaticTexture::~StaticTexture() {}

}  // namespace BSTextureArray

bool BSTextureArray::StaticTexture::LoadSliceFromDesc(BSTextureArray::StaticTexture::LoadDesc &arToLoad) {
    bool bwasLooseLoaded = false;
    BSTSmartPointer<BSResource::Stream> spstream;
    if (!BSResource::GetStream(arToLoad.ID, spstream)) {
        BSResourceNiBinaryStream stream(spstream, true, false);
        if (!stream.QLastError()) {
            if (!QRendererTexture()) {
                BSGraphics::gRenderer.SetTextureLoadLevel(0);
                BSGraphics::Texture *pfirstTex = BSGraphics::gRenderer.CreateTextureFromStream(&stream, true, m_bIsSRGB, true);
                if (pfirstTex) {
                    BSGraphics::Texture *parrayTex = uiMipCount != 0xFFFFFFFF ? BSGraphics::gRenderer.CreateTextureArrayEmpty(pfirstTex,
                        uiSliceCount, uiMipCount) : BSGraphics::gRenderer.CreateTextureArrayEmpty(pfirstTex, uiSliceCount);
                    if (parrayTex) {
                        SetRendererTexture(parrayTex);
                        BSGraphics::gRenderer.AddTextureToArray(pfirstTex, parrayTex, arToLoad.uiIndex);
                        BSGraphics::gRenderer.DecRef(pfirstTex);
                        arToLoad.bSuccess = bwasLooseLoaded = true;
                    }
                }
            } else if (BSGraphics::gRenderer.ReadTextureDataToAraySlice(&stream, QRendererTexture(), arToLoad.uiIndex, 0))
                arToLoad.bSuccess = bwasLooseLoaded = true;
        }
    }
    if (!arToLoad.bSuccess) {
        BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;
        if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
            BSGraphics::Renderer::SetSRGB(desc.Info, m_bIsSRGB);
            if (!QRendererTexture()) {
                BSGraphics::Texture *array = uiMipCount != 0xFFFFFFFF ? BSGraphics::gRenderer.CreateTextureArrayEmpty(desc.Info,
                    uiSliceCount, uiMipCount) : BSGraphics::gRenderer.CreateTextureArrayEmpty(desc.Info, uiSliceCount);
                if (array)
                    SetRendererTexture(array);
            }
            if (QRendererTexture() && desc.Info.uiHeight == QRendererTexture()->Header.uiHeight
                && desc.Info.uiWidth == QRendererTexture()->Header.uiWidth && desc.Info.uiFormat == QRendererTexture()->Header.uiFormat
                && desc.Info.uiFlags == QRendererTexture()->Header.uiFlags
                && desc.Info.uiMipCount >= QRendererTexture()->Header.uiMipCount && BSTextureStreamer::RequestLoadForArraySlice(this,
                desc, arToLoad.uiIndex, arToLoad.uiPriority, &uiStreamLoadedCount))
                arToLoad.bSuccess = true;
        }
    }
    return bwasLooseLoaded;
}

namespace BSTextureArray {

bool StaticTexture::PollLoadSlices() const {
    return uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount == uiLoadCount;
}

void StaticTexture::WaitLoadSlices() const {
    BSSafeSleep sleeper;
    while (!PollLoadSlices())
        sleeper.Sleep();
}

unsigned int StaticTexture::LoadSlices(LoadDesc *apToLoadA, unsigned int auiLoadCount) {
    const unsigned int uiresult = StartLoadSlices(apToLoadA, auiLoadCount);
    WaitLoadSlices();
    return uiresult;
}

StaticTextureIndexed::StaticTextureIndexed(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB) :
    StaticTexture(auiSliceCount, auiMipCount, abSRGB) {
    ContainedIDs.SetSize(auiSliceCount);
#ifdef BETAVERSION
    SetName("BSTextureArray::StaticTextureIndexed");
#endif
}

StaticTextureIndexed::~StaticTextureIndexed() {
    ContainedIDs.Clear(true);
}

unsigned int StaticTextureIndexed::StartLoadSlices(LoadDesc *apToLoadA, unsigned int auiLoadCount) {
    BSASSERT(1513, PollLoadSlices(), "No all slices loaded when require change. That can result in poll errors");
    if (auiLoadCount > uiSliceCount) {
        if (QRendererTexture()) {
            BSGraphics::gRenderer.DecRef(QRendererTexture());
            SetRendererTexture(nullptr);
        }
        ContainedIDs.Clear();
        ContainedIDs.SetSize(auiLoadCount);
        uiSliceCount = auiLoadCount;
    }
    uiLooseLoadedCount = 0;
    uiStreamLoadedCount = 0;
    uiLoadCount = auiLoadCount;
    uiFailureCount = auiLoadCount;
    for (unsigned int ui = 0; ui < auiLoadCount; ++ui) {
        apToLoadA[ui].bSuccess = false;
        if (apToLoadA[ui].uiIndex < uiSliceCount) {
            if (ContainedIDs[apToLoadA[ui].uiIndex] == apToLoadA[ui].ID) {
                apToLoadA[ui].bSuccess = true;
                --uiFailureCount;
                ++uiLooseLoadedCount;
            } else {
                const bool bwasLooseLoaded = LoadSliceFromDesc(apToLoadA[ui]);
                if (!QRendererTexture())
                    break;
                if (apToLoadA[ui].bSuccess) {
                    --uiFailureCount;
                    if (bwasLooseLoaded)
                        ++uiLooseLoadedCount;
                    ContainedIDs[apToLoadA[ui].uiIndex] = apToLoadA[ui].ID;
                }
            }
        } else {
            BSASSERT(1578, false, "Attempting to load to out of range slice.");
        }
    }
    return auiLoadCount - uiFailureCount;
}

#ifndef BETAVERSION
void StaticTextureIndexed::CopyFrom(StaticTextureIndexed *apToCopyFrom, bool shareMemory) {
#ifdef BETAVERSION
    if (!apToCopyFrom || !apToCopyFrom->QRendererTexture())
        BSCoreMessage::Warning(WARN_DEFAULT, "Attempting to copy from a null texture.", shareMemory);
#endif
    if (apToCopyFrom != this) {
        if (shareMemory) {
            ContainedIDs.Clear();
            apToCopyFrom->ContainedIDs.AppendTo(ContainedIDs);
            if (QRendererTexture())
                BSGraphics::gRenderer.DecRef(QRendererTexture());

            uiSliceCount = apToCopyFrom->uiSliceCount;
            uiMipCount = apToCopyFrom->uiMipCount;
            uiLoadCount = apToCopyFrom->uiLoadCount;
            uiStreamLoadedCount = apToCopyFrom->uiStreamLoadedCount;
            uiLooseLoadedCount = apToCopyFrom->uiLooseLoadedCount;
            uiFailureCount = apToCopyFrom->uiFailureCount;

            uiFlags = apToCopyFrom->uiFlags;
            spStream = apToCopyFrom->spStream;
            pRendererTexture = apToCopyFrom->pRendererTexture;
            BSGraphics::gRenderer.IncRef(pRendererTexture);
            DesiredDegradeLevel = apToCopyFrom->DesiredDegradeLevel;
            m_bIsDDX = apToCopyFrom->m_bIsDDX;
            m_bIsSRGB = apToCopyFrom->m_bIsSRGB;
        } else {
            uiMipCount = apToCopyFrom->uiMipCount;
            uiSliceCount = 0;
            LoadDesc *pDescA = new LoadDesc[apToCopyFrom->uiLoadCount];
            for (unsigned int i = 0; i < apToCopyFrom->uiLoadCount; ++i) {
                pDescA[i].ID = apToCopyFrom->ContainedIDs[i];
                pDescA[i].uiIndex = i;
                pDescA[i].uiPriority = 0;
                pDescA[i].bSuccess = false;
            }
            StartLoadSlices(pDescA, apToCopyFrom->uiLoadCount);
            delete[] pDescA;
        }
    }
}
#endif

unsigned int StaticTextureIndexed::FindSlice(const BSResource::ID &arID) const {
    unsigned int uiresult = 0xFFFFFFFF;
    for (unsigned int i = 0; i < uiSliceCount; ++i) {
        if (ContainedIDs[i] == arID) {
            uiresult = i;
            break;
        }
    }
    return uiresult;
}

}  // namespace BSTextureArray
