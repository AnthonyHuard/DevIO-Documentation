!INCLUDE ..\ActiveX_build_rules.mak

all_debug :		$(debug_dir)\LabsDevIOIEAxis_IHM.exe

all_release :	$(release_dir)\LabsDevIOIEAxis_IHM.exe

$(release_dir)\LabsDevIOIEAxis_IHM.exe :	*.vbp *.cls *.frx *.frm *.bas \
				$(include_dir)\*.frx $(include_dir)\*.frm $(include_dir)\*.bas \
				$(common_dir)\*.frx $(common_dir)\*.frm $(common_dir)\*.bas \
											LabsAxis_FR\Release\*.res
   $(vb6_build)
