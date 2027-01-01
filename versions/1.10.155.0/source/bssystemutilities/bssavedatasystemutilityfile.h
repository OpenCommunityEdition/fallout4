#pragma once
#include <string.h>
#include "bssystem/bsfile.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssavedatasystemutilityimage.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

class BSSaveDataSystemUtilityFile;

class BSSaveDataSystemUtilityFile : public BSFile {
public:
    virtual void SetSize(unsigned __int64) = 0;
    virtual const void * QBuffer() const = 0;
    virtual void * QBuffer() = 0;
    BSSaveDataSystemUtilityFile(const char *, NiFile::OpenMode);
    virtual ~BSSaveDataSystemUtilityFile();
    void SetDirectoryName(const char * apcName) { strcpy_s(cDirectoryName, apcName); }
    const char * QDirectoryName();
    void SetSingleSave(bool abSingleSave) { bSingleSave = abSingleSave; }
    bool QSingleSave();
    void SetSubTitle(const char * apcSubTitle) { strcpy_s(cSubTitle, apcSubTitle); }
    const char * QSubTitle();
    void SetDetail(const char * apcDetail) { strcpy_s(cDetail, apcDetail); }
    const char * QDetail();
    void SetCreateIconImagePath(const char *);
    const char * QCreateIconImagePath();
    void SetCreateIconImage(BSSaveDataSystemUtilityImage &);
    BSSaveDataSystemUtilityImage & QCreateIconImage();
    void SetIconImage(BSSaveDataSystemUtilityImage & aImage) {
        IconImage.iSize = aImage.iSize;
        IconImage.iWidth = aImage.iWidth;
        IconImage.iHeight = aImage.iHeight;
        IconImage.pBuffer = aImage.pBuffer;
    }
    BSSaveDataSystemUtilityImage & QIconImage();
    void SetIconImagePath(const char *);
    const char * QIconImagePath();
    void SetBackgroundImagePath(const char *);
    const char * QBackgroundImagePath();
    void SetBackgroundImage(BSSaveDataSystemUtilityImage & aImage) {
        BackgroundImage.iSize = aImage.iSize;
        BackgroundImage.iWidth = aImage.iWidth;
        BackgroundImage.iHeight = aImage.iHeight;
        BackgroundImage.pBuffer = aImage.pBuffer;
    }
    BSSaveDataSystemUtilityImage & QBackgroundImage();
    void SetCurrentUserOwnsData(bool);
    bool QCurrentUserOwnsData() { return bCurrentUserOwnsData; }
    void SetUpdateMostRecentEntry(bool);
    bool QUpdateMostRecentEntry();
    void SetSaveCompleteCallback(void (*apSaveCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&)) {
        pSaveCompleteCallback = apSaveCompleteCallback;
    }
    void (*QSaveCompleteCallback())(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);
    void SetLoadCompleteCallback(void (*apLoadCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&)) {
        pLoadCompleteCallback = apLoadCompleteCallback;
    }
    void (*QLoadCompleteCallback())(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);
    virtual bool Open(bool, bool) = 0;
    virtual void Seek(__int64, int) = 0;
    virtual void Seek(__int64) = 0;
    virtual unsigned __int64 GetSize() = 0;
private:
    virtual unsigned __int64 DoRead(void *, unsigned __int64) = 0;
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64) = 0;
protected:
    static const unsigned int BSSAVEDATASYSTEMUTILITYFILE_MAX_SUBTITLE_LENGTH;
    static const unsigned int BSSAVEDATASYSTEMUTILITYFILE_MAX_DETAIL_LENGTH;
    static const unsigned int BSSAVEDATASYSTEMUTILITYFILE_MAX_PATH;
    char cDirectoryName[256];  // 0x1b0
    bool bSingleSave;  // 0x2b0
    char cSubTitle[128];  // 0x2b1
    char cDetail[1024];  // 0x331
    char cCreateIconImagePath[256];  // 0x731
    BSSaveDataSystemUtilityImage CreateIconImage;  // 0x838
    BSSaveDataSystemUtilityImage IconImage;  // 0x850
    char cIconImagePath[256];  // 0x868
    char cBackgroundImagePath[256];  // 0x968
    BSSaveDataSystemUtilityImage BackgroundImage;  // 0xa68
    bool bCurrentUserOwnsData;  // 0xa80
    bool bUpdateMostRecentEntry;  // 0xa81
    void (*pSaveCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);  // 0xa88
    void (*pLoadCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);  // 0xa90
};
