VERSION 5.00
Begin VB.Form FrmScenarioNew 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Enreg scénario"
   ClientHeight    =   1890
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8370
   Icon            =   "FrmScenarioNew.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   1890
   ScaleWidth      =   8370
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5345"
   Begin VB.TextBox chDesc 
      Height          =   285
      Left            =   1905
      MaxLength       =   20
      TabIndex        =   5
      Top             =   750
      Width           =   6120
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   6585
      TabIndex        =   2
      Tag             =   "5018"
      Top             =   1290
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   4665
      TabIndex        =   1
      Tag             =   "5017"
      Top             =   1290
      Width           =   1455
   End
   Begin VB.TextBox ChNomScenario 
      Height          =   285
      Left            =   1905
      MaxLength       =   20
      TabIndex        =   0
      Top             =   285
      Width           =   2850
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   300
      Left            =   165
      TabIndex        =   4
      Tag             =   "5007"
      Top             =   750
      Width           =   1500
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   300
      Left            =   180
      TabIndex        =   3
      Tag             =   "5006"
      Top             =   285
      Width           =   1500
   End
End
Attribute VB_Name = "FrmScenarioNew"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
Dim chTmp, szValeur As String
Dim lng As Integer
Dim Retour As Boolean
Dim i, cpt As Integer
Dim msg, titre, style, reponse, Texte
    
    'si chps renseigne
    If (ChNomScenario.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChNomScenario.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            'If (chDesc.Text = CHAINE_VIDE) Then
            '    chDesc.Text = CHAINE_ESPACE
            'End If
            G_szDescScenarioSelect = chDesc.Text
            'creation de la table
            If (CreateTable(ChNomScenario.Text)) Then
                'modif de la date enreg de la table
                Texte = "SELECT * FROM " & TABLE_LISTESCENARIO & " WHERE " _
                        & COL_MNEMO_LISTESCENARIO & "='" & ChNomScenario.Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If cpt > 0 Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEENREG_LISTESCENARIO) = Date & CHAINE_ESPACE & Time
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESC_LISTESCENARIO) = chDesc.Text
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                End If
                'detruit tous les elt existant
                Texte = "DELETE * FROM " & ChNomScenario.Text
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                
            Else
                'enreg la nouvelle table
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LISTESCENARIO)
                
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_LISTESCENARIO) = ChNomScenario.Text
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESC_LISTESCENARIO) = chDesc.Text
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEENREG_LISTESCENARIO) = Date & CHAINE_ESPACE & Time
                'Maj dans la table
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                
            End If
            
            'ouverture de la table
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(ChNomScenario.Text)
            
            'enreg des entités configurées dans la liste surv
            For i = 0 To G_NbEltListeSurv
                'si l'entité n'a pas été supprimé de la liste
                If (G_TabListeSurv(i).bExistant) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_SCENARIO) = G_TabListeSurv(i).lID
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_SCENARIO) = G_TabListeSurv(i).usType
                    'If (G_TabListeSurv(i).szValeur = CHAINE_VIDE) Then
                    '    szValeur = CHAINE_ESPACE
                    'Else
                    '    szValeur = G_TabListeSurv(i).szValeur
                    'End If
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALREF_SCENARIO) = szValeur
                    'Maj dans la table cartes
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                End If
            Next i
            Unload Me
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            ChNomScenario.SetFocus
        End If

    Else
        'Msg d'erreur Le nom du scénario doit etre renseigné
        msg = DllLoadResString(CLng(5361))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        ChNomScenario.SetFocus
    End If
    
End Sub


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        BtValider_Click
    End If

End Sub

Private Sub Form_Load()
    ChNomScenario.MaxLength = MAX_CAR_MNEMO
    chDesc.MaxLength = MAX_CAR_DESCRIPTION
    DllLoadResStrings Me
    ChNomScenario.Text = G_szScenarioSelect
    chDesc.Text = G_szDescScenarioSelect
End Sub
Private Function CreateTable(NomTable As String)
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim Retour As Boolean

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(NomTable)
    On Error GoTo 0
    Retour = True
    GoTo Suite

TableInexistante:
    Retour = False
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(NomTable)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_NUMTYPE_SCENARIO, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPE_SCENARIO, dbInteger)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_VALREF_SCENARIO, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite:

    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, NomTable, COL_VALREF_SCENARIO, dbText, True)

CreateTable = Retour
End Function


