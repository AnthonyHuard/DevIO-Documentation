Attribute VB_Name = "ModuleDevioLacbus"
Option Explicit


Public Function CheckSofBusArg(szArguments As String, szParameter As String, Optional bNewEquipment As Boolean = False) As Boolean

    ' -SOFBUS dans IE
    If InStr(1, szArguments, ARG_SOFBUS, vbTextCompare) Then
        sSofbus.bSofBusArgIE = True
        If bNewEquipment = True Then
            sSofbus.iValue = Unchecked
            sSofbus.szTableEqpt = TDB_EQPT_L
            sSofbus.szTableBloc = TDB_BLOC_L
            sSofbus.szArgSofBus = ARG_LACBUS
            CheckSofBusArg = True
        Else
            ' -LACBUS dans equipement
            If InStr(1, szParameter, ARG_LACBUS, vbTextCompare) Then
                sSofbus.iValue = Checked
                sSofbus.szTableEqpt = TDB_EQPT_L
                sSofbus.szTableBloc = TDB_BLOC_L
                sSofbus.szArgSofBus = ARG_LACBUS
                CheckSofBusArg = False
            Else
                sSofbus.iValue = Unchecked
                sSofbus.szTableEqpt = TDB_EQPT_S
                sSofbus.szTableBloc = TDB_BLOC_S
                sSofbus.szArgSofBus = ARG_LACBUS
                CheckSofBusArg = True
            End If
        End If
        
    Else
        sSofbus.bSofBusArgIE = False
        If bNewEquipment = True Then
            sSofbus.iValue = Unchecked
            sSofbus.szTableEqpt = "TDB_EQPT_S"
            sSofbus.szTableBloc = "TDB_BLOC_S"
            sSofbus.szArgSofBus = ARG_SOFBUS
            CheckSofBusArg = False
        Else
            sSofbus.bEnabled = False
            ' -SOFBUS dans equipement
            If InStr(1, szParameter, ARG_SOFBUS, vbTextCompare) Then
                sSofbus.szTableEqpt = TDB_EQPT_S
                sSofbus.szTableBloc = TDB_BLOC_S
                sSofbus.iValue = Checked
                sSofbus.szArgSofBus = ARG_SOFBUS
                CheckSofBusArg = True
            Else
                sSofbus.szTableEqpt = TDB_EQPT_L
                sSofbus.szTableBloc = TDB_BLOC_L
                sSofbus.iValue = Unchecked
                sSofbus.szArgSofBus = ARG_SOFBUS
                CheckSofBusArg = False
            End If
        End If
    End If

    sSofbus.bSofBus = CheckSofBusArg
    sSofbus.bEnabled = bNewEquipment
    If sSofbus.szArgSofBus = ARG_LACBUS Then
        sSofbus.szCaption = DllLoadResString(1219)
    Else
        sSofbus.szCaption = DllLoadResString(1218)
    End If
    
End Function

