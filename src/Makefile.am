AM_CFLAGS = -pedantic -Wall -Wextra
if COND_GCOV
AM_CFLAGS  += -O0 -g -fprofile-arcs -ftest-coverage
else
AM_CFLAGS  += -O3 -g3
endif

include_HEADERS = prophecies.h
lib_LTLIBRARIES = libprophecies.la
libprophecies_la_LDFLAGS = -version-info 1:0:0
bin_PROGRAMS = prophecies
AM_CFLAGS=-D'LOCALE_PATH="$(localedir)"'

prophecies_LDADD = libprophecies.la -lncursesw
libprophecies_la_LDFLAGS = -lncursesw

gcov:
	gcov -o .libs libprophecies -t -k -b | egrep -v '[[:digit:]]:[ /][*]'
