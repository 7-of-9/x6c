VOID LoadWaveFile( TCHAR* strFileName );
HRESULT CreateStaticBuffer( HWND hDlg, TCHAR* strFileName );
HRESULT FillBuffer();
HRESULT RestoreBuffers();


HRESULT InitDirectSound( HWND hDlg );
HRESULT FreeDirectSound();
VOID SetBufferOptions( LONG lFrequency, LONG lPan, LONG lVolume );
VOID LoadWaveFile( HWND hDlg, TCHAR* strFileName );
BOOL IsBufferPlaying();
HRESULT PlayBuffer( BOOL bLooped );
VOID StopBuffer( BOOL bResetPosition );
BOOL IsSoundPlaying();
