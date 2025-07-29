Attribute VB_Name = "ModuleDevioAdvance"
Option Explicit

'tailles maxi
Public Const LEN_START_VALUE = 10

'demarrage
Public Const START_HOT = 0
Public Const START_COLD = 1
Public Const START_VALUE = 2

'positions
Public G_lTopAdvance As Long
Public G_lLeftAdvance As Long
Public G_lWidthAdvance As Long


Public Function GetFormAdvancePosition(lTop As Long, lLeft As Long, lWidth As Long, lOffsetHeight As Long)

G_lTopAdvance = lTop + lOffsetHeight
G_lLeftAdvance = lLeft
G_lWidthAdvance = lWidth

End Function

