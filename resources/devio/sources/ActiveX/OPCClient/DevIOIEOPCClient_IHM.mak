!INCLUDE ..\ActiveX_build_rules.mak

all_debug :		$(debug_dir)\DevIOIEOPCClient_IHM.dll

all_release :	$(release_dir)\DevIOIEOPCClient_IHM.dll

$(release_dir)\DevIOIEOPCClient_IHM.dll :	*.vbp *.cls *.frx *.frm *.bas \
				$(include_dir)\*.frx $(include_dir)\*.frm $(include_dir)\*.bas \
				$(common_dir)\*.frx $(common_dir)\*.frm $(common_dir)\*.bas \
											DevIOIEOPCClient_FR\Release\*.res \
											DevIOIEOPCClient_IHM\Release\DevIOIEOPCClient_IHM.tlb
   $(vb6_build)
