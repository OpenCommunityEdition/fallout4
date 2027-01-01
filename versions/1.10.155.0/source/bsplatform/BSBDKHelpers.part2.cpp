#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14259bda0
// BSPlatform::ConvertBdk   bsbdkhelpers.cpp:38
namespace f4m_14259bdb0 {
uint8_t BSPlatform_ConvertBdk(int value)
{
    switch (value)
    {
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    case 4: return 6;
    case 5: return 3;
    case 6: return 4;
    case 7: return 5;
    default: return 8;
    }
}
}   // namespace f4m_14259bdb0

// @f4 0x14259be00
// BSPlatform::GetBDKPlatform   bsbdkhelpers.cpp:61
namespace f4m_14259be10 {
// Maps 0 to 3, 1 to 2 and 2 to 1; anything else gives 3.  src: reasoned name
int ReverseThreeWayIndex(int value)
{
    switch (value) {
    case 0:
        return 3;
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 3;
    }
}
}   // namespace f4m_14259be10

// @f4 0x14259be30
// BSPlatform::GetBDKAbuseType   bsbdkhelpers.cpp:79
namespace f4m_14259be40 {
// src: reasoned name. The only caller passes the result as the reason of a "bnet::Ugc::Flag" request from BSModsManager;
// reasons 1..7 carry over unchanged and anything else becomes 0.
int ToBNetUgcFlagReason(int reason)
{
    switch (reason) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    default: return 0;
    }
}
}   // namespace f4m_14259be40

// @f4 0x14259bea0
// BSPlatform::GetBDKSortType   bsbdkhelpers.cpp:102
namespace f4m_14259beb0 {
// Maps a kind to a value (1 -> 1; 2 -> 2; 3 -> 3; 4 -> 4; 5 -> 5; 6 -> 6; 7 -> 7; 8 -> 8; 9 -> 9; 10 -> 10; 11 ->
// 11; 12 -> 12; 13 -> 13; 14 -> 14; 15 -> 15; 16 -> 16; anything else -> 0). Real names unknown.

int32_t BSPlatform_GetBDKSortType(int32_t kind)
{
    switch (kind) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    case 12:
        return 12;
    case 13:
        return 13;
    case 14:
        return 14;
    case 15:
        return 15;
    case 16:
        return 16;
    case 0:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_14259beb0

// @f4 0x14259bf70
// BSPlatform::GetBDKSortOrder   bsbdkhelpers.cpp:134
namespace f4m_14259bf80 {
// Is the value 0x10?
int BSPlatform_GetBDKSortOrder(int a_value)
{
	return a_value == 0x10;
}
}   // namespace f4m_14259bf80

// @f4 0x14259bf80
// BSPlatform::GetBDKLanguageFromBGSLanguage   bsbdkhelpers.cpp:150
namespace f4m_14259bf90 {
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);
extern "C" const char DAT_14303c70c;
extern "C" const char DAT_14303c714;
extern "C" const char DAT_14303c71c;
extern "C" const char DAT_14303c724;

extern "C" const char* BSPlatform_GetBDKLanguageFromBGSLanguage(const char* name)
{
    if (_stricmp(name, &DAT_14303c70c) == 0) {
        return &DAT_14303c714;
    }
    if (_stricmp(name, &DAT_14303c71c) == 0) {
        return &DAT_14303c724;
    }
    return name;
}
}   // namespace f4m_14259bf90

// @f4 0x14259bfe0
// BSPlatform::GetBNetPlatform   bsbdkhelpers.cpp:173
namespace f4m_14259bff0 {
// Maps 1 to 2 and 2 to 1; anything else gives 0.  src: reasoned name
// What the values stand for is not known yet.
int SwapOneAndTwo(int value)
{
    switch (value) {
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_14259bff0

// @f4 0x14259c000
// BSPlatform::GetBNetResult   bsbdkhelpers.cpp:236
namespace f4m_14259c010 {
struct ResultMapping {
    uint64_t serviceCode;
    uint32_t result;
};
struct ResultMap;
extern ResultMapping arrayBNetResultMapping[317];
extern uint32_t DAT_146596990;
extern bool binit;
extern ResultMap mapBNetResultMapping_f;

ResultMapping* std_make_pair(ResultMapping*, const uint64_t&, const uint32_t&);
ResultMapping* std_pair_ctor(ResultMapping*, const ResultMapping*, int);
void BSTStaticHashMap_ctor(ResultMap*);
int atexit_f(void (*)());
void GetBNetResult_2_destroy_mapBNetResultMapping();
void BSTHashMapBase_SetAt(ResultMap*, const uint64_t*, const uint32_t*);
void BSTHashMapBase_GetAt(ResultMap*, const uint64_t*, uint32_t*);

static void InitializeMapping(ResultMapping& dest, uint64_t code, uint32_t value) {
    dest.serviceCode = code;
    dest.result = value;
}

uint32_t BSPlatform_GetBNetResult(uint64_t serviceCode) {
    uint32_t resultValue;
    uint32_t initialized = DAT_146596990;
    if (!(initialized & 1)) {
        DAT_146596990 = initialized |= 1;
        InitializeMapping(arrayBNetResultMapping[0], 0x0000000000000000ull, 0); // Success
        InitializeMapping(arrayBNetResultMapping[1], 0x0001000000000000ull, 4); // Unknown
        InitializeMapping(arrayBNetResultMapping[2], 0x0001000000000001ull, 6); // SystemInactive
        InitializeMapping(arrayBNetResultMapping[3], 0x0001000000000002ull, 3); // InvalidArgument
        InitializeMapping(arrayBNetResultMapping[4], 0x0003000000000000ull, 8); // InvalidURL
        InitializeMapping(arrayBNetResultMapping[5], 0x0003000000000001ull, 9); // UnrecognizedUrlScheme
        InitializeMapping(arrayBNetResultMapping[6], 0x0003000000000002ull, 10); // UnknownMethod
        InitializeMapping(arrayBNetResultMapping[7], 0x0003000000000004ull, 11); // AlreadyConnected
        InitializeMapping(arrayBNetResultMapping[8], 0x0003000000000005ull, 12); // CannotConnect
        InitializeMapping(arrayBNetResultMapping[9], 0x0003000000000006ull, 13); // Timeout
        InitializeMapping(arrayBNetResultMapping[10], 0x0003000000000007ull, 14); // DnsError
        InitializeMapping(arrayBNetResultMapping[11], 0x0003000000000008ull, 15); // Cancelled
        InitializeMapping(arrayBNetResultMapping[12], 0x0002000000000000ull, 16); // ClientError
        InitializeMapping(arrayBNetResultMapping[13], 0x0002000000000001ull, 17); // ServerError
        InitializeMapping(arrayBNetResultMapping[14], 0x0002000000000002ull, 18); // UnknownStatus
        InitializeMapping(arrayBNetResultMapping[15], 0x0002000000000003ull, 19); // UserExpired
        InitializeMapping(arrayBNetResultMapping[16], 0x0004000000000000ull, 109); // BeamOtpRequired
        InitializeMapping(arrayBNetResultMapping[17], 0x0004000000000001ull, 110); // BeamLegalDocumentAcceptanceRequired
        InitializeMapping(arrayBNetResultMapping[18], 0x0004000000000002ull, 111); // BeamOutsideGracePeriod
        InitializeMapping(arrayBNetResultMapping[19], 0x0004000000000003ull, 130); // BeamBadRequest
        InitializeMapping(arrayBNetResultMapping[20], 0x0004000000000004ull, 131); // BeamInvalidJson
        InitializeMapping(arrayBNetResultMapping[21], 0x0004000000000005ull, 132); // BeamMissingJsonParameters
        InitializeMapping(arrayBNetResultMapping[22], 0x0004000000000006ull, 133); // BeamRequiredDataMissing
        InitializeMapping(arrayBNetResultMapping[23], 0x0004000000000007ull, 134); // BeamDataMismatch
        InitializeMapping(arrayBNetResultMapping[24], 0x0004000000000008ull, 135); // BeamApiCommunicationError
        InitializeMapping(arrayBNetResultMapping[25], 0x0004000000000009ull, 136); // BeamUnauthorized
        InitializeMapping(arrayBNetResultMapping[26], 0x000400000000000aull, 137); // BeamInvalidData
        InitializeMapping(arrayBNetResultMapping[27], 0x000400000000000bull, 138); // BeamInvalidAccessToken
        InitializeMapping(arrayBNetResultMapping[28], 0x000400000000000cull, 139); // BeamInvalidOrMissingAccessApiKey
        InitializeMapping(arrayBNetResultMapping[29], 0x000400000000000dull, 140); // BeamInvalidOrMissingServerApiKey
        InitializeMapping(arrayBNetResultMapping[30], 0x000400000000000eull, 141); // BeamInvalidServerApiKeyPermission
        InitializeMapping(arrayBNetResultMapping[31], 0x000400000000000full, 142); // BeamNoServerApiKeyPermission
        InitializeMapping(arrayBNetResultMapping[32], 0x0004000000000010ull, 143); // BeamInvalidServerApiKeyForRemoteAddress
        InitializeMapping(arrayBNetResultMapping[33], 0x0004000000000011ull, 115); // BeamAccountIsGloballyBanned
        InitializeMapping(arrayBNetResultMapping[34], 0x0004000000000012ull, 116); // BeamAccountIsBannedFromProduct
        InitializeMapping(arrayBNetResultMapping[35], 0x0004000000000013ull, 112); // BeamAccountIsNotCoppaCompliant
        InitializeMapping(arrayBNetResultMapping[36], 0x0004000000000014ull, 106); // BeamIncorrectPassword
        InitializeMapping(arrayBNetResultMapping[37], 0x0004000000000015ull, 117); // BeamAccountisBannedFromProductWithExpiration
        InitializeMapping(arrayBNetResultMapping[38], 0x0004000000000016ull, 106); // BeamInvalidCredentials
        InitializeMapping(arrayBNetResultMapping[39], 0x0004000000000017ull, 144); // BeamForbidden
        InitializeMapping(arrayBNetResultMapping[40], 0x0004000000000018ull, 118); // BeamDeviceBlocked
        InitializeMapping(arrayBNetResultMapping[41], 0x0004000000000019ull, 145); // BeamUnknownEndpoint
        InitializeMapping(arrayBNetResultMapping[42], 0x000400000000001aull, 107); // BeamObjectNotFound
        InitializeMapping(arrayBNetResultMapping[43], 0x000400000000001bull, 146); // BeamUnkownAccount
        InitializeMapping(arrayBNetResultMapping[44], 0x000400000000001cull, 147); // BeamMethodNotAllowed
        InitializeMapping(arrayBNetResultMapping[45], 0x000400000000001dull, 148); // BeamConflict
        InitializeMapping(arrayBNetResultMapping[46], 0x000400000000001eull, 149); // BeamObjectAlreadyExists
        InitializeMapping(arrayBNetResultMapping[47], 0x000400000000001full, 119); // BeamUsernameAlreadyTaken
        InitializeMapping(arrayBNetResultMapping[48], 0x0004000000000020ull, 120); // BeamEmailAddressAlreadyTaken
        InitializeMapping(arrayBNetResultMapping[49], 0x0004000000000021ull, 121); // BeamInvalidUsername
        InitializeMapping(arrayBNetResultMapping[50], 0x0004000000000022ull, 122); // BeamInvalidPassword
        InitializeMapping(arrayBNetResultMapping[51], 0x0004000000000023ull, 123); // BeamInvalidEmailAddress
        InitializeMapping(arrayBNetResultMapping[52], 0x0004000000000024ull, 124); // BeamInvalidLegalDocumentIds
        InitializeMapping(arrayBNetResultMapping[53], 0x0004000000000025ull, 125); // BeamInvalidCountry
        InitializeMapping(arrayBNetResultMapping[54], 0x0004000000000026ull, 126); // BeamInvalidCoppaCompliant
        InitializeMapping(arrayBNetResultMapping[55], 0x0004000000000027ull, 127); // BeamInvalidSecretAnswer1
        InitializeMapping(arrayBNetResultMapping[56], 0x0004000000000028ull, 128); // BeamInvalidSecretAnswer2
        InitializeMapping(arrayBNetResultMapping[57], 0x0004000000000029ull, 129); // BeamInvalidLanguage
        InitializeMapping(arrayBNetResultMapping[58], 0x000400000000002aull, 108); // BeamErrorVerifyingExternalAuthentication
        InitializeMapping(arrayBNetResultMapping[59], 0x000400000000002bull, 150); // BeamUnprocessableEntity
        InitializeMapping(arrayBNetResultMapping[60], 0x000400000000002cull, 151); // BeamInvalidObjectData
        InitializeMapping(arrayBNetResultMapping[61], 0x000400000000002dull, 152); // BeamTooManyRequests
        InitializeMapping(arrayBNetResultMapping[62], 0x000400000000002eull, 153); // BeamServerError
        InitializeMapping(arrayBNetResultMapping[63], 0x000400000000002full, 154); // BeamOperationalError
        InitializeMapping(arrayBNetResultMapping[64], 0x0005000000000000ull, 155); // UslMaintenance
        InitializeMapping(arrayBNetResultMapping[65], 0x0005000000000001ull, 156); // UslServiceDisabled
        InitializeMapping(arrayBNetResultMapping[66], 0x0005000000000002ull, 157); // UslParameterInvalidOrMissing
        InitializeMapping(arrayBNetResultMapping[67], 0x0005000000000003ull, 158); // UslProfanityOrInvalidHeaderOrParameter
        InitializeMapping(arrayBNetResultMapping[68], 0x0005000000000004ull, 159); // UslInvalidInputReceived
        InitializeMapping(arrayBNetResultMapping[69], 0x0005000000000005ull, 160); // UslSyntaxErrorInJson
        InitializeMapping(arrayBNetResultMapping[70], 0x0005000000000006ull, 161); // UslInvalidUrl
        InitializeMapping(arrayBNetResultMapping[71], 0x0005000000000007ull, 162); // UslServiceRateExceeded
        InitializeMapping(arrayBNetResultMapping[72], 0x0005000000000008ull, 163); // UslUserRateExceeded
        InitializeMapping(arrayBNetResultMapping[73], 0x0005000000000009ull, 164); // UslInternalOrCommunicationError
        InitializeMapping(arrayBNetResultMapping[74], 0x000500000000000full, 165); // UslInvalidCaptcha
        InitializeMapping(arrayBNetResultMapping[75], 0x0007000000000001ull, 166); // UgcInvalidToken
        InitializeMapping(arrayBNetResultMapping[76], 0x0007000000000002ull, 167); // UgcMaximumMediaReached
        InitializeMapping(arrayBNetResultMapping[77], 0x0007000000000003ull, 168); // UgcInsufficientDataProvidedToInitiateUpload
        InitializeMapping(arrayBNetResultMapping[78], 0x0007000000000004ull, 169); // UgcUploadAlreadyInProgressForContent
        InitializeMapping(arrayBNetResultMapping[79], 0x0007000000000005ull, 170); // UgcUploadNotStartedForContent
        InitializeMapping(arrayBNetResultMapping[80], 0x0007000000000006ull, 171); // UgcUploadedPartCountNotMatchExpectedCount
        InitializeMapping(arrayBNetResultMapping[81], 0x0007000000000007ull, 172); // UgcChecksumFailure
        InitializeMapping(arrayBNetResultMapping[82], 0x0007000000000008ull, 173); // UgcInvalidActionOnNonActiveUpload
        InitializeMapping(arrayBNetResultMapping[83], 0x0007000000000009ull, 174); // UgcValidationError
        InitializeMapping(arrayBNetResultMapping[84], 0x000700000000000aull, 175); // UgcModDataBackendUploadError
        InitializeMapping(arrayBNetResultMapping[85], 0x000700000000000bull, 176); // UgcImageOrMediaBackendUploadError
        InitializeMapping(arrayBNetResultMapping[86], 0x000700000000000cull, 177); // UgcFileReconstructionFailed
        InitializeMapping(arrayBNetResultMapping[87], 0x000700000000000dull, 178); // UgcRequestInvalid
        InitializeMapping(arrayBNetResultMapping[88], 0x000700000000000eull, 179); // UgcUserNotAllowedToAccessContent
        InitializeMapping(arrayBNetResultMapping[89], 0x000700000000000full, 180); // UgcContentNameIsNotUnique
        InitializeMapping(arrayBNetResultMapping[90], 0x0007000000000010ull, 181); // UgcUserNotAllowedToAccessUserInfo
        InitializeMapping(arrayBNetResultMapping[91], 0x0007000000000011ull, 182); // UgcContentDoesNotExist
        InitializeMapping(arrayBNetResultMapping[92], 0x0007000000000012ull, 183); // UgcUserDoesNotExist
        InitializeMapping(arrayBNetResultMapping[93], 0x0007000000000013ull, 184); // UgcContentOrSubscriptionDoesNotExist
        InitializeMapping(arrayBNetResultMapping[94], 0x0007000000000014ull, 185); // UgcUserAlreadySubscribedToContent
        InitializeMapping(arrayBNetResultMapping[95], 0x0007000000000015ull, 186); // UgcUserNotSubscribedToContent
        InitializeMapping(arrayBNetResultMapping[96], 0x0007000000000016ull, 187); // UgcUserNotAllowedToCreateContent
        InitializeMapping(arrayBNetResultMapping[97], 0x0007000000000017ull, 188); // UgcUsernameOrEmailAddressAlreadyInUse
        InitializeMapping(arrayBNetResultMapping[98], 0x0007000000000018ull, 189); // UgcAccountCreationNotAllowed
        InitializeMapping(arrayBNetResultMapping[99], 0x0007000000000019ull, 190); // UgcUserNotAllowedToCreateAccounts
        InitializeMapping(arrayBNetResultMapping[100], 0x000700000000001aull, 191); // UgcUserNotAllowedToManageSubscriptions
        InitializeMapping(arrayBNetResultMapping[101], 0x000700000000001bull, 192); // UgcSubscriptioAlreadyExistsOrMaxSubscriptionReached
        InitializeMapping(arrayBNetResultMapping[102], 0x000700000000001cull, 193); // UgcUserNotAllowedToManageProperties
        InitializeMapping(arrayBNetResultMapping[103], 0x000700000000001dull, 194); // UgcUserNotAllowedToGetNotifications
        InitializeMapping(arrayBNetResultMapping[104], 0x000700000000001eull, 195); // UgcInboxDoesNotExist
        InitializeMapping(arrayBNetResultMapping[105], 0x000700000000001full, 196); // UgcUserNotAllowedTomarkNotificationAsRead
        InitializeMapping(arrayBNetResultMapping[106], 0x0007000000000020ull, 197); // UgcNotificationDoesNotExist
        InitializeMapping(arrayBNetResultMapping[107], 0x0007000000000021ull, 198); // UgcAddReleaseNotesBadRequest
        InitializeMapping(arrayBNetResultMapping[108], 0x0007000000000022ull, 199); // UgcAddReleaseNotesUnauthorized
        InitializeMapping(arrayBNetResultMapping[109], 0x0007000000000023ull, 200); // UgcAddReleaseNotesNotFound
        InitializeMapping(arrayBNetResultMapping[110], 0x0007000000000024ull, 201); // UgcGetReleaseNotesBadRequest
        InitializeMapping(arrayBNetResultMapping[111], 0x0007000000000025ull, 202); // UgcGetReleaseNotesUnauthorized
        InitializeMapping(arrayBNetResultMapping[112], 0x0007000000000026ull, 203); // UgcGetReleaseNotesNotFound
        InitializeMapping(arrayBNetResultMapping[113], 0x0007000000000027ull, 204); // UgcMediaEditBadRequest
        InitializeMapping(arrayBNetResultMapping[114], 0x0007000000000028ull, 205); // UgcMediaEditUnauthorized
        InitializeMapping(arrayBNetResultMapping[115], 0x0007000000000029ull, 206); // UgcMediaEditNotFound
        InitializeMapping(arrayBNetResultMapping[116], 0x000700000000002aull, 207); // UgcFollowContentBadRequest
        InitializeMapping(arrayBNetResultMapping[117], 0x000700000000002bull, 208); // UgcFollowContentUnauthorized
        InitializeMapping(arrayBNetResultMapping[118], 0x000700000000002cull, 209); // UgcFollowContentNotFound
        InitializeMapping(arrayBNetResultMapping[119], 0x000700000000002dull, 210); // UgcUnfollowContentBadRequest
        InitializeMapping(arrayBNetResultMapping[120], 0x000700000000002eull, 211); // UgcUnfollowContentUnauthorized
        InitializeMapping(arrayBNetResultMapping[121], 0x000700000000002full, 212); // UgcUnfollowContentNotFound
        InitializeMapping(arrayBNetResultMapping[122], 0x0007000000000030ull, 213); // UgcListFollowedContentBadRequest
        InitializeMapping(arrayBNetResultMapping[123], 0x0007000000000031ull, 214); // UgcListFollowedContentUnauthorized
        InitializeMapping(arrayBNetResultMapping[124], 0x0007000000000032ull, 215); // UgcListFollowedContentNotFound
        InitializeMapping(arrayBNetResultMapping[125], 0x0007000000000033ull, 216); // UgcFollowAuthorBadRequest
        InitializeMapping(arrayBNetResultMapping[126], 0x0007000000000034ull, 217); // UgcFollowAuthorUnauthorized
        InitializeMapping(arrayBNetResultMapping[127], 0x0007000000000035ull, 218); // UgcFollowAuthorNotFound
        InitializeMapping(arrayBNetResultMapping[128], 0x0007000000000036ull, 219); // UgcUserAlreadyFollowingAuthor
        InitializeMapping(arrayBNetResultMapping[129], 0x0007000000000037ull, 220); // UgcUnfollowAuthorBadRequest
        InitializeMapping(arrayBNetResultMapping[130], 0x0007000000000038ull, 221); // UgcUnfollowAuthorUnauthorized
        InitializeMapping(arrayBNetResultMapping[131], 0x0007000000000039ull, 222); // UgcUnfollowAuthorNotFound
        InitializeMapping(arrayBNetResultMapping[132], 0x000700000000003aull, 223); // UgcUserNotFollowingAuthor
        InitializeMapping(arrayBNetResultMapping[133], 0x000700000000003bull, 224); // UgcListFollowedAuthorBadRequest
        InitializeMapping(arrayBNetResultMapping[134], 0x000700000000003cull, 225); // UgcListFollowedAuthorUnauthorized
        InitializeMapping(arrayBNetResultMapping[135], 0x000700000000003dull, 226); // UgcListFollowedAuthorNotFound
        InitializeMapping(arrayBNetResultMapping[136], 0x000700000000003eull, 227); // UgcRateContentBadRequest
        InitializeMapping(arrayBNetResultMapping[137], 0x000700000000003full, 228); // UgcRateContentUnauthorized
        InitializeMapping(arrayBNetResultMapping[138], 0x0007000000000040ull, 229); // UgcRateContentNotFound
        InitializeMapping(arrayBNetResultMapping[139], 0x0007000000000041ull, 230); // UgcGetRatingBadRequest
        InitializeMapping(arrayBNetResultMapping[140], 0x0007000000000042ull, 231); // UgcGetRatingUnauthorized
        InitializeMapping(arrayBNetResultMapping[141], 0x0007000000000043ull, 232); // UgcGetRatingNotFound
        InitializeMapping(arrayBNetResultMapping[142], 0x0007000000000044ull, 233); // UgcCreateNotificationBadRequest
        InitializeMapping(arrayBNetResultMapping[143], 0x0007000000000045ull, 234); // UgcCreateNotificationUnauthorized
        InitializeMapping(arrayBNetResultMapping[144], 0x0007000000000046ull, 235); // UgcCreateNotificationNotFound
        InitializeMapping(arrayBNetResultMapping[145], 0x0007000000000047ull, 236); // UgcGetNotificationsBadRequest
        InitializeMapping(arrayBNetResultMapping[146], 0x0007000000000048ull, 237); // UgcGetNotificationsUnauthorized
        InitializeMapping(arrayBNetResultMapping[147], 0x0007000000000049ull, 238); // UgcGetNotificationsNotFound
        InitializeMapping(arrayBNetResultMapping[148], 0x000700000000004aull, 239); // UgcReadNotificationBadRequest
        ResultMapping entry = {0x000700000000004bull, 240};
        std_pair_ctor(&arrayBNetResultMapping[149], &entry, 0);
        uint64_t serviceValue;
        const auto constructMapping = [&](size_t index, uint64_t code, uint32_t result) {
            resultValue = result;
            serviceValue = code;
            std_pair_ctor(&arrayBNetResultMapping[index], std_make_pair(&entry, serviceValue, resultValue), 0);
        };
        constructMapping(150, 0x000700000000004cull, 241);
        constructMapping(151, 0x000700000000004dull, 242);
        constructMapping(152, 0x000700000000004eull, 243);
        constructMapping(153, 0x000700000000004full, 244);
        constructMapping(154, 0x0007000000000050ull, 245);
        constructMapping(155, 0x0007000000000051ull, 246);
        constructMapping(156, 0x0007000000000052ull, 247);
        constructMapping(157, 0x0007000000000053ull, 248);
        constructMapping(158, 0x0007000000000054ull, 249);
        constructMapping(159, 0x0007000000000055ull, 250);
        constructMapping(160, 0x0007000000000056ull, 251);
        constructMapping(161, 0x0007000000000057ull, 252);
        constructMapping(162, 0x0007000000000058ull, 253);
        constructMapping(163, 0x0007000000000059ull, 254);
        constructMapping(164, 0x000700000000005aull, 255);
        constructMapping(165, 0x000700000000005bull, 256);
        constructMapping(166, 0x000700000000005cull, 257);
        constructMapping(167, 0x000700000000005dull, 258);
        constructMapping(168, 0x000700000000005eull, 259);
        constructMapping(169, 0x000700000000005full, 261);
        constructMapping(170, 0x0007000000000060ull, 260);
        constructMapping(171, 0x0007000000000061ull, 262);
        constructMapping(172, 0x0007000000000062ull, 263);
        constructMapping(173, 0x0007000000000063ull, 265);
        constructMapping(174, 0x0007000000000064ull, 266);
        constructMapping(175, 0x0007000000000065ull, 267);
        constructMapping(176, 0x0007000000000066ull, 264);
        constructMapping(177, 0x000c000000000000ull, 283);
        constructMapping(178, 0x000c000000000001ull, 284);
        constructMapping(179, 0x000c000000000002ull, 285);
        constructMapping(180, 0x000c000000000003ull, 286);
        constructMapping(181, 0x000c000000000004ull, 287);
        constructMapping(182, 0x000c000000000005ull, 288);
        constructMapping(183, 0x000c000000000006ull, 289);
        constructMapping(184, 0x000c000000000007ull, 290);
        constructMapping(185, 0x000c000000000008ull, 291);
        constructMapping(186, 0x000c000000000009ull, 292);
        constructMapping(187, 0x000f000000000000ull, 296);
        constructMapping(188, 0x000f000000000001ull, 297);
        constructMapping(189, 0x000f000000000002ull, 298);
        constructMapping(190, 0x000f000000000003ull, 299);
        constructMapping(191, 0x0010000000000000ull, 300);
        constructMapping(192, 0x0010000000000001ull, 301);
        constructMapping(193, 0x0011000000000000ull, 302);
        constructMapping(194, 0x0011000000000001ull, 303);
        constructMapping(195, 0x0011000000000002ull, 304);
        constructMapping(196, 0x0011000000000003ull, 305);
        constructMapping(197, 0x0011000000000004ull, 306);
        constructMapping(198, 0x0011000000000005ull, 307);
        constructMapping(199, 0x0011000000000006ull, 308);
        constructMapping(200, 0x0011000000000007ull, 309);
        constructMapping(201, 0x0012000000000000ull, 310);
        constructMapping(202, 0x0012000000000001ull, 311);
        constructMapping(203, 0x0012000000000002ull, 312);
        constructMapping(204, 0x0012000000000003ull, 313);
        constructMapping(205, 0x0012000000000004ull, 314);
        constructMapping(206, 0x0012000000000005ull, 315);
        constructMapping(207, 0x0012000000000006ull, 316);
        constructMapping(208, 0x0012000000000007ull, 317);
        constructMapping(209, 0x0012000000000008ull, 318);
        constructMapping(210, 0x0012000000000009ull, 319);
        constructMapping(211, 0x001200000000000aull, 320);
        constructMapping(212, 0x001200000000000bull, 321);
        constructMapping(213, 0x0007000000000067ull, 268);
        constructMapping(214, 0x0002000000000005ull, 269);
        constructMapping(215, 0x0002000000000006ull, 270);
        constructMapping(216, 0x0007000000000068ull, 271);
        constructMapping(217, 0x0007000000000069ull, 272);
        constructMapping(218, 0x0017000000000000ull, 275);
        constructMapping(219, 0x0017000000000002ull, 276);
        constructMapping(220, 0x0017000000000003ull, 277);
        constructMapping(221, 0x0017000000000004ull, 278);
        constructMapping(222, 0x0017000000000005ull, 279);
        constructMapping(223, 0x0017000000000006ull, 280);
        constructMapping(224, 0x0001000000000006ull, 1);
        constructMapping(225, 0x001e000000000000ull, 293);
        constructMapping(226, 0x0001000000000003ull, 322);
        constructMapping(227, 0x0001000000000004ull, 323);
        constructMapping(228, 0x0001000000000005ull, 324);
        constructMapping(229, 0x001a000000000000ull, 63);
        constructMapping(230, 0x001a000000000001ull, 64);
        constructMapping(231, 0x001a000000000002ull, 65);
        constructMapping(232, 0x001a000000000003ull, 66);
        constructMapping(233, 0x001a000000000004ull, 67);
        constructMapping(234, 0x001a000000000005ull, 68);
        constructMapping(235, 0x001b000000000000ull, 20);
        constructMapping(236, 0x001b000000000001ull, 21);
        constructMapping(237, 0x001b000000000002ull, 22);
        constructMapping(238, 0x001b000000000003ull, 23);
        constructMapping(239, 0x001b000000000004ull, 24);
        constructMapping(240, 0x001b000000000005ull, 25);
        constructMapping(241, 0x001b000000000006ull, 26);
        constructMapping(242, 0x001b000000000007ull, 27);
        constructMapping(243, 0x001b000000000008ull, 28);
        constructMapping(244, 0x001b000000000009ull, 29);
        constructMapping(245, 0x001b00000000000aull, 30);
        constructMapping(246, 0x001b00000000000bull, 31);
        constructMapping(247, 0x001b00000000000cull, 32);
        constructMapping(248, 0x001b00000000000dull, 33);
        constructMapping(249, 0x001b00000000000eull, 34);
        constructMapping(250, 0x001b00000000000full, 35);
        constructMapping(251, 0x001b000000000010ull, 36);
        constructMapping(252, 0x001b000000000011ull, 37);
        constructMapping(253, 0x001b000000000012ull, 38);
        constructMapping(254, 0x001b000000000013ull, 39);
        constructMapping(255, 0x001b000000000014ull, 40);
        constructMapping(256, 0x001b000000000015ull, 41);
        constructMapping(257, 0x001b000000000016ull, 42);
        constructMapping(258, 0x001b000000000017ull, 43);
        constructMapping(259, 0x001b000000000018ull, 44);
        constructMapping(260, 0x001b000000000019ull, 45);
        constructMapping(261, 0x001b00000000001aull, 46);
        constructMapping(262, 0x001b00000000001bull, 47);
        constructMapping(263, 0x001b00000000001cull, 48);
        constructMapping(264, 0x001b00000000001dull, 49);
        constructMapping(265, 0x001b00000000001eull, 50);
        constructMapping(266, 0x001b00000000001full, 51);
        constructMapping(267, 0x001b000000000020ull, 52);
        constructMapping(268, 0x001b000000000021ull, 53);
        constructMapping(269, 0x001b000000000022ull, 54);
        constructMapping(270, 0x001b000000000023ull, 55);
        constructMapping(271, 0x001b000000000024ull, 56);
        constructMapping(272, 0x001b000000000025ull, 57);
        constructMapping(273, 0x001b000000000026ull, 58);
        constructMapping(274, 0x001b000000000027ull, 59);
        constructMapping(275, 0x001b000000000028ull, 60);
        constructMapping(276, 0x001b000000000029ull, 61);
        constructMapping(277, 0x001b00000000002aull, 62);
        constructMapping(278, 0x001e000000000001ull, 294);
        constructMapping(279, 0x001e000000000002ull, 295);
        constructMapping(280, 0x001f000000000001ull, 69);
        constructMapping(281, 0x001f000000000002ull, 70);
        constructMapping(282, 0x001f000000000003ull, 71);
        constructMapping(283, 0x001f000000000004ull, 72);
        constructMapping(284, 0x001f000000000007ull, 73);
        constructMapping(285, 0x001f000000000008ull, 74);
        constructMapping(286, 0x001f000000000009ull, 75);
        constructMapping(287, 0x001f00000000000aull, 76);
        constructMapping(288, 0x001f00000000000bull, 77);
        constructMapping(289, 0x001f00000000000cull, 78);
        constructMapping(290, 0x001f00000000000dull, 79);
        constructMapping(291, 0x001f00000000000eull, 80);
        constructMapping(292, 0x001f00000000000full, 81);
        constructMapping(293, 0x001f000000000010ull, 82);
        constructMapping(294, 0x001f000000000012ull, 83);
        constructMapping(295, 0x001f000000000013ull, 84);
        constructMapping(296, 0x001f000000000014ull, 85);
        constructMapping(297, 0x0021000000000009ull, 86);
        constructMapping(298, 0x002100000000000aull, 87);
        constructMapping(299, 0x002100000000000cull, 88);
        constructMapping(300, 0x002100000000001cull, 89);
        constructMapping(301, 0x002100000000001dull, 90);
        constructMapping(302, 0x002100000000002full, 91);
        constructMapping(303, 0x0021000000000030ull, 92);
        constructMapping(304, 0x0021000000000031ull, 93);
        constructMapping(305, 0x0021000000000032ull, 94);
        constructMapping(306, 0x0021000000000033ull, 95);
        constructMapping(307, 0x0021000000000034ull, 96);
        constructMapping(308, 0x0021000000000035ull, 97);
        constructMapping(309, 0x0021000000000036ull, 98);
        constructMapping(310, 0x0021000000000037ull, 99);
        constructMapping(311, 0x0021000000000038ull, 100);
        constructMapping(312, 0x0021000000000039ull, 101);
        constructMapping(313, 0x002100000000003aull, 102);
        constructMapping(314, 0x002100000000003bull, 103);
        constructMapping(315, 0x002100000000003cull, 104);
        constructMapping(316, 0x002100000000003dull, 105);
    }
    if (!(initialized & 2)) {
        DAT_146596990 = initialized | 2;
        BSTStaticHashMap_ctor(&mapBNetResultMapping_f);
        atexit_f(GetBNetResult_2_destroy_mapBNetResultMapping);
    }
    if (!binit) {
        binit = true;
        for (size_t index = 0; index < 317; ++index) {
            const ResultMapping &entry = arrayBNetResultMapping[index];
            BSTHashMapBase_SetAt(&mapBNetResultMapping_f, &entry.serviceCode, &entry.result);
        }
    }
    resultValue = 4;
    BSTHashMapBase_GetAt(&mapBNetResultMapping_f, &serviceCode, &resultValue);
    return resultValue;
}
}   // namespace f4m_14259c010

// @f4 0x14259f510
// BSPlatform::GetBNetExtServerStatus   bsbdkhelpers.cpp:191
namespace f4m_14259f520 {
// Returns 0 for 0, 1 for 1, and 2 for anything else.  src: reasoned name
// What the values stand for is not known yet.
int ClampToThreeStates(int value)
{
    switch (value) {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return 2;
    }
}
}   // namespace f4m_14259f520

// @f4 0x14259f530
// BSPlatform::GetProductName   bsbdkhelpers.cpp:208
namespace f4m_14259f540 {
extern void* DAT_1438b0988;

void* BSPlatform_GetProductName()
{
    return DAT_1438b0988;
}
}   // namespace f4m_14259f540

// @f4 0x14259f540
// BSPlatform::GetVirtualCurrencyId   bsbdkhelpers.cpp:217
namespace f4m_14259f550 {
extern void* DAT_1438b0990;

void* BSPlatform_GetVirtualCurrencyId()
{
    return DAT_1438b0990;
}
}   // namespace f4m_14259f550

// @f4 0x14259f550
// BSPlatform::GetCurrentPlatform   bsbdkhelpers.cpp:226
namespace f4m_14259f560 {
extern uint32_t bnet_GetCurrentPlatform(const void *source);
// src: reasoned mapping from an external status to the compact local state.
uint32_t MapExternalStatus(const void *source) {
  switch (bnet_GetCurrentPlatform(source)) {
    case 1: return 2;
    case 2: return 1;
    case 3: return 0;
    default: return 0;
  }
}
}   // namespace f4m_14259f560

// @f4 0x14259f590
// BSPlatform::GetBNetResultString   bsbdkhelpers.cpp:615
namespace f4m_14259f5a0 {
struct ResultName { uint32_t code; const char* name; };
struct NameTable;
typedef ResultName* (*NameConstructor)(ResultName*, const uint32_t&, const char*);
extern ResultName arrayBNetResultMapping_2[324];
extern uint32_t DAT_14659ae10;
extern bool binit_2;
extern NameTable mapBNetResultMapping_2;
void BSTStaticHashMap_ctor_2(NameTable*);
void GetBNetResultString_2_destroy_mapBNetResultMapping();
int atexit_f(void (*)());
void BSTHashMapBase_SetAt_2(NameTable*, const uint32_t*, const char* const*);
void BSTHashMapBase_GetAt_2(NameTable*, const uint32_t*, const char**);
ResultName* std_pair_ctor_2(ResultName*, const ResultName*, int);
ResultName* std_make_pair_2(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_3(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_4(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_5(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_6(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_7(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_8(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_9(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_10(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_11(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_12(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_13(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_14(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_15(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_16(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_17(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_18(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_19(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_20(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_21(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_22(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_23(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_24(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_25(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_26(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_27(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_28(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_29(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_30(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_31(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_32(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_33(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_34(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_35(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_36(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_37(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_38(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_39(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_40(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_41(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_42(ResultName*, const uint32_t&, const char*);

static void SetName(ResultName& entry, uint32_t code, const char* name) {
    entry.code = code;
    entry.name = name;
}

static const char* FindName(NameTable* table, const uint32_t& code, const char* fallback) {
    BSTHashMapBase_GetAt_2(table, &code, &fallback);
    return fallback;
}

const char* BSPlatform_GetBNetResultString(uint32_t resultCode) {
    uint32_t initialized = DAT_14659ae10;
    if (!(initialized & 1)) {
        DAT_14659ae10 = initialized |= 1;
        SetName(arrayBNetResultMapping_2[0], 0, "BNET_SUCCESS");
        SetName(arrayBNetResultMapping_2[1], 1, "BNET_IN_PROGRESS");
        SetName(arrayBNetResultMapping_2[2], 2, "BNET_INVALID_REQUEST_ID");
        SetName(arrayBNetResultMapping_2[3], 3, "BNET_INVALID_ARGUMENT");
        SetName(arrayBNetResultMapping_2[4], 4, "BNET_UNKNOWN_ERROR");
        SetName(arrayBNetResultMapping_2[5], 5, "BNET_NOT_ENABLED");
        SetName(arrayBNetResultMapping_2[6], 6, "BNET_NOT_INITIALIZED");
        SetName(arrayBNetResultMapping_2[7], 7, "BNET_NOT_LOGGED_IN");
        SetName(arrayBNetResultMapping_2[8], 8, "BNET_INVALID_URL");
        SetName(arrayBNetResultMapping_2[9], 9, "BNET_UNRECOGNIZED_URL_SCHEME");
        SetName(arrayBNetResultMapping_2[10], 10, "BNET_UNKNOWN_METHOD");
        SetName(arrayBNetResultMapping_2[11], 11, "BNET_ALREADY_CONNECTED");
        SetName(arrayBNetResultMapping_2[12], 12, "BNET_CANNOT_CONNECT");
        SetName(arrayBNetResultMapping_2[13], 13, "BNET_TIMEOUT");
        SetName(arrayBNetResultMapping_2[14], 14, "BNET_DNS_ERROR");
        SetName(arrayBNetResultMapping_2[15], 15, "BNET_CANCELLED");
        SetName(arrayBNetResultMapping_2[16], 16, "BNET_CLIENT_ERROR");
        SetName(arrayBNetResultMapping_2[17], 17, "BNET_SERVER_ERROR");
        SetName(arrayBNetResultMapping_2[18], 18, "BNET_UNKNOWN_HTTP_STATUS");
        SetName(arrayBNetResultMapping_2[19], 19, "BNET_USER_EXPIRED");
        SetName(arrayBNetResultMapping_2[20], 20, "BNET_WINHTTP_OUT_OF_HANDLES");
        SetName(arrayBNetResultMapping_2[21], 21, "BNET_WINHTTP_INTERNAL_ERROR");
        SetName(arrayBNetResultMapping_2[22], 22, "BNET_WINHTTP_INVALID_OPTION");
        SetName(arrayBNetResultMapping_2[23], 23, "BNET_WINHTTP_OPTION_NOT_SETTABLE");
        SetName(arrayBNetResultMapping_2[24], 24, "BNET_WINHTTP_SHUTDOWN");
        SetName(arrayBNetResultMapping_2[25], 25, "BNET_WINHTTP_LOGIN_FAILURE");
        SetName(arrayBNetResultMapping_2[26], 26, "BNET_WINHTTP_INCORRECT_HANDLE_TYPE");
        SetName(arrayBNetResultMapping_2[27], 27, "BNET_WINHTTP_INCORRECT_HANDLE_STATE");
        SetName(arrayBNetResultMapping_2[28], 28, "BNET_WINHTTP_CONNECTION_ERROR");
        SetName(arrayBNetResultMapping_2[29], 29, "BNET_WINHTTP_RESEND_REQUEST");
        SetName(arrayBNetResultMapping_2[30], 30, "BNET_WINHTTP_CLIENT_AUTH_CERT_NEEDED");
        SetName(arrayBNetResultMapping_2[31], 31, "BNET_WINHTTP_CANNOT_CALL_BEFORE_OPEN");
        SetName(arrayBNetResultMapping_2[32], 32, "BNET_WINHTTP_CANNOT_CALL_BEFORE_SEND");
        SetName(arrayBNetResultMapping_2[33], 33, "BNET_WINHTTP_CANNOT_CALL_AFTER_SEND");
        SetName(arrayBNetResultMapping_2[34], 34, "BNET_WINHTTP_CANNOT_CALL_AFTER_OPEN");
        SetName(arrayBNetResultMapping_2[35], 35, "BNET_WINHTTP_HEADER_NOT_FOUND");
        SetName(arrayBNetResultMapping_2[36], 36, "BNET_WINHTTP_INVALID_SERVER_RESPONSE");
        SetName(arrayBNetResultMapping_2[37], 37, "BNET_WINHTTP_INVALID_HEADER");
        SetName(arrayBNetResultMapping_2[38], 38, "BNET_WINHTTP_INVALID_QUERY_REQUEST");
        SetName(arrayBNetResultMapping_2[39], 39, "BNET_WINHTTP_HEADER_ALREADY_EXISTS");
        SetName(arrayBNetResultMapping_2[40], 40, "BNET_WINHTTP_REDIRECT_FAILED");
        SetName(arrayBNetResultMapping_2[41], 41, "BNET_WINHTTP_AUTO_PROXY_SERVICE_ERROR");
        SetName(arrayBNetResultMapping_2[42], 42, "BNET_WINHTTP_BAD_AUTO_PROXY_SCRIPT");
        SetName(arrayBNetResultMapping_2[43], 43, "BNET_WINHTTP_UNABLE_TO_DOWNLOAD_SCRIPT");
        SetName(arrayBNetResultMapping_2[44], 44, "BNET_WINHTTP_UNHANDLED_SCRIPT_TYPE");
        SetName(arrayBNetResultMapping_2[45], 45, "BNET_WINHTTP_SCRIPT_EXECUTION_ERROR");
        SetName(arrayBNetResultMapping_2[46], 46, "BNET_WINHTTP_NOT_INITIALIZED");
        SetName(arrayBNetResultMapping_2[47], 47, "BNET_WINHTTP_SECURE_FAILURE");
        SetName(arrayBNetResultMapping_2[48], 48, "BNET_WINHTTP_SECURE_CERT_DATE_INVALID");
        SetName(arrayBNetResultMapping_2[49], 49, "BNET_WINHTTP_SECURE_CERT_CN_INVALID");
        SetName(arrayBNetResultMapping_2[50], 50, "BNET_WINHTTP_SECURE_INVALID_CA");
        SetName(arrayBNetResultMapping_2[51], 51, "BNET_WINHTTP_SECURE_CERT_REV_FAILED");
        SetName(arrayBNetResultMapping_2[52], 52, "BNET_WINHTTP_SECURE_CHANNEL_ERROR");
        SetName(arrayBNetResultMapping_2[53], 53, "BNET_WINHTTP_SECURE_INVALID_CERT");
        SetName(arrayBNetResultMapping_2[54], 54, "BNET_WINHTTP_SECURE_CERT_REVOKED");
        SetName(arrayBNetResultMapping_2[55], 55, "BNET_WINHTTP_SECURE_CERT_WRONG_USAGE");
        SetName(arrayBNetResultMapping_2[56], 56, "BNET_WINHTTP_AUTO_DETECTION_FAILED");
        SetName(arrayBNetResultMapping_2[57], 57, "BNET_WINHTTP_HEADER_COUNT_EXCEEDED");
        SetName(arrayBNetResultMapping_2[58], 58, "BNET_WINHTTP_HEADER_SIZE_OVERFLOW");
        SetName(arrayBNetResultMapping_2[59], 59, "BNET_WINHTTP_CHUNKED_ENCODING_HEADER_SIZE_OVERFLOW");
        SetName(arrayBNetResultMapping_2[60], 60, "BNET_WINHTTP_RESPONSE_DRAIN_OVERFLOW");
        SetName(arrayBNetResultMapping_2[61], 61, "BNET_WINHTTP_CLIENT_CERT_NO_PRIVATE_KEY");
        SetName(arrayBNetResultMapping_2[62], 62, "BNET_WINHTTP_CLIENT_CERT_NO_ACCESS_KEY");
        SetName(arrayBNetResultMapping_2[63], 63, "BNET_INTERNAL_WINDOWS_NOT_ENOUGH_MEMORY");
        SetName(arrayBNetResultMapping_2[64], 64, "BNET_INTERNAL_WINDOWS_INSUFFICIENT_BUFFER");
        SetName(arrayBNetResultMapping_2[65], 65, "BNET_INTERNAL_WINDOWS_INVALID_HANDLE");
        SetName(arrayBNetResultMapping_2[66], 66, "BNET_INTERNAL_WINDOWS_NO_MORE_FILES");
        SetName(arrayBNetResultMapping_2[67], 67, "BNET_INTERNAL_WINDOWS_NO_MORE_ITEMS");
        SetName(arrayBNetResultMapping_2[68], 68, "BNET_INTERNAL_WINDOWS_NOT_SUPPORTED");
        SetName(arrayBNetResultMapping_2[69], 69, "BNET_XB1_UNEXPECTED");
        SetName(arrayBNetResultMapping_2[70], 70, "BNET_XB1_FAIL");
        SetName(arrayBNetResultMapping_2[71], 71, "BNET_XB1_INVALID_ARGUMENT");
        SetName(arrayBNetResultMapping_2[72], 72, "BNET_XB1_ACCESS_DENIED");
        SetName(arrayBNetResultMapping_2[73], 73, "BNET_XB1_NO_SESSION");
        SetName(arrayBNetResultMapping_2[74], 74, "BNET_XB1_DATA_NOT_AVAILABLE");
        SetName(arrayBNetResultMapping_2[75], 75, "BNET_XB1_DOWNLOAD_FAILURE");
        SetName(arrayBNetResultMapping_2[76], 76, "BNET_XB1_AUTHENTICATION_REQUIRED");
        SetName(arrayBNetResultMapping_2[77], 77, "BNET_XB1_NO_VALID_MEDIA");
        SetName(arrayBNetResultMapping_2[78], 78, "BNET_XB1_INVALID_REQUEST");
        SetName(arrayBNetResultMapping_2[79], 79, "BNET_XB1_UNKNOWN_PROTOCOL");
        SetName(arrayBNetResultMapping_2[80], 80, "BNET_XB1_SECURITY_PROBLEM");
        SetName(arrayBNetResultMapping_2[81], 81, "BNET_XB1_CANNOT_LOAD_DATA");
        SetName(arrayBNetResultMapping_2[82], 82, "BNET_XB1_CANNOT_INSTANTIATE_OBJECT");
        SetName(arrayBNetResultMapping_2[83], 83, "BNET_XB1_INVALID_CERTIFICATE");
        SetName(arrayBNetResultMapping_2[84], 84, "BNET_XB1_REDIRECT_FAILED");
        SetName(arrayBNetResultMapping_2[85], 85, "BNET_XB1_REDIRECT_TO_DIR");
        SetName(arrayBNetResultMapping_2[86], 86, "BNET_PS4_NET_BAD_F");
        SetName(arrayBNetResultMapping_2[87], 87, "BNET_PS4_NET_NOT_EMPTY");
        SetName(arrayBNetResultMapping_2[88], 88, "BNET_PS4_NET_INVAL");
        SetName(arrayBNetResultMapping_2[89], 89, "BNET_PS4_NET_FILE");
        SetName(arrayBNetResultMapping_2[90], 90, "BNET_PS4_NET_NAME_TOO_LONG");
        SetName(arrayBNetResultMapping_2[91], 91, "BNET_PS4_SSL_OUT_OF_SIZE");
        SetName(arrayBNetResultMapping_2[92], 92, "BNET_PS4_HTTP_ALREADY_INIT");
        SetName(arrayBNetResultMapping_2[93], 93, "BNET_PS4_HTTP_BEFORE_INIT");
        SetName(arrayBNetResultMapping_2[94], 94, "BNET_PS4_HTTP_BUSY");
        SetName(arrayBNetResultMapping_2[95], 95, "BNET_PS4_HTTP_INVALID_ID");
        SetName(arrayBNetResultMapping_2[96], 96, "BNET_PS4_HTTP_INVALID_VERSION");
        SetName(arrayBNetResultMapping_2[97], 97, "BNET_PS4_HTTP_SSL");
        SetName(arrayBNetResultMapping_2[98], 98, "BNET_PS4_HTTP_AGAIN");
        SetName(arrayBNetResultMapping_2[99], 99, "BNET_PS4_HTTP_PROXY");
        SetName(arrayBNetResultMapping_2[100], 100, "BNET_PS4_HTTP_OUT_OF_SIZE");
        SetName(arrayBNetResultMapping_2[101], 101, "BNET_PS4_HTTP_INVALID_VALUE");
        SetName(arrayBNetResultMapping_2[102], 102, "BNET_PS4_HTTP_INVALID_CERT");
        SetName(arrayBNetResultMapping_2[103], 103, "BNET_PS4_HTTP_BEFORE_SEND");
        SetName(arrayBNetResultMapping_2[104], 104, "BNET_PS4_HTTP_AFTER_SEND");
        SetName(arrayBNetResultMapping_2[105], 105, "BNET_PS4_HTTP_READ_BY_HEAD");
        SetName(arrayBNetResultMapping_2[106], 106, "BNET_INVALID_CREDENTIALS");
        SetName(arrayBNetResultMapping_2[107], 107, "BNET_ACCOUNT_NOT_LINKED");
        SetName(arrayBNetResultMapping_2[108], 108, "BNET_EXTERNAL_AUTHENTICATION_ERROR");
        SetName(arrayBNetResultMapping_2[109], 109, "BNET_OTP_REQUIRED");
        SetName(arrayBNetResultMapping_2[110], 110, "BNET_UNACCEPTED_LEGAL_DOCUMENT");
        SetName(arrayBNetResultMapping_2[111], 111, "BNET_OUTSIDE_GRACE_PERIOD");
        SetName(arrayBNetResultMapping_2[112], 112, "BNET_ACCOUNT_NOT_COPPA_COMPLIANT");
        SetName(arrayBNetResultMapping_2[113], 115, "BNET_ACCOUNT_GLOBALLY_BANNED");
        SetName(arrayBNetResultMapping_2[114], 116, "BNET_ACCOUNT_BANNED_FROM_PRODUCT");
        SetName(arrayBNetResultMapping_2[115], 117, "BNET_ACCOUNT_BANNED_FROM_PRODUCT_WITH_EXPIRATION");
        SetName(arrayBNetResultMapping_2[116], 118, "BNET_DEVICE_BLOCKED");
        SetName(arrayBNetResultMapping_2[117], 119, "BNET_BEAM_USERNAME_ALREADY_TAKEN");
        SetName(arrayBNetResultMapping_2[118], 120, "BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN");
        SetName(arrayBNetResultMapping_2[119], 121, "BNET_BEAM_INVALID_USERNAME");
        SetName(arrayBNetResultMapping_2[120], 122, "BNET_BEAM_INVALID_PASSWORD");
        SetName(arrayBNetResultMapping_2[121], 123, "BNET_BEAM_INVALID_EMAIL_ADDRESS");
        SetName(arrayBNetResultMapping_2[122], 124, "BNET_BEAM_INVALID_LEGAL_DOCUMENT_IDS");
        SetName(arrayBNetResultMapping_2[123], 125, "BNET_BEAM_INVALID_COUNTRY");
        SetName(arrayBNetResultMapping_2[124], 126, "BNET_BEAM_INVALID_COPPA_COMPLIANT");
        SetName(arrayBNetResultMapping_2[125], 127, "BNET_BEAM_INVALID_SECRET_ANSWER1");
        SetName(arrayBNetResultMapping_2[126], 128, "BNET_BEAM_INVALID_SECRET_ANSWER2");
        SetName(arrayBNetResultMapping_2[127], 129, "BNET_BEAM_INVALID_LANGUAGE");
        SetName(arrayBNetResultMapping_2[128], 130, "BNET_BEAM_BAD_REQUEST");
        SetName(arrayBNetResultMapping_2[129], 131, "BNET_BEAM_INVALID_JSON");
        SetName(arrayBNetResultMapping_2[130], 132, "BNET_BEAM_MISSING_JSON_PARAMETERS");
        SetName(arrayBNetResultMapping_2[131], 133, "BNET_BEAM_REQUIRED_DATA_MISSING");
        SetName(arrayBNetResultMapping_2[132], 134, "BNET_BEAM_DATA_MISMATCH");
        SetName(arrayBNetResultMapping_2[133], 135, "BNET_BEAM_API_COMMUNICATION_ERROR");
        SetName(arrayBNetResultMapping_2[134], 136, "BNET_BEAM_UNAUTHORIZED");
        SetName(arrayBNetResultMapping_2[135], 137, "BNET_BEAM_INVALID_DATA");
        SetName(arrayBNetResultMapping_2[136], 138, "BNET_BEAM_INVALID_ACCESS_TOKEN");
        SetName(arrayBNetResultMapping_2[137], 139, "BNET_BEAM_INVALID_OR_MISSING_ACCESS_API_KEY");
        SetName(arrayBNetResultMapping_2[138], 140, "BNET_BEAM_INVALID_OR_MISSING_SERVER_API_KEY");
        SetName(arrayBNetResultMapping_2[139], 141, "BNET_BEAM_INVALID_SERVER_API_KEY_PERMISSION");
        SetName(arrayBNetResultMapping_2[140], 142, "BNET_BEAM_NO_SERVER_API_KEY_PERMISSION");
        SetName(arrayBNetResultMapping_2[141], 143, "BNET_BEAM_INVALID_SERVER_API_KEY_FOR_REMOTE_ADDRESS");
        SetName(arrayBNetResultMapping_2[142], 144, "BNET_BEAM_FORBIDDEN");
        SetName(arrayBNetResultMapping_2[143], 145, "BNET_BEAM_UNKNOWN_ENDPOINT");
        SetName(arrayBNetResultMapping_2[144], 146, "BNET_BEAM_UNKOWN_ACCOUNT");
        SetName(arrayBNetResultMapping_2[145], 147, "BNET_BEAM_METHOD_NOT_ALLOWED");
        SetName(arrayBNetResultMapping_2[146], 148, "BNET_BEAM_CONFLICT");
        SetName(arrayBNetResultMapping_2[147], 149, "BNET_BEAM_OBJECT_ALREADY_EXISTS");
        SetName(arrayBNetResultMapping_2[148], 150, "BNET_BEAM_UNPROCESSABLE_ENTITY");
        SetName(arrayBNetResultMapping_2[149], 151, "BNET_BEAM_INVALID_OBJECT_DATA");
        SetName(arrayBNetResultMapping_2[150], 152, "BNET_BEAM_TOO_MANY_REQUESTS");
        SetName(arrayBNetResultMapping_2[151], 153, "BNET_BEAM_SERVER_ERROR");
        SetName(arrayBNetResultMapping_2[152], 154, "BNET_BEAM_OPERATIONAL_ERROR");
        SetName(arrayBNetResultMapping_2[153], 155, "BNET_USL_MAINTENANCE");
        SetName(arrayBNetResultMapping_2[154], 156, "BNET_USL_SERVICE_DISABLED");
        SetName(arrayBNetResultMapping_2[155], 157, "BNET_USL_PARAMETER_INVALID_OR_MISSING");
        ResultName entry = {158, "BNET_USL_PROFANITY_OR_INVALID_HEADER_OR_PARAMETER"};
        std_pair_ctor_2(&arrayBNetResultMapping_2[156], &entry, 0);
        uint32_t code;
        const auto addName = [&](size_t index, uint32_t value, const char* text, NameConstructor construct) {
            code = value;
            std_pair_ctor_2(&arrayBNetResultMapping_2[index], construct(&entry, code, text), 0);
        };
        addName(157, 159, "BNET_USL_INVALID_INPUT_RECEIVED", std_make_pair_2);
        addName(158, 160, "BNET_USL_SYNTAX_ERROR_IN_JSON", std_make_pair_3);
        addName(159, 161, "BNET_USL_INVALID_URL", std_make_pair_4);
        addName(160, 162, "BNET_USL_SERVICE_RATE_EXCEEDED", std_make_pair_5);
        addName(161, 163, "BNET_USL_USER_RATE_EXCEEDED", std_make_pair_6);
        addName(162, 164, "BNET_USL_INTERNAL_OR_COMMUNICATION_ERROR", std_make_pair_7);
        addName(163, 165, "BNET_USL_INVALID_CAPTCHA", std_make_pair_8);
        addName(164, 166, "BNET_UGC_INVALID_TOKEN", std_make_pair_9);
        addName(165, 167, "BNET_UGC_MAXIMUM_MEDIA_REACHED", std_make_pair_5);
        addName(166, 168, "BNET_UGC_INSUFFICIENT_DATA_PROVIDED_TO_INITIATE_UPLOAD", std_make_pair_10);
        addName(167, 169, "BNET_UGC_UPLOAD_ALREADY_IN_PROGRESS_FOR_CONTENT", std_make_pair_11);
        addName(168, 170, "BNET_UGC_UPLOAD_NOT_STARTED_FOR_CONTENT", std_make_pair_12);
        addName(169, 171, "BNET_UGC_UPLOADED_PART_COUNT_NOT_MATCH_EXPECTED_COUNT", std_make_pair_13);
        addName(170, 172, "BNET_UGC_CHECKSUM_FAILURE", std_make_pair_14);
        addName(171, 173, "BNET_UGC_INVALID_ACTION_ON_NON_ACTIVE_UPLOAD", std_make_pair_15);
        addName(172, 174, "BNET_UGC_VALIDATION_ERROR", std_make_pair_14);
        addName(173, 175, "BNET_UGC_MOD_DATA_BACKEND_UPLOAD_ERROR", std_make_pair_16);
        addName(174, 176, "BNET_UGC_IMAGE_OR_MEDIA_BACKEND_UPLOAD_ERROR", std_make_pair_15);
        addName(175, 177, "BNET_UGC_FILE_RECONSTRUCTION_FAILED", std_make_pair_17);
        addName(176, 178, "BNET_UGC_REQUEST_INVALID", std_make_pair_8);
        addName(177, 179, "BNET_UGC_USER_NOT_ALLOWED_TO_ACCESS_CONTENT", std_make_pair_18);
        addName(178, 180, "BNET_UGC_CONTENT_NAME_IS_NOT_UNIQUE", std_make_pair_17);
        addName(179, 181, "BNET_UGC_USER_NOT_ALLOWED_TO_ACCESS_USER_INFO", std_make_pair_19);
        addName(180, 182, "BNET_UGC_CONTENT_DOES_NOT_EXIST", std_make_pair_2);
        addName(181, 183, "BNET_UGC_USER_DOES_NOT_EXIST", std_make_pair_20);
        addName(182, 184, "BNET_UGC_CONTENT_OR_SUBSCRIPTION_DOES_NOT_EXIST", std_make_pair_11);
        addName(183, 185, "BNET_UGC_USER_ALREADY_SUBSCRIBED_TO_CONTENT", std_make_pair_18);
        addName(184, 186, "BNET_UGC_USER_NOT_SUBSCRIBED_TO_CONTENT", std_make_pair_12);
        addName(185, 187, "BNET_UGC_USER_NOT_ALLOWED_TO_CREATE_CONTENT", std_make_pair_18);
        addName(186, 188, "BNET_UGC_USERNAME_OR_EMAIL_ADDRESS_ALREADY_IN_USE", std_make_pair_21);
        addName(187, 189, "BNET_UGC_ACCOUNT_CREATION_NOT_ALLOWED", std_make_pair_22);
        addName(188, 190, "BNET_UGC_USER_NOT_ALLOWED_TO_CREATE_ACCOUNTS", std_make_pair_15);
        addName(189, 191, "BNET_UGC_USER_NOT_ALLOWED_TO_MANAGE_SUBSCRIPTIONS", std_make_pair_21);
        addName(190, 192, "BNET_UGC_SUBSCRIPTION_ALREADY_EXISTS_OR_MAX_SUBSCRIPTION_REACHED", std_make_pair_23);
        addName(191, 193, "BNET_UGC_USER_NOT_ALLOWED_TO_MANAGE_PROPERTIES", std_make_pair_24);
        addName(192, 194, "BNET_UGC_USER_NOT_ALLOWED_TO_GET_NOTIFICATIONS", std_make_pair_24);
        addName(193, 195, "BNET_UGC_INBOX_DOES_NOT_EXIST", std_make_pair_3);
        addName(194, 196, "BNET_UGC_USER_NOT_ALLOWED_TO_MARK_NOTIFICATION_AS_READ", std_make_pair_10);
        addName(195, 197, "BNET_UGC_NOTIFICATION_DOES_NOT_EXIST", std_make_pair_25);
        addName(196, 198, "BNET_UGC_ADD_RELEASE_NOTES_BAD_REQUEST", std_make_pair_16);
        addName(197, 199, "BNET_UGC_ADD_RELEASE_NOTES_UNAUTHORIZED", std_make_pair_12);
        addName(198, 200, "BNET_UGC_ADD_RELEASE_NOTES_NOT_FOUND", std_make_pair_25);
        addName(199, 201, "BNET_UGC_GET_RELEASE_NOTES_BAD_REQUEST", std_make_pair_16);
        addName(200, 202, "BNET_UGC_GET_RELEASE_NOTES_UNAUTHORIZED", std_make_pair_12);
        addName(201, 203, "BNET_UGC_GET_RELEASE_NOTES_NOT_FOUND", std_make_pair_25);
        addName(202, 204, "BNET_UGC_MEDIA_EDIT_BAD_REQUEST", std_make_pair_2);
        addName(203, 205, "BNET_UGC_MEDIA_EDIT_UNAUTHORIZED", std_make_pair_26);
        addName(204, 206, "BNET_UGC_MEDIA_EDIT_NOT_FOUND", std_make_pair_3);
        addName(205, 207, "BNET_UGC_FOLLOW_CONTENT_BAD_REQUEST", std_make_pair_17);
        addName(206, 208, "BNET_UGC_FOLLOW_CONTENT_UNAUTHORIZED", std_make_pair_25);
        addName(207, 209, "BNET_UGC_FOLLOW_CONTENT_NOT_FOUND", std_make_pair_27);
        addName(208, 210, "BNET_UGC_UNFOLLOW_CONTENT_BAD_REQUEST", std_make_pair_22);
        addName(209, 211, "BNET_UGC_UNFOLLOW_CONTENT_UNAUTHORIZED", std_make_pair_16);
        addName(210, 212, "BNET_UGC_UNFOLLOW_CONTENT_NOT_FOUND", std_make_pair_17);
        addName(211, 213, "BNET_UGC_LIST_FOLLOWED_CONTENT_BAD_REQUEST", std_make_pair_28);
        addName(212, 214, "BNET_UGC_LIST_FOLLOWED_CONTENT_UNAUTHORIZED", std_make_pair_18);
        addName(213, 215, "BNET_UGC_LIST_FOLLOWED_CONTENT_NOT_FOUND", std_make_pair_7);
        addName(214, 216, "BNET_UGC_FOLLOW_AUTHOR_BAD_REQUEST", std_make_pair_29);
        addName(215, 217, "BNET_UGC_FOLLOW_AUTHOR_UNAUTHORIZED", std_make_pair_17);
        addName(216, 218, "BNET_UGC_FOLLOW_AUTHOR_NOT_FOUND", std_make_pair_26);
        addName(217, 219, "BNET_UGC_USER_ALREADY_FOLLOWING_AUTHOR", std_make_pair_16);
        addName(218, 220, "BNET_UGC_UNFOLLOW_AUTHOR_BAD_REQUEST", std_make_pair_25);
        addName(219, 221, "BNET_UGC_UNFOLLOW_AUTHOR_UNAUTHORIZED", std_make_pair_22);
        addName(220, 222, "BNET_UGC_UNFOLLOW_AUTHOR_NOT_FOUND", std_make_pair_29);
        addName(221, 223, "BNET_UGC_USER_NOT_FOLLOWING_AUTHOR", std_make_pair_29);
        addName(222, 224, "BNET_UGC_LIST_FOLLOWED_AUTHOR_BAD_REQUEST", std_make_pair_30);
        addName(223, 225, "BNET_UGC_LIST_FOLLOWED_AUTHOR_UNAUTHORIZED", std_make_pair_28);
        addName(224, 226, "BNET_UGC_LIST_FOLLOWED_AUTHOR_NOT_FOUND", std_make_pair_12);
        addName(225, 227, "BNET_UGC_RATE_CONTENT_BAD_REQUEST", std_make_pair_27);
        addName(226, 228, "BNET_UGC_RATE_CONTENT_UNAUTHORIZED", std_make_pair_29);
        addName(227, 229, "BNET_UGC_RATE_CONTENT_NOT_FOUND", std_make_pair_2);
        addName(228, 230, "BNET_UGC_GET_RATING_BAD_REQUEST", std_make_pair_2);
        addName(229, 231, "BNET_UGC_GET_RATING_UNAUTHORIZED", std_make_pair_26);
        addName(230, 232, "BNET_UGC_GET_RATING_NOT_FOUND", std_make_pair_3);
        addName(231, 233, "BNET_UGC_CREATE_NOTIFICATION_BAD_REQUEST", std_make_pair_7);
        addName(232, 234, "BNET_UGC_CREATE_NOTIFICATION_UNAUTHORIZED", std_make_pair_30);
        addName(233, 235, "BNET_UGC_CREATE_NOTIFICATION_NOT_FOUND", std_make_pair_16);
        addName(234, 236, "BNET_UGC_GET_NOTIFICATIONS_BAD_REQUEST", std_make_pair_16);
        addName(235, 237, "BNET_UGC_GET_NOTIFICATIONS_UNAUTHORIZED", std_make_pair_12);
        addName(236, 238, "BNET_UGC_GET_NOTIFICATIONS_NOT_FOUND", std_make_pair_25);
        addName(237, 239, "BNET_UGC_READ_NOTIFICATION_BAD_REQUEST", std_make_pair_16);
        addName(238, 240, "BNET_UGC_READ_NOTIFICATION_UNAUTHORIZED", std_make_pair_12);
        addName(239, 241, "BNET_UGC_READ_NOTIFICATION_NOT_FOUND", std_make_pair_25);
        addName(240, 242, "BNET_UGC_GET_COMMENT_LIST_BAD_REQUEST", std_make_pair_22);
        addName(241, 243, "BNET_UGC_GET_COMMENT_LIST_UNAUTHORIZED", std_make_pair_16);
        addName(242, 244, "BNET_UGC_GET_COMMENT_LIST_NOT_FOUND", std_make_pair_17);
        addName(243, 245, "BNET_UGC_POST_COMMENT_LIST_BAD_REQUEST", std_make_pair_16);
        addName(244, 246, "BNET_UGC_POST_COMMENT_LIST_UNAUTHORIZED", std_make_pair_12);
        addName(245, 247, "BNET_UGC_POST_COMMENT_LIST_NOT_FOUND", std_make_pair_25);
        addName(246, 248, "BNET_UGC_POST_COMMENT_CONFLICT", std_make_pair_5);
        addName(247, 249, "BNET_UGC_SINGLE_PLATFORM_ALLOWED", std_make_pair_26);
        addName(248, 250, "BNET_UGC_MOD_NOT_AVAILABLE", std_make_pair_31);
        addName(249, 251, "BNET_UGC_REQUIRES_STEAM_LINKED_ACCOUNT", std_make_pair_16);
        addName(250, 252, "BNET_UGC_MOD_CANNOT_MARK_PUBLIC", std_make_pair_2);
        addName(251, 253, "BNET_UGC_WIP_MODE_CANNOT_BE_RATED", std_make_pair_27);
        addName(252, 254, "BNET_UGC_COMMENT_DOES_NOT_EXIST", std_make_pair_2);
        addName(253, 255, "BNET_UGC_USER_NOT_ADMIN", std_make_pair_32);
        addName(254, 256, "BNET_UGC_NOT_AUTHENTICATED", std_make_pair_31);
        addName(255, 257, "BNET_UGC_ACCESS_TO_MODERATE_CONTENT_UNAUTHORIZED", std_make_pair_33);
        addName(256, 258, "BNET_UGC_CONTENT_NOT_IN_MODERATION", std_make_pair_29);
        addName(257, 259, "BNET_UGC_UNABLE_TO_ACCESS_CONTENT", std_make_pair_27);
        addName(258, 260, "BNET_UGC_MUST_BE_SUBSCRIBED_TO_RATE", std_make_pair_17);
        addName(259, 261, "BNET_CC_REQUIRES_CREATION_CLUB_ADMIN", std_make_pair_25);
        addName(260, 262, "BNET_CC_AUTHOR_EMAIL_NOT_CREATION_CLUB_MEMBER", std_make_pair_19);
        addName(261, 263, "BNET_CC_AUTHOR_EMAIL_REQUIRED", std_make_pair_3);
        addName(262, 264, "BNET_CC_INVALID_AUTHOR_EMAIL", std_make_pair_20);
        addName(263, 265, "BNET_CC_CANNOT_SUBSCRIBE_TO_CREATION", std_make_pair_25);
        addName(264, 266, "BNET_CC_CANNOT_UNSUBSCRIBE_FROM_CREATION", std_make_pair_7);
        addName(265, 267, "BNET_CC_PURCHASE_REQUIRED_BEFORE_RATING", std_make_pair_12);
        addName(266, 268, "BNET_UGC_UNKNOWN_IMAGE_SIZE", std_make_pair_6);
        addName(267, 269, "BNET_DATA_NOT_FOUND", std_make_pair_34);
        addName(268, 270, "BNET_DATA_INCONSISTENCY", std_make_pair_32);
        addName(269, 271, "BNET_ILLEGAL_OPERATION_ON_BRIEF_CONTENT", std_make_pair_12);
        addName(270, 272, "BNET_NO_FILE", std_make_pair_35);
        addName(271, 273, "BNET_UGC_TITLE_UNAVAILABLE", std_make_pair_31);
        addName(272, 274, "BNET_UGC_FORBIDDEN_CONTENT", std_make_pair_31);
        addName(273, 275, "BNET_INVALID_DOWNLOADER", std_make_pair_32);
        addName(274, 276, "BNET_ILLEGAL_FILE_OPERATION", std_make_pair_6);
        addName(275, 277, "BNET_NOT_FOUND", std_make_pair_36);
        addName(276, 278, "BNET_INVALID_BRANCH_STRUCTURE", std_make_pair_3);
        addName(277, 279, "BNET_FILE_ERROR", std_make_pair_37);
        addName(278, 280, "BNET_INVALID_CHUCK_SIZE", std_make_pair_32);
        addName(279, 281, "BNET_CONTENT_BUFFER_ERROR", std_make_pair_14);
        addName(280, 282, "BNET_TEMP_FILE_ERROR", std_make_pair_4);
        addName(281, 283, "BNET_CDP_BAD_REQUEST", std_make_pair_4);
        addName(282, 284, "BNET_CDP_UNAUTHORIZED", std_make_pair_38);
        addName(283, 285, "BNET_CDP_FORBIDDEN", std_make_pair_39);
        addName(284, 286, "BNET_CDP_NOT_FOUND", std_make_pair_39);
        addName(285, 287, "BNET_CDP_INSECURE_REQUEST_OR_MISSING_AUTH", std_make_pair_30);
        addName(286, 288, "BNET_CDP_AUTH_FAILED_OR_MISSING_AUTH", std_make_pair_25);
        addName(287, 289, "BNET_CDP_NOT_AUTHORIZED_FOR_THIS_ENVIRONMENT", std_make_pair_15);
        addName(288, 290, "BNET_CDP_NON_EMPTY_ACCOUNT_STATUS", std_make_pair_27);
        addName(289, 291, "BNET_CDP_BRANCH_NOT_AVAILABLE_OR_NO_BUILD_ASSIGNED_TO_BRANCH", std_make_pair_40);
        addName(290, 292, "BNET_CDP_FAILED_TO_RETRIEVE_GAMECODE_FROM_OAUTH_NO_CLIENT_ID_SET", std_make_pair_23);
        addName(291, 293, "BNET_XB1_USER_ERROR", std_make_pair_34);
        addName(292, 294, "BNET_XB1_USER_INVALID", std_make_pair_38);
        addName(293, 295, "BNET_XB1_USER_NOT_SIGNED_IN", std_make_pair_6);
        addName(294, 296, "BNET_CATALOG_NOT_FOUND", std_make_pair_9);
        addName(295, 297, "BNET_CATALOG_ITEM_NOT_FOUND", std_make_pair_6);
        addName(296, 298, "BNET_CATALOG_MISSING_ARGUMENTS", std_make_pair_5);
        addName(297, 299, "BNET_CATALOG_INVALID_ROW_VALUES", std_make_pair_2);
        addName(298, 300, "BNET_WALLET_INVALID_CURRENCY_ID", std_make_pair_2);
        addName(299, 301, "BNET_WALLET_MISSING_ARGUMENTS", std_make_pair_3);
        addName(300, 302, "BNET_FULFILLMENT_NOT_FOUND", std_make_pair_31);
        addName(301, 303, "BNET_FULFILLMENT_INCOMPLETE", std_make_pair_6);
        addName(302, 304, "BNET_FULFILLMENT_ALREADY_FULFILLED_AND_ACTIVE", std_make_pair_19);
        addName(303, 305, "BNET_FULFILLMENT_INVALID_PLATFORM", std_make_pair_27);
        addName(304, 306, "BNET_FULFILLMENT_INVALID_TOKEN", std_make_pair_5);
        addName(305, 307, "BNET_FULFILLMENT_PS4_SERVICE_UNAVAILABLE", std_make_pair_7);
        addName(306, 308, "BNET_FULFILLMENT_CATALOG_NOT_FOUND", std_make_pair_29);
        addName(307, 309, "BNET_FULFILLMENT_XBOX_PRODUCT_ID_NOT_SET", std_make_pair_7);
        addName(308, 310, "BNET_MTX_CATALOG_ITEM_NOT_FOUND", std_make_pair_2);
        addName(309, 311, "BNET_MTX_CATALOG_PRICE_NOT_FOUND", std_make_pair_26);
        addName(310, 312, "BNET_MTX_CATALOG_ITEM_NOT_PUBLISHED", std_make_pair_17);
        addName(311, 313, "BNET_MTX_NOT_FOUND", std_make_pair_39);
        addName(312, 314, "BNET_MTX_CATALOG_NOT_PUBLISHED", std_make_pair_5);
        addName(313, 315, "BNET_MTX_DATABASE_CONFLICT", std_make_pair_31);
        addName(314, 316, "BNET_MTX_CURRENCY_MISSING_ARGUMENTS", std_make_pair_17);
        addName(315, 317, "BNET_MTX_CURRENCY_ID_INVALID", std_make_pair_20);
        addName(316, 318, "BNET_MTX_USER_WALLET_NOT_FOUND", std_make_pair_5);
        addName(317, 319, "BNET_MTX_USER_WALLET_INSUFFICIENT_BALANCE", std_make_pair_30);
        addName(318, 320, "BNET_MTX_FULFILLMENT_NOT_FOUND", std_make_pair_5);
        addName(319, 321, "BNET_MTX_ITEM_ALREADY_FULFILLED_AND_ACTIVE", std_make_pair_28);
        addName(320, 322, "BNET_INTERNAL", std_make_pair_41);
        addName(321, 323, "BNET_INTERNAL_JSON_ERROR", std_make_pair_8);
        addName(322, 324, "BNET_OUT_OF_MEMORY", std_make_pair_39);
        addName(323, 325, "BNET_NONE", std_make_pair_42);
    }
    if (!(initialized & 2)) {
        DAT_14659ae10 = initialized | 2;
        BSTStaticHashMap_ctor_2(&mapBNetResultMapping_2);
        atexit_f(GetBNetResultString_2_destroy_mapBNetResultMapping);
    }
    if (!binit_2) {
        binit_2 = true;
        for (size_t i = 0; i < 324; ++i) {
            const ResultName& entry = arrayBNetResultMapping_2[i];
            BSTHashMapBase_SetAt_2(&mapBNetResultMapping_2, &entry.code, &entry.name);
        }
    }
    return FindName(&mapBNetResultMapping_2, resultCode, "");
}
}   // namespace f4m_14259f5a0

// @f4 0x1425a2280
// BSPlatform::GetBNetResultUserMessage   bsbdkhelpers.cpp:1025
namespace f4m_1425a2290 {
struct ResultName { uint32_t code; const char* name; };
struct NameTable;
typedef ResultName* (*NameConstructor)(ResultName*, const uint32_t&, const char*);
extern ResultName arrayBNetResultMapping_3[324];
extern uint32_t DAT_14659f290;
extern bool binit_3;
extern NameTable mapBNetResultMapping_3;
void BSTStaticHashMap_ctor_2(NameTable*);
void GetBNetResultUserMessage_2_destroy_mapBNetResultMapping();
int atexit_f(void (*)());
void BSTHashMapBase_SetAt_2(NameTable*, const uint32_t*, const char* const*);
void BSTHashMapBase_GetAt_2(NameTable*, const uint32_t*, const char**);
ResultName* std_pair_ctor_2(ResultName*, const ResultName*, int);
ResultName* std_make_pair_9(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_4(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_43(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_20(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_39(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_2(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_37(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_41(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_38(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_19(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_16(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_5(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_15(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_44(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_17(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_3(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_31(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_29(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_25(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_34(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_7(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_45(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_22(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_6(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_8(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_27(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_26(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_14(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_32(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_46(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_36(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_12(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_47(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_11(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_24(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_48(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_42(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_49(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_50(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_51(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_30(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_52(ResultName*, const uint32_t&, const char*);

static void SetName(ResultName& entry, uint32_t code, const char* name) {
    entry.code = code;
    entry.name = name;
}

static const char* FindName(NameTable* table, const uint32_t& code, const char* fallback) {
    BSTHashMapBase_GetAt_2(table, &code, &fallback);
    return fallback;
}

const char* BSPlatform_GetBNetResultUserMessage(uint32_t resultCode) {
    uint32_t initialized = DAT_14659f290;
    if (!(initialized & 1)) {
        DAT_14659f290 = initialized |= 1;
        SetName(arrayBNetResultMapping_3[0], 0, "The Bethesda.net operation completed successfully.");
        SetName(arrayBNetResultMapping_3[1], 1, "The Bethesda.net operation is still in progress.");
        SetName(arrayBNetResultMapping_3[2], 2, "The Bethesda.net request ID was invalid.");
        SetName(arrayBNetResultMapping_3[3], 3, "An invalid argument was used.");
        SetName(arrayBNetResultMapping_3[4], 4, "An unknown error occurred.");
        SetName(arrayBNetResultMapping_3[5], 5, "Bethesda.net is not enabled.");
        SetName(arrayBNetResultMapping_3[6], 6, "Bethesda.net is not initialized.");
        SetName(arrayBNetResultMapping_3[7], 7, "The Bethesda.net user is not logged in.");
        SetName(arrayBNetResultMapping_3[8], 8, "Invalid URL");
        SetName(arrayBNetResultMapping_3[9], 9, "Unrecognized URL Scheme");
        SetName(arrayBNetResultMapping_3[10], 10, "An unknown method was used.");
        SetName(arrayBNetResultMapping_3[11], 11, "Already Connected");
        SetName(arrayBNetResultMapping_3[12], 12, "Cannot Connect");
        SetName(arrayBNetResultMapping_3[13], 13, "Timeout");
        SetName(arrayBNetResultMapping_3[14], 14, "DNS Error");
        SetName(arrayBNetResultMapping_3[15], 15, "Cancelled");
        SetName(arrayBNetResultMapping_3[16], 16, "An HTTP client error has occurred.");
        SetName(arrayBNetResultMapping_3[17], 17, "An HTTP server error has occurred.");
        SetName(arrayBNetResultMapping_3[18], 18, "An unknown HTTP response code was returned.");
        SetName(arrayBNetResultMapping_3[19], 19, "User Expired");
        SetName(arrayBNetResultMapping_3[20], 20, "WinHTTP: Out of Handles");
        SetName(arrayBNetResultMapping_3[21], 21, "WinHTTP: Internal Error");
        SetName(arrayBNetResultMapping_3[22], 22, "WinHTTP: Invalid Option");
        SetName(arrayBNetResultMapping_3[23], 23, "WinHTTP: Option Not Settable");
        SetName(arrayBNetResultMapping_3[24], 24, "WinHTTP: Shutdown");
        SetName(arrayBNetResultMapping_3[25], 25, "WinHTTP: Login Failure");
        SetName(arrayBNetResultMapping_3[26], 26, "WinHTTP: Incorrect Handle Type");
        SetName(arrayBNetResultMapping_3[27], 27, "WinHTTP: Incorrect Handle State");
        SetName(arrayBNetResultMapping_3[28], 28, "WinHTTP: Connection Error");
        SetName(arrayBNetResultMapping_3[29], 29, "WinHTTP: Resend Request");
        SetName(arrayBNetResultMapping_3[30], 30, "WinHTTP: Client Auth Cert Needed");
        SetName(arrayBNetResultMapping_3[31], 31, "WinHTTP: Cannot Call Before Open");
        SetName(arrayBNetResultMapping_3[32], 32, "WinHTTP: Cannot Call Before Send");
        SetName(arrayBNetResultMapping_3[33], 33, "WinHTTP: Cannot Call After Send");
        SetName(arrayBNetResultMapping_3[34], 34, "WinHTTP: Cannot Call After Open");
        SetName(arrayBNetResultMapping_3[35], 35, "WinHTTP: Header Not Found");
        SetName(arrayBNetResultMapping_3[36], 36, "WinHTTP: Invalid Server Response");
        SetName(arrayBNetResultMapping_3[37], 37, "WinHTTP: Invalid header");
        SetName(arrayBNetResultMapping_3[38], 38, "WinHTTP: Invalid Query Request");
        SetName(arrayBNetResultMapping_3[39], 39, "WinHTTP: Header Already Exists");
        SetName(arrayBNetResultMapping_3[40], 40, "WinHTTP: Redirect Failed");
        SetName(arrayBNetResultMapping_3[41], 41, "WinHTTP: AutoProxy Service Error");
        SetName(arrayBNetResultMapping_3[42], 42, "WinHTTP: Bad AutoProxy Script");
        SetName(arrayBNetResultMapping_3[43], 43, "WinHTTP: Unable to Download Script");
        SetName(arrayBNetResultMapping_3[44], 44, "WinHTTP: Unhandled Script Type");
        SetName(arrayBNetResultMapping_3[45], 45, "WinHTTP: Script Execution Error");
        SetName(arrayBNetResultMapping_3[46], 46, "WinHTTP: Not Initialized");
        SetName(arrayBNetResultMapping_3[47], 47, "WinHTTP: Secure Failure");
        SetName(arrayBNetResultMapping_3[48], 48, "WinHTTP: Secure Cert Date Invalid");
        SetName(arrayBNetResultMapping_3[49], 49, "WinHTTP: Secure Cert CN Invalid");
        SetName(arrayBNetResultMapping_3[50], 50, "WinHTTP: Secure Invalid CA");
        SetName(arrayBNetResultMapping_3[51], 51, "WinHTTP: Secure Cert Revocation Failed");
        SetName(arrayBNetResultMapping_3[52], 52, "WinHTTP: Secure Channel Error");
        SetName(arrayBNetResultMapping_3[53], 53, "WinHTTP: Secure Invalid Cert");
        SetName(arrayBNetResultMapping_3[54], 54, "WinHTTP: Secure Cert Revoked");
        SetName(arrayBNetResultMapping_3[55], 55, "WinHTTP: Secure Cert Wrong Usage");
        SetName(arrayBNetResultMapping_3[56], 56, "WinHTTP: Auto Detection Failed");
        SetName(arrayBNetResultMapping_3[57], 57, "WinHTTP: Header Count Exceeded");
        SetName(arrayBNetResultMapping_3[58], 58, "WinHTTP: Header Size Overflow");
        SetName(arrayBNetResultMapping_3[59], 59, "WinHTTP: Chunked Encoding Header Size Overflow");
        SetName(arrayBNetResultMapping_3[60], 60, "WinHTTP: Response Drain Overflow");
        SetName(arrayBNetResultMapping_3[61], 61, "WinHTTP: Client Cert No Private Key");
        SetName(arrayBNetResultMapping_3[62], 62, "WinHTTP: Client Cert No Access Key");
        SetName(arrayBNetResultMapping_3[63], 63, "Internal Windows Error: Not Enough Memory");
        SetName(arrayBNetResultMapping_3[64], 64, "Internal Windows Error: Insufficient Buffer");
        SetName(arrayBNetResultMapping_3[65], 65, "Internal Windows Error: Invalid Handle");
        SetName(arrayBNetResultMapping_3[66], 66, "Internal Windows Error: No More Files");
        SetName(arrayBNetResultMapping_3[67], 67, "Internal Windows Error: No More Items");
        SetName(arrayBNetResultMapping_3[68], 68, "Internal Windows Error: Not Supported");
        SetName(arrayBNetResultMapping_3[69], 69, "Internal Xbox One Error: Unexpected");
        SetName(arrayBNetResultMapping_3[70], 70, "Internal Xbox One Error: Fail");
        SetName(arrayBNetResultMapping_3[71], 71, "Internal Xbox One Error: Invalid Argument");
        SetName(arrayBNetResultMapping_3[72], 72, "Internal Xbox One Error: Access Denied");
        SetName(arrayBNetResultMapping_3[73], 73, "Internal Xbox One Error: No Session");
        SetName(arrayBNetResultMapping_3[74], 74, "Internal Xbox One Error: Data Not Available");
        SetName(arrayBNetResultMapping_3[75], 75, "Internal Xbox One Error: Download Failure");
        SetName(arrayBNetResultMapping_3[76], 76, "Internal Xbox One Error: Authentication Required");
        SetName(arrayBNetResultMapping_3[77], 77, "Internal Xbox One Error: No Valid Media");
        SetName(arrayBNetResultMapping_3[78], 78, "Internal Xbox One Error: Invalid Request");
        SetName(arrayBNetResultMapping_3[79], 79, "Internal Xbox One Error: Unknown Protocol");
        SetName(arrayBNetResultMapping_3[80], 80, "Internal Xbox One Error: Security Problem");
        SetName(arrayBNetResultMapping_3[81], 81, "Internal Xbox One Error: Cannot Load Data");
        SetName(arrayBNetResultMapping_3[82], 82, "Internal Xbox One Error: Cannot Instantiate Object");
        SetName(arrayBNetResultMapping_3[83], 83, "Internal Xbox One Error: Invalid Certificate");
        SetName(arrayBNetResultMapping_3[84], 84, "Internal Xbox One Error: Redirect Failed");
        SetName(arrayBNetResultMapping_3[85], 85, "Internal Xbox One Error: Redirect To Directory");
        SetName(arrayBNetResultMapping_3[86], 86, "Internal PS4 Error: NET Bad F");
        SetName(arrayBNetResultMapping_3[87], 87, "Internal PS4 Error: NET Not Empty");
        SetName(arrayBNetResultMapping_3[88], 88, "Internal PS4 Error: NET Invalid");
        SetName(arrayBNetResultMapping_3[89], 89, "Internal PS4 Error: NET File");
        SetName(arrayBNetResultMapping_3[90], 90, "Internal PS4 Error: NET Name Too Long");
        SetName(arrayBNetResultMapping_3[91], 91, "Internal PS4 Error: SSL Out of Size");
        SetName(arrayBNetResultMapping_3[92], 92, "Internal PS4 Error: HTTP Already Init");
        SetName(arrayBNetResultMapping_3[93], 93, "Internal PS4 Error: HTTP Before Init");
        SetName(arrayBNetResultMapping_3[94], 94, "Internal PS4 Error: HTTP Busy");
        SetName(arrayBNetResultMapping_3[95], 95, "Internal PS4 Error: HTTP Invalid ID");
        SetName(arrayBNetResultMapping_3[96], 96, "Internal PS4 Error: HTTP Invalid Version");
        SetName(arrayBNetResultMapping_3[97], 97, "Internal PS4 Error: HTTP SSL");
        SetName(arrayBNetResultMapping_3[98], 98, "Internal PS4 Error: HTTP Again");
        SetName(arrayBNetResultMapping_3[99], 99, "Internal PS4 Error: HTTP Proxy");
        SetName(arrayBNetResultMapping_3[100], 100, "Internal PS4 Error: HTTP Out of Size");
        SetName(arrayBNetResultMapping_3[101], 101, "Internal PS4 Error: HTTP Invalid Value");
        SetName(arrayBNetResultMapping_3[102], 102, "Internal PS4 Error: HTTP Invalid Cert");
        SetName(arrayBNetResultMapping_3[103], 103, "Internal PS4 Error: HTTP Before Send");
        SetName(arrayBNetResultMapping_3[104], 104, "Internal PS4 Error: HTTP After Send");
        SetName(arrayBNetResultMapping_3[105], 105, "Internal PS4 Error: HTTP Read by Head");
        SetName(arrayBNetResultMapping_3[106], 106, "Invalid Username or Password");
        SetName(arrayBNetResultMapping_3[107], 107, "Account Not Linked");
        SetName(arrayBNetResultMapping_3[108], 108, "External Authentication Error");
        SetName(arrayBNetResultMapping_3[109], 109, "One Time Password (OTP) Required");
        SetName(arrayBNetResultMapping_3[110], 110, "Unaccepted Legal Document");
        SetName(arrayBNetResultMapping_3[111], 111, "Outside Grace Period");
        SetName(arrayBNetResultMapping_3[112], 112, "The Bethesda.net account is not COPPA compliant.");
        SetName(arrayBNetResultMapping_3[113], 115, "The Bethesda.net account has been banned.");
        SetName(arrayBNetResultMapping_3[114], 116, "The Bethesda.net account has been banned.");
        SetName(arrayBNetResultMapping_3[115], 117, "The Bethesda.net account has been banned.");
        SetName(arrayBNetResultMapping_3[116], 118, "This device has been banned");
        SetName(arrayBNetResultMapping_3[117], 119, "The username is already taken.");
        SetName(arrayBNetResultMapping_3[118], 120, "The email address is already taken.");
        SetName(arrayBNetResultMapping_3[119], 121, "The username is invalid.");
        SetName(arrayBNetResultMapping_3[120], 122, "The password is invalid.");
        SetName(arrayBNetResultMapping_3[121], 123, "The email address is invalid.");
        SetName(arrayBNetResultMapping_3[122], 124, "The legal document ID is invalid.");
        SetName(arrayBNetResultMapping_3[123], 125, "The country is invalid.");
        SetName(arrayBNetResultMapping_3[124], 126, "The COPPA compliant setting is invalid.");
        SetName(arrayBNetResultMapping_3[125], 127, "The secret answer is invalid.");
        SetName(arrayBNetResultMapping_3[126], 128, "The secret answer is invalid.");
        SetName(arrayBNetResultMapping_3[127], 129, "The language is invalid.");
        SetName(arrayBNetResultMapping_3[128], 130, "Bad Request");
        SetName(arrayBNetResultMapping_3[129], 131, "Invalid JSON");
        SetName(arrayBNetResultMapping_3[130], 132, "Missing JSON Parameters");
        SetName(arrayBNetResultMapping_3[131], 133, "Required Data Missing");
        SetName(arrayBNetResultMapping_3[132], 134, "Data Mismatch");
        SetName(arrayBNetResultMapping_3[133], 135, "API Communication Error");
        SetName(arrayBNetResultMapping_3[134], 136, "Unauthorized");
        SetName(arrayBNetResultMapping_3[135], 137, "Invalid Data");
        SetName(arrayBNetResultMapping_3[136], 138, "Invalid Access Token");
        SetName(arrayBNetResultMapping_3[137], 139, "Invalid or Missing Access API Key");
        SetName(arrayBNetResultMapping_3[138], 140, "Invalid or Missing Server API Key");
        SetName(arrayBNetResultMapping_3[139], 141, "Invalid Server API Key Permission");
        SetName(arrayBNetResultMapping_3[140], 142, "No Server API Key Permission");
        SetName(arrayBNetResultMapping_3[141], 143, "Invalid Server API Key for Remote Access");
        SetName(arrayBNetResultMapping_3[142], 144, "Forbidden");
        SetName(arrayBNetResultMapping_3[143], 145, "Unknown Endpoint");
        SetName(arrayBNetResultMapping_3[144], 146, "Unknown Account");
        SetName(arrayBNetResultMapping_3[145], 147, "Method Not Allowed");
        SetName(arrayBNetResultMapping_3[146], 148, "Conflict");
        SetName(arrayBNetResultMapping_3[147], 149, "Object Already Exists");
        SetName(arrayBNetResultMapping_3[148], 150, "Unprocessable Entity");
        SetName(arrayBNetResultMapping_3[149], 151, "Invalid Object Data");
        SetName(arrayBNetResultMapping_3[150], 152, "Too Many Requests");
        SetName(arrayBNetResultMapping_3[151], 153, "Server Error");
        SetName(arrayBNetResultMapping_3[152], 154, "Operational Error");
        SetName(arrayBNetResultMapping_3[153], 155, "Maintenance in Progress");
        SetName(arrayBNetResultMapping_3[154], 156, "Service Disabled");
        SetName(arrayBNetResultMapping_3[155], 157, "Parameter Invalid or Missing");
        ResultName entry = {158, "Profanity or Invalid Header or Parameter"};
        std_pair_ctor_2(&arrayBNetResultMapping_3[156], &entry, 0);
        uint32_t code;
        const auto addName = [&](size_t index, uint32_t value, const char* text, NameConstructor construct) {
            code = value;
            std_pair_ctor_2(&arrayBNetResultMapping_3[index], construct(&entry, code, text), 0);
        };
        addName(157, 159, "Invalid Input Received", std_make_pair_9);
        addName(158, 160, "Syntax Error in JSON", std_make_pair_4);
        addName(159, 161, "Invalid URL", std_make_pair_43);
        addName(160, 162, "Global Service Rate Exceeded", std_make_pair_20);
        addName(161, 163, "User Rate Exceeded", std_make_pair_39);
        addName(162, 164, "Internal or Communication Error", std_make_pair_2);
        addName(163, 165, "Invalid Captcha", std_make_pair_37);
        addName(164, 166, "Invalid Token", std_make_pair_41);
        addName(165, 167, "Maximum Media Reached", std_make_pair_38);
        addName(166, 168, "Insufficient Data Provided to Initiate Upload", std_make_pair_19);
        addName(167, 169, "Upload Already in Progress for Content", std_make_pair_16);
        addName(168, 170, "Upload Not Started for Content", std_make_pair_5);
        addName(169, 171, "Uploaded Count Does Not Match Expected Count", std_make_pair_15);
        addName(170, 172, "Checksum Failure", std_make_pair_44);
        addName(171, 173, "Invalid Action on Non Active Upload", std_make_pair_17);
        addName(172, 174, "Validation Error", std_make_pair_44);
        addName(173, 175, "Mod Data Backend Upload Error", std_make_pair_3);
        addName(174, 176, "Image or Media Backend Upload Error", std_make_pair_17);
        addName(175, 177, "File Reconstruction Failed", std_make_pair_31);
        addName(176, 178, "Request Invalid", std_make_pair_37);
        addName(177, 179, "User Not Allowed to Access Content", std_make_pair_29);
        addName(178, 180, "Content Name Is Not Unique", std_make_pair_31);
        addName(179, 181, "User Not Allowed to Access User Info", std_make_pair_25);
        addName(180, 182, "Content Does Not Exist", std_make_pair_9);
        addName(181, 183, "User Does Not Exist", std_make_pair_34);
        addName(182, 184, "Content or Subscription Does Not Exist", std_make_pair_16);
        addName(183, 185, "User Already Subscribed to Content", std_make_pair_29);
        addName(184, 186, "User Not Subscribed to Content", std_make_pair_5);
        addName(185, 187, "User Not Allowed to Create Content", std_make_pair_29);
        addName(186, 188, "Username or Email Address Already in Use", std_make_pair_7);
        addName(187, 189, "Account Creation Not Allowed", std_make_pair_20);
        addName(188, 190, "User Not Allowed to Create Accounts", std_make_pair_17);
        addName(189, 191, "User Not Allowed to Manage Subscriptions", std_make_pair_7);
        addName(190, 192, "Subscription Already Exists or Max Subscription Reached", std_make_pair_45);
        addName(191, 193, "User Not Allowed to Manage Properties", std_make_pair_22);
        addName(192, 194, "User Not Allowed to Get Notifications", std_make_pair_22);
        addName(193, 195, "Inbox Does Not Exist", std_make_pair_4);
        addName(194, 196, "User Not Allowed to Mark Notification as Read", std_make_pair_19);
        addName(195, 197, "Notification Does Not Exist", std_make_pair_6);
        addName(196, 198, "Adding Release Notes Is a Bad Request", std_make_pair_22);
        addName(197, 199, "Adding Release Notes Is Unauthorized", std_make_pair_25);
        addName(198, 200, "Adding Release Notes Was Not Found", std_make_pair_29);
        addName(199, 201, "Getting Release Notes Is a Bad Request", std_make_pair_16);
        addName(200, 202, "Getting Release Notes Is Unauthorized", std_make_pair_22);
        addName(201, 203, "Getting Release Notes Was Not Found", std_make_pair_17);
        addName(202, 204, "Media Edit Is a Bad Request", std_make_pair_6);
        addName(203, 205, "Media Edit Is Unauthorized", std_make_pair_31);
        addName(204, 206, "Media Edit Was Not Found", std_make_pair_8);
        addName(205, 207, "Follow Content Is a Bad Request", std_make_pair_2);
        addName(206, 208, "Follow Content Is Unauthorized", std_make_pair_5);
        addName(207, 209, "Follow Content Was Not Found", std_make_pair_20);
        addName(208, 210, "Unfollow Content Is a Bad Request", std_make_pair_27);
        addName(209, 211, "Unfollow Content Is Unauthorized", std_make_pair_26);
        addName(210, 212, "Unfollow Content Was Not Found", std_make_pair_5);
        addName(211, 213, "List Followed Content Is a Bad Request", std_make_pair_16);
        addName(212, 214, "List Followed Content Is Unauthorized", std_make_pair_22);
        addName(213, 215, "List Followed Content Was Not Found", std_make_pair_17);
        addName(214, 216, "Allow Author Is a Bad Request", std_make_pair_3);
        addName(215, 217, "Allow Author Is Unauthorized", std_make_pair_20);
        addName(216, 218, "Allow Author Was Not Found", std_make_pair_31);
        addName(217, 219, "User Is Already Following Author", std_make_pair_26);
        addName(218, 220, "Unfollow Author Is a Bad Request", std_make_pair_26);
        addName(219, 221, "Unfollow Author Is Unauthorized", std_make_pair_2);
        addName(220, 222, "Unfollow Author Was Not Found", std_make_pair_3);
        addName(221, 223, "User Not Following Author", std_make_pair_14);
        addName(222, 224, "List Followed Author Is a Bad Request", std_make_pair_22);
        addName(223, 225, "List Followed Author Is Unauthorized", std_make_pair_25);
        addName(224, 226, "List Followed Author Was Not Found", std_make_pair_29);
        addName(225, 227, "Rate Content Is a Bad Request", std_make_pair_3);
        addName(226, 228, "Rate Content Is Unauthorized", std_make_pair_20);
        addName(227, 229, "Rate Content Was Not Found", std_make_pair_31);
        addName(228, 230, "Get Rating Is a Bad Request", std_make_pair_6);
        addName(229, 231, "Get Rating Is Unauthorized", std_make_pair_31);
        addName(230, 232, "Get Rating Was Not Found", std_make_pair_8);
        addName(231, 233, "Create Notification Is a Bad Request", std_make_pair_25);
        addName(232, 234, "Create Notification Is Unauthorized", std_make_pair_17);
        addName(233, 235, "Create Notification Was Not Found", std_make_pair_27);
        addName(234, 236, "Get Notification Is a Bad Request", std_make_pair_27);
        addName(235, 237, "Get Notification Is Unauthorized", std_make_pair_26);
        addName(236, 238, "Get Notification Was Not Found", std_make_pair_5);
        addName(237, 239, "Read Notification Is a Bad Request", std_make_pair_29);
        addName(238, 240, "Read Notification Is Unauthorized", std_make_pair_27);
        addName(239, 241, "Read Notification Was Not Found", std_make_pair_2);
        addName(240, 242, "Get Comment List Is a Bad Request", std_make_pair_27);
        addName(241, 243, "Get Comment List Is Unauthorized", std_make_pair_26);
        addName(242, 244, "Get Comment List Was Not Found", std_make_pair_5);
        addName(243, 245, "Post Comment List Is a Bad Request", std_make_pair_29);
        addName(244, 246, "Post Comment List Is Unauthorized", std_make_pair_27);
        addName(245, 247, "Post Comment List Was Not Found", std_make_pair_2);
        addName(246, 248, "Post Comment Had a Conflict", std_make_pair_6);
        addName(247, 249, "Single Platform Allowed", std_make_pair_32);
        addName(248, 250, "Mod Not Available", std_make_pair_46);
        addName(249, 251, "Requires Steam Linked Account", std_make_pair_3);
        addName(250, 252, "Mod Cannot Mark Public", std_make_pair_9);
        addName(251, 253, "WIP Mode Cannot Be Rated", std_make_pair_8);
        addName(252, 254, "Comment Does Not Exist", std_make_pair_9);
        addName(253, 255, "User Not Admin", std_make_pair_36);
        addName(254, 256, "Not Authenticated", std_make_pair_46);
        addName(255, 257, "Access to Moderate Content Unauthorized", std_make_pair_12);
        addName(256, 258, "Content Not in Moderation", std_make_pair_14);
        addName(257, 259, "Unable to Access Content", std_make_pair_8);
        addName(258, 260, "Must Be Subscribed to Rate", std_make_pair_31);
        addName(259, 261, "Operation requires a Creation Club Admin (CC_USER) account.", std_make_pair_47);
        addName(260, 262, "The author email is not a Creation Club member.", std_make_pair_11);
        addName(261, 263, "An author email is required.", std_make_pair_20);
        addName(262, 264, "The author email is not a Bethesda.net member.", std_make_pair_24);
        addName(263, 265, "Cannot Subscribe to Creation", std_make_pair_20);
        addName(264, 266, "Cannot Unsubscribe from Creation", std_make_pair_26);
        addName(265, 267, "Purchase Required Before Rating Creation", std_make_pair_7);
        addName(266, 268, "Unknown Image Size", std_make_pair_39);
        addName(267, 269, "Data Not Found", std_make_pair_36);
        addName(268, 270, "Data Inconsistency", std_make_pair_39);
        addName(269, 271, "Illegal Operation on Brief Content", std_make_pair_29);
        addName(270, 272, "No File", std_make_pair_48);
        addName(271, 273, "The title is not available.", std_make_pair_6);
        addName(272, 274, "The content is not allowed.", std_make_pair_6);
        addName(273, 275, "Invalid Downloader", std_make_pair_39);
        addName(274, 276, "Illegal File Operation", std_make_pair_9);
        addName(275, 277, "Not Found", std_make_pair_42);
        addName(276, 278, "Invalid Branch Structure", std_make_pair_8);
        addName(277, 279, "File Error", std_make_pair_49);
        addName(278, 280, "A file chuck was not the expected size.", std_make_pair_12);
        addName(279, 281, "Could not update content buffer.", std_make_pair_26);
        addName(280, 282, "Could not create temp file.", std_make_pair_6);
        addName(281, 283, "CDP: Bad Request", std_make_pair_44);
        addName(282, 284, "CDP: Not Authorized", std_make_pair_34);
        addName(283, 285, "CDP: Forbidden", std_make_pair_36);
        addName(284, 286, "CDP: Not Found", std_make_pair_36);
        addName(285, 287, "CDP: Insecure Request or Missing Auth", std_make_pair_22);
        addName(286, 288, "CDP: Authentication Failed or Missing", std_make_pair_22);
        addName(287, 289, "CDP: Not Authorized for This Environment", std_make_pair_7);
        addName(288, 290, "CDP: Non-Empty Account Status", std_make_pair_3);
        addName(289, 291, "CDP: Branch Not Available or No Build Assigned to Branch", std_make_pair_50);
        addName(290, 292, "CDP: Failed to Retrieve GameCode from OAuth, No Client ID Set", std_make_pair_51);
        addName(291, 293, "Xbox One User Error", std_make_pair_34);
        addName(292, 294, "Xbox One User Invalid", std_make_pair_38);
        addName(293, 295, "Xbox One User Not Signed In", std_make_pair_6);
        addName(294, 296, "Catalog: Not Found", std_make_pair_39);
        addName(295, 297, "Catalog: Item Not Found", std_make_pair_32);
        addName(296, 298, "Catalog: Missing Arguments", std_make_pair_31);
        addName(297, 299, "Catalog: Invalid Row Values", std_make_pair_6);
        addName(298, 300, "Wallet: Invalid Currency ID", std_make_pair_6);
        addName(299, 301, "Wallet: Missing Arguments", std_make_pair_14);
        addName(300, 302, "Fulfillment: Not Found", std_make_pair_9);
        addName(301, 303, "Fulfillment: Incomplete", std_make_pair_32);
        addName(302, 304, "Fulfillment: Already Fulfilled and Active", std_make_pair_30);
        addName(303, 305, "Fulfillment: Invalid Platform", std_make_pair_3);
        addName(304, 306, "Fulfillment: Invalid Token", std_make_pair_31);
        addName(305, 307, "Fulfillment: PS4 Service Unavailable", std_make_pair_25);
        addName(306, 308, "Fulfillment: Catalog Not Found", std_make_pair_5);
        addName(307, 309, "Fulfillment: Xbox Product ID Not Set", std_make_pair_25);
        addName(308, 310, "MTX: Catalog Item Not Found", std_make_pair_6);
        addName(309, 311, "MTX: Catalog Price Not Found", std_make_pair_20);
        addName(310, 312, "MTX: Catalog Item Not Published", std_make_pair_2);
        addName(311, 313, "MTX: Not Found", std_make_pair_36);
        addName(312, 314, "MTX: Catalog Not Published", std_make_pair_31);
        addName(313, 315, "MTX: Database Conflict", std_make_pair_9);
        addName(314, 316, "MTX: Currency Missing Arguments", std_make_pair_2);
        addName(315, 317, "MTX: Currency ID Invalid", std_make_pair_8);
        addName(316, 318, "MTX: User Wallet Not Found", std_make_pair_31);
        addName(317, 319, "MTX: User Wallet Insufficient Balance", std_make_pair_22);
        addName(318, 320, "MTX: Fulfillment Not Found", std_make_pair_31);
        addName(319, 321, "MTX: Item Already Fulfilled and Active", std_make_pair_16);
        addName(320, 322, "Internal Error", std_make_pair_36);
        addName(321, 323, "An unrecoverable JSON error occurred.", std_make_pair_22);
        addName(322, 324, "Out of Memory", std_make_pair_41);
        addName(323, 325, "None", std_make_pair_52);
    }
    if (!(initialized & 2)) {
        DAT_14659f290 = initialized | 2;
        BSTStaticHashMap_ctor_2(&mapBNetResultMapping_3);
        atexit_f(GetBNetResultUserMessage_2_destroy_mapBNetResultMapping);
    }
    if (!binit_3) {
        binit_3 = true;
        for (size_t i = 0; i < 324; ++i) {
            const ResultName& entry = arrayBNetResultMapping_3[i];
            BSTHashMapBase_SetAt_2(&mapBNetResultMapping_3, &entry.code, &entry.name);
        }
    }
    return FindName(&mapBNetResultMapping_3, resultCode, "");
}
}   // namespace f4m_1425a2290

// @f4 0x1425a5560
// BSTScatterTableKernel<BSTScatterTableTraits<enum bnet::BNetError,enum BSPlatform::BNetResult,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum bnet::BNetError>,BSTStaticHashMapBase   bstscattertable.h:438
namespace f4m_1425a5570 {
struct ScatterEntry_1425a5570 {
    uint64_t key;
    uint32_t value;
    ScatterEntry_1425a5570* next;
    ScatterEntry_1425a5570(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry_1425a5570* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1425a5570;
extern ScatterEntry_1425a5570* BSTScatterTableKernel_GetNewEntry(ScatterTable_1425a5570* table, ScatterEntry_1425a5570* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1425a5570 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1425a5570* sentinel;
    bool SetAt(ScatterEntry_1425a5570* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1425a5570
bool ScatterTable_1425a5570::SetAt(ScatterEntry_1425a5570* entries, uint32_t hash, const uint64_t* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1425a5570* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1425a5570(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1425a5570* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1425a5570* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1425a5570* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1425a5570(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1425a5570), entry, sizeof(ScatterEntry_1425a5570));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1425a5570(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1425a5570

// @f4 0x1425a56d0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSPlatform::BNetResult,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BSPlatform::BNetResult>,BSTStaticHashMapBase<   bstscattertable.h:438
namespace f4m_1425a56e0 {
struct ScatterEntry_1425a56e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1425a56e0* next;

    ScatterEntry_1425a56e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1425a56e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1425a56e0;
extern ScatterEntry_1425a56e0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1425a56e0* table, ScatterEntry_1425a56e0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1425a56e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1425a56e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1425a56e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1425a56e0::InsertEntry(ScatterEntry_1425a56e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1425a56e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1425a56e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1425a56e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1425a56e0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1425a56e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1425a56e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1425a56e0), entry, sizeof(ScatterEntry_1425a56e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1425a56e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1425a56e0

// @f4 0x1425a5840
// BSTScatterTableBase<BSTScatterTableTraits<enum bnet::BNetError,enum BSPlatform::BNetResult,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum bnet::BNetError>,BSTStaticHashMapBase<e   bstscattertable.h:1058
namespace f4m_1425a5850 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_1425a5850
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1425a5850(EntryOwner_1425a5850* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1425a5850

// @f4 0x1425a58e0
// BSTScatterTableBase<BSTScatterTableTraits<enum BSPlatform::BNetResult,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BSPlatform::BNetResult>,BSTStaticHashMapBase<en   bstscattertable.h:1058
namespace f4m_1425a58f0 {
extern "C" {
void BSCRC32_GenerateCRC_2(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_2(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_2(void* self);
}

struct EntryOwner_1425a58f0
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1425a58f0(EntryOwner_1425a58f0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_2(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_2(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAt_2(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1425a58f0

// @f4 0x1425a6220
// BSTStaticHashMap<enum bnet::BNetError,enum BSPlatform::BNetResult,317,BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap<enum bnet::BNetError,enum BSPlatform::BNetResult,317,BSTScatterTableDefaultHas
namespace f4m_1425a6230 {
extern const char DAT_1438b09a4[];

// Reasoned: constructor; empty buffer with the default name.
struct FUN_1425a6230_Buffer
{
    FUN_1425a6230_Buffer* BSTStaticHashMap_ctor();

    uint8_t  unk00[0xc];
    uint32_t    a;    // 0x0c
    uint32_t    b;    // 0x10
    uint32_t    c;    // 0x14
    const char* name; // 0x18
    uint8_t unk20[0x3000];
    void*       data; // 0x3020
};

FUN_1425a6230_Buffer* FUN_1425a6230_Buffer::BSTStaticHashMap_ctor()
{

    a = 0;
    name = DAT_1438b09a4;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace f4m_1425a6230

// @f4 0x1425a6240
// BSTStaticHashMap<enum BSPlatform::BNetResult,char const *,324,BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap<enum BSPlatform::BNetResult,char const *,324,BSTScatterTableDefaultHashPolicy>
namespace f4m_1425a6250 {
extern const char DAT_1438b09a8[];

// Reasoned: constructor; empty buffer with the default name.
struct FUN_1425a6250_Buffer
{
    FUN_1425a6250_Buffer* BSTStaticHashMap_ctor_2();

    uint8_t  unk00[0xc];
    uint32_t    a;    // 0x0c
    uint32_t    b;    // 0x10
    uint32_t    c;    // 0x14
    const char* name; // 0x18
    uint8_t unk20[0x3000];
    void*       data; // 0x3020
};

FUN_1425a6250_Buffer* FUN_1425a6250_Buffer::BSTStaticHashMap_ctor_2()
{
    a = 0;
    name = DAT_1438b09a8;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace f4m_1425a6250

// @f4 0x142b418d0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b418e0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142b418e0

// @f4 0x142b418f0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b41900 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142b41900

// @f4 0x142b41910
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b41920 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142b41920

// @f4 0x142b41930
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b41940 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b41940

// @f4 0x142b41950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b41960 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b41960

// @f4 0x142b41970
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b41980 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142b41980

// @f4 0x142b41990
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b419a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b419a0

// @f4 0x142b419b0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b419c0 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
    float v = DAT_142c97380;
    DEG_270_f = DEG_1_f * v;
}
}   // namespace f4m_142b419c0

// @f4 0x142b419d0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b419e0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b419e0

// @f4 0x142b419f0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b41a00 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b41a00

// @f4 0x142b41a10
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b41a20 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b41a20

// @f4 0x142b41a30
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b41a40 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b41a40

// @f4 0x142b41a50
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b41a60 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b41a60

// @f4 0x142b41a70
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b41a80 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b41a80

// @f4 0x142b41a90
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b41aa0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b41aa0

// @f4 0x142c043a0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c04590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Iostream_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c04590

// @f4 0x142c043b0
// `BSPlatform::GetBNetResult'::`2'::`dynamic atexit destructor for 'mapBNetResultMapping''
namespace f4m_142c043c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465969a8;
void BSTScatterTableBase_dtor(void *object);

void GetBNetResult_2_destroy_mapBNetResultMapping_2() { BSTScatterTableBase_dtor(&DAT_1465969a8); }
}   // namespace f4m_142c043c0

// @f4 0x142c043c0
// `BSPlatform::GetBNetResultString'::`2'::`dynamic atexit destructor for 'mapBNetResultMapping''
namespace f4m_142c043d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14659ae28;
void BSTScatterTableBase_dtor_2(void *object);

void GetBNetResultString_2_destroy_mapBNetResultMapping_2() { BSTScatterTableBase_dtor_2(&DAT_14659ae28); }
}   // namespace f4m_142c043d0

// @f4 0x142c043d0
// `BSPlatform::GetBNetResultUserMessage'::`2'::`dynamic atexit destructor for 'mapBNetResultMapping''
namespace f4m_142c043e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14659f2a8;
void BSTScatterTableBase_dtor_2(void *object);

void GetBNetResultUserMessage_2_destroy_mapBNetResultMapping_2() { BSTScatterTableBase_dtor_2(&DAT_14659f2a8); }
}   // namespace f4m_142c043e0
