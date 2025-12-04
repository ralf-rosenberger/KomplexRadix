// KomplexRadixDlg.h : Header-Datei
//

#include "CResizeDlg.h"
#include <Windows.h>
#include <afxwin.h>
#include "resource.h"
#include <atltypes.h>

#if !defined(AFX_KOMPLEXRADIXDLG_H__5AEF531C_7E9C_482F_9614_CFF62BD36C68__INCLUDED_)
#define AFX_KOMPLEXRADIXDLG_H__5AEF531C_7E9C_482F_9614_CFF62BD36C68__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CKomplexRadixDlg Dialogfeld

class CKomplexRadixDlg : public CResizeDlg
{
// Konstruktion
public:
	CKomplexRadixDlg(CWnd* pParent = NULL);	// Standard-Konstruktor

// Dialogfelddaten
	//{{AFX_DATA(CKomplexRadixDlg)
	enum { IDD = IDD_KOMPLEXRADIX_DIALOG };
	CListBox	m_listResults;
	CSpinButtonCtrl	m_spinDeepRoot;
	CStatic	m_staticRadix;
	//}}AFX_DATA

	// Vom Klassenassistenten generierte Überladungen virtueller Funktionen
	//{{AFX_VIRTUAL(CKomplexRadixDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	HICON m_hIcon;

	// Generierte Message-Map-Funktionen
	//{{AFX_MSG(CKomplexRadixDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnCalc();
	afx_msg void OnDeltaposSpinangle(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpindeeproot(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	double m_radius = 0.00;
	DWORD m_nPoints = 0L;
	POINT* m_points = nullptr;
	void CalcRadix(void);
	void DrawRadix(void);
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // !defined(AFX_KOMPLEXRADIXDLG_H__5AEF531C_7E9C_482F_9614_CFF62BD36C68__INCLUDED_)
