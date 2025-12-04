// KomplexRadixDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "KomplexRadix.h"
#include "KomplexRadixDlg.h"

#include <math.h>
#include <libloaderapi.h>
#include <afxwin.h>
#include "CResizeDlg.h"
#include <afxdd_.h>
#include <Windows.h>
#include <afxwin2.inl>
#include <cmath>
#include <afxstr.h>
#include <cstdlib>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

constexpr auto PI = 3.14159265358979323846;
#define RADDEG	(180.0 / PI)
#define DEGRAD	(PI / 180.0)

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg-Dialogfeld für Anwendungsbefehl "Info"

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialogfelddaten
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// Vom Klassenassistenten generierte Überladungen virtueller Funktionen
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// Keine Nachrichten-Handler
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CKomplexRadixDlg Dialogfeld

CKomplexRadixDlg::CKomplexRadixDlg(CWnd* pParent /*=NULL*/)
	: CResizeDlg(CKomplexRadixDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CKomplexRadixDlg)
		// HINWEIS: Der Klassenassistent fügt hier Member-Initialisierung ein
	//}}AFX_DATA_INIT
	// Beachten Sie, dass LoadIcon unter Win32 keinen nachfolgenden DestroyIcon-Aufruf benötigt
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CKomplexRadixDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKomplexRadixDlg)
	DDX_Control(pDX, IDC_LISTRESULTS, m_listResults);
	DDX_Control(pDX, IDC_SPINDEEPROOT, m_spinDeepRoot);
	DDX_Control(pDX, IDC_STATICRADIXPICTURE, m_staticRadix);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CKomplexRadixDlg, CResizeDlg)
	//{{AFX_MSG_MAP(CKomplexRadixDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_CALC, OnCalc)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINANGLE, OnDeltaposSpinangle)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINDEEPROOT, OnDeltaposSpindeeproot)
	ON_WM_VSCROLL()
	//}}AFX_MSG_MAP
	ON_WM_SIZE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CKomplexRadixDlg Nachrichten-Handler

BOOL CKomplexRadixDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Hinzufügen des Menübefehls "Info..." zum Systemmenü.

	// IDM_ABOUTBOX muss sich im Bereich der Systembefehle befinden.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{	
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Symbol für dieses Dialogfeld festlegen. Wird automatisch erledigt
	//  wenn das Hauptfenster der Anwendung kein Dialogfeld ist
	SetIcon(m_hIcon, TRUE);			// Großes Symbol verwenden
	SetIcon(m_hIcon, FALSE);		// Kleines Symbol verwenden
	
	// ZU ERLEDIGEN: Hier zusätzliche Initialisierung einfügen

	SetDlgItemText(IDC_EDITANGLE,"90");
	SetDlgItemText(IDC_EDITDEEPROOT,"5");

	m_spinDeepRoot.SetRange32(UD_MAXVAL,1);
	/*SetWindowLong(m_spinDeepRoot.GetSafeHwnd(),GWL_STYLE,
		          GetWindowLong(m_spinDeepRoot.GetSafeHwnd(),GWL_STYLE)|UDS_NOTHOUSANDS);*/

	SetMinMaxInfo(700, 500);

	AddHorElement(&m_staticRadix, false);
	AddVerElement(&m_staticRadix, false);

	AddVerElement(&m_listResults, false);

	AddHorElement(IDCANCEL);
	AddVerElement(IDCANCEL);

	AddVerElement(IDC_CALC);

	CalcRadix();
	
	return TRUE;  // Geben Sie TRUE zurück, außer ein Steuerelement soll den Fokus erhalten
}

void CKomplexRadixDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// Wollen Sie Ihrem Dialogfeld eine Schaltfläche "Minimieren" hinzufügen, benötigen Sie 
//  den nachstehenden Code, um das Symbol zu zeichnen. Für MFC-Anwendungen, die das 
//  Dokument/Ansicht-Modell verwenden, wird dies automatisch für Sie erledigt.

void CKomplexRadixDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // Gerätekontext für Zeichnen

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Symbol in Client-Rechteck zentrieren
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Symbol zeichnen
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();

		DrawRadix();
	}
}

// Die Systemaufrufe fragen den Cursorform ab, die angezeigt werden soll, während der Benutzer
//  das zum Symbol verkleinerte Fenster mit der Maus zieht.
HCURSOR CKomplexRadixDlg::OnQueryDragIcon()
{
	return (HCURSOR)m_hIcon;
}

void CKomplexRadixDlg::CalcRadix()
{
CString str;
double x,y;
long dx;
int n,k;
RECT rc;

	GetDlgItemText(IDC_EDITANGLE, str);
	x = atof(str) * DEGRAD;

	n = GetDlgItemInt(IDC_EDITDEEPROOT);
	if(n <= 0)
		n = 1;

	m_staticRadix.GetClientRect(&rc);
	
	dx = rc.right - rc.bottom;

	rc.left += dx / 2;
	rc.right -= dx / 2;

	m_radius = (double)(rc.right - rc.left) / 2.0;

	m_nPoints = n;

	if(m_points)
		delete [] m_points;

	m_points = new POINT[n];

	m_listResults.ResetContent();

	k = 0;
	while(k != n)
		{
		y = (x + 2 * PI * k) / n;

		str.Format("%.04f°", y * RADDEG);
		m_listResults.InsertString(-1, LPCTSTR(str));

		m_points[k].x = (long)(m_radius * cos(y));
		m_points[k].y = (long)(m_radius * sin(y) * -1.0);

		++k;
		}
}

void CKomplexRadixDlg::DrawRadix()
{
	CDC *pDC = m_staticRadix.GetDC();
	int iSaveDC = pDC->SaveDC();
	CString str;
	RECT rc;
	long dx;

	pDC->SetBkMode(TRANSPARENT);

	m_staticRadix.GetClientRect(&rc);

	pDC->FillRect(&CRect(rc.left + 1, rc.top + 1, rc.right - 1, rc.bottom - 1), 
		          &CBrush(GetSysColor(COLOR_3DFACE)));

	dx = rc.right-rc.bottom;

	rc.left += dx/2;
	rc.right -= dx/2;

	CPen pen(PS_SOLID, 2, RGB(255, 0, 0));
	CPen* pOldPen = pDC->SelectObject(&pen);

	// Keine Füllung: NULL_BRUSH
	HGDIOBJ hOldBrush = pDC->SelectStockObject(NULL_BRUSH);

	pDC->Ellipse(&rc);

	pDC->SelectObject(hOldBrush);
	pDC->SelectObject(pOldPen);
	pen.DeleteObject();

	pDC->SetViewportOrg((rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2);

	pDC->LineTo(0, (rc.top + rc.bottom) / 2);
	pDC->LineTo(0, (rc.top + rc.bottom) / -2);

	pDC->MoveTo(0,0);
	pDC->LineTo((rc.top+rc.bottom)/-2,0);
	pDC->LineTo((rc.top+rc.bottom)/2,0);

	pDC->TextOut((rc.left + rc.right) / 2 - 15, 0, "1", 1);
	pDC->TextOut((rc.left + rc.right) / -2 + 10, 0, "-1", 2);
	pDC->TextOut(5, (rc.top + rc.bottom) / 2 - 20, "-i", 2);
	pDC->TextOut(5, (rc.top + rc.bottom) / -2 + 5, "i", 1);

	pen.CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
	pOldPen = pDC->SelectObject(&pen);

	pDC->MoveTo(m_points[0]);
	pDC->PolylineTo(m_points, m_nPoints);
	pDC->LineTo(m_points[0]);
	
	pDC->RestoreDC(iSaveDC);

	m_staticRadix.ReleaseDC(pDC);
}

void CKomplexRadixDlg::OnCalc() 
{
	CalcRadix();
	DrawRadix();	
}

void CKomplexRadixDlg::OnDeltaposSpinangle(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NMUPDOWN* pNMUpDown = (NMUPDOWN*)pNMHDR;

	CString str;
	double x;

	GetDlgItemText(IDC_EDITANGLE,str);
	x = atof(str) + (double)pNMUpDown->iDelta / -2.0;

	str.Format("%f",x);
	SetDlgItemText(IDC_EDITANGLE, LPCTSTR(str));

	CalcRadix();
	DrawRadix();

	*pResult = 0;
}

void CKomplexRadixDlg::OnDeltaposSpindeeproot(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NMUPDOWN* pNMUpDown = (NMUPDOWN*)pNMHDR;
	
	pNMUpDown->iDelta *= -1;

	*pResult = 0;
}

void CKomplexRadixDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	if(pScrollBar->GetDlgCtrlID() == IDC_SPINDEEPROOT)
		{
		CalcRadix();
		DrawRadix();
		}

	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CKomplexRadixDlg::OnSize(UINT nType, int cx, int cy)
{
	CResizeDlg::OnSize(nType, cx, cy);

	if (IsWindow(m_staticRadix.GetSafeHwnd()))
	{
		CalcRadix();
		DrawRadix(); 
	}
	
}