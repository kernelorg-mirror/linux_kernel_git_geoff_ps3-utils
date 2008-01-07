Summary: Utilities for PS3 game console
Name: ps3-utils
Version: 2.0.0
Release: 1
License: GPL
Group: Applications/System
Source: ps3-utils-%{version}.tar.bz
BuildRoot: %{_tmppath}/%{name}-%{version}-root

%description
ps3-utils is a set of utilities for the PS3 game console.

%prep
%setup -q

%build
make CC="gcc $RPM_OPT_FLAGS"

%install
rm -rf %{buildroot}
make DESTDIR=%{buildroot} install

%clean
rm -rf %{buildroot}

%files
%defattr(0644, root, root, 755)
%attr(555,root,root) /sbin/ps3-flash-util
%attr(555,root,root) /sbin/ps3-boot-game-os
%attr(555,root,root) /sbin/ps3-dump-bootloader
%attr(555,root,root) /usr/bin/ps3-video-mode

%changelog
* Thu Jan 6 2008 Sony Corporation
- update to ps3-utils

* Thu Sep 7 2006 Sony Corporation
- update

* Thu Jul 27 2006 Sony Corporation
- update

* Fri Jun 9 2006 Sony Corporation
- initial build
