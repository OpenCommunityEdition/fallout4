#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new.h>
#include <string.h>
#include <new>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"

// @f4 0x141cb3620
// BSTextureStreamer::TextureRequest::~TextureRequest
namespace f4m_141cb3630 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t uiRefCount;
};

class NiTexture : public NiRefObject {
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* pObject = m_pObject;
        if (pObject) {
            uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount));
            if (newRefCount == 0) {
                pObject->DeleteThis();
            }
        }
    }
    T* m_pObject;
};

namespace BSGraphics { struct TextureHeader {}; }
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEntry);
                }
            }
        }
        T* pEntry;
    };
}

namespace BSTextureStreamer {
    struct NativeDescHeader {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
        BSFixedString Name;
    };

    class TextureRequest {
    public:
        // src: PC_PDB_2019 0x141cb3630
        ~TextureRequest();

        NativeDescHeader Desc;
        uint32_t uiUncompressedSizesA[4];
        uint64_t uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
    };

    TextureRequest::~TextureRequest() {
    }
}
}   // namespace f4m_141cb3630
