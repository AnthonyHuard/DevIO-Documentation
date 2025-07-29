VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmInhib 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Inhibition"
   ClientHeight    =   5145
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8670
   Icon            =   "FrmInhib.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5145
   ScaleWidth      =   8670
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5230"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton BtRetirer 
      Caption         =   "Retirer"
      Height          =   375
      Left            =   6840
      TabIndex        =   6
      Tag             =   "5124"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter"
      Height          =   375
      Left            =   5280
      TabIndex        =   5
      Tag             =   "5123"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtDelete 
      Caption         =   "delete"
      Height          =   375
      Left            =   1920
      TabIndex        =   3
      Tag             =   "5124"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtNouveau 
      Caption         =   "new"
      Height          =   375
      Left            =   360
      TabIndex        =   2
      Tag             =   "5123"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   3600
      TabIndex        =   4
      Tag             =   "5128"
      Top             =   4320
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvDesti 
      CausesValidation=   0   'False
      Height          =   3600
      Left            =   4560
      TabIndex        =   1
      Top             =   240
      Width           =   3885
      _ExtentX        =   6853
      _ExtentY        =   6350
      LabelEdit       =   1
      Sorted          =   -1  'True
      MultiSelect     =   -1  'True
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
      TabIndex        =   0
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
Attribute VB_Name = "FrmInhib"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_IDSource As Long
Dim M_IDEqSource As Long
Dim M_TypeSource As Integer
Dim M_szNomSource  As String
Dim M_TableSource() As TableSrcDesti
Dim M_CptTableSource As Long
Dim M_TableDesti() As TableSrcDesti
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
        G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TableDesti(i).lID
        G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TableDesti(i).usType
    Next i
    G_usModeListeEntite = MODE_LISTE_INHIBITION_DESTI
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
                Case CARTES
                    'recuperer l'id de la carte select
                    Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES _
                            & " WHERE " & COL_MNEMO_CARTES & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_BOARD
                    End If
                
                Case INTERFCANAL
                    'recuperer l'id de l'interf canal select
                    Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                            & " WHERE " & COL_MNEMO_INTERFCANAL & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CHANNEL_INTERFACE
                    End If
                Case CANAL
                    'recuperer l'id de l'interf canal select
                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                            & " WHERE " & COL_MNEMO_CANAL & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CHANNEL
                    End If
                Case INTERFEQ
                    'recuperer l'id de l'interf eq select
                    Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                            & " WHERE " & COL_MNEMO_INTERFEQ & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_EQUIPMENT_INTERFACE
                    End If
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
                Case BLOC
                    'recuperer l'id du bloc select
                    Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                            & " WHERE " & COL_MNEMO_BLOCS & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_BLOCS & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_BLOC
                    End If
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
                Case HISTO
                    'recuperer l'id de l'histo select
                    Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                            & " WHERE " & COL_MNEMO_HISTO & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_HISTO & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_HISTORICAL
                    End If
                Case FICHIERS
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
                        usType = DEVIO_DATA_FILE
                    End If
                Case DATATION
                    'recuperer l'id de la datation select
                    Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                            & " WHERE " & COL_MNEMO_DATATION & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_DATATION & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_DAY_TIME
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
                
                Case VAR_CHRONO
                    'recuperer l'id de la var chrono select.
                    Texte = "SELECT " & COL_ID_VARCHRONO & " FROM " & TABLE_VARCHRONO _
                            & " WHERE " & COL_MNEMO_VARCHRONO & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARCHRONO & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_CHRONOMETER
                    End If
                Case VAR_COMPT
                    'recuperer l'id de la var compteur select.
                    Texte = "SELECT " & COL_ID_VARCOMPTEUR & " FROM " & TABLE_VARCOMPTEUR _
                            & " WHERE " & COL_MNEMO_VARCOMPTEUR & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARCOMPTEUR & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_COUNTER
                    End If
                Case VAR_PHYS
                    'recuperer l'id de la var physique select.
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
                        usType = DEVIO_DATA_PHYSICAL
                    End If
                Case VAR_SCRIPT
                    'recuperer l'id de la var script select.
                    Texte = "SELECT " & COL_ID_SCRIPT & " FROM " & TABLE_SCRIPT _
                            & " WHERE " & COL_MNEMO_SCRIPT & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_SCRIPT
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
                'Case UF
                Case DllLoadResString(5566)
                    'recuperer l'id de la var uf select.
                    Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                            & " WHERE " & COL_MNEMO_UF & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_GROUP
                    End If
                Case CONTEXTE
                    'recuperer l'id de la var context select.
                    Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                            & " WHERE " & COL_MNEMO_CONTEXTE & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CONTEXT
                    End If
                    
                Case INTERPOLATION
                    'recuperer l'id de la var interpolation select.
                    Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                            & " WHERE " & COL_MNEMO_INTERPOLATION & " = '" & G_szDonneesSel & "'"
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
                Case ABAQUE
                    'recuperer l'id de la var abaque select.
                    Texte = "SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE _
                            & " WHERE " & COL_MNEMO_ABAQUE & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_ABAQUE
                    End If
                    
            End Select
    
        
            'ajoute le nouv enreg
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INHIBE)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_INHIBE) = M_IDSource
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_INHIBE) = M_TypeSource
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOSOURCE_INHIBE) = M_szNomSource
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_INHIBE) = usID
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_INHIBE) = usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_INHIBE) = G_szDonneesSel
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
            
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
    BtAjouter.Enabled = False
    'securite
    If (lvSource.ListItems.COUNT > 0) Then
        If (M_IDSource > 0) Then
            'detruire la donnees source
            Texte = "DELETE * FROM " & TABLE_INHIBE & " WHERE " _
                    & COL_IDSOURCE_INHIBE & "=" & M_IDSource _
                    & " AND " & COL_TYPESOURCE_INHIBE & "=" & M_TypeSource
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
    
    Call CleanTableInhibition
    Unload Me
    
End Sub

Private Sub BtNouveau_Click()
    
    BtRetirer.Enabled = False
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
    G_usModeListeEntite = MODE_LISTE_INHIBITION_SOURCE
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
    
        'mise a jour de la table Inhibition
        'On enregistre le nouveau
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INHIBE)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_INHIBE) = usID
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_INHIBE) = usType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOSOURCE_INHIBE) = G_szDonneesSel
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
                    
                    ' Modif CF 02/03/07 lvDesti.ListItems.Item(z).Text remplace lvDesti.SelectedItem
                    'If (M_TableDesti(i).szMnemo = lvDesti.SelectedItem) And
                    If (M_TableDesti(i).szMnemo = lvDesti.ListItems.Item(z).Text) And _
                        (M_TableDesti(i).szEqMnemo = itmadd.SubItems(1)) Then
                        bTrouve = True
                        Exit For
                    End If
                Next i
                
                'si trouve dans la table mem
                If (bTrouve = True) Then
                    'detruire la ligne dans la table inhibe
                    Texte = "DELETE * FROM " & TABLE_INHIBE & " WHERE " _
                            & COL_IDDESTI_INHIBE & "=" & M_TableDesti(i).lID & " AND " _
                            & COL_TYPEDESTI_INHIBE & "=" & M_TableDesti(i).usType & " AND " _
                            & COL_IDSOURCE_INHIBE & "=" & M_IDSource & " AND " _
                            & COL_TYPESOURCE_INHIBE & "=" & M_TypeSource
                    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                End If

            End If
        End If
    Next z
    If (bSupp = True) Then
        'Maj de la liste desti
        Call MajListeDesti
        Call IncrementeVersion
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
    
    BtAjouter.Enabled = False
    BtRetirer.Enabled = False
    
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
    End If
    
End Sub

Private Sub lvDesti_Click()
    'securite
    If (lvDesti.ListItems.COUNT > 0) Then
        If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
            BtAjouter.Enabled = False
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                BtRetirer.Enabled = True
            End If
        Else
            BtAjouter.Enabled = False
        End If
    End If

End Sub

Private Sub lvDesti_ItemClick(ByVal Item As MSComctlLib.ListItem)
    'securite
    If (lvDesti.ListItems.COUNT > 0) Then
        If (lvDesti.SelectedItem <> CHAINE_VIDE) Then
            BtAjouter.Enabled = False
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                BtRetirer.Enabled = True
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
        'recupere tous les ID Source de la inhibe
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INHIBE)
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
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_INHIBE)
                If IsNull(VntTempo) Then
                    IDSource = 0
                Else
                    IDSource = CLng(VntTempo)
                End If
                'type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_INHIBE)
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
            
            'mise a jour de la table Inhibition
            'On enregistre le nouveau si n'existe pas encore pour avoir l'ID
            szReq = SELECTFROM & TABLE_INHIBE & WHERE & _
                    COL_IDSOURCE_INHIBE & EQUAL & G_ulTaskParamID & ET & _
                    COL_TYPESOURCE_INHIBE & EQUAL & DEVIO_TASK
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            
            If rsCount(rs) = 0 Then
                rs.AddNew
                rs(COL_IDSOURCE_INHIBE) = G_ulTaskParamID
                rs(COL_TYPESOURCE_INHIBE) = DEVIO_TASK
                rs(COL_MNEMOSOURCE_INHIBE) = lvSource.ListItems.Item(1).Text
                rs(COL_IDDESTI_INHIBE) = 0
                rs(COL_TYPEDESTI_INHIBE) = 0
                rs(COL_MNEMODESTI_INHIBE) = ""
                'Maj dans la table
                rs.Update
            End If
            
            Call lvSource_Click
        End If
        
    End If

End Sub

Sub MajListeDesti()
Dim IDDesti, lIDEq As Long
Dim szMnemo As String
Dim IndIDDesti As Long
Dim bExiste As Boolean

    'renseigne la liste source
    'clear des entetes de colonnes
    lvDesti.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'type
    Set clmAdd = lvDesti.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
    
    'Set the view property of the Listview control to Report view
    lvDesti.View = lvwReport
    
    'clear des entetes de colonnes
    lvDesti.ListItems.Clear

    'recupere tous les ID source de la table inhibe = ID source
    Texte = "SELECT * FROM " & TABLE_INHIBE _
            & " WHERE " & COL_IDSOURCE_INHIBE & "=" & M_IDSource _
            & " AND " & COL_TYPESOURCE_INHIBE & "=" & M_TypeSource
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptTableDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptTableDesti > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptTableDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TableDesti(M_CptTableDesti)
        IndIDDesti = 0
        For i = 0 To M_CptTableDesti - 1
            'id
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_INHIBE)
            If IsNull(VntTempo) Then
                IDDesti = 0
            Else
                IDDesti = CLng(VntTempo)
            End If
        
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_INHIBE)
            If IsNull(VntTempo) Then
                usType = 0
            Else
                usType = CInt(VntTempo)
            End If
            
            bExiste = False
            'si il n'existe pas deja dans la liste
            For Y = 0 To M_CptTableDesti - 1
                If (M_TableDesti(Y).lID = IDDesti) And _
                    (M_TableDesti(Y).usType = usType) Then
                    bExiste = True
                    Exit For
                End If
            Next Y
            If (bExiste = False) Then
                M_TableDesti(IndIDDesti).lID = IDDesti
                M_TableDesti(IndIDDesti).usType = usType
            
                'Mnemo
                Call RechercheMnemo(IDDesti, usType, _
                                M_TableDesti(IndIDDesti).szMnemo, M_TableDesti(IndIDDesti).lIDEq)
                
                'si appartient a un eq
                If (M_TableDesti(IndIDDesti).lIDEq > 0) Then
                    M_TableDesti(IndIDDesti).szEqMnemo = RenseigneNomEq(M_TableDesti(IndIDDesti).lIDEq)
                Else
                    M_TableDesti(IndIDDesti).szEqMnemo = CHAINE_VIDE
                End If
                
                If (M_TableDesti(IndIDDesti).szMnemo <> CHAINE_VIDE) Then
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
                    Set itmadd = lvDesti.ListItems.Add(Text:=CStr(M_TableDesti(IndIDDesti).szMnemo))
                    itmadd.SubItems(2) = CStr(szType)
                    itmadd.SubItems(1) = CStr(M_TableDesti(IndIDDesti).szEqMnemo)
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
        End If
        
    End If

End Sub

Private Sub CleanTableInhibition()
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long

    szReq = SELECTFROM & TABLE_INHIBE & WHERE & _
            "(" & COL_IDSOURCE_INHIBE & EQUAL & "0" & ET & _
            COL_TYPESOURCE_INHIBE & EQUAL & "0" & ")" & OU & _
            "(" & COL_IDDESTI_INHIBE & EQUAL & "0" & ET & _
            COL_TYPEDESTI_INHIBE & EQUAL & "0" & ")"
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    
    If lCount > 0 Then
        For lIndex = 1 To lCount
            rs.Delete
            rs.MoveNext
        Next lIndex
    End If
    
End Sub


