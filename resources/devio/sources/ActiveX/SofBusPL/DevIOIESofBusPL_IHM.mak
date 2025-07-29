!INCLUDE ..\ActiveX_build_rules.mak

all_debug :		$(debug_dir)\DevIOIESofBusPL_IHM.dll

all_release :	$(release_dir)\DevIOIESofBusPL_IHM.dll

$(release_dir)\DevIOIESofBusPL_IHM.dll :	*.vbp *.cls *.frx *.frm *.bas \
				$(include_dir)\*.frx $(include_dir)\*.frm $(include_dir)\*.bas \
				$(common_dir)\*.frx $(common_dir)\*.frm $(common_dir)\*.bas \
											DevIOIESofBusPL_FR\Release\*.res
   $(vb6_build)
