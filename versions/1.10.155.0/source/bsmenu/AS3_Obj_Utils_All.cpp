#include "scaleform/gfx/as3/as3_intervaltimer.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.local.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_dictionary.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_endian.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idatainput.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idataoutput.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_iexternalizable.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_timer.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils {

Endian::Endian(ClassTraits::Traits &arTraits) : Class(arTraits), BIG_ENDIAN("bigEndian"), LITTLE_ENDIAN("littleEndian") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 {

void ZStream::SetInput(const unsigned char *apValue, unsigned long aiValue) {
    Stream.next_in = const_cast<unsigned char *>(apValue);
    Stream.avail_in = aiValue;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

IExternalizable::IExternalizable(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Endian::Endian(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

Timer::Timer(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits), RepeatCount(0), CurrentCount(0), Delay(0.0) {
    pCoreTimer = 0;
}

void Timer::currentCountGet(long &arValue) {
    if (pCoreTimer)
        arValue = pCoreTimer->GetCurrentCount();
    else
        arValue = CurrentCount;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 {

void ZStream::SetOutput(unsigned char *apValue, unsigned long aiValue) {
    Stream.next_out = apValue;
    Stream.avail_out = aiValue;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

Proxy::Proxy(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), callPropertyInd(-1), deletePropertyInd(-1), getDescendantsInd(-1),
             getPropertyInd(-1), hasPropertyInd(-1), isAttributeInd(-1), nextNameInd(-1), nextNameIndexInd(-1), nextValueInd(-1),
             setPropertyInd(-1) {}

void Timer::delayGet(double &arValue) {
    arValue = Delay;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 {

int ZStream::GetAvailOutput() const {
    return Stream.avail_out;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

IDataOutput::IDataOutput(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void Timer::delaySet(const Value &arValue, double adValue) {
    Delay = adValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

IDataInput::IDataInput(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void Timer::repeatCountGet(long &arValue) {
    arValue = RepeatCount;
}

void Timer::repeatCountSet(const Value &arValue, long aiValue) {
    RepeatCount = aiValue;
}

void Timer::runningGet(bool &arValue) {
    if (pCoreTimer && pCoreTimer->IsActive())
        arValue = true;
    else
        arValue = false;
}

Dictionary::Dictionary(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), WeakKeys(false) {}

Dictionary::~Dictionary() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

Timer::Timer(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void ByteArray::lengthGet(unsigned long &arValue) {
    arValue = Length;
}

void ByteArray::lengthSet(const Value &arValue, unsigned long aiValue) {
    Resize(aiValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

Timer::Timer(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void ByteArray::positionGet(unsigned long &arValue) {
    arValue = Position;
}

void ByteArray::positionSet(const Value &arValue, unsigned long aiValue) {
    Position = aiValue;
}

CheckResult Dictionary::SetProperty(const Multiname &arMultiname, const Value &arValue) {
    AddDynamicSlotValuePair(arMultiname.GetName(), arValue, SlotInfo::aNone);
    return CheckResult(true);
}

void Dictionary::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue != 0 && apValue->Convert2Boolean())
        WeakKeys = true;
}

void ByteArray::readUTFBytes(ASString &arASString, unsigned long aiValue) {
    ReadUTFBytes(arASString, aiValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils {

Proxy::Proxy(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

void ByteArray::writeBoolean(const Value &arValue, bool abValue) {
    Write(abValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

Proxy::Proxy(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {

CheckResult ByteArray::EOFError() {
    if (Position >= Data.GetSize()) {
        ThrowEOFError();
        return CheckResult(true);
    }
    return CheckResult(false);
}

void ByteArray::Set(unsigned long aiValue, unsigned char aucValue) {
    if (aiValue >= Length)
        Resize(aiValue + 1);
    Data[aiValue] = aucValue;
}

void ByteArray::Set(const void *apBuffer, unsigned __int64 aiValue) {
    Position = 0;
    Write(apBuffer, aiValue);
    Position = 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils {

ByteArray::ByteArray(ClassTraits::Traits &arTraits) : Class(arTraits), DefEncoding(Instances::fl_utils::ByteArray::encAMF3) {}

void ByteArray::defaultObjectEncodingGet(unsigned long &arValue) {
    arValue = DefEncoding;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_utils

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils {

ByteArray::ByteArray(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_utils
