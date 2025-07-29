VERSION 5.00
Begin VB.Form frmSplash 
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   7575
   ClientLeft      =   45
   ClientTop       =   45
   ClientWidth     =   7515
   ControlBox      =   0   'False
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7575
   ScaleWidth      =   7515
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Visible         =   0   'False
   Begin VB.CommandButton cmdOK 
      Cancel          =   -1  'True
      Caption         =   "OK"
      Default         =   -1  'True
      Height          =   345
      Left            =   6480
      TabIndex        =   12
      Tag             =   "1071"
      Top             =   7080
      Width           =   855
   End
   Begin VB.Frame FramePack 
      Caption         =   "Version.pack"
      Height          =   855
      Left            =   120
      TabIndex        =   8
      Tag             =   "1049"
      Top             =   6000
      Width           =   7335
      Begin VB.Label LabelServer 
         Caption         =   "Serveur.:."
         Height          =   255
         Left            =   240
         TabIndex        =   11
         Tag             =   "5741"
         Top             =   360
         Width           =   1455
      End
      Begin VB.Label LabelStudio 
         Caption         =   "Studio.:."
         Height          =   255
         Left            =   2160
         TabIndex        =   10
         Tag             =   "5742"
         Top             =   360
         Width           =   1455
      End
      Begin VB.Label LabelDB 
         Caption         =   "Base de données.:."
         Height          =   255
         Left            =   4080
         TabIndex        =   9
         Tag             =   "5743"
         Top             =   360
         Width           =   2895
      End
   End
   Begin VB.PictureBox PictureLogo 
      AutoSize        =   -1  'True
      Height          =   255
      Left            =   6000
      ScaleHeight     =   195
      ScaleWidth      =   195
      TabIndex        =   6
      Top             =   7200
      Visible         =   0   'False
      Width           =   255
   End
   Begin VB.Frame fraMainFrame 
      Height          =   5415
      Left            =   120
      TabIndex        =   0
      Top             =   0
      Width           =   7305
      Begin VB.Label LabelVersion 
         Caption         =   "Version.:."
         Height          =   255
         Left            =   120
         TabIndex        =   7
         Tag             =   "1051"
         Top             =   240
         Width           =   2295
      End
      Begin VB.Image ImageLogo 
         Height          =   3360
         Left            =   120
         Picture         =   "frmSplash.frx":0000
         Stretch         =   -1  'True
         Top             =   720
         Width           =   7065
      End
      Begin VB.Line LineCenterH 
         Visible         =   0   'False
         X1              =   3600
         X2              =   3840
         Y1              =   2400
         Y2              =   2400
      End
      Begin VB.Line LineCenterV 
         Visible         =   0   'False
         X1              =   3720
         X2              =   3720
         Y1              =   2280
         Y2              =   2520
      End
      Begin VB.Label Label3 
         Caption         =   "Label3"
         Height          =   255
         Left            =   240
         TabIndex        =   5
         Tag             =   "5236"
         Top             =   5040
         Width           =   6855
      End
      Begin VB.Label Label2 
         Caption         =   "Label2"
         Height          =   255
         Left            =   240
         TabIndex        =   4
         Tag             =   "5235"
         Top             =   4800
         Width           =   6855
      End
      Begin VB.Label Label1 
         Caption         =   "Label1"
         Height          =   255
         Left            =   240
         TabIndex        =   3
         Tag             =   "5234"
         Top             =   4560
         Width           =   6855
      End
      Begin VB.Label LabelRight 
         Alignment       =   1  'Right Justify
         Caption         =   ".Copyright (c) 2001-2007 Technilog."
         Height          =   255
         Left            =   2760
         TabIndex        =   1
         Tag             =   "1048"
         Top             =   240
         Visible         =   0   'False
         Width           =   4215
      End
      Begin VB.Label lblWarning 
         Caption         =   "Avertissement.:."
         Height          =   255
         Index           =   0
         Left            =   240
         TabIndex        =   2
         Tag             =   "5233"
         Top             =   4320
         Width           =   6855
      End
   End
   Begin VB.Label LabelLicence 
      Caption         =   "Licence."
      Height          =   255
      Left            =   240
      TabIndex        =   13
      Tag             =   "1050"
      Top             =   5640
      Width           =   7095
   End
   Begin VB.Line LineAbout 
      X1              =   120
      X2              =   7440
      Y1              =   7080
      Y2              =   7080
   End
End
Attribute VB_Name = "frmSplash"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If G_bAbout = True Then
        If (KeyCode = vbKeyEscape) Then
            Unload Me
        End If
        If (KeyCode = vbKeyReturn) Then
            CmdOK_Click
        End If
    End If

End Sub

Private Sub Form_Load()
Dim iMaxLogoWidth As Integer
Dim iMaxLogoHeight As Integer
Dim iReturn As Integer
Dim lVersionAPI As Long
Dim lRevisionAPI As Long
Dim szIDAPI As String
Dim szPack As String
Dim rs As Recordset

    DllLoadResStrings Me
    
    If (G_CheminFicLogo <> CHAINE_VIDE) Then
        On Error GoTo fin
        'la taille de ImageBox en conception donne la taille maxi de l'image possible
        iMaxLogoWidth = Me.ImageLogo.Width
        iMaxLogoHeight = Me.ImageLogo.Height
        
        'PictureBox en AutoSize = True donne les dimensions reelles de l'image
        Me.PictureLogo.Picture = LoadPicture(CStr(G_CheminFicLogo))
        
        If Me.PictureLogo.Width < iMaxLogoWidth And Me.PictureLogo.Height < iMaxLogoHeight Then
            'image plus petite en largeur et hauteur: adaptation des dimensions
            Me.ImageLogo.Width = Me.PictureLogo.Width
            Me.ImageLogo.Height = Me.PictureLogo.Height
            
        ElseIf Me.PictureLogo.Width < iMaxLogoWidth And Me.PictureLogo.Height > iMaxLogoHeight Then
            'image trop haute: adaptation sur la hauteur et reduction de la largeur en proportion
            Me.ImageLogo.Width = Me.ImageLogo.Width * iMaxLogoHeight / Me.PictureLogo.Height
            
        ElseIf Me.PictureLogo.Width > iMaxLogoWidth And Me.PictureLogo.Height < iMaxLogoHeight Then
            'image trop large: adaptation sur la largeur et reduction de la hauteur en proportion
            Me.ImageLogo.Height = Me.ImageLogo.Height * iMaxLogoWidth / Me.PictureLogo.Width
            
        Else
            'image plus grande en largeur et hauteur
            If (iMaxLogoHeight / Me.PictureLogo.Height) > (iMaxLogoWidth / Me.PictureLogo.Width) Then
                'image plus haute que large: adaptation sur la hauteur
                Me.ImageLogo.Height = Me.ImageLogo.Height * iMaxLogoHeight / Me.PictureLogo.Height
            Else
                'image plus large que haute: adaptation sur la largeur
                Me.ImageLogo.Width = Me.ImageLogo.Width * iMaxLogoWidth / Me.PictureLogo.Width
            End If
        End If
        
        'chargement de l'image
        Me.ImageLogo.Picture = LoadPicture(CStr(G_CheminFicLogo))
        
        'centrage de la fenetre
        Me.ImageLogo.Top = (Me.LineCenterV.Y1 + Me.LineCenterV.Y2) / 2 - (Me.ImageLogo.Height / 2)
        Me.ImageLogo.Left = (Me.LineCenterH.X1 + Me.LineCenterH.X2) / 2 - (Me.ImageLogo.Width / 2)
        
        On Error GoTo 0
    End If
    
fin:

    If G_bAbout = False Then
        Me.Height = Me.LineAbout.Y1
    Else
        Me.LineAbout.Visible = False
        
    End If
    
    'version
    'iReturn = DevIODBVBTRGetRevision(RevisionAPI)
    'iReturn = DevIODBVBTRGetVersion(VersionAPI)
    'Me.LabelVersion.Caption = DllLoadResString(CLng(1051)) & CStr(lVersionAPI) & CH_POINT & CStr(lRevisionAPI)
    Me.LabelVersion.Caption = Me.LabelVersion.Caption & App.Major & CH_POINT & App.Minor & App.Revision
    
    szIDAPI = String(256, 0)
    szPack = String(256, 0)
    iReturn = DevIODBVBTRGetIDAPI(szIDAPI, szPack)
    
    'licence
    Me.LabelLicence.Caption = szIDAPI
    
    'serveur
    Me.LabelServer.Caption = Me.LabelServer.Caption & szPack
    
    'base de donnees
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_VERSION_DEVIO)
    Call rsCount(rs)
    Me.LabelDB.Caption = Me.LabelDB.Caption & rs(COL_VERSION_PACK)
    
    'devio studio
    Me.LabelStudio.Caption = Me.LabelStudio.Caption & STUDIO_VERSION_PACK
    
    
End Sub

Private Sub CmdOK_Click()
    Unload Me
End Sub



