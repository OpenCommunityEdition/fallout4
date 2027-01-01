#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"
#include "sdk/sdkenums.h"
#include "sdk/steamworks/public/steam/steamclientpublic.h"

class CSteamID;
struct FriendGameInfo_t;

struct FriendGameInfo_t {
    CGameID m_gameID;  // 0x0
    unsigned int m_unGameIP;  // 0x8
    unsigned short m_usGamePort;  // 0xc
    unsigned short m_usQueryPort;  // 0xe
    CSteamID m_steamIDLobby;  // 0x10
};

class ISteamFriends {
public:
    virtual const char * GetPersonaName() = 0;
    virtual unsigned __int64 SetPersonaName(const char *) = 0;
    virtual EPersonaState GetPersonaState() = 0;
    virtual int GetFriendCount(int) = 0;
    virtual CSteamID GetFriendByIndex(int, int) = 0;
    virtual EFriendRelationship GetFriendRelationship(CSteamID) = 0;
    virtual EPersonaState GetFriendPersonaState(CSteamID) = 0;
    virtual const char * GetFriendPersonaName(CSteamID) = 0;
    virtual bool GetFriendGamePlayed(CSteamID, FriendGameInfo_t *) = 0;
    virtual const char * GetFriendPersonaNameHistory(CSteamID, int) = 0;
    virtual int GetFriendSteamLevel(CSteamID) = 0;
    virtual const char * GetPlayerNickname(CSteamID) = 0;
    virtual int GetFriendsGroupCount() = 0;
    virtual short GetFriendsGroupIDByIndex(int) = 0;
    virtual const char * GetFriendsGroupName(short) = 0;
    virtual int GetFriendsGroupMembersCount(short) = 0;
    virtual void GetFriendsGroupMembersList(short, CSteamID *, int) = 0;
    virtual bool HasFriend(CSteamID, int) = 0;
    virtual int GetClanCount() = 0;
    virtual CSteamID GetClanByIndex(int) = 0;
    virtual const char * GetClanName(CSteamID) = 0;
    virtual const char * GetClanTag(CSteamID) = 0;
    virtual bool GetClanActivityCounts(CSteamID, int *, int *, int *) = 0;
    virtual unsigned __int64 DownloadClanActivityCounts(CSteamID *, int) = 0;
    virtual int GetFriendCountFromSource(CSteamID) = 0;
    virtual CSteamID GetFriendFromSourceByIndex(CSteamID, int) = 0;
    virtual bool IsUserInSource(CSteamID, CSteamID) = 0;
    virtual void SetInGameVoiceSpeaking(CSteamID, bool) = 0;
    virtual void ActivateGameOverlay(const char *) = 0;
    virtual void ActivateGameOverlayToUser(const char *, CSteamID) = 0;
    virtual void ActivateGameOverlayToWebPage(const char *) = 0;
    virtual void ActivateGameOverlayToStore(unsigned int, EOverlayToStoreFlag) = 0;
    virtual void SetPlayedWith(CSteamID) = 0;
    virtual void ActivateGameOverlayInviteDialog(CSteamID) = 0;
    virtual int GetSmallFriendAvatar(CSteamID) = 0;
    virtual int GetMediumFriendAvatar(CSteamID) = 0;
    virtual int GetLargeFriendAvatar(CSteamID) = 0;
    virtual bool RequestUserInformation(CSteamID, bool) = 0;
    virtual unsigned __int64 RequestClanOfficerList(CSteamID) = 0;
    virtual CSteamID GetClanOwner(CSteamID) = 0;
    virtual int GetClanOfficerCount(CSteamID) = 0;
    virtual CSteamID GetClanOfficerByIndex(CSteamID, int) = 0;
    virtual unsigned int GetUserRestrictions() = 0;
    virtual bool SetRichPresence(const char *, const char *) = 0;
    virtual void ClearRichPresence() = 0;
    virtual const char * GetFriendRichPresence(CSteamID, const char *) = 0;
    virtual int GetFriendRichPresenceKeyCount(CSteamID) = 0;
    virtual const char * GetFriendRichPresenceKeyByIndex(CSteamID, int) = 0;
    virtual void RequestFriendRichPresence(CSteamID) = 0;
    virtual bool InviteUserToGame(CSteamID, const char *) = 0;
    virtual int GetCoplayFriendCount() = 0;
    virtual CSteamID GetCoplayFriend(int) = 0;
    virtual int GetFriendCoplayTime(CSteamID) = 0;
    virtual unsigned int GetFriendCoplayGame(CSteamID) = 0;
    virtual unsigned __int64 JoinClanChatRoom(CSteamID) = 0;
    virtual bool LeaveClanChatRoom(CSteamID) = 0;
    virtual int GetClanChatMemberCount(CSteamID) = 0;
    virtual CSteamID GetChatMemberByIndex(CSteamID, int) = 0;
    virtual bool SendClanChatMessage(CSteamID, const char *) = 0;
    virtual int GetClanChatMessage(CSteamID, int, void *, int, EChatEntryType *, CSteamID *) = 0;
    virtual bool IsClanChatAdmin(CSteamID, CSteamID) = 0;
    virtual bool IsClanChatWindowOpenInSteam(CSteamID) = 0;
    virtual bool OpenClanChatWindowInSteam(CSteamID) = 0;
    virtual bool CloseClanChatWindowInSteam(CSteamID) = 0;
    virtual bool SetListenForFriendsMessages(bool) = 0;
    virtual bool ReplyToFriendMessage(CSteamID, const char *) = 0;
    virtual int GetFriendMessage(CSteamID, int, void *, int, EChatEntryType *) = 0;
    virtual unsigned __int64 GetFollowerCount(CSteamID) = 0;
    virtual unsigned __int64 IsFollowing(CSteamID) = 0;
    virtual unsigned __int64 EnumerateFollowingList(unsigned int) = 0;
};

struct GameOverlayActivated_t {
    enum { k_iCallback = k_iSteamFriendsCallbacks + 31 };
    unsigned char m_bActive;  // 0x0
};
