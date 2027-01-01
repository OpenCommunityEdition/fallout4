#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/as3_avmbutton.h"
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/as3/as3_avmsprite.h"
#include "scaleform/gfx/as3/as3_avmstage.h"
#include "scaleform/gfx/as3/as3_avmstatictext.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_socketbuffer.h"
#include "scaleform/gfx/as3/as3_tracer.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_traits.local.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/as3_vtable.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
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

bool SocketBuffer::ChangeSize(int aiValue) {
    return false;
}

void Slots::Inherit(const Slots &arSlots) {
    Parent = &arSlots;
    FirstOwnSlotNum = arSlots.VArray.GetSize() + arSlots.FirstOwnSlotNum;
    Set.mHash.Assign(&Set, arSlots.Set.mHash);
}

int SocketBuffer::CopyFromStream(File *apFile, int aiValue) {
    return -1;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void StackReader::CheckObject(const Value &arValue) const {}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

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

void VM::exec_coerce_a() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx {

void Value::ObjectInterface::SetUserData(void *apBuffer, ASUserData *apASUserData, bool abValue) {
    if (apBuffer)
        static_cast<AS3::Object *>(apBuffer)->SetUserData(pMovieRoot, apASUserData, abValue);
}

}}  // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

Object::UserDataHolder::~UserDataHolder() {}

ClassTraits::Traits **VMAppDomain::GetClassTraitNoParent(const ASString &arASString, const Instances::fl::Namespace &arNamespace) {
    return ClassTraitsSet.Get(arASString, arNamespace);
}

void VMAppDomain::RemoveClassTrait(const ASString &arASString, const Instances::fl::Namespace &arNamespace) {
    ClassTraitsSet.Remove(arASString, arNamespace);
}

void VM::exec_debug() {}

MovieRoot::ActionQueueIterator::ActionQueueIterator(MovieRoot::ActionLevel aeActionLevel, MovieRoot::ActionQueueType *apActionQueueType, MovieRoot::ActionEntry *apActionEntry) {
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

}}}  // namespace Scaleform::GFx::AS3
