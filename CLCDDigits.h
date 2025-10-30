#ifndef __LCDDisplay__
#define __LCDDisplay__

class CLCDDigits
{
public:
	CLCDDigits::CLCDDigits() ;
	CLCDDigits::~CLCDDigits() ;
	void CLCDDigits::SetSize(int nPixels) ;
	void CLCDDigits::SetColor(float R, float G, float B) ;
	void CLCDDigits::RenderDigits(LPDIRECT3DDEVICE7 pDev, char *szDigits, int x, int y) ;

protected:
	int m_nPixels ;
	float m_fR, m_fG, m_fB ;

	D3DTLVERTEX tlvMainH[6] ;
	D3DTLVERTEX tlvMainV[6] ;
	D3DTLVERTEX tlvMainDot[4] ;
	
	void CLCDDigits::RenderUnilluminated(LPDIRECT3DDEVICE7 pDev, int topx, int topy, char digit) ;
	
} ;

#endif // __LCDDisplay__