
#include "CThread.h"
 
static DWORD WINAPI CThreadProc( CThread *pThis ) ;

CThread::CThread()
{
  d_threadID = 0;
  d_threadHandle = NULL;
  d_bIsRunning = false;
}


CThread::~CThread()
{
  End();
}

 
void CThread::Begin()
{
//#if defined( _WIN32 ) && defined( _MT )
  if( d_threadHandle )
    End();  // just to be safe.

  // Start the thread.
  d_threadHandle = CreateThread( NULL,
                                 0,
                                 (LPTHREAD_START_ROUTINE)CThreadProc,
                                 this,
                                 0,
                                 (LPDWORD)&d_threadID );
  
  //SetThreadPriority(d_threadHandle, THREAD_PRIORITY_IDLE) ;
  if( d_threadHandle == NULL )
  {
    // Arrooga! Dive, dive!  And deal with the error, too!
  }
  d_bIsRunning = true;
//#endif
}

 
static DWORD WINAPI CThreadProc( CThread *pThis )
{
  return pThis->ThreadProc();
}

 
DWORD CThread::ThreadProc()
{
  return 0;
}



void CThread::End()
{
//#if defined( _WIN32 ) && defined( _MT )
  if( d_threadHandle != NULL )
  {
    d_bIsRunning = false;
    WaitForSingleObject( d_threadHandle, INFINITE );
    CloseHandle( d_threadHandle );
    d_threadHandle = NULL;
  }
//#endif
}

 
 
