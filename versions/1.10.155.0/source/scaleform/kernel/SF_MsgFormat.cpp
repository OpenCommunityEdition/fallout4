#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/sf_msgformat.h"
#include "scaleform/kernel/sf_msgformat.local.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform {

unsigned int FmtResource::Reflect(const FmtResource::TAttrs *&arValue) const {
    arValue = 0;
    return 0;
}

SwitchFormatter::ValueType::ValueType(int aiValue) : Value(aiValue) {}

int SwitchFormatter::ValueType::GetValue() const {
    return Value;
}

StringDataPtr SwitchFormatter::GetResult() const {
    return StringDataPtr(StrValue.ToCStr(), StrValue.GetSize());
}

unsigned __int64 SwitchFormatter::GetSize() const {
    return StrValue.GetSize();
}

Formatter::~Formatter() {}

void Formatter::Parse(const StringDataPtr &arStringDataPtr) {}

unsigned char Formatter::GetRequirements() const {
    return 0;
}

void Formatter::SetPrevStr(const StringDataPtr &arStringDataPtr) {}

StringDataPtr Formatter::GetPrevStr() const {
    return StringDataPtr(0, 0);
}

void Formatter::SetNextStr(const StringDataPtr &arStringDataPtr) {}

StringDataPtr Formatter::GetNextStr() const {
    return StringDataPtr(0, 0);
}

Formatter::ParentRef Formatter::GetParentRef() const {
    return prNone;
}

unsigned char Formatter::GetParentPos() const {
    return 0;
}

void Formatter::SetParent(const FmtResource &arFmtResource) {}

void Formatter::SetParentRef(Formatter::ParentRef aeParentRef) {}

void Formatter::SetParentPos(unsigned char aucValue) {}

StrFormatter::StrFormatter(const StringDataPtr &arStringDataPtr) : Value(arStringDataPtr) {}

StringDataPtr StrFormatter::GetResult() const {
    return StringDataPtr(Value.ToCStr(), Value.GetSize());
}

unsigned __int64 StrFormatter::GetSize() const {
    return Value.GetSize();
}

StringDataPtr BoolFormatter::GetResult() const {
    return StringDataPtr(result.ToCStr(), result.GetSize());
}

unsigned __int64 BoolFormatter::GetSize() const {
    return result.GetSize();
}

StringDataPtr LongFormatter::GetResult() const {
    return StringDataPtr(ValueStr, GetSize());
}

void LongFormatter::InitString(char *apString, unsigned __int64 aiValue) const {
    if (Converted())
        memcpy(apString, ValueStr, aiValue);
}

StringDataPtr DoubleFormatter::GetResult() const {
    return StringDataPtr(ValueStr, GetSize());
}

unsigned __int64 DoubleFormatter::GetSize() const {
    return Len;
}

void DoubleFormatter::InitString(char *apString, unsigned __int64 aiValue) const {
    if (Converted())
        memcpy(apString, ValueStr, aiValue);
}

ResourceFormatter::ValueType::ValueType(unsigned __int64 aiValue) : IsString(false), RC_Provider(0) {
    Resource.RStr = reinterpret_cast<const char *>(aiValue);
}

ResourceFormatter::ValueType::ValueType(unsigned __int64 aiValue, const ResouceProvider &arResouceProvider) : IsString(false),
                                        RC_Provider(&arResouceProvider) {
    Resource.RStr = reinterpret_cast<const char *>(aiValue);
}

ResourceFormatter::ValueType::ValueType(const char *apString) : IsString(true), RC_Provider(0) {
    Resource.RStr = apString;
}

ResourceFormatter::ValueType::ValueType(const char *apString, const ResouceProvider &arResouceProvider) : IsString(true),
                                        RC_Provider(&arResouceProvider) {
    Resource.RStr = apString;
}

ResourceFormatter::~ResourceFormatter() {}

StringDataPtr ResourceFormatter::MakeString(const FmtResource::TAttrs &arTAttrs) const {
    if (pRP)
        return pRP->MakeString(Value, arTAttrs);
    return StringDataPtr(0, 0);
}

StringDataPtr ResourceFormatter::GetResult() const {
    return StringDataPtr(Result.ToCStr(), Result.GetSize());
}

unsigned __int64 ResourceFormatter::GetSize() const {
    return Result.GetSize();
}

void MsgFormat::FinishFormatD() {
    if (NonPosParamNum != 0) {
        FirstArgNum = 255;
        BindNonPos();
    } else {
        MakeString();
    }
}

}  // namespace Scaleform
