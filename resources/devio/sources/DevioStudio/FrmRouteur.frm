VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmRouteur 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Outil Routeur"
   ClientHeight    =   5145
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8670
   Icon            =   "FrmRouteur.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5145
   ScaleWidth      =   8670
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5189"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton BtDelete 
      Caption         =   "delete"
      Height          =   375
      Left            =   1920
      TabIndex        =   7
      Tag             =   "5124"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter"
      Height          =   375
      Left            =   5280
      TabIndex        =   9
      Tag             =   "5123"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.OptionButton OptionVariables 
      Alignment       =   1  'Right Justify
      Caption         =   "var"
      Height          =   255
      Left            =   3840
      TabIndex        =   2
      Tag             =   "5199"
      Top             =   240
      Width           =   1815
   End
   Begin VB.ComboBox ComboTypeVar 
      Height          =   315
      Left            =   6120
      Style           =   2  'Dropdown List
      TabIndex        =   3
      Top             =   240
      Width           =   1815
   End
   Begin VB.CommandButton BtRetirer 
      Caption         =   "Retirer"
      Height          =   375
      Left            =   6840
      TabIndex        =   10
      Tag             =   "5124"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.OptionButton OptionFichier 
      Alignment       =   1  'Right Justify
      Caption         =   "Fichier"
      Height          =   255
      Left            =   2160
      TabIndex        =   1
      Tag             =   "5097"
      Top             =   240
      Width           =   1335
   End
   Begin VB.OptionButton OptionDonnees 
      Alignment       =   1  'Right Justify
      Caption         =   "Données"
      Height          =   255
      Left            =   360
      TabIndex        =   0
      Tag             =   "5094"
      Top             =   240
      Width           =   1335
   End
   Begin VB.CommandButton BtNouveau 
      Caption         =   "new"
      Height          =   375
      Left            =   360
      TabIndex        =   6
      Tag             =   "5123"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   3600
      TabIndex        =   8
      Tag             =   "5128"
      Top             =   4320
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvDesti 
      CausesValidation=   0   'False
      Height          =   3240
      Left            =   240
      TabIndex        =   4
      Top             =   720
      Width           =   3885
      _ExtentX        =   6853
      _ExtentY        =   5715
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   1
      BeginProperty ColumnHeader(1) {BDD1F052-858B-11D1-B16A-00C0F0283628} 
         Object.Width           =   2540
      EndProperty
   End
   Begin MSComctlLib.ListView lvSource 
      CausesValidation=   0   'False
      Height          =   3240
      Left            =   4560
      TabIndex        =   5
      Top             =   720
      Width           =   3885
      _ExtentX        =   6853
      _ExtentY        =   5715
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   1
      BeginProperty ColumnHeader(1) {BDD1F052-858B-11D1-B16A-00C0F0283628} 
         Object.Width           =   2540
      EndProperty
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   4800
      Y2              =   4800
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   4200
      Y2              =   4200
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   4200
      Y2              =   4800
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   4200
      Y2              =   4800
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   615
      Left            =   240
      Top             =   4200
      Width           =   8175
   End
End
Attribute VB_Name = "FrmRouteur"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_IDDesti As Long
Dim M_IDEqDesti As Long
Dim M_IDSource As Long
Dim M_IDEqSource As Long
Dim M_TabIDSource() As TableIDType
Dim M_CptIDSource As Long
Dim M_TabIDDesti() As TableIDType
Dim M_CptIDDesti As Long


Dim Texte As String
Dim usID As Long
'Dim usType As Integer
Dim cpt As Long
Dim VntTempo As Variant
'Dim szType As String
Dim i As Long
'Dim z As Long
Dim Y As Long
Dim itmadd
Dim clmAdd
Dim rstTmp As Recordset
Dim cpt2 As Long


Private Sub BtAjouter_Click()
Dim msg As String, titre As String
Dim reponse As Integer
Dim style As Long

    If (lvSource.ListItems.COUNT < MAX_ROUTAGE) Then
        'si mode donnees
        If OptionDonnees.Value = True Then
            G_szDonneesSel = CHAINE_VIDE
            ' que les donnees de type ES ou S
            G_szFiltreSup = " AND (" & COL_IOTYPE_DONNEES & " = " & TYPE_S _
                            & " OR " & COL_IOTYPE_DONNEES & " = " & TYPE_ES & ")"
            ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDSource + M_CptIDDesti)
            G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDSource + M_CptIDDesti
            For i = 0 To M_CptIDSource - 1
                G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDSource(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDSource(i).usType
            Next i
            For i = 0 To M_CptIDDesti
                G_TabProjets(G_IndProjetSelect).TabIDType(i + M_CptIDSource).lID = M_TabIDDesti(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i + M_CptIDSource).usType = M_TabIDDesti(i).usType
            Next i
            G_usModeListeEntite = MODE_LISTE_ROUTAGE_DONNEES
            G_szDonneesSel = CHAINE_VIDE
            FrmListeEntite.Show vbModal
            G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
            G_szFiltreSup = CHAINE_VIDE
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'recuperer l'id de la donnees select
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'ajoute le nouv enreg
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTDONNEES)
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTDONNEES) = usID
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTDONNEES) = M_IDDesti
                'Maj dans la table
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                
                'maj de la list source
                Call MajListeSourceDonnees
            End If
            
        ElseIf (OptionFichier.Value = True) Then
        
            G_szDonneesSel = CHAINE_VIDE
            G_szFiltreSup = " AND (" & COL_IOTYPE_FICHIERS & " = " & TYPE_S _
                            & " OR " & COL_IOTYPE_FICHIERS & " = " & TYPE_ES & ")"
            ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDSource + M_CptIDDesti)
            G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDSource + M_CptIDDesti
            For i = 0 To M_CptIDSource - 1
                G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDSource(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDSource(i).usType
            Next i
            For i = 0 To M_CptIDDesti
                G_TabProjets(G_IndProjetSelect).TabIDType(i + M_CptIDSource).lID = M_TabIDDesti(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i + M_CptIDSource).usType = M_TabIDDesti(i).usType
            Next i
            G_usModeListeEntite = MODE_LISTE_ROUTAGE_FICHIERS
            G_szDonneesSel = CHAINE_VIDE
            FrmListeEntite.Show vbModal
            G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
            G_szFiltreSup = CHAINE_VIDE
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'recuperer l'id de la donnees select
                Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                        & " WHERE " & COL_MNEMO_FICHIERS & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'ajoute le nouv enreg
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTFICHIERS)
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTFICHIERS) = usID
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTFICHIERS) = M_IDDesti
                'Maj dans la table
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                
                'maj de la list source
                Call MajListeSourceFichiers
            End If
        ElseIf (OptionVariables.Value = True) Then
        
            G_szDonneesSel = CHAINE_VIDE
            ' que les donnees de type ES ou S
            G_szFiltreSup = " AND (" & COL_IOTYPE_DONNEES & " = " & TYPE_S _
                            & " OR " & COL_IOTYPE_DONNEES & " = " & TYPE_ES & ")"
            ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDSource + M_CptIDDesti)
            G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDSource + M_CptIDDesti
            For i = 0 To M_CptIDSource - 1
                G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDSource(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDSource(i).usType
            Next i
            For i = 0 To M_CptIDDesti
                G_TabProjets(G_IndProjetSelect).TabIDType(i + M_CptIDSource).lID = M_TabIDDesti(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i + M_CptIDSource).usType = M_TabIDDesti(i).usType
            Next i
            G_usModeListeEntite = MODE_LISTE_ROUTAGE_DONNEES
            G_szDonneesSel = CHAINE_VIDE
            FrmListeEntite.Show vbModal
            G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
            G_szFiltreSup = CHAINE_VIDE
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'recuperer l'id de la donnees select
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                'suivant le type de variables
                 Select Case (ComboTypeVar.Text)
                 Case VAR_LOG
                    'ajoute le nouv enreg
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARLOG)
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARLOG) = usID
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARLOG) = M_IDDesti
                    'Maj dans la table
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    'maj de la list source
                    Call MajListeSourceVarLog
                    
                 Case VAR_ALARM
                    'ajoute le nouv enreg
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARALARM)
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARALARM) = usID
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARALARM) = M_IDDesti
                    'Maj dans la table
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    'maj de la list source
                    Call MajListeSourceVarAlarm
                    
                 Case VAR_PHYS
                    'ajoute le nouv enreg
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARPHY)
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARPHY) = usID
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARPHY) = M_IDDesti
                    'Maj dans la table
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    'maj de la list source
                    Call MajListeSourceVarPhy
                    
                End Select
                
            End If
        
        End If
    
    Else
        'message d'erreur nombre max de sortie
        msg = DllLoadResString(CLng(5219))
        titre = DllLoadResString(CLng(5189))
        style = vbOKOnly
        reponse = MsgBox(msg, style, titre)
    
    End If

End Sub

Private Sub BtDelete_Click()
    BtRetirer.Enabled = False
    BtAjouter.Enabled = False
    'si mode donnees
    If OptionDonnees.Value = True Then
        'securite
        If (M_IDDesti > 0) Then
            'detruire la donnees desti
            Texte = "DELETE * FROM " & TABLE_ROUTDONNEES & " WHERE " _
                    & COL_IDDESTI_ROUTDONNEES & "=" & M_IDDesti
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            'Maj de la liste desti
            Call MajListeDestiDonnees
            'clear de la liste source
            lvSource.ListItems.Clear
        End If
    ElseIf OptionFichier.Value = True Then
        'securite
        If (M_IDDesti > 0) Then
            'detruire la donnees desti
            Texte = "DELETE * FROM " & TABLE_ROUTFICHIERS & " WHERE " _
                    & COL_IDDESTI_ROUTFICHIERS & "=" & M_IDDesti
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            'Maj de la liste desti
            Call MajListeDestiFichiers
            'clear de la liste source
            lvSource.ListItems.Clear
        End If
    ElseIf OptionVariables.Value = True Then
        'suivant le type de variables
        Select Case (ComboTypeVar.Text)
        Case VAR_LOG
            'securite
            If (M_IDDesti > 0) Then
                'detruire la var log desti
                Texte = "DELETE * FROM " & TABLE_ROUTVARLOG & " WHERE " _
                        & COL_IDDESTI_ROUTVARLOG & "=" & M_IDDesti
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'Maj de la liste desti
                Call MajListeDestiVarLog
                'clear de la liste source
                lvSource.ListItems.Clear
            End If

        Case VAR_ALARM
            'securite
            If (M_IDDesti > 0) Then
                'detruire la var log desti
                Texte = "DELETE * FROM " & TABLE_ROUTVARALARM & " WHERE " _
                        & COL_IDDESTI_ROUTVARALARM & "=" & M_IDDesti
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'Maj de la liste desti
                Call MajListeDestiVarAlarm
                'clear de la liste source
                lvSource.ListItems.Clear
            End If
        
        Case VAR_PHYS
            'securite
            If (M_IDDesti > 0) Then
                'detruire la var phy desti
                Texte = "DELETE * FROM " & TABLE_ROUTVARPHY & " WHERE " _
                        & COL_IDDESTI_ROUTVARPHY & "=" & M_IDDesti
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'Maj de la liste desti
                Call MajListeDestiVarPhy
                'clear de la liste source
                lvSource.ListItems.Clear
            End If
        Case Else
        End Select
    
    End If
End Sub


Private Sub BtFermer_Click()
    Unload Me
End Sub


Private Sub BtNouveau_Click()
    
    BtRetirer.Enabled = False
    BtAjouter.Enabled = False

    'si mode donnees
    If OptionDonnees.Value = True Then
        G_szDonneesSel = CHAINE_VIDE
        G_szFiltreSup = " AND (" & COL_IOTYPE_DONNEES & " = " & TYPE_E _
                        & " OR " & COL_IOTYPE_DONNEES & " = " & TYPE_ES & ")"
        
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDDesti)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDDesti
        For i = 0 To M_CptIDDesti - 1
            G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDDesti(i).lID
            G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDDesti(i).usType
        Next i
        G_usModeListeEntite = MODE_LISTE_ROUTAGE_DONNEES
        G_szDonneesSel = CHAINE_VIDE
        FrmListeEntite.Show vbModal
        G_szFiltreSup = CHAINE_VIDE
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
        G_szFiltreSup = CHAINE_VIDE
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            'recuperer l'id de la donnees select
            Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                    & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                If IsNull(VntTempo) Then
                   usID = 0
                Else
                    usID = CLng(VntTempo)
                End If
            End If
            
            'mise a jour de la table routage
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTDONNEES)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTDONNEES) = usID
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
            
            'maj de la list desti
            Call MajListeDestiDonnees
        End If
    ElseIf (OptionFichier.Value = True) Then
        
        G_szDonneesSel = CHAINE_VIDE
        G_szFiltreSup = " AND (" & COL_IOTYPE_FICHIERS & " = " & TYPE_E _
                        & " OR " & COL_IOTYPE_FICHIERS & " = " & TYPE_ES & ")"
        
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDDesti)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDDesti
        For i = 0 To M_CptIDDesti - 1
            G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDDesti(i).lID
            G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDDesti(i).usType
        Next i
        G_usModeListeEntite = MODE_LISTE_ROUTAGE_FICHIERS
        G_szDonneesSel = CHAINE_VIDE
        FrmListeEntite.Show vbModal
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
        G_szFiltreSup = CHAINE_VIDE
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            'recuperer l'id du fichier select
            Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                    & " WHERE " & COL_MNEMO_FICHIERS & " = '" & G_szDonneesSel & "'" _
                    & " AND " & COL_IDEQ_FICHIERS & " =" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                If IsNull(VntTempo) Then
                   usID = 0
                Else
                    usID = CLng(VntTempo)
                End If
            End If
            
            'mise a jour de la table routage
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTFICHIERS)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTFICHIERS) = usID
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
            
            'maj de la list desti
            Call MajListeDestiFichiers
        End If
    ElseIf (OptionVariables.Value = True) Then
        'suivant le type de variables
        Select Case (ComboTypeVar.Text)
        Case VAR_LOG
            G_szFiltreSup = VAR_LOG
            G_szDonneesSel = CHAINE_VIDE
            
            ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDDesti)
            G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDDesti
            For i = 0 To M_CptIDDesti - 1
                G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDDesti(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDDesti(i).usType
            Next i
            G_usModeListeEntite = MODE_LISTE_ROUTAGE_VARLOG
            G_szDonneesSel = CHAINE_VIDE
            FrmListeEntite.Show vbModal
            G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
            G_szFiltreSup = CHAINE_VIDE
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'recuperer l'id de la var log select
                Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                        & " WHERE " & COL_MNEMO_VARLOG & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARLOG & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If

                'mise a jour de la table routage
                'On enregistre le nouveau
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARLOG)
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARLOG) = usID
                'Maj dans la table
                G_TabProjets(G_IndProjetSelect).RstProjet.Update

                'maj de la list desti
                Call MajListeDestiVarLog
            End If
            
        Case VAR_ALARM
            G_szFiltreSup = VAR_ALARM
            G_szDonneesSel = CHAINE_VIDE
            
            ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDDesti)
            G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDDesti
            For i = 0 To M_CptIDDesti - 1
                G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDDesti(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDDesti(i).usType
            Next i
            G_usModeListeEntite = MODE_LISTE_ROUTAGE_VARALARM
            G_szDonneesSel = CHAINE_VIDE
            FrmListeEntite.Show vbModal
            G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
            G_szFiltreSup = CHAINE_VIDE
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'recuperer l'id de la var alarm select
                Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                        & " WHERE " & COL_MNEMO_VARALARM & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARALARM & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If

                'mise a jour de la table routage
                'On enregistre le nouveau
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARALARM)
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARALARM) = usID
                'Maj dans la table
                G_TabProjets(G_IndProjetSelect).RstProjet.Update

                'maj de la list desti
                Call MajListeDestiVarAlarm
            End If
            
        Case VAR_PHYS
            G_szFiltreSup = VAR_PHYS
            G_szDonneesSel = CHAINE_VIDE
            
            ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptIDDesti)
            G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptIDDesti
            For i = 0 To M_CptIDDesti - 1
                G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabIDDesti(i).lID
                G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabIDDesti(i).usType
            Next i
            G_usModeListeEntite = MODE_LISTE_ROUTAGE_VARPHY
            G_szDonneesSel = CHAINE_VIDE
            FrmListeEntite.Show vbModal
            G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
            G_szFiltreSup = CHAINE_VIDE
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'recuperer l'id de la var log select
                Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI _
                        & " WHERE " & COL_MNEMO_VARPHYSI & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARPHYSI & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If

                'mise a jour de la table routage
                'On enregistre le nouveau
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARPHY)
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARPHY) = usID
                'Maj dans la table
                G_TabProjets(G_IndProjetSelect).RstProjet.Update

                'maj de la list desti
                Call MajListeDestiVarPhy
            End If
        
        Case Else
        End Select
        
    End If
    Call IncrementeVersion
End Sub


Private Sub BtRetirer_Click()
    'si mode donnees
    If OptionDonnees.Value = True Then
        'securite
        If (M_IDSource > 0) And (M_IDDesti > 0) Then
            'detruire la donnees desti
            Texte = "DELETE * FROM " & TABLE_ROUTDONNEES & " WHERE " _
                    & COL_IDDESTI_ROUTDONNEES & "=" & M_IDDesti & " AND " _
                    & COL_IDSOURCE_ROUTDONNEES & "=" & M_IDSource
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            'Maj de la liste desti
            Call MajListeSourceDonnees
        End If
    'si mode fichier
    ElseIf OptionFichier.Value = True Then
        'securite
        If (M_IDSource > 0) And (M_IDDesti > 0) Then
            'detruire la donnees desti
            Texte = "DELETE * FROM " & TABLE_ROUTFICHIERS & " WHERE " _
                    & COL_IDDESTI_ROUTFICHIERS & "=" & M_IDDesti & " AND " _
                    & COL_IDSOURCE_ROUTFICHIERS & "=" & M_IDSource
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            'Maj de la liste desti
            Call MajListeSourceFichiers
        End If
    Else
        'suivant le type de variables
        Select Case (ComboTypeVar.Text)
        Case VAR_LOG
            'securite
            If (M_IDSource > 0) And (M_IDDesti > 0) Then
                'detruire la donnees desti
                Texte = "DELETE * FROM " & TABLE_ROUTVARLOG & " WHERE " _
                        & COL_IDDESTI_ROUTVARLOG & "=" & M_IDDesti & " AND " _
                        & COL_IDSOURCE_ROUTVARLOG & "=" & M_IDSource
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'Maj de la liste desti
                Call MajListeSourceVarLog
            End If
        
        Case VAR_ALARM
            'securite
            If (M_IDSource > 0) And (M_IDDesti > 0) Then
                'detruire la donnees desti
                Texte = "DELETE * FROM " & TABLE_ROUTVARALARM & " WHERE " _
                        & COL_IDDESTI_ROUTVARALARM & "=" & M_IDDesti & " AND " _
                        & COL_IDSOURCE_ROUTVARALARM & "=" & M_IDSource
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'Maj de la liste desti
                Call MajListeSourceVarAlarm
            End If
        
        Case VAR_PHYS
            'securite
            If (M_IDSource > 0) And (M_IDDesti > 0) Then
                'detruire la donnees desti
                Texte = "DELETE * FROM " & TABLE_ROUTVARPHY & " WHERE " _
                        & COL_IDDESTI_ROUTVARPHY & "=" & M_IDDesti & " AND " _
                        & COL_IDSOURCE_ROUTVARPHY & "=" & M_IDSource
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'Maj de la liste desti
                Call MajListeSourceVarPhy
            End If
        
        End Select
    End If

End Sub

Private Sub ComboTypeVar_Click()
    'suivant le type de variables
    Select Case (ComboTypeVar.Text)
    Case VAR_LOG
        Call MajListeDestiVarLog
    Case VAR_PHYS
        Call MajListeDestiVarPhy
    Case Else
    End Select
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 84)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If

    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub
Sub MajListeDestiDonnees()
Dim CptIDDesti As Long
Dim TabIDDesti() As Long
Dim IndIDDesti As Long
Dim bExiste  As Boolean
Dim lIDEq As Long

    'recupere tous les ID desti de la table routage
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTDONNEES)
    M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDDesti(M_CptIDDesti)
        IndIDDesti = 0
        For i = 0 To M_CptIDDesti - 1
            bExiste = False
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTDONNEES)
            If IsNull(VntTempo) Then
                M_TabIDDesti(i).lID = 0
            Else
                'si il n'existe pas deja dans la liste
                For Y = 0 To M_CptIDDesti - 1
                    If (M_TabIDDesti(Y).lID = CLng(VntTempo)) Then
                        bExiste = True
                        Exit For
                    End If
                Next Y
                If (bExiste = False) Then
                    M_TabIDDesti(IndIDDesti).lID = CLng(VntTempo)
                    'recuperer dans la table donnees le type
                    Texte = "SELECT * FROM " & TABLE_DONNEES _
                            & " WHERE " & COL_ID_DONNEES & " =" & M_TabIDDesti(IndIDDesti).lID
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt2 = rstTmp.RecordCount
                    If (cpt2 > 0) Then
                        rstTmp.MoveLast
                        VntTempo = rstTmp(COL_TYPE_DONNEES)
                        If IsNull(VntTempo) Then
                            M_TabIDDesti(IndIDDesti).usType = 0
                        Else
                            M_TabIDDesti(IndIDDesti).usType = CInt(VntTempo)
                        End If
                        VntTempo = rstTmp(COL_IDEQ_DONNEES)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                            M_TabIDDesti(IndIDDesti).szMnemo = RenseigneNomEq(lIDEq)
                        End If
                    End If
                    IndIDDesti = IndIDDesti + 1
                End If
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    
    'renseigne la liste desti
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'Equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear
    
    For i = 0 To IndIDDesti - 1
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                COL_ID_DONNEES & " = " & M_TabIDDesti(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Set itmadd = lvDesti.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvDesti.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'equipement
            itmadd.SubItems(1) = CStr(M_TabIDDesti(i).szMnemo)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
                
    Next i
End Sub

Sub MajListeDestiFichiers()
Dim CptIDDesti As Long
Dim TabIDDesti() As Long
Dim IndIDDesti As Long
Dim bExiste  As Boolean
Dim lIDEq As Long

    'recupere tous les ID desti de la table routage
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTFICHIERS)
    M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDDesti(M_CptIDDesti)
        IndIDDesti = 0
        For i = 0 To M_CptIDDesti - 1
            bExiste = False
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTFICHIERS)
            If IsNull(VntTempo) Then
                M_TabIDDesti(i).lID = 0
            Else
                'si il n'existe pas deja dans la liste
                For Y = 0 To M_CptIDDesti - 1
                    If (M_TabIDDesti(Y).lID = CLng(VntTempo)) Then
                        bExiste = True
                        Exit For
                    End If
                Next Y
                If (bExiste = False) Then
                    M_TabIDDesti(IndIDDesti).lID = CLng(VntTempo)
                    M_TabIDDesti(IndIDDesti).usType = DEVIO_DATA_FILE
                    IndIDDesti = IndIDDesti + 1
                End If
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste desti
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear
    
    For i = 0 To IndIDDesti - 1
        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " & _
                COL_ID_FICHIERS & " = " & M_TabIDDesti(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                Set itmadd = lvDesti.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvDesti.ListItems.Add(Text:=CStr(VntTempo))
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
                'recuperer dans la table eq le nom
                itmadd.SubItems(1) = RenseigneNomEq(lIDEq)
            End If
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
                
    Next i
End Sub

Sub MajListeDestiVarLog()
Dim CptIDDesti As Long
Dim TabIDDesti() As Long
Dim IndIDDesti As Long
Dim bExiste  As Boolean
Dim lIDEq  As Long

    'recupere tous les ID desti de la table routage
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARLOG)
    M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDDesti(M_CptIDDesti)
        IndIDDesti = 0
        For i = 0 To M_CptIDDesti - 1
            bExiste = False
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARLOG)
            If IsNull(VntTempo) Then
                M_TabIDDesti(i).lID = 0
            Else
                'si il n'existe pas deja dans la liste
                For Y = 0 To M_CptIDDesti - 1
                    If (M_TabIDDesti(Y).lID = CLng(VntTempo)) Then
                        bExiste = True
                        Exit For
                    End If
                Next Y
                If (bExiste = False) Then
                    M_TabIDDesti(IndIDDesti).lID = CLng(VntTempo)
                    'recuperer dans la table donnees le type
                    Texte = "SELECT * FROM " & TABLE_VARLOG _
                            & " WHERE " & COL_ID_VARLOG & " =" & M_TabIDDesti(IndIDDesti).lID
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt2 = rstTmp.RecordCount
                    If (cpt2 > 0) Then
                        rstTmp.MoveLast
                        VntTempo = rstTmp(COL_IDEQ_VARLOG)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                            M_TabIDDesti(IndIDDesti).szMnemo = RenseigneNomEq(lIDEq)
                        End If
                    End If
                    M_TabIDDesti(IndIDDesti).usType = DEVIO_DATA_LOGICAL
                    IndIDDesti = IndIDDesti + 1
                End If
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste desti
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear
    
    For i = 0 To IndIDDesti - 1
        Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " & _
                COL_ID_VARLOG & " = " & M_TabIDDesti(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
            If IsNull(VntTempo) Then
                Set itmadd = lvDesti.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvDesti.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'equipement
            itmadd.SubItems(1) = M_TabIDDesti(i).szMnemo
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
                
    Next i
End Sub

Sub MajListeDestiVarAlarm()
Dim CptIDDesti As Long
Dim TabIDDesti() As Long
Dim IndIDDesti As Long
Dim bExiste  As Boolean
Dim lIDEq  As Long

    'recupere tous les ID desti de la table routage
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARALARM)
    M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDDesti(M_CptIDDesti)
        IndIDDesti = 0
        For i = 0 To M_CptIDDesti - 1
            bExiste = False
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARALARM)
            If IsNull(VntTempo) Then
                M_TabIDDesti(i).lID = 0
            Else
                'si il n'existe pas deja dans la liste
                For Y = 0 To M_CptIDDesti - 1
                    If (M_TabIDDesti(Y).lID = CLng(VntTempo)) Then
                        bExiste = True
                        Exit For
                    End If
                Next Y
                If (bExiste = False) Then
                    M_TabIDDesti(IndIDDesti).lID = CLng(VntTempo)
                    'recuperer dans la table donnees le type
                    Texte = "SELECT * FROM " & TABLE_VARALARM _
                            & " WHERE " & COL_ID_VARALARM & " =" & M_TabIDDesti(IndIDDesti).lID
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt2 = rstTmp.RecordCount
                    If (cpt2 > 0) Then
                        rstTmp.MoveLast
                        VntTempo = rstTmp(COL_IDEQ_VARALARM)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                            M_TabIDDesti(IndIDDesti).szMnemo = RenseigneNomEq(lIDEq)
                        End If
                    End If
                    M_TabIDDesti(IndIDDesti).usType = DEVIO_DATA_ALARM
                    IndIDDesti = IndIDDesti + 1
                End If
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste desti
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear
    
    For i = 0 To IndIDDesti - 1
        Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " & _
                COL_ID_VARALARM & " = " & M_TabIDDesti(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
            If IsNull(VntTempo) Then
                Set itmadd = lvDesti.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvDesti.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'equipement
            itmadd.SubItems(1) = M_TabIDDesti(i).szMnemo
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
                
    Next i
End Sub

Sub MajListeDestiVarPhy()
Dim CptIDDesti As Long
Dim TabIDDesti() As Long
Dim IndIDDesti As Long
Dim bExiste  As Boolean
Dim lIDEq As Long

    'recupere tous les ID desti de la table routage
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ROUTVARPHY)
    M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDDesti(M_CptIDDesti)
        IndIDDesti = 0
        For i = 0 To M_CptIDDesti - 1
            bExiste = False
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARPHY)
            If IsNull(VntTempo) Then
                M_TabIDDesti(i).lID = 0
            Else
                'si il n'existe pas deja dans la liste
                For Y = 0 To M_CptIDDesti - 1
                    If (M_TabIDDesti(Y).lID = CLng(VntTempo)) Then
                        bExiste = True
                        Exit For
                    End If
                Next Y
                If (bExiste = False) Then
                    M_TabIDDesti(IndIDDesti).lID = CLng(VntTempo)
                    'recuperer dans la table donnees le type
                    Texte = "SELECT * FROM " & TABLE_VARPHYSI _
                            & " WHERE " & COL_ID_VARPHYSI & " =" & M_TabIDDesti(IndIDDesti).lID
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt2 = rstTmp.RecordCount
                    If (cpt2 > 0) Then
                        rstTmp.MoveLast
                        VntTempo = rstTmp(COL_IDEQ_VARPHYSI)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                            M_TabIDDesti(IndIDDesti).szMnemo = RenseigneNomEq(lIDEq)
                        End If
                    End If
                    M_TabIDDesti(IndIDDesti).usType = DEVIO_DATA_PHYSICAL
                    IndIDDesti = IndIDDesti + 1
                End If
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste desti
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear
    
    For i = 0 To IndIDDesti - 1
        Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " & _
                COL_ID_VARPHYSI & " = " & M_TabIDDesti(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI)
            If IsNull(VntTempo) Then
                Set itmadd = lvDesti.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvDesti.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'equipement
            itmadd.SubItems(1) = M_TabIDDesti(i).szMnemo
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
                
    Next i
End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    'renseigner la combo type variable
    ComboTypeVar.AddItem CStr(VAR_LOG)
    ComboTypeVar.AddItem CStr(VAR_ALARM)
    ComboTypeVar.AddItem CStr(VAR_PHYS)
    
    ComboTypeVar.Enabled = False
    
    BtAjouter.Enabled = False
    BtRetirer.Enabled = False
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtAjouter.Enabled = False
        Me.BtDelete.Enabled = False
        Me.BtNouveau.Enabled = False
        Me.BtRetirer.Enabled = False
    End If
    
End Sub

Private Sub lvDesti_Click()
    'securite
    If (lvDesti.ListItems.COUNT > 0) Then
        'si mode donnees
        If OptionDonnees.Value = True Then
            If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                'recuperer l'id de l'eq select.
                Set itmadd = lvDesti.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqDesti = 0
                    Else
                        M_IDEqDesti = CLng(VntTempo)
                    End If
                End If
                
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtAjouter.Enabled = True
                End If
                BtRetirer.Enabled = False
                'recupere l'ID de la donnees desti select.
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " & _
                        COL_MNEMO_DONNEES & " ='" & lvDesti.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & M_IDEqDesti
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        M_IDDesti = 0
                    Else
                        M_IDDesti = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtAjouter.Enabled = False
            End If
            Call MajListeSourceDonnees
        
        ElseIf OptionFichier.Value = True Then
        
            If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                'recuperer l'id de l'eq select.
                Set itmadd = lvDesti.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqDesti = 0
                    Else
                        M_IDEqDesti = CLng(VntTempo)
                    End If
                End If
            
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtAjouter.Enabled = True
                End If
                BtRetirer.Enabled = False
                'recupere l'ID du fichier  desti select.
                Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS & " WHERE " & _
                        COL_MNEMO_FICHIERS & " ='" & lvDesti.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & "=" & M_IDEqDesti
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                        M_IDDesti = 0
                    Else
                        M_IDDesti = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtAjouter.Enabled = False
            End If
            Call MajListeSourceFichiers
            
        ElseIf OptionVariables.Value = True Then
        
            'suivant le type de variables
            Select Case (ComboTypeVar.Text)
            Case VAR_LOG
                If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                    'recuperer l'id de l'eq select.
                    Set itmadd = lvDesti.SelectedItem
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                            COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                            M_IDEqDesti = 0
                        Else
                            M_IDEqDesti = CLng(VntTempo)
                        End If
                    End If
                
                    If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                        BtAjouter.Enabled = True
                    End If
                    BtRetirer.Enabled = False
                    'recupere l'ID de la donnees desti select.
                    Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG & " WHERE " & _
                            COL_MNEMO_VARLOG & " ='" & lvDesti.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARLOG & "=" & M_IDEqDesti
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                        If IsNull(VntTempo) Then
                            M_IDDesti = 0
                        Else
                            M_IDDesti = CLng(VntTempo)
                        End If
                    End If
                    
                Else
                    BtAjouter.Enabled = False
                End If
                Call MajListeSourceVarLog
            Case VAR_PHYS
                If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                    'recuperer l'id de l'eq select.
                    Set itmadd = lvDesti.SelectedItem
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                            COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                            M_IDEqDesti = 0
                        Else
                            M_IDEqDesti = CLng(VntTempo)
                        End If
                    End If
                
                    If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                        BtAjouter.Enabled = True
                    End If
                    BtRetirer.Enabled = False
                    'recupere l'ID de la donnees desti select.
                    Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI & " WHERE " & _
                            COL_MNEMO_VARPHYSI & " ='" & lvDesti.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARPHYSI & "=" & M_IDEqDesti
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                        If IsNull(VntTempo) Then
                            M_IDDesti = 0
                        Else
                            M_IDDesti = CLng(VntTempo)
                        End If
                    End If
                    
                Else
                    BtAjouter.Enabled = False
                End If
                Call MajListeSourceVarPhy
            Case Else
            End Select
        
        End If
    
    End If

End Sub
Sub MajListeSourceDonnees()
Dim IndIDSource As Long
Dim lIDEq As Long

    'recupere tous les ID source de la table routage = ID desti
    Texte = "SELECT " & COL_IDSOURCE_ROUTDONNEES & " FROM " & TABLE_ROUTDONNEES _
            & " WHERE " & COL_IDDESTI_ROUTDONNEES & "=" & M_IDDesti
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDSource > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDSource(M_CptIDSource)
        IndIDSource = 0
        For i = 0 To M_CptIDSource - 1
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTDONNEES)
            If IsNull(VntTempo) Then
                M_TabIDSource(i).lID = 0
            Else
               M_TabIDSource(i).lID = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste source
    'clear des entetes de colonnes
    lvSource.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvSource.View = lvwReport
    
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
    
    For i = 0 To M_CptIDSource - 1
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                COL_ID_DONNEES & " = " & M_TabIDSource(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Set itmadd = lvSource.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvSource.ListItems.Add(Text:=CStr(VntTempo))
            End If
            
            'equipement
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
                    COL_ID_EQ & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo eq
                VntTempo = rstTmp(COL_MNEMO_EQ)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(1) = CHAINE_VIDE
                Else
                    itmadd.SubItems(1) = CStr(VntTempo)
                End If
            End If
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
    Next i
End Sub
Sub MajListeSourceFichiers()
Dim IndIDSource As Long
Dim lIDEq As Long

    'recupere tous les ID source de la table routage = ID desti
    Texte = "SELECT " & COL_IDSOURCE_ROUTFICHIERS & " FROM " & TABLE_ROUTFICHIERS _
            & " WHERE " & COL_IDDESTI_ROUTFICHIERS & "=" & M_IDDesti
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDSource > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDSource(M_CptIDSource)
        IndIDSource = 0
        For i = 0 To M_CptIDSource - 1
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTFICHIERS)
            If IsNull(VntTempo) Then
                M_TabIDSource(i).lID = 0
            Else
               M_TabIDSource(i).lID = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste source
    'clear des entetes de colonnes
    lvSource.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvSource.View = lvwReport
    
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
    
    For i = 0 To M_CptIDSource - 1
        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " & _
                COL_ID_FICHIERS & " = " & M_TabIDSource(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                Set itmadd = lvSource.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvSource.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'equipement
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
                    COL_ID_EQ & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo eq
                VntTempo = rstTmp(COL_MNEMO_EQ)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(1) = CHAINE_VIDE
                Else
                    itmadd.SubItems(1) = CStr(VntTempo)
                End If
            End If
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
    Next i
End Sub

Sub MajListeSourceVarLog()
Dim IndIDSource As Long
Dim lIDEq As Long

    'recupere tous les ID source de la table routage = ID desti
    Texte = "SELECT " & COL_IDSOURCE_ROUTVARLOG & " FROM " & TABLE_ROUTVARLOG _
            & " WHERE " & COL_IDDESTI_ROUTVARLOG & "=" & M_IDDesti
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDSource > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDSource(M_CptIDSource)
        IndIDSource = 0
        For i = 0 To M_CptIDSource - 1
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARLOG)
            If IsNull(VntTempo) Then
                M_TabIDSource(i).lID = 0
            Else
               M_TabIDSource(i).lID = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste source
    'clear des entetes de colonnes
    lvSource.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvSource.View = lvwReport
    
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
    
    For i = 0 To M_CptIDSource - 1
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                COL_ID_DONNEES & " = " & M_TabIDSource(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Set itmadd = lvSource.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvSource.ListItems.Add(Text:=CStr(VntTempo))
            End If
            
            'equipement
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
                    COL_ID_EQ & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo eq
                VntTempo = rstTmp(COL_MNEMO_EQ)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(1) = CHAINE_VIDE
                Else
                    itmadd.SubItems(1) = CStr(VntTempo)
                End If
            End If
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
    Next i

End Sub

Sub MajListeSourceVarAlarm()
Dim IndIDSource As Long
Dim lIDEq As Long

    'recupere tous les ID source de la table routage = ID desti
    Texte = "SELECT " & COL_IDSOURCE_ROUTVARALARM & " FROM " & TABLE_ROUTVARALARM _
            & " WHERE " & COL_IDDESTI_ROUTVARALARM & "=" & M_IDDesti
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDSource > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDSource(M_CptIDSource)
        IndIDSource = 0
        For i = 0 To M_CptIDSource - 1
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARALARM)
            If IsNull(VntTempo) Then
                M_TabIDSource(i).lID = 0
            Else
               M_TabIDSource(i).lID = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste source
    'clear des entetes de colonnes
    lvSource.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvSource.View = lvwReport
    
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
    
    For i = 0 To M_CptIDSource - 1
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                COL_ID_DONNEES & " = " & M_TabIDSource(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Set itmadd = lvSource.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvSource.ListItems.Add(Text:=CStr(VntTempo))
            End If
            
            'equipement
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
                    COL_ID_EQ & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo eq
                VntTempo = rstTmp(COL_MNEMO_EQ)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(1) = CHAINE_VIDE
                Else
                    itmadd.SubItems(1) = CStr(VntTempo)
                End If
            End If
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
    Next i

End Sub

Sub MajListeSourceVarPhy()
Dim IndIDSource As Long
Dim lIDEq As Long
    
    'recupere tous les ID source de la table routage = ID desti
    Texte = "SELECT " & COL_IDSOURCE_ROUTVARPHY & " FROM " & TABLE_ROUTVARPHY _
            & " WHERE " & COL_IDDESTI_ROUTVARPHY & "=" & M_IDDesti
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptIDSource > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptIDSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabIDSource(M_CptIDSource)
        IndIDSource = 0
        For i = 0 To M_CptIDSource - 1
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARPHY)
            If IsNull(VntTempo) Then
                M_TabIDSource(i).lID = 0
            Else
               M_TabIDSource(i).lID = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'renseigne la liste source
    'clear des entetes de colonnes
    lvSource.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'description
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    
    'Set the view property of the Listview control to Report view
    lvSource.View = lvwReport
    
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
    
    For i = 0 To M_CptIDSource - 1
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                COL_ID_DONNEES & " = " & M_TabIDSource(i).lID
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Set itmadd = lvSource.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvSource.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'equipement
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
                    COL_ID_EQ & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo eq
                VntTempo = rstTmp(COL_MNEMO_EQ)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(1) = CHAINE_VIDE
                Else
                    itmadd.SubItems(1) = CStr(VntTempo)
                End If
            End If
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            
        End If
    Next i

End Sub


Private Sub lvDesti_ColumnClick(ByVal ColumnHeader As MSComctlLib.ColumnHeader)
    If (lvDesti.SortOrder = lvwAscending) Then
        lvDesti.SortOrder = lvwDescending
    Else
        lvDesti.SortOrder = lvwAscending
    End If
    lvDesti.SortKey = ColumnHeader.Index - 1
    lvDesti.Sorted = True

End Sub

Private Sub lvDesti_KeyUp(KeyCode As Integer, Shift As Integer)
    'securite
    If (lvDesti.ListItems.COUNT > 0) Then
        'si mode donnees
        If OptionDonnees.Value = True Then
            If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtAjouter.Enabled = True
                End If
                'recuperer l'id de l'eq select.
                Set itmadd = lvDesti.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqDesti = 0
                    Else
                        M_IDEqDesti = CLng(VntTempo)
                    End If
                End If
                
                BtRetirer.Enabled = False
                'recupere l'ID de la donnees desti select.
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " & _
                        COL_MNEMO_DONNEES & " ='" & lvDesti.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & M_IDEqDesti
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        M_IDDesti = 0
                    Else
                        M_IDDesti = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtAjouter.Enabled = False
            End If
            Call MajListeSourceDonnees
        
        ElseIf OptionFichier.Value = True Then
        
            If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                'recuperer l'id de l'eq select.
                Set itmadd = lvDesti.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqDesti = 0
                    Else
                        M_IDEqDesti = CLng(VntTempo)
                    End If
                End If
            
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtAjouter.Enabled = True
                End If
                BtRetirer.Enabled = False
                'recupere l'ID du fichier  desti select.
                Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS & " WHERE " & _
                        COL_MNEMO_FICHIERS & " ='" & lvDesti.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & "=" & M_IDEqDesti
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                        M_IDDesti = 0
                    Else
                        M_IDDesti = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtAjouter.Enabled = False
            End If
            Call MajListeSourceFichiers
            
        ElseIf OptionVariables.Value = True Then
        
            'suivant le type de variables
            Select Case (ComboTypeVar.Text)
            Case VAR_LOG
                If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                    'recuperer l'id de l'eq select.
                    Set itmadd = lvDesti.SelectedItem
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                            COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                            M_IDEqDesti = 0
                        Else
                            M_IDEqDesti = CLng(VntTempo)
                        End If
                    End If
                
                    If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                        BtAjouter.Enabled = True
                    End If
                    BtRetirer.Enabled = False
                    'recupere l'ID de la donnees desti select.
                    Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG & " WHERE " & _
                            COL_MNEMO_VARLOG & " ='" & lvDesti.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARLOG & "=" & M_IDEqDesti
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                        If IsNull(VntTempo) Then
                            M_IDDesti = 0
                        Else
                            M_IDDesti = CLng(VntTempo)
                        End If
                    End If
                    
                Else
                    BtAjouter.Enabled = False
                End If
                Call MajListeSourceVarLog
            Case VAR_PHYS
                    'recuperer l'id de l'eq select.
                    Set itmadd = lvDesti.SelectedItem
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                            COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                            M_IDEqDesti = 0
                        Else
                            M_IDEqDesti = CLng(VntTempo)
                        End If
                    End If
            
                If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
                    If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                        BtAjouter.Enabled = True
                    End If
                    BtRetirer.Enabled = False
                    'recupere l'ID de la donnees desti select.
                    Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI & " WHERE " & _
                            COL_MNEMO_VARPHYSI & " ='" & lvDesti.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARPHYSI & "=" & M_IDEqDesti
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                        If IsNull(VntTempo) Then
                            M_IDDesti = 0
                        Else
                            M_IDDesti = CLng(VntTempo)
                        End If
                    End If
                    
                Else
                    BtAjouter.Enabled = False
                End If
                Call MajListeSourceVarPhy
            Case Else
            End Select
        
        End If
    
    End If


End Sub

Private Sub lvSource_Click()
    'securite
    If (lvSource.ListItems.COUNT > 0) Then
        'si mode donnees
        If OptionDonnees.Value = True Then
            If (lvSource.SelectedItem <> CHAINE_VIDE) Then
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtRetirer.Enabled = True
                End If
                'recuperer l'id de l'eq select.
                Set itmadd = lvSource.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqSource = 0
                    Else
                        M_IDEqSource = CLng(VntTempo)
                    End If
                End If

                BtAjouter.Enabled = False
                'recupere l'ID de la donnees source select.
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " & _
                        COL_MNEMO_DONNEES & " ='" & lvSource.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & M_IDEqSource
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        M_IDSource = 0
                    Else
                        M_IDSource = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtRetirer.Enabled = False
            End If
        
        ElseIf OptionFichier.Value = True Then
            If (lvSource.SelectedItem <> CHAINE_VIDE) Then
                'recuperer l'id de l'eq select.
                Set itmadd = lvSource.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqSource = 0
                    Else
                        M_IDEqSource = CLng(VntTempo)
                    End If
                End If
            
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtRetirer.Enabled = True
                End If
                BtAjouter.Enabled = False
                'recupere l'ID de fichier source select.
                Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS & " WHERE " & _
                        COL_MNEMO_FICHIERS & " ='" & lvSource.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & "=" & M_IDEqSource
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                        M_IDSource = 0
                    Else
                        M_IDSource = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtRetirer.Enabled = False
            End If
        Else
            'type  variable
            If (lvSource.SelectedItem <> CHAINE_VIDE) Then
                'recuperer l'id de l'eq select.
                Set itmadd = lvSource.SelectedItem
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " & _
                        COL_MNEMO_EQ & " ='" & itmadd.SubItems(1) & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        M_IDEqSource = 0
                    Else
                        M_IDEqSource = CLng(VntTempo)
                    End If
                End If
            
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtRetirer.Enabled = True
                End If
                BtAjouter.Enabled = False
                'recupere l'ID de la donnees source select.
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " & _
                        COL_MNEMO_DONNEES & " ='" & lvSource.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & M_IDEqSource
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        M_IDSource = 0
                    Else
                        M_IDSource = CLng(VntTempo)
                    End If
                End If
                
            Else
                BtRetirer.Enabled = False
            End If
        
        End If
    End If
End Sub

Private Sub lvSource_ColumnClick(ByVal ColumnHeader As MSComctlLib.ColumnHeader)
    If (lvSource.SortOrder = lvwAscending) Then
        lvSource.SortOrder = lvwDescending
    Else
        lvSource.SortOrder = lvwAscending
    End If
    lvSource.SortKey = ColumnHeader.Index - 1
    lvSource.Sorted = True

End Sub

Private Sub OptionDonnees_Click()
    Call MajListeDestiDonnees
    lvSource.ListItems.Clear
    BtRetirer.Enabled = False
    BtAjouter.Enabled = False
    ComboTypeVar.Enabled = False
End Sub

Private Sub OptionFichier_Click()
    Call MajListeDestiFichiers
    lvSource.ListItems.Clear
    BtRetirer.Enabled = False
    BtAjouter.Enabled = False
    ComboTypeVar.Enabled = False
End Sub

Private Sub OptionVariables_Click()
    lvSource.ListItems.Clear
    BtRetirer.Enabled = False
    BtAjouter.Enabled = False
    ComboTypeVar.Enabled = True
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear
    'clear des entetes de colonnes
    lvSource.ListItems.Clear
    
End Sub
