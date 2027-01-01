#pragma once

namespace Scaleform {

namespace Render {

enum VertexElementDataType {
    VEDT_None,
    VEDT_U8N,
    VEDT_U8,
    VEDT_S16,
    VEDT_U16,
    VEDT_U32,
    VEDT_F32,
    VEDT_I8,
    VEDT_I16,
};

enum VertexElementUsageType {
    VEUT_None,
    VETT_Pos,
    VETT_Color,
    VETT_TexCoord,
    VETT_Instance,
};

enum VertexElementIndexType {
    VEIT_None,
    VEIT_Index1,
    VEIT_Index2,
};

}  // namespace Render

}  // namespace Scaleform
