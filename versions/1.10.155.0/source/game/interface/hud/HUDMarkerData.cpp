#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"

SettingT<INISettingCollection> fCompMarkerHeight("fCompMarkerHeight:Interface", 18.0f);

namespace nsHUDMarkerData {

const BSFixedStringCS &QCSMinutemenMarker() {
    static BSFixedStringCS MinutemenMarkerStr("MinutemenMarker");
    return MinutemenMarkerStr;
}

}  // namespace nsHUDMarkerData
