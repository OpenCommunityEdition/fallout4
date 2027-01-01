#include <xmmintrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhkstream.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace { extern bhkStream::SaveBinaryLayout CurrentLayout; }

namespace bhkStream {

void SetSaveTargetLayout(SaveBinaryLayout aLayout) {
    CurrentLayout = aLayout;
}

SaveBinaryLayout GetSaveTargetLayout() {
    return CurrentLayout;
}

int SaveBinary(NiStream &arStream, hkArray<hkVector4f, hkContainerHeapAllocator> &arArray) {
    int isize = arArray.getSize();
    NiStreamSaveBinary(arStream, isize);
    int ielements = static_cast<unsigned __int64>(isize) * 16;
    for (int I = 0; I < isize; ++I) {
        hkVector4f hke = arArray[I];
        NiStreamSaveBinary(arStream, hke);
    }
    return ielements;
}

int LoadBinary(NiStream &arStream, hkArray<hkVector4f, hkContainerHeapAllocator> &arArray) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    int isize = 0;
    NiStreamLoadBinary(arStream, isize);
    arArray.clearAndDeallocate();
    arArray.setSize(isize);
    int numBytes = static_cast<unsigned __int64>(isize) * 16;
    for (int newSize = 0; static_cast<unsigned int>(newSize) < isize; ++newSize)
        NiStreamLoadBinary(arStream, arArray[newSize]);
    return numBytes;
}

int LoadBinary(NiStream &arStream, hkArray<unsigned int, hkContainerHeapAllocator> &arArray) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    int ielements = 0;
    NiStreamLoadBinary(arStream, ielements);
    arArray.clearAndDeallocate();
    arArray.setSize(ielements);
    int isize = static_cast<unsigned __int64>(ielements) * 4;
    for (int I = 0; I < ielements; ++I)
        NiStreamLoadBinary(arStream, arArray[I]);
    return isize;
}

void SaveBinary(NiStream &arStream, const hkQsTransformf &arTransf) {
    arStream.Ostr().Write(&arTransf, 4);
    arStream.Ostr().Write(&arTransf.m_translation(1), 4);
    arStream.Ostr().Write(&arTransf.m_translation(2), 4);
    arStream.Ostr().Write(&arTransf.m_rotation, 4);
    arStream.Ostr().Write(&arTransf.m_rotation(1), 4);
    arStream.Ostr().Write(&arTransf.m_rotation(2), 4);
    arStream.Ostr().Write(&arTransf.m_rotation(3), 4);
    arStream.Ostr().Write(&arTransf.m_scale, 4);
    arStream.Ostr().Write(&arTransf.m_scale(1), 4);
    arStream.Ostr().Write(&arTransf.m_scale(2), 4);
}

void LoadBinary(NiStream &arStream, hkQsTransformf &arTransf) {
    float x;
    float y;
    float z;
    float w;
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_translation.set(x, y, z, 0.0f);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    NiStreamLoadBinary(arStream, w);
    arTransf.m_rotation.set(x, y, z, w);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_scale.set(x, y, z, 0.0f);
}

}  // namespace bhkStream
