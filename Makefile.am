## Makefile.am -- Process this file with automake to produce Makefile.in
#
#  Copyright 2007 Sony Corp.
#
#  This program is free software; you can redistribute it and/or modify
#  it under the terms of the GNU General Public License as published by
#  the Free Software Foundation; version 2 of the License.
#
#  This program is distributed in the hope that it will be useful,
#  but WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#  GNU General Public License for more details.
#
#  You should have received a copy of the GNU General Public License
#  along with this program; if not, write to the Free Software
#  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
#

SUBDIRS =

EXTRA_DIST =                                \
 COPYING                                    \
 INSTALL                                    \
 bootstrap                                  \
 config.sub.patch                           \
 $(raw_bin_scripts)                         \
 $(addsuffix .in, $(composed_bin_scripts))  \
 ps3-utils.spec

MAINTAINERCLEANFILES = Makefile.in

raw_bin_scripts =

composed_bin_scripts =       \
 boot-game-os                \
 find-other-os-flash

bin_SCRIPTS =                \
 $(raw_bin_scripts)          \
 $(composed_bin_scripts)

bin_PROGRAMS =               \
 ps3videomode

sbin_PROGRAMS =              \
 other-os-flash-util

CLEANFILES = $(composed_bin_scripts)

INCLUDES =                   \
 $(USER_INCLUDES)

CFLAGS =                      \
 $(DEBUG_FLAGS)               \
 -g                           \
 -Wall                        \
 -W                           \
 -Wunused                     \
 -Wstrict-prototypes          \
 -Wmissing-prototypes         \
 -Wmissing-declarations       \
 -Wredundant-decls            \
 -Winline

other_os_flash_util_SOURCES = other-os-flash-util.c

ps3videomode_SOURCES = ps3videomode.c

edit = sed                                   \
        -e 's,@libexecdir\@,$(libexecdir),g' \
        -e 's,@datadir\@,$(pkgdatadir),g'    \
        -e 's,@prefix\@,$(prefix),g'

boot-game-os: Makefile $(srcdir)/boot-game-os.in
	rm -f $@ $@.tmp
	$(edit) $(srcdir)/$@.in >$@.tmp
	chmod +x $@.tmp
	mv $@.tmp $@

find-other-os-flash: Makefile $(srcdir)/find-other-os-flash.in
	rm -f $@ $@.tmp
	$(edit) $(srcdir)/$@.in >$@.tmp
	chmod +x $@.tmp
	mv $@.tmp $@
