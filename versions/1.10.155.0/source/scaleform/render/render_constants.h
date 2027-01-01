#pragma once

namespace Scaleform {

namespace Render {

enum EdgeAAMode {
    EdgeAA_Inherit,
    EdgeAA_On = 4,
    EdgeAA_Off = 8,
    EdgeAA_Disable = 12,
};

enum TreeNodeFlags {
    NF_Visible = 1,
    NF_HasMask = 16,
    NF_MaskNode = 32,
    NF_3D = 512,
    NF_HasFilter = 0x400,
    NF_HasViewMatrix3D = 0x800,
    NF_HasProjectionMatrix3D = 0x1000,
    NF_HasOrigScale9Parent = 0x2000,
    NF_3DChild = 0x4000,
    NF_EdgeAA_Inherit = 0,
    NF_EdgeAA_On = 4,
    NF_EdgeAA_Off = 8,
    NF_EdgeAA_Disable = 12,
    NF_EdgeAA_Mask = 12,
    NF_Culled = 2,
    NF_PartOfMask = 64,
    NF_PartOfScale9 = 128,
    NF_PartOf3D = 256,
    NF_PartOfFilter = 512,
    NF_ExpandedBounds = 0x400,
    NF_TreeNode_Mask = 0x7e3d,
    NF_CacheNode_Mask = 0x7fff,
};

enum TreeChangeConstants {
    Change_Context_NewNode = -2147483648,
    Change_Context_Mask = -2147483648,
    Change_Matrix = 1,
    Change_CxForm,
    Change_Visible = 4,
    Change_AproxBounds = 8,
    Change_MorphRatio = 16,
    Change_EdgeAAMode = 32,
    Change_IsMask = 128,
    Change_ChildInsert = 256,
    Change_ChildRemove = 512,
    Change_Shape = 0x400,
    Change_TextLayout = 0x400,
    Change_Viewport = 0x1000,
    Change_3D = 0x2000,
    Change_Node_Mask = 0xffff,
    Change_State_Scale9,
    Change_State_BlendMode = 0x20000,
    Change_State_MaskNode = 0x40000,
    Change_State_ViewMatrix3D = 0x80000,
    Change_State_ProjectionMatrix3D = 0x100000,
    Change_State_Filter = 0x200000,
    Change_State_UserData = 0x400000,
    Change_State_Mask = 0xff0000,
    Change_State_Effect_Mask = 0x7e0000,
    Change_HandleChanges_Mask = 0x3730,
    Update_Pattern = 0x1000000,
    Update_PatternBounds = 0x2000000,
    Update_Pattern_Mask = 0x3000000,
    Update_InList = -2147483648,
};

}  // namespace Render

}  // namespace Scaleform
