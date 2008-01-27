Summary: Utilities for the PS3 Game Console
Name: ps3-utils
Version: 2.2.0-rc1
Release: 1
URL: http://www.kernel.org/pub/linux/kernel/people/geoff/cell/ps3-utils/
License: GPL
Group: Applications/System
Source: ps3-utils-%{version}.tar.bz
BuildRoot: %{_tmppath}/%{name}-%{version}-root

%description
The ps3-utils package is a set of system administration utilites for
the PS3 game console.

%prep
%setup -q

%build
%configure
make

%install
rm -rf %{buildroot}
make DESTDIR=%{buildroot} install

%clean
rm -rf %{buildroot}

%files
%defattr(-,root,root)

%changelog
* Thu Jan 26 2008 geoff
- update to ps3-utils

* Thu Sep 7 2006 Sony Corporation
- update

* Thu Jul 27 2006 Sony Corporation
- update

* Fri Jun 9 2006 Sony Corporation
- initial build
