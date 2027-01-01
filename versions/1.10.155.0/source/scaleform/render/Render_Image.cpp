#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/memoryheap.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_texturecache.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { namespace BGSTextureUseDebug {

void LogTextureUse(const char *apString, const Size<unsigned long> &arSize) {}

void LogTextureUse(const char *apString, const Texture &arTexture) {}

}}}  // namespace Scaleform::Render::BGSTextureUseDebug

namespace Scaleform { namespace Render {

Size<unsigned long> ImageSize_NextMipSize(Size<unsigned long> aSize) {
    unsigned long ulValue = aSize.Width >> 1 < 1 ? 1 : aSize.Width >> 1;
    aSize.Width = ulValue;
    unsigned long ulValue2 = aSize.Height >> 1 < 1 ? 1 : aSize.Height >> 1;
    aSize.Height = ulValue2;
    return Size<unsigned long>(ulValue, ulValue2);
}

void ImageData::freePlanes() {
    if ((Flags & 2) != 0) {
        Flags &= ~0x2;
        Memory::pGlobalHeap->Free(pPlanes);
    }
    pPlanes = &Plane0;
}

void ImageData::SetPixelARGB(unsigned int auiValue, unsigned int auiValue2, unsigned long aiValue) {
    if (auiValue < pPlanes->Width && auiValue2 < pPlanes->Height)
        SetPixelInScanline(&pPlanes->pData[pPlanes->Pitch * auiValue2], auiValue, aiValue);
}

Color ImageData::GetPixel(unsigned int auiValue, unsigned int auiValue2) const {
    if (auiValue < pPlanes->Width && auiValue2 < pPlanes->Height)
        return GetPixelInScanline(&pPlanes->pData[pPlanes->Pitch * auiValue2], auiValue);
    return Color(0);
}

unsigned int ImageData::GetFormatPlaneCount(ImageFormat aeImageFormat) {
    switch (aeImageFormat & 0xFFF) {
    case 201:
        return 4;
    case 200:
        return 3;
    case 0:
        return 0;
    }
    return 1;
}

void ImageSwizzler::CacheScanline(ImageSwizzlerContext &arImageSwizzlerContext, unsigned int auiValue) {
    arImageSwizzlerContext.pCurrentScanline =
        &arImageSwizzlerContext.pImage->pPlanes->pData[arImageSwizzlerContext.pImage->pPlanes->Pitch * auiValue];
}

void ImageSwizzler::SetPixelInScanline(ImageSwizzlerContext &arImageSwizzlerContext, unsigned int auiValue, Color aColor) {
    SetPixelInScanline(arImageSwizzlerContext, auiValue, aColor.Raw);
}

void ImageSwizzler::SetPixelInScanline(ImageSwizzlerContext &arImageSwizzlerContext, unsigned int auiValue, unsigned long aiValue) {
    arImageSwizzlerContext.pImage->SetPixelInScanline(arImageSwizzlerContext.pCurrentScanline, auiValue, aiValue);
}

Color ImageSwizzler::GetPixelInScanline(ImageSwizzlerContext &arImageSwizzlerContext, unsigned int auiValue) {
    return arImageSwizzlerContext.pImage->GetPixelInScanline(arImageSwizzlerContext.pCurrentScanline, auiValue);
}

void MappedTextureBase::Unmap(bool abValue) {
    pTexture->pMap = 0;
    pTexture = 0;
    StartMipLevel = 0;
    LevelCount = 0;
}

void ImageBase::CopyScanlineDefault(unsigned char *apValue, const unsigned char *apValue2, unsigned __int64 aiValue, Palette *apPalette,
                                    void *apBuffer) {
    memcpy(apValue, apValue2, aiValue);
}

void Image::initTexture_NoAddRef(Texture *apTexture) {
    pTexture = apTexture;
}

void Image::SetMatrix(const Matrix2x4<float> &arMatrix2x4, MemoryHeap *apMemoryHeap) {
    if (!pInverseMatrix) {
        MemoryHeap *pMemoryHeap = apMemoryHeap;
        if (!apMemoryHeap)
            pMemoryHeap = Memory::pGlobalHeap->GetAllocHeap(this);
        pInverseMatrix = static_cast<Matrix2x4<float> *>(pMemoryHeap->Alloc(32, 16, 0));
    }
    Matrix2x4<float> *pInverseMatrix2 = pInverseMatrix;
    pInverseMatrix2->M[0][0] = arMatrix2x4.M[0][0];
    pInverseMatrix2->M[0][1] = arMatrix2x4.M[0][1];
    pInverseMatrix2->M[0][2] = arMatrix2x4.M[0][2];
    pInverseMatrix2->M[0][3] = arMatrix2x4.M[0][3];
    pInverseMatrix2->M[1][0] = arMatrix2x4.M[1][0];
    pInverseMatrix2->M[1][1] = arMatrix2x4.M[1][1];
    pInverseMatrix2->M[1][2] = arMatrix2x4.M[1][2];
    pInverseMatrix2->M[1][3] = arMatrix2x4.M[1][3];
    pInverseMatrix->Invert();
}

void Image::SetMatrixInverse(const Matrix2x4<float> &arMatrix2x4, MemoryHeap *apMemoryHeap) {
    if (!pInverseMatrix) {
        MemoryHeap *pMemoryHeap = apMemoryHeap;
        if (!apMemoryHeap)
            pMemoryHeap = Memory::pGlobalHeap->GetAllocHeap(this);
        pInverseMatrix = static_cast<Matrix2x4<float> *>(pMemoryHeap->Alloc(32, 16, 0));
    }
    Matrix2x4<float> *pInverseMatrix2 = pInverseMatrix;
    pInverseMatrix2->M[0][0] = arMatrix2x4.M[0][0];
    pInverseMatrix2->M[0][1] = arMatrix2x4.M[0][1];
    pInverseMatrix2->M[0][2] = arMatrix2x4.M[0][2];
    pInverseMatrix2->M[0][3] = arMatrix2x4.M[0][3];
    pInverseMatrix2->M[1][0] = arMatrix2x4.M[1][0];
    pInverseMatrix2->M[1][1] = arMatrix2x4.M[1][1];
    pInverseMatrix2->M[1][2] = arMatrix2x4.M[1][2];
    pInverseMatrix2->M[1][3] = arMatrix2x4.M[1][3];
}

void Image::GetMatrix(Matrix2x4<float> *apMatrix2x4) const {
    Matrix2x4<float> *pInverseMatrix2 = pInverseMatrix;
    if (pInverseMatrix2) {
        apMatrix2x4->M[0][0] = pInverseMatrix2->M[0][0];
        apMatrix2x4->M[0][1] = pInverseMatrix2->M[0][1];
        apMatrix2x4->M[0][2] = pInverseMatrix2->M[0][2];
        apMatrix2x4->M[0][3] = pInverseMatrix2->M[0][3];
        apMatrix2x4->M[1][0] = pInverseMatrix2->M[1][0];
        apMatrix2x4->M[1][1] = pInverseMatrix2->M[1][1];
        apMatrix2x4->M[1][2] = pInverseMatrix2->M[1][2];
        apMatrix2x4->M[1][3] = pInverseMatrix2->M[1][3];
        apMatrix2x4->Invert();
    } else {
        apMatrix2x4->M[0][0] = 1.0f;
        apMatrix2x4->M[0][1] = 0.0f;
        apMatrix2x4->M[1][1] = 1.0f;
        apMatrix2x4->M[1][2] = 0.0f;
        apMatrix2x4->M[0][2] = 0.0f;
        apMatrix2x4->M[0][3] = 0.0f;
        apMatrix2x4->M[1][0] = 0.0f;
        apMatrix2x4->M[1][3] = 0.0f;
    }
}

bool Image::GetMatrixInverse(Matrix2x4<float> *apMatrix2x4) const {
    Matrix2x4<float> *pInverseMatrix2 = pInverseMatrix;
    if (pInverseMatrix2) {
        apMatrix2x4->M[0][0] = pInverseMatrix2->M[0][0];
        apMatrix2x4->M[0][1] = pInverseMatrix2->M[0][1];
        apMatrix2x4->M[0][2] = pInverseMatrix2->M[0][2];
        apMatrix2x4->M[0][3] = pInverseMatrix2->M[0][3];
        apMatrix2x4->M[1][0] = pInverseMatrix2->M[1][0];
        apMatrix2x4->M[1][1] = pInverseMatrix2->M[1][1];
        apMatrix2x4->M[1][2] = pInverseMatrix2->M[1][2];
        apMatrix2x4->M[1][3] = pInverseMatrix2->M[1][3];
    }
    return pInverseMatrix != 0;
}

bool RawImage::hasData() const {
    for (unsigned int i = 0; i < Data.RawPlaneCount; ++i) {
        if (Data.pPlanes[i].pData)
            return true;
    }
    return false;
}

void RawImage::freeData() {
    for (unsigned int i = 0; i < Data.RawPlaneCount; ++i) {
        if (Data.pPlanes[i].pData) {
            Memory::pGlobalHeap->Free(Data.pPlanes[i].pData);
            Data.pPlanes[i].pData = 0;
        }
    }
}

bool RawImage::GetImageData(ImageData *apImageData) {
    *apImageData = Data;
    return true;
}

void RawImage::SetImageData(ImageData *apImageData) {
    freeData();
    Data = *apImageData;
}

bool RawImage::Map(ImageData *apImageData, unsigned int auiValue, unsigned int auiValue2) {
    if (apImageData->Initialize(Data, auiValue, auiValue2)) {
        Data.Flags |= 0x10;
        return true;
    }
    return false;
}

bool RawImage::Unmap() {
    Data.Flags &= ~0x10;
    return true;
}

bool TextureImage::Map(ImageData *apImageData, unsigned int auiValue, unsigned int auiValue2) {
    return pTexture->Map(apImageData, auiValue, auiValue2);
}

bool TextureImage::Unmap() {
    return pTexture->Unmap();
}

void TextureManager::ProcessQueues() {
    TextureManagerLocks *pLocks2 = pLocks;
    pLocks2->TextureMutex.DoLock();
    processTextureKillList();
    processInitTextures();
    ImageUpdates.ProcessUpdates(this);
    pLocks2->TextureMutex.Unlock();
}

void TextureManager::BeginFrame() {
    ProcessQueues();
    if (pTextureCache)
        pTextureCache->BeginFrame();
}

void TextureManager::EndFrame() {
    if (pTextureCache)
        pTextureCache->EndFrame();
}

bool Texture::Initialize() {
    TextureManagerLocks *pManagerLocks2 = pManagerLocks;
    TextureCache *pTextureCache = (pManagerLocks2 ? pManagerLocks2->pManager : 0)->GetTextureCache();
    if (State == State_Valid && pTextureCache)
        pTextureCache->TextureCreation(this);
    return true;
}

void Texture::ReleaseHWTextures(bool abValue) {
    TextureManagerLocks *pManagerLocks2 = pManagerLocks;
    TextureCache *pTextureCache = (pManagerLocks2 ? pManagerLocks2->pManager : 0)->GetTextureCache();
    if (pTextureCache)
        pTextureCache->TextureEvicted(this);
}

void Texture::ApplyTexture(unsigned int auiValue, const ImageFillMode &arImageFillMode) {
    if (State == State_Lost)
        Initialize();
    TextureManagerLocks *pManagerLocks2 = pManagerLocks;
    TextureCache *pTextureCache = (pManagerLocks2 ? pManagerLocks2->pManager : 0)->GetTextureCache();
    if (pTextureCache)
        pTextureCache->TextureReference(this);
}

void Texture::BGS_OnTextureConstructed(const char *apString) {}

void Texture::BGS_OnTextureDestructed() {}

}}  // namespace Scaleform::Render
