VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmConnection 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "FrmConnection"
   ClientHeight    =   6255
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8670
   Icon            =   "FrmConnection.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6255
   ScaleWidth      =   8670
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5718"
   WhatsThisHelp   =   -1  'True
   Begin VB.Frame FrameParam 
      Caption         =   ".Paramètres"
      Enabled         =   0   'False
      Height          =   855
      Left            =   360
      TabIndex        =   7
      Tag             =   "5726"
      Top             =   4200
      Width           =   7935
      Begin VB.CommandButton CmdApply 
         Caption         =   "CmdApply"
         Height          =   315
         Left            =   6000
         TabIndex        =   13
         Tag             =   "5727"
         Top             =   360
         Width           =   1335
      End
      Begin VB.TextBox TextWait 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   4320
         TabIndex        =   11
         Text            =   "TextWait"
         Top             =   360
         Width           =   735
      End
      Begin VB.TextBox TextTry 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   2160
         TabIndex        =   9
         Text            =   "TextTry"
         Top             =   360
         Width           =   615
      End
      Begin VB.Label Label3 
         AutoSize        =   -1  'True
         Caption         =   " (s)"
         Height          =   195
         Left            =   5040
         TabIndex        =   12
         Top             =   480
         Width           =   210
      End
      Begin VB.Label LabelWait 
         Alignment       =   1  'Right Justify
         Caption         =   "Intervalle.:."
         Height          =   255
         Left            =   3240
         TabIndex        =   10
         Tag             =   "5720"
         Top             =   360
         Width           =   975
      End
      Begin VB.Label LabelTry 
         Alignment       =   1  'Right Justify
         Caption         =   "Nombre de tentatives.:."
         Height          =   255
         Left            =   360
         TabIndex        =   8
         Tag             =   "5719"
         Top             =   360
         Width           =   1695
      End
   End
   Begin VB.CommandButton BtRetirer 
      Caption         =   "Retirer"
      Height          =   375
      Left            =   6840
      TabIndex        =   4
      Tag             =   "5124"
      Top             =   5520
      Width           =   1455
   End
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter"
      Height          =   375
      Left            =   5280
      TabIndex        =   3
      Tag             =   "5123"
      Top             =   5520
      Width           =   1455
   End
   Begin VB.CommandButton BtDelete 
      Caption         =   "delete"
      Height          =   375
      Left            =   1920
      TabIndex        =   1
      Tag             =   "5124"
      Top             =   5520
      Width           =   1455
   End
   Begin VB.CommandButton BtNouveau 
      Caption         =   "new"
      Height          =   375
      Left            =   360
      TabIndex        =   0
      Tag             =   "5123"
      Top             =   5520
      Width           =   1455
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   3600
      TabIndex        =   2
      Tag             =   "5128"
      Top             =   5520
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvDesti 
      CausesValidation=   0   'False
      Height          =   3600
      Left            =   4560
      TabIndex        =   5
      Top             =   240
      Width           =   3885
      _ExtentX        =   6853
      _ExtentY        =   6350
      LabelEdit       =   1
      Sorted          =   -1  'True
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
      Height          =   3600
      Left            =   240
      TabIndex        =   6
      Top             =   240
      Width           =   3885
      _ExtentX        =   6853
      _ExtentY        =   6350
      LabelEdit       =   1
      Sorted          =   -1  'True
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
      Y1              =   6000
      Y2              =   6000
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   5400
      Y2              =   5400
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   5400
      Y2              =   6000
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   5280
      Y2              =   6000
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   615
      Left            =   240
      Top             =   5400
      Width           =   8175
   End
End
Attribute VB_Name = "FrmConnection"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const DEF_TRY_CONNECT = 3
Const DEF_WAIT_CONNECT = 300
Const LEN_TRY_CONNECT = 4
Const LEN_WAIT_CONNECT = 6

Dim M_IDSource As Long
Dim M_IDEqSource As Long
Dim M_TypeSource As Integer
Dim M_szNomSource  As String
Dim M_TableSource() As TableSrcDesti
Dim M_CptTableSource As Long
'Dim M_TableConnectDesti().sTableDesti() As TableSrcDesti
Dim M_TableConnectDesti() As TableConnectDesti
Dim M_CptTableDesti As Long


Dim Texte As String
Dim usID As Long
Dim usType As Integer
Dim cpt As Long
Dim VntTempo As Variant
Dim szType As String
Dim i As Long
Dim z As Long
Dim Y As Long
Dim itmadd
Dim clmAdd


Private Sub BtAjouter_Click()
Dim bAjoute As Boolean

    ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptTableDesti)
    G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptTableDesti
    For i = 0 To M_CptTableDesti - 1
        G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TableConnectDesti(i).sTableDesti.lID
        G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TableConnectDesti(i).sTableDesti.usType
    Next i
    G_usModeListeEntite = MODE_LISTE_CONNECTION_DESTI
    G_szFiltreSup = CHAINE_VIDE
    G_szDonneesSel = CHAINE_VIDE
    G_szTypeEntite = CHAINE_VIDE
    FrmListeEntite.lvListView.MultiSelect = True
    FrmListeEntite.Show vbModal
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    G_szFiltreSup = CHAINE_VIDE
    bAjoute = False
    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            bAjoute = True
            usType = 0
            usID = 0
            'suivant le type d'entite
            Select Case G_szTypeEntite
                Case EQ
                    'recuperer l'id de l' eq select
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_MNEMO_EQ & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_EQUIPMENT
                    End If
                    
                    'ajoute le nouv enreg
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONNECTION)
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_CONNECTION) = M_IDSource
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_CONNECTION) = M_TypeSource
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOSOURCE_CONNECTION) = M_szNomSource
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_CONNECTION) = usID
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_CONNECTION) = usType
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_CONNECTION) = G_szDonneesSel
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TRY_CONNECTION) = DEF_TRY_CONNECT
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INTERVAL_CONNECTION) = DEF_WAIT_CONNECT
                    'Maj dans la table
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
            
            End Select
            
        End If
    Next z
    If (bAjoute = True) Then
        'maj de la list source
        Call MajListeDesti
        Call IncrementeVersion
    End If
End Sub

Private Sub BtDelete_Click()

    BtRetirer.Enabled = False
    Me.FrameParam.Enabled = False
    Me.TextTry.Text = ""
    Me.TextWait.Text = ""
    BtAjouter.Enabled = False
    'securite
    If (lvSource.ListItems.COUNT > 0) Then
        If (M_IDSource > 0) Then
            'detruire la donnees source
            Texte = "DELETE * FROM " & TABLE_CONNECTION & " WHERE " _
                    & COL_IDSOURCE_CONNECTION & "=" & M_IDSource _
                    & " AND " & COL_TYPESOURCE_CONNECTION & "=" & M_TypeSource
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            'Maj de la liste source
            Call MajListeSource
            Call IncrementeVersion
            'clear de la liste desti
            lvDesti.ListItems.Clear
        End If
    End If
End Sub

Private Sub BtFermer_Click()
    
    Call CleanTableConnection
    Unload Me
    
End Sub

Private Sub BtNouveau_Click()
    
    BtRetirer.Enabled = False
    Me.FrameParam.Enabled = False
    Me.TextTry.Text = ""
    Me.TextWait.Text = ""
    BtAjouter.Enabled = False

    G_szDonneesSel = CHAINE_VIDE
    G_szFiltreSup = " AND " & COL_TYPE_DONNEES & " = " & DEVIO_DATA_BOOL _
                    & " AND " & COL_IOTYPE_DONNEES & " <> " & TYPE_S
        
    ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_CptTableSource)
    G_TabProjets(G_IndProjetSelect).usCptIDListe = M_CptTableSource
    For i = 0 To M_CptTableSource - 1
        G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TableSource(i).lID
        G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TableSource(i).usType
    Next i
    G_usModeListeEntite = MODE_LISTE_CONNECTION_SOURCE
    G_szDonneesSel = CHAINE_VIDE
    G_szTypeEntite = CHAINE_VIDE
    FrmListeEntite.Show vbModal
    G_szFiltreSup = CHAINE_VIDE
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    If (G_szDonneesSel <> CHAINE_VIDE) Then
    
        Select Case G_szTypeEntite
        Case DONNEES
            'recuperer l'id de la donnees select
            Texte = "SELECT * FROM " & TABLE_DONNEES _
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
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                If IsNull(VntTempo) Then
                   usType = 0
                Else
                    usType = CLng(VntTempo)
                End If
                
            End If
            
        Case VAR_LOG
            'recuperer l'id de la var log select.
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
                usType = DEVIO_DATA_LOGICAL
            End If
        
        Case VAR_ALARM
            'recuperer l'id de la var alarm select.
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
                usType = DEVIO_DATA_ALARM
            End If
        
        Case VAR_TACHE
            'recuperer l'id de la var tache select.
            Texte = "SELECT " & COL_ID_TACHES & " FROM " & TABLE_TACHES _
                    & " WHERE " & COL_MNEMO_TACHES & " = '" & G_szDonneesSel & "'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                If IsNull(VntTempo) Then
                   usID = 0
                Else
                    usID = CLng(VntTempo)
                End If
                usType = DEVIO_TASK
            End If
        
        End Select
    
        'mise a jour de la table Connection
        'On enregistre le nouveau
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONNECTION)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_CONNECTION) = usID
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_CONNECTION) = usType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOSOURCE_CONNECTION) = G_szDonneesSel
        'Maj dans la table
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        'maj de la list desti
        Call MajListeSource
        Call IncrementeVersion
    End If
End Sub

Private Sub BtRetirer_Click()
Dim bSupp As Boolean
Dim bTrouve As Boolean

    bSupp = False
    For z = 1 To lvDesti.ListItems.COUNT
        If (lvDesti.ListItems.Item(z).Selected) Then
            If (M_IDSource > 0) And (lvDesti.ListItems.Item(z).Text <> CHAINE_VIDE) Then
                bSupp = True
                ' Modif CF 02/03/07 lvDesti.ListItems.Item(z) remplace lvDesti.SelectedItem
                Set itmadd = lvDesti.ListItems.Item(z)
                'on recherche l'entite desti de select.
                bTrouve = False
                For i = 0 To M_CptTableDesti - 1
                    
                    ' modif CF 02/03/07 lvDesti.ListItems.Item(z).Text remplace lvDesti.SelectedItem
                    'If (M_TableConnectDesti(i).sTableDesti.szMnemo = lvDesti.SelectedItem) And
                    'If (M_TableConnectDesti(i).sTableDesti.szMnemo = lvDesti.ListItems.Item(z).Text) And _
                    '    (M_TableConnectDesti(i).sTableDesti.szEqMnemo = itmadd.SubItems(1)) Then
                    If (M_TableConnectDesti(i).sTableDesti.szMnemo = lvDesti.ListItems.Item(z).Text) Then
                        bTrouve = True
                        Exit For
                    End If
                Next i
                
                'si trouve dans la table mem
                If (bTrouve = True) Then
                    'detruire la ligne dans la table Connection
                    Texte = "DELETE * FROM " & TABLE_CONNECTION & " WHERE " _
                            & COL_IDDESTI_CONNECTION & "=" & M_TableConnectDesti(i).sTableDesti.lID & " AND " _
                            & COL_TYPEDESTI_CONNECTION & "=" & M_TableConnectDesti(i).sTableDesti.usType & " AND " _
                            & COL_IDSOURCE_CONNECTION & "=" & M_IDSource & " AND " _
                            & COL_TYPESOURCE_CONNECTION & "=" & M_TypeSource
                    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                    
                End If

            End If
        End If
    Next z
    If (bSupp = True) Then
        'Maj de la liste desti
        Call MajListeDesti
        Call IncrementeVersion
        
        Me.BtRetirer.Enabled = False
        Me.FrameParam.Enabled = False
        Me.TextTry.Text = ""
        Me.TextWait.Text = ""
    End If
End Sub

Private Sub CmdApply_Click()
Dim bOK As Boolean
Dim bTrouve As Boolean
Dim szReq As String
Dim rs As Recordset

    bOK = True
    
    If CheckDecimalText(Me.TextTry.Text) = False Then
        MsgBox LoadResString(5728), vbExclamation, ""
        bOK = False
    Else
        Me.TextTry.Text = CInt(Me.TextTry.Text)
    End If
    
    If CheckDecimalText(Me.TextWait.Text) = False Then
        MsgBox LoadResString(5729), vbExclamation, ""
        bOK = False
    Else
        Me.TextWait.Text = CLng(Me.TextWait.Text)
    End If
    
    If bOK = True Then
        'on recherche l'entite desti de select.
        bTrouve = False
        For i = 0 To M_CptTableDesti - 1
            If (M_TableConnectDesti(i).sTableDesti.szMnemo = Me.lvDesti.SelectedItem.Text) Then
                bTrouve = True
                Exit For
            End If
        Next i
        
        'si trouve dans la table mem
        If (bTrouve = True) Then
            M_TableConnectDesti(i).iTry = CInt(Me.TextTry.Text)
            M_TableConnectDesti(i).lInterval = CLng(Me.TextWait.Text)
            
            szReq = SELECTFROM & TABLE_CONNECTION & WHERE & _
                    COL_IDDESTI_CONNECTION & " = " & M_TableConnectDesti(i).sTableDesti.lID & ET & _
                    COL_TYPEDESTI_CONNECTION & " = " & M_TableConnectDesti(i).sTableDesti.usType & ET & _
                    COL_IDSOURCE_CONNECTION & " = " & M_IDSource & ET & _
                    COL_TYPESOURCE_CONNECTION & " = " & M_TypeSource
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            
            If rsCount(rs) = 1 Then
                rs.Edit
                rs(COL_TRY_CONNECTION) = M_TableConnectDesti(i).iTry
                rs(COL_INTERVAL_CONNECTION) = M_TableConnectDesti(i).lInterval
                rs.Update
            End If
    
            Me.lvDesti.SelectedItem.ListSubItems(1).Text = M_TableConnectDesti(i).iTry
            Me.lvDesti.SelectedItem.ListSubItems(2).Text = M_TableConnectDesti(i).lInterval
        End If
    End If
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 85)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub


Private Sub Form_Load()

    DllLoadResStrings Me
    
    Me.TextTry.MaxLength = LEN_TRY_CONNECT
    Me.TextWait.MaxLength = LEN_WAIT_CONNECT
    
    BtAjouter.Enabled = False
    BtRetirer.Enabled = False
    Me.FrameParam.Enabled = False
    Me.TextTry.Text = ""
    Me.TextWait.Text = ""
    
    'si acces par les taches: boutons a gauche non visibles et auto selection de la tache
    If G_ulTaskParamID > 0 Then
        Me.BtNouveau.Visible = False
        Me.BtDelete.Visible = False
    End If
        
    MajListeSource
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtAjouter.Enabled = False
        Me.BtDelete.Enabled = False
        Me.BtNouveau.Enabled = False
        Me.BtRetirer.Enabled = False
        Me.FrameParam.Enabled = False
        Me.TextTry.Text = ""
        Me.TextWait.Text = ""
    End If
    
End Sub

Private Sub lvDesti_Click()
    'securite
    If (lvDesti.ListItems.COUNT > 0) Then
        If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
            BtAjouter.Enabled = False
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                BtRetirer.Enabled = True
                Me.FrameParam.Enabled = True
                Me.TextTry.Text = lvDesti.SelectedItem.ListSubItems(1).Text
                Me.TextWait.Text = lvDesti.SelectedItem.ListSubItems(2).Text
            End If
        Else
            BtAjouter.Enabled = False
        End If
    End If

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

Private Sub lvSource_Click()
Dim bTrouve As Boolean

        'securite
        If (lvSource.ListItems.COUNT > 0) Then
            If (lvSource.SelectedItem <> CHAINE_VIDE) Then
                BtRetirer.Enabled = False
                Me.FrameParam.Enabled = False
                Me.TextTry.Text = ""
                Me.TextWait.Text = ""
                If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                    BtAjouter.Enabled = True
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
                
                'on recherche l'entite source de select.
                bTrouve = False
                For i = 0 To M_CptTableSource - 1
                    If (M_TableSource(i).szMnemo = lvSource.SelectedItem) And _
                        (M_TableSource(i).szEqMnemo = itmadd.SubItems(1)) Then
                        bTrouve = True
                        Exit For
                    End If
                Next i
                
                'si trouve dans la table mem
                If (bTrouve = True) Then
                    M_IDSource = M_TableSource(i).lID
                    M_TypeSource = M_TableSource(i).usType
                    M_szNomSource = lvSource.SelectedItem
                    MajListeDesti
                End If
            Else
                BtRetirer.Enabled = False
                Me.FrameParam.Enabled = False
                Me.TextTry.Text = ""
                Me.TextWait.Text = ""
            End If
            
        End If
    
    'si appel par les taches
    If G_ulTaskParamID <> 0 Then
        M_IDSource = G_ulTaskParamID
        M_TypeSource = DEVIO_TASK
        M_szNomSource = lvSource.SelectedItem
        
        MajListeDesti
    End If
    
End Sub

Sub MajListeSource()
Dim IndIDSource As Long
Dim bExiste As Boolean
Dim IDSource, lIDEq As Long
Dim szReq As String
Dim rs As Recordset
Dim IndIDDesti As Long

    'clear des entetes de colonnes
    lvSource.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'eqipement
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'type
    Set clmAdd = lvSource.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
    
    'Set the view property of the Listview control to Report view
    lvSource.View = lvwReport
    
    'clear des entetes de colonnes
    lvSource.ListItems.Clear

    If G_ulTaskParamID = 0 Then
        'recupere tous les ID Source de la Connection
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONNECTION)
        M_CptTableSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (M_CptTableSource > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            M_CptTableSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim M_TableSource(M_CptTableSource)
            IndIDDesti = 0
            For i = 0 To M_CptTableSource - 1
                bExiste = False
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_CONNECTION)
                If IsNull(VntTempo) Then
                    IDSource = 0
                Else
                    IDSource = CLng(VntTempo)
                End If
                'type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_CONNECTION)
                If IsNull(VntTempo) Then
                    usType = 0
                Else
                   usType = CInt(VntTempo)
                End If
                
                'si il n'existe pas deja dans la liste
                For Y = 0 To M_CptTableSource - 1
                    If (M_TableSource(Y).lID = IDSource) And _
                        (M_TableSource(Y).usType = usType) Then
                        bExiste = True
                        Exit For
                    End If
                Next Y
                'si pas existant
                If (bExiste = False) Then
                    M_TableSource(IndIDSource).lID = IDSource
                    M_TableSource(IndIDSource).usType = usType
                    
                    Call RechercheMnemo(IDSource, usType, M_TableSource(IndIDSource).szMnemo, lIDEq)
                
                    'si appartient a un eq
                    If (lIDEq > 0) Then
                        'rechercher le mnemo de l'eq
                        M_TableSource(IndIDSource).szEqMnemo = RenseigneNomEq(lIDEq)
                    Else
                        M_TableSource(IndIDSource).szEqMnemo = CHAINE_VIDE
                    End If
                
                    If (M_TableSource(IndIDSource).szMnemo <> CHAINE_VIDE) Then
                        szType = CHAINE_VIDE
                        'suivant le type
                        Select Case usType
                        Case DEVIO_DATA_LOGICAL
                            szType = VAR_LOG
                        Case DEVIO_DATA_ALARM
                            szType = VAR_ALARM
                        Case DEVIO_TASK
                            szType = VAR_TACHE
                        Case Else
                            szType = DONNEES
                        End Select
                        Set itmadd = lvSource.ListItems.Add(Text:=CStr(M_TableSource(IndIDSource).szMnemo))
                        itmadd.SubItems(2) = CStr(szType)
                        itmadd.SubItems(1) = CStr(M_TableSource(IndIDSource).szEqMnemo)
                    End If
                    IndIDSource = IndIDSource + 1
                            
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
        
    Else
        szReq = SELECTFROM & TABLE_TACHES & WHERE & COL_ID_TACHES & EQUAL & G_ulTaskParamID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            Set itmadd = lvSource.ListItems.Add(Text:=CStr(rs(COL_MNEMO_TACHES)))
            itmadd.SubItems(2) = VAR_TACHE
            itmadd.SubItems(1) = ""
            
            'mise a jour de la table Connection
            'On enregistre le nouveau si n'existe pas encore pour avoir l'ID
            szReq = SELECTFROM & TABLE_CONNECTION & WHERE & _
                    COL_IDSOURCE_CONNECTION & EQUAL & G_ulTaskParamID & ET & _
                    COL_TYPESOURCE_CONNECTION & EQUAL & DEVIO_TASK
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            
            If rsCount(rs) = 0 Then
                rs.AddNew
                rs(COL_IDSOURCE_CONNECTION) = G_ulTaskParamID
                rs(COL_TYPESOURCE_CONNECTION) = DEVIO_TASK
                rs(COL_MNEMOSOURCE_CONNECTION) = lvSource.ListItems.Item(1).Text
                rs(COL_IDDESTI_CONNECTION) = 0
                rs(COL_TYPEDESTI_CONNECTION) = 0
                rs(COL_MNEMODESTI_CONNECTION) = ""
                'Maj dans la table
                rs.Update
            End If
            
            Call lvSource_Click
        End If
        
    End If
    
End Sub

Sub MajListeDesti()
Dim bExiste As Boolean
Dim IDDesti, lIDEq As Long
Dim szMnemo As String
Dim iTry As Integer
Dim lInterval As Long
Dim IndIDDesti As Long

    'renseigne la liste source
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5724)))
    'type
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5725)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear

    'recupere tous les ID source de la table Connection = ID source
    Texte = "SELECT * FROM " & TABLE_CONNECTION _
            & " WHERE " & COL_IDSOURCE_CONNECTION & "=" & M_IDSource _
            & " AND " & COL_TYPESOURCE_CONNECTION & "=" & M_TypeSource
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptTableDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptTableDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptTableDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TableConnectDesti(M_CptTableDesti)
        IndIDDesti = 0
        For i = 0 To M_CptTableDesti - 1
            'id
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_CONNECTION)
            If IsNull(VntTempo) Then
                IDDesti = 0
            Else
                IDDesti = CLng(VntTempo)
            End If
        
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_CONNECTION)
            If IsNull(VntTempo) Then
                usType = 0
            Else
                usType = CInt(VntTempo)
            End If
            
            'tentative+interval
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TRY_CONNECTION)
            If IsNull(VntTempo) Then
                iTry = 0
            Else
                iTry = CInt(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INTERVAL_CONNECTION)
            If IsNull(VntTempo) Then
                lInterval = 0
            Else
                lInterval = CLng(VntTempo)
            End If
            
            bExiste = False
            'si il n'existe pas deja dans la liste
            For Y = 0 To M_CptTableDesti - 1
                If (M_TableConnectDesti(Y).sTableDesti.lID = IDDesti) And _
                    (M_TableConnectDesti(Y).sTableDesti.usType = usType) Then
                    bExiste = True
                    Exit For
                End If
            Next Y
            If (bExiste = False) Then
                M_TableConnectDesti(IndIDDesti).sTableDesti.lID = IDDesti
                M_TableConnectDesti(IndIDDesti).sTableDesti.usType = usType
                
                M_TableConnectDesti(IndIDDesti).iTry = iTry
                M_TableConnectDesti(IndIDDesti).lInterval = lInterval
                
                'Mnemo
                Call RechercheMnemo(IDDesti, usType, _
                                M_TableConnectDesti(IndIDDesti).sTableDesti.szMnemo, M_TableConnectDesti(IndIDDesti).sTableDesti.lIDEq)
                
                'si appartient a un eq
                If (M_TableConnectDesti(IndIDDesti).sTableDesti.lIDEq > 0) Then
                    M_TableConnectDesti(IndIDDesti).sTableDesti.szEqMnemo = RenseigneNomEq(M_TableConnectDesti(IndIDDesti).sTableDesti.lIDEq)
                Else
                    M_TableConnectDesti(IndIDDesti).sTableDesti.szEqMnemo = CHAINE_VIDE
                End If
                
                If (M_TableConnectDesti(IndIDDesti).sTableDesti.szMnemo <> CHAINE_VIDE) Then
                    szType = CHAINE_VIDE
                    'suivant le type
                    Select Case usType
                        Case DEVIO_CHANNEL_INTERFACE
                        szType = INTERFCANAL
                        Case DEVIO_CHANNEL
                        szType = CANAL
                        Case DEVIO_BOARD
                        szType = CARTES
                        Case DEVIO_EQUIPMENT_INTERFACE
                        szType = INTERFEQ
                        Case DEVIO_EQUIPMENT
                        szType = EQ
                        Case DEVIO_BLOC
                        szType = BLOC
                        Case DEVIO_DATA_HISTORICAL
                        szType = HISTO
                        Case DEVIO_DATA_FILE
                        szType = FICHIERS
                        Case DEVIO_DATA_DAY_TIME
                        szType = DATATION
                        Case DEVIO_DATA_LOGICAL
                        szType = VAR_LOG
                        Case DEVIO_DATA_ALARM
                        szType = VAR_ALARM
                        Case DEVIO_DATA_PHYSICAL
                        szType = VAR_PHYS
                        Case DEVIO_DATA_COUNTER
                        szType = VAR_COMPT
                        Case DEVIO_DATA_CHRONOMETER
                        szType = VAR_CHRONO
                        Case DEVIO_SCRIPT
                        szType = VAR_SCRIPT
                        Case DEVIO_TASK
                        szType = VAR_TACHE
                        Case DEVIO_GROUP
                        szType = UF
                        Case DEVIO_CONTEXT
                        szType = CONTEXTE
                        Case DEVIO_INTERPOLATION
                        szType = INTERPOLATION
                        Case Else
                        szType = DONNEES
                    End Select
                    Set itmadd = lvDesti.ListItems.Add(Text:=CStr(M_TableConnectDesti(IndIDDesti).sTableDesti.szMnemo))
                    itmadd.SubItems(2) = CStr(M_TableConnectDesti(IndIDDesti).lInterval)
                    itmadd.SubItems(1) = CStr(M_TableConnectDesti(IndIDDesti).iTry)
                End If
                IndIDDesti = IndIDDesti + 1
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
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

Private Sub lvSource_KeyUp(KeyCode As Integer, Shift As Integer)
Dim bTrouve As Boolean

    If (lvSource.ListItems.COUNT > 0) Then
        If (lvSource.SelectedItem <> CHAINE_VIDE) Then
            BtRetirer.Enabled = False
            Me.FrameParam.Enabled = False
            Me.TextTry.Text = ""
            Me.TextWait.Text = ""
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                BtAjouter.Enabled = True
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
            
            'on recherche l'entite source de select.
            bTrouve = False
            For i = 0 To M_CptTableSource - 1
                If (M_TableSource(i).szMnemo = lvSource.SelectedItem) And _
                    (M_TableSource(i).szEqMnemo = itmadd.SubItems(1)) Then
                    bTrouve = True
                    Exit For
                End If
            Next i
            
            'si trouve dans la table mem
            If (bTrouve = True) Then
                M_IDSource = M_TableSource(i).lID
                M_TypeSource = M_TableSource(i).usType
                M_szNomSource = lvSource.SelectedItem
                MajListeDesti
            End If
        Else
            BtRetirer.Enabled = False
            Me.FrameParam.Enabled = False
            Me.TextTry.Text = ""
            Me.TextWait.Text = ""
        End If
        
    End If

End Sub

Private Sub CleanTableConnection()
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long

    szReq = SELECTFROM & TABLE_CONNECTION & WHERE & _
            "(" & COL_IDSOURCE_CONNECTION & EQUAL & "0" & ET & _
            COL_TYPESOURCE_CONNECTION & EQUAL & "0" & ")" & OU & _
            "(" & COL_IDDESTI_CONNECTION & EQUAL & "0" & ET & _
            COL_TYPEDESTI_CONNECTION & EQUAL & "0" & ")"
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    
    If lCount > 0 Then
        For lIndex = 1 To lCount
            rs.Delete
            rs.MoveNext
        Next lIndex
    End If
    
End Sub

Private Sub TextTry_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTry, KeyAscii)
End Sub

Private Sub TextWait_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextWait, KeyAscii)
End Sub
