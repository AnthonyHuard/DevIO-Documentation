VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "mscomctl.ocx"
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "RICHTX32.OCX"
Begin VB.Form frmMultiImport 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Multi-Import"
   ClientHeight    =   5115
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8370
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5115
   ScaleWidth      =   8370
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5692"
   Begin VB.CommandButton Bt_Stop 
      Caption         =   "Annuler"
      Enabled         =   0   'False
      Height          =   375
      Left            =   3600
      TabIndex        =   8
      Tag             =   "1060"
      Top             =   4560
      Visible         =   0   'False
      Width           =   1335
   End
   Begin RichTextLib.RichTextBox RichTextBox1 
      Height          =   2535
      Left            =   240
      TabIndex        =   7
      Top             =   1080
      Width           =   7815
      _ExtentX        =   13785
      _ExtentY        =   4471
      _Version        =   393217
      ReadOnly        =   -1  'True
      ScrollBars      =   2
      TextRTF         =   $"frmMultiImport.frx":0000
   End
   Begin MSComctlLib.ProgressBar ProgressBar1 
      Height          =   375
      Left            =   240
      TabIndex        =   5
      Top             =   3840
      Visible         =   0   'False
      Width           =   7815
      _ExtentX        =   13785
      _ExtentY        =   661
      _Version        =   393216
      Appearance      =   1
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "annuler"
      Height          =   375
      Left            =   6600
      TabIndex        =   4
      Tag             =   "5018"
      Top             =   4560
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "importer"
      Height          =   375
      Left            =   5040
      TabIndex        =   3
      Tag             =   "5210"
      Top             =   4560
      Width           =   1455
   End
   Begin VB.CommandButton BTCheminSource 
      Caption         =   "..."
      Height          =   255
      Left            =   7215
      TabIndex        =   1
      Top             =   480
      Width           =   855
   End
   Begin VB.TextBox chRepModele 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      Locked          =   -1  'True
      TabIndex        =   0
      Top             =   480
      Width           =   4815
   End
   Begin MSComDlg.CommonDialog dlgCommonDialog 
      Left            =   1680
      Top             =   120
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.Label Labelimport 
      Height          =   255
      Left            =   240
      TabIndex        =   6
      Top             =   4560
      Visible         =   0   'False
      Width           =   3015
   End
   Begin VB.Label labelFileMultiImport 
      Caption         =   "Fichier Multi-Import"
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "5693"
      Top             =   480
      Width           =   1455
   End
End
Attribute VB_Name = "frmMultiImport"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False

Private Type S_IMPORT_CHANNEL_BY_EQ
    szNomCanal As String
    szIDParamCanal As String
    szConnection As String
End Type

Private Type S_IMPORT_ELT
    szNomIE As String
    szModelFile As String
    szNomEq As String
    szEqdescip As String
    szEqAddress As String
    szEqParam As String
    iNumChannelUse  As Integer
    sChannelSelect(MAX_CHANNEL - 1) As S_IMPORT_CHANNEL_BY_EQ
    
End Type

Private Const STRING_SEPAR = "----------------------------------------------------------------------"

Dim pImportEq() As S_IMPORT_ELT

Dim M_B_Stop As Boolean
Dim M_CptInterf  As Long
Dim M_TabInterf() As TableType
Dim bXl As Boolean

Private Function RechercheIdtypeByMnemo(ByRef usID As Long, ByVal szDonneesSel As String, _
                                        ByVal lIDEq As Long)
Dim bRetour As Boolean
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim CptEltDico As Long
Dim rstTmp As Recordset

    'on recherche dans la table dico pour retrouver id de l'entité
    'entité est  le mnémo + son IdEq
    
    'format la requete SQL
    Texte = "SELECT * FROM " & TABLE_DICO _
            & " WHERE " & COL_MNEMO_DICO & " = '" & szDonneesSel & "'" _
            & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            
    bRetour = False
    
    Set rstTmp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptEltDico = rstTmp.RecordCount
    If (CptEltDico > 0) Then
        rstTmp.MoveFirst
        VntTempo = rstTmp(COL_NUMTYPEINTERNE_DICO)
        If IsNull(VntTempo) Then
            usID = 0
        Else
            usID = CLng(VntTempo)
        End If
        bRetour = True
    End If

RechercheIdtypeByMnemo = bRetour

End Function

Private Sub Bt_Stop_Click()
    M_B_Stop = True
End Sub

Private Sub BtAnnuler_Click()
    Labelimport.Visible = False
    ProgressBar1.Visible = False
    Unload Me
End Sub

Private Sub BTCheminSource_Click()
Dim sFile As String

    RichTextBox1.Text = ""
    Labelimport.Visible = False
    ProgressBar1.Visible = False
    With dlgCommonDialog
        .DialogTitle = DllLoadResString(CLng(5694))
        .CancelError = False
        'À faire : Définir les indicateurs et les attributs du contrôle des dialogues communs
        .Filter = "Projet DevioStudio (*" & EXT_XLS & ")|*" & EXT_XLS & ""
        .ShowOpen
        If Len(.FileName) = 0 Then
            Exit Sub
        End If
        sFile = .FileName
    End With
    chRepModele.Text = sFile
    
End Sub

Private Sub BtValider_Click()
Dim appExcel As Excel.Application 'Application Excel
Dim wbExcel As Excel.Workbook 'Classeur Excel
Dim wsExcel As Excel.Worksheet 'Feuille Excel
Dim msg, titre, reponse, style
Dim i As Integer
Dim a As Integer
Dim iInport As Integer
Dim Y As Integer
Dim CptLigne  As Long
Dim IDInterfEq As Long

    BtValider.Enabled = False
    BtAnnuler.Enabled = False
    BTCheminSource.Enabled = False
    M_B_Stop = False
    Bt_Stop.Visible = True
    

    RichTextBox1.Text = ""
    Labelimport.Visible = False
    ProgressBar1.Visible = False
    CptLigne = 0
    If chRepModele.Text <> "" Then

        RichTextBox1.Text = DllLoadResString(CLng(5698)) & Chr(13) & Chr(10)
   
        On Error GoTo errorExcel:
        'Ouverture de l'application
        Set appExcel = CreateObject("Excel.Application")
        'Ouverture d'un fichier Excel
        Set wbExcel = appExcel.Workbooks.Open(chRepModele.Text)
        'selection de la première feuille
        Set wsExcel = wbExcel.Worksheets(1)
        On Error GoTo 0
     
        i = 2
        
        While wsExcel.Cells(i, 1) <> ""
        CptLigne = CptLigne + 1 'nombre d'importation
        i = i + 1 'incrementation de i
        Wend
            
    Else
        'message d'erreur rep modele non renseigne.
        msg = DllLoadResString(CLng(5695))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        chRepModele.SetFocus
        GoTo fin:
    End If
    
    If CptLigne = 0 Then
        'message d'erreur rep modele non renseigne.
        'msg = DllLoadResString(CLng(5697))
        'titre = DllLoadResString(CLng(5001))
        'style = vbOKOnly + vbCritical
        'reponse = MsgBox(msg, style, titre)
        RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5697)) & Chr(13) & Chr(10)
        chRepModele.SetFocus
    Else
       
        RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5699)) & Chr(13) & Chr(10)
        'on peut dimentionner le pImportEq
        ReDim pImportEq(CptLigne - 1)
        'on enregistre chaque cellule de chaqueligne dans un element
        For i = 1 To CptLigne
           'parametres obligatoire pour l'importation
           pImportEq(i - 1).szNomIE = wsExcel.Cells(i + 1, 1) 'nom IE
           pImportEq(i - 1).szModelFile = wsExcel.Cells(i + 1, 2) 'model
           pImportEq(i - 1).szNomEq = wsExcel.Cells(i + 1, 3) 'nom eq
           'parametres nom obligatoire à sauvagarder dans chaque equipement importer
           pImportEq(i - 1).szEqdescip = wsExcel.Cells(i + 1, 4) 'description
           pImportEq(i - 1).szEqAddress = wsExcel.Cells(i + 1, 5) 'adresse
           'pImportEq(i - 1).szEqParam = wsExcel.Cells(i + 1, 6)   'param
           pImportEq(i - 1).iNumChannelUse = 0
           For Y = 0 To (MAX_CHANNEL - 1)
            If wsExcel.Cells(i + 1, 6 + (Y * 3)) <> "" Then
                pImportEq(i - 1).iNumChannelUse = pImportEq(i - 1).iNumChannelUse + 1
                pImportEq(i - 1).sChannelSelect(Y).szNomCanal = wsExcel.Cells(i + 1, 6 + (Y * 3))  'nom canal
                pImportEq(i - 1).sChannelSelect(Y).szIDParamCanal = wsExcel.Cells(i + 1, 7 + (Y * 3)) 'param
                pImportEq(i - 1).sChannelSelect(Y).szConnection = wsExcel.Cells(i + 1, 8 + (Y * 3)) 'cnx
            Else
                Exit For
            End If
           Next Y
        Next i
        
        ProgressBar1.Min = 0
        ProgressBar1.Max = CptLigne
        ProgressBar1.Value = 0
        ProgressBar1.Visible = True
        RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5701)) & Chr(13) & Chr(10)
        'commencer l'import
        Labelimport.Visible = True
        Labelimport.Caption = DllLoadResString(5702) & CStr(0) & "/" & CStr(CptLigne)
        iInport = 0
        
        Bt_Stop.Enabled = True
        
        For i = 0 To (CptLigne - 1)
            If (M_B_Stop = False) Then
            
               RichTextBox1.Text = RichTextBox1.Text & STRING_SEPAR & Chr(13) & Chr(10)
               RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5702)) & CStr(i + 1) & Chr(13) & Chr(10)
               If ((pImportEq(i).szNomIE <> CHAINE_VIDE) And (pImportEq(i).szNomEq <> CHAINE_VIDE) And (pImportEq(i).szModelFile <> CHAINE_VIDE)) Then
                   If (VerifMnemoUniqueBD(pImportEq(i).szNomIE, M_usID, ID_ENTITE_INTERFEQ) = 0) Then
                       'recupere l'id de l'interf eq select.
                       For a = 1 To M_CptInterf
                           If (M_TabInterf(a).szType = pImportEq(i).szNomIE) Then
                               IDInterfEq = M_TabInterf(a).usIdType
                           End If
                       Next a
                       If (VerifNombreEq(IDInterfEq)) Then
                           If (VerifMnemoUniqueBD(pImportEq(i).szNomEq, M_usID, ID_ENTITE_EQ)) Then
                               'Labelimport.Caption = DllLoadResString(5702) & CStr(i + 1) & "/" & CStr(CptLigne)
                               If (ImportationMULTIModele(i)) Then
                                   
                                   iInport = iInport + 1
                                   Labelimport.Caption = DllLoadResString(5702) & CStr(iInport) & "/" & CStr(CptLigne)
                                   'Import OK
                                   RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5709)) & pImportEq(i).szNomEq & Chr(13) & Chr(10)
                               Else
                                   'error importation
                                   RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5710)) & pImportEq(i).szNomEq & Chr(13) & Chr(10)
                               End If
                               
                           Else
                               'error equipement existant
                               RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5707)) & pImportEq(i).szNomEq & Chr(13) & Chr(10)
                           End If
                       Else
                           'error max equipement atteint
                            RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5509)) & Chr(13) & Chr(10)
                       End If
                   Else
                       'error IE non trouvée
                       RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5706)) & Chr(13) & Chr(10)
                   End If
    
               Else
                   If (pImportEq(i).szNomIE <> CHAINE_VIDE) Then
                       RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5703)) & Chr(13) & Chr(10)
                   End If
                   If (pImportEq(i).szNomEq <> CHAINE_VIDE) Then
                       RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5704)) & Chr(13) & Chr(10)
                   End If
                   If (pImportEq(i).szModelFile <> CHAINE_VIDE) Then
                       RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5705)) & Chr(13) & Chr(10)
                   End If
                   
               End If
               ProgressBar1.Value = i + 1
            Else
                RichTextBox1.Text = RichTextBox1.Text & STRING_SEPAR & Chr(13) & Chr(10)
                RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(5714) & Chr(13) & Chr(10)
                Exit For
            End If
           
        Next i
        RichTextBox1.Text = RichTextBox1.Text & STRING_SEPAR & Chr(13) & Chr(10)
        RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(5702) & CStr(iInport) & "/" & CStr(CptLigne) & Chr(13) & Chr(10)
        RichTextBox1.SelStart = Len(RichTextBox1.Text)
        
        
    End If
    
    'Fermeture de l'application Excel
    wbExcel.Close
    'Fermeture du classeur Excel
    appExcel.Quit
GoTo fin:
errorExcel:
    'message d'erreur rep modele non renseigne.
    'msg = DllLoadResString(CLng(5696))
    'titre = DllLoadResString(CLng(5001))
    'style = vbOKOnly + vbCritical
    'reponse = MsgBox(msg, style, titre)
    RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5696)) & Chr(13) & Chr(10)
    RichTextBox1.SelStart = Len(RichTextBox1.Text)
    chRepModele.SetFocus
fin:

'Désallocation mémoire
Set wsExcel = Nothing
Set wbExcel = Nothing
Set appExcel = Nothing

BtValider.Enabled = True
BtAnnuler.Enabled = True
BTCheminSource.Enabled = True
Bt_Stop.Enabled = False
Bt_Stop.Visible = False

    
End Sub

Private Sub Form_Load()


    Me.chRepModele.MaxLength = MAX_CAR_PATH
    DllLoadResStrings Me
    RichTextBox1.Text = ""
   
    
    
    
     'Charger la combo interface eq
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
End Sub
Function ImportationMULTIModele(ByVal iNumline As Integer)

Dim bRetour As Boolean
bRetour = True
Dim dbsTemp As Database
Dim TabIDBloc() As TableImportIDBloc
Dim ChMnemoTmp As String
Dim usIdType As Integer
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim lIDEq As Long
Dim lIDNewBloc As Long
Dim rstTmpSnmp As Recordset
Dim rstTmp As Recordset
Dim rstTmp2 As Recordset
Dim IDInterfEq As Long
Dim szMnemoLong As String
Dim chEquation As String
Dim chEquationI As String
Dim chEquationO As String
Dim chEquationModifiee As String
Dim chStartEquation As String
Dim chStartEquationModifiee As String
Dim chStopEquation As String
Dim chStopEquationModifiee As String
Dim chNomEqOri As String
Dim chNomFichier As String
Dim lngAretirer As Integer
Dim szNomModele As String
Dim iIndex As Integer
Dim InfoDico As INFO_DICO
Dim IDBloc As Long
Dim tabInfoDico() As INFO_DICO
Dim ChImport As String

Dim ChNomIE As String
Dim ChRepMod As String
Dim ChNomEq As String
Dim chDesc As String
Dim ChAdresse As String
Dim ChParam As String
Dim usIdTypeByMnemo As Long

    ChNomIE = pImportEq(iNumline).szNomIE
    ChRepMod = pImportEq(iNumline).szModelFile
    ChNomEq = pImportEq(iNumline).szNomEq
    chDesc = pImportEq(iNumline).szEqdescip
    ChAdresse = pImportEq(iNumline).szEqAddress
    'ChParam = pImportEq(iNumline).szEqParam
    
    ChImport = ""
    'retirer l'ext MOD pour mettre l'ext MDB
    bTrouve = False
    chTmp2 = ChRepMod
    usLng = Len(chTmp2)
    usInd = usLng
    While (usInd > 0) And (bTrouve = False)
        c = Mid(chTmp2, usInd, 1)
        If (c = CH_POINT) Then
            bTrouve = True
        End If
        usInd = usInd - 1
    Wend
    chTmp2 = Mid(ChRepMod, 1, usInd)
    
    FicBaseModele = chTmp2 + EXT_MDB

    On Error GoTo ErreurOuvBD
    'ouverture de la table modele
    'Set dbsTemp = OpenDatabase(FicBaseModele)
    'permet d'ouvrir la base meme si elle est en lecture seule (copie depuis un CD)
    Set dbsTemp = OpenDatabase(FicBaseModele, True, True)
    On Error GoTo 0

    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    'recupere l'id de l'interf eq select.
    For i = 1 To M_CptInterf
        If (M_TabInterf(i).szType = ChNomIE) Then
            IDInterfEq = M_TabInterf(i).usIdType
        End If
    Next i
    
    'ChMnemoTmp = ChImport + ChNomEq

    'recupere les infos de l'eq a importer
    Set rstTmp = dbsTemp.OpenRecordset(TABLE_EQ)
    CptEq = rstTmp.RecordCount
    IDEq = 0
    If (CptEq > 0) Then
        rstTmp.MoveLast
        VntTempo = rstTmp(COL_OPC_EQ)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_DDE_EQ)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_ARCHIVE_EQ)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_SNMP_EQ)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_EVT_EQ)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        'on affecte a adresse inconnue
        If (ChAdresse = "") Then
            ChAdresse = ADRESSE_INCONNUE
        End If
        
        VntTempo = rstTmp(COL_MNEMO_EQ)
        If IsNull(VntTempo) Then
            chNomEqOri = CHAINE_VIDE
        Else
            chNomEqOri = CStr(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            ChParam = CHAINE_VIDE
        Else
            ChParam = CStr(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_TIMEOUT_EQ)
        If IsNull(VntTempo) Then
            Attente = 0
        Else
            Attente = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_MAXTENTATIVE_EQ)
        If IsNull(VntTempo) Then
            NbReprise = 0
        Else
            NbReprise = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_TIMEOUTSESSION_EQ)
        If IsNull(VntTempo) Then
            DelaiSession = 0
        Else
            DelaiSession = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_INACTIVITE_EQ)
        If IsNull(VntTempo) Then
            DelaiInact = 0
        Else
            DelaiInact = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_TYPELINK_EQ)
        If IsNull(VntTempo) Then
            IDType = 0
        Else
            IDType = CLng(VntTempo)
        End If
            
        'on associe tous les canaux a canal NULL
        'IDCanal = 1
        
        'on associe tous les param canaux a param canal NULL
        'IDParamCanal = 1
        
    End If
    
    'recuperer le nom du fichier modele a importer
    chNomFichier = RecupNomFichier(chRepModele.Text)
    
    'retirer l'extention du fichier pour recuperer le nom du modele
    szNomModele = CHAINE_VIDE
    lngAretirer = CalculLngExtention(chNomFichier)
    szNomModele = Mid(chNomFichier, 1, (Len(chNomFichier) - lngAretirer))
    
    'affectation des info modele a la BD courante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EQ)
    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ) = ChNomEq
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ) = chDesc
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ) = ChAdresse
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ) = ChParam
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ) = bOpc
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ) = bDDE
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ) = bArchive
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ) = bSnmp
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = usEvt
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ) = DelaiInact
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ) = DelaiSession
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ) = Attente
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ) = NbReprise
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPELINK_EQ) = IDType
    
    If (pImportEq(iNumline).iNumChannelUse = 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL1_EQ) = ID_NULL_ENTITY
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL1_EQ) = ID_NULL_ENTITY
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION1_EQ) = ""
        For iIndex = 2 To MAX_EQ_CANAUX
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = 0
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = 0
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = ""
        Next iIndex
    Else
        For iIndex = 1 To MAX_EQ_CANAUX
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = 0
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = 0
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = ""
        Next iIndex
        For iIndex = 1 To pImportEq(iNumline).iNumChannelUse
                        
            If (RechercheIdtypeByMnemo(usIdTypeByMnemo, _
                pImportEq(iNumline).sChannelSelect(iIndex - 1).szNomCanal, _
                0)) Then
                
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = usIdTypeByMnemo
                
                If (pImportEq(iNumline).sChannelSelect(iIndex - 1).szIDParamCanal = "") Then
                
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = ID_NULL_ENTITY
                    
                ElseIf (RechercheIdtypeByMnemo(usIdTypeByMnemo, _
                pImportEq(iNumline).sChannelSelect(iIndex - 1).szIDParamCanal, _
                0)) Then
                
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = usIdTypeByMnemo
                    
                Else
                    'param canal n'existe pas
                    RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5713)) & pImportEq(iNumline).sChannelSelect(iIndex - 1).szIDParamCanal & Chr(13) & Chr(10)
                    'message d'erreur
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = ID_NULL_ENTITY
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = _
                pImportEq(iNumline).sChannelSelect(iIndex - 1).szConnection
                
            Else
            'canal n'existe pas
                RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5712)) & pImportEq(iNumline).sChannelSelect(iIndex - 1).szNomCanal & Chr(13) & Chr(10)
                'message d'erreur
                If iIndex = 1 Then
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = ID_NULL_ENTITY
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = ID_NULL_ENTITY
                Else
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = 0
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = 0
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = ""
                Exit For
            End If
            
            If ((iIndex = pImportEq(iNumline).iNumChannelUse) And _
              (iIndex < MAX_EQ_CANAUX)) Then
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex + 1)) = 0
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex + 1)) = 0
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex + 1)) = ""
            End If
        Next iIndex
        
    End If
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ) = IDInterfEq
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MODELE_EQ) = szNomModele
    'Maj dans la table
    G_TabProjets(G_IndProjetSelect).RstProjet.Update
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    'recupere l'ID du nouvel eq
    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
            & " WHERE " & COL_MNEMO_EQ & " ='" _
            & ChNomEq & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
        If IsNull(VntTempo) Then
            lIDEq = 0
        Else
            lIDEq = CLng(VntTempo)
        End If
    End If
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    InfoDico.bSnmp = bSnmp
    InfoDico.lNumBloc = 0
    InfoDico.lNumTypeInterne = lIDEq
    
    InfoDico.szMnemo = ChNomEq
    InfoDico.szDescription = chDesc
    InfoDico.usType = DEVIO_EQUIPMENT
    'InfoDico.lNumEq = 0
    'EQPT: stocke le n° d'eqpt
    InfoDico.lNumEq = InfoDico.lNumTypeInterne
    
    If (RechercheIndiceDico(InfoDico)) Then
        Retour = MajInfoDico(InfoDico, True)
    Else
        Retour = MajInfoDico(InfoDico, False)
    End If
    
    'maj bd bin
    Retour = MajBDBinEq(InfoDico)
    
    '''''''''''''''''''''''''''''''''''''
    'creation d'une nouvelle adresse SNMP
    '''''''''''''''''''''''''''''''''''''
    'recup l ID Snmp
    lIDSnmp = RecupIDSnmp()
    
    'affectation de l'adr snmp
    szAdrSnmp = CStr(lIDSnmp)
    Call MajTableSnmp(lIDEq, DEVIO_EQUIPMENT, szAdrSnmp)

    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
        Call ImportModelTR(dbsTemp, lIDEq, chNomEqOri, ChNomEq, chDesc, ChImport)
        
        Call CreateEqptEntityAutoCNXCMD(lIDEq)
        Call CreateEqptEntityAutoCNXIN(lIDEq)
        Call CreateEqptEntityAutoCNXOUT(lIDEq)
        Call CreateEqptEntityAutoCNXSTATE(lIDEq)
        Call CreateEqptEntityAutoCNXChannel(lIDEq)
        Call CreateEqptEntityAutoPolling(lIDEq)
        Call CreateEqptEntityAutoIOCTRLCommand(lIDEq)
        Call CreateEqptEntityAutoIOCTRLState(lIDEq)
         
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    
    Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudEq(ChNomEq, MODE_CREATION)
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    
    GoTo fin

ErreurOuvBD:
    RichTextBox1.Text = RichTextBox1.Text & DllLoadResString(CLng(5711)) & pImportEq(iNumline).szModelFile & Chr(13) & Chr(10)
    bRetour = False
    
fin:
    ImportationMULTIModele = bRetour
    
End Function

