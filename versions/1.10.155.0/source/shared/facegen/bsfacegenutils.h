#pragma once
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiTexture;
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureArray { class StaticTextureIndexed; }
namespace BSTextureDB { struct DBTraits; }

namespace BSFaceGenUtils {

class FaceGenData : public BSIntrusiveRefCounted {
public:
    FaceGenData();
    unsigned int FindLayer(const BSResource::ID * apLayer) const;
    void IncrementStamp();
    void StampLayer(unsigned int aLayer);
    unsigned int FindLRU() const;
    void Reset();
    NiPointer<BSTextureArray::StaticTextureIndexed> spTexturesA[4];  // 0x8
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > HairLookupTexture;  // 0x28
    unsigned int LayerCount;  // 0x30
private:
    unsigned int LRU[128];  // 0x34
    unsigned int Stamp;  // 0x234
};

enum PickFaceGeomType {
    PICKFACE_NONE,
    PICKFACE_HAIR,
    PICKFACE_FACE,
    PICKFACE_EYES,
};

template <class T>
T *GetFaceGenExtraData(BSTriShape *apGeom) {
    return apGeom ? static_cast<T *>(apGeom->GetExtraData(T::Tag())) : nullptr;
}

}  // namespace BSFaceGenUtils
