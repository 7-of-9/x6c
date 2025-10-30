#include <dplobby.h>
#include <dplay.h>

#define GAMEMSG_WAVE 10000

//-----------------------------------------------------------------------------
// Defines, and constants
//-----------------------------------------------------------------------------
#define SAFE_DELETE(p)       { if(p) { delete (p);     (p)=NULL; } }
#define SAFE_DELETE_ARRAY(p) { if(p) { delete[] (p);   (p)=NULL; } }
#define SAFE_RELEASE(p)      { if(p) { (p)->Release(); (p)=NULL; } }

#define MAX_PLAYER_NAME      14
#define MAX_SESSION_NAME     256

struct DPSessionInfo
{
	GUID guidSession;
	TCHAR szSession[MAX_SESSION_NAME];
	DPSessionInfo* pDPSINext;
};


struct GAMEMSG_GENERIC
{
    DWORD dwType;
};

HRESULT        DoConnectAndGame( HINSTANCE hInst );
int            DoGreetingGame( HINSTANCE hInst );
BOOL CALLBACK  GreetingDlgProc( HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam );
HRESULT        OnInitDialog( HWND hDlg );
VOID           DisplayNumberPlayersInGame( HWND hDlg );
HRESULT        ProcessDirectPlayMessages( HWND hDlg );
HRESULT        HandleAppMessages( HWND, GAMEMSG_GENERIC*, DWORD, DPID, DPID );
HRESULT        HandleSystemMessages( HWND, DPMSG_GENERIC*, DWORD, DPID, DPID );
HRESULT        WaveToAllPlayers();
HRESULT        DisplayPlayerWave( HWND hDlg, DPID idFrom );




//-----------------------------------------------------------------------------
// Global variables
//-----------------------------------------------------------------------------
#define EXITCODE_FORWARD      1  // Dialog success, so go forward
#define EXITCODE_BACKUP       2  // Dialog canceled, show previous dialog
#define EXITCODE_QUIT         3  // Dialog quit, close app
#define EXITCODE_ERROR        4  // Dialog error, terminate app
#define EXITCODE_LOBBYCONNECT 5  // Dialog connected from lobby, connect success

extern LPDIRECTPLAY4A       g_pDP;
extern LPDPLCONNECTION      g_pDPLConnection;
extern LPDIRECTPLAYLOBBY3   g_pDPLobby;
extern GUID                 g_AppGUID; 
extern HANDLE               g_hDPMessageEvent;
extern TCHAR                g_strPreferredProvider[MAX_SESSION_NAME];
extern TCHAR                g_strSessionName[MAX_SESSION_NAME];
extern TCHAR                g_strLocalPlayerName[MAX_PLAYER_NAME];
extern DPID                 g_LocalPlayerDPID; 
extern BOOL                 g_bHostPlayer;
extern TCHAR                g_strAppName[256];
extern BOOL                 g_bUseProtocol;
extern DWORD                g_dwNumberOfActivePlayers;
extern VOID*                g_pvDPMsgBuffer ;
extern DWORD                g_dwDPMsgBufferSize ;
extern DPSessionInfo        g_DPSIHead;
extern BOOL                 g_bSearchingForSessions;
extern BOOL                 g_bWaitForConnectionSettings;

extern HWND					g_hDPDlg ;


//-----------------------------------------------------------------------------
// Function-prototypes
//-----------------------------------------------------------------------------
int             DPConnect_StartDirectPlayConnect( HINSTANCE hInst, BOOL bBackTrack );

BOOL CALLBACK   DPConnect_ConnectionsDlgProc( HWND, UINT, WPARAM, LPARAM );
BOOL FAR PASCAL DPConnect_EnumConnectionsCallback( LPCGUID, VOID*, DWORD, LPCDPNAME, DWORD, VOID* );
HRESULT         DPConnect_ConnectionsDlgFillListBox( HWND hDlg );
HRESULT         DPConnect_ConnectionsDlgOnOK( HWND hDlg );
VOID            DPConnect_ConnectionsDlgCleanup( HWND hDlg );

BOOL CALLBACK   DPConnect_SessionsDlgProc( HWND, UINT, WPARAM, LPARAM );
BOOL CALLBACK   DPConnect_CreateSessionDlgProc( HWND, UINT, WPARAM, LPARAM );
BOOL FAR PASCAL DPConnect_EnumSessionsCallback( LPCDPSESSIONDESC2, DWORD*, DWORD, VOID* );
VOID            DPConnect_SessionsDlgInitListbox( HWND hDlg );
HRESULT         DPConnect_SessionsDlgShowGames( HWND hDlg );
HRESULT         DPConnect_SessionsDlgJoinGame( HWND hDlg );
HRESULT         DPConnect_SessionsDlgCreateGame( HWND hDlg );
VOID            DPConnect_SessionsDlgCleanup();

BOOL CALLBACK   DPConnect_LobbyWaitDlgProc( HWND, UINT, WPARAM, LPARAM );
HRESULT         DPConnect_CheckForLobbyLaunch( BOOL* pbLaunchedByLobby );
HRESULT         DPConnect_DoLobbyLaunch();
HRESULT         DPConnect_WaitForLobbyLaunch( HWND hParentDlg );
HRESULT         DPConnect_GetLobbyConnectionSettingsMessage();
