#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderWaterDisplacementClearSimulation : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementClearSimulation() :
        BSImagespaceShader("ISWaterDisplacementClearSimulation") {
        pTextures.SetSize(1);
        pTechniqueName = "BSISWaterDisplacementClearSimulation";
        pFXFilename = "ISWaterDisplacement";
        BSImagespaceShader::Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "CLEAR_SIMULATION";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementTexOffset : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementTexOffset() : BSImagespaceShader("ISWaterDisplacementTexOffset") {
        pTextures.SetSize(2);
        pTechniqueName = "BSISWaterDisplacementTexOffset";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Time");
        PixelConstantNamesA.Add("BlendAmount");
        PixelConstantNamesA.Add("TextureOffset");
        PixelConstantNamesA.Add("fDamp");
        PixelConstantNamesA.Add("RainVars");
        PixelConstantNamesA.Add("WadingVars");

        TextureNamesA.Add("DisplaySampler");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXCOORD_OFFSET";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementWadingRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementWadingRipple() : BSImagespaceShader("ISWaterDisplacementWadingRipple") {
        pTextures.SetSize(1);
        pTechniqueName = "BSISWaterDisplacementWadingRipple";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(VertexConstantNamesA, 2);
        VertexConstantNamesA.Add("TranslationMatrix0");
        VertexConstantNamesA.Add("TranslationMatrix1");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "RIPPLE_MAKER_WADING";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementRainRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementRainRipple() :
        BSImagespaceShader("ISWaterDisplacementRainRipple") {
        pTextures.SetSize(1);
        pTechniqueName = "BSISWaterDisplacementRainRipple";
        pFXFilename = "ISWaterDisplacement";
        BSImagespaceShader::Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "RIPPLE_MAKER_RAIN";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterWadingHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterWadingHeightmap() : BSImagespaceShader("ISWaterWadingHeightmap") {
        pTextures.SetSize(2);
        pTechniqueName = "BSISWaterWadingHeightmap";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Time");
        PixelConstantNamesA.Add("BlendAmount");
        PixelConstantNamesA.Add("TextureOffset");
        PixelConstantNamesA.Add("fDamp");
        PixelConstantNamesA.Add("RainVars");
        PixelConstantNamesA.Add("WadingVars");

        TextureNamesA.Add("HeightMap");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HEIGHTMAP_WADING";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterRainHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterRainHeightmap() : BSImagespaceShader("ISWaterRainHeightmap") {
        pTextures.SetSize(2);
        pTechniqueName = "BSISWaterRainHeightmap";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Time");
        PixelConstantNamesA.Add("BlendAmount");
        PixelConstantNamesA.Add("TextureOffset");
        PixelConstantNamesA.Add("fDamp");
        PixelConstantNamesA.Add("RainVars");
        PixelConstantNamesA.Add("WadingVars");

        TextureNamesA.Add("HeightMap");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HEIGHTMAP_RAIN";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterBlendHeightmaps : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterBlendHeightmaps() : BSImagespaceShader("ISWaterBlendHeightmaps") {
        pTextures.SetSize(2);
        pTechniqueName = "BSISWaterBlendHeightmaps";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Time");
        PixelConstantNamesA.Add("BlendAmount");
        PixelConstantNamesA.Add("TextureOffset");
        PixelConstantNamesA.Add("fDamp");
        PixelConstantNamesA.Add("RainVars");
        PixelConstantNamesA.Add("WadingVars");

        TextureNamesA.Add("HeightMap01");
        TextureNamesA.Add("HeightMap02");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "BLEND_HEIGHTMAPS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterSmoothHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterSmoothHeightmap() : BSImagespaceShader("ISWaterSmoothHeightmap") {
        pTextures.SetSize(2);
        pTechniqueName = "BSISWaterSmoothHeightmap";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Time");
        PixelConstantNamesA.Add("BlendAmount");
        PixelConstantNamesA.Add("TextureOffset");
        PixelConstantNamesA.Add("fDamp");
        PixelConstantNamesA.Add("RainVars");
        PixelConstantNamesA.Add("WadingVars");

        TextureNamesA.Add("HeightMap");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HEIGHTMAP_SMOOTH";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementNormals : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementNormals() : BSImagespaceShader("ISWaterDisplacementNormals") {
        pTextures.SetSize(2);
        pTechniqueName = "BSISWaterDisplacementNormals";
        pFXFilename = "ISWaterDisplacement";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Time");
        PixelConstantNamesA.Add("BlendAmount");
        PixelConstantNamesA.Add("TextureOffset");
        PixelConstantNamesA.Add("fDamp");
        PixelConstantNamesA.Add("RainVars");
        PixelConstantNamesA.Add("WadingVars");

        TextureNamesA.Add("DisplaceMap");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NORMALS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};
