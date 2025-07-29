VERSION 5.00
Begin VB.Form frmEq 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6255
   ClientLeft      =   2160
   ClientTop       =   405
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6255
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5072"
   WhatsThisHelp   =   -1  'True
   Begin VB.CheckBox CheckConnect 
      Alignment       =   1  'Right Justify
      Caption         =   "Check4"
      Height          =   255
      Left            =   4920
      TabIndex        =   11
      Tag             =   "5227"
      Top             =   1680
      Visible         =   0   'False
      Width           =   3120
   End
   Begin VB.CommandButton BtAide 
      Caption         =   "Aide"
      Height          =   255
      Left            =   7200
      TabIndex        =   3
      Tag             =   "5206"
      Top             =   1200
      Width           =   855
   End
   Begin VB.CommandButton btSelCanaux 
      Caption         =   "Selection"
      Height          =   255
      Left            =   6450
      TabIndex        =   6
      Tag             =   "5162"
      Top             =   2160
      Width           =   1605
   End
   Begin VB.ComboBox ComboInterf 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   315
      Left            =   2145
      Style           =   2  'Dropdown List
      TabIndex        =   5
      Top             =   2160
      Width           =   2550
   End
   Begin VB.TextBox chNbReprise 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   7320
      MaxLength       =   3
      TabIndex        =   10
      Top             =   2760
      Width           =   735
   End
   Begin VB.TextBox chAttente 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   3360
      MaxLength       =   6
      TabIndex        =   9
      Top             =   2745
      Width           =   735
   End
   Begin VB.TextBox chDelaiInact 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   7200
      MaxLength       =   6
      TabIndex        =   8
      Top             =   4680
      Visible         =   0   'False
      Width           =   735
   End
   Begin VB.TextBox chDelaiSession 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   3240
      MaxLength       =   6
      TabIndex        =   7
      Top             =   4680
      Visible         =   0   'False
      Width           =   735
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   23
      Top             =   4920
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   38
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   31
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   30
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   29
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   28
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox ChValeurEvt 
         BackColor       =   &H00C0C0C0&
         BeginProperty DataFormat 
            Type            =   0
            Format          =   "0"
            HaveTrueFalseNull=   0
            FirstDayOfWeek  =   0
            FirstWeekOfYear =   0
            LCID            =   1036
            SubFormatType   =   0
         EndProperty
         Height          =   285
         Left            =   6720
         TabIndex        =   27
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   26
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   25
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   24
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   18
      Tag             =   "5013"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   17
      Tag             =   "5012"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   14
      Tag             =   "5014"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   15
      Tag             =   "5015"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   16
      Tag             =   "5011"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   12
      Tag             =   "5017"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmEq.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   13
      Tag             =   "5018"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   1695
      Width           =   2535
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1200
      Width           =   4815
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   720
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   240
      Width           =   2655
   End
   Begin VB.Label Label9 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   37
      Tag             =   "5071"
      Top             =   2160
      Width           =   1650
   End
   Begin VB.Label Label8 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4920
      TabIndex        =   36
      Tag             =   "5073"
      Top             =   2160
      Width           =   1455
   End
   Begin VB.Label Label7 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4920
      TabIndex        =   35
      Tag             =   "5070"
      Top             =   2760
      Width           =   1815
   End
   Begin VB.Label Label6 
      Caption         =   "Label1"
      Enabled         =   0   'False
      Height          =   255
      Left            =   4800
      TabIndex        =   34
      Tag             =   "5045"
      Top             =   4680
      Visible         =   0   'False
      Width           =   2295
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   33
      Tag             =   "5068"
      Top             =   2760
      Width           =   2775
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Enabled         =   0   'False
      Height          =   255
      Left            =   360
      TabIndex        =   32
      Tag             =   "5046"
      Top             =   4680
      Visible         =   0   'False
      Width           =   2775
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   19
      Tag             =   "5006"
      Top             =   240
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   4560
      Y2              =   4560
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   4680
      Y2              =   4680
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   3360
      Y2              =   4680
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   3360
      Y2              =   4680
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   3360
      Y2              =   3360
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   22
      Tag             =   "5009"
      Top             =   1680
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   21
      Tag             =   "5008"
      Top             =   1200
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   20
      Tag             =   "5007"
      Top             =   720
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   240
      Top             =   3360
      Width           =   8175
   End
End
Attribute VB_Name = "frmEq"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Const HEIGHT_MORE = 6645

Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_TabInterf() As TableType
Dim M_CptInterf As Long
Dim M_TabCanal() As TableType
Dim M_CptCanal As Long
Dim M_usID As Long
Dim M_bInit As Boolean
Dim M_bValider As Boolean
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri As Boolean
Dim M_InfoDico As INFO_DICO


Private Sub BtAide_Click()
Dim ChAideC As String
Dim ChAide As String

    ChAide = DllLoadResString(CLng(5205))
    'suivant la param select. retrouve l'ID
    For i = 1 To M_CptInterf
        If (M_TabInterf(i).szType = ComboInterf.Text) Then
            IDInterf = M_TabInterf(i).usIdType
        End If
    Next i
    
    'verifie si le controle d'adresse est possible
    bCharge = False
    For Y = 0 To 50
        If (IDInterf = G_TabProjets(G_IndProjetSelect).stProto(Y).lIDInterfEq) Then
            If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                bCharge = True
                Exit For
            End If
        End If
    Next Y
    If (bCharge = True) Then
        'init de la chaine a 256 caract
        ChAideC = String(256, "a")
        Retour = DevIOProtoVBHelp(G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL, DEVIO_EQUIPMENT, ChAideC)
        If (Retour = DEVIO_RETOUR_OK) Then
            Call TraiteChaineC(ChAideC, ChAide)
            If (ChAide = CHAINE_VIDE) Then
                ChAide = DllLoadResString(CLng(5205))
            End If
        End If
    End If
    'message d'aide
    titre = DllLoadResString(CLng(5206))
    style = vbOKOnly + vbQuestion
    reponse = MsgBox(ChAide, style, titre)

End Sub

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
    
    Unload Me
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = HEIGHT_MORE
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = HEIGHT_MORE
    Call FctBtAbonne(Me)
End Sub

Private Sub BtInterv_Click()
    'appel de la liste des intervs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeInterv.Show vbModal
End Sub

Private Sub btSelCanaux_Click()
Dim VntTempo As Variant
Dim iIndex As Integer
Dim szReq As String
Dim rs As Recordset
'PC/IC
Dim rsTemp As Recordset
Dim lIndexPC As Long

    'FrmSelCanal.Show vbModal
    
    For iIndex = 0 To DEVIO_MAX_CHANNEL_EQ - 1
        sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = G_TabCanaux(iIndex).usIdType
        sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = G_TabParamCanaux(iIndex).usIdType
        sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = G_TabConnection(iIndex)
    Next iIndex
    
    'recup des PC
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    
    If rs.RecordCount > 0 Then
        rs.MoveLast
        sEquipmentWork.usNumberPChanel = rs.RecordCount
        ReDim sEquipmentWork.sDevioPChanelIhm(sEquipmentWork.usNumberPChanel)
        rs.MoveFirst
    Else
        sEquipmentWork.usNumberPChanel = 0
    End If
    
    For iIndex = 0 To sEquipmentWork.usNumberPChanel - 1
        'ID
        If IsNull(rs(COL_ID_PARAMCANAL)) Then
            sEquipmentWork.sDevioPChanelIhm(iIndex).usID = 0
        Else
            sEquipmentWork.sDevioPChanelIhm(iIndex).usID = CLng(rs(COL_ID_PARAMCANAL))
        End If
        
        'mnemo
        If IsNull(rs(COL_MNEMO_PARAMCANAL)) Then
            sEquipmentWork.sDevioPChanelIhm(iIndex).szMnemo = ""
        Else
            sEquipmentWork.sDevioPChanelIhm(iIndex).szMnemo = rs(COL_MNEMO_PARAMCANAL)
        End If
        
        rs.MoveNext
    Next iIndex
    
    rs.Close
    
    'rechercher l'id de la carte utilise pour cette interf eq
    szReq = "SELECT * FROM " & TABLE_INTERFEQ & _
            " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rs.RecordCount > 0 Then
        rs.MoveLast
        
        If IsNull(rs(COL_IDCARTES_INTERFEQ)) Then
            IDCarte = 0
        Else
            IDCarte = CLng(rs(COL_IDCARTES_INTERFEQ))
        End If
    End If
    
    rs.Close
    
    'recup des IC
    szReq = "SELECT * FROM " & TABLE_CANAL & _
            " WHERE " & COL_IDCARTE_CANAL & " = " & IDCarte & _
            " OR " & COL_ID_CANAL & " = 1"
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)

    If rs.RecordCount > 0 Then
        rs.MoveLast
        sEquipmentWork.usNumberIChanel = rs.RecordCount
        ReDim sEquipmentWork.sDevioIChanelIhm(sEquipmentWork.usNumberIChanel)
        ReDim sEquipmentWork.usDevioChanelParamID(sEquipmentWork.usNumberIChanel)
        ReDim sEquipmentWork.usDevioChanneLinkID(sEquipmentWork.usNumberIChanel)
        
        'PC/IC
        ReDim sEquipmentWork.sDevioPCICIhm(sEquipmentWork.usNumberIChanel)
        ReDim sEquipmentWork.usNumberPCIC(sEquipmentWork.usNumberIChanel)
        
        rs.MoveFirst
    Else
        sEquipmentWork.usNumberIChanel = 0
    End If

    For iIndex = 0 To sEquipmentWork.usNumberIChanel - 1
        'ID
        If IsNull(rs(COL_ID_CANAL)) Then
            sEquipmentWork.sDevioIChanelIhm(iIndex).usID = 0
        Else
            sEquipmentWork.sDevioIChanelIhm(iIndex).usID = CLng(rs(COL_ID_CANAL))
        End If
        
        'mnemo
        If IsNull(rs(COL_MNEMO_CANAL)) Then
            sEquipmentWork.sDevioIChanelIhm(iIndex).szMnemo = ""
        Else
            sEquipmentWork.sDevioIChanelIhm(iIndex).szMnemo = rs(COL_MNEMO_CANAL)
        End If
        
        'param id
        If IsNull(rs(COL_IDPARAMCANAL_CANAL)) Then
            sEquipmentWork.usDevioChanelParamID(iIndex) = 0
        Else
            sEquipmentWork.usDevioChanelParamID(iIndex) = rs(COL_IDPARAMCANAL_CANAL)
        End If
        
        'Interface/Liaison canal
        If IsNull(rs(COL_IDINTERFCANAL_CANAL)) Then
            sEquipmentWork.usDevioChanneLinkID(iIndex) = 0
        Else
            sEquipmentWork.usDevioChanneLinkID(iIndex) = IHMReadChannelLinkId(rs(COL_IDINTERFCANAL_CANAL), G_TabProjets(G_IndProjetSelect).DbProjet)
        End If
        
        'PC/IC
        szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & _
                COL_IDIC_PARAMCANAL & " = " & rs(COL_IDINTERFCANAL_CANAL) & OU & _
                COL_IDIC_PARAMCANAL & " = " & ID_NULL_ENTITY & _
                ORDERBY & COL_ID_PARAMCANAL
        Set rsTemp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        
        If rsTemp.RecordCount > 0 Then
            rsTemp.MoveLast
            sEquipmentWork.usNumberPCIC(iIndex) = rsTemp.RecordCount
            ReDim sEquipmentWork.sDevioPCICIhm(iIndex).sDevioPChanelIhm(sEquipmentWork.usNumberPCIC(iIndex))
            rsTemp.MoveFirst
            
            For lIndexPC = 0 To sEquipmentWork.usNumberPCIC(iIndex) - 1
                sEquipmentWork.sDevioPCICIhm(iIndex).sDevioPChanelIhm(lIndexPC).usID = DbNull(rsTemp(COL_ID_PARAMCANAL), 0)
                sEquipmentWork.sDevioPCICIhm(iIndex).sDevioPChanelIhm(lIndexPC).szMnemo = DbNull(rsTemp(COL_MNEMO_PARAMCANAL))
                
                rsTemp.MoveNext
            Next lIndexPC
        End If
        
        rs.MoveNext
    Next iIndex
    
    rs.Close
    
    'recuperation des caracteristiques des liaisons Canal-IC
    szReq = "SELECT * FROM " & TDB_TYPELINKIC & " ORDER BY " & COL_TYPELINKIC_ID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    ReDim sEquipmentWork.sDevioChannelLinkIC(0)
    sEquipmentWork.sDevioChannelLinkIC(0).iPhone = 0
    sEquipmentWork.sDevioChannelLinkIC(0).iRas = 0
    sEquipmentWork.sDevioChannelLinkIC(0).iTCP = 0
    sEquipmentWork.sDevioChannelLinkIC(0).szDesc = ""
    
    If rs.RecordCount > 0 Then
        rs.MoveLast
        sEquipmentWork.usNumberChannelLinkIC = rs.RecordCount
        ReDim Preserve sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usNumberChannelLinkIC)
        rs.MoveFirst
        
        For iIndex = 1 To sEquipmentWork.usNumberChannelLinkIC
            sEquipmentWork.sDevioChannelLinkIC(iIndex).iPhone = rs(COL_TYPELINKIC_PHONE)
            sEquipmentWork.sDevioChannelLinkIC(iIndex).iRas = rs(COL_TYPELINKIC_RAS)
            sEquipmentWork.sDevioChannelLinkIC(iIndex).iTCP = rs(COL_TYPELINKIC_TCP)
            sEquipmentWork.sDevioChannelLinkIC(iIndex).szDesc = DllLoadResString(rs(COL_TYPELINKIC_DESC))
            
            rs.MoveNext
        Next iIndex
    Else
        sEquipmentWork.usNumberChannelLinkIC = 0
    End If
        
    'FrmChannelSelection.Show vbModal
    FormChannelSelect.Show vbModal
    
    For iIndex = 0 To DEVIO_MAX_CHANNEL_EQ - 1
        G_TabCanaux(iIndex).usIdType = sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal
        G_TabParamCanaux(iIndex).usIdType = sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal
        G_TabConnection(iIndex) = sEquipmentWork.sIhmChannelSelect(iIndex).szConnection
    Next iIndex
    
End Sub

Private Sub BtValider_Click()
Dim chTmp As String
Dim lng As Integer
Dim Texte As String
Dim IDInterf As Long
Dim IDCanal As Long
Dim bCharge As Boolean
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim FichierTmp  As String
Dim iIndex As Integer
Dim bAutoCreateVar As Boolean
Dim usIDEq As Long

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bAutoCreateVar = False
    
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_EQ)) Then
               
                'verifier qu'une interf eq est select.
                If (ComboInterf.Text <> CHAINE_VIDE) Then
                    'verifier qu'un canal est select.
                    If (G_TabCanaux(0).usIdType > 0) Then
                        'la connexion physique depend des canaux
                        If G_TabCanaux(0).usIdType > ID_NULL_ENTITY Then
                            Me.CheckConnect.Value = 1
                        Else
                            Me.CheckConnect.Value = 0
                        End If
                        
                        'verifie que l'adresse est renseignee
                        If (ChAdresse.Text <> CHAINE_VIDE) Then
                       
                           
                            'suivant la param select. retrouve l'ID
                            For i = 1 To M_CptInterf
                                If (M_TabInterf(i).szType = ComboInterf.Text) Then
                                    IDInterf = M_TabInterf(i).usIdType
                                End If
                            Next i
                            
                            'verifie si le controle d'adresse est possible
                            bCharge = False
                            For Y = 0 To 50
                                If (IDInterf = G_TabProjets(G_IndProjetSelect).stProto(Y).lIDInterfEq) Then
                                    If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                                        bCharge = True
                                        Exit For
                                    End If
                                End If
                            Next Y
                            
                            If (bCharge = False) Then
                                'message d'info pour annoncer qu'aucun ne sera fait sur les adresses des donnees.
                                'msg = DllLoadResString(CLng(5203))
                                'titre = DllLoadResString(CLng(5202))
                                'style = vbOKOnly + vbInformation
                                'reponse = MsgBox(msg, style, titre)
                            End If
                            'sauvegarde du nom de l'eq
                            G_TabProjets(G_IndProjetSelect).szNomEq = ChMnemo.Text
                            
                            'verifie l'adresse
                            If (VerifAdrEq(DEVIO_EQUIPMENT, ChAdresse.Text, IDInterf)) Then
                            
                                'si existant
                                If (M_usID > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                                            & COL_ID_EQ & "= " & M_usID
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ) = ChMnemo.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ) = ChDescription.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ) = ChAdresse.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ) = ChParam.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ) = Check1.Value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ) = Check2.Value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ) = Check3.Value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ) = Check4.Value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = M_usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ) = CheckConnect.Value
                                        If (chDelaiInact.Text = CHAINE_VIDE) Then
                                            chDelaiInact.Text = 0
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ) = CLng(chDelaiInact.Text)
                                        If (chDelaiSession.Text = CHAINE_VIDE) Then
                                            chDelaiSession.Text = 0
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ) = CLng(chDelaiSession.Text)
                                        If (chAttente.Text = CHAINE_VIDE) Then
                                            chAttente.Text = 0
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ) = CLng(chAttente.Text)
                                        If (chNbReprise.Text = CHAINE_VIDE) Then
                                            chNbReprise.Text = 1
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ) = CInt(chNbReprise.Text)
                                        
                                        For iIndex = 1 To MAX_EQ_CANAUX
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = G_TabCanaux(iIndex - 1).usIdType
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = G_TabParamCanaux(iIndex - 1).usIdType
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = G_TabConnection(iIndex - 1)
                                        Next iIndex
                                        
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ) = IDInterf
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        'maj dico
                                        M_InfoDico.szDescription = ChDescription.Text
                                        M_InfoDico.szMnemo = ChMnemo.Text
                                        M_InfoDico.bSnmp = Check4.Value
                                        M_InfoDico.lNumBloc = 0
                                        M_InfoDico.lNumTypeInterne = M_usID
                                        'EQPT: stocke le n° d'eqpt
                                        M_InfoDico.lNumEq = M_InfoDico.lNumTypeInterne
                                        
                                        Retour = MajInfoDico(M_InfoDico, False)
                                    End If
                                    
                                Else
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EQ)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ) = ChMnemo.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ) = ChDescription.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ) = ChAdresse.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ) = ChParam.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ) = Check1.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ) = Check2.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ) = Check3.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ) = Check4.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = M_usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ) = CheckConnect.Value
                                    If (chDelaiInact.Text = CHAINE_VIDE) Then
                                        chDelaiInact.Text = 0
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ) = CLng(chDelaiInact.Text)
                                    If (chDelaiSession.Text = CHAINE_VIDE) Then
                                        chDelaiSession.Text = 0
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ) = CLng(chDelaiSession.Text)
                                    If (chAttente.Text = CHAINE_VIDE) Then
                                        chAttente.Text = 0
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ) = CLng(chAttente.Text)
                                    If (chNbReprise.Text = CHAINE_VIDE) Then
                                        chNbReprise.Text = 1
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ) = CInt(chNbReprise.Text)
                                    
                                    For iIndex = 1 To MAX_EQ_CANAUX
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = G_TabCanaux(iIndex - 1).usIdType
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = G_TabParamCanaux(iIndex - 1).usIdType
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = G_TabConnection(iIndex - 1)
                                    Next iIndex
    
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ) = IDInterf
                                    
                                    'memo du nouvel ID
                                    M_usID = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                                    usIDEq = M_usID
                                    
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    '=========================================
                                    'Maj DICO
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " _
                                            & COL_MNEMO_EQ & "='" & ChMnemo.Text & "'"
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    
                                    M_InfoDico.bSnmp = Check4.Value
                                    M_InfoDico.lNumBloc = 0
                                    M_InfoDico.lNumTypeInterne = lNumType
                                    
                                    M_InfoDico.szMnemo = ChMnemo.Text
                                    M_InfoDico.szDescription = ChDescription.Text
                                    M_InfoDico.usType = DEVIO_EQUIPMENT
                                    'M_InfoDico.lNumEq = 0
                                    'EQPT: stocke le n° d'eqpt
                                    M_InfoDico.lNumEq = M_InfoDico.lNumTypeInterne
                                    
                                    If (RechercheIndiceDico(M_InfoDico)) Then
                                        Retour = MajInfoDico(M_InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(M_InfoDico, False)
                                    End If
                                    '=========================================
                                    
                                    If (M_usID <> 0) Then
                                        'creation de donnees automatiques
                                        'Call CreateEqptEntityAutoCNXCMD(M_usID)
                                        'Call CreateEqptEntityAutoCNXIN(M_usID)
                                        'Call CreateEqptEntityAutoCNXOUT(M_usID)
                                        'Call CreateEqptEntityAutoCNXSTATE(M_usID)
                                        'Call CreateEqptEntityAutoCNXChannel(M_usID)
                                        'Call CreateEqptEntityAutoPolling(M_usID)
                                        'Call CreateEqptEntityAutoIOCTRLCommand(M_usID)
                                        'Call CreateEqptEntityAutoIOCTRLState(M_usID)
                                        'Call CreateEqptEntityAutoEqptBeginDate(M_usID)
                                        'Call CreateEqptEntityAutoEqptEndDate(M_usID)
                                        'M_usID = 0
                                        
                                        'pour autoconf, ces entites doivent etre crees apres la mise a jour du fichier bin
                                        bAutoCreateVar = True
                                    End If
                                
                                End If
                                
                                'maj bd bin
                                Retour = MajBDBinEq(M_InfoDico)
                                
                                If bAutoCreateVar = True Then
                                    'creation de donnees automatiques
                                    Call CreateEqptEntityAutoCNXCMD(M_usID)
                                    Call CreateEqptEntityAutoCNXIN(M_usID)
                                    Call CreateEqptEntityAutoCNXOUT(M_usID)
                                    Call CreateEqptEntityAutoCNXSTATE(M_usID)
                                    Call CreateEqptEntityAutoCNXChannel(M_usID)
                                    Call CreateEqptEntityAutoPolling(M_usID)
                                    Call CreateEqptEntityAutoIOCTRLCommand(M_usID)
                                    Call CreateEqptEntityAutoIOCTRLState(M_usID)
                                    'Call CreateEqptEntityAutoEqptBeginDate(M_usID)
                                    'Call CreateEqptEntityAutoEqptEndDate(M_usID)
                                    'pour la suite
                                    M_usID = 0
                                End If
                                
                                M_bValider = True
            
                                If Me.Check4.Value = Checked Then
                                    If (M_usID = 0) Then
                                        'recupere le nouveau id
                                        'Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " _
                                        '        & COL_MNEMO_EQ & "='" & ChMnemo.Text & "'"
                                        'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        'If (cpt > 0) Then
                                        '    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                                        '    If IsNull(VntTempo) Then
                                        '        lNumType = 0
                                        '    Else
                                        '        lNumType = CLng(VntTempo)
                                        '    End If
                                        'End If
                                        lNumType = usIDEq
                                    Else
                                        lNumType = M_usID
                                    End If
                                    
                                    If (M_bSnmpOri = False) Then
                                        'recup l ID Snmp
                                        lIDSnmp = RecupIDSnmp()
                                        
                                        'affectation de l'adr snmp
                                        szAdrSnmp = CStr(lIDSnmp)
                                        
                                        Call MajTableSnmp(lNumType, DEVIO_EQUIPMENT, szAdrSnmp)
                                        M_bSnmpOri = True
                                    End If
                                Else
                                    'si existant
                                    If (M_usID > 0) Then
                                        Call SupprimeAdrSnmp(M_usID, DEVIO_EQUIPMENT)
                                        M_bSnmpOri = False
                                    End If
                                End If
                                
                                Call IncrementeVersion
                                Unload Me
                            
                            Else
                                'message d'erreur Adresse non correcte
                                msg = DllLoadResString(CLng(5204))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                                ChAdresse.SetFocus
                            End If
                        
                        Else
                            'message d'erreur champ doit etre renseigné
                            msg = DllLoadResString(CLng(5090))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                            ChAdresse.SetFocus
                        
                        End If
                    

                    Else
                        'message d'erreur interf eq non select.
                        msg = DllLoadResString(CLng(5080))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        btSelCanaux.SetFocus
                    End If
                Else
                    'message d'erreur interf eq non select.
                    msg = DllLoadResString(CLng(5079))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ComboInterf.SetFocus
                End If
                
            Else
                'message d'erreur mnemo non unique
                msg = DllLoadResString(CLng(5035))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                ChMnemo.SetFocus
            End If
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            ChMnemo.SetFocus
        End If
    Else
        'message d'erreur champ doit etre renseigné
        msg = DllLoadResString(CLng(5032))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        ChMnemo.SetFocus
    End If
    Sleep (500)
    fMainForm.sbStatusBar.Panels(4).Visible = False
    
End Sub

Private Sub chAttente_Change()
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
        chNbReprise.Text = 1
    End If
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub ComboInterf_Click()
    If (ComboInterf.Text <> CHAINE_VIDE) And (M_bInit = False) Then
        btSelCanaux.Enabled = True
        G_szInterfEq = ComboInterf.Text
        BtAide.Enabled = True
    Else
        btSelCanaux.Enabled = False
    End If
End Sub


Private Sub ComboModele_Change()

End Sub


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 72)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        BtAnnuler_Click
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
Dim szTmp  As String

    
    M_bValider = False
  
    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChAdresse.MaxLength = MAX_CAR_ADRESSE_EQ
    ChParam.MaxLength = MAX_CAR_PARAM
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(7)
    Me.Icon = imgX.Picture
    Me.Width = 8775
    Me.Height = 5205
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    chNbReprise.Text = 1
    chAttente.Text = 0
    chDelaiInact.Text = "0"
    chDelaiSession.Text = "0"
    
    BtAide.Enabled = False
    btSelCanaux.Enabled = False
    
    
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
            ComboInterf.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'init de la combo interf avec l'interf eq choisie
    For Y = 1 To M_CptInterf
        If (M_TabInterf(Y).usIdType = G_TabProjets(G_IndProjetSelect).lIDInterfEq) Then
            M_bInit = False
            ComboInterf.Text = M_TabInterf(Y).szType
            M_bInit = False
        End If
    Next Y
    
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_EQ
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDEq
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        'M_InfoDico.lNumEq = 0
        'EQPT: stocke le n° d'eqpt
        M_InfoDico.lNumEq = M_usID
        Retour = RechercheInfoDico(M_InfoDico)
    Else
        'init du tableau des canaux utilisés
        For i = 0 To MAX_EQ_CANAUX - 1
            G_TabCanaux(i).usIdType = 0
            G_TabCanaux(i).szType = ""
            G_TabParamCanaux(i).usIdType = 0
            G_TabParamCanaux(i).szType = ""
            G_TabConnection(i) = ""
        Next i
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_EQUIPMENT
    End If
    
    'indisponibilité SNMP
    Me.Check4.Enabled = EnableUncheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        If G_bDebug = False Then
            Me.BtValider.Enabled = False
        End If
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
    If (M_bValider = False) Then
        G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
    End If
End Sub

Private Sub Option3_Click()
    Call FctOption3_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option2_Click()
    Call FctOption2_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option1_Click()
    Call FctOption1_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub

Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim ChCanal As String
Dim iIndex As Integer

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
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ)
        If IsNull(VntTempo) Then
            Check4.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check4.Value = 1
                M_bSnmpOri = True
            Else
                Check4.Value = 0
                M_bSnmpOri = False
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        
        'la connection physique depend des canaux
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ)
        'If IsNull(VntTempo) Then
        '    CheckConnect.Value = 1
        'Else
        '    If (CBool(VntTempo) = True) Then
        '        CheckConnect.Value = 1
        '    Else
        '        CheckConnect.Value = 0
        '    End If
        'End If
        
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
            chDelaiSession.Text = "0"
        Else
            chDelaiSession.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ)
        If IsNull(VntTempo) Then
            chDelaiInact.Text = "0"
        Else
            chDelaiInact.Text = CStr(VntTempo)
        End If
        
       
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ)
        If IsNull(VntTempo) Then
            ComboInterf.Text = CHAINE_VIDE
        Else
            'recuperer le type d'interf canal
            For Y = 1 To M_CptInterf
                If (M_TabInterf(Y).usIdType = CLng(VntTempo)) Then
                    M_bInit = False
                    ComboInterf.Text = M_TabInterf(Y).szType
                    BtAide.Enabled = True
                    M_bInit = False
                End If
            Next Y
        End If
        
        For iIndex = 1 To MAX_EQ_CANAUX
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex))
            If IsNull(VntTempo) Then
                G_TabCanaux(iIndex - 1).usIdType = 0
            Else
                G_TabCanaux(iIndex - 1).usIdType = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex))
            If IsNull(VntTempo) Then
                G_TabParamCanaux(iIndex - 1).usIdType = 0
            Else
                G_TabParamCanaux(iIndex - 1).usIdType = CLng(VntTempo)
            End If
        
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex))
            If IsNull(VntTempo) Then
                G_TabConnection(iIndex - 1) = ""
            Else
                G_TabConnection(iIndex - 1) = CStr(VntTempo)
            End If
        Next iIndex
        
        'la connexion physique depend des canaux
        'si il y au moins un canal: connexion physique
        If G_TabCanaux(0).usIdType > ID_NULL_ENTITY Then
            Me.CheckConnect.Value = 1
        Else
            Me.CheckConnect.Value = 0
        End If
        
    End If
End Sub

