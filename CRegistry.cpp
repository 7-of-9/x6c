#include "CRegistry.h"

/*
 * NOTE: assumes base reg. path of hkey_local_machine\software\xlr8a
 *       and won't work on values > 1024 bytes
 */
int CRegistry::RegRead(char *pszKey, char *pszVal)
{
	HKEY key ;
	unsigned char szData[1024] ;
	DWORD lSize = 1024 ;
	DWORD lType = REG_BINARY ;
	
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE,
				     "SOFTWARE\\xlr8a",
					 0,
					 KEY_ALL_ACCESS,
					 (PHKEY)&key) != ERROR_SUCCESS)
		return 0 ;

	if (RegQueryValueEx(key, pszKey, 0,
						&lType,	szData, &lSize) != ERROR_SUCCESS)
		return 0 ;

	strcpy(pszVal, (const char*)szData) ;

	RegCloseKey(key) ;
	return 1 ;
}

int CRegistry::RegWrite(char *pszKey, char *pszVal)
{
	HKEY key ;
	
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE,
				     "SOFTWARE\\xlr8a",
					 0,
					 KEY_ALL_ACCESS,
					 (PHKEY)&key) != ERROR_SUCCESS)
		return 0 ;

	if (RegSetValueEx(key, pszKey, 0,
					  REG_SZ, (const unsigned char*)pszVal, strlen((const char*)pszVal)) != ERROR_SUCCESS)
		return 0 ;

	RegCloseKey(key) ;
	return 1 ;
}