bin_PROGRAMS = barcoder

barcoder_SOURCES = \
barcoder.cc \
item.cc \
labels_frame.cc \
labels_panel.cc \
item_dialog.cc \
hash_map.h \
item.h \
item_dialog.h \
labels_frame.h \
labels_panel.h \
cash_register_icon.xpm

INCLUDES = -I../  -I@top_srcdir@/include 

AM_CXXFLAGS = -Wall -g $(WX_CXXFLAGS) -mwindows

LDADD = -lwx_gtk-2.4 -lwx_gtk-2.4 /usr/lib/libxbase.a


