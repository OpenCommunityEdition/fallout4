#pragma once

namespace Scaleform {

namespace GFx {

enum StatMovieData {
    StatMD_Default = 256,
    StatMD_Mem,
    StatMD_CharDefs_Mem,
    StatMD_ShapeData_Mem,
    StatMD_Tags_Mem,
    StatMD_Fonts_Mem,
    StatMD_Images_Mem,
    StatMD_ASBinaryData_Mem,
    StatMD_Other_Mem,
    StatMD_Time,
    StatMD_Load_Tks,
    StatMD_Bind_Tks,
};

enum StatMovieView {
    StatMV_Default = 320,
    StatMV_Mem,
    StatMV_MovieClip_Mem,
    StatMV_ActionScript_Mem,
    StatMV_ASString_Mem,
    StatMV_Text_Mem,
    StatMV_XML_Mem,
    StatMV_Other_Mem,
    StatMV_VM,
    StatMV_VM_VM_Mem,
    StatMV_VM_CallFrame_Mem,
    StatMV_VM_VTable_Mem,
    StatMV_VM_SlotInfo_Mem,
    StatMV_VM_SlotInfoHash_Mem,
    StatMV_VM_CTraits_Mem,
    StatMV_VM_Class_Mem,
    StatMV_VM_ITraits_Mem,
    StatMV_VM_Instance_Mem,
    StatMV_VM_AbcFile_Mem,
    StatMV_VM_AbcConstPool_Mem,
    StatMV_VM_VMAbcFile_Mem,
    StatMV_VM_Tracer_Mem,
    StatMV_Tks,
    StatMV_Advance_Tks,
    StatMV_Action_Tks,
    StatMV_Seek_Tks,
    StatMV_Timeline_Tks,
    StatMV_Input_Tks,
    StatMV_Mouse_Tks,
    StatMV_ScriptCommunication_Tks,
    StatMV_GetVariable_Tks,
    StatMV_SetVariable_Tks,
    StatMV_Invoke_Tks,
    StatMV_InvokeAction_Tks,
    StatMV_Display_Tks,
    StatMV_FontThrash_Tks,
    StatMV_GradientGen_Tks,
    StatMV_FontMiss_Tks,
    StatMV_Counters,
    StatMV_Invoke_Cnt,
    StatMV_MCAdvance_Cnt,
    StatMV_Tessellate_Cnt,
};

enum StatIME {
    StatIME_Default = 512,
    StatIME_Mem,
};

enum StatFontCache {
    StatFC_Default = 192,
    StatFC_Mem,
    StatFC_Batch_Mem,
    StatFC_GlyphCache_Mem,
    StatFC_Other_Mem,
};

enum StatAmp {
    StatAmp_Default = 576,
    StatAmp_Mem,
    StatAmp_ProfileFrame,
    StatAmp_Server,
    StatAmp_Message,
    StatAmp_Callstack,
    StatAmp_InstrBuffer,
};

}  // namespace GFx

}  // namespace Scaleform
