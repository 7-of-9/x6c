#include "CLocalHIS.h"

BOOL CLocalHIS::IsTimeGoodEnoughForLHIS(float fTimeS)
{
	for (int i = 0 ; i < LHIS_MAX ; i ++)
		if (fTimeS < LHIS[i].fTimeS)
			return TRUE ;
	
	return FALSE ;
}

int	CLocalHIS::AddLHISEntry(char *pszName, float fTimeS)
{
	for (int i = 0 ; i < LHIS_MAX ; i ++)
		if (fTimeS < LHIS[i].fTimeS)
		{
			// move all entries below this, down one position.
			// NOTE: the -1 means the last entry on the table is dropped off, and also note
			// that we go *backwards* through the table doing this...
			for (int j = LHIS_MAX - 1 ; j >= i ; j --)
			{
				memcpy(&LHIS[j+1], &LHIS[j], sizeof(_HIS)) ;
			}

			// write new score.
			strcpy(LHIS[i].szName, pszName) ;
			LHIS[i].fTimeS = fTimeS ;

			break ;
		}
	return 1 ;
}

/*
 * NOTE: initial LHIS must be all zero-based OR ascending in times, in order
 * for the above AddLHISEntry to function correctly.
 */
int CLocalHIS::WriteInitialLHIS(char *pszFile)							// w. ENC & chksum
{
	char szBuf[1024] ;	// !!

	_HIS hs ;

	for (int i = 0 ; i < LHIS_MAX ; i ++)
	{
		hs.fTimeS = 35.0f + (float)i ;
		wsprintf(hs.szName, "%c%c%c............", i + 'a', i + 'b', i + 'c') ;
		memcpy(&szBuf[i * sizeof(_HIS)], &hs, sizeof(_HIS)) ;
	}

	Enc(szBuf, LHIS_MAX * sizeof(_HIS), CRY_KEYA, CRY_KEYB, CRY_KEYC) ;
	
	char cCS = CompChkSum(szBuf, LHIS_MAX * sizeof(_HIS)) ;
	return WriteAllNewFile(pszFile, (void*)&szBuf[0], LHIS_MAX * sizeof(_HIS), cCS) ;
}
int CLocalHIS::UpdateLHIS(char *pszFile)								// w. ENC & chsum
{
	char szBuf[1024] ;	// !!

	for (int i = 0 ; i < LHIS_MAX ; i ++)
		memcpy(&szBuf[i * sizeof(_HIS)], &LHIS[i], sizeof(_HIS)) ;

	Enc(szBuf, LHIS_MAX * sizeof(_HIS), CRY_KEYA, CRY_KEYB, CRY_KEYC) ;
	
	char cCS = CompChkSum(szBuf, LHIS_MAX * sizeof(_HIS)) ;
	return WriteAllNewFile(pszFile, (void*)&szBuf[0], LHIS_MAX * sizeof(_HIS), cCS) ;
}
int CLocalHIS::ReadLHIS(char *pszFile, BOOL *pbChkSumOK)				// w. ENC & chsum
{
	char szBuf[FIO_MAXFILELEN] ;
	int n ;
	if ((n = ReadAll(pszFile, (void*)szBuf)) <= 0)
		return 0 ;
	
	char cFileCS, cBufCS ;
	cFileCS = szBuf[n-1] ;
	cBufCS = CompChkSum(szBuf, LHIS_MAX * sizeof(_HIS)) ;
	*pbChkSumOK = cBufCS==cFileCS ;

	Enc(szBuf, LHIS_MAX * sizeof(_HIS), CRY_KEYA, CRY_KEYB, CRY_KEYC) ;

	_HIS hs ;
	for (int i = 0 ; i < LHIS_MAX ; i ++)
	{
		memcpy(&hs, &szBuf[sizeof(_HIS) * i], sizeof(_HIS)) ;
		strcpy(LHIS[i].szName, hs.szName) ;
		LHIS[i].fTimeS = hs.fTimeS ;
	}
	return 1 ;
}

/*
 * NOTE: this will NOT work passed FIO_MAXFILELEN bytes
 */
int CLocalHIS::ReadAll(char *pszFile, void *pvBuffer)
{
	int h, n ;

	h = _open(pszFile, _O_BINARY | _O_RDONLY, 0) ;
	if (h == -1)
		return -1 ;
	
	n = _read(h, pvBuffer, (unsigned long)FIO_MAXFILELEN) ;
	_close(h) ;

	if (n == -1)
		return -2 ;

	return n ;
}
int CLocalHIS::WriteAll(char *pszFile, void *pvBuffer, unsigned long len)
{
	int h, n ;

	h = _open(pszFile, _O_BINARY | _O_WRONLY, 0) ;
	if (h == -1)
		return 0 ;
	
	n = _write(h, pvBuffer, (unsigned long)len) ;
	_close(h) ;

	if (n == -1)
		return 0 ;

	return n ; 
}
int CLocalHIS::WriteAllNewFile(char *pszFile, void *pvBuffer, unsigned long len, char cCS)
{
	int h, n ;

	h = _open(pszFile, _O_BINARY | _O_WRONLY | _O_CREAT, _S_IREAD | _S_IWRITE) ;
	if (h == -1)
		return 0 ;
	
	n = _write(h, pvBuffer, (unsigned long)len) ;
	if (n == -1)
	{
		_close(h) ;
		return 0 ;
	}

	n = _write(h, &cCS, 1) ;
	if (n == -1)
	{
		_close(h) ;
		return 0 ;
	}
	_close(h) ;

	return n ;
}

/*
 * NOTE: keys MUST be @ least 128 chars wide.
 */
void CLocalHIS::Enc(char *pBuf, unsigned long len, char *szKeyA, char *szKeyB, char *szKeyC)
{
	char *p = pBuf ;
	unsigned long i = 0, j = 0 ;

	while (i < len)
	{
		*(p++) ^= (
					*(szKeyA + i % 128) *
					*(szKeyB + i % 128) /
					*(szKeyC + i % 128) +
					*(szKeyB + j % 128) &
					*(szKeyA + j % 128) -
					*(szKeyC + j % 128) 
				  )	  ;
 		i++ ;
		j+=i ;
	}
}
char CLocalHIS::CompChkSum(char *pBuf, unsigned long len)
{
	char *p = pBuf ;
	unsigned long i = 0 ; 
	char cChkSum = 0 ;

	while (i++ < len)
	{
		cChkSum ^= *(p++) ;
	}
	return cChkSum ;
}


