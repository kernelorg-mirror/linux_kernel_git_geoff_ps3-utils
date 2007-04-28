Summary: Utilities for ps3pf
Name: ps3pf_utils
Version: 1.0.10
Release: 1
License: GPL
Group: Applications/System
Source: ps3pf_utils-%{version}.tar.bz2
BuildRoot: %{_tmppath}/%{name}-%{version}-root

%description
ps3pf_utils is a set of utilities for ps3pf.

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
%attr(555,root,root) /sbin/other-os-flash-util
%attr(555,root,root) /sbin/boot-game-os
%attr(555,root,root) /sbin/find-other-os-flash
%attr(555,root,root) /usr/bin/ps3videomode

%changelog
* Thu Sep 7 2006 Sony Corporation
- update

* Thu Jul 27 2006 Sony Corporation
- update

* Fri Jun 9 2006 Sony Corporation
- initial build
