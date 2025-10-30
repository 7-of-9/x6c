
HRESULT CreateStreamingBuffer();
HRESULT UpdateProgress();
HRESULT FillBuffer( BOOL bLooped );
HRESULT WriteToBuffer( BOOL bLooped, VOID* pbBuffer, DWORD dwBufferLength );
HRESULT RestoreBuffers( BOOL bLooped );