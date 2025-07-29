VERSION 5.00
Begin VB.Form FrmSelInterfEq 
   BorderStyle     =   4  'Fixed ToolWindow
   Caption         =   "Selection des interf d'échanges"
   ClientHeight    =   4050
   ClientLeft      =   1050
   ClientTop       =   1620
   ClientWidth     =   11070
   Icon            =   "FrmSeInterfEq.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   Moveable        =   0   'False
   ScaleHeight     =   4050
   ScaleWidth      =   11070
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5441"
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   7
      Left            =   8685
      TabIndex        =   27
      Top             =   2835
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   6
      Left            =   8685
      TabIndex        =   26
      Top             =   2475
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   5
      Left            =   8685
      TabIndex        =   25
      Top             =   2115
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   4
      Left            =   8685
      TabIndex        =   24
      Top             =   1755
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   3
      Left            =   8685
      TabIndex        =   23
      Top             =   1395
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   2
      Left            =   8685
      TabIndex        =   22
      Top             =   1035
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   1
      Left            =   8685
      TabIndex        =   21
      Top             =   675
      Width           =   2175
   End
   Begin VB.TextBox chParam 
      Height          =   285
      Index           =   0
      Left            =   8685
      TabIndex        =   20
      Top             =   315
      Width           =   2175
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 1"
      Height          =   255
      Index           =   0
      Left            =   4080
      TabIndex        =   19
      Tag             =   "5446"
      Top             =   300
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 2"
      Height          =   255
      Index           =   1
      Left            =   4080
      TabIndex        =   18
      Tag             =   "5447"
      Top             =   675
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 3"
      Height          =   255
      Index           =   2
      Left            =   4080
      TabIndex        =   17
      Tag             =   "5448"
      Top             =   1035
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 4"
      Height          =   255
      Index           =   3
      Left            =   4080
      TabIndex        =   16
      Tag             =   "5449"
      Top             =   1395
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 5"
      Height          =   255
      Index           =   4
      Left            =   4080
      TabIndex        =   15
      Tag             =   "5450"
      Top             =   1755
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 6"
      Height          =   255
      Index           =   5
      Left            =   4080
      TabIndex        =   14
      Tag             =   "5451"
      Top             =   2115
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 7"
      Height          =   255
      Index           =   6
      Left            =   4080
      TabIndex        =   13
      Tag             =   "5452"
      Top             =   2475
      Width           =   2115
   End
   Begin VB.OptionButton Option1 
      Caption         =   "Interface d'échange 8"
      Height          =   255
      Index           =   7
      Left            =   4080
      TabIndex        =   12
      Tag             =   "5453"
      Top             =   2835
      Width           =   2115
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   0
      Left            =   6450
      TabIndex        =   11
      Top             =   315
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   1
      Left            =   6450
      TabIndex        =   10
      Top             =   675
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   2
      Left            =   6450
      TabIndex        =   9
      Top             =   1035
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   3
      Left            =   6450
      TabIndex        =   8
      Top             =   1395
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   4
      Left            =   6450
      TabIndex        =   7
      Top             =   1755
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   5
      Left            =   6450
      TabIndex        =   6
      Top             =   2115
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   6
      Left            =   6450
      TabIndex        =   5
      Top             =   2475
      Width           =   2175
   End
   Begin VB.TextBox ChIE 
      Enabled         =   0   'False
      Height          =   285
      Index           =   7
      Left            =   6450
      TabIndex        =   4
      Top             =   2835
      Width           =   2175
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   9405
      TabIndex        =   3
      Tag             =   "5018"
      Top             =   3420
      Width           =   1455
   End
   Begin VB.CommandButton BtRetirer 
      Caption         =   "<< Retirer"
      Height          =   375
      Left            =   2865
      TabIndex        =   2
      Tag             =   "5173"
      Top             =   1650
      Width           =   975
   End
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter >>"
      Height          =   375
      Left            =   2865
      TabIndex        =   1
      Tag             =   "5172"
      Top             =   1125
      Width           =   975
   End
   Begin VB.ListBox List1 
      Height          =   3375
      Left            =   255
      TabIndex        =   0
      Top             =   270
      Width           =   2415
   End
End
Attribute VB_Name = "FrmSelInterfEq"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAjouter_Click()
Dim Texte As String
Dim IDInterEq As Long
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim msg, titre, reponse, style


    'si au moins un canal select dans la liste
    If List1.Text <> CHAINE_VIDE Then
        'cherche le choix de IE selecte (entre 1 et 8)
        For i = 0 To MAX_INTERFEQ - 1
            If (Option1(i).Value = True) Then
                ChIE(i).Text = List1.Text
                
                'recupere l'id par rapport au mnemo
                Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                        & " WHERE " & COL_MNEMO_INTERFEQ & " = '" & List1.Text & "'"
                
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                    If IsNull(VntTempo) Then
                        IDInterEq = 0
                    Else
                        IDInterEq = CLng(VntTempo)
                    End If
                End If
                
                G_TabProjets(G_IndProjetSelect).TabInterfEq(i).usIdType = IDInterEq
                G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szType = List1.Text
                
                BtAjouter.Enabled = False
                BtRetirer.Enabled = True
                
                Call MajListeInterfEqExist
            End If
        Next i
    End If
End Sub

Private Sub BtFermer_Click()
Dim i As Integer
    'cherche le choix de l'ie selecte (entre 1 et 8)
    For i = 0 To MAX_INTERFEQ - 1
        If (G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szType <> CHAINE_VIDE) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szParam = ChParam(i).Text
        End If
    Next i

    Unload Me
End Sub


Private Sub BtRetirer_Click()
Dim i As Integer
    'cherche le choix de l'ie selecte (entre 1 et 8)
    For i = 0 To MAX_INTERFEQ - 1
        If (Option1(i).Value = True) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(i).usIdType = 0
            G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szType = CHAINE_VIDE
            ChIE(i).Text = CHAINE_VIDE
            BtAjouter.Enabled = True
            BtRetirer.Enabled = False
            BtAjouter.Enabled = True
            BtRetirer.Enabled = False
            Call MajListeInterfEqExist
            Exit For
        End If
    Next i

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
           Unload Me
    End If
End Sub

Private Sub Form_Load()
Dim i
    DllLoadResStrings Me
    BtAjouter.Enabled = False
    BtRetirer.Enabled = False
    'init de la lng des champs param
    For i = 0 To 7
        ChParam(i).MaxLength = MAX_CAR_PARAM
    Next i
    'maj de la liste des interf eq existantes (list1)
    Call MajListeInterfEqExist
    
    'maj de la liste des interf eq configurees (list2)
    Call MajListeInterfEqConf
End Sub
Sub MajListeInterfEqExist()
Dim CptInterfEq, lIdType As Long
Dim bUtilise As Boolean
Dim szMnemo  As String
Dim i, Y As Integer
Dim VntTempo As Variant

    List1.Clear
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    CptInterfEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptInterfEq > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptInterfEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
    End If
    For i = 1 To CptInterfEq
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
        If IsNull(VntTempo) Then
            lIdType = 0
        Else
            lIdType = CLng(VntTempo)
        End If
        
        'si ce n'est pas l'interf eq null
        If (lIdType > 1) Then
            bUtilise = False
            'si cette interf eq n'est pas deja utilisee
            For Y = 0 To MAX_INTERFEQ - 1
                If (lIdType = G_TabProjets(G_IndProjetSelect).TabInterfEq(Y).usIdType) Then
                    bUtilise = True
                    Exit For
                End If
            Next Y

            'si pas utilise on l'ajoute dans la liste existante
            If (bUtilise = False) Then
                'recupere le mnemo
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
                If IsNull(VntTempo) Then
                    szMnemo = CHAINE_VIDE
                Else
                    szMnemo = CStr(VntTempo)
                End If
            
                List1.AddItem (szMnemo)
            End If
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
End Sub

Sub MajListeInterfEqConf()
Dim i As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    For i = 0 To MAX_INTERFEQ - 1
        'clear du champs IE
        ChIE(i).Text = CHAINE_VIDE
        ChParam(i).Text = CHAINE_VIDE

        If (G_TabProjets(G_IndProjetSelect).TabInterfEq(i).usIdType > 1) Then
            'recupere le mnemo par rapport a l'id
            Texte = "SELECT " & COL_MNEMO_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                    & " WHERE " & COL_ID_INTERFEQ & " = " & _
                    G_TabProjets(G_IndProjetSelect).TabInterfEq(i).usIdType
            
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szType = CHAINE_VIDE
                Else
                    G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szType = CStr(VntTempo)
                End If
            End If
        
            ChIE(i).Text = G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szType
            ChParam(i).Text = G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szParam
        End If
    Next i
End Sub

Private Sub Option1_Click(Index As Integer)
    If (Option1(Index).Value = True) Then
        If (ChIE(Index).Text = CHAINE_VIDE) Then
            BtAjouter.Enabled = True
            BtRetirer.Enabled = False
        Else
            BtAjouter.Enabled = False
            BtRetirer.Enabled = True
        End If
    End If
End Sub
