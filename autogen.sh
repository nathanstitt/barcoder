#!/bin/sh
if [ $1 ]; then
	cd $1
fi

autoheader
aclocal -I /usr/local/share/aclocal 
autoconf
automake --add-missing
#./configure --enable-debug
