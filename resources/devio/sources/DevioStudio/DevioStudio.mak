bin_dir = ..\..\bin
common_dir = CommonActiveX
!INCLUDE ..\..\..\BuildTools\vb_build_rules.mak

all_debug :		$(debug_dir)\DevioStudio.exe \
				$(debug_dir)\DevioStudio_language_Français.dll \
				$(debug_dir)\DevioStudio_language_English.dll

all_release :	$(release_dir)\DevioStudio.exe

$(release_dir)\DevioStudio.exe :	*.vbp *.cls *.frx *.frm *.bas \
									$(common_dir)\*.frx $(common_dir)\*.frm $(common_dir)\*.bas \
									DevioStudio_FR\Release\*.res \
									..\ApiDevioStudioDB\Release\DevioDB.tlb \
									..\DevioExp\Release\DevioExp.tlb \
									..\DevioImportDvo\Release\DevioImportDvo.tlb
   $(vb6_build)
