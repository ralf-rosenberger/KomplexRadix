// KomplexRadix.h : Haupt-Header-Datei für die Anwendung KOMPLEXRADIX
//

#if !defined(AFX_KOMPLEXRADIX_H__E4EABFB1_9CC8_4956_9513_B07A6D8EA52E__INCLUDED_)
#define AFX_KOMPLEXRADIX_H__E4EABFB1_9CC8_4956_9513_B07A6D8EA52E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// Hauptsymbole

/////////////////////////////////////////////////////////////////////////////
// CKomplexRadixApp:
// Siehe KomplexRadix.cpp für die Implementierung dieser Klasse
//

class CKomplexRadixApp : public CWinApp
{
public:
	CKomplexRadixApp();

// Überladungen
	// Vom Klassenassistenten generierte Überladungen virtueller Funktionen
	//{{AFX_VIRTUAL(CKomplexRadixApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementierung

	//{{AFX_MSG(CKomplexRadixApp)
		// HINWEIS - An dieser Stelle werden Member-Funktionen vom Klassen-Assistenten eingefügt und entfernt.
		//    Innerhalb dieser generierten Quelltextabschnitte NICHTS VERÄNDERN!
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // !defined(AFX_KOMPLEXRADIX_H__E4EABFB1_9CC8_4956_9513_B07A6D8EA52E__INCLUDED_)
