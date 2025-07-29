bin_dir = ..\..\..\bin
!INCLUDE ..\..\..\..\BuildTools\vb_build_rules.mak

all_debug :		$(debug_dir)\DevIOACXML.exe \
				$(debug_dir)\DevIOACXML_language_Français.dll \
				$(debug_dir)\DevIOACXML_language_English.dll

all_release :	$(release_dir)\DevIOACXML.exe

$(release_dir)\DevIOACXML.exe :	*.vbp *.frx *.frm *.bas \
			..\..\DevioStudio\CommonActiveX\*.bas \
								..\DevIOAutoXMLdll\Release\DevIOAutoXML.tlb
   $(vb6_build)
