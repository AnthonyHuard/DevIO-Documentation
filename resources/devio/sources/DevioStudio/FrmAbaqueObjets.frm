VERSION 5.00
Begin VB.Form FrmAbaqueObjets 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Objet d'abaque"
   ClientHeight    =   2160
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   5775
   Icon            =   "FrmAbaqueObjets.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2160
   ScaleWidth      =   5775
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5316"
   Begin VB.CommandButton BtInterpolation 
      Caption         =   "..."
      Height          =   285
      Left            =   5160
      TabIndex        =   2
      Top             =   885
      Width           =   465
   End
   Begin VB.TextBox chInterpolation 
      Enabled         =   0   'False
      Height          =   300
      Left            =   2160
      TabIndex        =   1
      Top             =   870
      Width           =   2775
   End
   Begin VB.TextBox ChCoeff 
      Height          =   300
      Left            =   2160
      TabIndex        =   0
      Text            =   "0"
      Top             =   390
      Width           =   1560
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   4200
      TabIndex        =   4
      Tag             =   "5018"
      Top             =   1515
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   2160
      TabIndex        =   3
      Tag             =   "5017"
      Top             =   1515
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Straight-line interpolation  "
      Height          =   300
      Left            =   225
      TabIndex        =   6
      Tag             =   "5304"
      Top             =   915
      Width           =   1875
   End
   Begin VB.Label Label1 
      Caption         =   "Coefficient"
      Height          =   300
      Left            =   225
      TabIndex        =   5
      Tag             =   "5315"
      Top             =   435
      Width           =   1905
   End
End
Attribute VB_Name = "FrmAbaqueObjets"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_AbaqueObjet As Long

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtInterpolation_Click()
    G_usModeListeEntite = MODE_LISTE_ABAQUE
    G_szDonneesSel = CHAINE_VIDE
    G_szFiltreSup = CHAINE_VIDE
    FrmListeEntite.Show vbModal
    If (G_szDonneesSel <> CHAINE_VIDE) Then
        chInterpolation.Text = G_szDonneesSel
    End If
End Sub

Private Sub BtValider_Click()
    Call MajTableLnkAbaque
    Call IncrementeVersion
    Unload Me
End Sub


Private Sub ChCoeff_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    'verifier que le carac saisie est un numerique (0 à 9) + virgule
    lng = Len(ChCoeff.Text)
    chTmp = ChCoeff.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If ((c < "0") Or (c > "9")) And (c <> ",") Then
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
        ChCoeff.Text = 0
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
           BtValider_Click
        End If
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage

    DllLoadResStrings Me
    Set imgX = imIcones.Item(20)
    Me.Icon = imgX.Picture
    
    M_AbaqueObjet = G_TabProjets(G_IndProjetSelect).lIDAbaqueObjet
    If (M_AbaqueObjet > 0) Then
        BtInterpolation.Enabled = False
        Call RenseigneParam(M_AbaqueObjet)
    Else
        ChCoeff.Text = 0
    End If
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If

End Sub

Sub MajTableLnkAbaque()
    If (chInterpolation.Text <> CHAINE_VIDE) Then
        'maj de la table lnkAbaque
        usType = 0
        usID = 0
        
        'recuperer l'id de la var INTERPOLATION select.
        Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                & " WHERE " & COL_MNEMO_INTERPOLATION & " = '" & chInterpolation.Text & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
            If IsNull(VntTempo) Then
               usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            usType = DEVIO_INTERPOLATION
        End If
                

        'recuperer l'id de l'Abaque select.
        Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " & _
                COL_MNEMO_ABAQUE & "='" & G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        IDAbaque = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            IDAbaque = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
        End If
    
        If (M_AbaqueObjet = 0) Then
            'ajoute le nouv enreg
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKABAQUE)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKABAQUE) = IDAbaque
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_LNKABAQUE) = DEVIO_ABAQUE
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKABAQUE) = usID
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKABAQUE) = usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_LNKABAQUE) = chInterpolation.Text
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_COEFF_LNKABAQUE) = CDbl(ChCoeff.Text)
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        Else
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_LNKABAQUE & " WHERE " _
                    & COL_IDDESTI_LNKABAQUE & "= " & M_AbaqueObjet
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKABAQUE) = IDAbaque
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_LNKABAQUE) = DEVIO_ABAQUE
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKABAQUE) = usID
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKABAQUE) = usType
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_LNKABAQUE) = chInterpolation.Text
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_COEFF_LNKABAQUE) = CDbl(ChCoeff.Text)
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
                
        End If
    End If

End Sub


Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_LNKABAQUE _
            & " WHERE " & COL_IDDESTI_LNKABAQUE & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_LNKABAQUE)
        If IsNull(VntTempo) Then
            chInterpolation.Text = CHAINE_VIDE
        Else
            chInterpolation.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_COEFF_LNKABAQUE)
        If IsNull(VntTempo) Then
            ChCoeff.Text = 0
        Else
            ChCoeff.Text = CDbl(VntTempo)
        End If
        
    End If
End Sub


