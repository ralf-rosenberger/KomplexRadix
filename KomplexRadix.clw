; CLW-Datei enthält Informationen für den MFC-Klassen-Assistenten

[General Info]
Version=1
LastClass=CKomplexRadixDlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "KomplexRadix.h"

ClassCount=3
Class1=CKomplexRadixApp
Class2=CKomplexRadixDlg
Class3=CAboutDlg

ResourceCount=3
Resource1=IDD_ABOUTBOX
Resource2=IDR_MAINFRAME
Resource3=IDD_KOMPLEXRADIX_DIALOG

[CLS:CKomplexRadixApp]
Type=0
HeaderFile=KomplexRadix.h
ImplementationFile=KomplexRadix.cpp
Filter=N

[CLS:CKomplexRadixDlg]
Type=0
HeaderFile=KomplexRadixDlg.h
ImplementationFile=KomplexRadixDlg.cpp
Filter=D
BaseClass=CDialog
VirtualFilter=dWC
LastObject=CKomplexRadixDlg

[CLS:CAboutDlg]
Type=0
HeaderFile=KomplexRadixDlg.h
ImplementationFile=KomplexRadixDlg.cpp
Filter=D

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[DLG:IDD_KOMPLEXRADIX_DIALOG]
Type=1
Class=CKomplexRadixDlg
ControlCount=11
Control1=IDC_EDITANGLE,edit,1350631552
Control2=IDC_SPINANGLE,msctls_updown32,1342177440
Control3=IDC_EDITDEEPROOT,edit,1350631552
Control4=IDC_SPINDEEPROOT,msctls_updown32,1342177458
Control5=IDOK,button,1342242817
Control6=IDCANCEL,button,1342242816
Control7=IDC_STATICRADIXPICTURE,static,1342177287
Control8=IDC_STATIC,static,1342308352
Control9=IDC_STATIC,static,1342308352
Control10=IDC_CALC,button,1342242816
Control11=IDC_LISTRESULTS,listbox,1352728835

