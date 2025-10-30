#include <windows.h>

#ifndef __REGISTRY__
#define __REGISTRY__

class CRegistry
{
public:
	int RegRead(char *pszKey, char *pszVal) ;
	int RegWrite(char *pszKey, char *pszVal) ;
} ;

#endif