#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/as3_avmbutton.h"
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/as3/as3_avmsprite.h"
#include "scaleform/gfx/as3/as3_avmstage.h"
#include "scaleform/gfx/as3/as3_avmstage.local.h"
#include "scaleform/gfx/as3/as3_avmstatictext.h"
#include "scaleform/gfx/as3/as3_gfxvalueimpl.local.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_socketbuffer.h"
#include "scaleform/gfx/as3/as3_tracer.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_traits.local.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_valuestack.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/as3_vtable.h"
#include "scaleform/gfx/as3/as3_xmlsupport.local.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"

namespace Scaleform { namespace GFx { namespace AS3 {

AvmDisplayObjContainer::~AvmDisplayObjContainer() {}

VTable::VTable(Traits &arTraits) : pTraits(&arTraits) {}

int SocketBuffer::SkipBytes(int aiValue) {
    readPosition += aiValue;
    return aiValue;
}

AvmStaticText::~AvmStaticText() {}

SlotInfo::BindingType GetDataType(TCodeType aeTCodeType) {
    switch (aeTCodeType) {
    case CT_Set:
        return static_cast<SlotInfo::BindingType>(aeTCodeType + 11);
    case CT_Get:
        return SlotInfo::BT_Get;
    case CT_Method:
        return SlotInfo::BT_Code;
    }
    return SlotInfo::BT_Code;
}

AvmInteractiveObj::~AvmInteractiveObj() {}

FrameCounter::FrameCounter(MovieDefImpl *apMovieDefImpl, ASMovieRootBase *apASMovieRootBase, InteractiveObject *apInteractiveObject,
                           ResourceId aResourceId) : InteractiveObject(apMovieDefImpl, apASMovieRootBase, apInteractiveObject,
                           aResourceId) {
    pRoot = 0;
}

int FrameCounter::CheckAdvanceStatus(bool abValue) {
    return 1;
}

unsigned int FrameCounter::GetLoadingFrame() const {
    return 1;
}

CharacterDef *FrameCounter::GetCharacterDef() const {
    return 0;
}

bool SocketBuffer::ChangeSize(int aiValue) {
    return false;
}

void FrameCounter::ForceShutdown() {}

void Slots::Inherit(const Slots &arSlots) {
    Parent = &arSlots;
    FirstOwnSlotNum = arSlots.VArray.GetSize() + arSlots.FirstOwnSlotNum;
    Set.mHash.Assign(&Set, arSlots.Set.mHash);
}

int SocketBuffer::CopyFromStream(File *apFile, int aiValue) {
    return -1;
}

void UserDefinedFunction::ExecuteUnsafe(const Value &arValue, Value &arValue2, unsigned int auiValue, const Value *apValue) {
    ExecuteImpl(arValue, arValue2, auiValue, apValue);
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void StackReader::CheckObject(const Value &arValue) const {}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

unsigned long UserDefinedFunction::GetMaxParamNum() const {
    return 4095;
}

void XMLSupportImpl::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                     void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {}

void VM::exec_nop() {}

ButtonDef *AvmButton::GetButtonDef() const {
    return static_cast<Button *>(pDispObj)->GetButtonDef();
}

const unsigned char *SocketBuffer::GetBuffer() const {
    return &Data[0];
}

unsigned __int64 SocketBuffer::GetBufferSize() const {
    return Data.GetSize();
}

CheckResult XMLSupportImpl::EqualsXMLList(bool &arValue, Instances::fl::XMLList &arXMLList, const Value &arValue2) const {
    return arXMLList.Equals(arValue, arValue2);
}

int SocketBuffer::GetReadPosition() {
    return readPosition;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx {

AmpStats *Value::ObjectInterface::GetAdvanceStats() const {
    return pMovieRoot->pASMovieRoot->GetMovieImpl()->AdvanceStats;
}

}}  // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

VarInfo::VarInfo() : _1(0), _4(0), _8(0), _value(0) {}

int VM::exec_jump(long aiValue) {
    return aiValue;
}

AvmStage::~AvmStage() {}

AvmMovieClip::~AvmMovieClip() {}

Instances::fl::Namespace &Traits::GetPublicNamespace() const {
    return pVM->GetPublicNamespace();
}

const ClassTraits::Traits *XMLSupportImpl::GetClassTraitsXML() const {
    return TraitsXML;
}

const ClassTraits::Traits *XMLSupportImpl::GetClassTraitsXMLList() const {
    return TraitsXMLList;
}

void VM::exec_lf64() {}

void VM::exec_si8() {}

void VM::exec_si16() {}

void VM::exec_si32() {}

void VM::exec_sf32() {}

void VM::exec_sf64() {}

void VM::exec_sxi1() {}

void VM::exec_sxi8() {}

void SlotInfo::setNamespace(const Instances::fl::Namespace &arNamespace) {
    pNs.SetPtr(&arNamespace);
}

void VM::exec_sxi16() {}

SlotContainerType::SlotContainerType() : Size(0) {}

XMLSupport::~XMLSupport() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void State::exec_convert_o() {
    pTracer->PushNewOpCode(Abc::Code::op_convert_o);
}

void State::exec_checkfilter() {
    pTracer->PushNewOpCode(Abc::Code::op_checkfilter);
}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

bool IsDigit(char acValue) {
    return static_cast<unsigned char>(acValue - 48) <= 9;
}

void VM::exec_coerce_a() {}

void VM::exec_inclocal_ti(unsigned long aiValue) {
    ++RegisterFile[aiValue].value.VS._1.VInt;
}

void VM::exec_inclocal_tu(unsigned long aiValue) {
    ++RegisterFile[aiValue].value.VS._1.VInt;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx {

void Value::ObjectInterface::SetUserData(void *apBuffer, ASUserData *apASUserData, bool abValue) {
    if (apBuffer)
        static_cast<AS3::Object *>(apBuffer)->SetUserData(pMovieRoot, apASUserData, abValue);
}

}}  // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_declocal_ti(unsigned long aiValue) {
    --RegisterFile[aiValue].value.VS._1.VInt;
}

void VM::exec_declocal_tu(unsigned long aiValue) {
    --RegisterFile[aiValue].value.VS._1.VInt;
}

Object::UserDataHolder::~UserDataHolder() {}

ClassTraits::Traits **VMAppDomain::GetClassTraitNoParent(const ASString &arASString, const Instances::fl::Namespace &arNamespace) {
    return ClassTraitsSet.Get(arASString, arNamespace);
}

void VM::exec_debug() {}

MovieRoot::ActionQueueIterator::ActionQueueIterator(MovieRoot::ActionLevel aeActionLevel, MovieRoot::ActionQueueType *apActionQueueType,
                                                    MovieRoot::ActionEntry *apActionEntry) {
    pActionQueue = apActionQueueType;
    Level = aeActionLevel;
    pRootEntry = apActionEntry;
    ModId = 0;
    pLastEntry = 0;
    if (apActionEntry)
        pCurEntry = apActionEntry->pNextEntry;
    else
        pCurEntry = apActionQueueType->Entries[aeActionLevel].pActionRoot;
}

MovieRoot::ActionQueueIterator::~ActionQueueIterator() {
    if (pLastEntry)
        pActionQueue->AddToFreeList(pLastEntry);
}

void VM::exec_debugline(CallFrame &arCallFrame, unsigned long aiValue) {}

void VM::exec_debugfile(CallFrame &arCallFrame, unsigned long aiValue) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

Block::Block(unsigned __int64 aiValue) : IsInitialized(1), Type(0), State(0), From(aiValue), CurOpStackSize(0) {}

Block::~Block() {}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

Abc::Code::OpCode Tracer::GetOrigPrevOpCode(unsigned __int64 aiValue) const {
    if (OrigOpcodePos.GetSize() > aiValue)
        return static_cast<Abc::Code::OpCode>(pCode[OrigOpcodePos[OrigOpcodePos.GetSize() - aiValue + -1]]);
    return Abc::Code::op_nop;
}

unsigned __int64 Tracer::GetNewOpCode() const {
    return MI.OpCode[MI.OpCode.GetSize() + -1];
}

bool Tracer::IsOrigConstruct(Abc::Code::OpCode aeOpCode) {
    bool bResult = false;
    if (aeOpCode == Abc::Code::op_construct || static_cast<unsigned int>(aeOpCode - 73) <= 1)
        bResult = true;
    return bResult;
}

}}}  // namespace Scaleform::GFx::AS3
