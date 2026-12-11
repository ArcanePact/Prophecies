%define _unpackaged_files_terminate_build 1
Name:		prophecies
Version:	0.0.1
Release:	alt1
Group:		Other
License:	MIT

Summary: package for 12_InstallPackaging

BuildRequires:  libncurses-devel libncursesw-devel libcheck-devel doxygen autoconf automake autoconf-archive python3

Source:		%name-%version.tar.gz

%description
A digital version of pen-and-paper game Prophecies designed by Andy Juell.

%package -n libprophecies
Summary: library for operations on a grid for the game Prophecies
Group:          Other
%description -n libprophecies
Library for operations on a grid for the game Prophecies

%package -n libprophecies-devel
Summary: library for operations on a grid for the game Prophecies
Group:          Other
%description -n libprophecies-devel
%summary


%prep
%setup

%conf
%autoreconf
%configure

%build
%make_build

%install
%makeinstall_std

%files
%_bindir/*
%_datadir/locale/*/*/*.mo
%_man1dir/*

%files -n libprophecies
%_libdir/lib*.so.*

%files -n libprophecies-devel
%_libdir/lib*.so
%_includedir/%name.h
%doc %_defaultdocdir/%name

%changelog
* Tue Dec 08 2026 ArcanePact <arcane@host> 0.0.1-alt1
- Initial build for ALT


