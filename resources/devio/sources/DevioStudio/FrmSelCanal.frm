VERSION 5.00
Begin VB.Form FrmSelCanal 
   BorderStyle     =   4  'Fixed ToolWindow
   Caption         =   "Selection des cannaux"
   ClientHeight    =   4065
   ClientLeft      =   1050
   ClientTop       =   1620
   ClientWidth     =   10230
   Icon            =   "FrmSelCanal.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   Moveable        =   0   'False
   ScaleHeight     =   4065
   ScaleWidth      =   10230
   ShowInTaskbar   =   0   'False
   Tag             =   "5163"
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   7
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   18
      Top             =   2880
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   6
      Left            =   7695
      Style           =   2  'Dropdown List
      TabIndex        =   17
      Top             =   2520
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   5
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   16
      Top             =   2160
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   4
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   15
      Top             =   1800
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   3
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   14
      Top             =   1440
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   2
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   13
      Top             =   1080
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   1
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   12
      Top             =   720
      Width           =   2295
   End
   Begin VB.ComboBox ComboParamCanal 
      Height          =   315
      Index           =   0
      Left            =   7680
      Style           =   2  'Dropdown List
      TabIndex        =   11
      Top             =   360
      Width           =   2295
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   7
      Left            =   5400
      TabIndex        =   27
      Top             =   2880
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   6
      Left            =   5400
      TabIndex        =   26
      Top             =   2520
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   5
      Left            =   5400
      TabIndex        =   25
      Top             =   2160
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   4
      Left            =   5400
      TabIndex        =   24
      Top             =   1800
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   3
      Left            =   5400
      TabIndex        =   23
      Top             =   1440
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   2
      Left            =   5400
      TabIndex        =   22
      Top             =   1080
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   1
      Left            =   5400
      TabIndex        =   21
      Top             =   720
      Width           =   2175
   End
   Begin VB.TextBox ChCanal 
      Enabled         =   0   'False
      Height          =   285
      Index           =   0
      Left            =   5400
      TabIndex        =   20
      Top             =   360
      Width           =   2175
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 8"
      Height          =   255
      Index           =   7
      Left            =   4080
      TabIndex        =   8
      Tag             =   "5171"
      Top             =   2880
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 7"
      Height          =   255
      Index           =   6
      Left            =   4080
      TabIndex        =   7
      Tag             =   "5170"
      Top             =   2520
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 6"
      Height          =   255
      Index           =   5
      Left            =   4080
      TabIndex        =   6
      Tag             =   "5169"
      Top             =   2160
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 5"
      Height          =   255
      Index           =   4
      Left            =   4080
      TabIndex        =   5
      Tag             =   "5168"
      Top             =   1800
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 4"
      Height          =   255
      Index           =   3
      Left            =   4080
      TabIndex        =   4
      Tag             =   "5167"
      Top             =   1440
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 3"
      Height          =   255
      Index           =   2
      Left            =   4080
      TabIndex        =   3
      Tag             =   "5166"
      Top             =   1080
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 2"
      Height          =   255
      Index           =   1
      Left            =   4080
      TabIndex        =   2
      Tag             =   "5165"
      Top             =   720
      Width           =   1095
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Canal 1"
      Height          =   255
      Index           =   0
      Left            =   4095
      TabIndex        =   1
      Tag             =   "5164"
      Top             =   345
      Width           =   1095
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   8520
      TabIndex        =   19
      Tag             =   "5018"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.CommandButton BtRetirer 
      Caption         =   "<< Retirer"
      Height          =   375
      Left            =   2880
      TabIndex        =   10
      Tag             =   "5173"
      Top             =   1920
      Width           =   975
   End
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter >>"
      Height          =   375
      Left            =   2880
      TabIndex        =   9
      Tag             =   "5172"
      Top             =   1320
      Width           =   975
   End
   Begin VB.ListBox List1 
      Height          =   3570
      Left            =   255
      TabIndex        =   0
      Top             =   240
      Width           =   2415
   End
End
Attribute VB_Name = "FrmSelCanal"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_TabCanal() As TableCanal
Dim M_CptCanal As Long
Dim M_TabParam() As TableType
Dim M_CptParam As Long


Private Sub BtAjouter_Click()
Dim IDParamCanal As Long
Dim MnemoParamCanal As String
Dim i As Integer
Dim Y As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'si au moins un canal select dans la liste
    If List1.Text <> CHAINE_VIDE Then
        'cherche le choix de canal select (entre 1 et 8)
        For i = 0 To MAX_EQ_CANAUX - 1
            If (Option1(i).Value = True) Then
                ChCanal(i).Text = List1.Text
                'recuperer l'id du canal
                For Y = 0 To M_CptCanal - 1
                    If (List1.Text = M_TabCanal(Y).szMnemo) Then
                        M_TabCanal(Y).bSelect = True
                        G_TabCanaux(i).usIdType = M_TabCanal(Y).usID
                        Exit For
                    End If
                Next Y
                'recuperer le param canal par def du canal select
                Texte = "SELECT " & COL_IDPARAMCANAL_CANAL & " FROM " & TABLE_CANAL _
                        & " WHERE " & COL_MNEMO_CANAL & " = '" & ChCanal(i).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL)
                    If IsNull(VntTempo) Then
                        IDParamCanal = 0
                    Else
                        IDParamCanal = CLng(VntTempo)
                    End If
                End If
                Texte = "SELECT " & COL_MNEMO_PARAMCANAL & " FROM " & TABLE_PARAMCANAL _
                        & " WHERE " & COL_ID_PARAMCANAL & " = " & IDParamCanal
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
                    If IsNull(VntTempo) Then
                        MnemoParamCanal = CHAINE_VIDE
                    Else
                        MnemoParamCanal = CStr(VntTempo)
                    End If
                End If
                
                ComboParamCanal(i).Text = MnemoParamCanal
                
                ComboParamCanal(i).Enabled = True
                G_TabParamCanaux(i).usIdType = IDParamCanal
                
                BtAjouter.Enabled = False
                BtRetirer.Enabled = True
                'met a jour la liste
                Call MajListeCanal
                Exit For
            End If
        Next i
    End If
End Sub

Private Sub BtFermer_Click()
    Unload Me
End Sub


Private Sub BtRetirer_Click()
Dim i As Integer
Dim Y As Integer

    'cherche le choix de canal select (entre 1 et 8)
    For i = 0 To MAX_EQ_CANAUX - 1
        If (Option1(i).Value = True) Then
            For Y = 0 To M_CptCanal - 1
                If (ChCanal(i).Text = M_TabCanal(Y).szMnemo) Then
                    M_TabCanal(Y).bSelect = False
                    G_TabCanaux(i).usIdType = 0
                    G_TabParamCanaux(i).usIdType = 0
                    Exit For
                End If
            Next Y
            ChCanal(i).Text = CHAINE_VIDE
            ComboParamCanal(i).Enabled = False
            BtAjouter.Enabled = True
            BtRetirer.Enabled = False
            'met a jour la liste
            Call MajListeCanal
            Exit For
        End If
    Next i
End Sub



Private Sub ComboParamCanal_Click(Index As Integer)
Dim i As Integer

    If (ComboParamCanal(Index).Text <> CHAINE_VIDE) Then
        'recherche l'id du param canal select.
        For i = 1 To M_CptParam
            If (M_TabParam(i).szType = ComboParamCanal(Index).Text) Then
                Exit For
            End If
        Next i
        G_TabParamCanaux(Index).usIdType = M_TabParam(i).usIdType
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
           Unload Me
    End If
End Sub

Private Sub Form_Load()
Dim IDCarte As Long
Dim bSelect As Boolean
Dim IndChCanal As Integer
Dim i As Integer
Dim VntTempo As Variant
Dim Y As Integer
Dim Texte As String
Dim cpt As Integer

    DllLoadResStrings Me
    BtAjouter.Enabled = False
    BtRetirer.Enabled = False
    
    'recherche tous les param canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    M_CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptParam > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabParam(M_CptParam)
    End If
    For i = 1 To M_CptParam
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
        If IsNull(VntTempo) Then
            M_TabParam(i).usIdType = 0
        Else
            M_TabParam(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
        If IsNull(VntTempo) Then
            M_TabParam(i).szType = CHAINE_VIDE
        Else
            M_TabParam(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'charger tous les combo param canal
    For i = 0 To MAX_EQ_CANAUX - 1
        For Y = 1 To M_CptParam
            ComboParamCanal(i).AddItem M_TabParam(Y).szType
        Next Y
    Next i
    For i = 0 To MAX_EQ_CANAUX - 1
        ComboParamCanal(i).Enabled = False
    Next i

    'renseigne la liste 1 des canaux
    '================================================================
    'rechercher les canaux situés sur la meme carte que l'interf eq select.
    '================================================================
    IndChCanal = 0
    IDCarte = 0
    'rechercher l'id de la carte utilise pour cette interf eq
    Texte = "SELECT " & COL_IDCARTES_INTERFEQ & " FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_MNEMO_INTERFEQ & " = '" & G_szInterfEq & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTES_INTERFEQ)
        If IsNull(VntTempo) Then
            IDCarte = 0
        Else
            IDCarte = CLng(VntTempo)
        End If
    End If
    
    'suivant l'id carte on recherche les canaux qui utilise cette carte
    Texte = "SELECT  *  FROM " & TABLE_CANAL _
            & " WHERE " & COL_IDCARTE_CANAL & " = " & IDCarte & " OR " & _
            COL_ID_CANAL & "=1"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptCanal > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabCanal(M_CptCanal)
    End If
    For i = 0 To M_CptCanal - 1
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
        If IsNull(VntTempo) Then
            M_TabCanal(i).usID = 0
        Else
            M_TabCanal(i).usID = CLng(VntTempo)
        End If
        M_TabCanal(i).bSelect = False
        For Y = 0 To MAX_EQ_CANAUX
            If (G_TabCanaux(Y).usIdType = M_TabCanal(i).usID) Then
                M_TabCanal(i).bSelect = True
                IndChCanal = Y
            End If
        Next Y
        
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
        If IsNull(VntTempo) Then
            M_TabCanal(i).szMnemo = CHAINE_VIDE
        Else
            M_TabCanal(i).szMnemo = CStr(VntTempo)
            'si pas select
            If (M_TabCanal(i).bSelect = False) Then
                List1.AddItem CStr(VntTempo)
            End If
        End If
        If (M_TabCanal(i).bSelect = True) Then
            ChCanal(IndChCanal).Text = M_TabCanal(i).szMnemo
            'retrouver le param canal
            For Y = 1 To M_CptParam
                If (G_TabParamCanaux(IndChCanal).usIdType = M_TabParam(Y).usIdType) Then
                    ComboParamCanal(IndChCanal).Text = M_TabParam(Y).szType
                    Exit For
                End If
            Next Y
            'IndChCanal = IndChCanal + 1
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i

End Sub
Sub MajListeCanal()
Dim i As Integer

    List1.Clear
    For i = 0 To M_CptCanal - 1
        If (M_TabCanal(i).bSelect = False) Then
            List1.AddItem M_TabCanal(i).szMnemo
        End If
    Next i
End Sub


Private Sub Option1_Click(Index As Integer)
Dim i As Integer

    If (Option1(Index).Value = True) Then
        If (ChCanal(Index).Text = CHAINE_VIDE) Then
            BtAjouter.Enabled = True
            BtRetirer.Enabled = False
        Else
            BtAjouter.Enabled = False
            BtRetirer.Enabled = True
        End If
        
        For i = 0 To MAX_EQ_CANAUX - 1
            ComboParamCanal(i).Enabled = False
        Next i
        
        If (ChCanal(Index).Text <> CHAINE_VIDE) Then
            ComboParamCanal(Index).Enabled = True
        End If
    End If
End Sub
