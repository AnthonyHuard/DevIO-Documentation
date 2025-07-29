VERSION 5.00
Begin VB.Form frmAbout 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "À propos de DevioStudio"
   ClientHeight    =   4860
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   7500
   ClipControls    =   0   'False
   Icon            =   "frmAbout.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4860
   ScaleWidth      =   7500
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1069"
   Begin VB.PictureBox PictureLogo 
      AutoSize        =   -1  'True
      Height          =   255
      Left            =   6840
      ScaleHeight     =   195
      ScaleWidth      =   195
      TabIndex        =   3
      Top             =   3960
      Visible         =   0   'False
      Width           =   255
   End
   Begin VB.CommandButton cmdOK 
      Cancel          =   -1  'True
      Caption         =   "OK"
      Default         =   -1  'True
      Height          =   345
      Left            =   6360
      TabIndex        =   0
      Tag             =   "1071"
      Top             =   4320
      Width           =   870
   End
   Begin VB.Line LineCenterV 
      Visible         =   0   'False
      X1              =   3840
      X2              =   3840
      Y1              =   1680
      Y2              =   1920
   End
   Begin VB.Line LineCenterH 
      Visible         =   0   'False
      X1              =   3720
      X2              =   3960
      Y1              =   1800
      Y2              =   1800
   End
   Begin VB.Image ImageLogo 
      Height          =   3360
      Left            =   240
      Picture         =   "frmAbout.frx":000C
      Stretch         =   -1  'True
      Top             =   120
      Width           =   7065
   End
   Begin VB.Label ChID 
      Caption         =   "Label3"
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Top             =   4440
      Width           =   5655
   End
   Begin VB.Label ChVersionAPI 
      Caption         =   "DevioStudio Version :1.2"
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1051"
      Top             =   3960
      Width           =   2295
   End
End
Attribute VB_Name = "frmAbout"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Private Sub Form_Load()
Dim IDAPI As String
Dim Retour As Integer
Dim VersionAPI As Long
Dim RevisionAPI As Long
Dim iMaxLogoWidth As Integer
Dim iMaxLogoHeight As Integer
Dim szPack As String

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
    IDAPI = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    RevisionAPI = 0
    VersionAPI = 0
    Retour = DevIODBVBTRGetRevision(RevisionAPI)
    Retour = DevIODBVBTRGetVersion(VersionAPI)
    Retour = DevIODBVBTRGetIDAPI(IDAPI, szPack)
    ChVersionAPI.Caption = DllLoadResString(CLng(1051)) & CStr(VersionAPI) & CH_POINT & CStr(RevisionAPI)
    ChID.Caption = IDAPI
    
    
    
End Sub

Private Sub CmdOK_Click()
    Unload Me
End Sub


