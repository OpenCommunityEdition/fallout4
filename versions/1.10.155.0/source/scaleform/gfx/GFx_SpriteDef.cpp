#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_stringhash.h"

namespace Scaleform { namespace GFx {

SpriteDef::SpriteDef(MovieDataDef *apMovieDataDef) : pMovieDef(apMovieDataDef), FrameCount(0), LoadingFrame(0), pScale9Grid(0), Flags(0) {}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::SpriteDef::InitEmptyClipDef() {
    FrameCount = 1;
    Playlist.Resize(1);
}

namespace Scaleform { namespace GFx {

bool SpriteDef::DefPointTestLocal(const Render::Point<float> &arPoint, bool abValue, const DisplayObjectBase *apDisplayObjectBase) const {
    return false;
}

void TimelineSnapshot::MakeSnapshot(TimelineDef *apTimelineDef, unsigned int auiValue, unsigned int auiValue2) {
    for (unsigned int i = auiValue; i <= auiValue2; ++i) {
        const TimelineDef::Frame kPlaylist = apTimelineDef->GetPlaylist(i);
        for (unsigned int j = 0; j < kPlaylist.TagCount; ++j)
            kPlaylist.pTagPtrList[j]->AddToTimelineSnapshot(this, i);
    }
}

void GFxPlaceObjectUnpacked::Trace(const char *apString) {}

void PlaceObjectTag::Trace(const char *apString) {}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::GFxPlaceObjectUnpacked::Execute(Scaleform::GFx::DisplayObjContainer *obj) {
    ASStringNode *held = obj->GetStringManager()->GetEmptyStringNode();
    ++held->RefCount;
    obj->AddDisplayObject(Pos, *reinterpret_cast<const ASString *>(&held), 0, 0, -1, 4, 0, 0);
    ASStringNode *part = held;
    if (!--part->RefCount)
        part->ReleaseNode();
}

namespace Scaleform { namespace GFx {

PlaceObjectTag::PlaceObjectTag() : HasCxForm(false) {}

PlaceObjectTag::~PlaceObjectTag() {}

}}  // namespace Scaleform::GFx

unsigned __int64 Scaleform::GFx::PlaceObjectTag::ComputeDataSize(Scaleform::GFx::Stream *object) {
    return object->GetTagEndPosition() - object->Tell();
}

Scaleform::GFx::CharPosInfoFlags Scaleform::GFx::PlaceObjectTag::GetFlags() const {
    CharPosInfoFlags kCharPosInfoFlags;
    unsigned char mask = HasCxForm ? 255 : 0;
    kCharPosInfoFlags.Flags = mask & 8 | 7;
    return kCharPosInfoFlags;
}

namespace Scaleform { namespace GFx {

PlaceObject2Tag::~PlaceObject2Tag() {}

CharPosInfoFlags PlaceObject2Tag::GetFlags() const {
    return CharPosInfoFlags(pData[0] & 0x5F);
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType Scaleform::GFx::PlaceObject2Tag::GetPlaceType() const {
    unsigned char po2Flags = pData[0];
    bool hasChar = po2Flags & 2 ? true : false;
    bool flagMove = po2Flags & 1 ? true : false;
    if (hasChar && flagMove)
        return Place_Replace;
    if (!hasChar && flagMove)
        return Place_Move;
    return Place_Add;
}

namespace Scaleform { namespace GFx {

void PlaceObject2Tag::RestructureForEventHandlers(unsigned char *apValue) {
    unsigned char ucValue = apValue[8];
    apValue[1] = 0;
    apValue[2] = 0;
    apValue[3] = 0;
    apValue[4] = 0;
    apValue[5] = 0;
    apValue[6] = 0;
    apValue[7] = 0;
    apValue[8] = 0;
    *apValue = ucValue;
}

PlaceObject3Tag::~PlaceObject3Tag() {}

}}  // namespace Scaleform::GFx

unsigned __int64 Scaleform::GFx::PlaceObject3Tag::ComputeDataSize(Scaleform::GFx::Stream *object) {
    return object->GetTagEndPosition() - object->Tell();
}

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType Scaleform::GFx::PlaceObject3Tag::GetPlaceType() const {
    unsigned char po2Flags = pData[0];
    bool hasChar = po2Flags & 2 ? true : false;
    bool flagMove = po2Flags & 1 ? true : false;
    if (hasChar && flagMove)
        return Place_Replace;
    if (!hasChar && flagMove)
        return Place_Move;
    return Place_Add;
}

namespace Scaleform { namespace GFx {

void PlaceObject2Tag::TraceBase(const char *apString, unsigned char aucValue) {}

void PlaceObject3Tag::Trace(const char *apString) {}

void RemoveObjectTag::Trace(const char *apString) {}

void RemoveObject2Tag::Trace(const char *apString) {}

}}  // namespace Scaleform::GFx
