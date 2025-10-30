#define WINDOWS_LEAN_AND_MEAN
#include <windows.h>

class CThread
{
protected:
  HANDLE  d_threadHandle;
  DWORD   d_threadID;
  bool    d_bIsRunning;

public:
  CThread();
  virtual ~CThread();

  void Begin();
  void End();
  bool IsRunning();

  virtual DWORD ThreadProc();
};