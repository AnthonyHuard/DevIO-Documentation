bin_dir = ..\..\..\bin
!INCLUDE ..\..\..\..\BuildTools\vb_build_rules.mak

all_debug :		$(debug_dir)\DevioTracesViewer.exe

all_release :	$(release_dir)\DevioTracesViewer.exe

$(release_dir)\DevioTracesViewer.exe :	*.vbp *.frx *.frm *.bas \
									..\DevioTracesViewerDll\Release\DevIOTracesViewer.tlb
   $(vb6_build)
