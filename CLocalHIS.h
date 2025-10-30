#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef __LOCALHIS__
#define __LOCALHIS__

#include "x2yStructs.h"

#define FIO_MAXFILELEN	1024 * 32

#define CRY_KEYA		"’óGTÂ«ˆ—&9óV+¢‹W.“ŸR££9hşü2±Á.çªÃ†„e$õÅ70.°†ˆfÏyö„w¶ã..(¡âÅ.^A-˜÷`F#.)ê~g9Íá^+­\1.Îse`ª U¤äŠ.;BïNï.Hªêd.jü5..îõe@dR°w (c)MAD"
#define CRY_KEYB		"ˆ”JMÆ.ÂĞµ jÜÊVBScriptRND!!!CGÔÒ–ûè:±ú>ˆ.ÿ¬.“..ÌI KaMòúfG)*¥ii¶S¡5/•.uçCÈaJê¡ m.±éÕ.‹ên­€ƒvZgE.>ú.d]}(yB Š(ï§d.ÈuÀ˜Ô.6.. 2000AD"
#define CRY_KEYC		"îì*<aì’ !Wh†ëpï¹:.«çÉNs[QUÆcn™c›á/.nøxÉÙL.îrª¦ö©Tı8OhóüU °ÕÕ=Á1V=v/LÔ‰¯Ş.°ì.TÖQ‹ÒKe:BÈÆÇÆóY..ì‹jŠ#ÜÕglŸó.UûØÁ·6GX‹3%‚ÿ9-`  peace"

#define LHIS_MAX		20

class CLocalHIS
{
public:
	_HIS					LHIS[LHIS_MAX] ;

	// GENERIC FILE I/O (w/ CHKSUM)
	int						ReadAll(char *pszFile, void *pvBuffer) ;
	int						WriteAll(char *pszFile, void *pvBuffer, unsigned long len) ;
	int						WriteAllNewFile(char *pszFile, void *pvBuffer, unsigned long len, char cCS) ;

	// ENC & CHKSUM (3 x 128-byte keys)
	void					Enc(char *pBuf, unsigned long len, char *szKeyA, char *szKeyB, char *szKeyC) ;
	char					CompChkSum(char *pBuf, unsigned long len) ;

	// LHIS FILE I/O (w/ ENC & CHKSUM)
	int						WriteInitialLHIS(char *pszFile) ;
	int						ReadLHIS(char *pszFile, BOOL *pbChkSumOK) ;
	int						UpdateLHIS(char *pszFile) ;

	// LHIS maintanance
	BOOL					IsTimeGoodEnoughForLHIS(float fTimeS) ;
	int						AddLHISEntry(char *pszName, float fTimeS) ;
} ;

#endif