#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"

namespace DirectX { namespace PackedVector { unsigned short XMConvertFloatToHalf(float); } }
namespace DirectX { namespace PackedVector { float XMConvertHalfToFloat(unsigned short); } }

const char *BSUtilities::GetSequenceFileName(NiControllerSequence *apSequence) {
    const char *pfname = apSequence->GetName().QString();
    const char *pname = 0;
    if (pfname) {
        pname = static_cast<const char *>(strstr(pfname, "_:"));
        if (pname)
            pname += 2;
    }
    return pname;
}

bool BSUtilities::HasMorpherController(NiObjectNET *apObj) {
    return false;
}

void BSUtilities::SetLocalAppDataPath(const char *apPath) {
    BSstrcpy(pLocalAppDataPath, 260, apPath);
}

void BSUtilities::SetPersonalPath(const char *apPath) {
    BSstrcpy(pPersonalPath, 260, apPath);
}

unsigned short BSUtilities::ConvertFloatToHalf(float afValue) {
    return DirectX::PackedVector::XMConvertFloatToHalf(afValue);
}

float BSUtilities::ConvertHalfToFloat(unsigned short afValue) {
    return DirectX::PackedVector::XMConvertHalfToFloat(afValue);
}
