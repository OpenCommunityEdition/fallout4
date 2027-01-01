#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_stringhash.h"

namespace Scaleform { namespace GFx {

SpriteDef::SpriteDef(MovieDataDef *apMovieDataDef) : pMovieDef(apMovieDataDef), FrameCount(0), LoadingFrame(0), pScale9Grid(0), Flags(0) {}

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

PlaceObjectTag::PlaceObjectTag() : HasCxForm(false) {}

PlaceObjectTag::~PlaceObjectTag() {}

PlaceObject2Tag::~PlaceObject2Tag() {}

CharPosInfoFlags PlaceObject2Tag::GetFlags() const {
    return CharPosInfoFlags(pData[0] & 0x5F);
}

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

void PlaceObject2Tag::TraceBase(const char *apString, unsigned char aucValue) {}

void PlaceObject3Tag::Trace(const char *apString) {}

void RemoveObjectTag::Trace(const char *apString) {}

void RemoveObject2Tag::Trace(const char *apString) {}

}}  // namespace Scaleform::GFx
