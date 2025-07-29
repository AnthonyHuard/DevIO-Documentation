VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmListeSurvTab 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "donnees"
   ClientHeight    =   5880
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   4665
   Icon            =   "FrmListeSurvTab.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5880
   ScaleWidth      =   4665
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Begin VB.Timer TimerLecture 
      Enabled         =   0   'False
      Left            =   195
      Top             =   5235
   End
   Begin VB.CommandButton BtRetour 
      Caption         =   "Retour"
      Height          =   375
      Left            =   2955
      TabIndex        =   0
      Tag             =   "5381"
      Top             =   5220
      Width           =   1455
   End
   Begin MSComctlLib.ListView ListViewTab 
      Height          =   4770
      Left            =   255
      TabIndex        =   1
      Top             =   255
      Width           =   4155
      _ExtentX        =   7329
      _ExtentY        =   8414
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
End
Attribute VB_Name = "FrmListeSurvTab"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtRetour_Click()
    Unload Me
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    Me.Caption = G_TabListeSurv(G_IndTabListeSurv).szMnemo
    'on demarre la lecture
    TimerLecture.Interval = G_lFreqLecture
    TimerLecture.Enabled = True
    InitListeTab
End Sub

Sub InitListeTab()
Dim clmAdd, i, itmadd
    'clear des entetes de colonnes
    ListViewTab.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Indice
    Set clmAdd = ListViewTab.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5326)))
    clmAdd.Width = 1500
    'Valeur
    Set clmAdd = ListViewTab.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5325)))
    clmAdd.Width = 3000
    
    'List view style rapport
    ListViewTab.View = lvwReport
    
    'clear des colonnes
    ListViewTab.ListItems.Clear
    
        
    For i = 0 To G_TabListeSurv(G_IndTabListeSurv).usNbElt - 1
        'Renseigne l'Indice
        Set itmadd = ListViewTab.ListItems.Add(Text:=CStr(i))
        
        If (G_TabListeSurv(G_IndTabListeSurv).usType <> DEVIO_DATA_STRING) Then
            'Renseigne la valeur
            itmadd.SubItems(1) = CH_ZERO
        End If
    Next i
    
End Sub

Private Sub TimerLecture_Timer()
Dim stRead As DEVIOEXPREAD
Dim Retour As Integer
Dim szValeur As String
Dim stReadValeur As DEVIOEXPREADVALEUR
Dim itmadd, Y, i
Dim szNomLong  As String

    stRead.iTypeAcces = DEVIO_MEMORY
    If (G_TabListeSurv(G_IndTabListeSurv).szNomEq = CHAINE_VIDE) Then
        szNomLong = G_TabListeSurv(G_IndTabListeSurv).szMnemo
    Else
        szNomLong = G_TabListeSurv(G_IndTabListeSurv).szNomEq & SEPARATEUR_NOMLONG & G_TabListeSurv(G_IndTabListeSurv).szMnemo
    End If
    stRead.pszMnemo = szNomLong
    stRead.iType = G_TabListeSurv(G_IndTabListeSurv).usType
    'affichage de type tableau
    stReadValeur.iTypeAffTableau = 1
    stRead.iNbElt = G_TabListeSurv(G_IndTabListeSurv).usNbElt
    stRead.lTpsTraitement = 0
    Retour = DevIOEXPVBRead(stRead)
    If (Retour = DEVIO_RETOUR_OK) Then
        For stReadValeur.iIndElt = 0 To G_TabListeSurv(G_IndTabListeSurv).usNbElt - 1
            stReadValeur.iTypeAff = G_TypeAff
            stReadValeur.iNbElt = stRead.iNbElt
            stReadValeur.iType = stRead.iType
            Retour = DevIOEXPVBReadValeur(stReadValeur)
            If (Retour = DEVIO_RETOUR_OK) Then
                Set itmadd = ListViewTab.ListItems.Item(stReadValeur.iIndElt + 1)
                    itmadd.SubItems(1) = stReadValeur.pszValeur
            End If
        Next stReadValeur.iIndElt
    End If
End Sub

