bin_PROGRAMS = barcoder

barcoder_SOURCES = \
barcoder.cc \
item.cc \
labels_frame.cc \
labels_panel.cc \
item_dialog.cc

INCLUDES = -I../  -I@top_srcdir@/include 

AM_CXXFLAGS = -Wall -g $(WX_CXXFLAGS) -mwindows

LDADD = \
$(WX_LIBS) \
/usr/local/lib/libxbase.a


