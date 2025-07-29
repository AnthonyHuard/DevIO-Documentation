VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmEqExpl 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   7110
   ClientLeft      =   2160
   ClientTop       =   405
   ClientWidth     =   8955
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7110
   ScaleWidth      =   8955
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5072"
   Visible         =   0   'False
   Begin MSComctlLib.ListView ListeStatus 
      Height          =   1500
      Left            =   375
      TabIndex        =   26
      Top             =   4365
      Width           =   8190
      _ExtentX        =   14446
      _ExtentY        =   2646
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin VB.CommandButton BtDeconnexion 
      Caption         =   "Déconnexion"
      Height          =   375
      Left            =   5400
      TabIndex        =   25
      Tag             =   "5329"
      Top             =   6255
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmEqExpl.frx":0000
      Height          =   375
      Left            =   6930
      TabIndex        =   24
      Tag             =   "5018"
      Top             =   6255
      Width           =   1455
   End
   Begin VB.CommandButton BtConnexion 
      Caption         =   "Connexion"
      Height          =   375
      Left            =   3885
      TabIndex        =   23
      Tag             =   "5328"
      Top             =   6255
      Width           =   1455
   End
   Begin VB.Frame FrameTypeAcces 
      Caption         =   "Frame1"
      Height          =   990
      Left            =   375
      TabIndex        =   19
      Tag             =   "5320"
      Top             =   2175
      Width           =   8190
      Begin VB.OptionButton OptionSynchrone 
         Caption         =   "Option1"
         Height          =   255
         Left            =   495
         TabIndex        =   22
         Tag             =   "5258"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionAssynchrone 
         Caption         =   "Option2"
         Height          =   255
         Left            =   3082
         TabIndex        =   21
         Tag             =   "5321"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionMemoire 
         Caption         =   "Option3"
         Enabled         =   0   'False
         Height          =   255
         Left            =   5670
         TabIndex        =   20
         Tag             =   "5322"
         Top             =   405
         Width           =   2040
      End
   End
   Begin VB.TextBox ChInterf 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6660
      MaxLength       =   15
      TabIndex        =   18
      Top             =   1620
      Width           =   1770
   End
   Begin VB.CheckBox CheckConnect 
      Alignment       =   1  'Right Justify
      Caption         =   "Check4"
      Enabled         =   0   'False
      Height          =   375
      Left            =   6120
      TabIndex        =   8
      Tag             =   "5227"
      Top             =   1080
      Value           =   1  'Checked
      Width           =   2265
   End
   Begin VB.TextBox chNbReprise 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   7590
      MaxLength       =   3
      TabIndex        =   7
      Top             =   3885
      Width           =   735
   End
   Begin VB.TextBox chAttente 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   3315
      MaxLength       =   6
      TabIndex        =   6
      Top             =   3870
      Width           =   735
   End
   Begin VB.TextBox chDelaiInact 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   7590
      MaxLength       =   6
      TabIndex        =   5
      Top             =   3405
      Width           =   735
   End
   Begin VB.TextBox chDelaiSession 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   3315
      MaxLength       =   6
      TabIndex        =   4
      Top             =   3405
      Width           =   735
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2025
      TabIndex        =   3
      Top             =   1620
      Width           =   2535
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2025
      TabIndex        =   2
      Top             =   1145
      Width           =   2535
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2025
      TabIndex        =   1
      Top             =   670
      Width           =   6435
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2025
      TabIndex        =   0
      Top             =   195
      Width           =   3045
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   645
      X2              =   3885
      Y1              =   6630
      Y2              =   6615
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H00E0E0E0&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   645
      Left            =   420
      Top             =   6075
      Width           =   8130
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   420
      X2              =   8580
      Y1              =   6735
      Y2              =   6735
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8565
      X2              =   8565
      Y1              =   6060
      Y2              =   6750
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   405
      X2              =   405
      Y1              =   6060
      Y2              =   6750
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   420
      X2              =   8580
      Y1              =   6060
      Y2              =   6060
   End
   Begin VB.Label Label9 
      Caption         =   "Interface d'échange"
      Height          =   255
      Left            =   4800
      TabIndex        =   17
      Tag             =   "5071"
      Top             =   1620
      Width           =   1755
   End
   Begin VB.Label Label7 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5190
      TabIndex        =   16
      Tag             =   "5070"
      Top             =   3885
      Width           =   1815
   End
   Begin VB.Label Label6 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5190
      TabIndex        =   15
      Tag             =   "5045"
      Top             =   3405
      Width           =   2295
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   435
      TabIndex        =   14
      Tag             =   "5068"
      Top             =   3885
      Width           =   2775
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Height          =   255
      Left            =   435
      TabIndex        =   13
      Tag             =   "5046"
      Top             =   3405
      Width           =   2775
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   9
      Tag             =   "5006"
      Top             =   195
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   12
      Tag             =   "5009"
      Top             =   1620
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   11
      Tag             =   "5008"
      Top             =   1155
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   10
      Tag             =   "5007"
      Top             =   675
      Width           =   1455
   End
End
Attribute VB_Name = "frmEqExpl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_TabInterf() As TableType
Dim M_CptInterf As Long
Dim M_usID As Long

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
    
    Unload Me
End Sub

Private Sub BtConnexion_Click()
Dim stConnect As DEVIOEXPCONNECT
Dim Retour As Integer
Dim itmadd

    If (OptionSynchrone.Value = True) Then
        stConnect.iTypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        stConnect.iTypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        stConnect.iTypeAcces = DEVIO_MEMORY
    End If
    stConnect.pszMnemo = ChMnemo.Text
    
    stConnect.iDevIORetryNumber = CLng(Me.chNbReprise.Text)
    stConnect.lDevIOInactivityDelay = CLng(Me.chDelaiInact.Text)
    stConnect.lDevIOSessionTime = CLng(Me.chDelaiSession.Text)
   
    Retour = DevIOEXPVBConnect(stConnect)
    
    If (Retour = DEVIO_RETOUR_OK) Then
        Set itmadd = ListeStatus.ListItems.Item(1)
            itmadd.SubItems(1) = stConnect.pszEtatCarte
        Set itmadd = ListeStatus.ListItems.Item(2)
            itmadd.SubItems(1) = stConnect.pszEtatInterfCanal
        Set itmadd = ListeStatus.ListItems.Item(3)
            itmadd.SubItems(1) = stConnect.pszEtatCanal
        Set itmadd = ListeStatus.ListItems.Item(4)
            itmadd.SubItems(1) = stConnect.pszEtatInterfEq
        Set itmadd = ListeStatus.ListItems.Item(5)
            itmadd.SubItems(1) = stConnect.pszEtatEq
    Else
        Set itmadd = ListeStatus.ListItems.Item(1)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(2)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(3)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(4)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(5)
            itmadd.SubItems(1) = ERROR_CONNECT_EQ
    End If
    

End Sub

Private Sub BtDeconnexion_Click()
Dim stDisconnect As DEVIOEXPDISCONNECT
Dim Retour As Integer
Dim itmadd

    If (OptionSynchrone.Value = True) Then
        stDisconnect.iTypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        stDisconnect.iTypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        stDisconnect.iTypeAcces = DEVIO_MEMORY
    End If
    stDisconnect.pszMnemo = ChMnemo.Text
    Retour = DevIOEXPVBDisconnect(stDisconnect)
    
    If (Retour = DEVIO_RETOUR_OK) Then
        Set itmadd = ListeStatus.ListItems.Item(1)
            itmadd.SubItems(1) = stDisconnect.pszEtatCarte
        Set itmadd = ListeStatus.ListItems.Item(2)
            itmadd.SubItems(1) = stDisconnect.pszEtatInterfCanal
        Set itmadd = ListeStatus.ListItems.Item(3)
            itmadd.SubItems(1) = stDisconnect.pszEtatCanal
        Set itmadd = ListeStatus.ListItems.Item(4)
            itmadd.SubItems(1) = stDisconnect.pszEtatInterfEq
        Set itmadd = ListeStatus.ListItems.Item(5)
            itmadd.SubItems(1) = stDisconnect.pszEtatEq
    Else
        Set itmadd = ListeStatus.ListItems.Item(1)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(2)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(3)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(4)
            itmadd.SubItems(1) = CHAINE_VIDE
        Set itmadd = ListeStatus.ListItems.Item(5)
            itmadd.SubItems(1) = ERROR_DECONNECT_EQ
    End If
End Sub

Private Sub chAttente_Change()
Dim lng, chTmp, c, i, bCaracInterdit, msg, titre, style, reponse

    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chAttente.Text)
    chTmp = chAttente.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c < "0") Or (c > "9") Then
            'carac
            bCaracInterdit = True
        End If
    Next i
    If (bCaracInterdit = True) Then
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        chAttente.Text = 0
    End If
End Sub


Private Sub ChDelaiInact_Change()
Dim lng, chTmp, c, i, bCaracInterdit, msg, titre, style, reponse

    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chDelaiInact.Text)
    chTmp = chDelaiInact.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c < "0") Or (c > "9") Then
            'carac
            bCaracInterdit = True
        End If
    Next i
    If (bCaracInterdit = True) Then
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        chDelaiInact.Text = 0
    End If
End Sub

Private Sub chDelaiSession_Change()
Dim lng, chTmp, c, i, bCaracInterdit, msg, titre, style, reponse

    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chDelaiSession.Text)
    chTmp = chDelaiSession.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c < "0") Or (c > "9") Then
            'carac
            bCaracInterdit = True
        End If
    Next i
    If (bCaracInterdit = True) Then
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        chDelaiSession.Text = 0
    End If
    
End Sub

Private Sub chNbReprise_Change()
Dim lng, chTmp, c, i, bCaracInterdit, msg, titre, style, reponse

    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chNbReprise.Text)
    chTmp = chNbReprise.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c < "0") Or (c > "9") Then
            'carac
            bCaracInterdit = True
        End If
    Next i
    If (bCaracInterdit = True) Then
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        chNbReprise.Text = 0
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 118)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        BtAnnuler_Click
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage
Dim i, VntTempo, Y
    
    'limite des champs
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(7)
    Me.Icon = imgX.Picture
    'OptionSynchrone.Value = True
    'par defaut
    Me.OptionAssynchrone.Value = True

    DllLoadResStrings Me
    
    'Charger les interface eq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    M_CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptInterf > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabInterf(M_CptInterf)
    End If
    For i = 1 To M_CptInterf
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
        If IsNull(VntTempo) Then
            M_TabInterf(i).usIdType = 0
        Else
            M_TabInterf(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
        If IsNull(VntTempo) Then
            M_TabInterf(i).szType = CHAINE_VIDE
        Else
            M_TabInterf(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_EQ
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDEq
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        Call InitListeStatus
    End If
    
End Sub


Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim ChCanal As String
Dim cpt As Long
Dim Y As Long
    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ)
        If IsNull(VntTempo) Then
            CheckConnect.Value = 1
        Else
            If (CBool(VntTempo) = True) Then
                CheckConnect.Value = 1
            Else
                CheckConnect.Value = 0
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ)
        If IsNull(VntTempo) Then
            chAttente.Text = CHAINE_VIDE
        Else
            chAttente.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ)
        If IsNull(VntTempo) Then
            chNbReprise.Text = CHAINE_VIDE
        Else
            chNbReprise.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ)
        If IsNull(VntTempo) Then
            chDelaiSession.Text = CHAINE_VIDE
        Else
            chDelaiSession.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ)
        If IsNull(VntTempo) Then
            chDelaiInact.Text = CHAINE_VIDE
        Else
            chDelaiInact.Text = CStr(VntTempo)
        End If
        
       
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ)
        If IsNull(VntTempo) Then
            ChInterf.Text = CHAINE_VIDE
        Else
            'recuperer le type d'interf canal
            For Y = 1 To M_CptInterf
                If (M_TabInterf(Y).usIdType = CLng(VntTempo)) Then
                    ChInterf.Text = M_TabInterf(Y).szType
                End If
            Next Y
        End If
        
    End If
End Sub

Sub InitListeStatus()
Dim clmAdd, itmadd

    'clear des entetes de colonnes
    ListeStatus.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Entité
    Set clmAdd = ListeStatus.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5228)))
    clmAdd.Width = 3000
    'Etat
    Set clmAdd = ListeStatus.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5330)))
    clmAdd.Width = 5000

    'Set the view property of the Listview control to Report view
    ListeStatus.View = lvwReport
    
    'clear des entetes de colonnes
    ListeStatus.ListItems.Clear

    'Renseigne l'entité
    'Carte
    Set itmadd = ListeStatus.ListItems.Add(Text:=DllLoadResString(CLng(5019)))
    
    'interface canal
    Set itmadd = ListeStatus.ListItems.Add(Text:=DllLoadResString(CLng(5043)))
    
    'canal
    Set itmadd = ListeStatus.ListItems.Add(Text:=DllLoadResString(CLng(5062)))
    
    'interface d'echange
    Set itmadd = ListeStatus.ListItems.Add(Text:=DllLoadResString(CLng(5071)))
    
    'equipement
    Set itmadd = ListeStatus.ListItems.Add(Text:=DllLoadResString(CLng(5072)))
    
End Sub

